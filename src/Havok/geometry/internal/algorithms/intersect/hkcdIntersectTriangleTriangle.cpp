// Functions of Havok/geometry/internal/algorithms/intersect/hkcdIntersectTriangleTriangle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1419ec330  Havok/geometry/internal/algorithms/intersect/hkcdIntersectTriangleTriangle.cpp:74
static __forceinline void projectTriangle(const hkVector4f (&triangle)[3],
    const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3,
    hkVector4f& minimum, hkVector4f& maximum) {
    hkVector4f p0,p1,p2;
    hkVector4fUtil::dot3_1vs4(triangle[0],d0,d1,d2,d3,p0);
    hkVector4fUtil::dot3_1vs4(triangle[1],d0,d1,d2,d3,p1);
    hkVector4fUtil::dot3_1vs4(triangle[2],d0,d1,d2,d3,p2);
    minimum.setMin(p0,p1);
    maximum.setMax(p0,p1);
    minimum.setMin(minimum,p2);
    maximum.setMax(maximum,p2);
}

static __forceinline void updateIntersection(const hkVector4f (&triangleA)[3],const hkVector4f (&triangleB)[3],
    const hkVector4f& d0,const hkVector4f& d1,const hkVector4f& d2,const hkVector4f& d3,hkVector4fComparison& cmp) {
    hkAabb a,b;
    projectTriangle(triangleA,d0,d1,d2,d3,a.m_min,a.m_max);
    projectTriangle(triangleB,d0,d1,d2,d3,b.m_min,b.m_max);
    hkVector4fComparison both;
    both.setAnd(a.m_min.lessEqual(b.m_max),b.m_min.lessEqual(a.m_max));
    cmp.setAnd(cmp,both);
}

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&triangleA)[3],const hkVector4f (&triangleB)[3]) {
    hkVector4f vAB,vBC,vCA,vDE,vEF,vFD;
    vAB.setSub(triangleA[1],triangleA[0]);
    vBC.setSub(triangleA[2],triangleA[1]);
    vCA.setSub(triangleA[0],triangleA[2]);
    vDE.setSub(triangleB[1],triangleB[0]);
    vEF.setSub(triangleB[2],triangleB[1]);
    vFD.setSub(triangleB[0],triangleB[2]);
    hkVector4fComparison cmp;
    cmp.set<hkVector4ComparisonMask::MASK_XYZW>();
    hkVector4f d0,d1,d2,d3;
    hkVector4fUtil::cross_4vs1(vAB,vBC,vCA,vFD,vDE,d0,d1,d2,d3);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    hkVector4fUtil::cross_3vs1(vAB,vBC,vCA,vEF,d0,d1,d2);
    d3.setSub(triangleA[0],triangleB[0]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    hkVector4fUtil::cross_3vs1(vAB,vBC,vCA,vFD,d0,d1,d2);
    d3.setSub(triangleA[0],triangleB[1]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    d0.setCross(vCA,vAB);
    d1.setSub(triangleA[0],triangleB[2]);
    d2.setSub(triangleA[1],triangleB[0]);
    d3.setSub(triangleA[1],triangleB[1]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    d0.setSub(triangleA[1],triangleB[2]);
    d1.setSub(triangleA[2],triangleB[0]);
    d2.setSub(triangleA[2],triangleB[1]);
    d3.setSub(triangleA[2],triangleB[2]);
    updateIntersection(triangleA,triangleB,d0,d1,d2,d3,cmp);
    return cmp.allAreSet();
}

// @f4 0x1419ecff0  Havok/geometry/internal/algorithms/intersect/hkcdIntersectTriangleTriangle.cpp:63
namespace ns_updateIntersection {
struct TriangleSpan {
  hkVector4f min, max;
  __forceinline TriangleSpan(const hkVector4f &d0, const hkVector4f &d1,
                             const hkVector4f &d2, const hkVector4f &d3,
                             const hkVector4f *tri) {
    hkVector4f a, b, c;
    hkVector4fUtil::dot3_1vs4(tri[0], d0, d1, d2, d3, a);
    hkVector4fUtil::dot3_1vs4(tri[1], d0, d1, d2, d3, b);
    hkVector4fUtil::dot3_1vs4(tri[2], d0, d1, d2, d3, c);
    min.setMin(a, b);
    max.setMax(a, b);
    min.setMin(min, c);
    max.setMax(max, c);
  }
  hkVector4fComparison intersect(const TriangleSpan &b) const {
    hkVector4fComparison cmp;
    cmp.setAnd(min.lessEqual(b.max), b.min.lessEqual(max));
    return cmp;
  }
};
// src: PC_PDB_2019 0x1419ecff0
void updateIntersection(const hkVector4f &d0, const hkVector4f &d1,
                        const hkVector4f &d2, const hkVector4f &d3,
                        const hkVector4f *triA, const hkVector4f *triB,
                        hkVector4fComparison &cmpInOut) {
  TriangleSpan spanA(d0, d1, d2, d3, triA), spanB(d0, d1, d2, d3, triB);
  cmpInOut.setAnd(cmpInOut, spanA.intersect(spanB));
}
}   // namespace ns_updateIntersection

// @f4 0x1419ed280  Havok/geometry/internal/algorithms/intersect/hkcdIntersectTriangleTriangle.cpp:37
// 295 bytes. Real name (PC_PDB_2019): hkcdInterval4::hkcdInterval4
// src: PC_PDB_2019 0x1419ed280
class hkcdInterval4
{
public:
	hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts);

	hkVector4f m_min;
	hkVector4f m_max;
};

hkcdInterval4::hkcdInterval4(const hkVector4f& d0, const hkVector4f& d1, const hkVector4f& d2, const hkVector4f& d3, const hkVector4f* verts)
{
	hkVector4f tmp0;
	hkVector4f tmp1;
	hkVector4f tmp2;
	hkVector4fUtil::dot3_1vs4(verts[0], d0, d1, d2, d3, tmp0);
	hkVector4fUtil::dot3_1vs4(verts[1], d0, d1, d2, d3, tmp1);
	hkVector4fUtil::dot3_1vs4(verts[2], d0, d1, d2, d3, tmp2);
	m_min.setMin(tmp0, tmp1);
	m_min.setMin(m_min, tmp2);
	m_max.setMax(tmp0, tmp1);
	m_max.setMax(m_max, tmp2);
}
