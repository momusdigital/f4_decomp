// Functions of Havok/behavior/behavior/driver/footik/hkbFootIkDriverInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418cb0f0  Havok/behavior/behavior/driver/footik/hkbFootIkDriverInfo.cpp:36
// src: PDB 1.10.155
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;   // g_vectorfConstants[3]: {1, 1, 1, 1}

// A skeleton the foot IK driver runs on; only the parent list is used here. // src: PDB 1.10.155
struct hkaSkeleton : public hkReferencedObject
{
    hkStringPtr m_name;                                         // 0x10
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

// True when the first three components are finite and have unit length within epsilon.
__forceinline bool isUnitAxis3(const hkVector4f& axis, hkFloat32 epsilon)
{
    if (!axis.isOk3())
        return false;
    const hkSimdFloat32 lenZero = axis.lengthSquared3() - hkSimdFloat32::convert(g_vectorfConstants_3_m128_f32_0);
    hkSimdFloat32 absLenZero;
    absLenZero.setAbs(lenZero);
    return absLenZero < hkSimdFloat32::fromFloat(epsilon);
}

// Configuration of the foot IK driver. // src: PDB 1.10.155
struct hkbFootIkDriverInfo : public hkReferencedObject
{
    // One foot: the three leg bones, the knee axis and the ankle height limits. // src: PDB 1.10.155
    struct __declspec(align(16)) Leg
    {
        hkVector4f m_kneeAxisLS;          // 0x00
        hkVector4f m_footEndLS;           // 0x10
        float m_footPlantedAnkleHeightMS; // 0x20
        float m_footRaisedAnkleHeightMS;  // 0x24
        float m_maxAnkleHeightMS;         // 0x28
        float m_minAnkleHeightMS;         // 0x2c
        float m_maxKneeAngleDegrees;      // 0x30
        float m_minKneeAngleDegrees;      // 0x34
        float m_maxAnkleAngleDegrees;     // 0x38
        hkInt16 m_hipIndex;               // 0x3c
        hkInt16 m_hipSiblingIndex;        // 0x3e
        hkInt16 m_kneeIndex;              // 0x40
        hkInt16 m_kneeSiblingIndex;       // 0x42
        hkInt16 m_ankleIndex;             // 0x44
    };

    hkArray<Leg, hkContainerHeapAllocator> m_legs; // 0x10
    bool isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const;
};

// Checks that every configured leg is complete, unique, has a normalized knee axis, sane ankle height
// limits and a bone chain that runs ankle -> knee -> hip inside the skeleton.
// src: PC_PDB_2019 0x1418cb0f0
bool hkbFootIkDriverInfo::isValid(const hkaSkeleton* skeleton, hkStringPtr& errorString) const
{
    const __int64 numLegs = m_legs.getSize();
    for (__int64 legIndex = 0; legIndex < numLegs; ++legIndex)
    {
        const hkbFootIkDriverInfo::Leg& leg = m_legs.begin()[legIndex];
        if (leg.m_ankleIndex < 0 || leg.m_kneeIndex < 0 || leg.m_hipIndex < 0)
        {
            errorString = "You must specify the three bones for each leg.";
            return false;
        }

        if (leg.m_ankleIndex == leg.m_kneeIndex || leg.m_kneeIndex == leg.m_hipIndex ||
            leg.m_hipIndex == leg.m_ankleIndex)
        {
            errorString = "You must specify unique bone indices for the three bones.";
            return false;
        }

        if (!isUnitAxis3(leg.m_kneeAxisLS, 1e-4f))
        {
            errorString = "The kneeAxisLS must be normalized.";
            return false;
        }

        if (leg.m_minKneeAngleDegrees >= leg.m_maxKneeAngleDegrees)
        {
            errorString = "The maxKneeAngleDegrees must be greater than the minKneeAngleDegrees.";
            return false;
        }

        if (!(leg.m_footPlantedAnkleHeightMS >= leg.m_minAnkleHeightMS) ||
            leg.m_footPlantedAnkleHeightMS > leg.m_maxAnkleHeightMS)
        {
            errorString = "The footPlantedAnkleHeightMS must be between minAnkleHeightMS and maxAnkleHeightMS.";
            return false;
        }

        if (!(leg.m_footRaisedAnkleHeightMS >= leg.m_minAnkleHeightMS) ||
            leg.m_footRaisedAnkleHeightMS > leg.m_maxAnkleHeightMS)
        {
            errorString = "The footRaisedAnkleHeightMS must be between minAnkleHeightMS and maxAnkleHeightMS.";
            return false;
        }

        if (leg.m_footPlantedAnkleHeightMS > leg.m_footRaisedAnkleHeightMS)
        {
            errorString = "The footPlantedAnkleHeightMS cannot be greater than the footRaisedAnkleHeightMS.";
            return false;
        }

        if (skeleton != nullptr)
        {
            int kneeDepth = -1;
            int hipDepth = -1;
            int depth = 0;
            hkInt16 boneIndex = leg.m_ankleIndex;
            while (boneIndex != -1)
            {
                if (boneIndex >= skeleton->m_parentIndices.getSize())
                {
                    errorString = "The selected bones are not contained in the assigned skeleton.";
                    return false;
                }
                if (boneIndex == leg.m_kneeIndex)
                    kneeDepth = depth;
                if (boneIndex == leg.m_hipIndex)
                    hipDepth = depth;
                boneIndex = skeleton->m_parentIndices[boneIndex];
                ++depth;
            }
            if (kneeDepth <= 0 || hipDepth <= 0 || kneeDepth >= hipDepth)
            {
                errorString = "The bones are out of order.  The hip must be rootward of the knee and the knee must "
                              "be rootward of the ankle.";
                return false;
            }
        }
    }
    return true;
}
