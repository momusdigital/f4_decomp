// Functions of Havok/common/internal/geometryprocessing/hkGeometryProcessing in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141808dc0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.cpp:1079
struct hkGeometryTriangle {
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};

struct hkGeometryData : public hkReferencedObject {
    hkArray<hkVector4f> m_vertices;
    hkArray<hkGeometryTriangle> m_triangles;
};

void splitSharedVertices(hkGeometryData* geometry) {
    hkArray<hkVector4f> vertices;
    vertices.reserve(geometry->m_triangles.getSize() * 3);
    for (int i = 0; i < geometry->m_triangles.getSize(); ++i) {
        hkGeometryTriangle& tri = geometry->m_triangles[i];
        int base = vertices.getSize();
        hkVector4f* v = vertices.expandBy(3);
        v[0] = geometry->m_vertices[tri.m_a];
        tri.m_a = base;
        v[1] = geometry->m_vertices[tri.m_b];
        tri.m_b = base + 1;
        v[2] = geometry->m_vertices[tri.m_c];
        tri.m_c = base + 2;
    }
    geometry->m_vertices.clearAndDeallocate();
    geometry->m_vertices.append(vertices);
}
