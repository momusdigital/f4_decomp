// Functions of gamebryo/corelibs/nicollision/NiDistSegTri in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/NiTrigon.h"

// @f4 0x141bffdf0  gamebryo/corelibs/nicollision/NiDistSegTri.cpp:36
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source (NiSegment.h); PC_PDB_2019 layout (size 0x18)
class NiSegment
{
public:
    // The game's kTriSeg starts as two copies of NiPoint3::ZERO (listing +0x5e..+0x100).
    NiSegment() : m_kOrigin(NiPoint3::ZERO), m_kDirection(NiPoint3::ZERO) {}

    NiPoint3 m_kOrigin;
    NiPoint3 m_kDirection;
};


// src: PC_PDB_2019 (NiSqrDistance)
class NiSqrDistance
{
public:
    static float Compute(const NiSegment& kSeg0, const NiSegment& kSeg1,
        float& fSeg0Param, float& fSeg1Param);
    static float Compute(const NiPoint3& kPnt, const NiTrigon& kTri,
        float& fTriParam0, float& fTriParam1);
    static float Compute(const NiSegment& kSeg, const NiTrigon& kTri,
        float& fSegParm, float& fTriParm0, float& fTriParm1);
};

// src: Gamebryo 2.6 source (Win32/NiMath.inl, NiAbs)
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

// src: Gamebryo 2.6 source (Win32/NiMath.inl, NiSqrt)
inline float NiSqrt(float fValue) { return float(sqrt(fValue)); }

// src: Gamebryo 2.6 source (Win32/NiPoint3.inl, NiPoint3::Length)
inline float LengthNiSqrt(const NiPoint3& v) { return NiSqrt(v.x * v.x + v.y * v.y + v.z * v.z); }

// src: Gamebryo 2.6 source (Win32/NiPoint3.inl, NiPoint3::Cross)
inline NiPoint3 CrossNi(const NiPoint3& a, const NiPoint3& b)
{
    return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// src: PC_PDB_2019 0x141bffdf0
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiDistSegTri.cpp)
float NiSqrDistance::Compute(const NiSegment& kSeg, const NiTrigon& kTri,
    float& fSegParm, float& fTriParm0, float& fTriParm1)
{
    const float fTolerance = 1e-05f;
    NiSegment kTriSeg;
    NiPoint3 kPoint;
    float fMin, fMin0, fTmpSegParm, fTmpTriParm0, fTmpTriParm1;

    // Q14: split vector subtraction/addition via -= and += across kDiff, kTriSeg, and kPoint
    // to match the listing's operand schedule, spill order, and tail-merges.
    NiPoint3 kDiff = kTri.m_kOrigin;
    kDiff -= kSeg.m_kOrigin;
    float fA00 = kSeg.m_kDirection.Dot(kSeg.m_kDirection);
    float fA01 = -(kSeg.m_kDirection.Dot(kTri.m_kEdge0));
    float fA02 = -(kSeg.m_kDirection.Dot(kTri.m_kEdge1));
    float fA11 = kTri.m_kEdge0.Dot(kTri.m_kEdge0);
    float fA12 = kTri.m_kEdge0.Dot(kTri.m_kEdge1);
    float fA22 = kTri.m_kEdge1.Dot(kTri.m_kEdge1);
    float fB0 = -kDiff.Dot(kSeg.m_kDirection);
    float fB1 = kDiff.Dot(kTri.m_kEdge0);
    float fB2 = kDiff.Dot(kTri.m_kEdge1);

    // cos(a) = ((E0 x E1) * D) / (|(E0 x E1)||D|)
    NiPoint3 kPlaneN = CrossNi(kTri.m_kEdge0, kTri.m_kEdge1);

    if (NiAbs(kPlaneN * kSeg.m_kDirection)  // If not parallel ...
        > (fTolerance * (LengthNiSqrt(kPlaneN) * LengthNiSqrt(kSeg.m_kDirection))))
    {
        float fCof00 = fA11 * fA22 - fA12 * fA12;
        float fCof01 = fA02 * fA12 - fA01 * fA22;
        float fCof02 = fA01 * fA12 - fA02 * fA11;
        float fCof11 = fA00 * fA22 - fA02 * fA02;
        float fCof12 = fA02 * fA01 - fA00 * fA12;
        float fCof22 = fA00 * fA11 - fA01 * fA01;

        float fDet = fA00 * fCof00 + fA01 * fCof01 + fA02 * fCof02;
        float fInvDet = 1.0f/fDet;

        float fRhs0 = -fB0 * fInvDet;
        float fRhs1 = -fB1 * fInvDet;
        float fRhs2 = -fB2 * fInvDet;

        fSegParm = fCof00 * fRhs0 + fCof01 * fRhs1 + fCof02 * fRhs2;
        fTriParm0 = fCof01 * fRhs0 + fCof11 * fRhs1 + fCof12 * fRhs2;
        fTriParm1 = fCof02 * fRhs0 + fCof12 * fRhs1 + fCof22 * fRhs2;

        if (fSegParm < 0.0f)
        {
            if (fTriParm0 + fTriParm1 <= 1.0f)
            {
                if (fTriParm0 < 0.0f)
                {
                    if (fTriParm1 < 0.0f)   // region 4m
                    {
                        // min on face TP0=0 or TP1=0 or SP=0
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg,
                            fTmpSegParm, fTmpTriParm0);
                        fTmpTriParm1 = 0.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                            fTmpTriParm0, fTmpTriParm1);
                        fTmpSegParm = 0.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                    }
                    else    // region 3m, min on face TP0=0 or SP=0
                    {
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                        fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                            fTmpTriParm0, fTmpTriParm1);
                        fTmpSegParm = 0.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 5m
                {
                    // min on face TP1=0 or SP=0
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                        fTmpTriParm0, fTmpTriParm1);
                    fTmpSegParm = 0.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else    // region 0m, min face on SP=0
                {
                    fMin = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                        fTriParm0, fTriParm1);
                    fSegParm = 0.0f;
                }
            }
            else
            {
                if (fTriParm0 < 0.0f)   // region 2m
                {
                    // min on face TP0=0 or TP0+TP1=1 or SP=0
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                        fTmpTriParm0, fTmpTriParm1);
                    fTmpSegParm = 0.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 6m
                {
                    // min on face TP1=0 or TP0+TP1=1 or SP=0
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                        fTmpTriParm0, fTmpTriParm1);
                    fTmpSegParm = 0.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else    // region 1m, min on face TP0+TP1=1 or SP=0
                {
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 1.0f - fTriParm1;
                    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri,
                        fTmpTriParm0, fTmpTriParm1);
                    fTmpSegParm = 0.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
            }
        }
        else if (fSegParm <= 1.0f)
        {
            if (fTriParm0 + fTriParm1 <= 1.0f)
            {
                if (fTriParm0 < 0.0f)
                {
                    if (fTriParm1 < 0.0f)   // region 4
                    {
                        // min on face TP0=0 or TP1=0
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg,
                            fTmpSegParm, fTmpTriParm0);
                        fTmpTriParm1 = 0.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                    }
                    else    // region 3, min on face TP0=0
                    {
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 5, min on face TP1=0
                {
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                }
                else    // region 0, global minimum is interior, so done
                {
                    fMin = 0.0f;
                }
            }
            else
            {
                if (fTriParm0 < 0.0f)   // region 2
                {
                    // min on face TP0=0 or TP0+TP1=1
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 6
                {
                    // min on face TP1=0 or TP0+TP1=1
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else    // region 1, min on face TP0+TP1=1
                {
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 1.0f - fTriParm1;
                }
            }
        }
        else    // fSegParm > 1
        {
            if (fTriParm0 + fTriParm1 <= 1.0f)
            {
                if (fTriParm0 < 0.0f)
                {
                    if (fTriParm1 < 0.0f)   // region 4p
                    {
                        // min on face TP0=0 or TP1=0 or SP=1
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge0;
                        fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg,
                            fTmpSegParm, fTmpTriParm0);
                        fTmpTriParm1 = 0.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                        kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kTri,
                            fTmpTriParm0, fTmpTriParm1);
                        fTmpSegParm = 1.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                    }
                    else    // region 3p, min on face TP0=0 or SP=1
                    {
                        kTriSeg.m_kOrigin = kTri.m_kOrigin;
                        kTriSeg.m_kDirection = kTri.m_kEdge1;
                        fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                            fTriParm1);
                        fTriParm0 = 0.0f;
                        kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                        fMin0 = NiSqrDistance::Compute(kPoint, kTri,
                            fTmpTriParm0, fTmpTriParm1);
                        fTmpSegParm = 1.0f;
                        if (fMin0 < fMin)
                        {
                            fMin = fMin0;
                            fSegParm = fTmpSegParm;
                            fTriParm0 = fTmpTriParm0;
                            fTriParm1 = fTmpTriParm1;
                        }
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 5p
                {
                    // min on face TP1=0 or SP=1
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                    fMin0 = NiSqrDistance::Compute(kPoint, kTri, fTmpTriParm0,
                        fTmpTriParm1);
                    fTmpSegParm = 1.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else    // region 0p, min face on SP=1
                {
                    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                    fMin = NiSqrDistance::Compute(kPoint, kTri, fTriParm0,
                        fTriParm1);
                    fSegParm = 1.0f;
                }
            }
            else
            {
                if (fTriParm0 < 0.0f)   // region 2p
                {
                    // min on face TP0=0 or TP0+TP1=1 or SP=1
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                    fMin0 = NiSqrDistance::Compute(kPoint, kTri, fTmpTriParm0,
                        fTmpTriParm1);
                    fTmpSegParm = 1.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else if (fTriParm1 < 0.0f)  // region 6p
                {
                    // min on face TP1=0 or TP0+TP1=1 or SP=1
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kDirection = kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm0);
                    fTriParm1 = 0.0f;
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm,
                        fTmpTriParm1);
                    fTmpTriParm0 = 1.0f - fTmpTriParm1;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                    fMin0 = NiSqrDistance::Compute(kPoint, kTri, fTmpTriParm0,
                        fTmpTriParm1);
                    fTmpSegParm = 1.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
                else    // region 1p, min on face TP0+TP1=1 or SP=1
                {
                    kTriSeg.m_kOrigin = kTri.m_kOrigin;
                    kTriSeg.m_kOrigin += kTri.m_kEdge0;
                    kTriSeg.m_kDirection = kTri.m_kEdge1;
                    kTriSeg.m_kDirection -= kTri.m_kEdge0;
                    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm,
                        fTriParm1);
                    fTriParm0 = 1.0f - fTriParm1;
                    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
                    fMin0 = NiSqrDistance::Compute(kPoint, kTri, fTmpTriParm0,
                        fTmpTriParm1);
                    fTmpSegParm = 1.0f;
                    if (fMin0 < fMin)
                    {
                        fMin = fMin0;
                        fSegParm = fTmpSegParm;
                        fTriParm0 = fTmpTriParm0;
                        fTriParm1 = fTmpTriParm1;
                    }
                }
            }
        }

        return fMin;
    }

    // Segment and triangle are parallel.
    kTriSeg.m_kOrigin = kTri.m_kOrigin;
    kTriSeg.m_kDirection = kTri.m_kEdge0;
    fMin = NiSqrDistance::Compute(kSeg, kTriSeg, fSegParm, fTriParm0);
    fTriParm1 = 0.0f;

    kTriSeg.m_kDirection = kTri.m_kEdge1;
    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm, fTmpTriParm1);
    fTmpTriParm0 = 0.0f;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParm = fTmpSegParm;
        fTriParm0 = fTmpTriParm0;
        fTriParm1 = fTmpTriParm1;
    }

    kTriSeg.m_kOrigin = kTri.m_kOrigin;
    kTriSeg.m_kOrigin += kTri.m_kEdge0;
    kTriSeg.m_kDirection = kTri.m_kEdge1;
    kTriSeg.m_kDirection -= kTri.m_kEdge0;
    fMin0 = NiSqrDistance::Compute(kSeg, kTriSeg, fTmpSegParm, fTmpTriParm1);
    fTmpTriParm0 = 1.0f - fTmpTriParm1;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParm = fTmpSegParm;
        fTriParm0 = fTmpTriParm0;
        fTriParm1 = fTmpTriParm1;
    }

    fMin0 = NiSqrDistance::Compute(kSeg.m_kOrigin, kTri, fTmpTriParm0,
        fTmpTriParm1);
    fTmpSegParm = 0.0f;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParm = fTmpSegParm;
        fTriParm0 = fTmpTriParm0;
        fTriParm1 = fTmpTriParm1;
    }

    kPoint = kSeg.m_kOrigin;
    kPoint += kSeg.m_kDirection;
    fMin0 = NiSqrDistance::Compute(kPoint, kTri, fTmpTriParm0, fTmpTriParm1);
    fTmpSegParm = 1.0f;
    if (fMin0 < fMin)
    {
        fMin = fMin0;
        fSegParm = fTmpSegParm;
        fTriParm0 = fTmpTriParm0;
        fTriParm1 = fTmpTriParm1;
    }

    return fMin;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
