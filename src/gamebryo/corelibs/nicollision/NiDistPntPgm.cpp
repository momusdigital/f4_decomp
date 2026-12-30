// Functions of gamebryo/corelibs/nicollision/NiDistPntPgm in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/NiSegment.h"
#include "types/NiParallelogram.h"
#include "types/NiSqrDistance.h"

// @f4 0x141c077c0  gamebryo/corelibs/nicollision/NiDistPntPgm.cpp:24
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS




// src: Gamebryo 2.6 source (Win32/NiMath.inl, NiAbs)
inline float NiAbs(float fValue)
{
    return float(fabs(fValue));
}

// src: Gamebryo 2.6 source (NiPoint3.inl, NiPoint3::Dot)
inline float Dot(const NiPoint3& kPt0, const NiPoint3& kPt1)
{
    return kPt0.x*kPt1.x+kPt0.y*kPt1.y+kPt0.z*kPt1.z;
}

// src: PC_PDB_2019 0x141c077c0
// src: Gamebryo 2.6 source (CoreLibs/NiCollision/NiDistPntPgm.cpp)
float NiSqrDistance::Compute(const NiPoint3& kPnt,
    const NiParallelogram& kPgm, float& fPgmParam0, float& fPgmParam1)
{
    // Q14: kDiff = m_kOrigin - kPnt (2.6 text) is split into a copy here and the
    // subtraction after fC; the single-expression form schedules the prologue
    // differently (measured: 99 code rows, 1727 B).
    NiPoint3 kDiff = kPgm.m_kOrigin;
    float fA = Dot(kPgm.m_kEdge0, kPgm.m_kEdge0);
    // Q14: operands as edge1.edge0 (2.6 writes m_kEdge0.Dot(m_kEdge1)); the 2.6
    // order is 1777 B, 44 code rows.
    float fB = Dot(kPgm.m_kEdge1, kPgm.m_kEdge0);
    float fC = Dot(kPgm.m_kEdge1, kPgm.m_kEdge1);
    kDiff -= kPnt;
    float fD = Dot(kPgm.m_kEdge0, kDiff);
    float fE = Dot(kPgm.m_kEdge1, kDiff);
    float fF = Dot(kDiff, kDiff);
    float fDet = NiAbs(fA * fC - fB * fB);

    const float fTolerance = 1e-05f;
    if (fDet >= fTolerance)
    {
        float fTmp;

        fPgmParam0 = fB * fE - fC * fD;
        fPgmParam1 = fB * fD - fA * fE;

        if (fPgmParam0 < 0)
        {
            if (fPgmParam1 < 0)  // region 6
            {
                if (fD < 0)
                {
                    fPgmParam1 = 0;
                    if (-fD >= fA)
                    {
                        fPgmParam0 = 1;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else
                    {
                        fPgmParam0 = -fD / fA;
                        return NiAbs(fD * fPgmParam0 + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 0;
                    if (fE >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam1 = -fE / fC;
                        return NiAbs(fE * fPgmParam1 + fF);
                    }
                }
            }
            else if (fPgmParam1 <= fDet)  // region 5
            {
                fPgmParam0 = 0;
                if (fE >= 0)
                {
                    fPgmParam1 = 0;
                    return NiAbs(fF);
                }
                else if (-fE >= fC)
                {
                    fPgmParam1 = 1;
                    return NiAbs(fC + 2 * fE + fF);
                }
                else
                {
                    fPgmParam1 = -fE / fC;
                    return NiAbs(fE * fPgmParam1 + fF);
                }
            }
            else  // region 4
            {
                fTmp = fB + fD;
                if (fTmp < 0)
                {
                    fPgmParam1 = 1;
                    if (-fTmp >= fA)
                    {
                        fPgmParam0 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam0 = -fTmp / fA;
                        return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 0;
                    if (fE >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fF);
                    }
                    else if (-fE >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam1 = -fE / fC;
                        return NiAbs(fE * fPgmParam1 + fF);
                    }
                }
            }
        }
        else if (fPgmParam0 <= fDet)
        {
            if (fPgmParam1 < 0)  // region 7
            {
                fPgmParam1 = 0;
                if (fD >= 0)
                {
                    fPgmParam0 = 0;
                    return NiAbs(fF);
                }
                else if (-fD >= fA)
                {
                    fPgmParam0 = 1;
                    return NiAbs(fA + 2 * fD + fF);
                }
                else
                {
                    fPgmParam0 = -fD / fA;
                    return NiAbs(fD * fPgmParam0 + fF);
                }
            }
            else if (fPgmParam1 <= fDet)  // region 0
            {
                // minimum at interior point
                float fInvDet = 1.0f / fDet;
                fPgmParam0 *= fInvDet;
                fPgmParam1 *= fInvDet;
                return NiAbs(fPgmParam0 * (fA * fPgmParam0 + fB * fPgmParam1
                    + 2 * fD) +  fPgmParam1 * (fB * fPgmParam0
                    + fC * fPgmParam1 + 2 * fE) + fF);
            }
            else  // region 3
            {
                fPgmParam1 = 1;
                fTmp = fB + fD;
                if (fTmp >= 0)
                {
                    fPgmParam0 = 0;
                    return NiAbs(fC + 2 * fE + fF);
                }
                else if (-fTmp >= fA)
                {
                    fPgmParam0 = 1;
                    return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                }
                else
                {
                    fPgmParam0 = -fTmp / fA;
                    return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                }
            }
        }
        else
        {
            if (fPgmParam1 < 0)  // region 8
            {
                if ( - fD < fA)
                {
                    fPgmParam1 = 0;
                    if (fD >= 0)
                    {
                        fPgmParam0 = 0;
                        return NiAbs(fF);
                    }
                    else
                    {
                        fPgmParam0 = -fD / fA;
                        return NiAbs(fD * fPgmParam0 + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 1;
                    fTmp = fB + fE;
                    if (fTmp >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else if (-fTmp >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam1 = -fTmp / fC;
                        return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                    }
                }
            }
            else if (fPgmParam1 <= fDet)  // region 1
            {
                fPgmParam0 = 1;
                fTmp = fB + fE;
                if (fTmp >= 0)
                {
                    fPgmParam1 = 0;
                    return NiAbs(fA + 2 * fD + fF);
                }
                else if (-fTmp >= fC)
                {
                    fPgmParam1 = 1;
                    return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                }
                else
                {
                    fPgmParam1 = -fTmp / fC;
                    return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                }
            }
            else  // region 2
            {
                fTmp = fB + fD;
                if (-fTmp < fA)
                {
                    fPgmParam1 = 1;
                    if (fTmp >= 0)
                    {
                        fPgmParam0 = 0;
                        return NiAbs(fC + 2 * fE + fF);
                    }
                    else
                    {
                        fPgmParam0 = -fTmp / fA;
                        return NiAbs(fTmp * fPgmParam0 + fC + 2 * fE + fF);
                    }
                }
                else
                {
                    fPgmParam0 = 1;
                    fTmp = fB + fE;
                    if (fTmp >= 0)
                    {
                        fPgmParam1 = 0;
                        return NiAbs(fA + 2 * fD + fF);
                    }
                    else if (-fTmp >= fC)
                    {
                        fPgmParam1 = 1;
                        return NiAbs(fA + fC + fF + 2 * (fB + fD + fE));
                    }
                    else
                    {
                        fPgmParam1 = -fTmp / fC;
                        return NiAbs(fTmp * fPgmParam1 + fA + 2 * fD + fF);
                    }
                }
            }
        }
    }
    else
    {
        // parallelogram is degenerate (a line segment)
        NiSegment kSeg;
        kSeg.m_kOrigin = kPgm.m_kOrigin;

        if (fA >= fC)
        {
            kSeg.m_kDirection = kPgm.m_kEdge0;
            fPgmParam1 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kSeg, fPgmParam0);
        }
        else
        {
            kSeg.m_kDirection = kPgm.m_kEdge1;
            fPgmParam0 = 0.0f;
            return NiSqrDistance::Compute(kPnt, kSeg, fPgmParam1);
        }
    }
}

#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
