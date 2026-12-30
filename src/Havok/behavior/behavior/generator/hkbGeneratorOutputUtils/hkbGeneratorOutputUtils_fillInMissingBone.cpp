#include "f4_common.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"

// src: reasoned names for the track buffer layout and pose track flags.
struct __declspec(align(16)) GeneratorTrackHeader
{
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags;
    unsigned char m_type;

    enum { FLAG_NO_BONE_WEIGHTS = 0x10 };
};

struct __declspec(align(16)) GeneratorTrackMasterHeader
{
    int m_numBytes;
    int m_numTracks;
};

struct hkbGeneratorOutput::Tracks
{
    GeneratorTrackMasterHeader m_masterHeader;
    GeneratorTrackHeader m_trackHeaders[1];
};

// src: reasoned names for the partition masks and their counts.
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask;
    short m_numBones;
    short m_numPartitions;
};

extern "C" int hkBitFieldBase_countOnes(const unsigned int* bitWords, int numBits);

class hkbGeneratorOutputUtils
{
public:
    static void fillInMissingBone(hkbGeneratorOutput& inOut, short boneIndex,
                                  const hkQsTransformf* referencePose);
};

// src: PC_PDB_2019 0x14188b9b0
void hkbGeneratorOutputUtils::fillInMissingBone(hkbGeneratorOutput& inOut, short boneIndex,
                                               const hkQsTransformf* referencePose)
{
    enum { TRACK_POSE = 2 };
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    const GeneratorTrackHeader& poseTrack = tracks->m_trackHeaders[TRACK_POSE];
    short trackIndex = 0;
    const __int64 dataOffset = poseTrack.m_dataOffset;
    char* const data = reinterpret_cast<char*>(tracks) + dataOffset;
    const int numWeights = tracks->m_masterHeader.m_numTracks > TRACK_POSE &&
                                   !(poseTrack.m_flags & GeneratorTrackHeader::FLAG_NO_BONE_WEIGHTS)
                               ? poseTrack.m_numData + 1
                               : 0;
    const hkLong numPoseFloats = static_cast<hkLong>(poseTrack.m_numData) *
                                 (sizeof(hkQsTransformf) / sizeof(float));
    const hkLong alignedWeightCount = static_cast<hkLong>(numWeights + 3) & ~hkLong(3);
    const hkbGeneratorPartitionInfo& partitions = *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
        reinterpret_cast<const float*>(data) + (numPoseFloats + alignedWeightCount));

    if (boneIndex != 0)
    {
        if (partitions.m_numPartitions <= 0)
            trackIndex = boneIndex;
        else
            trackIndex = static_cast<short>(hkBitFieldBase_countOnes(partitions.m_boneMask, boneIndex));
    }

    if (tracks->m_masterHeader.m_numTracks > TRACK_POSE &&
        !(poseTrack.m_flags & GeneratorTrackHeader::FLAG_NO_BONE_WEIGHTS) &&
        0.0f == *reinterpret_cast<const float*>(reinterpret_cast<const char*>(tracks) + dataOffset +
                                               sizeof(hkQsTransformf) * poseTrack.m_numData +
                                               sizeof(float) * trackIndex))
    {
        if (referencePose)
        {
            const hkQsTransformf& source = referencePose[boneIndex];
            hkQsTransformf& target =
                reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + dataOffset)[trackIndex];
            target.set(source.getTranslation(), source.getRotation(), source.getScale());
        }
        else
        {
            reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + dataOffset)[trackIndex]
                .setIdentity();
        }
    }
}
