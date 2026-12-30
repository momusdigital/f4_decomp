// Functions of bsmain/BSOcclusionShape in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/NiPlane.h"
#include "types/BSOcclusionShape.h"

// @f4 0x141cbeff0  bsmain/BSOcclusionShape.cpp:70



// Intersects the segment with plane 0 and tests that the hit point is not behind plane 1 or plane 2.
// src: PC_PDB_2019 0x141cbeff0
bool BSOcclusionShape::TestLineSegment(NiPoint3& akPoint0, NiPoint3& akPoint1, NiPlane const& akPlane0, NiPlane const& akPlane1, NiPlane const& akPlane2)
{
    NiPoint3 direction = akPoint1 - akPoint0;
    NiPoint3 normal = akPlane0.m_kNormal;
    float denominator = normal * direction;
    if (denominator == 0.0f)
        return false;

    float t = (akPlane0.m_fConstant - akPoint0 * normal) / denominator;
    if (t < 0.0f || t > 1.0f)
        return false;

    NiPoint3 intersection = direction * t + akPoint0;
    if ((akPlane1.m_kNormal * intersection - akPlane1.m_fConstant) < -0.0001 || (akPlane2.m_kNormal * intersection - akPlane2.m_fConstant) < -0.0001)
        return false;
    return true;
}

// @f4 0x141cbf140  bsmain/BSOcclusionShape.cpp:95
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSOcclusionShape_TestLineSegmentAllPlanes {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float Dot(const NiPoint3& a, NiPoint3 b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// src: PC_PDB_2019
class NiPlane {
public:
    float Distance(const NiPoint3& arPoint) const { return (m_kNormal.x * arPoint.x + m_kNormal.y * arPoint.y + m_kNormal.z * arPoint.z) - m_fConstant; }

    NiPoint3 m_kNormal;
    float m_fConstant;
};

// src: PC_PDB_2019
class NiFrustumPlanes {
public:
    enum { MAX_PLANES = 6 };
    NiPlane m_akCullingPlanes[MAX_PLANES];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// src: PC_PDB_2019
class BSOcclusionShape {
public:
    static bool TestLineSegmentAllPlanes(NiPoint3& akPoint0, NiPoint3& akPoint1, const NiPlane& akPlane0, const NiFrustumPlanes& akPlanes);
};

// src: PC_PDB_2019 0x141cbf140
bool BSOcclusionShape::TestLineSegmentAllPlanes(NiPoint3& akPoint0, NiPoint3& akPoint1, const NiPlane& akPlane0, const NiFrustumPlanes& akPlanes)
{
    const NiPoint3 kDir = akPoint1 - akPoint0;
    const NiPoint3 kNorm = akPlane0.m_kNormal;
    const float fDenom = Dot(kNorm, kDir);
    if (fDenom == 0.0f)
        return false;

    const float fT = (akPlane0.m_fConstant - Dot(akPoint0, kNorm)) / fDenom;
    if (fT < 0.0f || fT > 1.0f)
        return false;

    const NiPoint3 kPoint = kDir * fT + akPoint0;
    unsigned int uiBit = 1;
    for (int i = 0; i < NiFrustumPlanes::MAX_PLANES; ++i, uiBit += uiBit) {
        if (akPlanes.m_uiActivePlanes & uiBit) {
            if (akPlanes.m_akCullingPlanes[i].Distance(kPoint) <= -0.001f)
                return false;
        }
    }
    return true;
}
}   // namespace ns_BSOcclusionShape_TestLineSegmentAllPlanes
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
