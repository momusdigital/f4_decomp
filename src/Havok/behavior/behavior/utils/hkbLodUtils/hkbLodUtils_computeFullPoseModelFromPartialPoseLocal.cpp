#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"

class hkaSkeleton;
class hkbGeneratorPartitionInfo;

// src: Reasoned from the packed generator output layout and pose track accesses.
struct hkbGeneratorOutput::Tracks
{
    struct __declspec(align(16)) MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        int16_t m_capacity;
        int16_t m_numData;
        int16_t m_dataOffset;
        int16_t m_elementSize;
        float m_onFraction;
        uint8_t m_flags;
        uint8_t m_type;
    };

    enum
    {
        PoseTrack = 2,
        TrackDisabled = 0x10
    };

    struct ConstTrack
    {
        const TrackHeader* m_header;
        int16_t m_dataOffset;
    };

    ConstTrack getTrack(int trackId) const
    {
        const TrackHeader* headers = m_trackHeaders;
        const TrackHeader& header = headers[trackId];
        ConstTrack track = { &header, header.m_dataOffset };
        return track;
    }

    struct PoseData
    {
        const float* m_boneWeights;
        const hkQsTransformf* m_transforms;
        const hkbGeneratorPartitionInfo* m_partitionInfo;
    };

    PoseData getPoseData(const TrackHeader& poseTrack, int numBones) const
    {
        const ConstTrack pose = getTrack(PoseTrack);
        const void* poseData = hkAddByteOffsetConst(this, pose.m_dataOffset);
        const hkQsTransformf* poseLocal = static_cast<const hkQsTransformf*>(poseData);
        const float* boneWeights = reinterpret_cast<const float*>(
            hkAddByteOffsetConst(this, pose.m_dataOffset + sizeof(hkQsTransformf) * poseTrack.m_numData));
        const ptrdiff_t paddedWeightCount = HK_NEXT_MULTIPLE_OF(4, numBones + 1);
        const hkbGeneratorPartitionInfo& partitionInfo = *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            static_cast<const float*>(poseData) +
            (sizeof(hkQsTransformf) / sizeof(float) * pose.m_header->m_numData + paddedWeightCount));
        // Q14: Keep the weight pointer first in the decoded view.
        const PoseData data = { boneWeights, poseLocal, &partitionInfo };
        return data;
    }

    MasterHeader m_header;
    TrackHeader m_trackHeaders[1];
};

class hkbLodUtils
{
public:
    static void computeFullPoseModelFromPartialPoseLocal(
        const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, hkQsTransformf* poseModelOut);

    // src: PC_PDB_2019 0x1418a6170
    static void computeFullPoseModelFromPartialPoseLocal(
    const hkQsTransformf* poseLocal, int numBones, const hkaSkeleton* skeleton,
        const hkbGeneratorPartitionInfo& partitionInfo, const float* boneWeights, hkQsTransformf* poseModelOut);
};

// src: PC_PDB_2019 0x1418a62b0
void hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(
    const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, hkQsTransformf* poseModelOut)
{
    typedef hkbGeneratorOutput::Tracks Tracks;
    const Tracks* tracks = output.m_tracks;
    if (tracks->m_header.m_numTracks <= Tracks::PoseTrack)
        return;

    // The packed buffer stores the remaining headers after the first one.
    const Tracks::TrackHeader* trackHeaders = tracks->m_trackHeaders;
    const Tracks::TrackHeader& poseTrack = trackHeaders[Tracks::PoseTrack];
    if (poseTrack.m_flags & Tracks::TrackDisabled)
        return;

    const int numBones = poseTrack.m_numData;
    if (numBones <= 0)
        return;

    const Tracks::PoseData pose = tracks->getPoseData(poseTrack, numBones);
    computeFullPoseModelFromPartialPoseLocal(
        pose.m_transforms, numBones, skeleton, *pose.m_partitionInfo, pose.m_boneWeights, poseModelOut);
}
