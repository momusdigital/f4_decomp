// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x14164e960  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:64
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpConvexShape_calcAabb {
#define g_vectorfConstants g_vectorfConstants_2

class hkRefCountedProperties;



template <class T>
class hkRelArray {
public:
    int getSize() const { return m_size; }
    const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpConvexShape : public hknpShape {
public:
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    void calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const;

private:
    hkRelArray<hkcdVertex> m_vertices;
};

__forceinline void hknpConvexShape::calcAabbNoRadius(const hkTransformf& transform, hkAabb& aabb) const
{
    hkAabb bounds;
    bounds.setEmpty();
    const hkcdVertex* vertices = m_vertices.begin();
    const hkRotationf& rotation = transform.getRotation();
    for (int i = 0; i < m_vertices.getSize(); i += 4) {
        const hkVector4f columnX = rotation.getColumn<0>();
        const hkVector4f columnY = rotation.getColumn<1>();
        const hkVector4f columnZ = rotation.getColumn<2>();
        const hkVector4f vertex0 = vertices[0];
        const hkVector4f vertex1 = vertices[1];
        const hkVector4f vertex2 = vertices[2];
        const hkVector4f vertex3 = vertices[3];
        vertices += 4;

        hkVector4f a, b, c, d;
        hkVector4f ax, bx, cx, dx;
        ax.setMul(columnX, vertex0.getComponent<0>());
        bx.setMul(columnX, vertex1.getComponent<0>());
        cx.setMul(columnX, vertex2.getComponent<0>());
        dx.setMul(columnX, vertex3.getComponent<0>());
        a.setMul(columnY, vertex0.getComponent<1>());
        b.setMul(columnY, vertex1.getComponent<1>());
        c.setMul(columnY, vertex2.getComponent<1>());
        d.setMul(columnY, vertex3.getComponent<1>());
        a.add(ax);
        b.add(bx);
        c.add(cx);
        d.add(dx);
        a.addMul(columnZ, vertex0.getComponent<2>());
        b.addMul(columnZ, vertex1.getComponent<2>());
        c.addMul(columnZ, vertex2.getComponent<2>());
        d.addMul(columnZ, vertex3.getComponent<2>());
        bounds.includePoint(a);
        bounds.includePoint(b);
        bounds.includePoint(c);
        bounds.includePoint(d);
    }
    const hkVector4f translation = transform.getTranslation();
    aabb.m_min.setAdd(bounds.m_min, translation);
    aabb.m_max.setAdd(bounds.m_max, translation);
}

// src: PC_PDB_2019 0x14164e960
void hknpConvexShape::calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const
{
    calcAabbNoRadius(transform, aabbOut);
    hkSimdFloat32 radius;
    radius.setFromFloat(m_convexRadius);
    aabbOut.expandBy(radius);
}
}   // namespace ns_hknpConvexShape_calcAabb
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14164ec00  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:1075
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpConvexShape_getFaceInfo {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf





class hknpConvexShape : public hknpShape
{
public:
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minHalfAngleOut) const;

protected:
    hkRelArray<hkcdVertex> m_vertices;
};

// src: PC_PDB_2019 0x14164ec00
void hknpConvexShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
{
    const hkcdVertex* vertices = m_vertices.begin();
    const hkLong packedIndices = faceId;
    const hkLong aIndex = (packedIndices >> 24) & 0xff;
    const hkLong bIndex = (packedIndices >> 16) & 0xff;
    const hkLong cIndex = (packedIndices >> 8) & 0xff;
    const hkLong dIndex = packedIndices & 0xff;
    const hkVector4f a = vertices[aIndex];
    const hkVector4f points[] = {
        a, vertices[bIndex], vertices[cIndex], vertices[dIndex]
    };

    hkVector4f diagonalAC, diagonalBD;
    diagonalAC.setSub(points[2], points[0]);
    diagonalBD.setSub(points[3], points[1]);
    planeOut.setCross(diagonalAC, diagonalBD);
    planeOut.normalizeIfNotZero<3>();
    planeOut.setPlaneConstant(a);
    minAngleOut = 0;
}
}   // namespace ns_hknpConvexShape_getFaceInfo
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
