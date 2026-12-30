#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkStridedVertices.h"


class hkSphere {
  public:
    hkVector4f m_pos;
};

extern const hkSimdFloat32 epsilon_hkGeometryUtility;

namespace {
class MinBoundingSphereFinder {
  public:
    class SimplexBoundingSphere {
      public:
        hkVector4f sphere, orientation;
        hkSimdFloat32 toleranceRadiusSquared;
        hkInplaceArray<hkVector4f, 4> simplex;
        hkInplaceArray<hkVector4f, 2> pending;

        SimplexBoundingSphere() : toleranceRadiusSquared(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>()) {
            sphere.set(0.0f, 0.0f, 0.0f, -1.0f);
        }
        ~SimplexBoundingSphere();
    };

    hkVector4f *vertices;
    int numVertices;
    int depth;
    SimplexBoundingSphere work[5];

    __forceinline MinBoundingSphereFinder(hkVector4f *points, int count)
        : vertices(points), numVertices(count), depth(0) {}
    hkSphere Find();
};
}

class hkGeometryUtility {
  public:
    static hkSphere createMinBoundingSphere(const hkStridedVertices &stridedVertsIn);
};

// src: PC_PDB_2019 0x14169ecd0
hkSphere hkGeometryUtility::createMinBoundingSphere(const hkStridedVertices &stridedVertsIn) {
    hkVector4f minimum = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f maximum;
    maximum.setNeg<4>(minimum);
    hkVector4f *points =
        hkAlignedAllocate<hkVector4f>(16, stridedVertsIn.m_numVertices, HK_MEMORY_CLASS_GEOMETRY);
    const int stride = stridedVertsIn.m_striding / static_cast<int>(sizeof(float));
    for (int i = 0; i < stridedVertsIn.m_numVertices; ++i) {
        hkVector4f point;
        point.load<3>(&stridedVertsIn.m_vertices[i * stride]);
        minimum.setMin(minimum, point);
        maximum.setMax(maximum, point);
        points[i] = point;
    }

    hkVector4f center, extent;
    center.setAdd(maximum, minimum);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    extent.setSub(maximum, minimum);
    hkSimdFloat32 scale;
    scale.setMax(extent.horizontalMax<3>(), epsilon_hkGeometryUtility);
    const hkSimdFloat32 invScale = scale.reciprocal();
    for (int i = 0; i < stridedVertsIn.m_numVertices; ++i) {
        points[i].sub(center);
        points[i].mul(invScale);
    }

    MinBoundingSphereFinder finder(points, stridedVertsIn.m_numVertices);
    hkSphere result = finder.Find();
    result.m_pos.mul(scale);
    center.setW(hkVector4f::getConstant<HK_QUADREAL_0>());
    result.m_pos.add(center);
    hkAlignedDeallocate(points);
    return result;
}
