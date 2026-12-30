// Functions of Havok/geometry/internal/types/hkcdWingedEdge in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"

// @f4 0x141946560  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkcdWingedEdge(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141946580  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkcdWingedEdge(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1419465b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// src: REASONED: clears the sign bit of each of the four 32-bit lanes of a vector.

__m128 hkMath_quadFabs_hkcdWingedEdge(const __m128& v)
{
    const __m128i shifted = _mm_slli_epi32(_mm_castps_si128(v), 1);
    return _mm_castsi128_ps(_mm_srli_epi32(shifted, 1));
}

// @f4 0x1419465d0  Havok/geometry/internal/types/hkcdWingedEdge.cpp:18
namespace ns_hkcdWingedEdge_codeBegin {
// src: PC_PDB_2019 0x1419465d0
class hkcdWingedEdge {
public:
    static void codeEnd();
};

void hkcdWingedEdge::codeEnd()
{
}
}   // namespace ns_hkcdWingedEdge_codeBegin

// @f4 0x1419465e0  Havok/geometry/internal/types/hkcdWingedEdge.cpp:211
namespace ns_hkcdWingedEdge_codeEnd {
// src: PC_PDB_2019 0x1419465e0
class hkcdWingedEdge {
public:
    static void codeEnd();
};

void hkcdWingedEdge::codeEnd()
{
}
}   // namespace ns_hkcdWingedEdge_codeEnd

// @f4 0x1419465f0  Havok/geometry/internal/types/hkcdWingedEdge.cpp:175
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkcdWingedEdge_Triangle_calculateTriangleData {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

class hkcdWingedEdge
{
public:
    struct Triangle;

    struct WingedEdgeVertex
    {
        hkVector4f m_position;
    };

    struct Edge
    {
        WingedEdgeVertex* m_start;
        Edge* m_twin;
        Triangle* m_triangle;
        Edge* m_next;
    };

    struct Triangle
    {
        void calculateTriangleData();

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
    };
};

// src: PC_PDB_2019 0x1419465f0
void hkcdWingedEdge::Triangle::calculateTriangleData()
{
    const hkVector4f& v1 = m_edge[0].m_start->m_position;
    const hkVector4f& v2 = m_edge[1].m_start->m_position;
    const hkVector4f& position2 = m_edge[2].m_start->m_position;
    hkVector4f a;
    a.setSub(v1, v2);
    hkVector4f b;
    b.setSub(v2, position2);

    hkVector4f normal;
    normal.setCross(a, b);
    normal.normalize<3>();
    m_normal = normal;
    normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
}
}   // namespace ns_hkcdWingedEdge_Triangle_calculateTriangleData
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419466a0  Havok/geometry/internal/types/hkcdWingedEdge.cpp:273
namespace ns_hkcdWingedEdge_findTriangleNearestOrigin {
// src: PC_PDB_2019 0x1419466a0. Edge and vertex fields are named for their geometric roles.
class hkcdWingedEdge
{
public:
    struct Edge;
    struct Triangle;

    struct SupportVertex
    {
        hkVector4f m_position;
        hkVector4f m_supportA;
        hkVector4f m_supportB;
        Edge* m_edge;
    };

    struct Edge
    {
        SupportVertex* m_start;
        Edge* m_next;
        Edge* m_twin;
        Triangle* m_triangle;
    };

    struct Triangle
    {
        enum TriangleState
        {
            UNVISITED = 0,
            VISITED = 3
        };

        hkVector4f m_normal;
        Edge m_edge[3];
        float m_distanceToOrigin;
        TriangleState m_state;
    };

    Triangle* findTriangleNearestOrigin(Triangle* triangleOnNearestPlane);

private:
    void resetTriangleAndVertexStates()
    {
        for (int i = 0; i < m_numTriangles; ++i)
        {
            m_triangles[i].m_state = Triangle::UNVISITED;
        }
        for (int i = 0; i < m_numVertices; ++i)
        {
            m_vertex[i].m_edge = nullptr;
        }
    }

    hkPadSpu<float> m_toleranceBorder;
    hkPadSpu<float> m_previousMinimumDistance;
    hkPadSpu<int> m_numVertices;
    hkPadSpu<int> m_numFreeTriangle;
    hkPadSpu<int> m_numTriangles;
    SupportVertex m_vertex[55];
    Triangle* m_freeTriangle[100];
    Triangle m_triangles[100];
};

// src: PC_PDB_2019 0x1419466a0
hkcdWingedEdge::Triangle* hkcdWingedEdge::findTriangleNearestOrigin(Triangle* triangleOnNearestPlane)
{
    resetTriangleAndVertexStates();

    Triangle* nearestTriangle = triangleOnNearestPlane;
    Edge* goodEdge = nullptr;
    hkBool failed = false;
    int e;
    do
    {
        if (failed)
        {
            break;
        }

        nearestTriangle->m_state = Triangle::VISITED;
        for (e = 0; e < 3; ++e)
        {
            if (&nearestTriangle->m_edge[e] == goodEdge)
            {
                continue;
            }

            hkVector4f edgeNormal;
            const hkVector4f& start = nearestTriangle->m_edge[e].m_start->m_position;
            hkSimdFloat32 tol;
            hkVector4f edgeVector;
            edgeVector.setSub(nearestTriangle->m_edge[e].m_next->m_start->m_position, start);
            hkVector4f edgeComponentsSquared;
            edgeComponentsSquared.setMul(edgeVector, edgeVector);
            edgeNormal.setCross(edgeVector, nearestTriangle->m_normal);
            const hkSimdFloat32 distanceToEdge = edgeNormal.dot<3>(start);
            const hkSimdFloat32 edgeLengthSquared = edgeComponentsSquared.horizontalAdd<3>();
            tol.setFromFloat(-1.0e-5f * 1.0e-5f);
            hkSimdFloat32 absDistanceToEdge;
            absDistanceToEdge.setAbs(distanceToEdge);

            if (distanceToEdge * absDistanceToEdge < edgeLengthSquared * tol)
            {
                Triangle* neighbourTriangle = nearestTriangle->m_edge[e].m_twin->m_triangle;
                if (triangleOnNearestPlane->m_distanceToOrigin > 0.0f &&
                    triangleOnNearestPlane->m_distanceToOrigin * 0.9f > neighbourTriangle->m_distanceToOrigin)
                {
                    continue;
                }

                goodEdge = nearestTriangle->m_edge[e].m_twin;
                failed = neighbourTriangle->m_state == Triangle::VISITED;
                nearestTriangle = neighbourTriangle;
                break;
            }
        }
    } while (e != 3);

    return nearestTriangle;
}
}   // namespace ns_hkcdWingedEdge_findTriangleNearestOrigin

// @f4 0x141946850  Havok/geometry/internal/types/hkcdWingedEdge.cpp:422
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdWingedEdge_find2ClosestMultiTriangles {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


class hkcdWingedEdge {
public:
  struct WingVertex;
  struct Triangle;
  struct Edge {
    WingVertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct WingVertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    int m_state;
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  WingVertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
  static void find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                         hkcdWingedEdge &we1,
                                         hkVector4f &directionOut,
                                         Triangle *&nearestTriangle0,
                                         Triangle *&nearestTriangle1);
};

// src: PC_PDB_2019 0x141946850
void hkcdWingedEdge::find2ClosestMultiTriangles(hkcdWingedEdge &we0,
                                                hkcdWingedEdge &we1,
                                                hkVector4f &directionOut,
                                                Triangle *&nearestTriangle0,
                                                Triangle *&nearestTriangle1) {
  hkSimdFloat32 bestDistanceSqrd = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestNormalWeight0, bestNormalWeight1;
  bestNormalWeight0.setZero();
  bestNormalWeight1.setZero();
  const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
  const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
  const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
  for (int i0 = we0.m_numTriangles - 1; i0 >= 0; --i0) {
    Triangle &t0 = we0.m_triangles[i0];
    hkSimdFloat32 distanceToOrigin0 = hkSimdFloat32::fromFloat(t0.m_distanceToOrigin);
    const hkVector4f &n0 = t0.m_normal;
    hkSimdFloat32 aa = distanceToOrigin0 * distanceToOrigin0;
    if (aa > bestDistanceSqrd)
      continue;
    for (int i1 = we1.m_numTriangles - 1; i1 >= 1; --i1) {
      Triangle &t1 = we1.m_triangles[i1];
      hkSimdFloat32 distanceToOrigin1 = hkSimdFloat32::fromFloat(t1.m_distanceToOrigin);
      hkSimdFloat32 bb = distanceToOrigin1 * distanceToOrigin1;
      if (bb > bestDistanceSqrd)
        continue;
      hkSimdFloat32 n0n1 = n0.dot<3>(t1.m_normal);
      if (n0n1 < -half)
        continue;
      hkSimdFloat32 r0 = distanceToOrigin0 - distanceToOrigin1 * n0n1, r1 = distanceToOrigin1 - distanceToOrigin0 * n0n1;
      hkSimdFloat32 normalWeight0, normalWeight1, dist;
      if (r0 > eps) {
        if (r1 > eps) {
          hkSimdFloat32 l0, l1;
          if (r0 > r1) {
            hkSimdFloat32 h1div0 = r1 / r0;
            normalWeight0.setReciprocal(one + h1div0 * n0n1);
            normalWeight1 = normalWeight0 * h1div0;
            l0 = normalWeight0 * distanceToOrigin0;
            l1 = l0 * h1div0;
          } else {
            hkSimdFloat32 h1div0 = r0 / r1;
            normalWeight1.setReciprocal(one + h1div0 * n0n1);
            normalWeight0 = normalWeight1 * h1div0;
            l1 = normalWeight1 * distanceToOrigin1;
            l0 = l1 * h1div0;
          }
          l0.addMul(l1, n0n1);
          const hkSimdFloat32 &projection = l0;
          dist = projection * projection + (one - n0n1 * n0n1) * l1 * l1;
        } else {
          hkVector4fComparison active = distanceToOrigin1.greaterZero();
          normalWeight0.setSelect(active, one, half);
          normalWeight1.setSelect(active, zero, half);
          dist.setSelect(active, aa, -n0n1 * n0n1);
        }
      } else {
        hkVector4fComparison active = distanceToOrigin0.greater(eps);
        normalWeight0.setSelect(active, zero, half);
        normalWeight1.setSelect(active, one, half);
        dist.setSelect(active, bb, -n0n1 * n0n1);
      }
      if (dist < bestDistanceSqrd) {
        nearestTriangle0 = &t0;
        nearestTriangle1 = &t1;
        bestNormalWeight0 = normalWeight0;
        bestNormalWeight1 = normalWeight1;
        bestDistanceSqrd = dist;
      }
    }
  }
  hkSimdFloat32 maxD2;
  maxD2.setMax(zero, bestDistanceSqrd);
  directionOut.setMul(nearestTriangle0->m_normal, bestNormalWeight0);
  directionOut.addMul(nearestTriangle1->m_normal, bestNormalWeight1);
  directionOut.normalize<3>();
  directionOut.setW(maxD2.sqrt());
}
}   // namespace ns_hkcdWingedEdge_find2ClosestMultiTriangles
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141946d90  Havok/geometry/internal/types/hkcdWingedEdge.cpp:93
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdWingedEdge_addTetrahedron {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdWingedEdge::addTetrahedron (0x141946d90, 320 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?addTetrahedron@hkcdWingedEdge@@IEAAXXZ
// signature:  protected: void __cdecl hkcdWingedEdge::addTetrahedron(void)
// params:     (none)
// locals:     v0, topologyDataPtr, end, t, e, i  (names only: the PDB facts carry no local types)
// inlined:    operator=, dot, setSub, hkAddByteOffset, isSignBitSet
// callee:     0x1419465f0 hkcdWingedEdge::Triangle::calculateTriangleData
// lines:      27 statement groups from the dev PDB line table (1.10.155 rva 0x1946d80, relocations only)
//   +0x00..+0x0e hkcdwingededge.cpp:93  4 ins
//   +0x0f..+0x1f hkcdwingededge.cpp:114  3 ins
//   +0x20..+0x26 hkcdwingededge.cpp:97  1 ins  INLINED hkPadSpu<int>::operator= (hkbasetypes.h)
//   +0x27..+0x2d hkcdwingededge.cpp:110  1 ins
//   +0x2e..+0x3f hkcdwingededge.cpp:114  5 ins
//   +0x40..+0x4b hkcdwingededge.cpp:116  3 ins
//   +0x4c..+0x53 hkcdwingededge.cpp:117  2 ins
//   +0x54..+0x5b hkcdwingededge.cpp:118  2 ins
//   +0x5c..+0x5f hkcdwingededge.cpp:119  1 ins
//   +0x60..+0x6f hkcdwingededge.cpp:121  3 ins
//   +0x70..+0x76 hkcdwingededge.cpp:124  2 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x77..+0x7a hkcdwingededge.cpp:123  1 ins
//   +0x7b..+0x7d hkcdwingededge.cpp:124  1 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x7e..+0x97 hkcdwingededge.cpp:126  6 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0x98..+0x9b hkcdwingededge.cpp:127  1 ins
//   +0x9c..+0xa7 hkcdwingededge.cpp:126  4 ins  INLINED hkAddByteOffset (hkbasetypes.h)
//   +0xa8..+0xb0 hkcdwingededge.cpp:114  3 ins
//   +0xb1..+0xbc hkcdwingededge.cpp:134  2 ins  calls ?calculateTriangleData@Triangle@hkcdWingedEdge@@QEAAXXZ
//   +0xbd..+0xca hkcdwingededge.cpp:137  4 ins  INLINED hkVector4f::setSub (hkssevector4.inl)
//   +0xcb..+0xe9 hkcdwingededge.cpp:138  8 ins  INLINED hkVector4f::dot (hkssevector4.inl)
//   +0xea..+0xf0 hkcdwingededge.cpp:140  3 ins  INLINED hkSimdFloat32::isSignBitSet (hkssesimdreal.inl)
//   +0xf1..+0x102 hkcdwingededge.cpp:150  3 ins
//   +0x103..+0x114 hkcdwingededge.cpp:154  3 ins
//   +0x115..+0x11f hkcdwingededge.cpp:160  2 ins
//   +0x120..+0x127 hkcdwingededge.cpp:162  2 ins  calls ?calculateTriangleData@Triangle@hkcdWingedEdge@@QEAAXXZ
//   +0x128..+0x12f hkcdwingededge.cpp:163  3 ins
//   +0x130..+0x13f hkcdwingededge.cpp:169  5 ins
//   statement order: 93 114 97 110 114 116 117 118 119 121 124 123 124 126 127 126 114 134 137 138 140 150 154 160 162 163 169
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdWingedEdge.obj  (module hkcdWingedEdge.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Types/hkcdWingedEdge.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/types/hkcdwingededge.h:29
// types:      5 defined here, 0 forward-declared, 1 enums
// enums:      hkcdWingedEdge::Triangle::TriangleState (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// renamed:    hkcdWingedEdge::Vertex -> hkcdWingedEdge_Vertex (its bare name is also a shared-header type; nothing binds by it)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkcdWingedEdge;
// Havok/geometry/internal/types/hkcdwingededge.h:29  (size 0x4300)
class hkcdWingedEdge
{
public:
    struct Edge;
    struct hkcdWingedEdge_Vertex;
    struct Triangle;
    // Havok/geometry/internal/types/hkcdwingededge.h:67  (size 0x40)
    struct hkcdWingedEdge_Vertex
    {
        hkVector4f m_position;   // 0x0
        hkcdVertex m_pointAinA;   // 0x10
        hkcdVertex m_pointBinX;   // 0x20
        hkPadSpu<hkcdWingedEdge::Edge *> m_referee;   // 0x30
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:77  (size 0x20)
    struct Edge
    {
        hkcdWingedEdge::hkcdWingedEdge_Vertex* m_vertex;   // 0x0
        hkcdWingedEdge::Edge* m_next;   // 0x8
        hkcdWingedEdge::Edge* m_neighbour;   // 0x10
        hkcdWingedEdge::Triangle* m_triangle;   // 0x18
    };
    // Havok/geometry/internal/types/hkcdwingededge.h:89  (size 0x80)
    struct Triangle
    {
        enum TriangleState {};   // enumerators are not in the PDB facts
        void calculateTriangleData();   // callee 0x1419465f0
        hkVector4f m_normal;   // 0x0
        hkcdWingedEdge::Edge m_edge[3];   // 0x10
        float m_distanceToOrigin;   // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;   // 0x74
    };
protected:
    void addTetrahedron();   // the target
public:
    hkPadSpu<float> m_toleranceBorder;   // 0x0
    hkPadSpu<float> m_previousMinimumDistance;   // 0x4
    hkPadSpu<int> m_numVertices;   // 0x8
    hkPadSpu<int> m_numFreeTriangle;   // 0xc
    hkPadSpu<int> m_numTriangles;   // 0x10
    hkcdWingedEdge::hkcdWingedEdge_Vertex m_vertex[55];   // 0x20
    hkcdWingedEdge::Triangle* m_freeTriangle[100];   // 0xde0
    hkcdWingedEdge::Triangle m_triangles[100];   // 0x1100
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWingedEdge hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 17152 ? 1 : -1];
typedef uint8_t hkl_off0_m_toleranceBorder[offsetof(hkl_t0, m_toleranceBorder) == 0 ? 1 : -1];
typedef char hkl_off0_m_previousMinimumDistance[offsetof(hkl_t0, m_previousMinimumDistance) == 4 ? 1 : -1];
typedef char hkl_off0_m_numVertices[offsetof(hkl_t0, m_numVertices) == 8 ? 1 : -1];
typedef char hkl_off0_m_numFreeTriangle[offsetof(hkl_t0, m_numFreeTriangle) == 12 ? 1 : -1];
typedef char hkl_off0_m_numTriangles[offsetof(hkl_t0, m_numTriangles) == 16 ? 1 : -1];
typedef char hkl_off0_m_vertex[offsetof(hkl_t0, m_vertex) == 32 ? 1 : -1];
typedef char hkl_off0_m_freeTriangle[offsetof(hkl_t0, m_freeTriangle) == 3552 ? 1 : -1];
typedef char hkl_off0_m_triangles[offsetof(hkl_t0, m_triangles) == 4352 ? 1 : -1];
typedef hkcdWingedEdge::hkcdWingedEdge_Vertex hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 64 ? 1 : -1];
typedef char hkl_off1_m_position[offsetof(hkl_t1, m_position) == 0 ? 1 : -1];
typedef char hkl_off1_m_pointAinA[offsetof(hkl_t1, m_pointAinA) == 16 ? 1 : -1];
typedef uint8_t hkl_off1_m_pointBinX[offsetof(hkl_t1, m_pointBinX) == 32 ? 1 : -1];
typedef char hkl_off1_m_referee[offsetof(hkl_t1, m_referee) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef hkcdWingedEdge::Edge hkl_t3;
typedef uint8_t hkl_size3[sizeof(hkl_t3) == 32 ? 1 : -1];
typedef char hkl_off3_m_vertex[offsetof(hkl_t3, m_vertex) == 0 ? 1 : -1];
typedef char hkl_off3_m_next[offsetof(hkl_t3, m_next) == 8 ? 1 : -1];
typedef int8_t hkl_off3_m_neighbour[offsetof(hkl_t3, m_neighbour) == 16 ? 1 : -1];
typedef char hkl_off3_m_triangle[offsetof(hkl_t3, m_triangle) == 24 ? 1 : -1];
typedef hkcdWingedEdge::Triangle hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 128 ? 1 : -1];
typedef char hkl_off4_m_normal[offsetof(hkl_t4, m_normal) == 0 ? 1 : -1];
typedef char hkl_off4_m_edge[offsetof(hkl_t4, m_edge) == 16 ? 1 : -1];
typedef char hkl_off4_m_distanceToOrigin[offsetof(hkl_t4, m_distanceToOrigin) == 112 ? 1 : -1];
typedef char hkl_off4_m_state[offsetof(hkl_t4, m_state) == 116 ? 1 : -1];

extern const int topologyData[];

void hkcdWingedEdge::addTetrahedron()
{
	m_numTriangles = 4;
	const int* topologyDataPtr = topologyData;
	Triangle* const end = m_triangles + 4;
	for (Triangle* __restrict t = m_triangles; t != end; ++t)
	{
		t->m_state = (Triangle::TriangleState)0;
		t->m_edge[0].m_next = &t->m_edge[1];
		t->m_edge[1].m_next = &t->m_edge[2];
		t->m_edge[2].m_next = &t->m_edge[0];
		for (Edge* e = t->m_edge; e < 3 + t->m_edge; ++e)
		{
			(&e->m_vertex)[0] = hkAddByteOffset(m_vertex, topologyDataPtr[0]);
			e->m_neighbour = hkAddByteOffset(hkAddByteOffset(m_triangles[0].m_edge, topologyDataPtr[2]), topologyDataPtr[1]);
			(&e->m_triangle)[0] = t;
			topologyDataPtr += 3;
		}
	}
	m_triangles[3].calculateTriangleData();
	hkcdWingedEdge_Vertex* __restrict v1 = &m_vertex[1];
	hkcdWingedEdge_Vertex* v0;
	v0 = &m_vertex[0];
	Triangle* t = m_triangles;
	hkVector4f v;
	v.setSub(v0->m_position, v1->m_position);
	if (!v.dot<3>(m_triangles[3].m_normal).isSignBitSet())
	{
		m_triangles[2].m_edge[0].m_vertex = v1;
		m_triangles[1].m_edge[0].m_vertex = v1;
		t->m_edge[0].m_vertex = v1;
		m_triangles[3].m_edge[0].m_vertex = v0;
		m_triangles[1].m_edge[1].m_vertex = v0;
		t->m_edge[2].m_vertex = v0;
	}

	for (int i = 3; 0 <= i; --i)
	{
		t->calculateTriangleData();
		++t;
	}
}
}   // namespace ns_hkcdWingedEdge_addTetrahedron
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
