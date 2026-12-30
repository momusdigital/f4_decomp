// Functions of Havok/common/visualize/shape/hkDisplayPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkGeometryUtils.h"

// @f4 0x141aaa830  Havok/common/visualize/shape/hkDisplayPlane.cpp:72
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkGeometry() {}
};


class hkDisplayPlane : public hkReferencedObject {
public:
    char pad[0x60];
    hkVector4f m_normal;
    hkVector4f m_perpToNormal;
    hkVector4f m_center;
    hkVector4f m_extent;

    virtual void getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a);
};

void hkDisplayPlane::getWireframeGeometry(hkArrayBase<hkVector4f>& lines, hkMemoryAllocator& a) {
    lines._setSize(a, 12);
    hkGeometry geometry;
    hkGeometryUtils::createPlaneGeometry(m_normal, m_center, m_perpToNormal, m_extent, geometry);
    lines[0] = geometry.m_vertices[0];
    lines[1] = geometry.m_vertices[1];
    lines[2] = geometry.m_vertices[1];
    lines[3] = geometry.m_vertices[2];
    lines[4] = geometry.m_vertices[2];
    lines[5] = geometry.m_vertices[3];
    lines[6] = geometry.m_vertices[3];
    lines[7] = geometry.m_vertices[0];
    lines[8] = geometry.m_vertices[0];
    lines[9] = geometry.m_vertices[2];
    lines[10] = geometry.m_vertices[1];
    lines[11] = geometry.m_vertices[3];
}
