#include "hkPlanarPrelude.h"

struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkGeometry() {}
    virtual ~hkGeometry() {}

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkDisplayGeometry : public hkReferencedObject {
    hkGeometry* m_geometry;
    char pad_18[0x78];
};

struct hkDisplaySemiCircle : public hkDisplayGeometry {
    hkVector4f m_center;
    int pad_a0[3];
    int m_numSegments;

protected:
    void generatePoints(hkArray<hkVector4f, hkContainerHeapAllocator>& points);
public:
    void buildGeometry();
};

void hkDisplaySemiCircle::buildGeometry() {
    m_geometry = new hkGeometry();
    generatePoints(m_geometry->m_vertices);
    m_geometry->m_vertices.pushBack(m_center);

    int centerIdx = m_geometry->m_vertices.getSize() - 1;
    m_geometry->m_triangles.setSize(m_numSegments);

    for (int i = 0; i < m_numSegments; ++i) {
        hkGeometry::Triangle& t = m_geometry->m_triangles[i];
        t.m_a = centerIdx;
        t.m_b = i + 1;
        t.m_c = i;
        t.m_material = -1;
    }
}
