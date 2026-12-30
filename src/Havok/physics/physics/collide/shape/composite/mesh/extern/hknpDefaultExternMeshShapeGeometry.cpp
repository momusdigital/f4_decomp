// Functions of Havok/physics/physics/collide/shape/composite/mesh/extern/hknpDefaultExternMeshShapeGeometry in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hknpExternMeshShapeGeometry.h"

// @f4 0x141e25ae0  Havok/physics/physics/collide/shape/composite/mesh/extern/hknpDefaultExternMeshShapeGeometry.cpp:13
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2014.1.0 Common/Base/Types/Geometry/hkGeometry.h
#ifndef HK_HAVE_GEOMETRY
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
#endif


// src: PC_PDB_2019
struct hknpDefaultExternMeshShapeGeometry : public hknpExternMeshShapeGeometry {
    hkRefPtr<hkGeometry> m_geometry;

    hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry* other);
    virtual int getNumTriangles() const { return 0; }
    virtual void getTriangleVertices(int triangleIndex, hkVector4f* verticesOut) const {}
    virtual unsigned short getTriangleShapeTag(int triangleIndex) const { return 0; }
};

// src: PC_PDB_2019 0x141e25ae0
hknpDefaultExternMeshShapeGeometry::hknpDefaultExternMeshShapeGeometry(const hknpExternMeshShapeGeometry* other)
{
    int numTriangles = other->getNumTriangles();
    hkGeometry* __restrict geometry = new hkGeometry();
    geometry->m_triangles.setSize(numTriangles);
    geometry->m_vertices.setSize(3 * numTriangles);
    for (int i = 0; i < numTriangles; i++) {
        int v = 3 * i;
        geometry->m_triangles[i].m_a = v;
        geometry->m_triangles[i].m_b = v + 1;
        geometry->m_triangles[i].m_c = v + 2;
        geometry->m_triangles[i].m_material = other->getTriangleShapeTag(i);
        other->getTriangleVertices(i, &geometry->m_vertices[v]);
    }
    m_geometry.setAndDontIncrementRefCount(geometry);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
