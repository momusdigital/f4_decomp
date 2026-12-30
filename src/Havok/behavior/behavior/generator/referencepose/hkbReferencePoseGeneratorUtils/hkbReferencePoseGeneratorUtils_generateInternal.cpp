#include "hkPlanarPrelude.h"
#include "havok_base.h"

class hkbGeneratorOutput {
public:
    enum TrackId { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

    struct MasterHeader {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader {
        enum { kDisabled = 0x10 };

        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Track {
        TrackHeader* m_header;
        hkQsTransformf* m_data;
    };

    struct Tracks {
        __declspec(align(16)) MasterHeader m_masterHeader;
        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    bool hasTrack(TrackId id) const
    {
        return m_tracks->m_masterHeader.m_numTracks > id && !(m_tracks->headers()[id].m_flags & TrackHeader::kDisabled);
    }

    int getNumPoseBones() const { return m_tracks->headers()[TRACK_POSE].m_numData; }

    hkQsTransformf* getTransformTrack(TrackId id)
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->headers()[id].m_dataOffset);
    }

    void setTrackOnFraction(TrackId id, float fraction) { m_tracks->headers()[id].m_onFraction = fraction; }

    float* getBoneWeights()
    {
        return reinterpret_cast<float*>(getTransformTrack(TRACK_POSE) + getNumPoseBones());
    }

    Track getTrack(TrackId id)
    {
        TrackHeader* header = &m_tracks->headers()[id];
        Track track = {header, reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + header->m_dataOffset)};
        return track;
    }
private:
    Tracks* m_tracks;

    bool m_deleteTracks;
};

class hkbReferencePoseGeneratorUtils {
public:
    static void generateInternal(const hkQsTransformf& worldFromModel, const hkQsTransformf* referencePose,
                                 int numReferenceBones, hkbGeneratorOutput& output);
};

extern const hkQuaternionf g_vectorfConstants_32_m128_f32_0;
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

// src: PC_PDB_2019 0x1418e0860
void hkbReferencePoseGeneratorUtils::generateInternal(const hkQsTransformf& oldWorldFromModel,
                                                     const hkQsTransformf* referencePose, int,
                                                     hkbGeneratorOutput& output)
{
    if (output.hasTrack(hkbGeneratorOutput::TRACK_POSE)) {
        const int numBones = output.getNumPoseBones();
        if (numBones > 0) {
            const hkbGeneratorOutput::Track pose = output.getTrack(hkbGeneratorOutput::TRACK_POSE);
            hkString::memCpy16(pose.m_data, referencePose, numBones * (sizeof(hkQsTransformf) / sizeof(hkQuadFloat32)));
            pose.m_header->m_onFraction = 1.0f;
            float* weights = output.getBoneWeights();
            for (int i = 0; i < numBones + 1; ++i)
                weights[i] = 1.0f;
        }
    }

    *output.getTransformTrack(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL) = oldWorldFromModel;
    output.setTrackOnFraction(hkbGeneratorOutput::TRACK_WORLD_FROM_MODEL, 1.0f);
    if (output.hasTrack(hkbGeneratorOutput::TRACK_EXTRACTED_MOTION)) {
        hkQsTransformf& motion = *output.getTransformTrack(hkbGeneratorOutput::TRACK_EXTRACTED_MOTION);
        hkVector4f zero;
        zero.setZero();
        motion.setTranslation(zero);
        motion.setRotation(g_vectorfConstants_32_m128_f32_0);
        motion.setScale(g_vectorfConstants_3_m128_f32_0);
        output.setTrackOnFraction(hkbGeneratorOutput::TRACK_EXTRACTED_MOTION, 1.0f);
    }
}
