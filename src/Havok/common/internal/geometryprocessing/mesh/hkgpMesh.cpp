// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include "hkcdRay.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "shared/AllocatorVtable.h"
#include "shared/Edge.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ItemList.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/Triangle.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkTypeIsPod.h"
#include "shared/ContainerAllocator.h"
#include "shared/Alloc.h"
#include "hknpCollisionTypes.h"
#include "shared/hkArr.h"
#include "fields/hkgpMesh.h"
#include "types/hkGeometryProcessing.h"
#include "types/hkgpConvexHull.h"
#include "types/hkgpMeshBase.h"
#include "types/hkGeometry.h"
#include "shared/HeapAllocator.h"

// @f4 0x141947120  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1721
namespace ns_hkMath_quadSinCos_hkgpMesh {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x141947120
void quadSinCos(__m128 inX, __m128& s, __m128& c) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 sign_bit_sin = _mm_and_ps(inX, hkMath_hkSse_signMask);

    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    __m128i emm4 = emm2;

    __m128i poly_i = _mm_and_si128(emm2, two);

    __m128i swap_sign_sin = _mm_and_si128(emm2, four);
    swap_sign_sin = _mm_slli_epi32(swap_sign_sin, 29);

    emm4 = _mm_sub_epi32(emm4, two);
    emm4 = _mm_andnot_si128(emm4, four);
    emm4 = _mm_slli_epi32(emm4, 29);

    sign_bit_sin = _mm_xor_ps(_mm_castsi128_ps(swap_sign_sin), sign_bit_sin);
    __m128 sign_bit_cos = _mm_castsi128_ps(emm4);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(xmm1, x);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = hkMath_hkSse_floatHalf;
    tmp = _mm_mul_ps(tmp, z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    poly_i = _mm_cmpeq_epi32(poly_i, _mm_setzero_si128());
    __m128 poly_mask = _mm_castsi128_ps(poly_i);
    __m128 ysin2 = _mm_and_ps(poly_mask, y2);
    __m128 ysin1 = _mm_andnot_ps(poly_mask, y1);
    y2 = _mm_sub_ps(y2, ysin2);
    y1 = _mm_sub_ps(y1, ysin1);

    __m128 yc = _mm_add_ps(y2, y1);
    __m128 ys = _mm_add_ps(ysin1, ysin2);

    yc = _mm_min_ps(yc, hkMath_hkSse_floatOne);
    ys = _mm_min_ps(ys, hkMath_hkSse_floatOne);

    s = _mm_xor_ps(sign_bit_sin, ys);
    c = _mm_xor_ps(sign_bit_cos, yc);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadSinCos_hkgpMesh

// @f4 0x1419472a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hkgpMesh {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hkgpMesh;
extern const __m128 coeff4_hkgpMesh;
extern const __m128 coeff3_hkgpMesh;
extern const __m128 coeff2_hkgpMesh;
extern const __m128 coeff1_hkgpMesh;
extern const __m128 coeff0_hkgpMesh;

// src: PC_PDB_2019 0x1419472a0
__m128 hkMath_quadAsin_hkgpMesh(const __m128& xx)
{
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 value = xx;
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 clamped = _mm_min_ps(hkMath_hkSse_floatOne, absValue);
    __m128 smallMask = _mm_cmplt_ps(clamped, linearLimit_hkgpMesh);
    __m128 halfOneMinus = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, clamped), hkMath_hkSse_floatHalf);
    __m128 root = _mm_sqrt_ps(halfOneMinus);
    __m128 highMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, clamped);

    __m128 selX = _mm_or_ps(_mm_and_ps(root, highMask), _mm_andnot_ps(highMask, clamped));
    __m128 sq = _mm_mul_ps(clamped, clamped);
    __m128 selX2 = _mm_or_ps(_mm_and_ps(highMask, halfOneMinus), _mm_andnot_ps(highMask, sq));

    __m128 poly = coeff4_hkgpMesh;
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff3_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff2_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff1_hkgpMesh);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX2), coeff0_hkgpMesh);
    poly = _mm_mul_ps(poly, selX2);
    poly = _mm_add_ps(_mm_mul_ps(poly, selX), selX);

    __m128 highResult = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(poly, poly));
    __m128 selected = _mm_or_ps(_mm_and_ps(highResult, highMask), _mm_andnot_ps(highMask, poly));
    __m128 result = _mm_or_ps(_mm_andnot_ps(smallMask, selected), _mm_and_ps(smallMask, clamped));
    return _mm_xor_ps(result, sign);
}
}   // namespace ns_hkMath_quadAsin_hkgpMesh

// @f4 0x1419473a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2043
namespace ns_hkMath_quadAcos_hkgpMesh {
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_piOver2;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128 linearLimit_hkgpMesh;
extern "C" const __m128 coeff4_hkgpMesh;
extern "C" const __m128 coeff3_hkgpMesh;
extern "C" const __m128 coeff2_hkgpMesh;
extern "C" const __m128 coeff1_hkgpMesh;
extern "C" const __m128 coeff0_hkgpMesh;

namespace hkMath {

// src: PC_PDB_2019 0x1419473a0
__m128 quadAcos(__m128 xx) {
    __m128 absx = _mm_andnot_ps(hkMath_hkSse_signMask, xx);
    __m128 sign = _mm_and_ps(xx, hkMath_hkSse_signMask);
    __m128 one = hkMath_hkSse_floatOne;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, linearLimit_hkgpMesh);
    __m128 half = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, coeff4_hkgpMesh);
    p = _mm_add_ps(p, coeff3_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hkgpMesh);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = hkMath_hkSse_piOver2;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadAcos_hkgpMesh

// @f4 0x141947950  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:495
namespace ns_hkgpMesh_dtor {
struct hkgpMesh;
struct Object2;
struct hkMemoryAllocator;
struct Object4;
struct Object5;

class hkVector4f;
struct hkgpMesh
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m_trianglesTree; // +0x48
    hkVector4f* m_randSamples_m_data; // +0x50
    int m_randSamples_m_size; // +0x58
    int m_randSamples_m_capacityAndFlags; // +0x5c
    hkVector4f* m_planes_m_data; // +0x60
    int m_planes_m_size; // +0x68
    int m_planes_m_capacityAndFlags; // +0x6c
    void* m_planeRoots_m_data; // +0x70
    int m_planeRoots_m_size; // +0x78
    int m_planeRoots_m_capacityAndFlags; // +0x7c
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58; // +0x58
};

struct Object5
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_hkgpMeshBase[];
extern unsigned char hkgpMesh_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkgpMesh_reset(hkgpMesh*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void* hkgpMesh_dtor(hkgpMesh* apArg1)
{
    apArg1->m0 = hkgpMesh_vftable;
    hkgpMesh_reset(apArg1);
    void* value7 = apArg1->m_trianglesTree;
    if (apArg1->m_trianglesTree != 0)
    {
        Object2* value2 = apArg1->m_trianglesTree;
        int value3 = apArg1->m_trianglesTree->mc;
        apArg1->m_trianglesTree->m8 = 0;
        if (value3 >= 0)
        {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(value2->m0, (value3 & 0x3fffffff) * 0x40);
        }
        value2->m0 = 0;
        value2->mc = 0x80000000;
        Object4* result3 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result3->m58->blockFree(value2, 0x28);
        value7 = value2;
    }
    int value8 = apArg1->m_planeRoots_m_capacityAndFlags;
    apArg1->m_planeRoots_m_size = 0;
    if (value8 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_planeRoots_m_data, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m_planeRoots_m_data = 0;
    apArg1->m_planeRoots_m_capacityAndFlags = 0x80000000;
    int value10 = (&apArg1->m_planes_m_capacityAndFlags)[0];
    apArg1->m_planes_m_size = 0;
    if (value10 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_planes_m_data, (value10 & 0x3fffffff) * 0x10);
    }
    apArg1->m_planes_m_data = 0;
    apArg1->m_planes_m_capacityAndFlags = 0x80000000;
    int value12 = (&apArg1->m_randSamples_m_capacityAndFlags)[0];
    apArg1->m_randSamples_m_size = 0;
    if (value12 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_randSamples_m_data, (value12 & 0x3fffffff) * 0x10);
    }
    apArg1->m_randSamples_m_data = 0;
    (&apArg1->m_randSamples_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkgpAbstractMesh_vftable_hkgpMeshBase;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(&apArg1->m28);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkgpMesh_dtor

// @f4 0x141947ad0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:502
namespace ns_hkgpMesh_reset {
struct hkgpMesh;
struct Object2;
struct hkMemoryAllocator;

struct hkgpMesh
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
    uint8_t pad29[0x1f];
    Object2* m_trianglesTree; // +0x48
    uint8_t pad50[0x38];
    unsigned short m88; // +0x88
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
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
void hkgpMesh_invalidateConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(void*);

void hkgpMesh_reset(hkgpMesh* apArg1)
{
    hkgpMesh_invalidateConvexHull(apArg1);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(&apArg1->m28);
    Object2* value4 = apArg1->m_trianglesTree;
    int value5 = apArg1->m_trianglesTree->mc;
    apArg1->m_trianglesTree->m8 = 0;
    if (value5 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(value4->m0, (value5 & 0x3fffffff) * 0x40);
    }
    value4->m0 = 0;
    (&value4->mc)[0] = 0x80000000;
    value4->m10 = 0;
    value4->m20 = 0;
    value4->m18 = 0;
    apArg1->m88 = 0;
}
}   // namespace ns_hkgpMesh_reset

// @f4 0x141947b60  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:514
namespace ns_hkgpMesh_isClosedManifold {
struct hkgpMesh {
    struct Triangle {
        Triangle* m_next;
        uint8_t pad[0x20];
        uintptr_t m_links[3];
    };
    struct Edge {
        Triangle* m_t;
        int m_i;
        Edge(Triangle* t, int i) : m_t(t), m_i(i) {}
        bool isBound() const { return (m_t->m_links[m_i] & ~uintptr_t(3)) != 0; }
    };
    uint8_t pad0[0x30];
    Triangle* m_triangles;

    // src: PC_PDB_2019 0x141947b60
    bool isClosedManifold() const;
};

bool hkgpMesh::isClosedManifold() const {
    int i;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        for (i = 0; i < 3; ++i) {
            Edge e(t, i);
            if (!e.isBound()) {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_hkgpMesh_isClosedManifold

// @f4 0x141947ba0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:527
namespace ns_hkgpMesh_getBoundingBox {
struct hkVector4f
{
    __m128 m_quad;
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

struct Vertex
{
    Vertex* m_next;         // 0x00
    char pad08[0x18];
    hkVector4f m_position;          // 0x20
};

class hkgpMesh
{
public:
    hkAabb getBoundingBox() const;

    char pad00[0x18];
    Vertex* m_vertices;     // 0x18
};

// src: PC_PDB_2019 0x141947ba0
hkAabb hkgpMesh::getBoundingBox() const
{
    hkAabb aabb;
    __m128 first = m_vertices->m_position.m_quad;
    aabb.m_min.m_quad = first;
    aabb.m_max.m_quad = first;
    for (const Vertex* v = m_vertices; v; v = v->m_next)
    {
        aabb.m_min.setMin(aabb.m_min, v->m_position);
        aabb.m_max.setMax(aabb.m_max, v->m_position);
    }
    return aabb;
}
}   // namespace ns_hkgpMesh_getBoundingBox

// @f4 0x141947bf0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:540
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpMesh_setPlane {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkgpConvexHull;
class hkgpMesh : public hkReferencedObject {
    char m_vertices[24], m_triangles[24];
    void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<void*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength, m_epsMinTwiceTriangleArea;
public:
    void reportBadEdgeLength(const hkVector4f&, const hkVector4f&);
    bool setPlane(const hkVector4f&, const hkVector4f&, const hkVector4f&, hkVector4f&, bool);
};
extern void hkgpMesh_reportBadAreaTriangle(hkgpMesh*, const hkVector4f&, const hkVector4f&, const hkVector4f&);

// src: PC_PDB_2019 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
    bool valid = true;
    const hkSimdFloat32 minLength = hkSimdFloat32::fromFloat(m_epsMinEdgeSqLength);
    hkVector4f ab;
    ab.setSub(b, a);
    if (check && !ab.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, b);
        valid = false;
    }
    hkVector4f ac;
    ac.setSub(c, a);
    if (check && !ac.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(a, c);
        valid = false;
    }
    hkVector4f bc;
    bc.setSub(c, b);
    if (check && !bc.lengthSquared<3>().isGreater(minLength)) {
        reportBadEdgeLength(c, b);
        valid = false;
    }
    p.setCross(ab, ac);
    p.setW(p.length<3>());
    if (check && !p.getComponent<3>().isGreaterEqual(hkSimdFloat32::fromFloat(m_epsMinTwiceTriangleArea))) {
        hkgpMesh_reportBadAreaTriangle(this, a, b, c);
        valid = false;
    }
    hkSimdFloat32 inverse;
    inverse.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getComponent<3>());
    p.mul(inverse);
    p.setW(-p.dot<3>(a));
    return valid;
}
}   // namespace ns_hkgpMesh_setPlane
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141947e20  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:563
namespace ns_hkgpMesh_setPlane_hkgpMeshBase {
class hkgpMesh;
struct hkVector4f {
    uint64_t unk00;
    uint64_t unk08;
};

struct Vertex {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    hkVector4f payload;
};

struct Triangle {
    uint64_t unk00;
    uint64_t unk08;
    Vertex* first;
    Vertex* second;
    Vertex* third;
};

void hkgpMesh_setPlane(void* context, hkVector4f* a, hkVector4f* b, hkVector4f* c, void* extra, bool flag);

void hkgpMesh_setPlane_hkgpMeshBase(hkgpMesh* context, const Triangle* t, void* p, bool check)
{
    hkgpMesh_setPlane(context, &t->first->payload, &t->second->payload, &t->third->payload, p, check);
}
}   // namespace ns_hkgpMesh_setPlane_hkgpMeshBase

// @f4 0x141947e60  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:569
namespace ns_hkgpMesh_updatePlane {

struct hkgpMeshBase
{
    struct Vertex
    {
        char pad[0x20];
        hkVector4f m_position;
    };
    struct Triangle
    {
        char pad00[0x10];
        Vertex* m_vertices[3];
        char pad28[0x40 - 0x28];
        hkVector4f m_plane;
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
    bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& planeOut, bool normalize = true);
};

// src: PC_PDB_2019 0x141947e60
bool hkgpMesh::updatePlane(hkgpMeshBase::Triangle* triangle)
{
    hkVector4f newplane;
    if (setPlane(triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position, newplane, true))
    {
        triangle->m_plane.m_quad = newplane.m_quad;
        return true;
    }
    return false;
}
}   // namespace ns_hkgpMesh_updatePlane

// @f4 0x141947ec0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:581
namespace ns_hkgpMesh_fetchPositions {

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc


struct Vertex
{
    Vertex* m_next;
    char pad08[0x18];
    hkVector4f m_position; // +0x20
};

class hkgpMesh
{
public:
    char pad[0x18];
    Vertex* m_vertexFirst;  // +0x18
    int m_numVertices;                // +0x20
    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const;
};

int hkgpMesh::fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positions) const
{
    hkVector4f* dst = positions.expandBy(m_numVertices);
    for (const Vertex* v = m_vertexFirst; v; v = v->m_next)
        *dst++ = v->m_position;
    return m_numVertices;
}
}   // namespace ns_hkgpMesh_fetchPositions

// @f4 0x141947f70  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:592
namespace ns_hkgpMesh_floodFillDetachedParts {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct Mesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x141947f70
int32_t Mesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFillDetachedParts

// @f4 0x141948250  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:599
namespace ns_hkgpMesh_floodFillDetachedOrMaterialBoundariesParts {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct Mesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x141948250
int32_t Mesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFillDetachedOrMaterialBoundariesParts

// @f4 0x141948540  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:606
namespace ns_hkgpMesh_countParts {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Triangle
{
    Triangle* next;
    uint8_t unknown008[0x48];
    int32_t partCount;
};

struct hkgpMesh
{
    uint8_t unknown000[0x30];
    Triangle* part;
    int countParts() const;
};

int hkgpMesh::countParts() const
{
    Triangle* part = this->part;
    int32_t count = -1;
    while (part)
    {
        if (part->partCount > count)
            count = part->partCount;
        part = part->next;
    }
    return count + 1;
}
}   // namespace ns_hkgpMesh_countParts

// @f4 0x141948f40  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:818
namespace ns_hkgpMesh_updatePlaneEquations {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class hkgpMesh
{
public:
    struct Triangle
    {
        Triangle* m_next;
        uint8_t pad8[0x38];
        __m128 m_plane;
    };

    void updatePlaneEquations();
    uint8_t pad0[0x30];
    Triangle* m_triangles;
};

void hkgpMesh_updatePlane(hkgpMesh*, hkgpMesh::Triangle*);

// src: PC_PDB_2019 0x141948f40
void hkgpMesh::updatePlaneEquations()
{
    for (Triangle* t = m_triangles; t != 0; t = t->m_next)
    {
        t->m_plane = _mm_setzero_ps();
        hkgpMesh_updatePlane(this, t);
    }
}
}   // namespace ns_hkgpMesh_updatePlaneEquations

// @f4 0x141948f90  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:828
namespace ns_hkgpMesh_collapseEdge {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev, *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}
  Edge(Triangle *t, int index) : m_triangle(t), m_index(index) {}
  Edge prev() const { return Edge(m_triangle, (18 >> (2 * m_index)) & 3); }
  static void decode(hkUlong link, Edge &result) {
    result.m_index = unsigned(link) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
  }
  static Edge decode(hkUlong link) {
    Edge result;
    decode(link, result);
    return result;
  }
  hkUlong &linkSlot() const { return m_triangle->m_links[int(m_index)]; }
  Edge twin() const { return decode(linkSlot()); }
  void setLink(hkUlong &slot, const Edge &other) const {
    slot = other.encoded();
    if (other.m_triangle)
      other.linkSlot() = encoded();
  }
  Vertex *&start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *const &end() const {
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
  }
  hkUlong encoded() const {
    return reinterpret_cast<hkUlong>(m_triangle) + unsigned(m_index);
  }
  void bind(const Edge &other) const { setLink(linkSlot(), other); }
  __forceinline void twin(Edge &out) const { decode(linkSlot(), out); }
  Edge next() const { return Edge(m_triangle, (9 >> (2 * m_index)) & 3); }
  static const Edge &null();
  __forceinline void unbind() const {
    if (m_triangle->m_links[int(m_index)] & ~hkUlong(3)) {
      Edge other = twin();
      other.m_triangle->m_links[int(other.m_index)] = 0;
    }
    m_triangle->m_links[int(m_index)] = 0;
  }
};

extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;
__forceinline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::null() {
  if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1)) {
    hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
    hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
    hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
  }
  return hkgpTopology_Edge_e_hkgpMeshBase;
}
struct TriangleList;
extern void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(TriangleList *, hkgpMeshBase::Triangle *);
struct TriangleList {
  void *m_allocator;
  hkgpMeshBase::Triangle *m_first;
  int m_size;
};
class hkgpMesh : public hkReferencedObject {
  struct VertexList {
    void *m_allocator;
    hkgpMeshBase::Vertex *m_first;
    int m_size;
  };
  VertexList m_vertices;
  TriangleList m_triangles;

public:
  bool updatePlane(hkgpMeshBase::Triangle *);
  void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
};

// src: PC_PDB_2019 0x141948f90
void hkgpMesh::collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes) {
  typedef hkgpMeshBase::Edge Edge;
  hkgpMeshBase::Vertex *vertex = edge.end();
  Edge start(edge.m_triangle, edge.m_index);
  Edge current = start;
  do {
    current.start() = vertex;
    if (updatePlanes)
      updatePlane(current.m_triangle);
    current = current.prev().twin();
  } while (current.m_triangle && current.encoded() != start.encoded());
  if (!current.m_triangle) {
    current = start.twin().next();
    while (current.m_triangle) {
      current.start() = vertex;
      if (updatePlanes)
        updatePlane(current.m_triangle);
      current = current.twin().next();
    }
  }
  Edge opposite = edge.twin();
  if (opposite.m_triangle) {
    Edge after = opposite.next();
    hkUlong &nextSlot = after.linkSlot();
    Edge first = Edge::decode(nextSlot);
    Edge before = opposite.prev();
    hkUlong &prevSlot = before.linkSlot();
    Edge second = Edge::decode(prevSlot);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      after.setLink(nextSlot, Edge::null());
      before.setLink(prevSlot, Edge::null());
    }
    opposite.unbind();
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(&m_triangles, opposite.m_triangle);
  }
  {
    Edge base(edge.m_triangle, edge.m_index);
    Edge second, first;
    base.next().twin(first);
    base.prev().twin(second);
    if (second.m_triangle) {
      Edge saved = first;
      first = second;
      second = saved;
    }
    if (first.m_triangle) {
      first.bind(second);
      edge.next().bind(Edge::null());
      edge.prev().bind(Edge::null());
    }
  }
  hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(&m_triangles, edge.m_triangle);
}
}   // namespace ns_hkgpMesh_collapseEdge

// @f4 0x141949440  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:848
namespace ns_hkgpMesh_splitEdge_Vertex {
// src: PC_PDB_2019 (mesh and allocator symbols)
namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;
struct Edge;
}

namespace hkGeometryProcessing
{
template <class T, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Pool;
    Pool* m_pools;
    T* m_free;
};
}

namespace hkgpAbstractMeshDefinitions
{
template <class T, class Base, class Allocator>
struct List
{
    struct Item;
    T* allocate(const T& source);

    T* m_head;
    Allocator m_allocator;
};
}

namespace hkgpMeshBase
{
struct Triangle
{
    Triangle* m_next; // src: reasoned from the list links
    Triangle* m_prev;
    Vertex* m_vertices[3]; // src: reasoned from the three triangle corners
    uintptr_t m_links[3]; // src: reasoned from the packed neighboring edges

    void setVertices(Vertex* const& a, Vertex* const& b, Vertex* const& c)
    {
        m_vertices[0] = a;
        m_vertices[1] = b;
        m_vertices[2] = c;
    }
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() : m_triangle(0), m_index(0) {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(uintptr_t link)
    {
        m_index = static_cast<int>(link) & 3;
        m_triangle = reinterpret_cast<Triangle*>(link & ~uintptr_t(3));
    }

    static int nextIndex(int index)
    {
        return (0x12 >> (2 * index)) & 3;
    }

    Edge next() const
    {
        return Edge(m_triangle, nextIndex(m_index));
    }

    Edge link() const
    {
        return Edge(m_triangle->m_links[m_index]);
    }

    Vertex*& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    Vertex*& end() const
    {
        return m_triangle->m_vertices[(hkLong(0x12) >> (2 * m_index)) & 3];
    }

    Vertex*& apex() const
    {
        return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
    }

    uintptr_t packed() const
    {
        return reinterpret_cast<uintptr_t>(m_triangle) + static_cast<unsigned int>(m_index);
    }

    void bind(const Edge& other) const
    {
        m_triangle->m_links[m_index] = other.packed();
        if (other.m_triangle)
            other.m_triangle->m_links[other.m_index] = packed();
    }
};
}

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
    typedef hkgpAbstractMeshDefinitions::List<
        Vertex, hkgpMeshBase::BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator>
    > VertexList;
    typedef hkgpAbstractMeshDefinitions::List<
        Triangle, typename VertexList::Item, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator>
    > TriangleList;

public:
    virtual ~hkgpAbstractMesh();

protected:
    Allocator* m_allocator; // src: reasoned from the mesh allocation context
    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator>
{
public:
    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);
    bool updatePlane(hkgpMeshBase::Triangle* triangle);
};

using hkgpMeshBase::Edge;
using hkgpMeshBase::Triangle;

extern Edge hkgpTopology_Edge_e_hkgpMeshBase; // src: PC_PDB_2019, empty edge
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpMeshBase; // src: reasoned from the empty edge initialization flag

// src: PC_PDB_2019 0x141949440
Edge hkgpMesh::splitEdge(Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes)
{
    const uintptr_t oppositeLink = edge.m_triangle->m_links[edge.m_index];
    if ((oppositeLink & ~uintptr_t(3)) == 0)
    {
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        first->setVertices(vertex, edge.end(), edge.start());
        edge.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        Edge(first, 0).bind(edge.next());
        const unsigned int flags = hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
        if ((flags & 1) == 0)
        {
            hkgpTopology_Edge_local_static_guard_hkgpMeshBase = flags | 1;
            hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
            hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
        }
        Edge(first, 2).bind(hkgpTopology_Edge_e_hkgpMeshBase);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(edge.m_triangle);
        }
    }
    else
    {
        Edge opposite;
        opposite.m_index = static_cast<int>(oppositeLink) & 3;
        opposite.m_triangle = reinterpret_cast<Triangle*>(oppositeLink / 4 * 4);
        Triangle* first = m_triangles.allocate(*edge.m_triangle);
        Triangle* second = m_triangles.allocate(*opposite.m_triangle);
        first->setVertices(vertex, edge.end(), opposite.apex());
        second->setVertices(vertex, opposite.end(), edge.apex());
        edge.start() = vertex;
        opposite.start() = vertex;

        Edge(first, 1).bind(edge.next().link());
        const Edge oppositeNext = opposite.next();
        Edge(second, 1).bind(oppositeNext.link());
        Edge(first, 0).bind(edge.next());
        Edge(second, 0).bind(oppositeNext);
        Edge(first, 2).bind(opposite);
        Edge(second, 2).bind(edge);

        if (updatePlanes)
        {
            updatePlane(first);
            updatePlane(second);
            updatePlane(edge.m_triangle);
            updatePlane(opposite.m_triangle);
        }
    }

    return edge.next();
}
}   // namespace ns_hkgpMesh_splitEdge_Vertex

// @f4 0x1419497a0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:891
namespace ns_hkgpMesh_splitEdge_hkVector4f {
namespace hkgpMeshBase
{
    struct Edge
    {
        unsigned __int64 first;
        unsigned __int64 second;
    };

    struct Vertex;
}

struct VertexFields
{
    char pad0[0x20];
    hkVector4f m_position; // src: PDB 1.10.155
    char pad1[0x10];
    hkVector4f m_data; // src: PDB 1.10.155
};

class hkgpMesh
{
public:
    char pad0[0x10];
    char m_vertices[1];

    hkgpMeshBase::Edge splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes); // src: PC_PDB_2019 0x1419497a0
};

extern "C" hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2(void* vertices);
extern "C" void hkgpMesh_splitEdge(hkgpMesh* mesh, hkgpMeshBase::Edge* result, hkgpMeshBase::Edge edge, hkgpMeshBase::Vertex* vertex, bool updatePlanes);

hkgpMeshBase::Edge hkgpMesh::splitEdge(hkgpMeshBase::Edge edge, hkVector4f const& position, bool updatePlanes)
{
    hkgpMeshBase::Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2(&this->m_vertices);
    VertexFields* vertexFields = reinterpret_cast<VertexFields*>(vertex);
    vertexFields->m_data.m_quad = _mm_setzero_ps();
    vertexFields->m_position = position;
    hkgpMeshBase::Edge edgeCopy = edge;
    hkgpMeshBase::Edge result;
    hkgpMesh_splitEdge(this, &result, edgeCopy, vertex, updatePlanes);
    return result;
}
}   // namespace ns_hkgpMesh_splitEdge_hkVector4f

// @f4 0x141949820  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:900
namespace ns_hkgpMesh_splitTriangle {
// Havok geometry-processing mesh (Common/Internal/GeometryProcessing/Mesh/hkgpMesh.h) and its topology
// (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h); the Edge is the one verified in bindSides 0x1419664b0.

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef unsigned __int64 Uid;

    Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    bool isValid() const { return m_triangle != 0; }
    EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; position at +0x20, data at +0x40)
struct Vertex
{
    Vertex* m_prev;
    Vertex* m_next;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
};

// src: PC_PDB_2019 layout (size 112: the base's list links, vertices and edge links, then the fields from +0x40)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
    hkVector4f m_plane;
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    Edge(Triangle* t, int i) : tBase(t, i) {}
    Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// src: reasoned layout (the abstract mesh's pooled vertex and triangle lists)
struct hkgpMeshVertexList
{
    void* m_firstPool;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned m_uid;
};

struct hkgpMeshTriangleList
{
    void* m_firstPool;
    hkgpMeshBase::Triangle* m_used;
    int m_numUsed;
    unsigned m_uid;
};

class hkgpMesh : public hkReferencedObject
{
public:
    void splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes);

    hkgpMeshVertexList m_vertices;
    hkgpMeshTriangleList m_triangles;
};

// List<Vertex,...>::allocate and List<Triangle,...>::allocate
hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2(hkgpMeshVertexList* list);
hkgpMeshBase::Triangle* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(hkgpMeshTriangleList* list, const hkgpMeshBase::Triangle& value);

// src: PC_PDB_2019 0x141949820
void hkgpMesh::splitTriangle(hkgpMeshBase::Triangle* triangle, const hkVector4f& position, bool updatePlanes)
{
    typedef hkgpMeshBase::Edge Edge;
    hkgpMeshBase::Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2(&m_vertices);
    vertex->m_data.setZero();
    vertex->m_position = position;

    hkgpMeshBase::Triangle* t1 = hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(&m_triangles, *triangle);
    hkgpMeshBase::Triangle* t2 = hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(&m_triangles, *triangle);

    triangle->m_vertices[0] = vertex;
    t1->m_vertices[1] = vertex;
    t2->m_vertices[2] = vertex;

    Edge(t1, 2).bind(Edge(triangle, 2).link());
    Edge(t2, 0).bind(Edge(triangle, 0).link());
    Edge(triangle, 0).bind(Edge(t2, 1));
    Edge(t1, 0).bind(Edge(t2, 2));
    Edge(t1, 1).bind(Edge(triangle, 2));
}
}   // namespace ns_hkgpMesh_splitTriangle

// @f4 0x14194aa10  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1074
namespace ns_hkgpMesh_squaredDistanceToPoint {
extern const __m128 g_vectorfConstants_33_m128_f32_0;
extern const __m128 g_vectorfConstants_1_m128_f32_0;

struct MeshEdge
{
    void* triangle;
    int index;
    static const MeshEdge& Invalid();
};

extern MeshEdge hkgpTopology_Edge_e_hkgpMeshBase;
extern uint32_t hkgpTopology_Edge_local_static_guard_hkgpMeshBase;

inline const MeshEdge& MeshEdge::Invalid()
{
    if ((hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1) == 0)
    {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}

class hkgpMesh
{
public:
    struct Location
    {
        hkVector4f normal, point, weights, feature;
        hkSimdFloat32 distanceSquared, signedDistance;
        int type;
        MeshEdge edge;
        Location() : type(0), edge(MeshEdge::Invalid())
        {
            normal.m_quad = _mm_setzero_ps();
            point.m_quad = _mm_setzero_ps();
            weights.m_quad = _mm_setzero_ps();
            distanceSquared.m_real = g_vectorfConstants_33_m128_f32_0;
            signedDistance.m_real = g_vectorfConstants_1_m128_f32_0;
        }
    };
    void locate(const hkVector4f&, Location&, hkBool) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f&, hkVector4f&, hkVector4fComparison&) const;
};

// src: PC_PDB_2019 0x14194aa10
hkSimdFloat32 hkgpMesh::squaredDistanceToPoint(const hkVector4f& x, hkVector4f& normal, hkVector4fComparison& inside) const
{
    Location location;
    locate(x, location, true);
    inside.m_mask = _mm_cmplt_ps(location.signedDistance.m_real, _mm_setzero_ps());
    normal = location.normal;
    return location.distanceSquared;
}
}   // namespace ns_hkgpMesh_squaredDistanceToPoint

// @f4 0x14194ab00  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1084
namespace ns_hkgpMesh_getConvexHull {
struct hkgpMesh;

class hkgpConvexHull;
struct hkgpMesh
{
    uint8_t pad0[0x80];
    hkgpConvexHull* m_convexHull; // +0x80
    hkgpConvexHull* getConvexHull();
};


hkgpConvexHull* hkgpMesh::getConvexHull()
{
    return m_convexHull;
}
}   // namespace ns_hkgpMesh_getConvexHull

// @f4 0x14194ab10  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1089
namespace ns_hkgpMesh_getConvexHullVolume {
class hkgpMesh {
public:
    hkgpConvexHull* getConvexHull() const;
    hkSimdFloat32 getConvexHullVolume() const;
};

// src: PC_PDB_2019 0x14194ab10
hkSimdFloat32 hkgpMesh::getConvexHullVolume() const {
    return getConvexHull()->getVolume();
}
}   // namespace ns_hkgpMesh_getConvexHullVolume

// @f4 0x14194b0c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1174
namespace ns_hkgpMesh_invalidateConvexHull {
struct hkgpMesh;
struct hkgpConvexHull;

struct hkgpMesh
{
    uint8_t pad0[0x80];
    hkgpConvexHull* m_convexHull; // +0x80
    void invalidateConvexHull();
};

struct hkgpConvexHull
{
    virtual void vf0(int);
};


void hkgpMesh::invalidateConvexHull()
{
    if (m_convexHull != 0)
    {
        m_convexHull->vf0(1);
    }
    m_convexHull = 0;
}
}   // namespace ns_hkgpMesh_invalidateConvexHull

// @f4 0x14194b9b0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1266
namespace ns_hkgpMesh_appendFromGeometry_hkTransformf {


struct hkgpMesh
{
    void hkgpMesh_appendFromGeometry_hkTransformf(const hkGeometry& geom, const hkTransformf& xform, int partId, bool flipOrientation, bool removeInvalidTriangles) const;
    void hkgpMesh_appendFromGeometry_hkMatrix4f(const hkGeometry& geom, const hkMatrix4f& trs, int partId, bool flipOrientation, bool removeInvalidTriangles) const;
};

void hkgpMesh::hkgpMesh_appendFromGeometry_hkTransformf(const hkGeometry& geom, const hkTransformf& xform, int partId, bool flipOrientation, bool removeInvalidTriangles) const
{
    hkMatrix4f trs;
    trs.set(xform);
    hkgpMesh_appendFromGeometry_hkMatrix4f(geom, trs, partId, flipOrientation, removeInvalidTriangles);
}
}   // namespace ns_hkgpMesh_appendFromGeometry_hkTransformf

// @f4 0x14194d350  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2346
namespace ns_hkgpMesh_removeOrphanVertices {
struct hkgpMesh_VertexBlock {
    char pad_00[0xe08];
    hkgpMesh_VertexBlock* m_prev;
    hkgpMesh_VertexBlock* m_next;
    int m_used;
    int m_pad;
};

struct hkgpMesh_Vertex {
    hkgpMesh_Vertex* m_next;
    hkgpMesh_Vertex* m_prev;
    char pad_10[0x30];
    hkVector4f m_pos;
    char pad_50[0x10];
    hkgpMesh_VertexBlock* m_block;
};

struct Triangle {
    Triangle* m_next;
    Triangle* m_prev;
    hkgpMesh_Vertex* m_v[3];
};

class hkgpMesh {
public:
    char pad_00[0x10];
    hkgpMesh_VertexBlock* m_blocks;
    hkgpMesh_Vertex* m_vertices;
    int m_numVertices;
    char pad_24[0xc];
    Triangle* m_triangles;

    void invalidateConvexHull();
    int removeUnusedVertices();
};

int hkgpMesh::removeUnusedVertices() {
    int removed = 0;
    for (hkgpMesh_Vertex* v = m_vertices; v; v = v->m_next) {
        hkSimdFloat32 zero;
        zero.setZero();
        v->m_pos.setComponent<0>(zero);
    }
    for (Triangle* t = m_triangles; t; t = t->m_next) {
        t->m_v[0]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[1]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        t->m_v[2]->m_pos.setComponent<0>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    hkgpMesh_Vertex* v = m_vertices;
    while (v) {
        hkgpMesh_Vertex* cur = v;
        v = v->m_next;
        if (cur->m_pos.getComponent<0>().isEqualZero()) {
            hkgpMesh_Vertex* next = cur->m_next;
            hkgpMesh_Vertex* prev = cur->m_prev;
            if (next) {
                next->m_prev = prev;
            }
            if (prev) {
                prev->m_next = next;
            } else {
                m_vertices = next;
            }
            --m_numVertices;
            hkgpMesh_VertexBlock* blk = cur->m_block;
            if (--blk->m_used == 0) {
                if (blk->m_prev) {
                    blk->m_prev->m_next = blk->m_next;
                } else {
                    m_blocks = blk->m_next;
                }
                if (blk->m_next) {
                    blk->m_next->m_prev = blk->m_prev;
                }
                hkContainerHeapAllocator().get(blk).blockFree(blk, 0xe20);
            }
            ++removed;
        }
    }
    if (removed) {
        invalidateConvexHull();
    }
    return removed;
}
}   // namespace ns_hkgpMesh_removeOrphanVertices

// @f4 0x14194d880  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1509
void hkgpMesh_setVerticesTag(int64_t self,uint32_t tag)
{
  uint64_t *value1;

  for (value1 = *(uint64_t * *)&((fields::hkgpMesh *)self)->m_vertices_m_used; value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    *(uint32_t *)((int64_t)value1 + 0x54) = tag;
  }
  return;
}

// @f4 0x14194d8b0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1518
namespace ns_hkgpMesh_copyPartIdToVerticesW {
struct Target {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t value;
};

struct Triangle {
    Triangle* next;
    void* unk08;
    Target* targetA;
    Target* targetB;
    Target* targetC;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    uint32_t flags;
};

struct hkgpMesh {
    void* unk00;
    void* unk08;
    void* m_vertices_m_allocator;
    void* m_vertices_m_used;
    void* unk20;
    void* m_triangles_m_allocator;
    Triangle* m_triangles_m_used;
    void copyPartIdToVerticesW();
};

void hkgpMesh::copyPartIdToVerticesW()
{
    Triangle* node = m_triangles_m_used;
    while (node != 0)
    {
        node->targetA->value = node->flags | 0x3f000000;
        node->targetB->value = node->flags | 0x3f000000;
        node->targetC->value = node->flags | 0x3f000000;
        node = node->next;
    }
}
}   // namespace ns_hkgpMesh_copyPartIdToVerticesW

// @f4 0x14194dbc0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1572
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_assignVertexNormals {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source, m_position, m_normal;
};
struct Triangle
{
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
};
}
class hkgpMesh : public hkReferencedObject
{
    typedef hkgpMeshBase::Vertex Vertex;
    typedef hkgpMeshBase::Triangle Triangle;
    template <class T> struct List
    {
        void *m_allocator;
        T *m_first;
        int m_size;
    };
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    const void *m_iconvexoverlap;
    void *m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<Triangle *> m_planeRoots;
    class hkgpConvexHull *m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;

  public:
    void assignVertexNormals();
};

extern const __m128 linearLimit_hkgpMesh;
extern const __m128 coeff4_hkgpMesh;
extern const __m128 coeff3_hkgpMesh;
extern const __m128 coeff2_hkgpMesh;
extern const __m128 coeff1_hkgpMesh;
extern const __m128 coeff0_hkgpMesh;

static __forceinline hkSimdFloat32 cornerAngle(hkSimdFloat32Parameter cosine)
{
    const __m128 input = cosine.m_real;
    __m128 magnitude = _mm_andnot_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude);
    __m128 sign = _mm_and_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    __m128 smallAngle = _mm_cmplt_ps(magnitude, linearLimit_hkgpMesh);
    __m128 reducedSquared =
        _mm_mul_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf),
                   _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude));
    __m128 reduced = _mm_sqrt_ps(reducedSquared);
    __m128 direct = magnitude;
    __m128 directSquared = _mm_mul_ps(direct, direct);
    __m128 reduceRange = _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf));
    __m128 x = _mm_or_ps(_mm_andnot_ps(reduceRange, direct), _mm_and_ps(reduceRange, reduced));
    __m128 z = _mm_or_ps(_mm_andnot_ps(reduceRange, directSquared), _mm_and_ps(reduceRange, reducedSquared));
    __m128 asinValue = _mm_mul_ps(coeff4_hkgpMesh, z);
    asinValue = _mm_add_ps(coeff3_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff2_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff1_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff0_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_mul_ps(asinValue, x);
    asinValue = _mm_add_ps(asinValue, x);
    __m128 reducedAsin = _mm_add_ps(asinValue, asinValue);
    reducedAsin = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), reducedAsin);
    asinValue = _mm_or_ps(_mm_andnot_ps(reduceRange, asinValue), _mm_and_ps(reduceRange, reducedAsin));
    asinValue = _mm_or_ps(_mm_andnot_ps(smallAngle, asinValue), _mm_and_ps(smallAngle, magnitude));
    asinValue = _mm_xor_ps(asinValue, sign);
    hkSimdFloat32 angle;
    angle.m_real = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), asinValue);
    return angle;
}

// src: PC_PDB_2019 0x14194dbc0
void hkgpMesh::assignVertexNormals()
{
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
        v->m_normal.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    for (Triangle *t = m_triangles.m_first; t; t = t->m_next)
    {
        const Vertex *vertex1 = t->m_vertices[1];
        const hkVector4f p1 = vertex1->m_position;
        const Vertex *vertex0 = t->m_vertices[0];
        const hkVector4f p0 = vertex0->m_position;
        const Vertex *vertex2 = t->m_vertices[2];
        const hkVector4f &p2 = vertex2->m_position;
        const hkSimdFloat32 a = p0.distanceTo3(p1);
        const hkSimdFloat32 b = p1.distanceTo3(p2);
        const hkSimdFloat32 c = p2.distanceTo3(p0);
        const hkSimdFloat32 aSq = a * a;
        const hkSimdFloat32 bSq = b * b;
        const hkSimdFloat32 cSq = c * c;
        const hkSimdFloat32 numerator0 = aSq + cSq - bSq;
        const hkSimdFloat32 numerator1 = aSq + bSq - cSq;
        const hkSimdFloat32 numerator2 = bSq + cSq - aSq;
        const hkSimdFloat32 denominator0 = two * a * c;
        const hkSimdFloat32 denominator1 = two * a * b;
        const hkSimdFloat32 denominator2 = two * b * c;
        hkSimdFloat32 ca[3];
        ca[0] = numerator0 / denominator0;
        ca[1] = numerator1 / denominator1;
        ca[2] = numerator2 / denominator2;
        hkVector4f normal = t->m_plane;
        for (int i = 0; i < 3; ++i)
        {
            if (ca[i].isGreater(-one) && ca[i].isLess(one))
                t->m_vertices[i]->m_normal.addMul(cornerAngle(ca[i]), normal);
        }
    }
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
    {
        if (!v->m_normal.normalizeIfNotZero<3>())
            v->m_normal.setZero();
        v->m_normal.zeroComponent<3>();
    }
    m_hasPerVertexNormals = true;
}
}   // namespace ns_hkgpMesh_assignVertexNormals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194e020  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1631
namespace ns_hkgpMesh_fetchAreaSortedTriangles {
// src: PC_PDB_2019 0x14194e020
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp: collects every triangle of the mesh (optionally
// resetting its plane id) and sorts them by area.

class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: PC_PDB_2019 (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }
    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, n, sizeof(T));
    }
    void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t);
        m_size++;
    }
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkgpMeshBase)
namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        char m_vertexData[0x44];
        int m_planeId;         // 54
    };
}

// src: PC_PDB_2019 (hkgpAbstractMesh<...>::List)
template <class T>
struct hkgpMeshList
{
    T* m_used;                 // 00
    int m_numUsed;             // 08
    T* m_free;                 // 10
    int m_numFree;             // 18
};

// src: PC_PDB_2019 (hkAlgorithm)
namespace hkAlgorithm
{
    template <class T, class L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <class T, class L>
    inline void quickSort(T* pArr, int numElem, L cmpLess)
    {
        if (numElem > 1)
            quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
    }
}

// src: PC_PDB_2019 (hkgpMesh)
class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };

    void fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const;

    void* m_vtable;                                  // 00 hkReferencedObject
    int m_memSizeAndRefCount;                        // 08
    hkgpMeshList<hkgpMeshBase::Triangle> m_vertices; // 10
    hkgpMeshList<hkgpMeshBase::Triangle> m_triangles;// 30
};

void hkgpMesh::fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const
{
    triangles.clear();
    triangles.reserve(m_triangles.m_numUsed);
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        if (resetPlaneId)
            t->m_planeId = -1;
        triangles.pushBackUnchecked(t);
    }
    hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), SortByArea());
}
}   // namespace ns_hkgpMesh_fetchAreaSortedTriangles

// @f4 0x14194e7f0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1708
namespace ns_hkgpMesh_checkOverlap {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_CollideShapeTriangle(const void* tree, void* stack, void* wrapper);
}


struct IConvexShape {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb& getAabb(hkAabb& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper {
    CollideShapeTriangle* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb m_aabb;
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool checkOverlap(IConvexShape* shape, float margin, bool earlyExit) const;
};

// Checks whether a convex shape overlaps the mesh dynamic tree using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e7f0
bool hkgpMesh::checkOverlap(IConvexShape* ishape, float minDist, bool allowPenetration) const {
    CollideShapeTriangle cst;
    cst.m_margin = _mm_shuffle_ps(_mm_load_ss(&minDist), _mm_load_ss(&minDist), 0);
    cst.m_mesh = m_mesh;
    cst.m_shape = ishape;
    cst.m_outTriangles = 0;
    cst.m_overlaps = false;
    cst.m_earlyExit = allowPenetration;

    hkAabb tmpAabb;
    const hkAabb& aabb = ishape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper wrapper;
        wrapper.m_query = &cst;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_CollideShapeTriangle(tree, &stack, &wrapper);
    }
    return cst.m_overlaps;
}
}   // namespace ns_hkgpMesh_checkOverlap

// @f4 0x14194e990  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1720
namespace ns_hkgpMesh_enumerateOverlaps {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_CollideShapeTriangle(const void* tree, void* stack, void* wrapper);
}


struct IConvexShape {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb& getAabb(hkAabb& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper {
    CollideShapeTriangle* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb m_aabb;
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool enumerateOverlaps(IConvexShape* shape, void* outTriangles, float margin, bool earlyExit) const;
};

// Enumerates mesh triangles overlapping a convex shape using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e990
bool hkgpMesh::enumerateOverlaps(IConvexShape* ishape, void* triangles, float minDist, bool allowPenetration) const {
    CollideShapeTriangle cst;
    cst.m_margin = _mm_shuffle_ps(_mm_load_ss(&minDist), _mm_load_ss(&minDist), 0);
    cst.m_mesh = m_mesh;
    cst.m_shape = ishape;
    cst.m_earlyExit = allowPenetration;
    cst.m_overlaps = false;
    cst.m_outTriangles = triangles;

    hkAabb tmpAabb;
    const hkAabb& aabb = ishape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper wrapper;
        wrapper.m_query = &cst;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_CollideShapeTriangle(tree, &stack, &wrapper);
    }
    return cst.m_overlaps;
}
}   // namespace ns_hkgpMesh_enumerateOverlaps

// @f4 0x14194eb30  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1733
namespace ns_hkgpMesh_isConcave {

class hkgpMesh : public hkgpMeshBase
{
public:
    static hkSimdFloat32 tetrahedronVolume6(Edge edge);
    bool isConcave(Edge edge, float tolerance) const;
};

// src: PC_PDB_2019 0x14194eb30
bool hkgpMesh::isConcave(Edge edge, float eps) const
{
    return tetrahedronVolume6(edge).isLess(hkSimdFloat32::fromFloat(eps));
}
}   // namespace ns_hkgpMesh_isConcave

// @f4 0x14194eb80  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1739
namespace ns_hkgpMesh_tetrahedronVolume6 {
struct hkgpMeshBaseVertex
{
    char pad00[0x20];
    hkVector4f m_position;      // 0x20
};

struct hkgpMeshBaseTriangle
{
    char pad00[0x10];
    hkgpMeshBaseVertex* m_vertices[3];  // 0x10
    hkUint64 m_links[3];                // 0x28 (pointer + 2 tag bits)
};

namespace hkgpMeshBase
{
struct Edge
{
    hkgpMeshBaseTriangle* m_triangle;
    int m_index;
    static int prev(int i) { return (0x12 >> (i * 2)) & 3; }
};
}

class hkgpMesh
{
public:
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
};

// Havok header helper (real: ?tetrahedronVolume6@hkGeometryProcessing@@SA?AVhkSimdFloat32@@AEBVhkVector4f@@000@Z,
// out-of-line copy at 0x14182ec10 has this exact body); inlined into the target.
class hkGeometryProcessing
{
public:
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkMatrix3f m;
        m.getColumn(0).setSub(b, a);
        m.getColumn(1).setSub(c, a);
        m.getColumn(2).setSub(d, a);
        return m.getDeterminant();
    }
};

// src: PC_PDB_2019 0x14194eb80
hkSimdFloat32 hkgpMesh::tetrahedronVolume6(hkgpMeshBase::Edge edge)
{
    hkUint64 link = edge.m_triangle->m_links[edge.m_index];
    int otherIndex = (int)(link & 3);
    hkgpMeshBaseTriangle* other = (hkgpMeshBaseTriangle*)(link & ~(hkUint64)3);
    if (!other)
        return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    const hkVector4f& a = edge.m_triangle->m_vertices[edge.m_index]->m_position;
    const hkVector4f& b = other->m_vertices[otherIndex]->m_position;
    const hkVector4f& c = edge.m_triangle->m_vertices[hkgpMeshBase::Edge::prev(edge.m_index)]->m_position;
    const hkVector4f& d = other->m_vertices[hkgpMeshBase::Edge::prev(otherIndex)]->m_position;
    return hkGeometryProcessing::tetrahedronVolume6(a, b, c, d);
}
}   // namespace ns_hkgpMesh_tetrahedronVolume6

// @f4 0x14194ec30  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1750
namespace ns_hkgpMesh_createTriangle {
class hkgpMesh;
struct Payload;

struct Vertex {
    float x;
    float y;
    float z;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Triangle {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int32_t unk50;
};

Triangle* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2(void* owner);
void hkgpMesh_setPlane(void*,Payload*,Payload*,Payload*,void*,bool);

Triangle* hkgpMesh_createTriangle(hkgpMesh* owner, Vertex* a, Vertex* b, Vertex* c)
{
    Triangle* node = hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2((uint8_t*)owner + 0x28);
    node->unk50 = -1;

    uint64_t* zeroSlots = &node->unk28;
    zeroSlots[0] = 0;
    zeroSlots[1] = 0;
    zeroSlots[2] = 0;

    node->unk10 = a;
    node->unk18 = b;
    node->unk20 = c;
    hkgpMesh_setPlane(owner, (Payload*)((Vertex*)((uint8_t*)a + 0x20)), (Payload*)((Vertex*)((uint8_t*)b + 0x20)),
                  (Payload*)((Vertex*)((uint8_t*)c + 0x20)), (void*)&node->unk40, 1);
    return node;
}
}   // namespace ns_hkgpMesh_createTriangle

// @f4 0x14194ecd0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1763
namespace ns_hkgpMesh_findEdge {
struct Node {
    Node* next;
    void* prev;
    uint64_t vertices[3];
};

static inline const uint64_t* slotPtr(const Node* node, uint64_t offset)
{
    return reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(node) + 16 + offset);
}

struct Context {
    uint8_t pad00[0x30];
    Node* head;
};

struct Result {
    Node* node;
    union {
        struct {
            uint32_t index;
            uint32_t unk0c;
        } pair;
        uint64_t raw;
    } data;
};

namespace hkgpMeshBase {
struct Vertex;
struct Edge {
    void* triangle;
    uint32_t index;
    uint32_t pad;
};
}
struct hkgpMesh {
    hkgpMeshBase::Edge findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const;
};

extern "C" {
extern Result hkgpTopology_Edge_e_hkgpMeshBase;
extern uint32_t hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
}

// src: PC_PDB_2019 0x14194ecd0
hkgpMeshBase::Edge hkgpMesh::findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const
{
    const Context* context = reinterpret_cast<const Context*>(this);
    const uint64_t first = reinterpret_cast<uint64_t>(s);
    const uint64_t second = reinterpret_cast<uint64_t>(e);
    hkgpMeshBase::Edge edge;
    Result* result = reinterpret_cast<Result*>(&edge);
    for (Node* node = context->head; node; node = node->next) {
        int j = 2;
        for (int i = 0; i < 3; ++i) {
            if (node->vertices[j] == first && node->vertices[i] == second) {
                result->node = node;
                result->data.pair.index = j;
                return edge;
            }
            j = i;
        }
    }
    Result* out = result;
    uint32_t guard = hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
    Node* fallbackNode;
    if ((guard & 1u) == 0) {
        hkgpTopology_Edge_e_hkgpMeshBase.node = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.data.pair.index = 0;
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase = guard | 1u;
        fallbackNode = 0;
    } else {
        fallbackNode = hkgpTopology_Edge_e_hkgpMeshBase.node;
    }
    uint64_t cachedRaw = hkgpTopology_Edge_e_hkgpMeshBase.data.raw;
    out->node = fallbackNode;
    out->data.raw = cachedRaw;
    return edge;
}
}   // namespace ns_hkgpMesh_findEdge

// @f4 0x14194ed90  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1776
namespace ns_hkgpMesh_flipEdge {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
typedef unsigned __int64 Uid;

class hkgpMeshBase
{
public:
    class Vertex;
    class Triangle;
    struct Edge;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (vertices and links after the list item)
class hkgpMeshBase::Triangle
{
public:
    hkgpMeshBase::Triangle* m_next;
    hkgpMeshBase::Triangle* m_prev;
    hkgpMeshBase::Vertex* m_vertices[3];
    Uid m_links[3];

    hkgpMeshBase::Vertex*& vertex(int i) { return m_vertices[i]; }
    Uid& link(int i) { return m_links[i]; }
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
struct hkgpMeshBase::Edge
{
public:
    Edge(hkgpMeshBase::Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    Edge(Uid uid)
    {
        m_index = (unsigned)(uid & 3);
        m_triangle = (hkgpMeshBase::Triangle*)(uid & ~(Uid)3);
    }

    bool isValid() const { return m_triangle != 0; }

    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Edge prev() const { return Edge(m_triangle, ip2mod3(m_index)); }

    hkgpMeshBase::Vertex*& start() const { return m_triangle->vertex(m_index); }
    hkgpMeshBase::Vertex*& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
    Uid uid() const { return (Uid)m_triangle + m_index; }

    void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid())
            edge.m_triangle->link(edge.m_index) = uid();
    }

    static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
    static unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

    hkgpMeshBase::Triangle* m_triangle;
    unsigned m_index;
};

// The empty edge of Edge::null() and its initialization guard, shared with the other users of that helper,
// written out here as the compiler generates them (guard test, zero construction), because the checker
// binds only placeholders for them. The human form, with the static inside null(), does not bind to the
// shared static and guard, so it cannot be used here.
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase; // ?e@?6??removePartFromClassification@hkgpMesh@@QEAAXHAEBVhkTransformf@@PEBV2@_N@Z@4UEdge@hkgpMeshBase@@A
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpMeshBase;


// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
    struct IConvexOverlap;

    hkgpMeshBase::Edge flipEdge(hkgpMeshBase::Edge e) const;

    uint8_t unknown000[0x40];
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194ed90
hkgpMeshBase::Edge hkgpMesh::flipEdge(hkgpMeshBase::Edge e) const
{
    const hkgpMeshBase::Edge lk = e.link();
    if (lk.isValid())
    {
        const hkgpMeshBase::Edge sideA = e.next().link(); // Q14: link across the next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge sideB = e.prev().link(); // link across the previous edge, read before the first rebinding changes it
        const hkgpMeshBase::Edge farA = lk.next().link(); // Q14: link across the linked edge's next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge farB = lk.prev().link(); // link across the linked edge's previous edge, read before the first rebinding changes it
        e.start() = lk.apex();
        lk.start() = e.apex();
        e.prev().bind(lk.prev());
        e.next().bind(sideA);
        e.bind(farB);
        lk.next().bind(farA);
        lk.bind(sideB);
        return e.prev();
    }

    if ((hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1) == 0)
    {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}
}   // namespace ns_hkgpMesh_flipEdge

// @f4 0x14194f540  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1871
namespace ns_hkgpMesh_removeTriangle {
struct hkgpMeshBase
{
    struct Vertex;

    // A mesh triangle: list links, its three vertices, and for each edge the link to the neighbouring triangle's edge
    // (that triangle's address with the edge index, 0-2, in the low two bits; 0 when the edge is open).
    struct Triangle
    {
        Triangle* m_prev;           // 0x00
        Triangle* m_next;           // 0x08
        Vertex*   m_vertices[3];    // 0x10
        hkUlong   m_links[3];       // 0x28
    };

    // A triangle edge: the triangle and the edge index (0-2), decoded from a link.
    struct Edge
    {
        Edge(hkUlong link)
        {
            m_index = int(link & 3);
            m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
        }

        Triangle* m_triangle;
        int       m_index;
    };
};

// One of the mesh's element lists (hkgpAbstractMesh keeps one for vertices and one for triangles); its insides are not
// modelled here.
struct hkgpMeshList
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(hkgpMeshList* triangles, hkgpMeshBase::Triangle* triangle);   // returns a triangle to the list

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);

    hkgpMeshList m_vertices;    // 0x00
    hkgpMeshList m_triangles;   // 0x28
};

// src: PC_PDB_2019 0x14194f540
void hkgpMesh::removeTriangle(hkgpMeshBase::Triangle* t)
{
    // Unlink each edge from its neighbour, then clear the triangle's own link.
    for (int i = 0; i < 3; ++i)
    {
        hkUlong& link = t->m_links[i];
        if ((link >> 2) != 0)
        {
            hkgpMeshBase::Edge neighbour(link);
            neighbour.m_triangle->m_links[neighbour.m_index] = 0;
        }
        link = 0;
    }
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(&m_triangles, t);
}
}   // namespace ns_hkgpMesh_removeTriangle

// @f4 0x14194f5c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1880
namespace ns_hkgpMesh_sortTrianglesByArea {
// src: PC_PDB_2019 0x14194f5c0

extern const __m128 hkMath_hkSse_floatThree;  // three
extern const __m128 hkMath_hkSse_floatHalf;  // half

struct Vertex
{
    char pad00[32];
    hkVector4f m_position;
};

struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
};

class hkgpMesh
{
    char pad00[48];
    Triangle* m_firstTriangle;
public:
    void sortTrianglesByArea(float fsign);
};

// Compute length<3> with quadReciprocalSquareRoot using DAT constants directly,
// then multiply by the sign broadcast. This is hkgpMesh::sortTrianglesByArea's
// per-triangle signed area helper.
static inline hkSimdFloat32 signedTriangleArea(const Triangle* tri, const hkQuadFloat32& signQuad)
{
    hkVector4f e0;
    hkVector4f e1;
    hkVector4f n;
    e0.setSub(tri->m_vertices[1]->m_position, tri->m_vertices[0]->m_position);
    e1.setSub(tri->m_vertices[2]->m_position, tri->m_vertices[0]->m_position);
    n.setCross(e0, e1);

    // length<3>() with HK_ACC_MID (quadReciprocalSquareRoot) + HK_SQRT_SET_ZERO
    const __m128 half = hkMath_hkSse_floatHalf;
    const __m128 three = hkMath_hkSse_floatThree;
    const __m128 sq = _mm_mul_ps(n.m_quad, n.m_quad);
    const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0x00));
    const __m128 sum = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0xaa), xySum);
    const __m128 zeroMask = _mm_cmple_ps(sum, _mm_setzero_ps());
    const __m128 est = _mm_rsqrt_ps(sum);
    const __m128 estSq = _mm_mul_ps(_mm_mul_ps(est, sum), est);
    const __m128 halfEst = _mm_mul_ps(est, half);
    const __m128 refined = _mm_mul_ps(_mm_mul_ps(_mm_sub_ps(three, estSq), halfEst), sum);
    const __m128 invSqrt = _mm_andnot_ps(zeroMask, refined);
    const __m128 signedLen = _mm_mul_ps(invSqrt, signQuad);
    return hkSimdFloat32::convert(signedLen);
}

void hkgpMesh::sortTrianglesByArea(float fsign)
{
    const hkQuadFloat32 signQuad = _mm_shuffle_ps(_mm_load_ss(&fsign), _mm_load_ss(&fsign), 0);
    bool changed;
    do
    {
        changed = false;
        Triangle* cur = m_firstTriangle;
        hkSimdFloat32 curArea = signedTriangleArea(cur, signQuad);
        for (;;)
        {
            if (!cur->m_next)
                break;
            Triangle* t = cur->m_next;
            hkSimdFloat32 area = signedTriangleArea(t, signQuad);
            if (area.isGreater(curArea))
            {
                Triangle* p = t->m_prev;
                if (p)
                {
                    Triangle* a = t->m_next;
                    Triangle* b = p->m_prev;
                    if (a)
                    {
                        a->m_prev = p;
                        p->m_next = a;
                    }
                    else
                    {
                        p->m_next = 0;
                    }
                    if (b)
                    {
                        b->m_next = t;
                        t->m_prev = b;
                    }
                    else
                    {
                        m_firstTriangle = t;
                        t->m_prev = 0;
                    }
                    p->m_prev = t;
                    t->m_next = p;
                }
                changed = true;
            }
            curArea = area;
            cur = t;
        }
    } while (changed);
}
}   // namespace ns_hkgpMesh_sortTrianglesByArea

// @f4 0x14194fa10  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1934
namespace ns_hkgpMesh_projectPointOnSurface_2 {
// hkgpMesh::projectPointOnSurface (0x14194fa10); minimal class copy, only the two members used
extern const hkSimdFloat32 g_vectorfConstants_18_m128_f32_0;
class hkgpMesh
{
public:
    hkSimdFloat32 projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& p, hkVector4f& normal, hkVector4fComparison& inside) const;
};

hkSimdFloat32 hkgpMesh::projectPointOnSurface(float offset, const hkVector4f& projection, hkVector4f& point, int iterations) const
{
    hkSimdFloat32 result;
    hkVector4f normal;
    hkVector4fComparison inside;
    hkSimdFloat32 sq;
    hkSimdFloat32 off;
    off.setFromFloat(offset);
    normal.setZero();
    result.setZero();
    hkSimdFloat32 maxDist;
    maxDist = off * g_vectorfConstants_18_m128_f32_0;
    for (int i = 0; i < iterations; ++i)
    {
        sq = squaredDistanceToPoint(point, normal, inside);
        result = sq.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        result.setClamped(result, -maxDist, maxDist);
        result.setFlipSign(result, inside);
        hkSimdFloat32 delta;
        delta = off - result;
        hkVector4f t;
        t.setMul(normal, delta);
        t.mul(projection);
        hkSimdFloat32 s = t.horizontalAdd<3>();
        point.addMul(s, projection);
    }
    return result;
}
}   // namespace ns_hkgpMesh_projectPointOnSurface_2

// @f4 0x14194fb90  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1955
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_computeOffsetPoint {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase {
    struct Triangle;
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        Edge() : m_triangle(0), m_index(0) {}
        static const Edge &invalid();
    };
};
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;

inline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::invalid() {
    if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1)) {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}
class hkgpMesh : public hkgpMeshBase {
  public:
    struct Location {
        struct Region {
            int m_type;
            Edge m_feature;
            Region() : m_type(0), m_feature(Edge::invalid()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        __forceinline hkSimdFloat32 stepLength(const hkSimdFloat32 &offset,
                                               const hkSimdFloat32 &projection) const {
            return (offset - m_inside * m_squaredDistance.sqrt()) / projection;
        }
        Location() {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    void locate(const hkVector4f &, Location &, hkBool useTree) const;
    bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, int, bool) const;
};

// src: PC_PDB_2019 0x14194fb90
bool hkgpMesh::computeOffsetPoint(const hkSimdFloat32 &offset, const hkVector4f &normal, hkVector4f &point,
                                  int maxIterations, bool checkInside) const {
    const hkSimdFloat32 minimum = offset * hkSimdFloat32::fromFloat(0.99f);
    const hkSimdFloat32 minimumSquared = minimum * minimum;
    const hkSimdFloat32 maximum = offset * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
    Location location;
    hkSimdFloat32 zero;
    zero.setZero();
    bool inside = false;
    for (int i = 0; i < maxIterations; ++i) {
        locate(point, location, true);
        inside = checkInside ? (location.m_inside < zero) : false;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (location.m_squaredDistance + epsilon >= minimumSquared)
            break;
        if (i && inside)
            return false;
        hkVector4f direction = location.m_normal;
        if (direction.lengthSquared<3>().isLessEqual(epsilon) | location.m_squaredDistance.isLessEqual(epsilon))
            direction = normal;
        if (!direction.normalizeIfNotZero<3>())
            return false;
        const hkSimdFloat32 projection = direction.dot<3>(normal);
        const hkSimdFloat32 step = location.stepLength(offset, projection);
        if (projection < epsilon || step > maximum)
            break;
        point.addMul(step, normal);
    }
    const hkSimdFloat32 distance = location.m_squaredDistance.sqrt();
    point.setW(distance);
    return !inside && distance >= minimum && distance < maximum;
}
}   // namespace ns_hkgpMesh_computeOffsetPoint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141951420  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2417
namespace ns_hkgpMesh_reportBadAreaTriangle {
struct hkgpMesh;

struct hkgpMesh
{
    uint8_t pad0[0x88];
    unsigned char m_hasErrors; // +0x88
    void reportBadAreaTriangle();
};


void hkgpMesh::reportBadAreaTriangle()
{
    m_hasErrors = 1;
}
}   // namespace ns_hkgpMesh_reportBadAreaTriangle

// @f4 0x141951430  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2422
namespace ns_hkgpMesh_reportBadEdgeLength {
struct hkgpMesh;

struct hkgpMesh
{
    uint8_t pad0[0x88];
    unsigned char m_hasErrors; // +0x88
    void reportBadEdgeLength();
};


void hkgpMesh::reportBadEdgeLength()
{
    m_hasErrors = 1;
}
}   // namespace ns_hkgpMesh_reportBadEdgeLength

// @f4 0x141951440  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2427
namespace ns_hkgpMesh_reportDuplicatedEdge {
struct hkgpMesh;

struct hkgpMesh
{
    uint8_t pad0[0x88];
    unsigned char m_hasErrors; // +0x88
    void reportDuplicatedEdge();
};


void hkgpMesh::reportDuplicatedEdge()
{
    m_hasErrors = 1;
}
}   // namespace ns_hkgpMesh_reportDuplicatedEdge

// @f4 0x141951450  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2432
namespace ns_hkgpMesh_reportInvalidEdgeWinding {
struct hkgpMesh;

struct hkgpMesh
{
    uint8_t pad0[0x88];
    unsigned char m_hasErrors; // +0x88
    void reportInvalidEdgeWinding();
};


void hkgpMesh::reportInvalidEdgeWinding()
{
    m_hasErrors = 1;
}
}   // namespace ns_hkgpMesh_reportInvalidEdgeWinding

// @f4 0x141951460  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2438
namespace ns_hkgpMesh_hasValidTopology {
class hkgpMesh;
struct StringBuilder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char text[0x200];
};

extern const char str_empty_7[];

int hkgpAbstractMesh_checkTopology(void* object, bool flag);
void hkErrStream_ctor(StringBuilder* builder, char* buffer, uint32_t capacity);
StringBuilder* hkOstream_operator_shl_char_2(StringBuilder* message, const char* text);
StringBuilder* hkOstream_operator_shl_int(StringBuilder* message, int value);
int hkError_messageError(uint32_t id, char* message, const char* file, uint32_t line);
void hkErrStream_dtor(StringBuilder* builder);

bool hkgpMesh_hasValidTopology(void* object, bool raiseError)
{
    int result = hkgpAbstractMesh_checkTopology(object, true);
    if (raiseError && result)
    {
        StringBuilder ostr;
        hkErrStream_ctor(&ostr, ostr.text, 0x200);
        hkOstream_operator_shl_char_2(hkOstream_operator_shl_int(hkOstream_operator_shl_char_2(&ostr, "Invalid mesh topology ("), result), str_empty_7);
        if (hkError_messageError(0x4c5c2afa, ostr.text, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0x98a))
            __debugbreak();
        hkErrStream_dtor(&ostr);
    }
    return result == 0;
}
}   // namespace ns_hkgpMesh_hasValidTopology

// @f4 0x141951650  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2481
namespace ns_hkgpMesh_bindEdgeList {
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        uint64_t unk00;
        uint64_t unk08;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        inline hkUlong uid() const
        {
            return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index);
        }

        inline int nextIndex() const
        {
            return static_cast<int>((static_cast<hkInt64>(9) >> (m_index * 2)) & 3);
        }

        inline Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        inline Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex()];
        }
    };
};

class hkgpMesh
{
public:
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);
};

// src: PC_PDB_2019 0x141951650
void hkgpMesh::bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges)
{
    for (int i = 0; i < edges.getSize(); ++i)
    {
        for (int j = i + 1; j < edges.getSize(); ++j)
        {
            const hkgpMeshBase::Edge& ei = edges[i];
            const hkgpMeshBase::Edge& ej = edges[j];
            bool bound = false;
            if (!ej.m_triangle || (ei.start() == ej.end() && ei.end() == ej.start()))
            {
                ei.m_triangle->m_links[ei.m_index] = ej.uid();
                if (ej.m_triangle)
                {
                    ej.m_triangle->m_links[ej.m_index] = ei.uid();
                }
                bound = true;
            }
            if (bound)
            {
                edges.removeAt(j);
                edges.removeAt(i);
                --i;
                break;
            }
        }
    }
}
}   // namespace ns_hkgpMesh_bindEdgeList

// @f4 0x141953ea0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2888
namespace ns_hkgpMesh_removePartTriangles {
namespace hkgpMeshBase { struct Triangle { Triangle* m_next; uint8_t m_data[0x48]; int m_partId; }; }
class hkgpMesh {
public:
    void removeTriangle(hkgpMeshBase::Triangle* t);
    void removePartTriangles(int id);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_vertices_m_allocator_m_firstPool;
    uint64_t m_vertices_m_used;
    uint64_t unk20;
    uint64_t m_triangles_m_allocator_m_firstPool;
    hkgpMeshBase::Triangle* m_triangles;   // 30 (list head)
    uint64_t unk38;
    uint64_t m_iconvexoverlap;
    uint64_t m_trianglesTree;
    uint64_t m_randSamples_m_data;
    uint64_t unk58;
    uint64_t m_planes_m_data;
    uint64_t unk68;
    uint64_t m_planeRoots_m_data;
    uint64_t unk78;
    uint64_t m_convexHull;
    uint8_t m_hasErrors;
    bool m_hasPartIds;                     // 89
};

// src: PC_PDB_2019 0x141953ea0
void hkgpMesh::removePartTriangles(int id) {
    for (hkgpMeshBase::Triangle* t = m_triangles; t;) {
        hkgpMeshBase::Triangle* next = t->m_next;
        if (t->m_partId == id)
            removeTriangle(t);
        t = next;
    }
    m_hasPartIds = false;
}
}   // namespace ns_hkgpMesh_removePartTriangles

// @f4 0x141953f10  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2900
namespace ns_hkgpMesh_removePlaneTriangles {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* next;
        uint8_t unknown008[0x4C];
        int32_t plane;
    };
}

class hkgpMesh
{
public:
    void removeTriangle(hkgpMeshBase::Triangle* triangle);

    uint8_t unknown000[0x30];
    hkgpMeshBase::Triangle* planeTriangles;
    uint8_t unknown038[0x51];
    uint8_t m_hasPerVertexNormals;
public:
    void removePlaneTriangles(int32_t plane);
};

void hkgpMesh::removePlaneTriangles(int32_t id)
{
    hkgpMeshBase::Triangle* triangle = planeTriangles;
    if (triangle != NULL)
    {
        while (triangle != NULL)
        {
            hkgpMeshBase::Triangle* next = triangle->next;
            if (triangle->plane == id)
                removeTriangle(triangle);
            triangle = next;
        }
        m_hasPerVertexNormals = (uint8_t)triangle;
    }
    else
    {
        m_hasPerVertexNormals = 0;
    }
}
}   // namespace ns_hkgpMesh_removePlaneTriangles

// @f4 0x141953f80  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2912
void hkgpMesh_remapPlaneIndex(int64_t self,int from_id,uint32_t to_id)
{
  uint64_t *value1;
  uint64_t *triangles_m_used;

  triangles_m_used = *(uint64_t * *)&((fields::hkgpMesh *)self)->m_triangles_m_used;
  while (value1 = triangles_m_used, value1 != (uint64_t *)0x0) {
    triangles_m_used = (uint64_t *)*value1;
    if (*(int *)((int64_t)value1 + 0x54) == from_id) {
      *(uint32_t *)((int64_t)value1 + 0x54) = to_id;
    }
  }
  return;
}

// @f4 0x141953fb0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2923
namespace ns_hkgpMesh_removePartFromClassification {
extern uint32_t hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern uint64_t e_m_index_hkgpMesh;
struct Edge { uint64_t m_triangle; uint32_t m_index; };
extern Edge hkgpTopology_Edge_e_hkgpMeshBase;
extern const __m128 g_vectorfConstants_19_m128_f32_0;
extern const __m128 g_vectorfConstants_33_m128_f32_0;
extern const __m128 g_vectorfConstants_1_m128_f32_0;

__declspec(align(16)) struct Vec4
{
    float x;
    float y;
    float z;
    float w;
};

struct hkTransformf
{
    Vec4 col0;
    Vec4 col1;
    Vec4 col2;
    Vec4 col3;
};

struct VertexHolder
{
    uint8_t unk00[0x20];
    Vec4 position;
};

struct Triangle
{
    Triangle* next;
    uint8_t unk08[0x08];
    VertexHolder* vertexA;
    VertexHolder* vertexB;
    VertexHolder* vertexC;
    uint8_t unk28[0x28];
    int32_t classification;
};

struct hkgpMesh
{
    uint8_t unk00[0x30];
    Triangle* m_triangles_m_used;
    uint8_t unk38[0x51];
    uint8_t m_hasPerVertexNormals;
    void removePartFromClassification(int classification, const hkTransformf& transform, const hkgpMesh* other, bool check);
};

struct Location
{
    Vec4 field00;
    Vec4 field10;
    Vec4 field20;
    Vec4 field30;
    Vec4 field40;
    Vec4 field50;
    uint32_t field60;
    uint64_t field68;
    uint64_t field70;
};

void hkgpMesh_locate(const hkgpMesh* mesh, const Vec4& point, Location& location, bool check);
void hkgpMesh_removeTriangle(hkgpMesh* mesh, Triangle* triangle);

void hkgpMesh::removePartFromClassification(int id, const hkTransformf& transform,
                   const hkgpMesh* classifier, bool removeInside)
{
    Triangle* triangle = m_triangles_m_used;
    if (triangle != 0)
    {
        const bool input = removeInside;
        Location location;

        while (triangle != 0)
        {
            Triangle* next = triangle->next;
            if (triangle->classification == id)
            {
                VertexHolder* vertexA = triangle->vertexA;
                VertexHolder* vertexB = triangle->vertexB;
                location.field60 = 0;
                __m128 bpos = _mm_load_ps(&vertexB->position.x);
                __m128 sum = _mm_add_ps(bpos, _mm_load_ps(&vertexA->position.x));
                Vec4 c;
                _mm_store_ps(&c.x, sum);
                __m128 cpos = _mm_load_ps(&triangle->vertexC->position.x);
                __m128 centroid = _mm_mul_ps(_mm_add_ps(cpos, sum), g_vectorfConstants_19_m128_f32_0);
                uint32_t flags = hkgpTopology_Edge_local_static_guard_hkgpMeshBase;

                __m128 yv = _mm_shuffle_ps(centroid, centroid, 0x55);
                __m128 xv = _mm_shuffle_ps(centroid, centroid, 0x00);
                __m128 zv = _mm_shuffle_ps(centroid, centroid, 0xaa);
                __m128 transformed = _mm_mul_ps(yv, _mm_load_ps(&transform.col1.x));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(xv, _mm_load_ps(&transform.col0.x)));
                transformed = _mm_add_ps(transformed, _mm_mul_ps(zv, _mm_load_ps(&transform.col2.x)));
                transformed = _mm_add_ps(transformed, _mm_load_ps(&transform.col3.x));
                _mm_store_ps(&c.x, transformed);

                if ((flags & 1) == 0)
                {
                    *(uint32_t*)&e_m_index_hkgpMesh = 0;
                    hkgpTopology_Edge_local_static_guard_hkgpMeshBase = flags | 1;
                    hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
                }
                uint64_t context = hkgpTopology_Edge_e_hkgpMeshBase.m_triangle;

                __m128 constant0 = g_vectorfConstants_33_m128_f32_0;
                __m128 constant1 = g_vectorfConstants_1_m128_f32_0;
                __m128 zero = _mm_setzero_ps();
                location.field68 = context;
                uint64_t extra = e_m_index_hkgpMesh;
                _mm_store_ps(&location.field00.x, zero);
                _mm_store_ps(&location.field10.x, zero);
                _mm_store_ps(&location.field20.x, zero);
                _mm_store_ps(&location.field40.x, constant0);
                _mm_store_ps(&location.field50.x, constant1);
                location.field70 = extra;

                hkgpMesh_locate(classifier, c, location, true);

                bool less = _mm_ucomilt_ss(_mm_load_ps(&location.field50.x), zero) != 0;
                if (less == input)
                    hkgpMesh_removeTriangle(this, triangle);
            }
            triangle = next;
        }
        m_hasPerVertexNormals = 0;
        return;
    }
    m_hasPerVertexNormals = 0;
}
}   // namespace ns_hkgpMesh_removePartFromClassification

// @f4 0x141954180  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2945
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_flipPartOrientation {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void hkgpMesh_bindEdgeList(void* mesh, void* edges);

// src: RTTI and bindEdgeList signature
struct hkgpMeshBase
{
    struct Vertex;

    // src: reasoned from triangle traversal and edge adjacency
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
    };

    // src: reasoned from the stored triangle and edge index
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;

        // src: reasoned from the triangle pointer and index packed together
        hkUlong getLinkBits() const
        {
            return m_triangle->m_links[m_index];
        }

        // src: reasoned from clearing the triangle's link for this side
        void clearLink() const
        {
            m_triangle->m_links[m_index] = 0;
        }

        // src: twin hkgpConvexHullImpl edge unbind
        void unbind() const
        {
            if (getLinkBits() & ~hkUlong(3))
            {
                const hkUlong link = getLinkBits();
                Edge adjacent;
                adjacent.m_index = static_cast<int>(link) & 3;
                adjacent.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                adjacent.clearLink();
            }
            clearLink();
        }
    };
};

// src: RTTI and the mesh base layout
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
public:
    virtual ~hkgpAbstractMesh();

protected:
    // src: reasoned from the mesh's storage and intrusive lists
    hkArray<Vertex*, Allocator> m_vertexStorage;
    hkArray<Triangle*, Allocator> m_triangleStorage;
    Vertex* m_firstVertex;
    Triangle* m_firstTriangle;
    Triangle* m_lastTriangle;
};

class hkgpConvexHull;

// src: PC_PDB_2019 0x141954180
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                          hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void flipPartOrientation(int id);
    // src: PC_PDB_2019 0x141951650
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);

private:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x141954180
void hkgpMesh::flipPartOrientation(int id)
{
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    Triangle* triangle = m_firstTriangle;
    hkArrayBase<Edge> toBind;
    for (; triangle; triangle = triangle->m_next)
    {
        if (triangle->m_partId == id)
        {
            const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
            const __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
            triangle->m_plane.m_quad = _mm_xor_ps(signs, triangle->m_plane.m_quad);
            for (int index = 0; index < 3; ++index)
            {
                toBind._pushBack(hkContainerHeapAllocator::s_alloc, Edge(triangle, index));
            }
            hkMath::swap(triangle->m_vertices[0], triangle->m_vertices[1]);
        }
    }

    int index = 0;
    if (toBind.getSize() > 0)
    {
        do
        {
            const Edge& edge = toBind[index];
            edge.unbind();
            ++index;
        } while (index < toBind.getSize());
    }

    hkgpMesh_bindEdgeList(this, &toBind);
    m_hasPerVertexNormals = false;
    toBind._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
}
}   // namespace ns_hkgpMesh_flipPartOrientation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141955c00  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3252
namespace ns_hkgpMesh_checkEdgeCollapseConvex_FanEdgeCollector {
// hkgpMesh::checkEdgeCollapseConvex (0x141955c00); minimal class copy (PDB layouts: Triangle vertex ptrs at 0x10, links at 0x28; Vertex position at 0x20)
// ref: Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:21-23 (uid2ulong/ulong2uid), :54-100 (Edge next/link), hkgpTopology.inl:14,22 (ip1mod3/ip2mod3)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        char m_rest[0x48];
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }
    };
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong uid) { m_index = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); m_triangle = *(Triangle**)&uid; }
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Vertex* start() const { return m_triangle->vertex(m_index); }
        __forceinline Vertex* end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
    };
    hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const;
};

hkBool hkgpMesh::checkEdgeCollapseConvex(const FanEdgeCollector& fan, hkgpMeshBase::Edge edge) const
{
    const hkgpMeshBase::Triangle* t0 = edge.m_triangle;
    const hkgpMeshBase::Triangle* t1 = edge.link().m_triangle;
    const hkVector4f& p = edge.end()->m_position;
    for (int i = 0; i < fan.m_edges.getSize(); ++i)
    {
        hkgpMeshBase::Edge e = fan.m_edges[i];
        if (e.m_triangle == t0 || e.m_triangle == t1) continue;
        const hkVector4f& a = e.start()->m_position;
        const hkVector4f& b = e.m_triangle->vertex(hkgpMeshBase::Edge::ip1mod3(e.m_index))->m_position;
        const hkVector4f& c = e.m_triangle->vertex(hkgpMeshBase::Edge::ip2mod3(e.m_index))->m_position;
        hkVector4f e0, e1, n0, f0, f1, n1;
        e0.setSub(b, a);
        e1.setSub(c, a);
        n0.setCross(e0, e1);
        f0.setSub(b, p);
        f1.setSub(c, p);
        n1.setCross(f0, f1);
        hkSimdFloat32 z; z.setZero();
        if (n1.dot<3>(n0).isLess(z)) return false;
    }
    return true;
}
}   // namespace ns_hkgpMesh_checkEdgeCollapseConvex_FanEdgeCollector

// @f4 0x1419575d0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_CollideShapeTriangle {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_CollideShapeTriangle(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x1419575d0
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap masterQuery;
    masterQuery.query = query;
    masterQuery.earlyExit = 1;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_CollideShapeTriangle(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_CollideShapeTriangle

// @f4 0x141957720  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_SimpleCollector {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_SimpleCollector(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141957720
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap masterQuery;
    masterQuery.query = query;
    masterQuery.earlyExit = 1;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_SimpleCollector(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_SimpleCollector

// @f4 0x141957870  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:230
namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_TriangleOverlap {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot;

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

struct hkAabb {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb aabb;
};

extern "C" void hkcdTreeQueries_unary_TriangleOverlap(const void* tree, DynamicStack& stack, AabbEarlyExitWrap& wrap);

// src: PC_PDB_2019 0x141957870
void aabbOverlapsWithEarlyExit(const void* tree, const hkAabb& aabb, void* query) {
    AabbEarlyExitWrap masterQuery;
    masterQuery.query = query;
    masterQuery.earlyExit = 1;
    masterQuery.aabb = aabb;
    DynamicStack stack(64);
    hkcdTreeQueries_unary_TriangleOverlap(tree, stack, masterQuery);
}
}   // namespace ns_hkcdTreeQueries_aabbOverlapsWithEarlyExit_TriangleOverlap

// @f4 0x141957b10  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:78
namespace ns_hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkgpJobQueue_push(uint64_t, uint64_t);

void hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle(uint64_t self,uint64_t *job,uint32_t multiplicity)
{
  int64_t value1;
  uint64_t *value2;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value2 = (uint64_t *)
           ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 1) = 0xffffffff;
    *(uint32_t *)((int64_t)value2 + 0xc) = multiplicity;
    *(uint32_t *)(value2 + 3) = 0;
    *(uint32_t *)((int64_t)value2 + 0x1c) = 0x80000008;
    value2[2] = (uint64_t)(value2 + 4);
    *value2 = reinterpret_cast<uint64_t>(hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_vftable);
    value2[8] = *job;
  }
  hkgpJobQueue_push((uint64_t)(self), (uint64_t)(value2));
  return;
}
}   // namespace ns_hkgpJobQueue_appendJob_hkgpMeshInternals_ConcaveEdgeJob_Handle

// @f4 0x141957ba0  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
namespace ns_hkgpTopology_Edge_applyFan_CollapseEdgePolicy {
// hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy&) const
// src: PC_PDB_2019 0x141957ba0 (function and parameter names)
// src: PDB 1.10.155 (hkgpMeshBase::Edge, Vertex, Triangle and hkgpMesh::CollapseEdgePolicy: members and layouts; reduced stand-ins, no header of hkgpMesh ships)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology, Edge, applyFan)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, the same files (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE turnCcw() const { return (link().next()); }
        __forceinline EDGE turnCw() const { return (prev().link()); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline EDGE self() const { return (EDGE(m_triangle, m_index)); }
        __forceinline bool operator==(const EDGE& e) const { return (uid() == e.uid()); }
        __forceinline bool operator!=(const EDGE& e) const { return (uid() != e.uid()); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };};

struct hkgpMeshBase
{
    struct Vertex
    {
    };

    struct Triangle;
    struct Edge;

    struct EmptyBase
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, EmptyBase, Vertex*>
    {
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        Edge(const hkgpTopology::Uid& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* t);

    struct CollapseEdgePolicy
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            e.start() = m_vertex;
            if (m_updatePlanes)
            {
                m_mesh->updatePlane(e.triangle());
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkgpMeshBase::Vertex* m_vertex;
        bool m_updatePlanes;
    };
};

// The SDK's applyFan, the library-template body, for this instance.
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy& fnc) const
{
    hkgpMeshBase::Edge base(self());
    hkgpMeshBase::Edge curr(base);
    do
    {
        if (fnc(curr))
            curr = curr.turnCw();
        else
            return false;
    } while (curr.isValid() && (curr != base));
    if (!curr.isValid())
    {
        curr = base.turnCcw();
        while (curr.isValid())
        {
            if (fnc(curr))
                curr = curr.turnCcw();
            else
                return false;
        }
    }
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_CollapseEdgePolicy

// @f4 0x141957d00  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpTopology_Edge_applyFan_CollapseMetric {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern const hkSimdFloat32 g_vectorfConstants_35_m128_f32_0; // Float epsilon, broadcast to all lanes.

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        Vertex* m_vertices[3];
        hkUlong m_links[3]; // Adjacent triangle pointer plus its two-bit edge index.
    };

    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_previous;
    char m_attributes[0x10];
    hkVector4f m_position;
};

namespace hkgpTopology
{
template <class Derived, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef Derived MeshEdge;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong link)
    {
        m_index = int(link) & 3;
        m_triangle = linkedTriangle(link);
    }

    // Two bits per edge store the next and previous indices in a triangle.
    static int nextIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    MeshEdge inverse() const { return MeshEdge(m_triangle->m_links[m_index]); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        MeshEdge opposite = inverse();
        opposite.m_index = nextIndex(opposite.m_index);
        return opposite;
    }

    template <class Operation>
    bool applyFan(Operation& operation) const;

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*> Base;

    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong link) : Base(link) {}
};

class hkgpMesh
{
public:
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);

    struct CollapseMetric
    {
        __forceinline bool operator()(const hkgpMeshBase::Edge& edge)
        {
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            hkVector4f sideA, sideB, normal;
            {
                sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
                sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
                normal.setCross(sideA, sideB);
                hkSimdFloat32 oldArea;
                oldArea = normal.length<3>();
                m_oldArea.add(oldArea);
            }
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            // Measure the proposed collapse without leaving the vertex moved.
            const hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            hkSimdFloat32 newArea;
            newArea = normal.length<3>();
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(g_vectorfConstants_35_m128_f32_0))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };
};

// src: shared symbol map 0x141957d00
template <class Derived, class Vertex, class Triangle, class VertexHandle>
template <class Operation>
bool hkgpTopology::Edge<Derived, Vertex, Triangle, VertexHandle>::applyFan(Operation& fnc) const
{
    const MeshEdge first(m_triangle, m_index);
    MeshEdge edge = first;
    do
    {
        if (!fnc(edge))
            return false;
        edge = edge.nextAroundStart();
    } while (edge.isValid() && edge.key() != first.key());

    if (edge.isValid())
        return true;

    // At an open boundary, visit the rest of the fan in the other direction.
    for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
    {
        if (!fnc(edge))
            return false;
    }
    return true;
}

template bool hkgpMeshBase::Edge::Base::applyFan<hkgpMesh::CollapseMetric>(hkgpMesh::CollapseMetric&) const;
}   // namespace ns_hkgpTopology_Edge_applyFan_CollapseMetric
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141958150  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:103
namespace ns_hkgpTopology_Edge_applyFan_FanEdgeCollector {
namespace hkgpTopology
{
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEXREF>
    struct Edge
    {
        TRIANGLE* m_triangle;
        int m_index;

        Edge() {}
        Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        hkUlong uid() const { return (hkUlong)m_triangle + (hkUlong)(unsigned)m_index; }
        bool operator!=(const Edge& o) const { return uid() != o.uid(); }
        bool isValid() const { return m_triangle != 0; }

        EDGE link() const
        {
            EDGE e;
            const hkUlong l = m_triangle->m_links[m_index];
            e.m_index = (int)(l & 3);
            e.m_triangle = (TRIANGLE*)(l & ~(hkUlong)3);
            return e;
        }
        EDGE next() const { return EDGE(m_triangle, next(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
        EDGE turnCw() const { EDGE l = link(); l.m_index = next(l.m_index); return l; }
        EDGE turnCcw() const { return prev().link(); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;
    };
}

namespace hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
    };
    struct Triangle
    {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        hkUlong m_links[3];
    };
}

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
        void operator()(const hkgpMeshBase::Edge& e) { m_edges.pushBack(e); }
    };
}

// src: PC_PDB_2019 0x141958150
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::FanEdgeCollector>(hkgpMesh::FanEdgeCollector& fnc) const
{
    const hkgpMeshBase::Edge base(m_triangle, m_index);
    hkgpMeshBase::Edge curr = base;
    do
    {
        fnc(curr);
        curr = curr.turnCcw();
        if (!curr.isValid())
        {
            for (curr = base.turnCw(); curr.isValid(); curr = curr.turnCw())
            {
                fnc(curr);
            }
            return true;
        }
    } while (curr != base);
    return true;
}
}   // namespace ns_hkgpTopology_Edge_applyFan_FanEdgeCollector

// @f4 0x141958390  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:221
namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DynamicStoragePtr_AllPairsWrapper {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_binary_DynamicStoragePtr(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem {
    uint8_t raw[16];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141958390
void hkcdDynamicTree_binary(bool self, void* treeA, void* treeB, void* query, void* rootContextA, void* rootContextB) {
    hkLocalArray stack(0x40);
    hkcdTreeQueries_binary_DynamicStoragePtr(self, treeA, treeB, &stack, query, rootContextA, rootContextB);
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DynamicStoragePtr_AllPairsWrapper

// @f4 0x141958500  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DynamicStoragePtr_SlotPair {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct CodecRawUlong {
    hkAabb m_aabb;
    hkUlong m_parent;
    hkUlong m_children[2];

    // Only the low 32 bits of the first child distinguish branches from leaves.
    bool isInternal() const { return static_cast<hkUint32>(m_children[0]) != 0; }
};

struct DynamicStoragePtr {
    typedef CodecRawUlong Node;
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
};
template <class Storage> struct Tree : Storage {
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUlong m_root;

    struct NodeContext {
        hkAabb m_aabb;
        const typename Storage::Node *m_node;
        hkUlong m_index;
    };

    __forceinline void setContextFromSlot(NodeContext &context, hkUlong index) const {
        context.m_index = index;
        context.m_node = this->m_nodes.begin() + index;
        context.m_aabb = context.m_node->m_aabb;
    }
};
} // namespace hkcdDynamicTree

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

class hkgpMeshBase {
  public:
    struct Triangle;
};
class hkgpMesh {
  public:
    struct TrianglePair {
        hkgpMeshBase::Triangle *m_a;
        hkgpMeshBase::Triangle *m_b;
    };
};

struct TrianglePairCollector {
    hkArray<hkgpMesh::TrianglePair> &m_pairs;
    __forceinline void processLeaves(const Tree::NodeContext &a, const Tree::NodeContext &b) {
        // In a leaf the second child holds the triangle pointer.
        hkgpMesh::TrianglePair &pair = m_pairs.expandOne();
        pair.m_a = reinterpret_cast<hkgpMeshBase::Triangle *>(a.m_node->m_children[1]);
        pair.m_b = reinterpret_cast<hkgpMeshBase::Triangle *>(b.m_node->m_children[1]);
    }
};

template <class T> struct hkLocalArray : hkArray<T> {
    __forceinline void popBackUnchecked() { --this->m_size; }
    T *m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic {
    hkLocalArray<Slot> m_stack;
    __forceinline const Slot &pop() {
        // Popping a pair changes the count but leaves its two indices intact.
        const Slot &slot = m_stack.back();
        m_stack.popBackUnchecked();
        return slot;
    }
    __forceinline void push(const Slot &slot) {
        Slot &dest = m_stack.expandOne();
        hkArrayUtil::constructWithArray(&dest, 1, &slot, hkTrait::TypeIsPod());
    }
};
} // namespace hkcdTreeQueriesStacks

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class A, class B> struct SlotPair {
        hkUlong m_nodeA, m_nodeB;
    };
    template <class Q> struct BaseWrapper {
        Q &m_query;
    };
    template <class Q> struct AllPairsWrapper : BaseWrapper<Q> {
        template <class C> __forceinline hkBool32 processNodes(const C &first, const C &second) const {
            return first.m_aabb.overlaps(second.m_aabb);
        }
    };
    template <class A, class B, class Stack, class Query>
    static void binary(bool, const A &, const B &, Stack &, Query &, const typename A::NodeContext *,
                       const typename B::NodeContext *);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef Queries::SlotPair<Tree, Tree> Pair;
typedef hkcdTreeQueriesStacks::Dynamic<64, Pair> PairStack;
typedef Queries::AllPairsWrapper<TrianglePairCollector> PairQuery;

// src: PC_PDB_2019 0x141958500
template <> template <>
void Queries::binary<Tree, Tree, PairStack, PairQuery>(bool self, const Tree &treeA, const Tree &treeB,
                                                       PairStack &stackInstance, PairQuery &query,
                                                       const Tree::NodeContext *rootContextA,
                                                       const Tree::NodeContext *rootContextB) {
    if (bool((!treeA.m_root) | (!treeB.m_root)))
        return;

    const int stackBase = stackInstance.m_stack.getSize();
    Tree::NodeContext contextA, contextB;
    if (rootContextA)
        contextA = *rootContextA;
    else
        treeA.setContextFromSlot(contextA, treeA.m_root);
    if (rootContextB)
        contextB = *rootContextB;
    else
        treeB.setContextFromSlot(contextB, treeB.m_root);
    hkUlong slotA = contextA.m_index;
    hkUlong slotB = contextB.m_index;
    hkVector4Comparison upperRoot = contextB.m_aabb.m_min.lessEqual(contextA.m_aabb.m_max);
    hkVector4Comparison lowerRoot = contextA.m_aabb.m_min.lessEqual(contextB.m_aabb.m_max);
    hkVector4Comparison overlap;
    overlap.setAnd(lowerRoot, upperRoot);
    if (!self && !(overlap.allAreSet<hkVector4ComparisonMask::MASK_XYZ>() > 0))
        return;

    for (;;) {
        if (self && contextA.m_node == contextB.m_node) {
            if (contextA.m_node->isInternal()) {
                Tree::NodeContext children[2];
                treeA.setContextFromSlot(children[0], contextA.m_node->m_children[0]);
                treeA.setContextFromSlot(children[1], contextA.m_node->m_children[1]);
                Pair rr = {children[1].m_index, children[1].m_index};
                stackInstance.push(rr);
                const hkAabb left = children[0].m_aabb;
                if (left.overlaps(children[1].m_aabb) > 0) {
                    Pair lr = {children[0].m_index, children[1].m_index};
                    stackInstance.push(lr);
                }
                slotA = children[0].m_index;
                slotB = children[0].m_index;
                contextA = children[0];
                contextB = children[0];
                continue;
            }
        } else if (contextA.m_node->isInternal()) {
            Tree::NodeContext childrenA[2];
            treeA.setContextFromSlot(childrenA[0], contextA.m_node->m_children[0]);
            treeA.setContextFromSlot(childrenA[1], contextA.m_node->m_children[1]);
            if (contextB.m_node->isInternal()) {
                Tree::NodeContext childrenB[2];
                treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
                treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
                hkVector4Comparison lower00 = childrenA[0].m_aabb.m_min.lessEqual(childrenB[0].m_aabb.m_max);
                hkVector4Comparison upper00 = childrenB[0].m_aabb.m_min.lessEqual(childrenA[0].m_aabb.m_max);
                hkVector4Comparison overlap00;
                overlap00.setAnd(lower00, upper00);
                hkBool32 c00 = overlap00.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkVector4Comparison lower01 = childrenA[0].m_aabb.m_min.lessEqual(childrenB[1].m_aabb.m_max);
                hkVector4Comparison upper01 = childrenB[1].m_aabb.m_min.lessEqual(childrenA[0].m_aabb.m_max);
                hkVector4Comparison overlap01;
                overlap01.setAnd(lower01, upper01);
                hkBool32 c01 = overlap01.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkBool32 c10 = query.processNodes(childrenA[1], childrenB[0]);
                hkBool32 c11 = query.processNodes(childrenA[1], childrenB[1]);
                if (c11 > 0) {
                    Pair p11 = {childrenA[1].m_index, childrenB[1].m_index};
                    stackInstance.push(p11);
                }
                if (c10 > 0) {
                    Pair p10 = {childrenA[1].m_index, childrenB[0].m_index};
                    stackInstance.push(p10);
                }
                if (c01) {
                    Pair p01 = {childrenA[0].m_index, childrenB[1].m_index};
                    stackInstance.push(p01);
                }
                if (c00) {
                    Pair p00 = {childrenA[0].m_index, childrenB[0].m_index};
                    stackInstance.push(p00);
                }
            } else {
                const hkAabb boundsB = contextB.m_aabb;
                const hkAabb leftBoundsA = childrenA[0].m_aabb;
                hkVector4Comparison lower0 = leftBoundsA.m_min.lessEqual(boundsB.m_max);
                hkVector4Comparison upper0 = boundsB.m_min.lessEqual(leftBoundsA.m_max);
                hkVector4Comparison overlap0;
                overlap0.setAnd(lower0, upper0);
                hkBool32 c0 = overlap0.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                hkVector4Comparison lower1 = childrenA[1].m_aabb.m_min.lessEqual(boundsB.m_max);
                hkVector4Comparison upper1 = boundsB.m_min.lessEqual(childrenA[1].m_aabb.m_max);
                hkVector4Comparison overlap1;
                overlap1.setAnd(lower1, upper1);
                hkBool32 c1 = overlap1.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
                if (c1 > 0) {
                    Pair p1 = {childrenA[1].m_index, slotB};
                    stackInstance.push(p1);
                }
                if (c0 > 0) {
                    Pair p0 = {childrenA[0].m_index, slotB};
                    stackInstance.push(p0);
                }
            }
        } else if (contextB.m_node->isInternal()) {
            Tree::NodeContext childrenB[2];
            treeB.setContextFromSlot(childrenB[0], contextB.m_node->m_children[0]);
            treeB.setContextFromSlot(childrenB[1], contextB.m_node->m_children[1]);
            hkBool32 c0 = query.processNodes(contextA, childrenB[0]);
            hkBool32 c1 = query.processNodes(contextA, childrenB[1]);
            if (c1 > 0) {
                Pair p1 = {slotA, childrenB[1].m_index};
                stackInstance.push(p1);
            }
            if (c0 > 0) {
                Pair p0 = {slotA, childrenB[0].m_index};
                stackInstance.push(p0);
            }
        } else {
            query.m_query.processLeaves(contextA, contextB);
        }
        if (stackInstance.m_stack.getSize() <= stackBase)
            break;
        const Pair &pair = stackInstance.pop();
        slotA = pair.m_nodeA;
        slotB = pair.m_nodeB;
        treeA.setContextFromSlot(contextA, slotA);
        treeB.setContextFromSlot(contextB, slotB);
    }
}
}   // namespace ns_hkcdTreeQueries_binary_hkcdDynamicTree_DynamicStoragePtr_SlotPair
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141959c60  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
namespace hkTrait { template <int N> struct TraitBool {}; }
struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x141959c60
template <>
void hkArrayUtil::destruct<EdgeArray>(EdgeArray* t, int n, hkTrait::TraitBool<0>) {
    for (int64_t i = n - 1; i >= 0; --i)
        t[i].~EdgeArray();
}
}   // namespace ns_hkArrayUtil_destruct_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator

// @f4 0x141959ce0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkgpTriangulatorBase {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct_hkgpTriangulatorBase(ItemList* t, uint32_t n)
{
    for (int index = (int)n - 1; index >= 0; --index) {
        ItemList& list = t[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->bufFree(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkgpTriangulatorBase

// @f4 0x141959d60  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkgpMesh {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct_hkgpMesh(ItemList* t, uint32_t n)
{
    hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    for (int index = (int)n - 1; index >= 0; --index) {
        ItemList& list = t[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            allocator->bufFree(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkgpMesh

// @f4 0x141959de0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkgpMeshInternals {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct VertexPointer
{
	char m_pad[16];
};


namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141959de0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<hkArray<VertexPointer, hkContainerHeapAllocator> >(
	hkArray<VertexPointer, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkgpMeshInternals

// @f4 0x14195a260  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:170
namespace ns_hkgpMesh_floodFill {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct hkgpMesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles_m_used;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open or material boundaries.
// src: PC_PDB_2019 0x14195a260
int32_t hkgpMesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles_m_used; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles_m_used; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1 && !e.isMaterialBoundary()) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFill

// @f4 0x14195a550  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:170
namespace ns_hkgpMesh_floodFill_hkgpMesh_FloodFillDetachedPartsPolicy {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void __fastcall hkArrayUtil_reserveMore(void* alloc, void* arr, int32_t elemSize);
}

struct EdgeArray {
    Edge* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline EdgeArray()
        : m_data(0), m_size(0), m_capacityAndFlags(static_cast<int32_t>(0x80000000u)) {}

    __forceinline ~EdgeArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Edge)));
        }
    }

    __forceinline void pushBack(const Edge& e) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int32_t>(sizeof(Edge)));
        }
        new (&m_data[m_size]) Edge(e);
        ++m_size;
    }
};

struct hkgpMesh {
    uint8_t pad00[0x30];
    Triangle* m_triangles_m_used;

    int32_t floodFill();
};

// Flood-fills connected mesh triangle components separated by open edges.
// src: PC_PDB_2019 0x14195a550
int32_t hkgpMesh::floodFill() {
    int32_t numParts = 0;
    for (Triangle* t = m_triangles_m_used; t; t = t->m_next) {
        t->SetPart(-1);
    }
    EdgeArray stack;
    for (Triangle* t = m_triangles_m_used; t; t = t->m_next) {
        if (t->GetPart() == -1) {
            stack.m_size = 0;
            stack.pushBack(Edge(t, 0));
            stack.pushBack(Edge(t, 1));
            stack.pushBack(Edge(t, 2));
            t->SetPart(numParts++);
            do {
                Edge e = stack.m_data[stack.m_size - 1];
                Edge l = e.link();
                --stack.m_size;
                if (l.m_triangle && l.m_triangle->GetPart() == -1) {
                    l.m_triangle->SetPart(numParts - 1);
                    stack.pushBack(l.next());
                    stack.pushBack(l.prev());
                }
            } while (stack.m_size != 0);
        }
    }
    return numParts;
}
}   // namespace ns_hkgpMesh_floodFill_hkgpMesh_FloodFillDetachedPartsPolicy

// @f4 0x14195cb10  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_hkgpMeshBase_Triangle {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14195cb10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkgpMeshBase_Triangle(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkgpMeshBase_Triangle

// @f4 0x14195cb60  Havok/common/base/memory/router/hkMemoryRouter.h:370
namespace ns_hkAllocateStack_Tree {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_Tree(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 16);
}
}   // namespace ns_hkAllocateStack_Tree

// @f4 0x14195cbb0  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_hkgpMeshBase_Triangle {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkgpMeshBase { public: struct Triangle { uint64_t data[14]; }; };
template <typename T> void hkDeallocateStack(T* p, int n);

// src: PC_PDB_2019 0x14195cbb0
template <>
void hkDeallocateStack<hkgpMeshBase::Triangle*>(hkgpMeshBase::Triangle** p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(hkgpMeshBase::Triangle*)) + 127) & ~127);
}
}   // namespace ns_hkDeallocateStack_hkgpMeshBase_Triangle

// @f4 0x14195cc20  Havok/common/base/memory/router/hkMemoryRouter.h:383
namespace ns_hkDeallocateStack_DynamicStoragePtr {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree


struct Element {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x14195cc20 (hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_DynamicStoragePtr(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_DynamicStoragePtr

// @f4 0x14195d0e0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_CollideShapeTriangle {
extern float real_358637bd;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* hkgpMesh_TriangleShape_vftable[];

// src: RTTI

void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct Triangle
{
    uint8_t unk00[0x40];
    float direction[4];
};

struct CodecRawUlong
{
    uint8_t unk00[0x30];
    Triangle* shape;
};

struct Leaf
{
    uint8_t unk00[0x20];
    CodecRawUlong* shapeInfo;
};

struct ShapeArray
{
    Triangle** data;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct IConvexShape
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(const float* axis, float* result) = 0;
};

struct IConvexOverlap
{
    virtual void unk00() = 0;
    virtual float unk08(void* context, const void* info, uint8_t flag) = 0;
};

struct CollideShapeTriangle
{
    float aabbMin[4];
    IConvexOverlap* m_ioverlap;
    IConvexShape* m_shape;
    ShapeArray* m_triangles;
    uint8_t m_overlapping;
    uint8_t m_allowPenetration;
};

struct Query
{
    CollideShapeTriangle* collider;
    int32_t status;
};

struct TriangleInfo
{
    void** vtable;
    Triangle* shape;
};

static inline __m128 Dot4(const float* direction, const __m128& result)
{
    __m128 dir = _mm_load_ps(direction);
    __m128 prod = _mm_mul_ps(dir, result);
    __m128 high = _mm_unpackhi_ps(prod, _mm_load_ps(direction));
    prod = _mm_shuffle_ps(prod, high, 0xc4);
    __m128 sum = _mm_shuffle_ps(prod, prod, 0x4e);
    sum = _mm_add_ps(sum, prod);
    __m128 paired = _mm_shuffle_ps(sum, sum, 0xb1);
    return _mm_add_ps(paired, sum);
}

// src: PC_PDB_2019 0x14195d0e0
void hkcdDynamicTree_Tree_processLeaf_CollideShapeTriangle(void* tree, Query* query, Leaf* leaf)
{
    __m128 axisVec;
    __m128 negAxisVec;
    __m128 result;
    __m128 tolerance;
    __m128 negTolerance;
    TriangleInfo info;
    CollideShapeTriangle* collider;
    Triangle* shape;
    IConvexShape* provider;

    if (query->status == 0)
        goto setZero;

    collider = query->collider;
    shape = leaf->shapeInfo->shape;
    provider = (&collider->m_shape)[0];

    {
        __m128 dir = _mm_load_ps(shape->direction);
        _mm_store_si128((__m128i*)&axisVec, _mm_castps_si128(dir));
        __m128i bits = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 sign = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
        _mm_store_ps((float*)&negAxisVec, _mm_xor_ps(_mm_load_ps(shape->direction), sign));
    }

    {
        float epsilon;
        (&epsilon)[0] = real_358637bd;
        __m128 eps = _mm_load_ss(&epsilon);
        __m128 negAabb = _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(collider->aabbMin));
        tolerance = _mm_max_ps(_mm_shuffle_ps(eps, eps, 0), negAabb);
    }

    provider->unk10((float*)&axisVec, (float*)&result);
    if (_mm_ucomilt_ss(Dot4(shape->direction, result), tolerance))
        goto setOne;

    collider->m_shape->unk10((float*)&negAxisVec, (float*)&result);
    negTolerance = _mm_sub_ps(_mm_setzero_ps(), tolerance);
    if (_mm_ucomigt_ss(Dot4(shape->direction, result), negTolerance))
        goto setOne;

    {
        IConvexOverlap* handler = collider->m_ioverlap;
        uint8_t flag = collider->m_allowPenetration;
        void* context = (&collider->m_shape)[0];
        void** vtable = &hkgpMesh_TriangleShape_vftable[0];
        info.vtable = vtable;
        info.shape = shape;
        float distance = handler->unk08(context, &info, flag);
        __m128 broadcast = _mm_load_ss(&distance);
        broadcast = _mm_shuffle_ps(broadcast, broadcast, 0);
        if (_mm_ucomigt_ss(broadcast, *(const __m128*)collider->aabbMin))
            goto setOne;
    }

    collider->m_overlapping = 1;
    {
        ShapeArray* array = collider->m_triangles;
        if (array == 0)
            goto setZero;
        if ((uint32_t)array->count == (array->capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(*(hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc, array, 8);
        array->data[array->count] = shape;
        ++array->count;
    }
setOne:
    query->status = 1;
    return;
setZero:
    query->status = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_CollideShapeTriangle

// @f4 0x14195d2a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_SimpleCollector {
struct Object;
struct SimpleCollector;
struct Object3;
struct CodecRawUlong;
struct Object5;

struct Object
{
    SimpleCollector* m0; // +0x0
    unsigned int m8; // +0x8
};

struct SimpleCollector
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mc; // +0xc
};

struct Object3
{
    char pad0[0x20];
    CodecRawUlong* m20; // +0x20
};

struct CodecRawUlong
{
    char pad0[0x30];
    void* volatile m30; // +0x30
};

struct Object5
{
    void* m0; // +0x0
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, void*, int) throw();

void hkcdDynamicTree_Tree_processLeaf_hkgpMeshInternals(void* apArg1, Object* q, Object3* leaf)
{
    if (q->m8)
    {
        CodecRawUlong* value5 = leaf->m20;
        SimpleCollector* value4 = q->m0;
        if (value4->m8 == (0x3fffffff & value4->mc))
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, value4, 8);
        }
        Object5* slot = (Object5*)((uint8_t*)value4->m0 + (__int64)value4->m8 * 8);
        slot->m0 = value5->m30;
        ++value4->m8;
        q->m8 = 1;
        return;
    }
    q->m8 = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_SimpleCollector

// @f4 0x14195d320  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
namespace ns_hkcdDynamicTree_Tree_processLeaf_TriangleOverlap {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct TriangleOverlap
{
    unsigned int m_result;
    unsigned int pad;
    hkVector4f m_tri[3];
};

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

struct Wrapper
{
    TriangleOverlap* m_base;
    unsigned int m_continue;
};

struct Tree
{
    void processLeaf(Wrapper& q, const NodeContext& leaf) const;
};

// src: PC_PDB_2019 0x14195d320
void Tree::processLeaf(Wrapper& q, const NodeContext& leaf) const
{
    if (q.m_continue)
    {
        const Triangle* t = leaf.m_node->tri;
        hkVector4f tri[3];
        tri[0] = t->v0->pos;
        tri[1] = t->v1->pos;
        tri[2] = t->v2->pos;
        TriangleOverlap* base = q.m_base;
        base->m_result |= hkcdIntersectTriangleTriangle(base->m_tri, tri);
        if (!base->m_result)
        {
            q.m_continue = 1;
            return;
        }
    }
    q.m_continue = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_TriangleOverlap

// @f4 0x14195d3a0  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.inl:1682
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_processLeaf_ClosestFromPointWrapper {
// hkcdDynamicTree::Tree<DynamicStoragePtr>::processLeaf<ClosestFromPointWrapper<NearestFeaturePolicy>> (hkgpMesh.cpp):
// the tree hands a leaf to the closest-from-point wrapper, which runs the nearest-triangle policy on it.
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
        }

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d3a0
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy> >(
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>& q, const NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_ClosestFromPointWrapper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d620  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_SimpleCollector {
// Copies one value into each of n slots.
template <typename T>
inline void construct(T* t, int n, const T& tcopy)
{
    for (int i = 0; i < n; ++i) {
        t[i] = tcopy;
    }
}

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

// Growable array of leaf keys.
struct LeafArray
{
    hkUlong* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(const hkUlong& t)
    {
        if (m_size == (m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil_reserveMore(*reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc), this, sizeof(hkUlong));
        }
        construct(m_data + m_size, 1, t);
        m_size++;
    }
};

struct Collector
{
    LeafArray m_leaves;

    bool processLeaf(const hkUlong& leaf)
    {
        m_leaves.pushBack(leaf);
        return true;
    }
};

struct Node
{
    float m_aabb[8];
    hkUlong m_parent;
    hkUlong m_children[2];
};

struct Object
{
    void* m_storage[3];
    unsigned int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};

struct Stack;

struct Query
{
    Collector* m_collector;
    unsigned int m_continue;
    float m_aabb[8];
};

struct NodeContext
{
    float m_aabb[8];
    const Node* m_node;
    hkUlong m_index;
};

// Adds a leaf's key to the collector while the query has not been told to stop.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_SimpleCollector(const Object& tree, Stack&, Query& query,
                   const NodeContext& context)
{
    query.m_continue = (query.m_continue && query.m_collector->processLeaf(context.m_node->m_children[1])) ? 1 : 0;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_SimpleCollector

// @f4 0x14195d6a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_TriangleOverlap {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

// src: PDB 1.10.155
__declspec(align(16)) class TriangleOverlap
{
public:
	unsigned int m_found;
	char pad0[0xC];
	hkVector4f m_vertices[3];
};

// src: PDB 1.10.155
class AabbOverlapsWithEarlyExitWrapper
{
public:
	TriangleOverlap* m_query;
	unsigned int m_continue;
	char pad0[4];
	char m_aabb[0x20];
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,AabbOverlapsWithEarlyExitWrapper>
// src: PC_PDB_2019 0x14195d6a0
// Visits one leaf triangle and keeps searching while no triangle has been found yet.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_TriangleOverlap(const void* tree, void* stack, AabbOverlapsWithEarlyExitWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	if (query->m_continue != 0)
	{
		TriangleOverlap* overlap = query->m_query;
		hkgpMeshBase_Triangle* triangle = context->m_node->m_children[1];
		hkVector4f triangleB[3];
		hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
		triangleB[0] = vertex->m_position;
		vertex = triangle->m_vertices[1];
		triangleB[1] = vertex->m_position;
		vertex = triangle->m_vertices[2];
		triangleB[2] = vertex->m_position;

		unsigned int hit = hkcdIntersectTriangleTriangle(overlap->m_vertices, triangleB);
		overlap->m_found |= hit;
		if (overlap->m_found == 0)
		{
			query->m_continue = 1;
			return;
		}
	}

	query->m_continue = 0;
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_TriangleOverlap

// @f4 0x14195d720  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_ClosestFromPointWrapper {
__declspec(align(16)) class hkVector4f
{
public:
	__m128 m_quad;
};

__declspec(align(16)) class hkSimdFloat32
{
public:
	__m128 m_real;
};

__declspec(align(16)) class hkgpMeshBase_Vertex
{
public:
	char pad0[0x20];
	hkVector4f m_position;
};

class hkgpMeshBase_Triangle
{
public:
	char pad0[0x10];
	hkgpMeshBase_Vertex* m_vertices[3];
};

class CodecRawUlong
{
public:
	char pad0[0x28];
	hkgpMeshBase_Triangle* m_children[2];
};

class hkcdDynamicTree_NodeContext
{
public:
	char m_aabb[0x20];
	const CodecRawUlong* m_node;
	unsigned __int64 m_index;
};

__declspec(align(16)) class NearestFeaturePolicy
{
public:
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase_Triangle* m_nearestTriangle;
};

__declspec(align(16)) class ClosestFromPointWrapper
{
public:
	NearestFeaturePolicy* m_query;
	char pad0[8];
	hkVector4f m_point;
	hkSimdFloat32 m_distanceSquared;
	int m_selectResult;
};

extern "C" void hkGeometryProcessing_squaredDistanceFromPointToTriangle(hkSimdFloat32& result, const hkVector4f& p0, const hkVector4f& p1, const hkVector4f& p2, const hkVector4f& p3, hkVector4f& p4, hkVector4f* p5);

__declspec(align(16)) struct LeafFrame
{
	hkVector4f normal;
	hkVector4f coordinates;
	hkVector4f a;
	hkVector4f b;
	hkVector4f c;
};

// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline::processLeaf<Tree,Stack,ClosestFromPointWrapper> // src: PC_PDB_2019 0x14195d720
// Visits one leaf triangle and keeps it when it is closer than the current best.
void hkcdTreeQueries_UnaryTrampoline_processLeaf_ClosestFromPointWrapper(const void* tree, void* stack, ClosestFromPointWrapper* query, const hkcdDynamicTree_NodeContext* context)
{
	(void)tree;
	(void)stack;

	NearestFeaturePolicy* policy = query->m_query;
	hkgpMeshBase_Triangle* __restrict triangle = context->m_node->m_children[1];
	LeafFrame frame;
	hkSimdFloat32 distance;

	hkgpMeshBase_Vertex* vertex = triangle->m_vertices[0];
	frame.a = vertex->m_position;
	vertex = triangle->m_vertices[1];
	frame.b = vertex->m_position;
	vertex = triangle->m_vertices[2];
	frame.c = vertex->m_position;

	hkGeometryProcessing_squaredDistanceFromPointToTriangle(distance, query->m_point, frame.a, frame.b, frame.c, frame.normal, &frame.coordinates);

	if (_mm_ucomilt_ss(distance.m_real, query->m_distanceSquared.m_real))
	{
		__m128 coordinates = frame.coordinates.m_quad;
		query->m_distanceSquared.m_real = distance.m_real;
		__m128 normal = frame.normal.m_quad;
		policy->m_nearestTriangle = triangle;
		policy->m_normal.m_quad = normal;
		policy->m_coordinates.m_quad = coordinates;
	}
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_ClosestFromPointWrapper

// @f4 0x14195d9a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:539
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_SimpleCollector {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct Node { uint8_t m_aabb[0x20]; uint64_t m_parent; uint64_t m_child; void* m_data; };   // data 30
    struct NodeContext { uint8_t m_aabb[0x20]; const Node* m_node; unsigned m_index; };          // node 20
};
}
namespace hkcdTreeQueriesStacks { struct Dynamic {}; }
namespace hkgpMeshInternals {
struct SimpleCollector {
    template <class NODE> bool processLeaf(const NODE* node) { m_hits.pushBack(node->m_data); return true; }
    hkArray<void*, hkContainerHeapAllocator> m_hits;
};
}
template <class STACK, int SIZE, int FLAGS>
class hkcdTreeQueries {
public:
    template <class QUERY>
    struct AabbOverlapsWithEarlyExitWrapper {
        template <class NODE> void processLeaf(const NODE& leaf);
        QUERY* m_query;     // 00
        int m_continue;     // 08
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> Wrap;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext DNodeCtx;

// src: PC_PDB_2019 0x14195d9a0
template <>
template <>
template <>
void Wrap::processLeaf<DNodeCtx>(const DNodeCtx& leaf) {
    m_continue = m_continue && m_query->processLeaf(leaf.m_node);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_SimpleCollector

// @f4 0x14195da20  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:539
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_TriangleOverlap {
// src: PC_PDB_2019 0x14195da20

class __declspec(align(16)) hkVector4f {
public:
    __m128 m_vec;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&triangleA)[3], const hkVector4f (&triangleB)[3]);

struct VertexHolder {
    unsigned char m_padding[0x20];
    hkVector4f m_vertex;
};

struct ShapeVertexRefs {
    unsigned char m_padding[0x10];
    const VertexHolder* m_vertex0;
    const VertexHolder* m_vertex1;
    const VertexHolder* m_vertex2;
};

struct CodecRawUlong {
    unsigned char m_padding[0x30];
    ShapeVertexRefs* m_shape;
};

struct NodeContext {
    unsigned char m_aabb[0x20];
    CodecRawUlong* m_node;
};

struct TriangleOverlap {
    unsigned int m_result;
    unsigned char m_padding[12];
    hkVector4f m_triangle[3];
};

struct QueryWrapper {
    TriangleOverlap* m_overlap;
    unsigned int m_continue;
};

void hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMeshInternals(QueryWrapper* self, const NodeContext& leaf)
{
    if (self->m_continue)
    {
        TriangleOverlap* overlap = self->m_overlap;
        ShapeVertexRefs* refs = leaf.m_node->m_shape;

        hkVector4f triangle[3];
        triangle[0] = refs->m_vertex0->m_vertex;
        triangle[1] = refs->m_vertex1->m_vertex;
        triangle[2] = refs->m_vertex2->m_vertex;

        const unsigned int result = hkcdIntersectTriangleTriangle(overlap->m_triangle, triangle);
        overlap->m_result |= result;
        if (overlap->m_result == 0)
        {
            self->m_continue = 1;
            return;
        }
    }
    self->m_continue = 0;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_TriangleOverlap

// @f4 0x14195daa0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1193
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_ClosestFromPointWrapper_processLeaf {
// hkcdTreeQueries<Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<NodeContext> (hkgpMesh.cpp):
// forwards a leaf to the nearest-triangle policy with the wrapper's point and running squared distance.
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195daa0
template <>
template <>
template <>
void hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
}
}   // namespace ns_hkcdTreeQueries_ClosestFromPointWrapper_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195db60  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:378
namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hkcdDynamicTree {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_BinaryTrampoline_processLeaves_hkcdDynamicTree(uint64_t self,uint64_t treeA,uint64_t treeB,uint64_t argument4,uint64_t * query,int64_t contextA,int64_t contextB)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*query;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(contextA + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(contextB + 0x20) + 0x30);
  return;
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hkcdDynamicTree

// @f4 0x14195dbd0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1265
namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_TrianglePairCollector {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

void hkcdTreeQueries_AllPairsWrapper_processLeaves_TrianglePairCollector(uint64_t *self,int64_t leafA,int64_t leafB)
{
  int64_t *value1;
  uint64_t *value2;

  value1 = *(int64_t **)*self;
  if (*(uint32_t *)(value1 + 1) == (*(uint32_t *)((int64_t)value1 + 0xc) & 0x3fffffff)) {
    hkArrayUtil_reserveMore((uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(value1), (uint64_t)(0x10));
  }
  value2 = (uint64_t *)((int64_t)(int)value1[1] * 0x10 + *value1);
  *(int *)(value1 + 1) = (int)value1[1] + 1;
  *value2 = *(uint64_t *)(*(int64_t *)(leafA + 0x20) + 0x30);
  value2[1] = *(uint64_t *)(*(int64_t *)(leafB + 0x20) + 0x30);
  return;
}
}   // namespace ns_hkcdTreeQueries_AllPairsWrapper_processLeaves_TrianglePairCollector

// @f4 0x14195dd90  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkgpMeshBase_Triangle_hkgpMesh_SortByArea {
class hkgpMeshBase {
public:
    struct Triangle;
};

class hkgpMesh {
public:
    struct SortByArea {};
};

namespace hkAlgorithm {

template <class T, class Compare>
void quickSortRecursive(T* pArr, int lb, int ub, Compare cmpLess);

template <class T, class Compare>
void quickSort(T* pArr, int iSize, Compare cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

} // namespace hkAlgorithm

// src: PC_PDB_2019 0x14195dd90
template void hkAlgorithm::quickSort<hkgpMeshBase::Triangle*, hkgpMesh::SortByArea>(
    hkgpMeshBase::Triangle** pArr, int iSize, hkgpMesh::SortByArea cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkgpMeshBase_Triangle_hkgpMesh_SortByArea

// @f4 0x14195ddb0  Havok/common/base/algorithm/sort/hkSort.inl:143
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x14195ddb0
void hkAlgorithm_quickSort_hkgpMesh_hkgpMeshInternals_CompareSetSize(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize(apData, 0, count - 1, less);
}

// @f4 0x14195ddd0  Havok/common/base/algorithm/sort/hkSort.inl:92
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkAlgorithm_quickSortRecursive_hkgpMeshBase_Triangle_hkgpMesh_SortByArea {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_originalPosition;
    hkVector4f m_position;
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];

    __forceinline hkSimdFloat32 twiceArea() const
    {
        const Vertex* origin = m_vertices[0];
        const Vertex* second = m_vertices[1];
        const Vertex* third = m_vertices[2];
        hkVector4f edgeA;
        hkVector4f edgeB;
        edgeA.setSub(second->m_position, origin->m_position);
        edgeB.setSub(third->m_position, origin->m_position);
        hkVector4f normal;
        normal.setCross(edgeA, edgeB);
        return normal.length<3>();
    }
};

class hkgpMesh : public hkgpMeshBase
{
public:
    struct SortByArea
    {
        __forceinline bool operator()(const Triangle* left, const Triangle* right) const
        {
            const hkSimdFloat32 rightArea = right->twiceArea();
            const hkSimdFloat32 leftArea = left->twiceArea();
            return leftArea.isGreater(rightArea) != 0;
        }
    };
};

namespace hkAlgorithm
{
// src: PC_PDB_2019 0x14195ddd0
template <typename T, typename Compare>
void quickSortRecursive(T* pArr, int d, int h, Compare cmpLess)
{
sortPartition:
    {
        int right = h;
        const int middle = (d + h) >> 1;
        int left = d;
        const T pivot = pArr[middle];

        do
        {
            while (cmpLess(pArr[left], pivot))
                ++left;
            while (cmpLess(pivot, pArr[right]))
                --right;

            if (right < left)
                break;
            if (right != left)
                hkMath::swap(pArr[right], pArr[left]);
            --right;
            ++left;
        } while (left <= right);

        if (d < right)
            quickSortRecursive(pArr, d, right, cmpLess);
        if (left >= h)
            return;
        d = left;
        goto sortPartition;
    }
}

template void quickSortRecursive(hkgpMeshBase::Triangle**, int, int, hkgpMesh::SortByArea);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpMeshBase_Triangle_hkgpMesh_SortByArea
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14195e2c0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize {
// src: PC_PDB_2019 0x14195e2c0

class hkgpMesh
{
public:
	void* m_pad0[6];                    // 0x00: base-class state
	void* m_verticesData;               // 0x30
	int m_verticesSize;                 // 0x38: number of vertices in the set
	unsigned int m_verticesCapacity;    // 0x3c
	int getNumVertices() const { return m_verticesSize; }
};

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(const hkgpMesh* a, const hkgpMesh* b) const
		{
			return a->getNumVertices() < b->getNumVertices();
		}
	};
}

namespace hkAlgorithm
{
	// Hoare partition of pArr[d..h]: the lower part is recursed into, the upper part is
	// handled by the loop, which restarts at the pivot of the remaining range.
	template<typename T, typename LESS>
	void quickSortRecursive(T* pArr, int d, int h, LESS cmpLess)
	{
		int i, j;
		T pivot;
	loop:
		j = h;
		pivot = pArr[(d + h) >> 1];
		i = d;
		do
		{
			while (cmpLess(pArr[i], pivot))
				i++;
			while (cmpLess(pivot, pArr[j]))
				j--;
			if (j >= i)
			{
				if (j != i)
				{
					T tmp = pArr[j];
					pArr[j] = pArr[i];
					pArr[i] = tmp;
				}
				j--;
				i++;
			}
		} while (i <= j);
		if (d < j)
			quickSortRecursive(pArr, d, j, cmpLess);
		if (i >= h)
			return;
		d = i;
		goto loop;
	}

	template void quickSortRecursive<hkgpMesh*, hkgpMeshInternals::CompareSetSize>(hkgpMesh** pArr, int d, int h, hkgpMeshInternals::CompareSetSize cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpMesh_hkgpMeshInternals_CompareSetSize

// @f4 0x14195e3a0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:2316
namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData {
struct TriangulatorTriangle;

// A half-edge: a triangle and the index (0-2) of the edge within it.
struct TriangulatorEdge
{
    TriangulatorEdge() {}
    TriangulatorEdge(TriangulatorTriangle* apTriangle, int aIndex) : m_triangle(apTriangle), m_index(aIndex) {}

    uintptr_t linkValue() const;
    bool isNaked() const { return (linkValue() & ~uintptr_t(3)) == 0; }
    TriangulatorEdge link() const
    {
        const uintptr_t value = linkValue();
        TriangulatorEdge twin;
        twin.m_index = static_cast<int>(value & 3);
        twin.m_triangle = reinterpret_cast<TriangulatorTriangle*>(value & ~uintptr_t(3));
        return twin;
    }

    TriangulatorTriangle* m_triangle;
    int m_index;
};

// Each link packs the neighbouring triangle pointer with the neighbour's edge index in the low two bits.
struct TriangulatorTriangle
{
    void* m_vertices[3];
    TriangulatorTriangle* m_next;
    TriangulatorTriangle* m_prev;
    uintptr_t m_links[3];
};

inline uintptr_t TriangulatorEdge::linkValue() const { return m_triangle->m_links[m_index]; }

struct DefaultEdgeData
{
    uint64_t m_values[4];
};

struct Triangulator
{
    void hkgpTriangulatorType_setEdgeData(const TriangulatorEdge& arEdge, const DefaultEdgeData& arData);
};

struct EdgeDataPolicy
{
    struct EdgeDataValue
    {
        bool m_hasData;
        DefaultEdgeData m_data;
    };

    struct EdgeDataState
    {
        EdgeDataValue m_values[2];
    };

    void restoreBothEdgeData(Triangulator& arTriangulator, TriangulatorEdge aEdge, const EdgeDataState& arState);
};

// Restores the saved data of an edge and of its twin across the shared side.
void EdgeDataPolicy::restoreBothEdgeData(Triangulator& triangulator, TriangulatorEdge edge, const EdgeDataState& state)
{
    for (int i = 0; i < 2; ++i)
    {
        if (state.m_values[i].m_hasData)
            triangulator.hkgpTriangulatorType_setEdgeData(edge, state.m_values[i].m_data);
        if (edge.isNaked())
            break;
        edge = edge.link();
    }
}
}   // namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_restoreBothEdgeData

// @f4 0x14195e7b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_CollideShapeTriangle {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[8]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_CollideShapeTriangle(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195e7b0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_CollideShapeTriangle(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_CollideShapeTriangle

// @f4 0x14195e8e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_hkgpMeshInternals_SimpleCollector {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[8]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_SimpleCollector(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195e8e0
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_SimpleCollector(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_hkgpMeshInternals_SimpleCollector

// @f4 0x14195ea10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_hkgpMeshInternals_TriangleOverlap {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[8]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_TriangleOverlap(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195ea10
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_TriangleOverlap(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_DynamicStoragePtr_hkgpMeshInternals_TriangleOverlap

// @f4 0x14195eb40  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:84
namespace ns_hkcdTreeQueries_unary_ClosestFromPointWrapper_NearestFeaturePolicy {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot { uint8_t data[8]; };

struct DynamicStack {
    Slot* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack(int32_t cap);
    __forceinline ~DynamicStack();
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* self, int32_t numBytes);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc(hkLifoAllocator* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(alloc, numBytes);
}

static __forceinline void FastBlockFree(hkLifoAllocator* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    hkLifoAllocator_slowBlockFree(alloc, p, aligned);
}

__forceinline DynamicStack::DynamicStack(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int32_t bytes = (cap * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    Slot* p = (Slot*)FastBlockAlloc(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack::~DynamicStack() {
    Slot* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot) + 0x7f) & ~0x7f;
    hkLifoAllocator* alloc = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    FastBlockFree(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        hkContainerHeapAllocator_s_alloc.bufFree(data, cap * (int32_t)sizeof(Slot));
    }
}

extern "C" void hkcdTreeQueries_unary_ClosestFromPointWrapper_NearestFeaturePolicy(const void* tree, DynamicStack& stack, void* query);

// src: PC_PDB_2019 0x14195eb40
void unary(const void* tree, void* query) {
    DynamicStack stack(64);
    hkcdTreeQueries_unary_ClosestFromPointWrapper_NearestFeaturePolicy(tree, stack, query);
}
}   // namespace ns_hkcdTreeQueries_unary_ClosestFromPointWrapper_NearestFeaturePolicy

// @f4 0x14195efc0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_uint64_hkgpMeshInternals_SimpleCollector {
// src: PC_PDB_2019 0x14195efc0 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS


template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
struct hkgpMeshBase { struct Triangle; };
struct hkgpMeshInternals
{
    struct SimpleCollector
    {
        hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator> m_triangles;
        hkBool32 processLeaf(const unsigned __int64& key)
        {
            m_triangles.pushBack(*(hkgpMeshBase::Triangle* const*)&key);
            return 1;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<T0>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        hkBool32 aabbOverlaps(const hkAabb& box) const
        {
            return m_continue && box.overlaps(m_aabb);
        }
        __forceinline void leaf(const unsigned __int64& key)
        {
            m_continue = m_continue ? this->m_query.processLeaf(key) : 0;
        }
    };

    template<class T0, class T1, class T2> static void unary(T0 const & tree, T1 & stackInstance, T2 & query)
    {
        if (tree.m_root == 0)
        {
            return;
        }
        const hkcdDynamicTree::CodecRawUlong* node = tree.m_nodes.begin() + tree.m_root;
        const int base = stackInstance.m_stack.getSize();
        const hkAabb rootBox = node->m_aabb;
        if (!query.aabbOverlaps(rootBox))
        {
            return;
        }
        for (;;)
        {
            if ((unsigned int)node->m_children[0] != 0)
            {
                const unsigned __int64 i0 = node->m_children[0];
                const unsigned __int64 i1 = node->m_children[1];
                const hkcdDynamicTree::CodecRawUlong* left = tree.m_nodes.begin() + i0;
                node = tree.m_nodes.begin() + i1;
                const hkAabb b0 = left->m_aabb;
                const hkAabb b1 = node->m_aabb;
                const int hit = (query.aabbOverlaps(b0) ? 1 : 0) | (query.aabbOverlaps(b1) ? 2 : 0);
                if (hit != 0)
                {
                    switch (hit)
                    {
                    case 1:
                        node = left;
                        continue;
                    case 2:
                        continue;
                    case 3:
                        stackInstance.m_stack.expandOne() = i1;
                        node = left;
                        continue;
                    }
                }
            }
            else
            {
                query.leaf(node->m_children[1]);
            }
            if (stackInstance.m_stack.getSize() <= base)
            {
                break;
            }
            const unsigned __int64& top = stackInstance.m_stack.back();
            stackInstance.m_stack.popBack();
            node = tree.m_nodes.begin() + top;
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector>&);

}   // namespace ns_hkcdTreeQueries_unary_uint64_hkgpMeshInternals_SimpleCollector
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195f1b0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_uint64_hkgpMeshInternals_TriangleOverlap {
// src: PC_PDB_2019 0x14195f1b0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }

hkUint32 __cdecl hkcdIntersectTriangleTriangle(const hkVector4f (&vertsA)[3], const hkVector4f (&vertsB)[3]);

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
	__forceinline void setFraction(const hkSimdFloat32& f)
	{
		m_direction.setComponent<3>(f);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32& fractionOut)
{
	hkVector4f d0; d0.setSub(aabb.m_min, ray.m_origin);
	hkVector4f d1; d1.setSub(aabb.m_max, ray.m_origin);
	d0.mul(ray.m_invDirection);
	d1.mul(ray.m_invDirection);
	hkVector4f tMin; tMin.setMin(d0, d1);
	hkVector4f tMax; tMax.setMax(d0, d1);
	hkSimdFloat32 nearVal = tMin.horizontalMax<3>();
	hkSimdFloat32 farVal = tMax.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	farVal.setMin(farVal, ray.getFraction());
	fractionOut = nearVal;
	return nearVal <= farVal;
}

static __forceinline hkBool32 hkcdIntersectRayAabb(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32* fractionOut)
{
	return hkcdRayDirectionAabbIntersect(ray, aabb, *fractionOut);
}

class hkcdAabbTreeQueries
{
public:
	class RaycastCollector
	{
	public:
		virtual ~RaycastCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, hkSimdFloat32& fractionInOut) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedRaycastQuery
{
	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkUint32 m_hasHit;
	__forceinline void processLeaf(const typename TREE::NodeContext& context, hkcdRay& ray)
	{
		hkSimdFloat32 fraction = ray.getFraction();
		m_hasHit |= m_collector->processLeaf(context.m_node->getData(), context.m_aabb, fraction);
		ray.setFraction(fraction);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}

namespace hkgpMeshInternals
{
	struct SimpleCollector
	{
		hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_triangles;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			m_triangles.pushBack(reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData()));
			return 1;
		}
	};

	struct TriangleOverlap
	{
		hkUint32 m_found;
		hkVector4f m_vertices[3];
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			const hkgpMeshBase::Triangle* tri = reinterpret_cast<const hkgpMeshBase::Triangle*>(context.m_node->getData());
			hkVector4f triVerts[3] = {
				tri->m_vertices[0]->m_position,
				tri->m_vertices[1]->m_position,
				tri->m_vertices[2]->m_position
			};
			m_found |= hkcdIntersectTriangleTriangle(m_vertices, triVerts);
			return !m_found;
		}
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			hkVector4fComparison r = x.m_max.greaterEqual(y.m_min);
			r.setAnd(r, y.m_max.greaterEqual(x.m_min));
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct RayCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct SphereCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		hkSimdFloat32 m_radius;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkAabb aabb;
			aabb.m_min.setSub(context.m_aabb.m_min, m_radius);
			aabb.m_max.setAdd(context.m_aabb.m_max, m_radius);
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkAabb aabb0, aabb1;
			aabb0.m_min.setSub(children[0].m_aabb.m_min, m_radius);
			aabb0.m_max.setAdd(children[0].m_aabb.m_max, m_radius);
			aabb1.m_min.setSub(children[1].m_aabb.m_min, m_radius);
			aabb1.m_max.setAdd(children[1].m_aabb.m_max, m_radius);
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, aabb0, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, aabb1, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>
>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>&
);
}   // namespace ns_hkcdTreeQueries_unary_uint64_hkgpMeshInternals_TriangleOverlap
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195f3a0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_uint64_NearestFeaturePolicy {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	// Node of the pointer-sized dynamic tree (64 bytes): pointer-sized node indices.
	struct CodecPtr
	{
		typedef hkUlong Index;

		__forceinline bool isLeaf() const { return hkUint32(m_children[0]) == 0; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
		Index m_pad;
	};

	struct DynamicStoragePtr : public DynamicStorage<CodecPtr>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			children[0].m_index = index0;
			children[0].m_node = &getNode(index0);
			children[0].m_aabb = children[0].m_node->m_aabb;
			const Index index1 = context.m_node->m_children[1];
			children[1].m_index = index1;
			children[1].m_node = &getNode(index1);
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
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

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

};

struct hkgpMeshBase
{
	struct Vertex
	{
		Vertex* m_prev;
		Vertex* m_next;
		hkUint64 m_data;
		hkUint64 m_tag;
		hkVector4 m_position;
	};

	struct Triangle
	{
		Triangle* m_prev;
		Triangle* m_next;
		Vertex* m_vertices[3];
	};
};


// Nearest triangle of a mesh tree: keeps the projection, its barycentric coordinates and the triangle.
struct NearestFeaturePolicy
{
	__forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* triangle, const hkVector4& point, hkSimdReal& distanceSquared)
	{
		const hkVector4 vertices[3] = { triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position };
		hkVector4 projection;
		hkVector4 barycentric;
		const hkSimdReal d = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, vertices[0], vertices[1], vertices[2], projection, &barycentric);
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_projection = projection;
			m_barycentric = barycentric;
			m_triangle = triangle;
		}
		return 1;
	}

	template <typename NODE_CONTEXT>
	__forceinline hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkVector4& point, hkSimdReal& distanceSquared)
	{
		return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->m_children[1], point, distanceSquared);
	}

	template <typename NODE_CONTEXT>
	__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
	{
		return true;
	}

	hkVector4 m_projection;
	hkVector4 m_barycentric;
	hkgpMeshBase::Triangle* m_triangle;
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 cp; cp.setMax(context.m_aabb.m_min, m_point);
			cp.setMin(context.m_aabb.m_max, cp);
			return m_point.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return distanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = distanceSquared(children[0]);
			const hkSimdReal d1 = distanceSquared(children[1]);
			const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
		}

		hkVector4 m_point;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x14195f3a0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<NearestFeaturePolicy>& query);
}   // namespace ns_hkcdTreeQueries_unary_uint64_NearestFeaturePolicy
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195f7d0  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:61
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DynamicStoragePtr {
// hkcdTreeQueriesStacks::Dynamic<64, SlotPair<...> >::Dynamic(int), 133 bytes.
// src: PDB 1.10.155

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot

// A query slot: the pair of tree pointers the stack hands out (16 bytes).
struct hkcdTreeQueriesSlotPair
{
    void* m_treeA;
    void* m_treeB;
};

// The dynamic stack object: an hkArray-shaped header, the current slot and the slot count.
struct hkcdTreeQueriesDynamicStack
{
    hkcdTreeQueriesSlotPair* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkcdTreeQueriesSlotPair* m_cur;
    int m_capacity;
};

void* hkcdTreeQueriesStacks_Dynamic_ctor_hkcdDynamicTree(hkcdTreeQueriesDynamicStack* self, int reserve)
{
    int capacity = reserve > 64 ? reserve : 64;

    hkcdTreeQueriesSlotPair* slots = 0;
    self->m_data = slots;
    self->m_size = 0;
    self->m_capacityAndFlags = hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    self->m_capacity = capacity;

    if (capacity != 0)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int numBytes = (capacity * static_cast<int>(sizeof(hkcdTreeQueriesSlotPair)) + 127) & ~127;
        slots = static_cast<hkcdTreeQueriesSlotPair*>(router->stack().fastBlockAlloc(numBytes));
    }

    self->m_data = slots;
    self->m_cur = slots;
    self->m_capacityAndFlags = capacity | hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_DynamicStoragePtr

// @f4 0x1419602b0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_ctor_DynamicStoragePtr {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair;
};

struct SlotPair { float a, b, c, d; };

struct hkLocalArraySlotPair
{
    hkLocalArraySlotPair(int capacity);

    SlotPair* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1419602b0
hkLocalArraySlotPair::hkLocalArraySlotPair(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(SlotPair) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair*)memory;
    m_localMemory = (SlotPair*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_ctor_DynamicStoragePtr

// @f4 0x141960400  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:14
namespace ns_hkgpTriangulatorType_ctor {
// src: PC_PDB_2019 0x141960400 (declaration types; members are read and written at byte offsets)

extern __m128 xmm_00000000000000003f8000003f800000;
extern __m128 xmm_0000000000000000bf800000bf800000;
extern uint8_t hkgpAbstractMesh_vftable_hkgpTriangulatorType[];
extern uint8_t hkgpTriangulatorType_vftable[];
void hkgpTriangulatorType_setDomain(uint8_t*, uint8_t*, uint8_t*, float, bool);

uint64_t hkgpTriangulatorType_ctor(uint8_t* self)
{
    __m128 dmax;
    __m128 dmin;
    __m128 t0;
    __m128 t1;
    t0 = xmm_0000000000000000bf800000bf800000;
    t1 = xmm_00000000000000003f8000003f800000;
    *(uint32_t*)(self + 0x8) = 0xffff0001u;
    *(uint64_t*)(self) = (uint64_t)hkgpTriangulatorType_vftable;
    ((uint32_t*)(self + 0x18))[0] = 0xffff0001u;
    dmin = t0;
    dmax = t1;
    *(uint64_t*)(self + 0x10) = (uint64_t)hkgpAbstractMesh_vftable_hkgpTriangulatorType;
    *(uint64_t*)(self + 0x20) = (uint64_t)0;
    *(uint64_t*)(self + 0x28) = (uint64_t)0;
    *(uint32_t*)(self + 0x30) = 0;
    *(uint64_t*)(self + 0x38) = (uint64_t)0;
    *(uint64_t*)(self + 0x40) = (uint64_t)0;
    *(uint32_t*)(self + 0x48) = 0;
    *(uint32_t*)(self + 0x58) = 0;
    ((uint64_t*)(self + 0x50))[0] = (uint64_t)(self + 0x60);
    ((uint32_t*)(self + 0x5c))[0] = 0x80000040u;
    *(uint64_t*)(self + 0x460) = (uint64_t)0;
    *(uint64_t*)(self + 0x468) = (uint64_t)0;
    *(uint8_t*)(self + 0xc74) = (uint8_t)0x0;
    hkgpTriangulatorType_setDomain(self, (uint8_t*)&dmin, (uint8_t*)&dmax, 0.0f, true);
    return (uint64_t)self;
}
}   // namespace ns_hkgpTriangulatorType_ctor

// @f4 0x141960bc0
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141960bc0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_hkContainerHeapAllocator_dtor

// @f4 0x141960c20  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:62
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DynamicStoragePtr {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor_hkcdDynamicTree (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_DynamicStoragePtr

// @f4 0x141960ce0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:101
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpTriangulatorBase {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_hkgpTriangulatorBase(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpTriangulatorBase

// @f4 0x141960da0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:101
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x141960da0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 40);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh

// @f4 0x141960e60  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:101
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMeshInternals {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_hkgpMeshInternals(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMeshInternals

// @f4 0x141960f20  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(apArg1);
}

// @f4 0x141960f40  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase_Triangle_BaseVertex {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase_Triangle_BaseVertex(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase_Triangle_BaseVertex

// @f4 0x141960f60  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2 {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2

// @f4 0x141960f80  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:11
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMeshBase

// @f4 0x141960fa0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpTriangulatorBase_DefaultEdgeData {
// src: PC_PDB_2019 0x141960fa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	~Pool();
};

// src: PC_PDB_2019 0x141960fa0
Pool::~Pool()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpTriangulatorBase_DefaultEdgeData

// @f4 0x141961080  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
namespace hkgpMeshBase { struct Triangle; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x1008];
        Block* m_prev;        // 1008
        Block* m_next;        // 1010
        uint64_t m_numUsed;   // 1018
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x141961080
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle

// @f4 0x1419610f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2 {
// src: PC_PDB_2019 0x1419610f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	~Pool();
};

// src: PC_PDB_2019 0x1419610f0
Pool::~Pool()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2

// @f4 0x141961160  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:101
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex {
// src: PC_PDB_2019 0x141961160
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x141961160
PoolD::~PoolD()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex

// @f4 0x1419611d0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:2331
namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkGeometryProcessing_PoolAllocator_dtor_hkgpTriangulatorBase_DefaultEdgeData(uint64_t);
extern void hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint64_t, uint64_t);

void hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(int64_t *self)
{
  if (*self != 0) {
    hkGeometryProcessing_HashTable_scalar_deleting_dtor((uint64_t)(*self), (uint64_t)(0));
    ((Callback3V)(*(uint64_t *)(hkContainerHeapAllocator_s_alloc + 0x10)))((uint64_t)(&hkContainerHeapAllocator_s_alloc), (uint64_t)(*self), (uint64_t)(0x18));
    *self = 0;
  }
  hkGeometryProcessing_PoolAllocator_dtor_hkgpTriangulatorBase_DefaultEdgeData((uint64_t)(self + 1));
  return;
}
}   // namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor

// @f4 0x141961220  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961220)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_dtor

// @f4 0x141961280  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshInternals_ConcaveEdgeJob_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961280)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshInternals_ConcaveEdgeJob_hkContainerHeapAllocator_dtor

// @f4 0x1419612e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419612e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141961340  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961340)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_dtor

// @f4 0x1419613a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419613a0
template <>
hkArray<EdgeArray*, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh

// @f4 0x141961400  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_Vertex {
// src: PC_PDB_2019 0x140060630 (twin 0x141961400)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_Vertex

// @f4 0x141961460  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkcdTreeQueries_hkcdTreeQueriesStacks {
// src: PC_PDB_2019 0x140060630 (twin 0x141961460)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkcdTreeQueries_hkcdTreeQueriesStacks

// @f4 0x1419614c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpTriangulatorType {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkContainerHeapAllocatorTag;
template <class A, class V, class T, class E, class P, int I, int J, int K, int L>
struct hkgpTriangulatorType {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class A> struct DefaultEdgeData;
template <class D, class A> struct SparseEdgeDataPolicy;
}
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge TriEdge;

// src: PC_PDB_2019 0x1419614c0
template <>
hkArray<TriEdge, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkgpTriangulatorType

// @f4 0x141961520  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961520)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141961580  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMesh_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961580)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hkgpMesh_2

// @f4 0x1419615e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshInternals_Ring_Segment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419615e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshInternals_Ring_Segment_hkContainerHeapAllocator_dtor

// @f4 0x141961640  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141961640)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_dtor

// @f4 0x1419616a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419616a0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_dtor

// @f4 0x141961700  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961700)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_dtor

// @f4 0x141961760  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkgpMeshInternals_VertexPointer_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961760)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkgpMeshInternals_VertexPointer_hkContainerHeapAllocator_dtor

// @f4 0x1419617c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh_2 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpMeshBase(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh_2

// @f4 0x141961880  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMesh_3 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpTriangulatorBase(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMesh_3

// @f4 0x141961940  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMesh {
// src: PC_PDB_2019 0x141961940

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkgpMesh {
public:
    struct SingleEdge {
        uint8_t data[40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        for (int i = m_size - 1; i >= 0; --i) {
            m_data[i].~T();
        }
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

template <>
inline hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>::~hkArray() {
    this->_clearAndDeallocate(hkContainerHeapAllocator::get(this));
}

template <>
hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray() {
    hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>& elem = data[i];
        elem.m_size = 0;
        if ((elem.m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(&elem).bufFree(
                elem.m_data,
                (elem.m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkgpMesh::SingleEdge)));
        }
        elem.m_data = 0;
        elem.m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace ns_hkArray_dtor_hkgpMesh

// @f4 0x141961a00  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkgpMeshInternals {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpMeshInternals(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMeshInternals

// @f4 0x141961bf0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_int_8_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_8_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_8_hkContainerHeapAllocator_dtor

// @f4 0x141961c50  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_hkgpTriangulatorType {
// src: PC_PDB_2019 0x140060630 (twin 0x141961c50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hkgpTriangulatorType

// @f4 0x141961cb0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkgpMeshBase_Edge_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961cb0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkgpMeshBase_Edge_16_hkContainerHeapAllocator_dtor

// @f4 0x141961d10  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkVector4f_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d10)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkVector4f_32_hkContainerHeapAllocator_dtor

// @f4 0x141961d70  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d70)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_dtor

// @f4 0x141961e90  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_DynamicStoragePtr {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor_hkcdDynamicTree (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocator { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocator &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_dtor_DynamicStoragePtr

// @f4 0x141961f50  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkgpMeshBase_Triangle {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkgpMeshBase_Triangle(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpMeshBase_Triangle

// @f4 0x141961f80  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor

// @f4 0x141961fb0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkgpMeshBase_Vertex {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkgpMeshBase_Vertex(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpMeshBase_Vertex

// @f4 0x141961fe0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:118
namespace ns_hkgpAbstractMesh_dtor_hkgpTriangulatorType {
extern void* hkgpAbstractMesh_vftable_hkgpTriangulatorType;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpTriangulatorType(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_hkgpTriangulatorType;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpTriangulatorType

// @f4 0x141962040  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:118
namespace ns_hkgpAbstractMesh_dtor_hkgpMeshBase {
extern void* hkgpAbstractMesh_vftable_hkgpMeshBase;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpMeshBase(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_hkgpMeshBase;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Triangle(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMeshBase_Vertex(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpMeshBase

// @f4 0x141962250
namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataValue_dtor {
struct Object;
struct hkMemoryAllocator;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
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

void hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataValue_dtor(Object* apArg1)
{
    int value = apArg1->m14;
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m8, (value & 0x3fffffff) * 8);
        apArg1->m8 = 0;
        apArg1->m14 = 0x80000000;
        return;
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
}
}   // namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataValue_dtor

// @f4 0x1419622d0
namespace ns_hkgpMesh_FanEdgeCollector_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419622d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkgpMesh_FanEdgeCollector_dtor

// @f4 0x141962360  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:25
namespace ns_hkgpJobQueue_IJob_dtor {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


// src: PC_PDB_2019 (hkgpJobQueue)
class hkgpJobQueue
{
public:
    // src: PC_PDB_2019 (hkgpJobQueue::IJob)
    class IJob
    {
    public:
        virtual ~IJob();

        int m_id;                                                               // 08
        int m_multiplicity;                                                     // 0c
        hkInplaceArray<int, 8, hkContainerHeapAllocator> m_dependencies;        // 10
    };
};

// src: PC_PDB_2019 0x141962360
hkgpJobQueue::IJob::~IJob()
{
}
}   // namespace ns_hkgpJobQueue_IJob_dtor

// @f4 0x1419623d0
namespace ns_hkgpMeshInternals_Ring_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419623d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkgpMeshInternals_Ring_dtor

// @f4 0x141962440
namespace ns_hkgpMeshInternals_SimpleCollector_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141962440)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkgpMeshInternals_SimpleCollector_dtor

// @f4 0x1419624c0  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:55
namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  return;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_new

// @f4 0x141962510  Havok/geometry/internal/datastructures/dynamictree/hkcddynamictree.h:87
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_operator_new

// @f4 0x141962540  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkgpMeshBase_Edge_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void* hkArrayBase_hkgpMeshBase_Edge_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_operator_new

// @f4 0x141962570  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_new_hkgpMeshBase {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void* hkPointerMap_operator_new_hkgpMeshBase()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_operator_new_hkgpMeshBase

// @f4 0x1419625a0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:271
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpMeshInternals_ConcaveEdgeJob_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_operator_new

// @f4 0x141962620  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:187
namespace ns_hkgpMeshInternals_Ring_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void* hkgpMeshInternals_Ring_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkgpMeshInternals_Ring_operator_new

// @f4 0x141962690  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:105
namespace ns_hkgpMesh_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkgpMesh_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkgpMesh_operator_new

// @f4 0x1419626c0  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:55
namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x48));
  }
  return;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_operator_delete

// @f4 0x141962700  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h:56
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpTriangulatorBase_DefaultEdgeData_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_operator_delete

// @f4 0x141962740  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:71
namespace ns_hkGeometryProcessing_HashTable_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkGeometryProcessing_HashTable_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_operator_delete

// @f4 0x141962780  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkgpMeshBase_Edge_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkgpMeshBase_Edge_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_operator_delete

// @f4 0x1419627c0  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_operator_delete_hkgpTriangulatorBase {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_operator_delete_hkgpTriangulatorBase(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_operator_delete_hkgpTriangulatorBase

// @f4 0x141962800  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkgpMesh_SingleEdge_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_operator_delete

// @f4 0x141962840  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_hkgpMeshInternals_VertexPointer_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_operator_delete

// @f4 0x141962880  Havok/common/base/container/pointermap/hkpointermap.h:85
namespace ns_hkPointerMap_operator_delete_hkgpMeshBase {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkPointerMap_operator_delete_hkgpMeshBase(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkPointerMap_operator_delete_hkgpMeshBase

// @f4 0x1419628c0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:147
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpAbstractMesh_operator_delete_hkgpTriangulatorType(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141962910  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:147
namespace ns_hkgpAbstractMesh_operator_delete_hkgpMeshBase {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpAbstractMesh_operator_delete_hkgpMeshBase(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpAbstractMesh_operator_delete_hkgpMeshBase

// @f4 0x141962960  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h:335
namespace ns_hkgpTriangulatorType_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpTriangulatorType_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpTriangulatorType_operator_delete

// @f4 0x1419629b0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:271
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

void hkgpMeshInternals_ConcaveEdgeJob_operator_delete(void* p)
{
    if (p != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, p, 0x28);
    }
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_operator_delete

// @f4 0x1419629f0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:349
namespace ns_hkgpMesh_ExternShape_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkgpMesh_ExternShape_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkgpMesh_ExternShape_operator_delete

// @f4 0x141962a30  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:187
namespace ns_hkgpMeshInternals_Ring_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkgpMeshInternals_Ring_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkgpMeshInternals_Ring_operator_delete

// @f4 0x141962a70  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:339
namespace ns_hkgpMesh_TriangleShape_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkgpMesh_TriangleShape_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkgpMesh_TriangleShape_operator_delete

// @f4 0x141962ab0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:105
namespace ns_hkgpMesh_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpMesh_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpMesh_operator_delete

// @f4 0x141962b00  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h:41
namespace ns_hkgpTriangulatorBase_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkgpTriangulatorBase_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkgpTriangulatorBase_operator_delete

// @f4 0x141962b50
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141962b50
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_operator_assign

// @f4 0x141962c10  Havok/common/base/container/array/hkarray.inl:648
namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141962c10
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_operator_assign

// @f4 0x141962f80  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:196
namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpMeshBase {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(Object*);

Object* hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpMeshBase(Object* apArg1)
{
    if (apArg1->m0 != 0)
    {
        hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_operator_inc_hkgpMeshBase

// @f4 0x141962fc0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:39
namespace ns_hkgpMesh_CollapseEdgePolicy_operator_call {
void hkgpMesh_updatePlane(void* target, void* source);

struct Source {
    void* unk00;
    void* value;
    uint8_t flag;
};

struct Target {
    void* array;
    int32_t index;
};

bool hkgpMesh_CollapseEdgePolicy_operator_call(Source* source, Target* e)
{
    int64_t index = e->index;
    void** array = (void**)e->array;
    array[index + 2] = source->value;

    if (source->flag != 0)
        hkgpMesh_updatePlane(source->unk00, e->array);

    return true;
}
}   // namespace ns_hkgpMesh_CollapseEdgePolicy_operator_call

// @f4 0x141963200  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:47
namespace ns_hkgpMesh_FanEdgeCollector_operator_call {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


namespace hkgpMeshBase
{
    struct Edge
    {
        uint64_t unk00;
        uint64_t unk08;
    };
}

template <class T, class Allocator>
class hkInplaceArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkContainerHeapAllocator& alloc, void* array, int elementSize);

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> m_edges;

        bool operator()(const hkgpMeshBase::Edge& e);
    };
}

// src: PC_PDB_2019 0x141963200
bool hkgpMesh::FanEdgeCollector::operator()(const hkgpMeshBase::Edge& e)
{
    if (m_edges.m_size == (m_edges.m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(*(hkContainerHeapAllocator*)hkContainerHeapAllocator_s_alloc, &m_edges, sizeof(hkgpMeshBase::Edge));
    }

    hkgpMeshBase::Edge* slot = m_edges.m_data + m_edges.m_size;
    if (slot != 0)
    {
        *slot = e;
    }
    ++m_edges.m_size;
    return true;
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_operator_call

// @f4 0x141963260  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:373
namespace ns_hkgpMesh_SortByArea_operator_call {
// hkgpMesh::SortByArea::operator() (0x141963260); minimal class copy, only the members used (PDB layouts: Triangle vertex ptrs at 0x10, Vertex position at 0x20)

struct hkgpMeshBase
{
    struct Vertex
    {
        char m_head[0x20];
        hkVector4f m_position;
        char m_tail[0x40];
    };
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        char m_rest[0x50];
    };
};

class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };
};

static __forceinline hkSimdFloat32 area(const hkgpMeshBase::Triangle* t)
{
    hkVector4f e0, e1, c;
    e0.setSub(t->m_vertices[1]->m_position, t->m_vertices[0]->m_position);
    e1.setSub(t->m_vertices[2]->m_position, t->m_vertices[0]->m_position);
    c.setCross(e0, e1);
    return c.length<3>();
}

bool hkgpMesh::SortByArea::operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const
{
    hkSimdFloat32 ab, aa;
    ab = area(b);
    aa = area(a);
    return aa.isGreater(ab);
}
}   // namespace ns_hkgpMesh_SortByArea_operator_call

// @f4 0x141963390
namespace ns_hkgpJobQueue_Box_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpJobQueue_IJob_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkgpJobQueue_IJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x48);
    }
    return self;
}
}   // namespace ns_hkgpJobQueue_Box_scalar_deleting_dtor

// @f4 0x1419633e0
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_scalar_deleting_dtor

// @f4 0x141963460
namespace ns_hkGeometryProcessing_HashTable_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t auiTlsIndex);

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t aiNumBytes);
    virtual void BlockFree(void* apPtr, int32_t aiNumBytes);
    virtual void* BufAlloc(int32_t& ariReqNumBytesInOut);
    virtual void BufFree(void* apPtr, int32_t aiNumBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetHeapAllocator() {
    return hkContainerHeapAllocator_s_alloc;
}

struct hkMemoryRouter {
    uint8_t ucPad00[0x58];
    hkMemoryAllocator* pHeap;
};

struct EdgeDataBox {
    uint8_t ucData[0x20];
};

struct InnerBucketArray {
    EdgeDataBox* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;

    void ClearAndDeallocate() {
        iSize = 0;
        if ((uiCapacityAndFlags & 0x80000000u) == 0) {
            GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(EdgeDataBox)));
        }
        pData = 0;
        uiCapacityAndFlags = 0x80000000u;
    }
};

template <class T>
inline void DestructArray(T* apData, int32_t aiCount) {
    for (int32_t i = aiCount - 1; i >= 0; --i) {
        apData[i].ClearAndDeallocate();
    }
}

struct HashTableBuckets {
    InnerBucketArray* pData;
    int32_t iSize;
    uint32_t uiCapacityAndFlags;
    uint64_t uiPad10;

    void* hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint32_t auiFlags);
};

void* HashTableBuckets::hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint32_t auiFlags) {
    InnerBucketArray* pBuckets = pData;
    for (int32_t i = iSize - 1; i >= 0; --i) {
        pBuckets[i].ClearAndDeallocate();
    }
    iSize = 0;
    if ((uiCapacityAndFlags & 0x80000000u) == 0) {
        GetHeapAllocator().BufFree(pData, static_cast<int32_t>((uiCapacityAndFlags & 0x3fffffffu) * sizeof(InnerBucketArray)));
    }
    pData = 0;
    uiCapacityAndFlags = 0x80000000u;
    if (auiFlags & 1) {
        hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        pRouter->pHeap->BlockFree(this, sizeof(HashTableBuckets));
    }
    return this;
}
}   // namespace ns_hkGeometryProcessing_HashTable_scalar_deleting_dtor

// @f4 0x141963560
namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStoragePtr {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStoragePtr

// @f4 0x1419635e0
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkContainerHeapAllocatorImpl : hkMemoryAllocator {
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkgpMeshBase {
    struct Edge {
        uint8_t data[0x10];
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {};

// src: PC_PDB_2019 0x1419635e0
void* hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* self, unsigned int flags) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000) == 0) {
        hkContainerHeapAllocator alloc;
        alloc.get(self).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkgpMeshBase::Edge)));
    }
    self->m_data = 0;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    if (flags & 1) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, static_cast<int>(sizeof(*self)));
    }
    return self;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141963660
namespace ns_hkArray_scalar_deleting_dtor_hkgpTriangulatorBase {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpTriangulatorBase

// @f4 0x1419636e0
namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryRouterAllocator
{
public:
    virtual ~hkMemoryRouterAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};


namespace hkgpMesh {
struct SingleEdge
{
    char data[40];
};
}


typedef hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419636e0
void* hkArray_scalar_deleting_dtor_hkgpMesh(EdgeArray* self, unsigned int flags) throw()
{
    self->~EdgeArray();
    if (flags & 1)
        EdgeArray::operator delete(self, sizeof(*self));
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpMesh

// @f4 0x141963760
namespace ns_hkArray_scalar_deleting_dtor_hkgpMeshInternals {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(16)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkgpMeshInternals

// @f4 0x1419637e0
namespace ns_hkPointerMap_scalar_deleting_dtor_hkgpMeshBase {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);

int64_t hkPointerMap_scalar_deleting_dtor_hkgpMeshBase(int64_t argument1,uint32_t argument2)
{
  int64_t value1;

  hkMapBase_clearAndDeallocate_uint64((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc));
  hkMapBase_dtor_uint64((uint64_t)(argument1));
  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkPointerMap_scalar_deleting_dtor_hkgpMeshBase

// @f4 0x141963840
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpTriangulatorType {
struct Object;
struct Object2;
struct hkMemoryAllocator;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_hkgpTriangulatorType[];
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(void*);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*, int);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpTriangulatorType(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpAbstractMesh_vftable_hkgpTriangulatorType;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m28, apArg2);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(&apArg1->m28);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m10);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value5 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value5 = apArg1->ma;
        }
        Object2* result5 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result5->m58->blockFree(apArg1, value5);
    }
    return apArg1;
}
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpTriangulatorType

// @f4 0x141963980
namespace ns_hkgpTriangulatorType_scalar_deleting_dtor {
struct Object;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    unsigned char m20; // +0x20
    uint8_t pad21[0x17];
    unsigned char m38; // +0x38
    uint8_t pad39[0x17];
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
    uint8_t pad60[0x400];
    unsigned char m460; // +0x460
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkgpAbstractMesh_vftable_hkgpTriangulatorType[];
extern unsigned char hkgpTriangulatorType_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(void*);
void* hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void* hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);
void* hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);
void* hkgpTriangulatorType_reset(Object*, unsigned char);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkgpTriangulatorType_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkgpTriangulatorType_vftable;
    hkgpTriangulatorType_reset(apArg1, 1);
    hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(&apArg1->m460);
    int value3 = apArg1->m5c;
    apArg1->m58 = 0;
    if (value3 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m50, (value3 & 0x3fffffff) * 0x10);
    }
    apArg1->m50 = 0;
    apArg1->m5c = 0x80000000;
    (&apArg1->m10)[0] = hkgpAbstractMesh_vftable_hkgpTriangulatorType;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m38);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(&apArg1->m38);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m20);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&apArg1->m20);
    apArg1->m10 = hkBaseObject_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    int value12 = 0;
    if ((apArg2 & 1) != 0)
    {
        int value9 = 0xd00;
        if (apArg1->ma != 0xffff)
        {
            value9 = apArg1->ma;
        }
        Object3* result8 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result8->m58->blockFree(apArg1, value9);
        value12 = value9;
    }
    return apArg1;
}
}   // namespace ns_hkgpTriangulatorType_scalar_deleting_dtor

// @f4 0x141963a80
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMeshInternals_ConcaveEdgeJob_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkgpMeshInternals_ConcaveEdgeJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_scalar_deleting_dtor

// @f4 0x141963ad0
namespace ns_hkgpMesh_ExternShape_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_ExternShape_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpMesh_IConvexOverlap_IConvexShape_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkgpMesh_ExternShape_scalar_deleting_dtor

// @f4 0x141963b10
namespace ns_hkgpMesh_IConvexOverlap_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *hkgpMesh_IConvexOverlap_vftable;

struct IConvexOverlap {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
IConvexOverlap *hkgpMesh_IConvexOverlap_scalar_deleting_dtor(IConvexOverlap *object, unsigned char flags)
{
    object->vftable = &hkgpMesh_IConvexOverlap_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_hkgpMesh_IConvexOverlap_scalar_deleting_dtor

// @f4 0x141963b40
namespace ns_IConvexOverlapImpl_scalar_deleting_dtor {
extern const void* const hkgpMesh_IConvexOverlap_vftable[];
void operator_delete_BGSAIWorldLocation(void* storage);

// src: RTTI IConvexOverlapImpl; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImpl(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkgpMesh_IConvexOverlap_vftable;
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(object);
    }
    return object;
}
}   // namespace ns_IConvexOverlapImpl_scalar_deleting_dtor

// @f4 0x141963b70
namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor {
struct IConvexShape;

struct IConvexShape
{
    void* m0; // +0x0
};

extern unsigned char hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
void operator_delete_BGSAIWorldLocation(IConvexShape*, unsigned char);

void* hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor(IConvexShape* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkgpMesh_IConvexOverlap_IConvexShape_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_scalar_deleting_dtor

// @f4 0x141963ba0
namespace ns_hkgpJobQueue_IJob_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void*);
void hkgpJobQueue_IJob_dtor(void*, int);

void* hkgpJobQueue_IJob_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkgpJobQueue_IJob_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkgpJobQueue_IJob_scalar_deleting_dtor

// @f4 0x141963bd0
namespace ns_hkgpMeshInternals_Ring_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter TLS slot


// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;


// The 64-byte element of this array.
struct hkArrayElement
{
    float m_values[16];
};


// src: compiler-generated scalar deleting destructor of hkArray<hkArrayElement>
void* ScalarDeletingDestructor(hkArray<hkArrayElement>* array, unsigned int flags)
{
    array->~hkArray();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(array, sizeof(*array));
    return array;
}
}   // namespace ns_hkgpMeshInternals_Ring_scalar_deleting_dtor

// @f4 0x141963c50
namespace ns_IConvexOverlapImpl_ShapeInterface_scalar_deleting_dtor {
extern const void* const hkcdGskBase_ShapeInterface_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI IConvexOverlapImplShapeInterface; REASONED destroys the object and conditionally releases its storage.
void* DeleteIConvexOverlapImplShapeInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkcdGskBase_ShapeInterface_vftable;
    if (flags & 1) {
        const uint32_t size = 8;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_IConvexOverlapImpl_ShapeInterface_scalar_deleting_dtor

// @f4 0x141963c90
namespace ns_hkgpMesh_TriangleShape_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpMesh_IConvexOverlap_IConvexShape_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpMesh_TriangleShape_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpMesh_IConvexOverlap_IConvexShape_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hkgpMesh_TriangleShape_scalar_deleting_dtor

// @f4 0x141963cd0
namespace ns_hkgpMesh_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpMesh_dtor(void* self);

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
    hkgpMesh_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x98 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkgpMesh_scalar_deleting_dtor

// @f4 0x141963d30
namespace ns_hkgpTriangulatorBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkgpTriangulatorBase_scalar_deleting_dtor

// @f4 0x141963dc0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_append {
// src: Havok (hkArrayBase<T>::_append(alloc, a, numElems) for a 8-byte element): reserves room (max(new size, twice
// the capacity) through hkArrayUtil::_reserve) when needed, copies the elements to the end and grows the size.


struct Element
{
    char data[0x8];
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil::copy)
template <class T>
inline void Copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
    }
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template <class T>
void LocalHkArrayBase<T>::_append(hkMemoryAllocator& alloc, const T* a, int numtoinsert)
{
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity())
        _reserve(alloc, newSize);
    Copy(m_data + m_size, a, numtoinsert);
    m_size = newSize;
}

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_append

// @f4 0x141963e60  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkgpMeshBase_Edge_append {

namespace hkgpMeshBase {
struct Edge {
    void* m_triangle;
    uint64_t m_index;
};
}

extern "C" void hkArrayUtil_reserve(void* result, hkMemoryAllocator* alloc, void* array, int reqElem, int sizeElem);

template <typename T> class hkArrayBase;

template <> class hkArrayBase<hkgpMeshBase::Edge> {
public:
    hkgpMeshBase::Edge* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & 0x3fffffff;
    }

    void reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newCapacity = (n < cap2) ? cap2 : n;
            int result;
            hkArrayUtil_reserve(&result, &alloc, this, newCapacity, sizeof(hkgpMeshBase::Edge));
        }
    }

    // Appends numtoinsert elements copied from a.
    void _append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert);
};

// src: PC_PDB_2019 0x141963e60
void hkArrayBase<hkgpMeshBase::Edge>::_append(hkMemoryAllocator& alloc, const hkgpMeshBase::Edge* a, int numtoinsert) {
    const int newsize = m_size + numtoinsert;
    if (newsize > getCapacity()) {
        reserve(alloc, newsize);
    }
    int64_t count = numtoinsert;
    hkgpMeshBase::Edge* const dest = m_data + m_size;
    if (numtoinsert > 0) {
        int64_t i = 0;
        do {
            if (dest + i) {
                dest[i] = a[i];
            }
            ++i;
            --count;
        } while (count != 0);
    }
    m_size = newsize;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_append

// @f4 0x141963f10  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_unsigned_int64_2_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_unsigned_int64_2_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_unsigned_int64_2_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_clearAndDeallocate

// @f4 0x141963f70  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_clearAndDeallocate

// @f4 0x141963fd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_clearAndDeallocate

// @f4 0x141964030  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate

// @f4 0x141964090  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh

// @f4 0x1419640f0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_Vertex {
struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, int32_t size); // slot 4
};

// An array of pointers.
struct Array
{
    void hkArrayBase_clearAndDeallocate_Vertex(hkMemoryAllocator& allocator);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and returns its storage to the allocator.
void Array::hkArrayBase_clearAndDeallocate_Vertex(hkMemoryAllocator& alloc)
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        alloc.Free(data, (capacityAndFlags & 0x3FFFFFFF) * 8);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_Vertex

// @f4 0x141964150  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks {
struct Element { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks

// @f4 0x1419641b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkgpTriangulatorType {
struct Element { void* agent; void* collidable; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkgpTriangulatorType(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hkgpTriangulatorType(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpTriangulatorType

// @f4 0x141964210  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate

// @f4 0x141964270  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkgpTriangulatorBase {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkgpTriangulatorBase(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hkgpTriangulatorBase(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpTriangulatorBase

// @f4 0x1419642d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate {
struct Segment { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Segment* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Segment));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate

// @f4 0x141964330  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct hkMemoryAllocator {
 virtual void slot0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate(hkMemoryAllocator& memory);
};
void Buffer::hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate(hkMemoryAllocator& alloc) {
 used=0;
 if((capacityFlags&0x80000000)==0) alloc.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate

// @f4 0x141964380  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate {
struct SingleEdge { unsigned int values[10]; };
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    SingleEdge* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(SingleEdge));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate

// @f4 0x1419643d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate {

// A 16-byte array element.
struct TrianglePair
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    TrianglePair* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Empties the array and frees its buffer unless the buffer is not owned.
void Element16Array::hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(TrianglePair));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate

// @f4 0x141964430  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate {
struct VertexPointer { void* agent; void* collidable; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    VertexPointer* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(VertexPointer));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate

// @f4 0x141964490  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh_2 {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh_2(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpMeshBase_Edge_hkgpMesh_2

// @f4 0x141964560  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpTriangulatorBase {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkArray_hkgpTriangulatorBase(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_hkgpTriangulatorBase

// @f4 0x141964630  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMesh(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh

// @f4 0x141964700  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMeshInternals {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};


struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* GlobalAllocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMeshInternals(ListArray* array, hkMemoryAllocator* alloc)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        alloc->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMeshInternals

// @f4 0x1419647d0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkgpMesh_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkgpMesh_expandBy(Buffer* object, void* alloc, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkgpMesh_expandBy

// @f4 0x141964840  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_unsigned_int64_2_expandOne {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_unsigned_int64_2_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_unsigned_int64_2_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_expandOne

// @f4 0x141964890  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkcdDynamicTree_DynamicStoragePtr {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hkcdTreeQueries_DynamicStoragePtr(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hkcdTreeQueries_DynamicStoragePtr(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hkcdDynamicTree_DynamicStoragePtr

// @f4 0x1419648e0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkgpTriangulatorBase {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element()
    {
        third = 0;
        first = 0;
        firstData = 0;
    }

    void* firstData;   // 00
    void* first;       // 08
    void* unk10;       // 10
    void* third;       // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_expandOne_hkgpTriangulatorBase

// @f4 0x141964940  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne {
struct Segment { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Segment* data;
    int count;
    int capacity;
    Segment& hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Segment& Array::hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(Segment));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne

// @f4 0x141964990  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_expandOne {
// Stand-in for the 144-byte element type stored in the array; only its stride
// matters to this routine.  Fields are named at their byte offsets.
struct Segment {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// A growable array: element pointer, current count and a capacity word whose
// upper bits are flags.
struct PushArray {
    Segment* data;   // +0x00
    int32_t size;        // +0x08
    uint32_t capacity;   // +0x0C
};

// Grows the backing block of the array.  src: callee 0x1414d7200
void hkArrayUtil_reserveMore(void* allocator, PushArray* array, uint32_t itemSize);

// Reserves the next element slot, growing the array when it is full.
void* hkArrayBase_hkgpMeshInternals_Segment_expandOne(PushArray* self, void* alloc) {
    if (self->size == (int32_t)(self->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, self, 0x90);
    }
    return &self->data[self->size++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_expandOne

// @f4 0x1419649e0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1419649e0 (the real name: struct hkgpMesh::SingleEdge & hkArrayBase<struct hkgpMesh::SingleEdge>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

// src: PDB 1.10.155 (the members of hkgpMesh::SingleEdge and hkgpMeshBase::Edge)
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Edge() : m_triangle(0), m_index(0) {}

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

class hkgpMesh
{
public:
    struct SingleEdge
    {
        SingleEdge() : m_a(0), m_b(0), m_refs(0) {}

        const hkgpMeshBase::Vertex* m_a;
        const hkgpMeshBase::Vertex* m_b;
        hkgpMeshBase::Edge m_e;
        int m_refs;
    };
};


namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x1419649e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

template hkgpMesh::SingleEdge& hkArrayBase<hkgpMesh::SingleEdge>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_expandOne

// @f4 0x141964a50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpMesh_TrianglePair_expandOne {
struct TrianglePair { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    TrianglePair* data;
    int count;
    int capacity;
    TrianglePair& hkArrayBase_hkgpMesh_TrianglePair_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
TrianglePair& Array::hkArrayBase_hkgpMesh_TrianglePair_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(TrianglePair));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMesh_TrianglePair_expandOne

// @f4 0x141964aa0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne {
struct VertexPointer { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    VertexPointer* data;
    int count;
    int capacity;
    VertexPointer& hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
VertexPointer& Array::hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne(Allocator& alloc)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(VertexPointer));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne

// @f4 0x141964af0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkAabb_expandOne {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)


// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
struct hkAabb {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
hkAabb& hkArrayBase<hkAabb>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(alloc, this, sizeof(hkAabb));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkAabb_expandOne

// @f4 0x141964b40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack

// @f4 0x141964b90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshBase_Triangle_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshBase_Triangle_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_pushBack

// @f4 0x141964be0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshBase_Vertex_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshBase_Vertex_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_pushBack

// @f4 0x141964c30  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141964c80  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkgpTriangulatorType {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_pushBack_hkgpTriangulatorType(hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct* self, void* alloc, uint64_t* t)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(alloc, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = t[0];
        slot[1] = t[1];
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_pushBack_hkgpTriangulatorType

// @f4 0x141964ce0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpMeshBase_Edge_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_hkgpMeshBase_Edge_pushBack(hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct* self, void* alloc, uint64_t* t)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(alloc, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = t[0];
        slot[1] = t[1];
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_pushBack

// @f4 0x141964d40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_pushBack {
struct Allocator;struct Segment{__m128 field0;__m128 field10;__m128 field20;__m128 field30;__m128 field40;__m128 field50;__m128 field60;__m128 field70;__m128 field80;Segment(const Segment& e){field0=e.field0;field10=e.field10;field20=e.field20;field30=e.field30;field40=e.field40;field50=e.field50;field60=e.field60;field70=e.field70;field80=e.field80;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{Segment* data;int count,capacity;void hkArrayBase_hkgpMeshInternals_Segment_pushBack(Allocator&,const Segment&);};void Array::hkArrayBase_hkgpMeshInternals_Segment_pushBack(Allocator& alloc,const Segment& t){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&alloc,this,144);new(data+count)Segment(t);++count;}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_pushBack

// @f4 0x141964de0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_unsigned_int64_2_reserve {
struct hkArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

int* hkArrayBase_unsigned_int64_2_reserve(hkArray* array, int* result, void* alloc, int n)
{
    int cap = array->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(result, alloc, array, newCap, 16);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_reserve

// @f4 0x141964e30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_reserve {
struct HavokAllocator;

struct HavokResult
{
    enum Code { Success, Failure };
    Code code;
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    HavokResult* hkArrayBase_hkgpMeshBase_Vertex_reserve(HavokResult* result, HavokAllocator* allocator, int32_t required);
};

void hkArrayUtil_reserve(HavokResult* result, HavokAllocator* allocator, HavokPointerArray* array, int32_t capacity, int32_t elementSize);

HavokResult* HavokPointerArray::hkArrayBase_hkgpMeshBase_Vertex_reserve(HavokResult* result, HavokAllocator* alloc, int32_t n)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        const int32_t doubled = capacity * 2;
        hkArrayUtil_reserve(result, alloc, this, n < doubled ? doubled : n, sizeof(*data));
    }
    else
    {
        result->code = HavokResult::Success;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_reserve

// @f4 0x141964e80  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve {
struct ArrayAllocator;
struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
    PointerArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve(PointerArray* array, ReserveResult* result,
    ArrayAllocator* alloc, int32_t n)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, alloc, array,
            n < doubledCapacity ? doubledCapacity : n,
            sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve

// @f4 0x141964ed0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkPointerMap {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkPointerMap(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkPointerMap

// @f4 0x141964f20  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpMesh_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkgpMesh_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMesh_reserve

// @f4 0x141964f70  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkgpTriangulatorType {

// Havok operation result (hkResult).
struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResult(Enum value) : m_enum(value) {}

    Enum m_enum;
};

struct hkArrayBase16;

hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, hkArrayBase16* array, int numElements, int elementSize);

// hkArray of 16-byte elements (hkArrayBase layout).
struct hkArrayBase16
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    void* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult hkArrayBase_reserve_hkgpTriangulatorType(hkMemoryAllocator& allocator, int n);
};

// Makes room for at least n elements, at least doubling the capacity when it grows.
hkResult hkArrayBase16::hkArrayBase_reserve_hkgpTriangulatorType(hkMemoryAllocator& alloc, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int doubled = 2 * capacity;
        int newSize = (n < doubled) ? doubled : n;
        return hkArrayUtil_reserve(alloc, this, newSize, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_reserve_hkgpTriangulatorType

// @f4 0x141964fc0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpMeshBase_Edge_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkgpMeshBase_Edge_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_reserve

// @f4 0x141965010  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_2(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_2

// @f4 0x141965060  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_EdgeDataBox {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_EdgeDataBox(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_EdgeDataBox

// @f4 0x1419650b0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve {
// Storage of a dynamic array as this function sees it: the element block pointer, the element count and the
// allocated capacity, whose top two bits hold flags.
struct BSTArrayStorage {
    void* items;
    uint32_t count;
    uint32_t capacity;
};

void hkArrayUtil_reserve(uint32_t* result, void* allocator, BSTArrayStorage* storage, int32_t newCapacity,
                   int32_t alignment);

// Makes room for at least `count` elements, growing to at least twice the current capacity.
uint32_t* hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve(BSTArrayStorage* storage, uint32_t* result, void* alloc, int32_t n) {
    int32_t capacity = storage->capacity & 0x3fffffff;
    if (capacity < n) {
        capacity = capacity + capacity;
        if (n < capacity) {
            n = capacity;
        }
        hkArrayUtil_reserve(result, alloc, storage, n, 16);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve

// @f4 0x141965100  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkgpMeshInternals {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkgpMeshInternals(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkgpMeshInternals

// @f4 0x141965150  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkgpMeshBase_Triangle_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_reserveExactly

// @f4 0x1419651a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize {
class hkMemoryAllocator;


struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* alloc, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize

// @f4 0x141965200  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_2 {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void hkArrayBase_hkgpMeshBase_Vertex_setSize(PointerArray* array, ArrayAllocator* alloc, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, alloc, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_2

// @f4 0x141965290  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkPointerMap {
class hkMemoryAllocator;


struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* alloc, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, alloc, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_setSize_hkPointerMap

// @f4 0x1419652f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419652f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize(alloc, n);
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize

// @f4 0x1419653f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkgpTriangulatorBase {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419653f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 32);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_hkgpTriangulatorBase(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_setSize_hkgpTriangulatorBase(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkgpTriangulatorBase

// @f4 0x1419654f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419654f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_setSize

// @f4 0x1419655f0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkgpMeshInternals {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419655f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_hkgpMeshInternals(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_setSize_hkgpMeshInternals(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkgpMeshInternals

// @f4 0x1419656f0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:411
namespace ns_IConvexOverlapImpl_ShapeInterface_unpackCache {
class hkcdVertex;
struct __declspec(align(16)) Temp {
    uint32_t v[4];
};

extern Temp g_vectorfConstants_29_m128_f32_0;

struct IConvexShape {
    virtual void a0();
    virtual void a1();
    virtual void Put(const Temp *t, void *p);
};

void IConvexOverlapImpl_ShapeInterface_unpackCache(void *, void *, IConvexShape *shapeA, IConvexShape *shapeB,
                   int *dimA, hkcdVertex* verticesOfAinA, int *dimB, hkcdVertex* verticesOfBinB)
{
    Temp d = g_vectorfConstants_29_m128_f32_0;
    *dimA = 1;
    *dimB = 1;
    shapeA->Put(&d, verticesOfAinA);
    shapeB->Put(&d, verticesOfBinB);
}
}   // namespace ns_IConvexOverlapImpl_ShapeInterface_unpackCache

// @f4 0x141965750  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
MeshTriangleBlock *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(MeshTrianglePool *pool);

// src: the triangulator takes a triangle slot from the free list and links it
// into the active list.
MeshTriangleSlot *AcquireMeshTriangle(MeshTrianglePool *pool) {
  MeshTriangleBlock *block = pool->firstBlock;
  if (!block || !block->freeList)
    block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(pool);
  if (block) {
    MeshTriangleSlot *slot = block->freeList;
    block->freeList = slot->next;
    slot->block = block;
    ++block->used;
    slot->previous = 0;
    slot->next = pool->first;
    if (pool->first)
      pool->first->previous = slot;
    ++pool->count;
    pool->first = slot;
    return slot;
  }
  return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh

// @f4 0x1419657d0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:34
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh {
struct NodeColor
{
    float r;
    float g;
    float b;
    float a;

    NodeColor& operator=(const NodeColor& other)
    {
        _mm_storeu_ps(&r, _mm_load_ps(&other.r));
        return *this;
    }
};

struct NodePayload
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NodeColor color;
    float unk40;
    float unk44;
    float unk48;
    void* unk50;
    void* unk58;
};

struct PoolBlock;

struct PoolNode
{
    PoolNode* next;
    PoolNode* prev;
    NodePayload payload;
    PoolBlock* block;
};

struct PoolBlock
{
    uint8_t storage[0x1000];
    PoolNode* freeList;
    uint8_t unk1008[0x10];
    uint32_t usedCount;
};

struct PooledList
{
    PoolBlock* block;
    PoolNode* head;
    uint32_t count;

    PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();
    PoolNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(const PoolNode& source);
};

PoolNode* PooledList::hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(const PoolNode& value)
{
    PoolBlock* current = block;
    if (!current || !current->freeList)
        current = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();
    if (current)
    {
        PoolNode* node = current->freeList;
        current->freeList = node->next;
        node->block = current;
        ++current->usedCount;
        node->payload = value.payload;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        ++count;
        head = node;
        return node;
    }
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh

// @f4 0x1419658c0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2 {
// src: PC_PDB_2019 0x1419658c0
// Take a node off the allocator's free list (or ask the allocator for a new
// pool), splice it in at the tail of the list and return it.

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_pPrev;          // +0x00, also the free-list link
        Triangle* m_pNext;          // +0x08
        uint8_t   m_pad10[0x60];    // +0x10
        void*     m_pPool;          // +0x70
    };
}


struct MeshList;

namespace hkGeometryProcessing
{
    template <class T, int N, class TAllocator>
    struct PoolAllocator
    {
        struct Pool
        {
            uint8_t m_pad0000[0x1000];  // +0x0000
            T*      m_pFreeList;        // +0x1000
            uint8_t m_pad1008[0x10];    // +0x1008
            int     m_nUsed;            // +0x1018
        };

        Pool* m_pPool;                  // +0x0000

    private:
        Pool* allocateNewPool();

        friend struct MeshList;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePoolAllocator;

struct MeshList : TrianglePoolAllocator
{
    hkgpMeshBase::Triangle* m_pTail;    // +0x08
    int                     m_nCount;   // +0x10

    hkgpMeshBase::Triangle* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2();
};

hkgpMeshBase::Triangle* MeshList::hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2()
{
    typedef TrianglePoolAllocator::Pool Pool;

    Pool* pool = this->m_pPool;
    if (pool == 0 || pool->m_pFreeList == 0)
        pool = this->allocateNewPool();

    if (pool != 0)
    {
        hkgpMeshBase::Triangle* item = pool->m_pFreeList;
        pool->m_pFreeList = item->m_pPrev;
        item->m_pPool = pool;
        ++pool->m_nUsed;
        item->m_pNext = 0;
        item->m_pPrev = this->m_pTail;
        if (this->m_pTail != 0)
            this->m_pTail->m_pNext = item;
        ++this->m_nCount;
        this->m_pTail = item;
        return item;
    }
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh_2

// @f4 0x141965940  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2 {
struct NodeBlock;
struct PooledNode
{
    PooledNode* next;
    PooledNode* previous;
    void* payload;
    void* payloadContext;
    NodeBlock* block;
    uint64_t payloadState;
};

struct NodeBlock
{
    PooledNode nodes[32];
    PooledNode* freeHead;
    NodeBlock* previous;
    NodeBlock* next;
    uint32_t liveCount;
};

struct NodePool
{
    NodeBlock* block;
    PooledNode* activeHead;
    uint32_t activeCount;
};

NodeBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(NodePool* pool);

PooledNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2(NodePool* pool)
{
    NodeBlock* block = pool->block;
    if (!block || !block->freeHead)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(pool);

    PooledNode* result = 0;
    if (block)
    {
        PooledNode* node = block->freeHead;
        block->freeHead = node->next;
        node->block = block;
        ++block->liveCount;

        node->previous = 0;
        node->next = pool->activeHead;
        if (pool->activeHead)
            pool->activeHead->previous = node;
        ++pool->activeCount;
        pool->activeHead = node;
        result = node;
    }
    return result;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2

// @f4 0x1419659c0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:34
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh {


namespace hkgpMeshBase
{
struct Vertex
{
    Vertex* m_next;
    Vertex* volatile m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
    char m_padding[8];
};
}

struct Vertex;

hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh(Vertex* self, const hkgpMeshBase::Vertex& value);

namespace hkGeometryProcessing
{
template <typename T, int Capacity, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char m_items[0xe00];
        T* m_free;
        char m_padding[0x10];
        int m_used;
    };

private:
    Pool* allocateNewPool();
    friend hkgpMeshBase::Vertex* ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh::hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh(Vertex*, const hkgpMeshBase::Vertex&);

public:
    Pool* m_pool;
};
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexAllocator;

struct Vertex
{
    VertexAllocator m_allocator;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

// src: PC_PDB_2019 0x1419659c0
hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh(Vertex* self, const hkgpMeshBase::Vertex& value)
{
    VertexAllocator::Pool* result = self->m_allocator.m_pool;
    if (result == nullptr || result->m_free == nullptr)
        result = self->m_allocator.allocateNewPool();

    if (result != nullptr)
    {
        hkgpMeshBase::Vertex* vertex = result->m_free;
        result->m_free = vertex->m_next;
        vertex[1].m_next = reinterpret_cast<hkgpMeshBase::Vertex*>(result);
        ++result->m_used;

        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_source), _mm_load_ps(reinterpret_cast<const float*>(&value.m_source)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_position), _mm_load_ps(reinterpret_cast<const float*>(&value.m_position)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_normal), _mm_load_ps(reinterpret_cast<const float*>(&value.m_normal)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_data), _mm_load_ps(reinterpret_cast<const float*>(&value.m_data)));
        vertex->m_refs = value.m_refs;
        vertex->m_tag = value.m_tag;
        vertex->m_prev = nullptr;
        vertex->m_next = self->m_used;
        hkgpMeshBase::Vertex* used = self->m_used;
        if (used != nullptr)
            used->m_prev = vertex;
        ++self->m_numUsed;
        self->m_used = vertex;
        return vertex;
    }
    return reinterpret_cast<hkgpMeshBase::Vertex*>(result);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh

// @f4 0x141965a70  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2 {
struct NodePool;

struct PooledNode {
    PooledNode* next;
    PooledNode* previous;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int64_t id;
    uint64_t unk58;
    NodePool* pool;
};

struct NodePool;
inline PooledNode*& FreeList(NodePool* pool) {
    return *reinterpret_cast<PooledNode**>(reinterpret_cast<char*>(pool) + 0xE00);
}
inline uint32_t& UsedCount(NodePool* pool) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(pool) + 0xE18);
}

struct NodeList {
    NodePool* pool;
    PooledNode* head;
    uint32_t count;
};

NodePool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(NodeList* list);

// Takes a node from the list's pool (growing it when empty) and pushes it at the front.
PooledNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2(NodeList* list) {
    NodePool* pool = list->pool;
    if (!pool || !FreeList(pool)) {
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(list);
    }
    PooledNode* node = 0;
    if (pool) {
    node = FreeList(pool);
    FreeList(pool) = node->next;
    node->pool = pool;
    ++UsedCount(pool);
    node->id = -1;
    node->previous = 0;
    node->next = list->head;
    if (list->head) {
        list->head->previous = node;
    }
    ++list->count;
    list->head = node;
    }
    return node;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_BaseVertex_hkgpMesh_2

// @f4 0x141965af0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData();

int64_t * hkGeometryProcessing_PoolAllocator_allocate_hkgpTriangulatorBase_DefaultEdgeData(int64_t *self)

{

  int64_t *destination1;

  int64_t value2;

  value2 = *self;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0x600) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData();

  }

  if (value2 != 0) {

    destination1 = *(int64_t **)(value2 + 0x600);

    *(int64_t *)(value2 + 0x600) = *destination1;

    destination1[4] = value2;

    *(int *)(value2 + 0x618) = *(int *)(value2 + 0x618) + 1;

    *(uint32_t *)(destination1 + 1) = 0;

    *(uint32_t *)((int64_t)destination1 + 0xc) = 0x80000002;

    *destination1 = (int64_t)(destination1 + 2);

    return destination1;

  }

  return (int64_t *)0x0;

}

// @f4 0x141965b50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh {
struct PoolBlock;

// Pooled item: free-list link, payload, and the block that owns it.
struct PoolItem
{
    PoolItem* nextFree;
    uint8_t itemData[0x48];
    PoolBlock* block;  // 0x50
};

// Block of pooled items with its free list and use count.
struct PoolBlock
{
    uint8_t items[0xc00];
    PoolItem* freeList;  // 0xc00
    uint8_t padc08[0x10];
    uint32_t usedCount;  // 0xc18
};

// Item pool: the block currently handing out items.
struct ItemPool
{
    PoolBlock* current;
};

PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(ItemPool* pool);

// Takes a free item from the current block, getting a block with room first when needed.
PoolItem* hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh(ItemPool* pool)
{
    PoolBlock* block = pool->current;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(pool);
    if (block)
    {
        PoolItem* item = block->freeList;
        block->freeList = item->nextFree;
        item->block = block;
        ++block->usedCount;
        return item;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh

// @f4 0x141965ba0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:179
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle_hkgpMesh {
struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Triangle;
}

namespace hkGeometryProcessing
{

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool;

    struct __declspec(align(16)) Item
    {
        unsigned char m_data[sizeof(T)];
        Pool* m_pool;
    };

    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

    T* allocate(const T& value);

    Item* allocateItem()
    {
        Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle(this);
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = *(Item**)item;
            item->m_pool = pool;
            ++pool->m_used;
            return item;
        }
        return 0;
    }

private:
    Pool* m_firstPool;
};

}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator> LocalAllocator;
LocalAllocator::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle(LocalAllocator* allocator);

struct ListItem
{
    ListItem() {}
    ListItem(const ListItem&) {}
    void* m_next;
    void* m_prev;
};

namespace hkgpMeshBase
{

struct Triangle : ListItem
{
    void* m_vertices[3];
    unsigned __int64 m_links[3];
    float m_plane[4];
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;

    Triangle() {}
    Triangle(const Triangle& other)
    {
        m_vertices[0] = other.m_vertices[0];
        m_vertices[1] = other.m_vertices[1];
        m_vertices[2] = other.m_vertices[2];
        m_links[0] = other.m_links[0];
        m_links[1] = other.m_links[1];
        m_links[2] = other.m_links[2];
        _mm_storeu_ps(m_plane, _mm_load_ps(other.m_plane));
        m_partId = other.m_partId;
        m_planeId = other.m_planeId;
        m_material = other.m_material;
        m_tag = other.m_tag;
        m_leafIdx = other.m_leafIdx;
    }
};

}

hkgpMeshBase::Triangle* hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate(const hkgpMeshBase::Triangle& value) // src: PC_PDB_2019 0x141965ba0
{
    return new (allocateItem()) hkgpMeshBase::Triangle(value);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle_hkgpMesh

// @f4 0x141965c50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle_hkgpMesh_2 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();

Link* hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle_hkgpMesh_2

// @f4 0x141965ca0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2

// @f4 0x141965cf0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:179
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh {
struct Entry;

struct State
{
    uint8_t unk000[0xe00];
    Entry* freeEntry;
    uint8_t unke08[0x10];
    uint32_t count;
};

struct Holder
{
    State* state;
};

struct Vertex
{
    void* m_next;
    uint64_t m_prev;
    __m128 data10;
    __m128 data20;
    __m128 data30;
    __m128 data40;
    uint32_t data50;
    uint32_t data54;
};

struct Entry
{
    Entry* next;
    uint64_t unk08;
    uint8_t data10[0x10];
    uint8_t data20[0x10];
    uint8_t data30[0x10];
    uint8_t data40[0x10];
    uint32_t data50;
    uint32_t data54;
    uint64_t unk58;
    void* owner;
};

State* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(Holder* holder, Vertex* source);

Entry* hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh(Holder* holder, Vertex* source)
{
    State* state = holder->state;
    if (state == 0 || state->freeEntry == 0)
        state = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(holder, source);

    if (state != 0)
    {
        Entry* entry = state->freeEntry;
        state->freeEntry = entry->next;
        entry->owner = state;
        ++state->count;

        __m128 value;
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data10));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data10), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data20));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data20), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data30));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data30), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data40));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data40), value);
        entry->data50 = source->data50;
        entry->data54 = source->data54;
        return entry;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh

// @f4 0x141965d70  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh_2 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex();

uint64_t * hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh_2(int64_t *self)

{

  uint64_t *value1;

  int64_t value2;

  value2 = *self;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    value1[10] = 0xffffffffffffffff;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex_hkgpMesh_2

// @f4 0x141965dd0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpTriangulatorBase_DefaultEdgeData {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData();

Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpTriangulatorBase_DefaultEdgeData(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpTriangulatorBase_DefaultEdgeData

// @f4 0x141965e20  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh {
// Creates or returns the object pool.  src: traced callee
extern "C" void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(void* owner);

// The node pool; the free-list head and the live count are at +0xc00 / +0xc18.
// src: reasoned name
struct NodePool {
    uint8_t m_pad000[0xc00];
    void* m_pFreeList;  // +0xc00
    uint8_t m_padC08[0x10];
    int32_t m_iCount;   // +0xc18
};

// One node; the next link is at +0 and the owning pool at +0x50.
// src: reasoned name
struct Node {
    Node* m_pNext;       // +0x00
    uint8_t m_pad08[0x48];
    NodePool* m_pPool50; // +0x50
};

// The owner object: only the pool pointer is read.  src: reasoned name
struct Owner {
    NodePool* m_pPool;  // +0x00
};

// src: reasoned name — takes one node from the pool's free list.
Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpTriangulatorType(Owner* self)
{
    NodePool* pool = self->m_pPool;
    if (pool == NULL || pool->m_pFreeList == NULL)
        pool = (NodePool*)hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh(self);

    if (pool != NULL) {
        Node* node = (Node*)pool->m_pFreeList;
        pool->m_pFreeList = node->m_pNext;
        node->m_pPool50 = pool;
        ++pool->m_iCount;
        return node;
    }

    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh

// @f4 0x141965e70  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Triangle {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();

Link* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Triangle(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Triangle

// @f4 0x141965ec0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_2 {
// src: reasoned name. A pool of fixed-size 0x30-byte elements kept in blocks of 32 (block layout from
// hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2, which carves a new 0x620-byte block into a free list and links it at the head).
struct PoolBlock;

struct PoolElement
{
    PoolElement* nextFree;  // 00 (while free)
    char         data[0x18];
    PoolBlock*   block;     // 20 owning block (while allocated)
    char         tail[0x8];
};

struct PoolBlock
{
    PoolElement  elements[32];  // 000
    PoolElement* freeList;      // 600
    PoolBlock*   prev;          // 608
    PoolBlock*   next;          // 610
    int          numAllocated;  // 618
};

struct BlockPool;
PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(BlockPool* pool);

struct BlockPool
{
    PoolElement* Allocate();

    PoolBlock* head;  // 00
};

// src: reasoned name (takes the first free element of the head block, adding a block when it is full)
PoolElement* BlockPool::Allocate()
{
    PoolBlock* block = head;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(this);
    if (block)
    {
        PoolElement* element = block->freeList;
        block->freeList = element->nextFree;
        element->block = block;
        ++block->numAllocated;
        return element;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_2

// @f4 0x141965f10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:108
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Vertex {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex();

uint64_t * hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Vertex(int64_t *self)

{

  uint64_t *value1;

  int64_t value2;

  value2 = *self;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMeshBase_Vertex

// @f4 0x141965f60  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData {
// Heap allocator singleton and its vtable.  // src: PDB 1.10.155
struct AllocatorVTable
{
    void* destructor;
    void* (*blockAlloc)(void* self, unsigned __int64 size);
};

struct AllocatorSingleton
{
    AllocatorVTable* vtable;
};

extern AllocatorSingleton hkContainerHeapAllocator_s_alloc; // src: PDB 1.10.155

// Free-list item and pool of the edge-data pool allocator.  // src: PDB 1.10.155
struct __declspec(align(16)) Item
{
    unsigned char m_data[32];
    void* m_pool;
};

struct Pool
{
    Item m_items[32];
    Item* m_free;
    Pool* m_links[2];
    int m_used;
};

struct PoolAllocator
{
    Pool* m_firstPool;

    // hkGeometryProcessing::PoolAllocator<DefaultEdgeData, 32>::allocateNewPool  // src: PDB 1.10.155
    Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData();
};

Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData()
{
    Item* prev = nullptr;
    Pool* pool = (Pool*)hkContainerHeapAllocator_s_alloc.vtable->blockAlloc(&hkContainerHeapAllocator_s_alloc, sizeof(Pool));
    if (pool != nullptr)
    {
        for (int64_t i = 31; i >= 0; --i)
        {
            Item** current = (Item**)&pool->m_items[i];
            *current = prev;
            prev = (Item*)current;
        }
        pool->m_used = 0;
        pool->m_free = prev;
        pool->m_links[0] = nullptr;
        pool->m_links[1] = m_firstPool;
        m_firstPool = pool;
        if (pool->m_links[1] != nullptr)
            pool->m_links[1]->m_links[0] = pool;
    }
    return pool;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpTriangulatorBase_DefaultEdgeData

// @f4 0x141966000  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap hkContainerHeapAllocator_s_alloc;

// src: allocates a triangulator block and links its 32 triangle slots in
// address order.
MeshTriangleBlock *AllocateMeshTriangleBlock(MeshTrianglePool *pool) {
  MeshTriangleSlot *head = 0;
  MeshTriangleBlock *block = static_cast<MeshTriangleBlock *>(
      hkContainerHeapAllocator_s_alloc.Allocate(sizeof(MeshTriangleBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshTriangleSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh

// @f4 0x1419660a0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct Triangle
{
	Triangle* m_nextFree;
	uint64_t m_unk08;
	uint64_t m_unk10;
	uint64_t m_unk18;
	uint64_t m_unk20;
	uint64_t m_unk28;
	uint64_t m_unk30;
	uint64_t m_unk38;
	uint64_t m_unk40;
	uint64_t m_unk48;
	uint64_t m_unk50;
	uint64_t m_unk58;
	uint64_t m_unk60;
	uint64_t m_unk68;
	uint64_t m_unk70;
	uint64_t m_unk78;
};

struct Pool
{
	Triangle m_items[32];
	Triangle* m_free;
	Pool* m_next;
	Pool* m_prev;
	int m_used;
};

struct PoolAllocator
{
	Pool* m_pools;
	Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle();
};

// src: PC_PDB_2019 0x1419660a0
Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle()
{
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	Triangle* head = 0;
	Pool* pool = static_cast<Pool*>(allocator.blockAlloc(sizeof(Pool)));
	if (pool) {
		for (__int64 i = 31; i >= 0; --i) {
			Triangle* tri = &pool->m_items[i];
			tri->m_nextFree = head;
			head = tri;
		}
		pool->m_used = 0;
		pool->m_free = head;
		pool->m_next = 0;
		pool->m_prev = m_pools;
		m_pools = pool;
		if (pool->m_prev)
			pool->m_prev->m_next = pool;
	}
	return pool;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle

// @f4 0x141966140  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2 {
struct MeshVertexBlock;
struct MeshVertexSlot {
  MeshVertexSlot *next;
  MeshVertexSlot *previous;
  uint8_t geometry[32 - 2 * sizeof(void *)];
  MeshVertexBlock *block;
  uint8_t slotTail[48 - 32 - sizeof(void *)];
};
struct MeshVertexBlock {
  MeshVertexSlot slots[32];
  MeshVertexSlot *freeList;
  MeshVertexBlock *previous;
  MeshVertexBlock *next;
  int used;
};
struct MeshVertexPool {
  MeshVertexBlock *firstBlock;
  MeshVertexSlot *first;
  int count;
};
static_assert(sizeof(MeshVertexSlot) == 48, "Mesh pool slot stride");
struct MeshHeap {
  const void *const *dispatch;
  void *Allocate(int bytes) {
    typedef void *(*AllocateFn)(MeshHeap *, int);
    return reinterpret_cast<AllocateFn>(dispatch[1])(this, bytes);
  }
};
extern MeshHeap hkContainerHeapAllocator_s_alloc;

// src: allocates a triangulator block and links its 32 vertex slots in address
// order.
MeshVertexBlock *AllocateMeshVertexBlock(MeshVertexPool *pool) {
  MeshVertexSlot *head = 0;
  MeshVertexBlock *block = static_cast<MeshVertexBlock *>(
      hkContainerHeapAllocator_s_alloc.Allocate(sizeof(MeshVertexBlock)));
  if (block) {
    for (int i = 31; i >= 0; --i) {
      MeshVertexSlot *slot = &block->slots[i];
      slot->next = head;
      head = slot;
    }
    block->used = 0;
    block->freeList = head;
    block->previous = 0;
    block->next = pool->firstBlock;
    pool->firstBlock = block;
    if (block->next)
      block->next->previous = block;
  }
  return block;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2

// @f4 0x1419661e0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:127
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void *Allocate(int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Slot {
    Slot *next;
    char data[0x68];
};

struct Page {
    Slot slots[32];
    Slot *freeList;
    Page *previous;
    Page *next;
    uint32_t used;
    char pad[4];
};

struct PageList {
    Page *head;
    Page *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex();
};

Page *PageList::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex() {
    hkMemoryAllocator &allocator = hkContainerHeapAllocator_s_alloc;
    Slot *free = 0;
    Page *page = (Page *)allocator.Allocate(sizeof(Page));
    if (page) {
        for (int index = 31; index >= 0; --index) {
            Slot* slot = &page->slots[index];
            slot->next = free;
            free = slot;
        }
        page->used = 0;
        page->freeList = free;
        page->previous = 0;
        page->next = head;
        head = page;
        if (page->next)
            page->next->previous = page;
    }
    return page;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex

// @f4 0x141966300  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h:60
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_appendOrReplace {
// hkContainerHeapAllocator::s_alloc, passed to hkArrayUtil::_reserveMore as the hkMemoryAllocator.  // src: PDB 1.10.155
struct hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);  // hkArrayUtil::_reserveMore  // src: PDB 1.10.155

typedef unsigned __int64 hkUlong;  // src: PDB 1.10.155


template <typename T>
struct hkIsPodType
{
    typedef hkTypeIsPod type;
};

namespace hkArrayUtil
{
// Copies n elements into uninitialised storage.  // src: PDB 1.10.155
template <typename T>
void constructWithCopy(T* t, int n, const T& tcopy, hkTypeIsPod)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}


// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>  // src: PDB 1.10.155
struct DefaultEdgeData
{
    hkArray<hkUlong> m_tags;
    void appendOrReplace(const DefaultEdgeData* newData);
};

// hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>::appendOrReplace  // src: PDB 1.10.155
void DefaultEdgeData::appendOrReplace(const DefaultEdgeData* newData)
{
    for (int i = 0; i < newData->m_tags.getSize(); ++i)
    {
        if (m_tags.indexOf(newData->m_tags[i]) == -1)
            m_tags.pushBack(newData->m_tags[i]);
    }
}
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_appendOrReplace

// @f4 0x1419664b0  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:63
namespace ns_hkgpTopology_Edge_bindSides {
// Havok geometry-processing topology (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h).

namespace hkgpMeshBase
{
struct Edge;
struct Vertex;
struct Triangle;
}

namespace hkAlgorithm
{
template <typename T>
__forceinline void swap(T& x, T& y)
{
    T t(x);
    x = y;
    y = t;
}
}

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
struct Edge
{
    typedef EDGE tEdge;
    typedef VERTEX tVertex;
    typedef TRIANGLE tTriangle;
    typedef unsigned __int64 Uid;

    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: the index is decoded before the triangle (the game keeps the link in the triangle register and copies it for the index)
    __forceinline Edge(Uid uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(Uid)3); }

    static __forceinline int next(int i) { return (9 >> (i << 1)) & 3; }
    static __forceinline int prev(int i) { return (18 >> (i << 1)) & 3; }
    static __forceinline const EDGE& null();

    // Q14: the index is widened as unsigned in the uid (the game zero-extends it here, sign-extends it as a subscript)
    __forceinline Uid uid() const { return (Uid)m_triangle + (unsigned int)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline EDGE next() const { return EDGE(m_triangle, next(m_index)); }
    __forceinline EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
    __forceinline EDGE link() const { return EDGE(m_triangle->m_links[m_index]); }
    __forceinline void bind(const EDGE& e) const
    {
        m_triangle->m_links[m_index] = e.uid();
        if (e.isValid())
            e.m_triangle->m_links[e.m_index] = uid();
    }
    void bindSides() const;

    TRIANGLE* m_triangle;
    int m_index;
};

}

namespace hkgpMeshBase
{
// src: reasoned layout (list links first; the edge links are read at +0x28)
struct Triangle
{
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;
    __forceinline Edge() {}
    __forceinline Edge(Triangle* t, int i) : tBase(t, i) {}
    __forceinline Edge(tBase::Uid uid) : tBase(uid) {}
};
}

// The null edge is a function-local static of null() at the game's address; it is written with the game's guard by hand.
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpMeshBase;

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline const EDGE& hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}

// src: PC_PDB_2019 0x1419664b0
template <>
void hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::bindSides() const
{
    tEdge n = next().link();
    tEdge p = prev().link();
    if (p.isValid())
        hkAlgorithm::swap(n, p);
    if (n.isValid())
    {
        n.bind(p);
        next().bind(null());
        prev().bind(null());
    }
}
}   // namespace ns_hkgpTopology_Edge_bindSides

// @f4 0x1419668c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:441
namespace ns_IConvexOverlapImpl_checkOverlap {
class IConvexOverlapImpl
{
public:
    virtual void Dummy00();
    virtual float GetDistance(void* a, void* b, bool flag);
    virtual bool checkOverlap(void* a, void* b, float threshold);
};

bool IConvexOverlapImpl::checkOverlap(void* shapeA, void* shapeB, float minDist)
{
    return minDist >= GetDistance(shapeA, shapeB, true);
}
}   // namespace ns_IConvexOverlapImpl_checkOverlap

// @f4 0x141966b50  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:107
namespace ns_hkGeometryProcessing_HashTable_clear_hkgpTriangulatorBase {
// hkGeometryProcessing_HashTable_clear_hkgpTriangulatorBase: clears a Havok-style array of arrays. Destroys the inner arrays from last to
// first (freeing the 32-byte-element storage they own to the global allocator), then empties the
// outer array.

class hkMemoryAllocator
{
public:
    virtual void Unk_00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BlockFree(void* a_block, unsigned int a_bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element32
{
    unsigned char pad00[0x20];
};

struct InnerArray
{
    ~InnerArray()
    {
        size = 0;
        if (capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->BlockFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(Element32));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    Element32* data;
    int size;
    int capacityAndFlags;
};

struct OuterArray
{
    void hkGeometryProcessing_HashTable_clear_hkgpTriangulatorBase();

    InnerArray* data;
    int size;
    int capacityAndFlags;
    int unk10;
};

void OuterArray::hkGeometryProcessing_HashTable_clear_hkgpTriangulatorBase()
{
    InnerArray* elements = data;
    for (int i = size - 1; i >= 0; --i) {
        elements[i].~InnerArray();
    }
    unk10 = 0;
    size = 0;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkgpTriangulatorBase

// @f4 0x141966bf0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:107
namespace ns_hkGeometryProcessing_HashTable_clear_hkgpMesh {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct SingleEdge {
    char data[0x28];
};

struct hkItemArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(SingleEdge));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    SingleEdge* m_data;     // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct Owner
{
    hkItemArray* m_data;      // 0x00
    int m_size;                         // 0x08
    int pad0c;
    int m_count;                        // 0x10

    void hkGeometryProcessing_HashTable_clear_hkgpMesh();
};

void Owner::hkGeometryProcessing_HashTable_clear_hkgpMesh()
{
    hkItemArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_count = 0;
    m_size = 0;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkgpMesh

// @f4 0x141966c90  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:107
namespace ns_hkGeometryProcessing_HashTable_clear_hkgpMeshInternals {
class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct VertexPointer
{
    char data[0x10];
};

struct InnerArray
{
    VertexPointer* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(VertexPointer));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray
{
    InnerArray* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C
    int count10;                  // 0x10

    void hkGeometryProcessing_HashTable_clear_hkgpMeshInternals();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray::hkGeometryProcessing_HashTable_clear_hkgpMeshInternals()
{
    InnerArray* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    count10 = 0;
    size = 0;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkgpMeshInternals

// @f4 0x141966d30  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpTriangulatorBase_DefaultEdgeData {
// Havok geometry processing: empties a pool allocator of triangulator edge data by releasing its pools one by one
// (each pool is unlinked from the pool list and its block given back to the container heap allocator).
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl,
// hkContainerAllocators.h, hkMemoryAllocator.h); the instance's names and the allocator global's name from the PDB
// (src: PDB 1.10.155). The global keeps its placeholder; the edge data is a private stand-in of its size.

typedef unsigned char hkUint8;   // src: Havok 2014.1.0 SDK, hkBaseTypes.h

// src: Havok 2014.1.0 SDK, hkMemoryAllocator.h (the first slots)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

// src: Havok 2014.1.0 SDK, hkContainerAllocators.h
struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* p, int numBytes);
    };

    hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc (src: PDB 1.10.155)

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: PDB 1.10.155 (name and size)
struct hkgpTriangulatorBase
{
    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkUint8 unknown000[0x20];
    };
};

namespace hkGeometryProcessing {

// src: Havok 2014.1.0 SDK, hkGeometryProcessing.h/.inl
template <typename T, const int N, typename ALLOCATOR>
struct PoolAllocator
{
    struct Item
    {
        __declspec(align(16)) hkUint8 m_data[sizeof(T)];
        __declspec(align(16)) void*   m_pool;
    };

    struct Pool
    {
        Item  m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int   m_used;
    };

    void clear();

    void releasePool(Pool* pool)
    {
        ALLOCATOR allocatorType;
        hkMemoryAllocator& allocator(allocatorType.get(0));
        if (pool->m_links[0])
            pool->m_links[0]->m_links[1] = pool->m_links[1];
        else
            m_firstPool = pool->m_links[1];
        if (pool->m_links[1])
            pool->m_links[1]->m_links[0] = pool->m_links[0];
        allocator.blockFree(pool, sizeof(Pool));
    }

    Pool* m_firstPool;
};

}

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;

template <>
void hkGeometryProcessing::PoolAllocator<EdgeData, 32, hkContainerHeapAllocator>::clear()
{
    while (m_firstPool)
        releasePool(m_firstPool);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpTriangulatorBase_DefaultEdgeData

// @f4 0x141966da0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMesh {
struct hkMemoryAllocator {
    virtual void V0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node {
    uint8_t unk00[0xC08];
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
};

void target(List* self) {
    while (self->head) {
        Node* n = self->head;
        Node* prev = n->prev;
        Node* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0xC20);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMesh

// @f4 0x141966e10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMeshBase_Triangle {
struct hkMemoryAllocator {
    virtual void V0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node {
    uint8_t unk00[0x1008];
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
};

void target(List* self) {
    while (self->head) {
        Node* n = self->head;
        Node* prev = n->prev;
        Node* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0x1020);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMeshBase_Triangle

// @f4 0x141966e80  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMesh_2 {
struct __declspec(align(16)) MeshPoolBlock
{
    unsigned char elementStorage[0x608];
    MeshPoolBlock* previous;
    MeshPoolBlock* next;
};

struct hkMemoryAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t bytes);
    virtual void Free(void* block, int32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct MeshBlockList
{
    MeshPoolBlock* head;

    void hkGeometryProcessing_PoolAllocator_clear();
};

void MeshBlockList::hkGeometryProcessing_PoolAllocator_clear()
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    while (head)
    {
        MeshPoolBlock* block = head;
        MeshPoolBlock* previous = block->previous;
        MeshPoolBlock* next = block->next;
        if (previous)
            previous->next = next;
        else
            head = next;
        if (block->next)
            block->next->previous = block->previous;
        allocator->Free(block, sizeof(MeshPoolBlock));
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMesh_2

// @f4 0x141966ef0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:185
namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMeshBase_Vertex {
struct hkMemoryAllocator {
    virtual void V0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Node {
    uint8_t unk00[0xE08];
    Node* prev;
    Node* next;
};

struct List {
    Node* head;
};

void target(List* self) {
    while (self->head) {
        Node* n = self->head;
        Node* prev = n->prev;
        Node* next = n->next;
        if (prev) {
            prev->next = next;
        } else {
            self->head = next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        ((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Free(n, 0xE20);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_clear_hkgpMeshBase_Vertex

// @f4 0x141967050  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clear

// @f4 0x1419670f0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkgpTriangulatorBase {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clear_hkgpTriangulatorBase(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    array->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hkgpTriangulatorBase

// @f4 0x141967190  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear {
class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct SingleEdge
{
    char data[0x28];
};

struct InnerArray
{
    SingleEdge* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void ClearAndDeallocate()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(SingleEdge));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct OuterArray
{
    InnerArray* data;   // 0x00
    int size;                     // 0x08
    int capacityAndFlags;         // 0x0C

    void hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear();
};

// Deallocates every inner array (last to first) and empties the outer array.
void OuterArray::hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear()
{
    InnerArray* items = data;
    for (__int64 i = size - 1; i >= 0; --i)
        items[i].ClearAndDeallocate();
    size = 0;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clear

// @f4 0x141967230  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkgpMeshInternals {
// The allocator's interface table: the block-release entry takes the owning
// allocator, the block and its byte count.  src: RTTI
struct AllocatorVtable {
    void* allocate;
    void* deallocate;
    void* allocateCleared;
    void* reallocate;
    void (*freeBlock)(void* owner, void* block, int32_t bytes);
};

// The allocator singleton at 0x14382a4d0; its interface table comes first.  src: RTTI
struct BlockAllocator {
    AllocatorVtable* vtable;
};

extern BlockAllocator hkContainerHeapAllocator_s_alloc;

// One engine dynamic array: its block, its element count and its capacity
// together with the two high flag bits the allocator records.  src: RTTI
struct ArrayBlock {
    ArrayBlock* data;
    int32_t size;
    int32_t capacityAndFlags;
};

void hkArrayBase_clear_hkgpMeshInternals(ArrayBlock* list)
{
    ArrayBlock* data = list->data;
    int32_t count = list->size;
    for (int32_t i = count - 1; i >= 0; --i)
    {
        ArrayBlock* block = &data[i];
        int32_t capacityAndFlags = block->capacityAndFlags;
        block->size = 0;
        if (capacityAndFlags >= 0)
        {
            hkContainerHeapAllocator_s_alloc.vtable->freeBlock(&hkContainerHeapAllocator_s_alloc, block->data,
                (capacityAndFlags & 0x3fffffff) * 16);
        }
        block->data = 0;
        block->capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
    list->size = 0;
}
}   // namespace ns_hkArrayBase_clear_hkgpMeshInternals

// @f4 0x1419672d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967330  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ConcaveEdgeJob {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_ConcaveEdgeJob();
};

void BufferStub::hkArray_clearAndDeallocate_ConcaveEdgeJob()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_ConcaveEdgeJob

// @f4 0x141967390  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Triangle {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkgpMeshBase_Triangle();
};

void BufferStub::hkArray_clearAndDeallocate_hkgpMeshBase_Triangle()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Triangle

// @f4 0x1419673f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967450  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh();
};

void BufferStub::hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh

// @f4 0x1419674b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Vertex {
// Empties an hkArray of 8-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void clearAndDeallocate();

    uint64_t* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::clearAndDeallocate()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(uint64_t));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Vertex

// @f4 0x141967510  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkcdTreeQueries(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkcdTreeQueries_hkcdTreeQueriesStacks

// @f4 0x141967570  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpTriangulatorType {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct LocalItem {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalItem* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hkgpTriangulatorType();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hkgpTriangulatorType()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalItem)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpTriangulatorType

// @f4 0x1419675d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141967630  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMesh {

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A Havok-style array of 0x30-byte items: capacityAndFlags is negative when the storage is not owned.
struct Array
{
    void hkArray_clearAndDeallocate_hkgpMesh();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

// Empties the array and frees its storage.
void Array::hkArray_clearAndDeallocate_hkgpMesh()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 0x20);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh

// @f4 0x141967690  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Ring {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_Ring(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_Ring

// @f4 0x1419676f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMeshInternals_Segment {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x90);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMeshInternals_Segment

// @f4 0x141967750  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clearAndDeallocate {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0x28);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419677b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TrianglePair {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct TrianglePair {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    TrianglePair* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_TrianglePair();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_TrianglePair()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(TrianglePair)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_TrianglePair

// @f4 0x141967810  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_2 {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hkgpMesh_2(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_2

// @f4 0x141967870  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh_2 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh_2(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMeshBase_Edge_hkContainerHeapAllocator_hkgpMesh_2

// @f4 0x141967930  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_3 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkgpMesh_3(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_3

// @f4 0x1419679f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_SingleEdge {
class hkMemoryAllocator {
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* memory, uint32_t size);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

template <class T>
struct ScrapArray {
    void Free() {
        size = 0;
        int32_t current = capacity;
        if (current >= 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->Deallocate(data, (current & 0x3fffffff) * static_cast<uint32_t>(sizeof(T)));
        }
        data = 0;
        capacity = 0x80000000;
    }

    T* data;
    uint32_t size;
    int32_t capacity;
};

struct PathNode {
    uint8_t unk00[0x28];
};

struct PathGroups {
    void hkArray_clearAndDeallocate_SingleEdge();

    ScrapArray<ScrapArray<PathNode> > groups;
};

// Frees every group and then the group list.
void PathGroups::hkArray_clearAndDeallocate_SingleEdge() {
    ScrapArray<PathNode>* items = groups.data;
    for (int32_t i = static_cast<int32_t>(groups.size) - 1; i >= 0; --i) {
        items[i].Free();
    }
    groups.Free();
}
}   // namespace ns_hkArray_clearAndDeallocate_SingleEdge

// @f4 0x141967ab0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkgpMesh_4 {
// The engine's memory manager: releases a block of the given size.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, uint32_t size);
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hkgpMesh_4(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpMesh_4

// @f4 0x141967b70  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:377
namespace ns_hkgpTriangulatorType_clearEdgeData {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(void*);

void hkgpTriangulatorType_clearEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_clearEdgeData(&apArg1->m460);
}
}   // namespace ns_hkgpTriangulatorType_clearEdgeData

// @f4 0x141967b80  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.h:396
struct Key {
    char unk00[0x10];
    int major;  // 10
    int minor;  // 14
};

// src: reasoned; three-way comparison of two keys (major, then minor). Name unknown.
int hkgpTriangulatorType_Vertex_compare(const Key* a, const Key* b)
{
    if (a->major < b->major) {
        return -1;
    }
    if (a->major > b->major) {
        return 1;
    }
    if (a->minor < b->minor) {
        return -1;
    }
    return a->minor > b->minor;
}

// @f4 0x141968490  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:82
namespace ns_hkgpMesh_FanEdgeCollector_countPlanes {
struct Object
{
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
    uint32_t unk50;
    int32_t value54;
};

struct Element
{
    Object* object;
    uint64_t unk08;
};

struct FanEdgeCollector
{
    Element* m_edges_m_data;
    int32_t m_edges_m_size;
    int countPlanes();
};

struct Context
{
    uint64_t unk00;
    int32_t result;
    int32_t unk0C;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_reserve_uint64(Context* context, void* data, uint32_t capacity);
int hkMapBase_getWithDefault_uint64(Context* context, int64_t value, int flag);
void hkMapBase_insert_uint64(Context* context, void* data, int64_t value, int flag);
void hkMapBase_clearAndDeallocate_uint64(Context* context, void* data);
void hkMapBase_dtor_uint64(Context* context);

int FanEdgeCollector::countPlanes()
{
    Context planes;
    planes.unk0C = -1;
    planes.unk00 = 0;
    planes.result = 0;
    hkMapBase_reserve_uint64(&planes, &hkContainerHeapAllocator_s_alloc, 16);

    for (int i = 0; i < m_edges_m_size; ++i)
    {
        if (hkMapBase_getWithDefault_uint64(&planes, m_edges_m_data[i].object->value54, 0) == 0)
            hkMapBase_insert_uint64(&planes, &hkContainerHeapAllocator_s_alloc, m_edges_m_data[i].object->value54, 1);
    }

    int result = planes.result;
    result &= ~(1u << 31);
    hkMapBase_clearAndDeallocate_uint64(&planes, &hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&planes);
    return result;
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_countPlanes

// @f4 0x141968770  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:219
namespace ns_hkgpMeshInternals_createRing {
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(int index, Triangle* triangle) : m_triangle(triangle), m_index(index) {}

        bool hasLink() const;
        bool operator!=(const Edge& other) const { return key() != other.key(); }
        Vertex* start() const;
        Vertex* end() const;
        bool closesWith(const Edge& leading) const;

    private:
        hkUlong key() const { return reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index); }
    };

    struct Triangle
    {
        char m_privateHeader[0x10];
        Vertex* m_vertices[3];
        hkUlong m_links[3];   // The low two bits hold the adjacent edge index.
    };
};

inline bool hkgpMeshBase::Edge::hasLink() const
{
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::start() const
{
    return m_triangle->m_vertices[m_index];
}

inline hkgpMeshBase::Vertex* hkgpMeshBase::Edge::end() const
{
    // The two-bit fields of 9 encode the next edge: 1, 2, 0.
    return m_triangle->m_vertices[(hkLong(9) >> (2 * m_index)) & 3];
}

__forceinline bool hkgpMeshBase::Edge::closesWith(const Edge& leading) const
{
    const Triangle* triangle = m_triangle;
    if (!triangle) {
        return true;
    }
    const int trailingIndex = m_index;
    const int leadingIndex = leading.m_index;
    const Triangle* leadingTriangle = leading.m_triangle;
    return leadingTriangle->m_vertices[leadingIndex] == triangle->m_vertices[(hkLong(9) >> (2 * trailingIndex)) & 3] &&
           leadingTriangle->m_vertices[(hkLong(9) >> (2 * leadingIndex)) & 3] == triangle->m_vertices[trailingIndex];
}

class hkgpMeshInternals
{
public:
    struct Ring
    {
        __forceinline void* operator new(hk_size_t size)
        {
            return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
        }
        __forceinline void operator delete(void* ring, hk_size_t size)
        {
            hkMemoryRouter::getInstance().heap().blockFree(ring, static_cast<int>(size));
        }
        __forceinline ~Ring() {}

        struct Element
        {
            hkgpMeshBase::Edge m_edge;
            char m_privateData[0x30];
        };

        hkArray<Element> m_edges;
    };

    static Ring* createRing(hkgpMeshBase::Edge edge);
};

// src: PC_PDB_2019 0x141968770
hkgpMeshInternals::Ring* hkgpMeshInternals::createRing(hkgpMeshBase::Edge edge)
{
    Ring* ring = 0;
    if (!edge.hasLink()) {
        const hkgpMeshBase::Edge first = edge;
        ring = new Ring;
        do {
            ring->m_edges.expandOne().m_edge = edge;
            const int index = edge.m_index;
            const int shift = index + index;
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            if (triangle->m_vertices[(hkLong(9) >> static_cast<hkUint8>(shift)) & 3] == first.start()) {
                break;
            }
            edge = hkgpMeshBase::Edge((9 >> shift) & 3, triangle);
            while (edge.hasLink()) {
                hkUlong packed = edge.m_triangle->m_links[edge.m_index];
                int linkedIndex = static_cast<int>(packed);
                packed &= ~hkUlong(3);
                linkedIndex &= 3;
                hkgpMeshBase::Triangle* linkedTriangle = reinterpret_cast<hkgpMeshBase::Triangle*>(packed);
                edge = hkgpMeshBase::Edge((9 >> (linkedIndex + linkedIndex)) & 3, linkedTriangle);
            }
        } while (edge != first);

        if (ring->m_edges.getSize() > 0 && ring->m_edges[0].m_edge.start() != ring->m_edges.back().m_edge.end()) {
            ring->m_edges.clear();
        }
        if (ring->m_edges.getSize() < 3) {
            if (ring->m_edges.getSize() != 2 || !ring->m_edges[1].m_edge.closesWith(ring->m_edges[0].m_edge)) {
                ring->~Ring();
                Ring::operator delete(ring, sizeof(Ring));
                ring = 0;
            }
        }
    }
    return ring;
}
}   // namespace ns_hkgpMeshInternals_createRing

// @f4 0x14196ad20  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkgpMesh_hkContainerHeapAllocator_expandBy {
// src: Havok (hkArray<T>::expandBy -> hkArrayBase<T>::_expandBy for a 8-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;


struct Element
{
    char data[0x8];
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
}   // namespace ns_hkArray_hkgpMesh_hkContainerHeapAllocator_expandBy

// @f4 0x14196adb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t a, b; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_expandOne

// @f4 0x14196ae00  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkcdDynamicTree_DynamicStoragePtr {
// Havok memory allocator interface.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

struct Element16Array;

void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, Element16Array* array, int itemSize);

// hkArray<Element16> (data, size, capacity with flags in the top two bits).
struct Element16Array
{
    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    Element16& hkArray_expandOne_hkcdTreeQueries_DynamicStoragePtr();
};

// Appends one uninitialised element, growing the buffer from the container heap when full.
Element16& Element16Array::hkArray_expandOne_hkcdTreeQueries_DynamicStoragePtr()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Element16));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_expandOne_hkcdDynamicTree_DynamicStoragePtr

// @f4 0x14196ae50  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkgpTriangulatorBase {
struct FieldEntry
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct FieldEntryArray
{
    FieldEntry* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, FieldEntryArray* array, uint32_t count);

FieldEntry* hkArray_expandOne_hkgpTriangulatorBase(FieldEntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    FieldEntry* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk18 = 0;
        entry->unk08 = 0;
        entry->unk00 = 0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_expandOne_hkgpTriangulatorBase

// @f4 0x14196aeb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_Ring {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Segment { uint64_t d[8]; };
struct hkArray16 { Segment* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Segment* hkArray_expandOne_Ring(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Segment));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_Ring

// @f4 0x14196af00  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Grows the array storage by at least one element of the given size.
void hkArrayUtil_reserveMore(hkMemoryAllocator* allocator, void* array, int elementSize);

// 0x90-byte element; only its size matters here.
struct Segment
{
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct EntryArray
{
    Segment* data;
    int size;
    int capacityAndFlags;

    Segment& hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne();
};

// Appends one uninitialised element, growing the storage when it is full.
Segment& EntryArray::hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne()
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Segment));
    return data[size++];
}
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_expandOne

// @f4 0x14196af50  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_expandOne {
// src: Havok (hkArray<T, hkContainerHeapAllocator>::expandOne) for a 40-byte element: grows the array when full
// (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore), default-constructs the new last element and returns it.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element() : first(0), second(0), third(0), count(0), flags(0) {}

    void* first;      // 00
    void* second;     // 08
    void* third;      // 10
    int32_t count;    // 18
    int32_t unk1c;    // 1c
    int32_t flags;    // 20
    int32_t unk24;    // 24
};

// src: Havok (hkArray<T>)
template <class T>
class LocalHkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& expandOne()
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class LocalHkArray<Element>;
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_expandOne

// @f4 0x14196afc0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct TrianglePair { uint64_t a, b; };
struct hkArray16 { TrianglePair* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
TrianglePair* hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(TrianglePair));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_expandOne

// @f4 0x14196b010  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_VertexPointer {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct VertexPointer { uint64_t a, b; };
struct hkArray16 { VertexPointer* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
VertexPointer* hkArray_expandOne_VertexPointer(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(VertexPointer));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_VertexPointer

// @f4 0x14196b060  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_expandOne {
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);
extern char hkContainerHeapAllocator_s_alloc;

struct hkAabb
{
    char data[0x20];
};

struct Array
{
    hkAabb* hkArray_hkAabb_hkContainerHeapAllocator_expandOne();

    hkAabb* data;    // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

hkAabb* Array::hkArray_hkAabb_hkContainerHeapAllocator_expandOne()
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x20);
    return &data[size++];
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_expandOne

// @f4 0x14196b120  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:46
namespace ns_hkGeometryProcessing_HashTable_find_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int {
struct HashKey {
    uint64_t low;
    uint64_t high;
};

struct HashItem {
    HashKey key;
    uint64_t value;
    uint64_t unk18;
};

struct HashBucket {
    HashItem* items;
    int32_t count;
    int32_t pad0c;
};

struct HashTable {
    HashItem* find(uint32_t hash, const HashKey& key);

    HashBucket* buckets;
    uint32_t bucketCount;
};

// Finds the item with the key.
HashItem* HashTable::find(uint32_t hash, const HashKey& value) {
    HashBucket& bucket = buckets[static_cast<int32_t>(hash % bucketCount)];
    int32_t found = -1;
    for (int32_t i = 0; i < bucket.count; ++i) {
        if (bucket.items[i].key.low == value.low && bucket.items[i].key.high == value.high) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        return 0;
    }
    return &bucket.items[found];
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int

// @f4 0x14196b190  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:46
namespace ns_hkGeometryProcessing_HashTable_find_hkgpMesh {
namespace hkgpMesh {

struct Vertex;

struct SingleEdge
{
    bool operator==(const SingleEdge& o) const
    {
        return (m_a == o.m_a && m_b == o.m_b) || (m_a == o.m_b && m_b == o.m_a);
    }

    const Vertex* m_a;
    const Vertex* m_b;
    char m_e[16];
    int m_refs;
    int pad;
};

}

struct EdgeArray
{
    int indexOf(const hkgpMesh::SingleEdge& t) const
    {
        for (int i = 0; i < m_size; i++)
        {
            if (t == m_data[i])
                return i;
        }
        return -1;
    }

    hkgpMesh::SingleEdge* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BucketArray
{
    EdgeArray* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryProcessing {

template <class T, class A>
class HashTable
{
public:
    T* find(int hash, const T& value);

    BucketArray m_buckets;
    int m_numItems;
};

template <>
hkgpMesh::SingleEdge* HashTable<hkgpMesh::SingleEdge, void>::find(int hash, const hkgpMesh::SingleEdge& value)
{
    int b = (unsigned int)hash % (unsigned int)m_buckets.m_size;
    EdgeArray& bucket = m_buckets.m_data[b];
    int index = bucket.indexOf(value);
    if (index != -1)
        return &bucket.m_data[index];
    return 0;
}

}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpMesh

// @f4 0x14196b220  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:143
namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals {
namespace hkgpMeshInternals { struct VertexPointer { const hkVector4f* m_vertex; void* m_data; }; }
struct VPArray { hkgpMeshInternals::VertexPointer* m_data; int m_size; int m_cap; };
struct VPArrayArray { VPArray* m_data; int m_size; int m_cap; };
static inline int indexOfVertex(const VPArray& arr, const hkVector4f& v)
{
    for (int i = 0; i < arr.m_size; i++)
    {
        if ((_mm_movemask_ps(_mm_cmpeq_ps(arr.m_data[i].m_vertex->m_quad, v.m_quad)) & 7) == 7)
            return i;
    }
    return -1;
}
namespace hkGeometryProcessing {
class HashTable
{
public:
    VPArrayArray m_buckets;
    int m_numItems;
    hkgpMeshInternals::VertexPointer* find(const hkgpMeshInternals::VertexPointer& value);
};
// src: PC_PDB_2019 0x14196b220
hkgpMeshInternals::VertexPointer* HashTable::find(const hkgpMeshInternals::VertexPointer& value)
{
    const hkVector4f& v = *value.m_vertex;
    float f[3];
    f[0] = ((const float*)&v)[0];
    f[1] = ((const float*)&v)[1];
    f[2] = ((const float*)&v)[2];
    unsigned int h = (*(unsigned int*)&f[0]) * 0x402e2f4bu ^ (*(unsigned int*)&f[1]) * 0x4037bad5u;
    h ^= (*(unsigned int*)&f[2]) * 0x728eebf3u;
    int bi = (int)(h % (unsigned int)m_buckets.m_size);
    VPArray& b = m_buckets.m_data[bi];
    int idx = indexOfVertex(b, v);
    return idx != -1 ? &b.m_data[idx] : 0;
}
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals

// @f4 0x14196b2e0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:46
namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals_VertexPointer_int {
namespace hkgpMeshInternals {
struct VertexPointer {
	const hkVector4f* m_vertex;
	void* m_data;
};
}

namespace hkGeometryProcessing {
template <typename T, typename A>
class HashTable {
public:
	T* find(int hash, const T& value);
	hkArray<hkArray<T, A>, A> m_buckets;
	int m_numItems;
};

// src: PC_PDB_2019 0x14196b2e0
template <>
hkgpMeshInternals::VertexPointer*
HashTable<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>::find(int hash, const hkgpMeshInternals::VertexPointer& value)
{
	hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>& bucket = m_buckets[(unsigned)hash % (unsigned)m_buckets.getSize()];
	int index = -1;
	for (int i = 0; i < bucket.getSize(); i++) {
		if (bucket[i].m_vertex->equal(*value.m_vertex).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
			index = i;
			break;
		}
	}
	if (index == -1) {
		return 0;
	}
	return &bucket[index];
}
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpMeshInternals_VertexPointer_int

// @f4 0x14196b820  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:403
namespace ns_hkgpTriangulatorType_flipEdge {
namespace hkGeometryProcessing
{
template <class Value, class Allocator>
struct HashTable;

template <class Value, int BlockSize, class Allocator>
struct PoolAllocator
{
    struct Block;
    Block* m_blocks;
};
}

// src: PC_PDB_2019
class hkgpTriangulatorBase
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <class Allocator>
    struct DefaultEdgeData;

    template <class EdgeData>
    struct EdgeDataPolicy
    {
    };

    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy : EdgeDataPolicy<EdgeData>
    {
        struct EdgeDataBox;
        hkGeometryProcessing::HashTable<EdgeDataBox, Allocator>* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EdgeData, 32, Allocator> m_edgeDataAllocator;

        template <class Edge>
        Edge flipEdge(const Edge& edge) const;
    };
};

// src: reasoned names based on the directed triangle topology
namespace hkgpTopology
{
__forceinline int previousIndex(int index)
{
    return (0x12 >> (2 * index)) & 3;
}

__forceinline int nextIndex(int index)
{
    return (0x09 >> (2 * index)) & 3;
}

template <class Derived, class TriangulationVertex, class TriangulationTriangle, class VertexRef>
struct Edge
{
    TriangulationTriangle* m_triangle;
    int m_index;

    __forceinline Edge(TriangulationTriangle* triangle, int index) : m_triangle(triangle), m_index(index)
    {
    }

    __forceinline explicit Edge(uintptr_t packed)
    {
        m_index = static_cast<int>(packed) & 3;
        m_triangle = reinterpret_cast<TriangulationTriangle*>(packed & ~uintptr_t(3));
    }

    __forceinline Derived previous() const
    {
        const int index = previousIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived next() const
    {
        const int index = nextIndex(m_index);
        return Derived(m_triangle, index);
    }

    __forceinline Derived link() const
    {
        return m_triangle->m_neighbors[m_index].getEdge();
    }

    // src: PC_PDB_2019 0x141973630
    __forceinline Derived master() const
    {
        const int index = m_index;
        const VertexRef destination = end();
        const VertexRef origin = start();
        TriangulationTriangle* const triangle = m_triangle;
        if (origin->compare(*destination) > 0)
        {
            const auto opposite = triangle->m_neighbors[index];
            if (opposite.isValid())
            {
                return opposite.getEdge();
            }
        }
        return Derived(triangle, index);
    }

    __forceinline VertexRef& start() const
    {
        return m_triangle->m_vertices[m_index];
    }

    __forceinline VertexRef& end() const
    {
        return m_triangle->m_vertices[nextIndex(m_index)];
    }

    __forceinline void bind(const Edge& opposite) const
    {
        m_triangle->m_neighbors[m_index].setEdge(static_cast<const Derived&>(opposite));
        if (opposite.m_triangle)
        {
            opposite.m_triangle->m_neighbors[opposite.m_index].setEdge(
                static_cast<const Derived&>(*this));
        }
    }

    // src: PC_PDB_2019 0x14196b370
    __forceinline Derived flip() const
    {
        const Derived opposite = link();
        const Derived previousEdge = previous();
        const Derived oppositePrevious = opposite.previous();
        start() = oppositePrevious.start();
        opposite.start() = previousEdge.start();

        opposite.bind(previousEdge.link());
        bind(oppositePrevious.link());
        previousEdge.bind(oppositePrevious);

        return previous();
    }
};
}

// src: PC_PDB_2019
template <class Allocator, class VertexData, class TriangleData, class EdgeData,
          class EdgePolicy, int VertexLimit, int VertexAlignment, int Options, int Mode>
class hkgpTriangulatorType
{
public:
    struct TriangulationVertex;
    struct TriangulationTriangle;

    struct Edge : hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*>
    {
        typedef hkgpTopology::Edge<Edge, TriangulationVertex, TriangulationTriangle, TriangulationVertex*> Base;

        __forceinline Edge(TriangulationTriangle* triangle, int index) : Base(triangle, index)
        {
        }

        __forceinline explicit Edge(uintptr_t packed) : Base(packed)
        {
        }

        __forceinline int getAndClearConstraint() const
        {
            const Edge edge = this->master();
            const int bit = 1 << edge.m_index;
            const unsigned int mask = static_cast<unsigned int>(bit) & edge.m_triangle->m_constraints;
            edge.m_triangle->m_constraints &= ~mask;
            return static_cast<int>(mask);
        }

        __forceinline void setConstrained() const
        {
            const Edge edge = this->master();
            edge.m_triangle->m_constraints |= 1 << edge.m_index;
        }

        // src: PC_PDB_2019 0x14196b4a0
        __forceinline Edge flip() const
        {
            const int constrained = this->previous().getAndClearConstraint();
            const int oppositeConstrained = this->link().previous().getAndClearConstraint();
            const Edge edge = Base::flip();
            if (constrained)
            {
                edge.link().next().setConstrained();
            }
            if (oppositeConstrained)
            {
                edge.next().setConstrained();
            }
            return edge;
        }
    };

    struct EdgeLink
    {
        uintptr_t m_packedEdge;

        __forceinline bool isValid() const
        {
            return (m_packedEdge >> 2) != 0;
        }

        __forceinline Edge getEdge() const
        {
            return Edge(m_packedEdge);
        }

        __forceinline void setEdge(const Edge& edge)
        {
            m_packedEdge = reinterpret_cast<uintptr_t>(edge.m_triangle) +
                           static_cast<unsigned int>(edge.m_index);
        }
    };

    // src: reasoned names based on the planar coordinates and list links
    struct TriangulationVertex : VertexData
    {
        TriangulationVertex* m_next;
        TriangulationVertex* m_prev;
        int m_x;
        int m_y;

        __forceinline int compare(const TriangulationVertex& other) const
        {
            if (m_x < other.m_x)
            {
                return -1;
            }
            if (m_x > other.m_x)
            {
                return 1;
            }
            if (m_y < other.m_y)
            {
                return -1;
            }
            if (m_y > other.m_y)
            {
                return 1;
            }
            return 0;
        }

    };

    // src: reasoned names based on triangle connectivity and constraint flags
    struct TriangulationTriangle : TriangleData
    {
        TriangulationTriangle* m_next;
        TriangulationTriangle* m_prev;
        TriangulationVertex* m_vertices[3];
        EdgeLink m_neighbors[3];
        unsigned short m_tag;
        unsigned short m_constraints : 3;
    };
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> MeshEdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<MeshEdgeData, hkContainerHeapAllocator> MeshEdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                            hkgpTriangulatorBase::TriangleBase, MeshEdgeData, MeshEdgePolicy,
                            -1, 4, 15, 0>::Edge MeshEdge;

struct MeshEdgePolicyShim
{
    MeshEdge hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const;
};

// src: PC_PDB_2019 0x14196b820
MeshEdge MeshEdgePolicyShim::hkgpTriangulatorType_flipEdge(const MeshEdge& edge) const
{
    return edge.flip();
}
}   // namespace ns_hkgpTriangulatorType_flipEdge

// @f4 0x14196c370  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:257
namespace ns_hkgpMesh_ExternShape_getBoundingBox {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

void hkAabbUtil_calcAabb_hkVector4f_int(void*, int, void*);

void* hkgpMesh_ExternShape_getBoundingBox(Object* apArg1, void* apArg2)
{
    hkAabbUtil_calcAabb_hkVector4f_int(apArg1->m8, apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpMesh_ExternShape_getBoundingBox

// @f4 0x14196c3a0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:248
namespace ns_hkgpMesh_TriangleShape_getBoundingBox {
class hkVector4f { public: __m128 m_quad; };

namespace hkAabbUtil { void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut); }

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };

namespace hkgpMesh {
struct IConvexOverlap {
    struct IConvexShape {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual hkAabb getBoundingBox() const = 0;
    };
};

struct TriangleShape : public IConvexOverlap::IConvexShape {
    virtual hkAabb getBoundingBox() const;
    Triangle* m_triangle;
};

// src: PC_PDB_2019 0x14196c3a0
hkAabb TriangleShape::getBoundingBox() const
{
    hkVector4f x[3];
    x[0] = m_triangle->v0->pos;
    x[1] = m_triangle->v1->pos;
    x[2] = m_triangle->v2->pos;
    hkAabb aabb;
    hkAabbUtil::calcAabb(x, 3, aabb);
    return aabb;
}
}
}   // namespace ns_hkgpMesh_TriangleShape_getBoundingBox

// @f4 0x14196c540  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:547
namespace ns_hkgpMesh_getCentroid {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkGeometryProcessing_computeMedian(void*, void*, void*, void*);

void* hkgpMesh_getCentroid(void* apArg1, Object* triangle)
{
    hkGeometryProcessing_computeMedian(apArg1, &triangle->m10->m20, &triangle->m18->m20, &triangle->m20->m20);
    return apArg1;
}
}   // namespace ns_hkgpMesh_getCentroid

// @f4 0x14196e740  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:343
namespace ns_hkgpTriangulatorType_getEdgeData {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_getEdgeData(void*);

void hkgpTriangulatorType_getEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_getEdgeData(&apArg1->m460);
}
}   // namespace ns_hkgpTriangulatorType_getEdgeData

// @f4 0x14196e830  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.h:263
namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpMeshBase {
namespace hkgpMeshBase {
struct Edge;
struct Vertex;
struct Triangle;
}

static inline bool floatLess(float a, float b)
{
    return _mm_comilt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

static inline bool floatGreater(float a, float b)
{
    return _mm_comigt_ss(_mm_set_ss(a), _mm_set_ss(b)) != 0;
}

namespace meshData {

struct MeshVertex
{
    void* m_next;
    void* m_prev;
    char m_source[16];
    float m_position[4];

    float positionAt(int component) const { return m_position[component]; }

    int compare(const MeshVertex& other) const
    {
        for (int component = 0; component < 3; ++component)
        {
            if (m_position[component] < other.m_position[component])
                return -1;
            if (m_position[component] > other.m_position[component])
                return 1;
        }
        return 0;
    }
};

struct MeshTriangle
{
    void* m_next;
    void* m_prev;
    MeshVertex* m_vertices[3];
    unsigned __int64 m_links[3];
};

struct MeshEdge
{
    MeshTriangle* m_triangle;
    int m_index;

    MeshEdge(MeshTriangle* t, int i) : m_triangle(t), m_index(i) {}

    bool isValid() const { return m_triangle != 0; }
};

}

template <class T>
struct MeshList
{
    void* m_allocator;
    T* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    struct EdgeIterator
    {
        meshData::MeshEdge m_edge;

        EdgeIterator(meshData::MeshEdge first) : m_edge(first)
        {
            if (!m_edge.isValid())
                return;
            meshData::MeshTriangle* triangle = m_edge.m_triangle;
            meshData::MeshVertex* endVertex = triangle->m_vertices[(0x09 >> (m_edge.m_index << 1)) & 3];
            meshData::MeshVertex* startVertex = triangle->m_vertices[m_edge.m_index];
            const char* endPosition = reinterpret_cast<const char*>(endVertex->m_position);
            __int64 vertexDelta = reinterpret_cast<const char*>(startVertex) - reinterpret_cast<const char*>(endVertex);
            int component = 0;
            while (component < 3)
            {
                float startValue = *reinterpret_cast<const float*>(endPosition + vertexDelta);
                float endValue = *reinterpret_cast<const float*>(endPosition);
                if (floatLess(startValue, endValue))
                    return;
                if (floatGreater(startValue, endValue))
                {
                    if ((triangle->m_links[m_edge.m_index] & ~(unsigned __int64)3) != 0)
                        next();
                    return;
                }
                endPosition += 4;
                ++component;
            }
        }

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

private:
    MeshList<meshData::MeshVertex> m_vertices;
    MeshList<meshData::MeshTriangle> m_triangles;
};

// src: PC_PDB_2019 0x14196e830
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::EdgeIterator
    hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::getEdgeIterator() const
{
    return EdgeIterator(meshData::MeshEdge(m_triangles.m_used, 0));
}
}   // namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpMeshBase

// @f4 0x14196e910  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:130
namespace ns_hkgpMeshInternals_VertexPointer_getHash {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    float xyz[3];
    uint8_t unknown00c[4];
};

namespace hkgpMeshInternals
{
    struct VertexPointer
    {
        const hkVector4f* vertex;
        void* data;

        unsigned int getHash() const;
    };
}

namespace hkgpMeshInternals
{
    unsigned int VertexPointer::getHash() const
    {
        float xyz[3];
        xyz[0] = vertex->xyz[0];
        xyz[1] = vertex->xyz[1];
        xyz[2] = vertex->xyz[2];
        unsigned int hash0 = *(const unsigned int*)&xyz[0] * 0x402e2f4b;
        unsigned int hash1 = *(const unsigned int*)&xyz[1] * 0x4037bad5;
        unsigned int hash2 = *(const unsigned int*)&xyz[2] * 0x728eebf3;
        return hash0 ^ hash1 ^ hash2;
    }
}

unsigned int hkgpMeshInternals_VertexPointer_getHash(const hkgpMeshInternals::VertexPointer* object)
{
    return object->getHash();
}
}   // namespace ns_hkgpMeshInternals_VertexPointer_getHash

// @f4 0x14196e960  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:268
namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_getMaxIndex {
extern const char str_Not_implemented[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common_2[];

void hkErrStream_ctor(void* buffer, void* source, uint32_t size);
void hkOstream_operator_shl_char_2(void* message, const char* text);
int hkError_messageError(uint32_t id, void* buffer, const char* file, int line);
void hkErrStream_dtor(void* message);

int hkgpMesh_IConvexOverlap_IConvexShape_getMaxIndex()
{
    uint8_t ostr[0x20];
    uint8_t assertBuf[0x200];

    hkErrStream_ctor(ostr, assertBuf, 0x200);
    hkOstream_operator_shl_char_2(ostr, str_Not_implemented);

    if (hkError_messageError(0xcfa7dfcc, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common_2, 0x10c))
        __debugbreak();

    hkErrStream_dtor(ostr);
    return 0;
}
}   // namespace ns_hkgpMesh_IConvexOverlap_IConvexShape_getMaxIndex

// @f4 0x14196ec00  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:265
namespace ns_hkgpMesh_ExternShape_getSupportingVertex {
class hkgpMesh
{
public:
    class IConvexOverlap
    {
    public:
        class IConvexShape
        {
        public:
            virtual ~IConvexShape();
            virtual int getMaxIndex() const;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
        };
    };

    struct ExternShape : IConvexOverlap::IConvexShape
    {
        virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
        const hkVector4f* m_vertices;
        int m_numVertices;
    };
};

// src: PC_PDB_2019 0x14196ec00
void hkgpMesh::ExternShape::getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const
{
    int bestIndex = 0;
    hkSimdReal best = m_vertices[0].dot<3>(direction);
    for (int i = 1; i < m_numVertices; ++i)
    {
        hkSimdReal projection = m_vertices[i].dot<3>(direction);
        if (projection > best)
        {
            best = projection;
            bestIndex = i;
        }
    }
    out = m_vertices[bestIndex];
    out.setInt24W(bestIndex);
}
}   // namespace ns_hkgpMesh_ExternShape_getSupportingVertex

// @f4 0x14196ed50  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:399
namespace ns_IConvexOverlapImpl_ShapeInterface_getSupportingVertices {

struct IConvexShape {
    virtual void VFunc0() const;
    virtual void getMaxIndex() const;
    virtual void getSupportingVertex(const hkVector4f& direction, hkcdVertex* vertexOut) const;
};

struct IConvexOverlapImpl {
    struct ShapeInterface {
        virtual ~ShapeInterface();
        virtual void getSupportingVertices(
            void const* __restrict shapeA,
            hkVector4f const& directionA,
            void const* __restrict shapeB,
            hkTransformf const& aTb,
            hkcdVertex* __restrict vertexAinAOut,
            hkcdVertex* __restrict vertexBinBOut,
            hkVector4f* vertexBinAOut) const;
    };
};

static __forceinline void TransformVertexPos(hkVector4f* out, const hkTransformf& t, hkVector4fParameter b) {
    hkVector4f tb;
    tb.setMul(t.getColumn<1>(), b.getComponent<1>());
    tb.addMul(t.getColumn<0>(), b.getComponent<0>());
    tb.addMul(t.getColumn<2>(), b.getComponent<2>());
    out->setAdd(tb, t.getTranslation());
}

// src: PC_PDB_2019 0x14196ed50
void IConvexOverlapImpl::ShapeInterface::getSupportingVertices(
    void const* __restrict shapeA,
    hkVector4f const& directionA,
    void const* __restrict shapeB,
    hkTransformf const& aTb,
    hkcdVertex* __restrict vertexAinAOut,
    hkcdVertex* __restrict vertexBinBOut,
    hkVector4f* vertexBinAOut) const {
    hkVector4f directionB;
    directionB.setNeg<4>(directionA);
    directionB._setRotatedInverseDir(aTb.getRotation(), directionB);
    static_cast<const IConvexShape*>(shapeA)->getSupportingVertex(directionA, vertexAinAOut);
    static_cast<const IConvexShape*>(shapeB)->getSupportingVertex(directionB, vertexBinBOut);
    TransformVertexPos(vertexBinAOut, aTb, *vertexBinBOut);
}
}   // namespace ns_IConvexOverlapImpl_ShapeInterface_getSupportingVertices

// @f4 0x14196eff0  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_hasKey_Triangle {
int hkMapBase_findKey_uint64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey_Triangle(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_hasKey_Triangle

// @f4 0x14196f020  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_hasKey_Vertex {
int hkMapBase_findKey_uint64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value stays within the limit to *result and returns result (a second copy). Name unknown.
bool* hkPointerMap_hasKey_Vertex(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_hasKey_Vertex

// @f4 0x14196f0f0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:105
namespace ns_hkgpMesh_FanEdgeCollector_incVerticesTag {

struct FanEdgeCollector {
    Edge* m_edges_m_data;
    int m_edges_m_size;
    void incVerticesTag(int amount);
};

struct Target {
    char unk00[0x54];
    int value;
};

void FanEdgeCollector::incVerticesTag(int id)
{
    int index = 0;
    if (m_edges_m_size > 0) {
        uint64_t offset = 0;
        do {
            Edge* base = m_edges_m_data;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target* target = *(Target**)((char*)object + slot * 8 + 0x10);
            target->value += id;
            ++index;
            offset += 0x10;
        } while (index < m_edges_m_size);
    }
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_incVerticesTag

// @f4 0x14196f200  Havok/common/base/container/array/hkarray.inl:236
// Source-level names for the lookup structures.

struct LookupKey
{
    uint64_t first;
    uint64_t second;
};

struct LookupEntry
{
    uint64_t first;
    uint64_t second;
    uint64_t unused0;
    uint64_t unused1;
    uint64_t unused2;
};

struct LookupList
{
    LookupEntry* data;
    int32_t count;
};

// hkArrayBase_hkgpMesh_SingleEdge_indexOf: linear search for a key that matches an entry's two
// quadwords in either order, starting at the given index.
int hkArrayBase_hkgpMesh_SingleEdge_indexOf(LookupList* list, const LookupKey* key, int start, int end)
{
    if (end < 0)
        end = list->count;

    for (int i = start; i < end; ++i)
    {
        const LookupEntry& entry = list->data[i];
        if (key->first == entry.first && key->second == entry.second)
            return i;
        if (key->first == entry.second && key->second == entry.first)
            return i;
    }
    return -1;
}

// @f4 0x14196f310  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:146
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_hkgpMesh {
extern uint8_t hkContainerHeapAllocator_s_alloc[]; // the heap allocator

// src: reasoned (a 32-byte entry keyed at 0x10)
struct Entry
{
    Entry()
    {
        unk18 = NULL;
        unk08 = NULL;
        unk00 = NULL;
    }

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    key;   // 0x10
    void*    unk18; // 0x18
};

// src: modding community (hkArray)
struct LocalHkArray
{
    Entry* data;             // 0x00
    int32_t          size;             // 0x08
    int32_t          capacityAndFlags; // 0x0C
};

void hkArrayUtil_reserveMore(void* allocator, LocalHkArray* array, int32_t itemSize); // grows the array

// src: reasoned (buckets of entries)
struct BucketMap
{
    Entry* hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_hkgpMesh(const Entry& entry);

    LocalHkArray* buckets;    // 0x00
    uint32_t           numBuckets; // 0x08
    uint32_t           unk0C;
    int32_t            count;      // 0x10
};

// Adds the entry to its key's bucket; returns the stored copy.
Entry* BucketMap::hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_hkgpMesh(const Entry& value)
{
    void* key = value.key;
    ++count;
    int32_t index = (uint32_t)(uintptr_t)key % numBuckets;
    LocalHkArray& bucket = buckets[index];
    if (bucket.size == (bucket.capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, &bucket, sizeof(Entry));
    new (&bucket.data[bucket.size]) Entry();
    Entry& dest = bucket.data[bucket.size++];
    dest = value;
    return &bucket.data[bucket.size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_hkgpMesh

// @f4 0x14196f3c0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:57
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int {
struct Elem
{
    uint64_t a;     // 0x00
    uint64_t b;     // 0x08
    uint64_t c;     // 0x10
    uint64_t d;     // 0x18

    Elem() throw() { d = 0; b = 0; a = 0; }
};

struct Bucket
{
    Elem* data;       // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, Bucket* bucket, int elemSize);

struct Table
{
    Bucket* buckets;  // 0x00
    uint32_t bucketCount;       // 0x08
    uint32_t count;             // 0x0c
    uint32_t pad10;

    Elem* hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int(uint32_t hash, const Elem* item);
};

Elem* Table::hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int(uint32_t hash, const Elem* value)
{
    ++pad10;
    Bucket* bucket = &buckets[(int)(hash % bucketCount)];
    if (bucket->size == (int)(bucket->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x20);
    Elem* slot = &bucket->data[bucket->size];
    if (slot)
        new (slot) Elem();
    Elem* dst = &bucket->data[bucket->size];
    ++bucket->size;
    *dst = *value;
    return &bucket->data[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpTriangulatorBase_SparseEdgeDataPolicy_DefaultEdgeData_EdgeDataBox_int

// @f4 0x14196f470  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:57
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(void*, void*, int);

struct Object {
    void* buckets;
    int32_t bucketCount;
    int32_t padC;
    int32_t numItems;
};

struct SingleEdge {
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    uint64_t m18;
    uint64_t m20;
};

struct Bucket {
    SingleEdge* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

SingleEdge* hkGeometryProcessing_HashTable_insert_hkgpMesh(Object* table, uint32_t hash, const SingleEdge* value)
{
    table->numItems++;
    Bucket* bucket = (Bucket*)((uint8_t*)table->buckets + (uint64_t)(int64_t)(int32_t)(hash % (uint32_t)table->bucketCount) * 16);
    if (bucket->size == (int32_t)(bucket->capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 40);
    }
    SingleEdge* newEntry = (SingleEdge*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    if (newEntry != nullptr) {
        newEntry->m0 = 0;
        newEntry->m8 = 0;
        newEntry->m10 = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x18) = 0;
        *(uint32_t*)((uint8_t*)newEntry + 0x20) = 0;
    }
    SingleEdge* dst = (SingleEdge*)((uint8_t*)bucket->data + (uint64_t)(int64_t)bucket->size * 40);
    bucket->size = bucket->size + 1;
    dst->m0 = value->m0;
    dst->m8 = value->m8;
    dst->m10 = value->m10;
    dst->m18 = value->m18;
    dst->m20 = value->m20;
    return (SingleEdge*)((uint8_t*)bucket->data + (uint64_t)(int64_t)(bucket->size - 1) * 40);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMesh

// @f4 0x14196f540  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:146
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals {
// Spatial hash insert: hashes the item's position (bit patterns of x, y, z) to a bucket, appends the 16-byte item to
// that bucket's array (growing it through the container heap allocator when full) and returns the stored copy.

struct VertexPointer
{
	const float* position;  // 00
	uint64_t data;          // 08
};

struct Bucket
{
	VertexPointer& ExpandOne() { return data[size++]; }

	VertexPointer* data;              // 00
	int32_t size;                // 08
	int32_t capacityAndFlags;    // 0C
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(hkContainerHeapAllocator* a_allocator, Bucket* a_array, int32_t a_elementSize);

union PositionKey
{
	float f[3];
	uint32_t bits[3];
};

struct SpatialHash
{
	VertexPointer* hkGeometryProcessing_HashTable_insert_hkgpMeshInternals(const VertexPointer& a_item);

	Bucket* buckets;      // 00
	uint32_t numBuckets;  // 08
	uint32_t unk0C;       // 0C
	int32_t count;        // 10
};

VertexPointer* SpatialHash::hkGeometryProcessing_HashTable_insert_hkgpMeshInternals(const VertexPointer& value)
{
	PositionKey key;
	key.f[0] = value.position[0];
	key.f[1] = value.position[1];
	key.f[2] = value.position[2];
	++count;
	uint32_t hash = (key.bits[0] * 0x402E2F4B) ^ (key.bits[1] * 0x4037BAD5) ^ (key.bits[2] * 0x728EEBF3);
	Bucket* bucket = &buckets[static_cast<int32_t>(hash % numBuckets)];
	if (bucket->size == (bucket->capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, sizeof(VertexPointer));
	bucket->ExpandOne() = value;
	return &bucket->data[bucket->size - 1];
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals

// @f4 0x14196f610  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:57
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer_int {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct VertexPointer {
    uint64_t unk00;
    uint64_t unk08;
};

struct Bucket {
    VertexPointer* data;
    uint32_t count;
    uint32_t flags;
};

extern "C" VertexPointer* hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer_int(Cls* self, uint32_t hash, VertexPointer* value)
{
    ++self->unk10;
    uint32_t idx = hash % self->unk08;
    int64_t off = static_cast<int64_t>(static_cast<int32_t>(idx)) * 16;
    Bucket* bucket = reinterpret_cast<Bucket*>(
        static_cast<uint8_t*>(self->unk00) + off);
    uint32_t masked = bucket->flags & 0x3FFFFFFF;
    if (bucket->count == masked) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, bucket, 0x10);
    }
    int32_t n = static_cast<int32_t>(bucket->count);
    VertexPointer* slot = reinterpret_cast<VertexPointer*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(n) * 16);
    bucket->count = static_cast<uint32_t>(n + 1);
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    int32_t last = static_cast<int32_t>(bucket->count) - 1;
    return reinterpret_cast<VertexPointer*>(
        reinterpret_cast<uint8_t*>(bucket->data) + static_cast<int64_t>(last) * 16);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpMeshInternals_VertexPointer_int

// @f4 0x14196f6f0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:1517
namespace ns_hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh {
struct Arg3;
struct Arg2;

struct Arg3
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x10];
	unsigned int u10;
	unsigned int u14;
};

void hkgpTriangulatorType_insertEdge_int(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned char, unsigned __int64);

unsigned __int64 hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* v0, Arg3* v1, unsigned char conform, unsigned __int64 data)
{
	hkgpTriangulatorType_insertEdge_int(auiArg0, auiArg1, v0->u10, v0->u14, v1->u10, v1->u14, (unsigned char)((unsigned char)conform), data);
	return auiArg1;
}
}   // namespace ns_hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh

// @f4 0x14196f740  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:1505
namespace ns_hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh_2 {
struct QueryResult;
struct QueryOptions;

struct GridPosition
{
    struct Coordinates
    {
        int32_t x;
        int32_t y;
    };

    static const size_t CoordinatesOffset = 0x10;

    const Coordinates& GetCoordinates() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const Coordinates*>(storage + CoordinatesOffset);
    }
};

struct GridQuery
{
    QueryResult* hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh_2(QueryResult* result, const GridPosition* start,
                              const GridPosition* destination, bool allowPartial,
                              const QueryOptions* options);
};

void hkgpTriangulatorType_insertEdge_int(GridQuery* query, QueryResult* result, int32_t startX, int32_t startY,
                   int32_t destinationX, int32_t destinationY, bool allowPartial,
                   const QueryOptions* options);

QueryResult* GridQuery::hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh_2(QueryResult* result, const GridPosition* v0,
                                     const GridPosition* v1, bool conform,
                                     const QueryOptions* data)
{
    hkgpTriangulatorType_insertEdge_int(this, result, v0->GetCoordinates().x, v0->GetCoordinates().y,
                  v1->GetCoordinates().x, v1->GetCoordinates().y,
                  conform, data);
    return result;
}
}   // namespace ns_hkgpTriangulatorType_insertEdge_Vertex_hkgpMesh_2

// @f4 0x141970d20  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:1308
namespace ns_hkgpTriangulatorType_insertVertex_Vertex {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    int m14; // +0x14
};

void hkgpTriangulatorType_insertVertex_Location(void*, void*, int, int, unsigned char, void*, unsigned char);
void hkgpTriangulatorType_locateVertex(void*, void*, int, int);

void* hkgpTriangulatorType_insertVertex_Vertex(void* apArg1, void* apArg2, Object* v, unsigned char conform)
{
    unsigned char tmp[32];
    int value2 = v->m10;
    int value = v->m14;
    hkgpTriangulatorType_locateVertex(apArg1, tmp, v->m10, v->m14);
    hkgpTriangulatorType_insertVertex_Location(apArg1, apArg2, value2, value, conform, tmp, 0);
    return apArg2;
}
}   // namespace ns_hkgpTriangulatorType_insertVertex_Vertex

// @f4 0x141970da0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:1300
namespace ns_hkgpTriangulatorType_insertVertex_int {
// The scratch block the first helper fills.  src: reasoned name
struct TempBlock
{
    uint8_t m_auField[0x20];
};

extern "C" void hkgpTriangulatorType_locateVertex(void* self, TempBlock* pTemp);
extern "C" void hkgpTriangulatorType_insertVertex_Location(void* self, void* pArg2, uint32_t uiArg3, uint32_t uiArg4,
                              uint8_t ucArg5, TempBlock* pTemp, uint8_t ucArg7);

// Prepares the scratch block and forwards the request.  src: reasoned name
void* hkgpTriangulatorType_insertVertex_int(void* self, void* pArg2, uint32_t x, uint32_t y, uint8_t conform)
{
    TempBlock location;
    hkgpTriangulatorType_locateVertex(self, &location);
    hkgpTriangulatorType_insertVertex_Location(self, pArg2, x, y, conform, &location, 0);

    return pArg2;
}
}   // namespace ns_hkgpTriangulatorType_insertVertex_int

// @f4 0x141973630  Havok/common/internal/geometryprocessing/topology/hkgpTopology.h:147
namespace ns_hkgpTopology_Edge_master {
// src: PC_PDB_2019 0x141973630

struct Vertex
{
    char pad00[0x10];
    int m_x;   // 0x10
    int m_y;   // 0x14

    int compare(const Vertex& other) const
    {
        if (m_x < other.m_x) return -1;
        if (m_x > other.m_x) return 1;
        if (m_y < other.m_y) return -1;
        if (m_y > other.m_y) return 1;
        return 0;
    }
};

struct Triangle
{
    char pad00[0x10];
    Vertex* m_vertices[3];   // 0x10
    uintptr_t m_links[3];              // 0x28

    Vertex* vertex(int i) const { return m_vertices[i]; }
    unsigned ip1mod3(unsigned i) const { return (0x09 >> (i << 1)) & 3; }
    uintptr_t link(int i) const { return m_links[i]; }
};

struct Edge
{
    Triangle* m_triangle;   // 0x00
    int m_index;                      // 0x08

    Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}
    Edge(uintptr_t uid) : m_triangle(nullptr), m_index(0)
    {
        m_index = (int)(uid & 3);
        uintptr_t cleared = uid & ~(uintptr_t)3;
        m_triangle = *(Triangle**)&cleared;
    }

    Triangle* triangle() const { return m_triangle; }
    bool isValid() const { return triangle() != nullptr; }
    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Vertex& start() const { return *m_triangle->vertex(m_index); }
    Vertex& end() const { return *m_triangle->vertex((int)m_triangle->ip1mod3((unsigned)m_index)); }
    bool isNaked() const { return !link().isValid(); }
    bool isOrdered() const
    {
        int c = start().compare(end());
        if (c < 0) return true;
        if (c > 0) return false;
        return true;
    }
    bool isMaster() const { return isOrdered() || isNaked(); }

    Edge master() const;
};

Edge Edge::master() const
{
    if (isMaster()) return Edge(m_triangle, m_index);
    return link();
}
}   // namespace ns_hkgpTopology_Edge_master

// @f4 0x1419737f0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:453
namespace ns_hkgpTriangulatorType_newTriangleNoRoot {
// Layouts this function needs; include/ does not declare these types yet. Field names are
// offsets, not meanings: this function only writes the fields named here.

struct Owner {
    char unknown_00[0x38];
    char field_38;   // the sub-object the called function takes; only its address is used here
};

// The record the called function returns. The entry is dropped when it returns null.
#pragma pack(push, 1)
struct EntryNode {
    char unknown_00[0x10];
    void* field_10;
    void* field_18;
    void* field_20;
    char unknown_28[0x1a];
    unsigned short field_42;
    unsigned short field_44;
};
#pragma pack(pop)

extern EntryNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(void* container, void* value10, void* value18, void* value20);

void hkgpTriangulatorType_newTriangleNoRoot(Owner* self, void* a, void* b, void* c)
{
    EntryNode* node = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh(&self->field_38, a, b, c);

    if (node != 0) {
        node->field_10 = a;
        node->field_18 = b;
        node->field_42 = 0;
        node->field_44 = 0;
        node->field_20 = c;
    }
}
}   // namespace ns_hkgpTriangulatorType_newTriangleNoRoot

// @f4 0x141973840  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:431
namespace ns_hkgpTriangulatorType_newVertex {
struct hkContainerHeapAllocator;
struct hkgpTriangulatorBase;
struct hkgpTriangulatorBase__TriangleBase;
struct hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_;
struct hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_;

template <typename A, typename V, typename T, typename E, typename P, int I, int J, int K, int L>
struct hkgpTriangulatorType;

struct hkgpTriangulatorBase__VertexBase
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0> Triangulator;

struct TriangulatorVertex
{
    unsigned char pad00[0x10];
    int x;
    int y;
    unsigned __int64 flags;
};

struct VertexList
{
    unsigned char pad00[0x20];
};

extern "C" TriangulatorVertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2(VertexList* list);

template <>
struct hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase__VertexBase, hkgpTriangulatorBase__TriangleBase, hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator_, hkgpTriangulatorBase__SparseEdgeDataPolicy_hkgpTriangulatorBase__DefaultEdgeData_hkContainerHeapAllocator__hkContainerHeapAllocator_, -1, 4, 15, 0>
{
    typedef TriangulatorVertex Vertex;

    Vertex* newVertex(int x, int y, unsigned int constraint);
};

// src: PC_PDB_2019 0x141973840
Triangulator::Vertex* Triangulator::newVertex(int x, int y, unsigned int constraint)
{
    Vertex* vertex = hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2((VertexList*)((unsigned char*)this + 0x20));
    if (vertex)
    {
        unsigned int value = constraint;
        vertex->x = x;
        vertex->y = y;
        unsigned int low = value & 1;
        unsigned __int64 wide = low;
        unsigned __int64 shifted = wide;
        unsigned __int64 masked = wide;
        shifted >>= 2;
        masked &= 3;
        shifted = ~shifted;
        shifted <<= 2;
        vertex->flags = masked | shifted;
    }
    return vertex;
}
}   // namespace ns_hkgpTriangulatorType_newVertex

// @f4 0x141973b90  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:170
namespace ns_hkgpTriangulatorType_notInCircle {
// src: Havok 2014 SDK Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl:169-182 (notInCircle); minimal class shell, names per PDB
template<class T0, class T1, class T2, class T3, class T4, int V5, int V6, int V7, int V8> class hkgpTriangulatorType;
class hkgpTriangulatorBase
{
public:
    struct TriangleBase { };
    struct VertexBase { };
    template<class T0> struct DefaultEdgeData { };
    template<class T0, class T1> struct SparseEdgeDataPolicy { };
};
template<> class hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0>
{
public:
    static unsigned int notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy);
};
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,hkgpTriangulatorBase::TriangleBase,hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,hkContainerHeapAllocator>,-1,4,15,0> hkgpTri;

unsigned int hkgpTri::notInCircle(int ax, int ay, int bx, int by, int cx, int cy, int dx, int dy)
{
    ax -= dx; ay -= dy;
    bx -= dx; by -= dy;
    cx -= dx; cy -= dy;
    const __int64 d0 = (__int64)(ax * by - bx * ay);
    const __int64 d1 = (__int64)(bx * cy - cx * by);
    const __int64 d2 = (__int64)(cx * ay - ax * cy);
    const __int64 l0 = (__int64)(ax * ax + ay * ay);
    const __int64 l1 = (__int64)(bx * bx + by * by);
    const __int64 l2 = (__int64)(cx * cx + cy * cy);
    return (unsigned int)(((l0 * d1 + l1 * d2 + l2 * d0) * (__int64)(-1)) >= 0);
}
}   // namespace ns_hkgpTriangulatorType_notInCircle

// @f4 0x141974640  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:108
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NearestFeaturePolicy_processLeaf_hkgpMeshBase {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
    };
};
struct NearestFeaturePolicy
{
    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
    unsigned int processLeaf(hkgpMeshBase::Triangle* triangle,
        const hkVector4f& point, hkSimdFloat32& distanceSquared);
};

// src: PC_PDB_2019 0x141974640
unsigned int NearestFeaturePolicy::processLeaf(hkgpMeshBase::Triangle* triangle,
    const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    hkVector4f v[3] = {
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[0]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[1]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[2]) + 32)
    };
    hkVector4f c, n;
    hkSimdFloat32 sqd = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], n, &c);
    if (sqd.isLess(distanceSquared))
    {
        distanceSquared = sqd;
        m_nearestTriangle = triangle;
        m_normal = n;
        m_coordinates = c;
    }
    return 1;
}

}   // namespace ns_NearestFeaturePolicy_processLeaf_hkgpMeshBase
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141974700  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:195
namespace ns_hkgpMeshInternals_SimpleCollector_processLeaf {
// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

namespace hkcdDynamicTree {

struct DynamicStoragePtr {};

// CodecRawUlong node: a leaf keeps its user data where an internal node keeps its second child.
struct Node {
    hkVector4f m_aabbMin;
    hkVector4f m_aabbMax;
    hkUlong m_parent;
    hkUlong m_firstChild;
    void* m_leafData;
};

template <typename Storage>
struct Tree {
    struct NodeContext {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const Node* m_node;
        uint32_t m_index;
    };
};

}  // namespace hkcdDynamicTree

namespace hkgpMeshInternals {

struct SimpleCollector {
    hkArrayBase<void*> m_triangles;

    unsigned int processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974700
unsigned int SimpleCollector::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_triangles._pushBack(hkContainerHeapAllocator_s_alloc, leaf.m_node->m_leafData);
    return 1;
}

}  // namespace hkgpMeshInternals
}   // namespace ns_hkgpMeshInternals_SimpleCollector_processLeaf

// @f4 0x141974760  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:207
namespace ns_hkgpMeshInternals_TriangleOverlap_processLeaf {
class hkVector4f { public: __m128 m_quad; };

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };
struct Node { char pad[0x30]; Triangle* tri; };

struct NodeContext { char aabb[0x20]; Node* m_node; unsigned long long m_index; };

namespace hkgpMeshInternals {
struct TriangleOverlap
{
    unsigned int m_found;
    unsigned int pad[3];
    hkVector4f m_vertices[3];
    unsigned int processLeaf(const NodeContext& leaf);
};

// src: PC_PDB_2019 0x141974760
unsigned int TriangleOverlap::processLeaf(const NodeContext& leaf)
{
    const Triangle* t = leaf.m_node->tri;
    hkVector4f v[3];
    v[0] = t->v0->pos;
    v[1] = t->v1->pos;
    v[2] = t->v2->pos;
    m_found |= hkcdIntersectTriangleTriangle(m_vertices, v);
    return m_found == 0;
}
}
}   // namespace ns_hkgpMeshInternals_TriangleOverlap_processLeaf

// @f4 0x1419747c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:31
namespace ns_TrianglePairCollector_processLeaves {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(uint64_t, uint64_t, uint64_t);

uint32_t TrianglePairCollector_processLeaves(int64_t *self,int64_t a,int64_t b)

{

  uint64_t *destination1;

  self = (int64_t *)*self;

  if (*(uint32_t *)(self + 1) == (*(uint32_t *)((int64_t)self + 0xc) & 0x3fffffff)) {

    hkArrayUtil_reserveMore((uint64_t)(reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc)),(uint64_t)(self),(uint64_t)(0x10));

  }

  destination1 = (uint64_t *)((int64_t)(int)self[1] * 0x10 + *self);

  *(int *)(self + 1) = (int)self[1] + 1;

  *destination1 = *(uint64_t *)(*(int64_t *)(a + 0x20) + 0x30);

  destination1[1] = *(uint64_t *)(*(int64_t *)(b + 0x20) + 0x30);

  return static_cast<uint32_t>(1);

}
}   // namespace ns_TrianglePairCollector_processLeaves

// @f4 0x141974840  Havok/geometry/internal/algorithms/treequeries/hkcdTreeQueriesStacks.inl:64
namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStoragePtr {
struct Heap;
struct EntryArray;
extern Heap hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(Heap* heap, EntryArray* array, int32_t elementSize);

struct Entry
{
    std::aligned_storage<16, 8>::type data;
};

struct EntryArray
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;

    Entry* hkcdTreeQueriesStacks_Dynamic_push_DynamicStoragePtr();
};

Entry* EntryArray::hkcdTreeQueriesStacks_Dynamic_push_DynamicStoragePtr()
{
    if (count == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, sizeof(Entry));

    Entry* entry = &entries[count];
    ++count;
    return entry;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_push_DynamicStoragePtr

// @f4 0x141974890  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkgpMeshInternals {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkgpMeshInternals

// @f4 0x1419748f0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141974950  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_pushBack

// @f4 0x1419749b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkgpMeshBase {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkgpMeshBase

// @f4 0x141974a10  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkgpTriangulatorType {
struct Elem
{
    uint64_t q[2];
};

inline void* operator new(size_t, void* p) throw() { return p; }

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

struct hkArray
{
    Elem* data;           // 0x00
    int size;                       // 0x08
    int capacityAndFlags;           // 0x0C

    void hkArray_pushBack_hkgpTriangulatorType(const Elem* value);
};

void hkArray::hkArray_pushBack_hkgpTriangulatorType(const Elem* e)
{
    if (size == (capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 0x10);
    new (&data[size]) Elem(*e);
    ++size;
}
}   // namespace ns_hkArray_pushBack_hkgpTriangulatorType

// @f4 0x141974a70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack {

struct EntryArray
{
    Edge* entries;
    int32_t size;
    uint32_t capacityAndFlags;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(HeapAllocator* allocator, EntryArray* array, uint32_t elementSize);

void hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(EntryArray* array, const Edge& e)
{
    if (array->size == static_cast<int32_t>(array->capacityAndFlags & 0x3fffffffu))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, sizeof(Edge));
    new (array->entries + array->size) Edge(e);
    ++array->size;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141974ad0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_pushBack {
namespace hkgpMeshInternals {

__declspec(align(16)) struct Segment
{
    unsigned char m_vertices[32];
    unsigned char m_normals[32];
    unsigned char m_offsets[32];
    unsigned char m_offsetsValues[32];
    bool m_valid[2];
    bool m_planar;
    int m_depth;
};

}

class hkMemoryAllocator { };

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

extern "C" { extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; }

struct hkArrayBaseSeg
{
    hkgpMeshInternals::Segment* m_data;
    int m_size;
    int m_capacity;
};

// src: PC_PDB_2019 0x141974ad0
void hkArrayPushBack(hkArrayBaseSeg* arr, hkgpMeshInternals::Segment const& e)
{
    int capacity = arr->m_capacity & 0x3fffffff;
    if (arr->m_size == capacity)
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, arr, 144);
    }

    hkgpMeshInternals::Segment* dest = arr->m_data + arr->m_size;
    if (dest)
    {
        *dest = e;
    }
    arr->m_size++;
}
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_pushBack

// @f4 0x141974c90  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:66
namespace ns_hkgpAbstractMeshDefinitions_List_release_Triangle {
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x1020-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block
{
    char cStorage[0x1008];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block* pPrev;          // 1008
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block* pNext;          // 1010
    int iUseCount;                       // 1018
    int iPad101C;                        // 101C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* pPrev;        // 08
    char cData[0x60];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block* pBlock;         // 70
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* item)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* pNext = item->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Element* pPrev = item->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block* pBlock = item->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_Block));
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_Triangle

// @f4 0x141974d10  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:66
// Frees one element of a block-pooled list: unlinks the element from the owner's list of live elements, then drops
// its block's use count; an unused 0x620-byte block is unlinked from the owner's block list and returned to the
// Havok container heap. Name unknown.
struct hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block
{
    char cStorage[0x608];                // 000
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block* pPrev;          // 608
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block* pNext;          // 610
    int iUseCount;                       // 618
    int iPad61C;                         // 61C
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element
{
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* pNext;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* pPrev;        // 08
    char cData[0x10];                    // 10
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block* pBlock;         // 20
};

struct hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Owner
{
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block* pBlocks;        // 00
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* pElements;    // 08
    int iElementCount;                   // 10

    void hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType(hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* apElement);
};

void hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Owner::hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType(hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* apElement)
{
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* pNext = apElement->pNext;
    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Element* pPrev = apElement->pPrev;
    if (pNext)
    {
        pNext->pPrev = pPrev;
    }
    if (pPrev)
    {
        pPrev->pNext = pNext;
    }
    else
    {
        pElements = pNext;
    }
    --iElementCount;

    hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block* pBlock = apElement->pBlock;
    if (--pBlock->iUseCount == 0)
    {
        if (pBlock->pPrev)
        {
            pBlock->pPrev->pNext = pBlock->pNext;
        }
        else
        {
            pBlocks = pBlock->pNext;
        }
        if (pBlock->pNext)
        {
            pBlock->pNext->pPrev = pBlock->pPrev;
        }
        hkContainerHeapAllocator().get(pBlock).blockFree(pBlock, sizeof(hkgpAbstractMeshDefinitions_List_release_hkgpTriangulatorType_Block));
    }
}

// @f4 0x141974d90  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:66
namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_BaseVertex {
struct Group {
    uint8_t body[0xe08];
    Group* prev;
    Group* next;
    int32_t count;
};

struct Node {
    Node* prev;
    Node* next;
    uint8_t body[0x50];
    Group* group;
};

struct Allocator {
    void** vtable;
};

struct List {
    Group* head;
    Node* tail;
    int32_t count;
    void Remove(Node* n);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

typedef void (*FreeFn)(Allocator*, Group*, uint32_t);

void List::Remove(Node* item)
{
    Node* p = item->prev;
    Node* nx = item->next;
    if (p) {
        p->next = nx;
    }
    if (nx) {
        nx->prev = p;
    } else {
        tail = p;
    }
    --count;
    Group* g = item->group;
    if (--g->count == 0) {
        Group* gp = g->prev;
        Group* gn = g->next;
        if (gp) {
            gp->next = gn;
        } else {
            head = gn;
        }
        if (g->next) {
            g->next->prev = g->prev;
        }
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->blockFree(g, 0xe20);
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_release_hkgpMeshBase_BaseVertex

// @f4 0x141974e10  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:169
namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpTriangulatorBase {
// The registry node owning a pool entry: doubly linked and reference counted.  src: reasoned name
struct PoolOwner {
    uint8_t pad000[0x608];
    PoolOwner* prev;    // 0x608
    PoolOwner* next;    // 0x610
    uint32_t refCount;  // 0x618
};

// A pool entry: the data block, the size/flags word, and the owning registry node.
// The size/flags word and the registry pointer are shared with the pool's readers.
// src: reasoned name
struct PoolEntry {
    void* data;                     // 0x00
    uint32_t field08;               // 0x08
    volatile int32_t sizeFlags;     // 0x0c
    uint8_t pad010[0x10];
    PoolOwner* volatile owner;      // 0x20
};

// The block allocator's virtual table.  src: reasoned name
struct AllocatorVTable {
    void* pad000[0x10 / 8];
    void (*releaseNode)(void* allocator, void* node, uint32_t size);  // 0x10
    void* pad018;
    void (*releaseBlock)(void* allocator, void* block, uint32_t size);  // 0x20
};

struct Allocator {
    AllocatorVTable* vtable;  // 0x00
};
extern "C" Allocator hkContainerHeapAllocator_s_alloc;

// Releases the entry's data block and unlinks and frees the owning registry node when
// this was its last entry.  src: reasoned name
void hkGeometryProcessing_PoolAllocator_release_hkgpTriangulatorBase(PoolOwner** head, PoolEntry* object)
{
    if (object == NULL)
        return;

    int32_t sizeFlags = object->sizeFlags;
    object->field08 = 0;
    if (sizeFlags >= 0)
        hkContainerHeapAllocator_s_alloc.vtable->releaseBlock(&hkContainerHeapAllocator_s_alloc, object->data,
                                           (uint32_t)(sizeFlags & 0x3fffffff) * 8);

    object->data = NULL;
    object->sizeFlags = 0x80000000;

    PoolOwner* owner = object->owner;
    if (--owner->refCount == 0) {
        if (owner->prev != NULL)
            owner->prev->next = owner->next;
        else
            *head = owner->next;
        if (owner->next != NULL)
            owner->next->prev = owner->prev;
        hkContainerHeapAllocator_s_alloc.vtable->releaseNode(&hkContainerHeapAllocator_s_alloc, owner, 0x620);
    }
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_release_hkgpTriangulatorBase

// @f4 0x141975270  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:149
namespace ns_hkGeometryProcessing_HashTable_remove_hkgpMesh {
// src: PC_PDB_2019 0x141975270
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp

struct EdgeDataBox {
    void* m_vertices[2];
    unsigned long long m_hash;
    void* m_data;
    bool operator==(EdgeDataBox const& o) const {
        return m_vertices[0] == o.m_vertices[0] && m_vertices[1] == o.m_vertices[1];
    }
};

struct Table {
    hkArray< hkArray<EdgeDataBox, hkContainerHeapAllocator>, hkContainerHeapAllocator > m_buckets;
    int m_numItems;
};

void hkGeometryProcessing_HashTable_remove(Table* t, EdgeDataBox const& value) {
    unsigned long long hash = value.m_hash;
    --t->m_numItems;
    int idx = (unsigned int)hash % t->m_buckets.getSize();
    hkArray<EdgeDataBox, hkContainerHeapAllocator>& bucket = t->m_buckets[idx];
    if (bucket.indexOf(value) >= 0)
        bucket.removeAt(bucket.indexOf(value));
}
}   // namespace ns_hkGeometryProcessing_HashTable_remove_hkgpMesh

// @f4 0x1419755a0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve {
// The global allocator used by the array.  src: reasoned name
extern "C" char hkContainerHeapAllocator_s_alloc[];

// Resizes the array from the source array.  src: traced callee
extern "C" void hkArrayUtil_reserve(void* out, void* allocator, void* array,
                              int32_t count, int32_t elementSize);

// The source array: the capacity word with its high flag bits at 0x0c.
// src: reasoned name
struct CountArray {
    uint8_t pad00[0x0c];
    uint32_t capacity;  // 0x0c
};

// Grows the destination to the requested size, doubling the source capacity
// when that is larger.  src: reasoned name
void* hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve(CountArray* source, void* out, int32_t size)
{
    int32_t capacity = (int32_t)(source->capacity & 0x3fffffff);
    if (capacity < size) {
        int32_t doubled = capacity + capacity;
        if (size < doubled)
            size = doubled;

        hkArrayUtil_reserve(out, hkContainerHeapAllocator_s_alloc, source, size, 0x10);
    } else {
        *(int32_t*)out = 0;
    }

    return out;
}
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_reserve

// @f4 0x141975600  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkgpTriangulatorType {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_reserve_hkgpTriangulatorType(uint64_t arg1, uint64_t arg2, uint64_t size)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(size)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(size)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(size), 16);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_reserve_hkgpTriangulatorType

// @f4 0x141975660  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;


// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// class key unknown (no RTTI)
class hkgpMeshBase {
public:
    // class key unknown (no RTTI)
    struct Edge {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};


// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>::reserve(int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        return hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(hkgpMeshBase::Edge));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve

// @f4 0x1419756d0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerHeapAllocator_s_alloc[];

uint64_t hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly(uint64_t arg1, uint64_t arg2, uint64_t size)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(size)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerHeapAllocator_s_alloc), arg1, static_cast<uint32_t>(size), 8);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_reserveExactly

// @f4 0x141975720  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh {
struct MeshPool
{
    char m_items[0xc08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc;

struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xc20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh

// @f4 0x1419757b0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex {
struct Node {
    char pad[0x1008];
    Node* prev;           // 0x1008
    Node* next;           // 0x1010
};

struct hkMemoryAllocator {
    virtual void d0();
    virtual void d1();
    virtual void Free(void* block, size_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct List {
    Node* head;           // 0x00
    void* tail;                     // 0x08
    uint32_t count;                 // 0x10

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex();
};

void List::hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex()
{
    while (head) {
        Node* node = head;
        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;
        if (node->next)
            node->next->prev = node->prev;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(node, 0x1020);
    }
    tail = 0;
    count = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex

// @f4 0x141975840  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2 {

extern uint8_t hkContainerHeapAllocator_s_alloc[];

__forceinline hkMemoryAllocator* GetAllocator() {
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

struct PoolBlock {
    uint8_t unk00[0x608];
    PoolBlock* prev;
    PoolBlock* next;
    uint8_t unk618[8];
};

struct BlockPool {
    void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2();

    PoolBlock* head;
    uint64_t used;
    uint32_t count;
};

// Unlinks and frees every block.
void BlockPool::hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2() {
    while (head) {
        PoolBlock* block = head;
        if (block->prev) {
            block->prev->next = block->next;
        } else {
            head = block->next;
        }
        if (block->next) {
            block->next->prev = block->prev;
        }
        GetAllocator()->blockFree(block, sizeof(PoolBlock));
    }
    used = 0;
    count = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2

// @f4 0x1419758d0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:18
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase {
// hkGeometryProcessing::PoolAllocator<T,N,A>::Pool: a 0xe20-byte chunk whose
// link pair sits at the tail of the chunk (previous, next). // src: PDB 1.10.155
struct MeshPool
{
    char m_items[0xe08];
    MeshPool* m_links[2];
};

struct MeshAllocatorVtable
{
    void* m_unused0;
    void* m_unused1;
    void (*m_blockFree)(void* allocator, void* block, unsigned int size);
};

struct AllocatorObject
{
    MeshAllocatorVtable* m_vtable;
};

extern AllocatorObject hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// hkgpAbstractMeshDefinitions::List<...>: allocator state, current item and
// count of items in use. // src: PDB 1.10.155
struct MeshList
{
    MeshPool* m_firstPool;
    void* m_used;
    unsigned int m_numUsed;

    void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase();  // hkgpAbstractMeshDefinitions::List<...>::reset()  // src: PDB 1.10.155
};

void MeshList::hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase()
{
    if (m_firstPool)
    {
        while (m_firstPool)
        {
            MeshPool* pool = m_firstPool;
            MeshPool* previous = pool->m_links[0];
            MeshPool* next = pool->m_links[1];
            if (previous != nullptr)
                previous->m_links[1] = next;
            else
                m_firstPool = next;
            if (pool->m_links[1] != nullptr)
                pool->m_links[1]->m_links[0] = pool->m_links[0];
            hkContainerHeapAllocator_s_alloc.m_vtable->m_blockFree(&hkContainerHeapAllocator_s_alloc, pool, 0xe20);
        }
    }
    m_used = nullptr;
    m_numUsed = 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase

// @f4 0x141975a10  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:127
namespace ns_hkgpAbstractMesh_reset_hkgpTriangulatorType {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);

void hkgpAbstractMesh_reset_hkgpTriangulatorType(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpTriangulatorType

// @f4 0x141975a30  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:127
namespace ns_hkgpAbstractMesh_reset_hkgpMeshBase {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(void*);

void hkgpAbstractMesh_reset_hkgpMeshBase(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMeshBase_Triangle_BaseVertex(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpMeshBase

// @f4 0x141975e40  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:57
namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

void hkgpMeshInternals_ConcaveEdgeJob_run(void*);

void hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run(Object* apArg1)
{
    hkgpMeshInternals_ConcaveEdgeJob_run(apArg1->m40);
}
}   // namespace ns_hkgpJobQueue_Box_hkgpMeshInternals_ConcaveEdgeJob_Handle_run

// @f4 0x141976720  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:24
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh {
struct Elem40 {
    char pad[40];
};

struct BucketTable {
    hkArray<hkArray<Elem40>> m_buckets;
    int m_count;

    void hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh(int numBuckets);
};

void BucketTable::hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh(int size) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(size);
    for (int i = 0; i < size; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMesh

// @f4 0x1419768b0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.inl:24
namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMeshInternals {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void reset(int numBuckets);
};

void BucketTable::reset(int size) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(size);
    for (int i = 0; i < size; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_setBucketsCount_hkgpMeshInternals

// @f4 0x141977540  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:361
namespace ns_hkgpTriangulatorType_setEdgeData {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(void*);

void hkgpTriangulatorType_setEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(&apArg1->m460);
}
}   // namespace ns_hkgpTriangulatorType_setEdgeData

// @f4 0x141977550  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.h:436
namespace ns_hkgpMesh_Location_setInside {
extern __m128 g_vectorfConstants_1_m128_f32_0;

struct Location
{
    uint8_t unk00[0x50];
    __m128 field50;
    void setInside();
};

void Location::setInside()
{
    field50 = g_vectorfConstants_1_m128_f32_0;
}
}   // namespace ns_hkgpMesh_Location_setInside

// @f4 0x141977560  Havok/common/base/math/matrix/hkMatrix4Util.inl:119
void hkMatrix4UtilAlgo_setInverse_hkMatrix4f(void*);

void* hkMatrix4UtilImpl_float_setInverse(void* apArg1)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4f(apArg1);
    return apArg1;
}

// @f4 0x1419776a0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize

// @f4 0x141977700  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_2 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int minCapacity, int sizeElem);
};

struct hkgpMeshBase { struct Vertex; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141977700
template <>
void hkArray<hkgpMeshBase::Vertex*, hkContainerHeapAllocator>::setSize(int size, hkgpMeshBase::Vertex* const& fill)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < size)
    {
        int newCapacity = size < capacity * 2 ? capacity * 2 : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkgpMeshBase::Vertex*));
    }
    int count = size - m_size;
    __int64 n = count;
    hkgpMeshBase::Vertex** p = m_data + m_size;
    __int64 i = 0;
    if (count > 0)
    {
        do
        {
            p[i] = fill;
            ++i;
        } while (i < n);
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_2

// @f4 0x1419777a0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_Vertex {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_setSize_hkgpMeshBase(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace ns_hkArray_setSize_Vertex

// @f4 0x141977a00  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkgpMesh {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141977a00
    void setSize(int size)
    {
        this->_setSize(Allocator::get(this), size);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpMesh

// @f4 0x141977b00  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkgpMeshInternals {

// src: Havok 2014 SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

	template <typename T> static __forceinline void destruct(T* array, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			array[i].~T();
	}

	template <typename T> static __forceinline void construct(T* array, int numElements)
	{
		for (int i = 0; i < numElements; ++i)
			::new (array + i) T();
	}
};


template <typename T, typename Allocator> class hkArray : public hkArrayBase<T>
{
public:
	hkArray() {}
	~hkArray() { releaseMemory(); }

	void releaseMemory()
	{
		this->m_size = 0;
		if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(this).bufFree(this->m_data, this->getCapacity() * sizeof(T));
		this->m_data = 0;
		this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	void setSize(int n);
};

// src: Havok 2014 SDK (hkArray.inl)
template <typename T, typename Allocator> void hkArray<T, Allocator>::setSize(int size)
{
	const int cap = this->getCapacity();
	if (cap < size)
	{
		const int cap2 = 2 * cap;
		const int newSize = (size < cap2) ? cap2 : size;
		hkArrayUtil::_reserve(Allocator::get(this), this, newSize, sizeof(T));
	}
	hkArrayUtil::destruct(this->m_data + size, this->m_size - size);
	hkArrayUtil::construct(this->m_data + this->m_size, size - this->m_size);
	this->m_size = size;
}

namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		void* m_vertex;
		int m_index;
	};
}

// src: PC_PDB_2019 0x141977b00 (Havok hkgpMesh.cpp)
template void hkArray<hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpMeshInternals

// @f4 0x141977c40  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:96
namespace ns_hkgpMesh_FanEdgeCollector_setVerticesTag {

struct FanEdgeCollector {
    Edge* m_edges_m_data;
    int m_edges_m_size;
    void setVerticesTag(int amount);
};

struct Target {
    char unk00[0x54];
    int value;
};

void FanEdgeCollector::setVerticesTag(int id)
{
    int index = 0;
    if (m_edges_m_size > 0) {
        uint64_t offset = 0;
        do {
            Edge* base = m_edges_m_data;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target* target = *(Target**)((char*)object + slot * 8 + 0x10);
            target->value = id;
            ++index;
            offset += 0x10;
        } while (index < m_edges_m_size);
    }
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_setVerticesTag

// @f4 0x141977e20  Havok/common/internal/geometryprocessing/topology/hkgpTopology.h:186
namespace ns_hkgpTopology_Edge_tryBind {
namespace hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        char reserved[0x10];
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];
    };

    static __forceinline unsigned int ip1mod3(int i)
    {
        return (unsigned int)(((__int64)9 >> (i << 1)) & 3);
    }

    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;

        __forceinline bool isValid() const { return m_triangle != nullptr; }

        __forceinline Vertex*& start() const { return m_triangle->m_vertices[(int)m_index]; }

        __forceinline Vertex*& end() const { return m_triangle->m_vertices[ip1mod3((int)m_index)]; }

        __forceinline unsigned __int64 uid() const { return (unsigned __int64)m_triangle + m_index; }

        __forceinline bool canBind(const Edge& edge) const
        {
            return (!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()));
        }

        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->m_links[(int)m_index] = edge.uid();
            if (edge.isValid())
                edge.m_triangle->m_links[(int)edge.m_index] = uid();
        }
    };
}

namespace hkgpTopology
{
    template <typename E, typename V, typename T, typename P>
    struct Edge : E
    {
        bool tryBind(Edge const& edge) const;
    };
}

// src: PC_PDB_2019 0x141977e20
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::tryBind(
    hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*> const& edge) const
{
    const bool cb(canBind(edge));
    if (cb)
        bind(edge);
    return cb;
}
}   // namespace ns_hkgpTopology_Edge_tryBind

// @f4 0x142ae3480  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:446
void atexit_gIConvexOverlapImpl();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object gIConvexOverlapImpl is statically initialised with the IConvexOverlapImpl vtable)
// Registers the exit-time destructor of that IConvexOverlapImpl object.
int RegisterExitDestructor_IConvexOverlapImpl()
{
    return atexit_atonexit(atexit_gIConvexOverlapImpl);
}
