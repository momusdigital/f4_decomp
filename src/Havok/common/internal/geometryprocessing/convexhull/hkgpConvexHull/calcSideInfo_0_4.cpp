#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkgpConvexHull {
  public:
    struct Vertex;
    struct Triangle {};
    const hkVector4f &getSourcePosition(const Vertex *) const;
    int getPlaneIndex(const Triangle *) const;
    const hkVector4f &getPlane(int) const;
};
class hkgpConvexHullImpl {
  public:
    struct HullVertex {
        HullVertex *m_prev, *m_next;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle : hkgpConvexHull::Triangle {
        Triangle *m_prev, *m_next;
        hkgpConvexHull::Vertex *m_vertices[3];
        size_t m_links[3];
    };
};
namespace {
struct VertexInfo {
    int m_count;
    int m_planes[3];
    hkSimdFloat32 m_determinant, m_absDeterminant;

    __forceinline void calculateDeterminant(const hkgpConvexHull *__restrict hull) {
        hkVector4f cross;
        cross.setCross(hull->getPlane(m_planes[0]), hull->getPlane(m_planes[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planes[2]));
        m_absDeterminant.setAbs(m_determinant);
    }
    template <int I>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull *__restrict hull, int planeIndex) {
        VertexInfo variantInfo = *this;
        variantInfo.m_planes[I] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
            *this = variantInfo;
    }
};

// src: PC_PDB_2019 0x14181c5e0
template <int Side, int N>
void _calcSideInfo(const hkgpConvexHull *__restrict hull, hkgpConvexHull::Triangle *__restrict triangle,
                   hkMxVector<N> &sides, hkVector4f &edgeMask, VertexInfo *__restrict vertexInfos) {
    hkgpConvexHullImpl::Triangle *face = static_cast<hkgpConvexHullImpl::Triangle *>(triangle);
    hkVector4f direction;
    const hkVector4f &end = hull->getSourcePosition(face->m_vertices[(Side + 1) % 3]);
    direction.setSub(end, hull->getSourcePosition(face->m_vertices[Side]));
    sides.setVector<Side>(direction);
    size_t edge = face->m_links[Side];
    int planeIndex = hull->getPlaneIndex(triangle);
    int vertexIndex =
        reinterpret_cast<const hkgpConvexHullImpl::HullVertex *>(face->m_vertices[Side])->m_index;
    const hkgpConvexHull::Triangle *neighbor =
        reinterpret_cast<const hkgpConvexHull::Triangle *>(edge & ~size_t(3));
    if (hull->getPlaneIndex(neighbor) != planeIndex)
        edgeMask.setComponent<Side>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    VertexInfo &info = vertexInfos[vertexIndex];
    switch (info.m_count) {
    case 2:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex)
            return;
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        info.calculateDeterminant(hull);
        break;
    case 1:
        if (info.m_planes[0] == planeIndex)
            break;
    case 0:
        info.m_planes[info.m_count] = planeIndex;
        info.m_count++;
        break;
    default:
        if (info.m_planes[0] == planeIndex || info.m_planes[1] == planeIndex ||
            info.m_planes[2] == planeIndex)
            return;
        info.tryMaximizeDeterminant<0>(hull, planeIndex);
        info.tryMaximizeDeterminant<1>(hull, planeIndex);
        info.tryMaximizeDeterminant<2>(hull, planeIndex);
    }
}

template void _calcSideInfo<0, 4>(const hkgpConvexHull *__restrict, hkgpConvexHull::Triangle *__restrict,
                                  hkMxVector<4> &, hkVector4f &, VertexInfo *__restrict);

}
