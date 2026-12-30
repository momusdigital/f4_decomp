// Functions of Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e19f30  Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector.cpp:65
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
};

class hkaPose
{
public:
    enum
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!(m_boneFlags[boneIdx] & F_BONE_MODEL_DIRTY))
            return m_modelPose[boneIdx];
        return calculateBoneModelSpace(boneIdx);
    }

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<hkUint32> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<hkReal> m_floatSlotValues;

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
};

class hkaSkeletonUtils
{
public:
    static void getDescendants(const hkaSkeleton& skeleton, hkInt16 boneId, hkArray<hkInt16>& bonesOut, bool includeBone);
};

class hkaNpRagdollRaycastInterface
{
public:
    virtual ~hkaNpRagdollRaycastInterface();
    virtual hkBool castRay(const hkVector4& fromWS, const hkVector4& toWS, hkVector4& hitPointWS, hkVector4& hitNormalWS) = 0;
};

class hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0,
        HK_YESP = 1,
        HK_YESP_DESCENDANT = 2
    };

    struct Setup
    {
        const hkaSkeleton* m_ragdollSkeleton;
        hkaNpRagdollRaycastInterface* m_raycastInterface;
    };

    struct BonePenetration
    {
        BonePenetration();

        hkInt16 m_boneBeginIndex;
        hkInt16 m_boneEndIndex;
        hkVector4 m_penetrationPoint;
        hkVector4 m_penetrationNormal;
    };

    struct Output
    {
        hkArray<BonePenetration> m_penetrations;
    };

    hkBool detectPenetration(const hkaPose& ragdollPoseIn, Output& output);

    Setup m_setup;
    int m_numBones;
    hkArray<BonePenetrationStatus> m_boneStates;
    hkBool m_ragdollIsOut;
};

// The bone pair defaults to the root and its first child; the hit is cleared. Defined here (out of line, as its kept
// copy 0x141e19e20) because it lives in this unit: the compiler then knows it does not keep the object's address.
// src: PC_PDB_2019 0x141e19e20
hkaNpRagdollPenetrationDetector::BonePenetration::BonePenetration()
    : m_boneBeginIndex(0), m_boneEndIndex(1)
{
    m_penetrationPoint.setZero();
    m_penetrationNormal.setZero();
}

// src: PC_PDB_2019 0x141e19f30
hkBool hkaNpRagdollPenetrationDetector::detectPenetration(const hkaPose& ragdollPoseIn, Output& output)
{
    output.m_penetrations.clear();

    if (!m_ragdollIsOut)
    {
        for (hkInt16 b = 1; b < m_numBones; b++)
        {
            const hkInt16 parent = m_setup.m_ragdollSkeleton->m_parentIndices[b];
            if (m_boneStates[parent] != HK_NOP)
            {
                hkVector4 bonePointFrom;
                bonePointFrom = ragdollPoseIn.getBoneModelSpace(parent).m_translation;
                hkVector4 bonePointTo;
                bonePointTo = ragdollPoseIn.getBoneModelSpace(b).m_translation;
                hkVector4 hitNormal;
                hkVector4 hitPoint;
                hkBool properHit = m_setup.m_raycastInterface->castRay(bonePointFrom, bonePointTo, hitPoint, hitNormal);
                if (properHit)
                {
                    BonePenetration bp;
                    bp.m_boneBeginIndex = parent;
                    bp.m_boneEndIndex = b;
                    bp.m_penetrationPoint = hitPoint;
                    bp.m_penetrationNormal = hitNormal;
                    output.m_penetrations.pushBack(bp);
                }
            }
        }
    }

    for (int i = 0; i < m_boneStates.getSize(); i++)
        m_boneStates[i] = HK_NOP;

    if (output.m_penetrations.getSize() == 0)
    {
        m_ragdollIsOut = true;
        return false;
    }

    for (int i = 0; i < output.m_penetrations.getSize(); i++)
    {
        const hkInt16 boneBegin = output.m_penetrations[i].m_boneBeginIndex;
        if (m_boneStates[boneBegin] != HK_YESP_DESCENDANT)
            m_boneStates[boneBegin] = HK_YESP;

        hkArray<hkInt16> descendantBones;
        hkaSkeletonUtils::getDescendants(*m_setup.m_ragdollSkeleton, boneBegin, descendantBones, false);
        for (int j = 0; j < descendantBones.getSize(); j++)
        {
            const hkInt16 descendant = descendantBones[j];
            if (m_boneStates[descendant] != HK_YESP_DESCENDANT)
                m_boneStates[descendant] = HK_YESP_DESCENDANT;
        }
    }
    return true;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
