// Functions of Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x14151e720  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.cpp:94
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf


// src: PC_PDB_2019 0x14151e720
void hknpTriangleShape::setVertices(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
{
    unsigned char* vertexArray = reinterpret_cast<unsigned char*>(this) + 0x30;
    hkVector4f* vertices = reinterpret_cast<hkVector4f*>(vertexArray +
        *reinterpret_cast<unsigned short*>(vertexArray + 2));
    unsigned char* planeArray = reinterpret_cast<unsigned char*>(this) + 0x40;
    hkVector4f* planes = reinterpret_cast<hkVector4f*>(planeArray +
        *reinterpret_cast<unsigned short*>(planeArray + 2));

    hkVector4f edgeB;
    hkVector4f edgeC;
    edgeB.setSub(b, a);
    edgeC.setSub(c, a);
    hkVector4f plane;
    plane.setCross(edgeB, edgeC);
    const hkSimdFloat32 inverseLength = plane.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 distance = -a.dot<3>(plane);
    plane.setComponent<3>(distance);
    plane.mul(inverseLength);

    vertices[0] = a;
    vertices[1] = b;
    vertices[2] = c;
    vertices[3] = a;
    vertices[0].setInt24W(0);
    vertices[1].setInt24W(1);
    vertices[2].setInt24W(2);
    vertices[3].setInt24W(0);
    planes[0] = plane;
    planes[2] = plane;
    planes[3] = plane;
    planes[1].setNeg<4>(plane);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
