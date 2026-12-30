// Functions of gamebryo/corelibs/nicollision/NiCollisionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141be2060  gamebryo/corelibs/nicollision/NiCollisionUtils.cpp:424
struct NiPoint3
{
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    void SetCross(const NiPoint3& a, const NiPoint3& b)
    {
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - a.y * b.x;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }
};

bool NiCollisionUtils_IntersectTriangle(const NiPoint3& kOrigin, const NiPoint3& kDir,
                   const NiPoint3& kV1, const NiPoint3& kV2, const NiPoint3& kV3,
                   bool bCull, NiPoint3& kIntersect, float& r, float& s, float& t)
{
    NiPoint3 edge1, edge2, p, offset, q;
    edge1 = kV2;
    edge1 -= kV1;
    edge2 = kV3;
    edge2 -= kV1;
    p.SetCross(kDir, edge2);
    const float det = edge1.Dot(p);

    if (det >= 1.0e-5f) {
        offset = kOrigin;
        offset -= kV1;
        s = offset.Dot(p);
        if (s < 0.0f || s > det)
            return false;
        q.SetCross(offset, edge1);
        t = kDir.Dot(q);
        if (t < 0.0f || s + t > det)
            return false;
        r = edge2.Dot(q);
        if (r < 0.0f)
            return false;
    } else if (det <= -1.0e-5f && !bCull) {
        offset = kOrigin;
        offset -= kV1;
        s = offset.Dot(p);
        if (s > 0.0f || s < det)
            return false;
        q.SetCross(offset, edge1);
        t = kDir.Dot(q);
        if (t > 0.0f || s + t < det)
            return false;
        r = edge2.Dot(q);
        if (r > 0.0f)
            return false;
    } else {
        return false;
    }

    const float invDet = 1.0f / det;
    s *= invDet;
    t *= invDet;
    r *= invDet;
    kIntersect = kDir;
    const float scale = r;
    kIntersect.x *= scale;
    kIntersect.y *= scale;
    kIntersect.z *= scale;
    kIntersect.x += kOrigin.x;
    kIntersect.y += kOrigin.y;
    kIntersect.z += kOrigin.z;
    return true;
}
