// Functions of gamebryo/corelibs/nicollision/NiDistSegPgm in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/NiParallelogram.h"
#include "types/NiSqrDistance.h"

// @f4 0x141c00e50  gamebryo/corelibs/nicollision/NiDistSegPgm.cpp:24
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiSegment.h)
class NiSegment
{
public:
    NiSegment() : m_kOrigin(NiPoint3::ZERO), m_kDirection(NiPoint3::ZERO) {}

    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};



// src: Gamebryo 2.6 source (CoreLibs/NiMain/Win32/NiMath.inl)
float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

// src: Gamebryo 2.6 source (Win32/NiMath.inl, NiSqrt)
inline float NiSqrt(float fValue) { return float(sqrt(fValue)); }

// src: Gamebryo 2.6 source (Win32/NiPoint3.inl, NiPoint3::Length)
inline float LengthNiSqrt(const NiPoint3& v) { return NiSqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiDistSegPgm.cpp)
// Q14: Split vector assignments for origin difference, boundary segment origins, segment endpoints.
// src: PC_PDB_2019 0x141c00e50
float NiSqrDistance::Compute(const NiSegment& kSeg,
    const NiParallelogram& kPgm, float& fSegParam, float& fPgmParam0,
    float& fPgmParam1)
{
    const float fTolerance = 1e-05f;
    NiSegment kRectSeg;
    NiPoint3 kPoint;
    float fMin;
    float fMin0;
    float fTmpSegParam;
    float fTmpPgmParam0;
    float fA11;

    NiPoint3 kPlaneN = kPgm.m_kEdge0.Cross(kPgm.m_kEdge1);

    // Q14: Accumulate the normal length in the listed component order.
    if (NiAbs(kPlaneN * kSeg.m_kDirection) > (fTolerance * (NiSqrt(kPlaneN.y * kPlaneN.y + kPlaneN.x * kPlaneN.x + kPlaneN.z * kPlaneN.z) *
        LengthNiSqrt(kSeg.m_kDirection))))
    {
        NiPoint3 kDiff = kPgm.m_kOrigin;
        kDiff -= kSeg.m_kOrigin;
        float fDet = kSeg.m_kDirection.Dot(kSeg.m_kDirection);
        float fA01 = -(kSeg.m_kDirection.Dot(kPgm.m_kEdge0));
        float fA02 = -(kSeg.m_kDirection.Dot(kPgm.m_kEdge1));
        float fCof00 = kPgm.m_kEdge0.Dot(kPgm.m_kEdge0);
        float fA12 = kPgm.m_kEdge0.Dot(kPgm.m_kEdge1);
        float fA22 = kPgm.m_kEdge1.Dot(kPgm.m_kEdge1);
        float fB0 = -(kDiff.Dot(kSeg.m_kDirection));
        float fB1 = kDiff.Dot(kPgm.m_kEdge0);
        float fB2 = kDiff.Dot(kPgm.m_kEdge1);
        float fTmpPgmParam1 = fCof00 * fA22 - fA12 * fA12;
        float fCof01;
        fCof01 = fA02 * fA12 - fA01 * fA22;
        float fCof02 = fA01 * fA12 - fA02 * fCof00;
        float fA00 = fDet * fTmpPgmParam1 + fA01 * fCof01 + fA02 * fCof02;

        if (NiAbs(fA00) >= fTolerance)
        {
            float fRhs1 = fDet * fA22 - fA02 * fA02;
            float fCof12 = fA02 * fA01 - fDet * fA12;
            float fRhs0 = fDet * fCof00 - fA01 * fA01;
            float fInvDet = 1.0f / fA00;
            float fCof22 = -fB0 * fInvDet;
            float fCof11 = -fB1 * fInvDet;

            float fRhs2 = -fB2 * fInvDet;
            fSegParam = fTmpPgmParam1 * fCof22 + fCof01 * fCof11 + fCof02 * fRhs2;
            fPgmParam0 = fCof01 * fCof22 + fRhs1 * fCof11 + fCof12 * fRhs2;
            fPgmParam1 = fCof02 * fCof22 + fCof12 * fCof11 + fRhs0 * fRhs2;

            if (fSegParam < 0)
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else  // region 4m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 0m
                    {
                        fMin = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fPgmParam0, fPgmParam1);
                        fSegParam = 0;
                    }
                    else  // region 3m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 1;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1m
                    {
                        (&kRectSeg.m_kOrigin)[0] = kPgm.m_kOrigin;
                        (&kRectSeg.m_kOrigin)[0] += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else  // region 2m
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
            }
            else if (fSegParam <= 1)
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                    }
                    else // region 4
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 0;
                    }
                    else if (fPgmParam1 <= 1)  // region 0
                    {
                        fMin = NiAbs(fSegParam *
                            (fDet * fSegParam + fA01 * fPgmParam0 +
                            fA02 * fPgmParam1 + 2.0f * fB0) +
                            fPgmParam0 *
                            (fA01 * fSegParam + fCof00 * fPgmParam0 +
                            fA12 * fPgmParam1 + 2.0f * fB1) +
                            fPgmParam1 *
                            (fA02 * fSegParam + fA12 * fPgmParam0 +
                            fA22 * fPgmParam1 + 2.0f * fB2) +
                            kDiff.Dot(kDiff));
                    }
                    else  // region 3
                    {
                        (&kRectSeg.m_kOrigin)[0] = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 1;
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                    }
                    else  // region 2
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
            }
            else
            {
                if (fPgmParam0 < 0)
                {
                    if (fPgmParam1 < 0)  // region 6p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 5p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm,
                            fTmpPgmParam0, fA11);
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else  // region 4p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 0;
                        (&kRectSeg.m_kOrigin)[0] = kPgm.m_kOrigin;
                        (&kRectSeg.m_kOrigin)[0] += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
                else if (fPgmParam0 <= 1)
                {
                    if (fPgmParam1 < 0)  // region 7p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 0;
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 0p
                    {
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin = NiSqrDistance::Compute(kPoint, kPgm,
                            fPgmParam0, fPgmParam1);
                        fSegParam = 1;
                    }
                    else  // region 3p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam0);
                        fPgmParam1 = 1;
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
                else
                {
                    if (fPgmParam1 < 0)  // region 8p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 0;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else if (fPgmParam1 <= 1)  // region 1p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                    else  // region 2p
                    {
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge0;
                        kRectSeg.m_kDirection = kPgm.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fSegParam, fPgmParam1);
                        fPgmParam0 = 1;
                        kRectSeg.m_kOrigin = kPgm.m_kOrigin;
                        kRectSeg.m_kOrigin += kPgm.m_kEdge1;
                        kRectSeg.m_kDirection = kPgm.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg,
                            fTmpSegParam, fTmpPgmParam0);
                        fA11 = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                        kPoint = kSeg.m_kOrigin;
                        kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kPgm,
                            fTmpPgmParam0, fA11);
                        fTmpSegParam = 1;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParam = fTmpSegParam;
                            fPgmParam0 = fTmpPgmParam0;
                            fPgmParam1 = fA11;
                        }
                    }
                }
            }

            return fMin;
        }
    }

    // kSeg and rectoid are parallel
    kRectSeg.m_kOrigin = kPgm.m_kOrigin;
    kRectSeg.m_kDirection = kPgm.m_kEdge0;
    fMin = NiSqrDistance::Compute(kSeg, kRectSeg, fSegParam,
        fPgmParam0);
    fPgmParam1 = 0;

    kRectSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam,
        fA11);
    fTmpPgmParam0 = 0;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fA11;
    }

    kRectSeg.m_kOrigin = kPgm.m_kOrigin;
    kRectSeg.m_kOrigin += kPgm.m_kEdge1;
    kRectSeg.m_kDirection = kPgm.m_kEdge0;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam,
        fTmpPgmParam0);
    fA11 = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fA11;
    }

    kRectSeg.m_kOrigin = kPgm.m_kOrigin;
    kRectSeg.m_kOrigin += kPgm.m_kEdge0;
    kRectSeg.m_kDirection = kPgm.m_kEdge1;
    fMin0 = NiSqrDistance::Compute(kSeg, kRectSeg, fTmpSegParam,
        fA11);
    fTmpPgmParam0 = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fA11;
    }

    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kPgm, fTmpPgmParam0,
        fA11);
    fTmpSegParam = 0;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fA11;
    }

    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
    fMin0 = NiSqrDistance::Compute(kPoint, kPgm, fTmpPgmParam0,
        fA11);
    fTmpSegParam = 1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParam = fTmpSegParam;
        fPgmParam0 = fTmpPgmParam0;
        fPgmParam1 = fA11;
    }

    return fMin;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
