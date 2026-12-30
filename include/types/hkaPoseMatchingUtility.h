// hkaPoseMatchingUtility: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkQsTransformf;
class hkQuaternionf;
class hkaAnimationBinding;

class hkaPoseMatchingUtility
{
public:
    int findBestCandidatePoseIndex(const hkQsTransformf *, float &) const;
    int addCandidatePose(const hkQsTransformf *, const hkaAnimationBinding *, float);
    void computeReferenceFrame(const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf &, hkQsTransformf &) const;
    void computeOrientation(const hkQsTransformf *, hkQuaternionf &) const;

    __declspec(align(8)) uint8_t m_candidatePoses[0x10];   // hkArray<hkaPoseMatchingUtility::CandidatePoseInfo,hkContainerHeapAllocator>, 0x0
    hkVector4f m_rotationAxis;   // 0x10
    short m_rootBoneIdx;   // 0x20
    short m_otherBoneIdx;   // 0x22
    short m_anotherBoneIdx;   // 0x24
};   // 0x30
