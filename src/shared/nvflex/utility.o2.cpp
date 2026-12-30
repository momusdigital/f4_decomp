// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdio.h>
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// @f4 0x14027a380  shared/nvflex/utility.cpp:1487
#pragma push_macro("g_vectorfConstants")
namespace ns_NVFlex_printHknpShapeInfo {
#define g_vectorfConstants g_vectorfConstants_2


class hkRefCountedProperties;
class hknpShapeSignals;




// src: reasoned name for the relative array of convex support vertices.
template <class T>
class hkRelArray
{
public:
    int getSize() const { return m_size; }
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

private:
    unsigned short m_size;
    unsigned short m_offset;
};

// src: PC_PDB_2019, convex shape class named in the shape utilities.
class hknpConvexShape : public hknpShape
{
public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
};

extern const char str_nfaces_d[];
extern const char str_rad_f[];
extern const char str_min_f[];
extern const char str_max_f[];
extern const char str_max_min_f[];
extern const char str_nVerts_d[];
extern const char str_o_min_f[];
extern const char str_o_max_f[];
extern const char str_other_min_max_f[];

namespace NVFlex
{
// src: PC_PDB_2019 0x14027a380
void printHknpShapeInfo(const hknpShape& s)
{
    printf(str_nfaces_d, s.getNumberOfFaces());
    printf(str_rad_f, s.m_convexRadius);

    hkAabb aabb;
    s.calcAabb(hkTransformf::getIdentity(), aabb);

    const float minX = aabb.m_min.getComponent<0>().getReal();
    const float minY = aabb.m_min.getComponent<1>().getReal();
    const float maxX = aabb.m_max.getComponent<0>().getReal();
    const float maxY = aabb.m_max.getComponent<1>().getReal();
    const float maxZ = aabb.m_max.getComponent<2>().getReal();
    const float minZ = aabb.m_min.getComponent<2>().getReal();
    const float x = maxX - minX;
    const float y = maxY - minY;
    const float minXY = !(x >= y) ? x : y;
    const float z = maxZ - minZ;
    float minExtent = !(z >= minXY) ? z : (!(x >= y) ? x : y);
    float maxExtent = z > (x > y ? x : y) ? z : (x > y ? x : y);
    const float diameter = 2.0f * s.m_convexRadius;
    minExtent -= diameter;
    maxExtent -= diameter;
    printf(str_min_f, minExtent);
    printf(str_max_f, maxExtent);
    printf(str_max_min_f, maxExtent / minExtent);

    if (s.getType() == hknpShapeType::CONVEX)
    {
        const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(s);
        const hkTransformf& transform = hkTransformf::getIdentity();
        hkAabb coreAabb;
        coreAabb.setEmpty();
        const int count = convex.m_vertices.getSize();
        const hkVector4f* vertices = convex.m_vertices.begin();

        for (int i = 0; i < count; i += 4, vertices += 4)
        {
            const hkMatrix3f rotation = transform.getRotation();
            const hkVector4f vertex0 = vertices[0];
            const hkVector4f vertex1 = vertices[1];
            const hkVector4f vertex2 = vertices[2];
            const hkVector4f vertex3 = vertices[3];
            hkVector4f point0, point1, point2, point3;
            point0._setRotatedDir(rotation, vertex0);
            point1._setRotatedDir(rotation, vertex1);
            point2._setRotatedDir(rotation, vertex2);
            point3._setRotatedDir(rotation, vertex3);
            coreAabb.includePoint(point0);
            coreAabb.includePoint(point1);
            coreAabb.includePoint(point2);
            coreAabb.includePoint(point3);
        }

        coreAabb.m_min.add(transform.getTranslation());
        coreAabb.m_max.add(transform.getTranslation());

        printf(str_nVerts_d, count);

        hkVector4f extent;
        coreAabb.getExtents(extent);
        const hkSimdFloat32 minVertexExtent =
            extent.getComponent<0>().isLess(extent.getComponent<1>().isLess(extent.getComponent<2>())
                                                ? extent.getComponent<1>()
                                                : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isLess(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                          : extent.getComponent<2>());
        const hkSimdFloat32 maxVertexExtent =
            extent.getComponent<0>().isGreater(extent.getComponent<1>().isGreater(extent.getComponent<2>())
                                                   ? extent.getComponent<1>()
                                                   : extent.getComponent<2>())
                ? extent.getComponent<0>()
                : (extent.getComponent<1>().isGreater(extent.getComponent<2>()) ? extent.getComponent<1>()
                                                                             : extent.getComponent<2>());
        printf(str_o_min_f, minVertexExtent.getReal());
        printf(str_o_max_f, maxVertexExtent.getReal());
        printf(str_other_min_max_f, maxVertexExtent.getReal() / minVertexExtent.getReal());
    }
}
}
}   // namespace ns_NVFlex_printHknpShapeInfo
#pragma pop_macro("g_vectorfConstants")
