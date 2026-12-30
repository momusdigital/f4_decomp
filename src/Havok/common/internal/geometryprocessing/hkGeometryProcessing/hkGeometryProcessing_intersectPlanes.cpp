#include "hkPlanarPrelude.h"
#include <float.h>

struct hkGeometryProcessing
{
    static bool intersectPlanes(const hkVector4f& p0, const hkVector4f& p1,
        const hkVector4f& p2, hkVector4f& intersection);
};

// src: PC_PDB_2019 0x141803dc0
bool hkGeometryProcessing::intersectPlanes(const hkVector4f& p0, const hkVector4f& p1,
    const hkVector4f& p2, hkVector4f& intersection)
{
    hkMatrix3f A;
    A.setRows(p0, p1, p2);
    if (A.invert(FLT_EPSILON) == HK_SUCCESS)
    {
        // Each plane has equation dot(normal, point) + offset = 0.
        hkVector4f distances;
        distances.set(p0.getComponent<3>(), p1.getComponent<3>(), p2.getComponent<3>(),
            hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        distances.setNeg<3>(distances);
        intersection._setRotatedDir(A, distances);
        return true;
    }
    return false;
}
