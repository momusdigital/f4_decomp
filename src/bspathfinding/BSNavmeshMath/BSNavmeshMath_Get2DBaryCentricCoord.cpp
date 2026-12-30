// BSNavmeshMath::Get2DBaryCentricCoord: the barycentric coordinates of aLoc in the triangle aV0 aV1 aV2, in the XY plane;
// false for a degenerate triangle.
#include "f4_common.h"
#include "NiPoint3.h"

// src: PC_PDB_2019 (class key)
class NiPoint2
{
public:
    NiPoint2() {}
    NiPoint2(float fX, float fY) : x(fX), y(fY) {}
    float x;
    float y;
};

// src: PC_PDB_2019 (class key)
class BSNavmeshMath
{
public:
    static bool Get2DBaryCentricCoord(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2, const NiPoint3& aLoc, NiPoint3& aCoord);
    static bool Get2DBaryCentricCoord(const NiPoint2& aV0, const NiPoint2& aV1, const NiPoint2& aV2, const NiPoint2& aLoc, NiPoint3& aCoord);
};

inline bool BSNavmeshMath::Get2DBaryCentricCoord(const NiPoint2& aV0, const NiPoint2& aV1, const NiPoint2& aV2, const NiPoint2& aLoc, NiPoint3& aCoord)
{
    const float fDet = (aV1.x - aV0.x) * (aV2.y - aV0.y) - (aV2.x - aV0.x) * (aV1.y - aV0.y);
    if (fDet == 0.0f)
        return false;
    const float fInvDet = 1.0f / fDet;
    aCoord.x = ((aV1.x - aLoc.x) * (aV2.y - aLoc.y) - (aV2.x - aLoc.x) * (aV1.y - aLoc.y)) * fInvDet;
    aCoord.y = ((aV2.x - aLoc.x) * (aV0.y - aLoc.y) - (aV2.y - aLoc.y) * (aV0.x - aLoc.x)) * fInvDet;
    aCoord.z = ((aV1.y - aLoc.y) * (aV0.x - aLoc.x) - (aV0.y - aLoc.y) * (aV1.x - aLoc.x)) * fInvDet;
    return true;
}

// src: PC_PDB_2019 0x1424c5100
bool BSNavmeshMath::Get2DBaryCentricCoord(const NiPoint3& aV0, const NiPoint3& aV1, const NiPoint3& aV2, const NiPoint3& aLoc, NiPoint3& aCoord)
{
    return Get2DBaryCentricCoord(NiPoint2(aV0.x, aV0.y), NiPoint2(aV1.x, aV1.y), NiPoint2(aV2.x, aV2.y), NiPoint2(aLoc.x, aLoc.y), aCoord);
}
