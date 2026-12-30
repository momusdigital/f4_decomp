#include "f4_common.h"

#include "hkbGeneratorOutput.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019
class hkaSkeleton;

// src: PC_PDB_2019 0x14188b210
class hkbGeneratorOutputUtils
{
public:
    static void copyTrackData(const hkbGeneratorOutput& generatorOutputIn,
                              hkbGeneratorOutput& generatorOutputOut, bool copyPose);
    static void copyDataToRootGeneratorOutput(const hkbGeneratorOutput& generatorOutputIn,
                                              const hkaSkeleton* skeleton,
                                              hkbGeneratorOutput& rootGeneratorOutput);
};

// src: PC_PDB_2019 0x1418a6340
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& generatorOutputIn,
                                            const hkaSkeleton* skeleton,
                                            hkbGeneratorOutput& generatorOutputOut);
};

namespace
{
    // src: reasoned names for the track buffer layout
    enum { TrackPose = 2, TrackDisabled = 0x10, PartitionInfoWords = 10 };

    struct TrackMasterHeader
    {
        int32_t m_numBytes;
        int32_t m_numTracks;
        int32_t m_reserved0;
        int32_t m_reserved1;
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
        uint16_t m_reserved;
    };
}

// src: PC_PDB_2019 hkbGeneratorOutput::Tracks
struct hkbGeneratorOutput::Tracks
{
    TrackMasterHeader m_master;
    TrackHeader m_headers[1]; // The buffer extends this array to m_numTracks entries.

    bool hasPose() const
    {
        return m_master.m_numTracks > TrackPose && !(m_headers[TrackPose].m_flags & TrackDisabled);
    }

    hkQsTransformf* poseData() const
    {
        char* data = reinterpret_cast<char*>(const_cast<Tracks*>(this)) + m_headers[TrackPose].m_dataOffset;
        return reinterpret_cast<hkQsTransformf*>(data);
    }

    ptrdiff_t poseTransformCount() const
    {
        return m_headers[TrackPose].m_numData;
    }

    float* boneWeights() const
    {
        return reinterpret_cast<float*>(poseData() + poseTransformCount());
    }

    int numBoneWeights() const
    {
        return hasPose() ? m_headers[TrackPose].m_numData + 1 : 0;
    }

    const TrackHeader& poseHeader() const
    {
        return m_headers[TrackPose];
    }

};

namespace
{
    // src: reasoned name for the pose track's data and partition layout
    struct PoseTrack
    {
        const TrackHeader& m_header;
        int m_numWeights;
        uint32_t* m_data;

        PoseTrack(const hkbGeneratorOutput::Tracks& tracks)
            : m_header(tracks.poseHeader()),
              m_numWeights(tracks.numBoneWeights()),
              m_data(reinterpret_cast<uint32_t*>(tracks.poseData()))
        {
        }

        template <class WordOffset>
        WordOffset paddedWeightWords() const
        {
            return static_cast<WordOffset>(m_numWeights + 3) & ~WordOffset(3);
        }

        template <class WordOffset>
        WordOffset transformWords() const
        {
            return static_cast<WordOffset>(m_header.m_numData) * WordOffset(sizeof(hkQsTransformf) / sizeof(uint32_t));
        }

    };
}

// src: PC_PDB_2019 0x14188b210
void hkbGeneratorOutputUtils::copyDataToRootGeneratorOutput(const hkbGeneratorOutput& generatorOutputIn,
                                                           const hkaSkeleton* skeleton,
                                                           hkbGeneratorOutput& rootGeneratorOutput)
{
    copyTrackData(generatorOutputIn, rootGeneratorOutput, false);
    hkbLodUtils::initPoseFromPartialPoseLocal(generatorOutputIn, skeleton, rootGeneratorOutput);

    const hkbGeneratorOutput::Tracks& inTracks = *generatorOutputIn.m_tracks;
    if (!inTracks.hasPose())
    {
        return;
    }
    const hkbGeneratorOutput::Tracks& outTracks = *rootGeneratorOutput.m_tracks;
    if (!outTracks.hasPose())
    {
        return;
    }

    const PoseTrack poseIn(inTracks);
    const PoseTrack poseOut(outTracks);
    // Q14: Calculate the input and output offsets together before copying.
    const ptrdiff_t inWeightWords = poseIn.paddedWeightWords<ptrdiff_t>();
    const ptrdiff_t inTransformWords = poseIn.transformWords<ptrdiff_t>();
    const size_t outTransformWords = poseOut.transformWords<size_t>();
    const size_t outWeightWords = poseOut.paddedWeightWords<size_t>();
    uint32_t* outPartition = poseOut.m_data + (outTransformWords + outWeightWords);
    const uint32_t* inPartition = poseIn.m_data + (inWeightWords + inTransformWords);
    hkString::memCpy4(outPartition, inPartition, PartitionInfoWords);

    const hkbGeneratorOutput::Tracks* tracks = rootGeneratorOutput.m_tracks;
    const int numBoneWeights = tracks->numBoneWeights();
    float* boneWeights = tracks->boneWeights();
    for (int boneIndex = 0; boneIndex < numBoneWeights; ++boneIndex)
    {
        boneWeights[boneIndex] = 1.0f;
    }
}
