#include "f4_common.h"
#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbGeneratorPartitionInfo.h"

class hkaSkeleton;


// src: PC_PDB_2019 for the type names. Field names and flags follow their use in the track buffer.
struct __declspec(align(16)) TrackMasterHeader
{
    int m_numBytes;
    int m_numTracks;
};

struct __declspec(align(16)) TrackHeader
{
    enum
    {
        FLAG_POSE_FORMAT = 0x03,
        FLAG_PALETTE_OR_SPARSE = 0x0c,
        FLAG_NO_BONE_WEIGHTS = 0x10
    };

    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSize;
    float m_onFraction;
    unsigned char m_flags;
};

struct hkbGeneratorOutput::Tracks
{
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1]; // First of the trailing track headers.

    TrackHeader& getTrackHeader(int track)
    {
        return *hkAddByteOffset(m_trackHeaders, static_cast<hkLong>(track) * sizeof(TrackHeader));
    }

    int getNumBoneWeights(int poseTrack) const
    {
        if (m_masterHeader.m_numTracks > poseTrack && !(m_trackHeaders[poseTrack].m_flags & TrackHeader::FLAG_NO_BONE_WEIGHTS))
            return m_trackHeaders[poseTrack].m_numData + 1;
        return 0;
    }
};

namespace
{
// src: PC_PDB_2019 0x141627e00
void SetNumData(hkbGeneratorOutput& arOutput, unsigned int auiNumData, const hkaSkeleton& arSkeleton)
{
    const int poseTrack = 2;
    if (auiNumData == 0)
    {
        for (int track = 0; track < arOutput.m_tracks->m_masterHeader.m_numTracks; ++track)
        {
            arOutput.m_tracks->getTrackHeader(track).m_onFraction = 0.0f;
            arOutput.m_tracks->getTrackHeader(track).m_flags &= static_cast<unsigned char>(~TrackHeader::FLAG_POSE_FORMAT);
            if (arOutput.m_tracks->getTrackHeader(track).m_flags & TrackHeader::FLAG_PALETTE_OR_SPARSE)
                arOutput.m_tracks->getTrackHeader(track).m_numData = 0;
        }
    }

    arOutput.m_tracks->m_trackHeaders[poseTrack].m_numData = static_cast<short>(auiNumData);

    hkbGeneratorOutput::Tracks* tracks = arOutput.m_tracks;
    const TrackHeader& poseHeader = tracks->m_trackHeaders[poseTrack];
    hkQsTransformf* pose = reinterpret_cast<hkQsTransformf*>(hkAddByteOffset(tracks, poseHeader.m_dataOffset));
    const int numBoneWeights = tracks->getNumBoneWeights(poseTrack);

    const hkLong poseBytes = sizeof(hkQsTransformf) * static_cast<hkLong>(poseHeader.m_numData);
    const hkLong weightBytes = sizeof(hkReal) * HK_NEXT_MULTIPLE_OF(4, numBoneWeights);
    hkbGeneratorPartitionInfo* partitions =
        reinterpret_cast<hkbGeneratorPartitionInfo*>(hkAddByteOffset(pose, poseBytes + weightBytes));
    return partitions->initWithAllPartitions(arSkeleton);
}
}
