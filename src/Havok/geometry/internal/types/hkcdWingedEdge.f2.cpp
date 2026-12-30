// Functions of Havok/geometry/internal/types/hkcdWingedEdge in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x141946c30  Havok/geometry/internal/types/hkcdWingedEdge.cpp:25
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdWingedEdge::findVisibleTriangles (0x141946c30, 334 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?findVisibleTriangles@hkcdWingedEdge@@IEAA?AW4WingedEdgeStatus@1@PEAUTriangle@1@AEBVhkVector4f@@AEAV?$hkPadSpu@H@@AEAV?$hkPadSpu@PEAUEdge@hkcdWingedEdge@@@@@Z
// signature:  protected: enum hkcdWingedEdge::WingedEdgeStatus __cdecl hkcdWingedEdge::findVisibleTriangles(struct hkcdWingedEdge::Triangle *,class hkVector4f const &,class hkPadSpu<int> &,class hkPadSpu<struct hkcdWingedEdge::Edge *> &)
// params:     hkcdWingedEdge::Triangle * initialTriangle, hkVector4f const & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<hkcdWingedEdge::Edge *> & edgeChain
// locals:     status, tstate, nt, ne  (names only: the PDB facts carry no local types)
// inlined:    calcStateAndUpdateTolerance, operator=
// lines:      28 statement groups from the dev PDB line table (1.10.155 rva 0x1946c20, relocations only)
//   +0x00..+0x18 hkcdwingededge.cpp:25  8 ins
//   +0x19..+0x22 hkcdwingededge.cpp:26  3 ins
//   +0x23..+0x2f hkcdwingededge.cpp:30  3 ins
//   +0x30..+0x32 hkcdwingededge.cpp:32  1 ins
//   +0x33..+0x36 hkcdwingededge.cpp:33  1 ins
//   +0x37..+0x39 hkcdwingededge.cpp:36  1 ins
//   +0x3a..+0x41 hkcdwingededge.cpp:37  2 ins
//   +0x42..+0xa4 hkcdwingededge.cpp:39  27 ins  INLINED hkcdWingedEdge::Triangle::calcStateAndUpdateTolerance (hkcdwingededge.inl)
//   +0xa5..+0xa7 hkcdwingededge.cpp:40  1 ins
//   +0xa8..+0xac hkcdwingededge.cpp:41  2 ins
//   +0xad..+0xc4 hkcdwingededge.cpp:44  6 ins
//   +0xc5..+0xc9 hkcdwingededge.cpp:46  2 ins
//   +0xca..+0xd6 hkcdwingededge.cpp:50  3 ins
//   +0xd7..+0xdb hkcdwingededge.cpp:51  2 ins
//   +0xdc..+0xe0 hkcdwingededge.cpp:61  2 ins
//   +0xe1..+0xe7 hkcdwingededge.cpp:63  2 ins  INLINED hkPadSpu<hkcdWingedEdge::Edge *>::operator= (hkbasetypes.h)
//   +0xe8..+0xec hkcdwingededge.cpp:66  1 ins  INLINED hkPadSpu<hkcdWingedEdge::Edge *>::operator= (hkbasetypes.h)
//   +0xed..+0xef hkcdwingededge.cpp:64  1 ins  INLINED hkPadSpu<int>::operator= (hkbasetypes.h)
//   +0xf0..+0xf2 hkcdwingededge.cpp:66  1 ins  INLINED hkPadSpu<hkcdWingedEdge::Edge *>::operator= (hkbasetypes.h)
//   +0xf3..+0x105 hkcdwingededge.cpp:30  5 ins
//   +0x106..+0x10b hkcdwingededge.cpp:53  1 ins
//   +0x10c..+0x117 hkcdwingededge.cpp:71  2 ins
//   +0x118..+0x120 hkcdwingededge.cpp:74  3 ins
//   +0x121..+0x125 hkcdwingededge.cpp:76  1 ins
//   +0x126..+0x132 hkcdwingededge.cpp:82  6 ins
//   +0x133..+0x13a hkcdwingededge.cpp:78  0 ins
//   +0x13b..+0x13d hkcdwingededge.cpp:79  1 ins  INLINED hkPadSpu<int>::operator= (hkbasetypes.h)
//   +0x13e..+0x14d hkcdwingededge.cpp:82  7 ins
//   statement order: 25 26 30 32 33 36 37 39 40 41 44 46 50 51 61 63 66 64 66 30 53 71 74 76 82 78 79 82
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
// types:      5 defined here, 0 forward-declared, 2 enums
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
    struct Triangle;
    struct hkcdWingedEdge_Vertex;
    enum WingedEdgeStatus {};   // enumerators are not in the PDB facts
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
        hkVector4f m_normal;   // 0x0
        hkcdWingedEdge::Edge m_edge[3];   // 0x10
        float m_distanceToOrigin;   // 0x70
        hkcdWingedEdge::Triangle::TriangleState m_state;   // 0x74
    };
protected:
    hkcdWingedEdge::WingedEdgeStatus findVisibleTriangles(hkcdWingedEdge::Triangle * initialTriangle, hkVector4f const & pointOfView, hkPadSpu<int> & chainLength, hkPadSpu<hkcdWingedEdge::Edge *> & edgeChain);   // the target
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
typedef char hkl_off0_m_toleranceBorder[offsetof(hkl_t0, m_toleranceBorder) == 0 ? 1 : -1];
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
typedef char hkl_off1_m_pointBinX[offsetof(hkl_t1, m_pointBinX) == 32 ? 1 : -1];
typedef char hkl_off1_m_referee[offsetof(hkl_t1, m_referee) == 48 ? 1 : -1];
typedef hkcdVertex hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef hkcdWingedEdge::Edge hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 32 ? 1 : -1];
typedef char hkl_off3_m_vertex[offsetof(hkl_t3, m_vertex) == 0 ? 1 : -1];
typedef char hkl_off3_m_next[offsetof(hkl_t3, m_next) == 8 ? 1 : -1];
typedef char hkl_off3_m_neighbour[offsetof(hkl_t3, m_neighbour) == 16 ? 1 : -1];
typedef char hkl_off3_m_triangle[offsetof(hkl_t3, m_triangle) == 24 ? 1 : -1];
typedef hkcdWingedEdge::Triangle hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 128 ? 1 : -1];
typedef char hkl_off4_m_normal[offsetof(hkl_t4, m_normal) == 0 ? 1 : -1];
typedef char hkl_off4_m_edge[offsetof(hkl_t4, m_edge) == 16 ? 1 : -1];
typedef char hkl_off4_m_distanceToOrigin[offsetof(hkl_t4, m_distanceToOrigin) == 112 ? 1 : -1];
typedef char hkl_off4_m_state[offsetof(hkl_t4, m_state) == 116 ? 1 : -1];

extern const float real_33d6bf95;

hkcdWingedEdge::WingedEdgeStatus hkcdWingedEdge::findVisibleTriangles(hkcdWingedEdge::Triangle* initialTriangle, const hkVector4f& pointOfView, hkPadSpu<int>& chainLength, hkPadSpu<hkcdWingedEdge::Edge *>& edgeChain)
{
	WingedEdgeStatus status = (WingedEdgeStatus)0;
	for (int i = 0; i < 3; ++i)
	{
		Edge* ne = initialTriangle->m_edge[i].m_neighbour;
		Triangle* nt = ne->m_triangle;
		Triangle::TriangleState tstate = nt->m_state;
		if (tstate == 0)
		{
			hkVector4f diff;
			diff.setSub(pointOfView, nt->m_edge[0].m_vertex->m_position);
			float d = nt->m_normal.dot<3>(diff).getReal();
			Triangle::TriangleState state = (Triangle::TriangleState)1;
			if (d > m_toleranceBorder)
			{
				if (m_previousMinimumDistance > d)
				{
					m_previousMinimumDistance = d;
				}
			}
			else
			{
				d += real_33d6bf95;
				if (d > m_toleranceBorder)
				{
					m_toleranceBorder = d;
				}
				state = (Triangle::TriangleState)2;
			}
			if (m_previousMinimumDistance <= m_toleranceBorder)
			{
				state = (Triangle::TriangleState)4;
			}
			tstate = state;
			nt->m_state = tstate;
			if (tstate == 1)
			{
				status = findVisibleTriangles(nt, pointOfView, chainLength, edgeChain);
				if (status == 2)
				{
					break;
				}
				continue;
			}
			if (tstate == 4)
			{
				status = (WingedEdgeStatus)2;
				break;
			}
		}
		if (tstate == 2)
		{
			ne->m_vertex->m_referee = ne;
			chainLength = chainLength + 1;
			edgeChain = ne;
		}
	}
	initialTriangle->m_distanceToOrigin = 3.40282e+38f;
	if (m_numFreeTriangle >= 100)
	{
		return (WingedEdgeStatus)2;
	}
	m_freeTriangle[m_numFreeTriangle] = initialTriangle;
	m_numFreeTriangle = m_numFreeTriangle + 1;
	return status;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
