// Functions of bsmain/BSMasterParticleSystem in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "NiAVObject.h"

// @f4 0x141cfb120  bsmain/BSMasterParticleSystem.cpp:160
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS



static inline float SquaredLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

static inline bool NearlyEqual(float afFirst, float afSecond)
{
    if (afFirst > afSecond)
    {
        return (afFirst - afSecond) < 0.001f;
    }
    else
    {
        return (afSecond - afFirst) < 0.001f;
    }
}

namespace
{
    struct SortFunctor
    {
        NiPoint3 kCameraLoc;

        // src: PC_PDB_2019 0x141cfb120
        int operator()(const NiAVObject* apFirst, const NiAVObject* apSecond) const;
    };

    int SortFunctor::operator()(const NiAVObject* apFirst, const NiAVObject* apSecond) const
    {
        int iResult = 0;
        if (apFirst != apSecond)
        {
            if (apFirst)
            {
                if (apSecond)
                {
                    float fDist1 = SquaredLength(apFirst->m_kWorld.m_Translate - kCameraLoc);
                    float fDist2 = SquaredLength(apSecond->m_kWorld.m_Translate - kCameraLoc);
                    if (!NearlyEqual(fDist1, fDist2))
                    {
                        iResult = fDist1 > fDist2 ? 1 : -1;
                    }
                }
                else
                {
                    iResult = -1;
                }
            }
            else if (apSecond)
            {
                iResult = 1;
            }
        }
        return iResult;
    }
}
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
