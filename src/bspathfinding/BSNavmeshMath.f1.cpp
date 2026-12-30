// Functions of bspathfinding/BSNavmeshMath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshMath.h"

// @f4 0x1424c5390  bspathfinding/BSNavmeshMath.cpp:948
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#define NIPOINT3OPS_SPECIAL_MEMBERS

inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline float SqrLength(const NiPoint3& v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}


// src: PC_PDB_2019 0x1424c5390
float BSNavmeshMath::ProjectPointOntoSegment(const NiPoint3& arPoint, const NiPoint3& arSegmentStart, const NiPoint3& arSegmentEnd)
{
    float fT = 0.0f;
    NiPoint3 kSeg = arSegmentEnd - arSegmentStart;
    NiPoint3 kDiff = arPoint - arSegmentStart;
    float fDot = Dot(kDiff, kSeg);
    if (fDot > fT)
    {
        float fLenSq = SqrLength(kSeg);
        if (fDot >= fLenSq)
            fT = 1.0f;
        else
            fT = fDot / fLenSq;
    }
    return fT;
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
