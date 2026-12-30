// Functions of Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x14200ce40  Havok/behavior/custom/generator/bsoffsetanimation/BSOffsetAnimationGeneratorUtils.cpp:33
// src: reasoned partial layout of the generator base.
class hkbGenerator
{
public:
    virtual ~hkbGenerator();
private:
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
    uint64_t uiUnknown78;
    uint64_t uiUnknown80;
    uint64_t uiUnknown88;
};

// src: PC_PDB_2019, offset generator fields.
class BSOffsetAnimationGenerator : public hkbGenerator
{
public:
    hkbGenerator* m_pDefaultGenerator;
    uint64_t uiUnknown98;
    hkbGenerator* m_pOffsetClipGenerator;
    float m_fOffsetVariable;
    float m_fOffsetRangeStart;
    float m_fOffsetRangeEnd;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_BoneOffsetA;
    hkArray<short, hkContainerHeapAllocator> m_BoneIndexA;
    float m_fCurrentPercentage;
    unsigned int m_iCurrentFrame;
    hkBool m_bZeroOffset;
    hkBool m_bOffsetValid;
};

// src: PC_PDB_2019, generator output fields and track types.
class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL,
        TRACK_EXTRACTED_MOTION,
        TRACK_POSE,
    };

    enum TrackFlags
    {
        TRACK_FLAG_INVALID = 0x10,   // src: reasoned from pose availability check
    };

    // src: reasoned track layout from the pose header and payload.
    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt64 m_reserved;
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_worldFromModel;
        TrackHeader m_extractedMotion;
        TrackHeader m_pose;
    };

    bool hasPose() const
    {
        return m_tracks->m_masterHeader.m_numTracks > TRACK_POSE
            && (m_tracks->m_pose.m_flags & TRACK_FLAG_INVALID) == 0;
    }

    int getNumPoses() const
    {
        return m_tracks->m_pose.m_numData;
    }

    hkQsTransformf* accessPoseLocal() const
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_pose.m_dataOffset);
    }

    hkReal* accessBoneWeights() const
    {
        return reinterpret_cast<hkReal*>(accessPoseLocal() + m_tracks->m_pose.m_numData);
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class BSOffsetAnimationGeneratorUtils
{
public:
    static void generateInternal(
        const BSOffsetAnimationGenerator& arOffsetGenerator,
        const hkArray<hkQsTransformf, hkContainerHeapAllocator>& arBoneOffsetArray,
        const hkArray<short, hkContainerHeapAllocator>& arBoneIndexArray,
        const hkbGeneratorOutput**,
        hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 0x14200ce40
void BSOffsetAnimationGeneratorUtils::generateInternal(
    const BSOffsetAnimationGenerator& arOffsetGenerator,
    const hkArray<hkQsTransformf, hkContainerHeapAllocator>& arBoneOffsetArray,
    const hkArray<short, hkContainerHeapAllocator>& arBoneIndexArray,
    const hkbGeneratorOutput**,
    hkbGeneratorOutput& arOutput)
{
    const int iNumPoses = arOutput.hasPose() ? arOutput.getNumPoses() : 0;
    if (!arOffsetGenerator.m_bZeroOffset && arOffsetGenerator.m_bOffsetValid && iNumPoses > 0)
    {
        hkQsTransformf* pPoseLocal = arOutput.accessPoseLocal();
        const hkReal* pBoneWeights = arOutput.accessBoneWeights();
        for (int i = 0; pPoseLocal && i < arBoneIndexArray.getSize(); ++i)
        {
            const int iBone = arBoneIndexArray[i];
            if (iBone >= 0 && iBone < iNumPoses && 0.0f != pBoneWeights[iBone])
            {
                const hkQsTransformf& pose = pPoseLocal[iBone];
                const hkQsTransformf& offset = arBoneOffsetArray[i];
                hkQsTransformf composedPose;
                hkVector4f offsetTranslation;
                offsetTranslation._setRotatedDir(pose.m_rotation, offset.m_translation);
                composedPose.m_translation.setAdd(pose.m_translation, offsetTranslation);

                // Q14: Keep the quaternion product terms explicit.
                const hkVector4f poseImaginary = pose.m_rotation.getImag();
                const hkVector4f offsetImaginary = offset.m_rotation.getImag();
                const hkSimdFloat32 poseReal = pose.m_rotation.getRealPart();
                const hkSimdFloat32 offsetReal = offset.m_rotation.getRealPart();
                hkVector4f imaginary;
                imaginary.setCross(poseImaginary, offsetImaginary);
                imaginary.addMul(poseReal, offsetImaginary);
                imaginary.addMul(offsetReal, poseImaginary);
                const hkSimdFloat32 real = (offsetReal * poseReal) - poseImaginary.dot<3>(offsetImaginary);
                composedPose.m_rotation.m_vec.setXYZ_W(imaginary, real);
                composedPose.m_scale.setMul(pose.m_scale, offset.m_scale);
                pPoseLocal[iBone].m_translation = composedPose.m_translation;
                pPoseLocal[iBone].m_rotation = composedPose.m_rotation;
                pPoseLocal[iBone].m_scale = composedPose.m_scale;
            }
        }
    }
}
