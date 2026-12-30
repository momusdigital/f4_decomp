// Functions of Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hclShape.h"

// @f4 0x141f849c0  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:21
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexPlanesShape_ctor_hkArray_hkVector4f {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hclShape : public hkReferencedObject {
public:
  hclShape(int type) : m_type(type) {}
  int m_type;
};

class hclConvexPlanesShape : public hclShape {
public:
  hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices);

  hkArray<hkVector4f> m_planeEquations;
  hkTransformf m_localFromWorld;
  hkTransformf m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid;
};

// src: PC_PDB_2019 0x141f849c0
hclConvexPlanesShape::hclConvexPlanesShape(const hkArray<hkVector4f> &planeEquations, hkArray<hkVector4f> &vertices)
    : hclShape(11) {
  m_planeEquations = planeEquations;
  m_objAabb.setEmpty();
  m_geomCentroid.setZero();
  for (int i = 0; i < vertices.getSize(); i++) {
    const hkVector4f &v = vertices[i];
    m_geomCentroid.add(v);
    m_objAabb.includePoint(v);
  }
  m_geomCentroid.mul(hkSimdFloat32(1.0f / hkFloat32(vertices.getSize())));
}
}   // namespace ns_hclConvexPlanesShape_ctor_hkArray_hkVector4f
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f84cd0  Havok/cloth/cloth/collide/shape/convexplanes/hclConvexPlanesShape.cpp:44
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f84cd0
struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    const hkClass* getClassType() const;
    hkResult appendGeometry(const hkGeometry& geometry, const hkMatrix4f* transform);

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

// src: PC_PDB_2019 0x141833c70
class hkGeometryUtils
{
public:
    static void createPlaneGeometry(const hkVector4f& plane, const hkVector4f& perpendicular,
                                    const hkVector4f& center, const hkVector4f& extents,
                                    hkGeometry& geometry);
};


// src: PC_PDB_2019 0x141f84cd0
class hclConvexPlanesShape : public hclShape
{
public:
    void getDisplayGeometry(hkGeometry& geometry) const;

private:
    hkArray<hkVector4f> m_planeEquations;
    hkTransformf m_localFromWorld;
    hkTransformf m_worldFromLocal;
    hkAabb m_objAabb;
    hkVector4f m_geomCentroid;
};

// src: PC_PDB_2019 0x141f84cd0
void hclConvexPlanesShape::getDisplayGeometry(hkGeometry& geometry) const
{
    hkVector4f ext;
    m_objAabb.getHalfExtents(ext);
    ext.setAll(ext.horizontalMax<3>());

    for (int i = 0; i < m_planeEquations.getSize(); ++i)
    {
        const hkVector4f& plane = m_planeEquations[i];
        hkVector4f perp;
        hkVector4Util::calculatePerpendicularVector(plane, perp);

        hkVector4f negatedPlane;
        negatedPlane.setNeg<4>(plane);
        const hkSimdFloat32 distance = negatedPlane.dot<3>(m_geomCentroid) + negatedPlane.getComponent<3>();
        hkVector4f cent;
        cent.setMul(plane, distance);
        cent.setAdd(cent, m_geomCentroid);

        hkGeometry planeGeometry;
        hkGeometryUtils::createPlaneGeometry(plane, perp, cent, ext, planeGeometry);
        geometry.appendGeometry(planeGeometry, 0);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
