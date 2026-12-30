#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"


// src: PC_PDB_2019 (hkaAnimationBinding)
class hkaAnimationBinding : public hkReferencedObject
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };

    const char* m_originalSkeletonName;
    hkaAnimation* m_animation;
    hkArray<hkInt16> m_transformTrackToBoneIndices;
    hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
    hkArray<hkInt16> m_partitionIndices;
    hkInt8 m_blendHint;
};

// src: PC_PDB_2019 (hkaSkeleton)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<void*> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

// src: PC_PDB_2019 (hkaSkeletonMapper)
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseAIn, hkQsTransformf* poseBInOut, const hkInt16* partitionIndicesA, const hkInt16* partitionIndicesB, hkaAnimationBinding::BlendHint blendHint, const hkReal* weightsA, hkReal* weightsB) const;

    hkaSkeleton* m_skeletonA;
    hkaSkeleton* m_skeletonB;
};

// src: PC_PDB_2019 (hkaDefaultAnimationControlMapperData)
class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    hkaSkeletonMapper* m_mapper;
    hkArray<hkInt16> m_partitionIndicesA;
    hkArray<hkInt16> m_partitionIndicesB;
    hkArray<hkInt16> m_unmappedBones;
};

// src: PC_PDB_2019 (hkaAnimationControl)
class hkaAnimationControl : public hkReferencedObject
{
public:
    hkReal m_localTime;
    hkReal m_weight;
    hkArray<hkUint8> m_transformTrackWeights;
    hkArray<hkUint8> m_floatTrackWeights;
    hkaAnimationBinding* m_binding;
    hkArray<void*> m_listeners;
    hkReal m_motionTrackWeight;
};

// src: PC_PDB_2019 (hkaDefaultAnimationControl)
class hkaDefaultAnimationControl : public hkaAnimationControl
{
public:
    virtual void sampleTracks(hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const;

    hkReal m_masterWeight;
    hkReal m_playbackSpeed;
    hkUint32 m_overflowCount;
    hkUint32 m_underflowCount;
    int m_maxCycles;
    hkVector4f m_easeInCurve;
    hkVector4f m_easeOutCurve;
    hkReal m_easeInvDuration;
    hkReal m_easeT;
    int m_easeStatus;
    hkReal m_cropStartAmountLocalTime;
    hkReal m_cropEndAmountLocalTime;
    hkArray<void*> m_defaultListeners;
    hkaDefaultAnimationControlMapperData* m_mapper;
};

// src: PC_PDB_2019 0x1418e0050
void hkaDefaultAnimationControl::sampleTracks(hkQsTransformf* transformTracksOut, hkReal* floatTracksOut) const
{
    if (m_mapper == 0)
    {
        m_binding->m_animation->sampleTracks(m_localTime, transformTracksOut, floatTracksOut);
        return;
    }
    const hkaAnimation* animation = m_binding->m_animation;

    const int numTracks = animation->m_numberOfTransformTracks;
    hkQsTransformf* tempTracks = hkAllocateStack<hkQsTransformf>(numTracks);
    m_binding->m_animation->sampleTracks(m_localTime, tempTracks, floatTracksOut);

    const hkaSkeleton* skeleton = m_mapper->m_mapper->m_skeletonB;
    const hkArray<hkQsTransformf, hkContainerHeapAllocator>& refPose = skeleton->m_referencePose;
    const int numUnmapped = m_mapper->m_unmappedBones.getSize();
    for (hkInt16 i = 0; i < numUnmapped; i++)
    {
        transformTracksOut[i] = refPose[m_mapper->m_unmappedBones[i]];
    }

    m_mapper->m_mapper->mapPoseLocalSpace(tempTracks, transformTracksOut, m_mapper->m_partitionIndicesA.begin(), m_mapper->m_partitionIndicesB.begin(),
                                          (hkaAnimationBinding::BlendHint)m_binding->m_blendHint, 0, 0);
    hkDeallocateStack(tempTracks, numTracks);
}
