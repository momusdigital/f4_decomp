// Functions of gamebryo/corelibs/nicollision/NiDistPntSeg in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x141bff460  gamebryo/corelibs/nicollision/NiDistPntSeg.cpp:24
struct NiPoint3
{
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
};

struct Segment
{
    NiPoint3 start;      // 0x00
    NiPoint3 dir;        // 0x0c
};

float NiSqrDistance_Compute_NiPoint3_NiSegment(const NiPoint3& kPnt, const Segment* kSeg, float* fSegParam)
{
    NiPoint3 d = kPnt - kSeg->start;
    float dot = d.Dot(kSeg->dir);
    *fSegParam = dot;
    if (!(dot > 0.0f))
    {
        *fSegParam = 0.0f;
    }
    else
    {
        float yy = kSeg->dir.y * kSeg->dir.y;
        float zz = kSeg->dir.z * kSeg->dir.z;
        float xx = kSeg->dir.x * kSeg->dir.x;
        float len2 = xx + yy + zz;
        if (dot >= len2)
        {
            *fSegParam = 1.0f;
            d = d - kSeg->dir;
        }
        else
        {
            float u = dot / len2;
            *fSegParam = u;
            d = d - kSeg->dir * u;
        }
    }
    return d.Dot(d);
}
