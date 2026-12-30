#include "f4_common.h"
#include "hkPlanarPrelude.h"
namespace hkAabbUtil {
// The SDK overload the aabb version forwards to; force-inlined as in hkAabbUtil.
__forceinline void calcAabb(const hkTransformf& localToWorld, const hkVector4f& halfExtents,
                            const hkVector4f& center, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f xExtent,yExtent,zExtent;
    xExtent.setMul(localToWorld.getRotation().getColumn<0>(),halfExtents.getComponent<0>());
    yExtent.setMul(localToWorld.getRotation().getColumn<1>(),halfExtents.getComponent<1>());
    zExtent.setMul(localToWorld.getRotation().getColumn<2>(),halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    zExtent.setAdd(zExtent,extraRadius);
    hkVector4f worldHalfExtents;
    worldHalfExtents.setAdd(xExtent,yExtent);
    worldHalfExtents.add(zExtent);
    hkVector4f worldCenter;
    worldCenter._setTransformedPos(localToWorld,center);
    aabbOut.m_max.setAdd(worldCenter,worldHalfExtents);
    worldHalfExtents.setNeg<4>(worldHalfExtents);
    aabbOut.m_min.setAdd(worldHalfExtents,worldCenter);
}
// src: PC_PDB_2019 0x1417c3b00
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut)
{
    hkVector4f center; aabb.getCenter(center);
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    calcAabb(BvToWorld, halfExtents, center, extraRadius, aabbOut);
}
}
