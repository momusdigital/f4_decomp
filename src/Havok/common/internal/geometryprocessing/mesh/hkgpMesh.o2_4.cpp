// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141962ff0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.inl:134
namespace hkgpMeshBase
{

// src: reasoned layout (hkgpMeshBase::Vertex: list links, then the source and current positions)
struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
};

// src: reasoned layout (hkgpMeshBase::Triangle: list links, the three vertices and their edge links, the plane)
struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned __int64 m_links[3];
    hkVector4f m_plane;
    int m_partId;
    int m_planeId;
    int m_material;
    int m_reserved;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;
};

// src: PC_PDB_2019 (hkgpMeshBase::Edge, 16 bytes: a triangle and the index of the edge in it)
struct Edge
{
    Triangle* m_triangle;
    int m_index;
};

}

// src: PC_PDB_2019 (hkgpMesh::CollapseMetric layout; hkgpMesh::setPlane 0x141947e20)
class hkgpMesh
{
public:
    struct CollapseMetric
    {
        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minDot;
        hkSimdFloat32 m_srcArea;
        hkSimdFloat32 m_dstArea;

        bool operator()(hkgpMeshBase::Edge edge);
    };

    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& planeOut, bool normalize);
};

// src: reasoned name (twice the area of a triangle: the length of the cross product of two of its edges)
static inline hkSimdFloat32 triangleArea2(const hkgpMeshBase::Triangle* triangle)
{
    const hkVector4f v0 = triangle->m_vertices[0]->m_position;
    hkVector4f e1;
    e1.setSub(triangle->m_vertices[1]->m_position, v0);
    hkVector4f e2;
    e2.setSub(triangle->m_vertices[2]->m_position, v0);
    hkVector4f normal;
    normal.setCross(e1, e2);
    return normal.length<3>();
}

// src: PC_PDB_2019 0x141962ff0
bool hkgpMesh::CollapseMetric::operator()(hkgpMeshBase::Edge edge)
{
    hkVector4f srcPlane;
    hkVector4f dstPlane;

    const hkSimdFloat32 srcArea = triangleArea2(edge.m_triangle);
    m_srcArea = srcArea + m_srcArea;

    m_mesh->setPlane(edge.m_triangle, srcPlane, true);

    hkgpMeshBase::Vertex* vertex = edge.m_triangle->m_vertices[edge.m_index];
    const hkVector4f oldPosition = vertex->m_position;
    vertex->m_position = m_position;

    const hkSimdFloat32 dstArea = triangleArea2(edge.m_triangle);

    m_mesh->setPlane(edge.m_triangle, dstPlane, true);

    edge.m_triangle->m_vertices[edge.m_index]->m_position = oldPosition;

    if (dstArea.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
    {
        m_minDot.setMin(m_minDot, srcPlane.dot<3>(dstPlane));
        m_dstArea.add(dstArea);
    }

    return true;
}
