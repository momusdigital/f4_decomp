#include "hkbContext.h"
#include "havok_base.h"
#include "hkPlanarPrelude.h"

class hkaSkeleton;
class hkbBlendingTransitionEffect;

class hkbGeneratorOutput
{
public:
    enum StandardTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2,
    };

    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1 << 4,
    };

    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        __forceinline const TrackHeader* getTrackHeader() const { return m_header; }
    protected:
        TrackHeader* m_header;
        hkReal* m_data;
    };

    __forceinline bool trackExists(int trackId) const { return m_tracks->m_masterHeader.m_numTracks > trackId; }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        hkReal* data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline bool isPoseAdditive() const
    {
        return (getTrack(TRACK_POSE).getTrackHeader()->m_flags.get(TRACK_FLAG_ADDITIVE_POSE) != 0);
    }
    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const { return *(getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL)); }
    __forceinline const hkQsTransformf* getPoseLocal() const { return getTrackDataQsTransform(TRACK_POSE); }

    Tracks* m_tracks;
    hkBool m_deleteTracks;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<const void*> m_ragdollToAnimationSkeletonMapper;
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    __forceinline const hkbCharacterSetup* getSetup() const { return m_setup; }
    __forceinline hkbGeneratorOutput* getGeneratorOutput() const { return m_generatorOutput; }
    __forceinline const hkQsTransformf& getWorldFromModel() const { return m_generatorOutput->getWorldFromModel(); }
    __forceinline const hkQsTransformf* getPoseLocal() const { return m_generatorOutput->getPoseLocal(); }

    char m_pad10[0x20];
    hkbGeneratorOutput* m_generatorOutput;
    char m_pad38[0x40];
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbBlendingTransitionEffectUtils
{
public:
    static void generateInternal(
        const hkbBlendingTransitionEffect& gen,
        float timeOffset,
        const hkaSkeleton* skeleton,
        const hkQsTransformf& lastCharacterWorldFromModel,
        const hkQsTransformf* lastCharacterPose,
        const hkbGeneratorOutput** const activeChildrenOutput,
        hkbGeneratorOutput& output);
};

class hkbBlendingTransitionEffect
{
public:
    virtual void generate(
        const hkbContext& context,
        const hkbGeneratorOutput** activeChildrenOutput,
        hkbGeneratorOutput& output,
        float timeOffset) const;
};

// src: PC_PDB_2019 0x141ecc9e0
void hkbBlendingTransitionEffect::generate(
    const hkbContext& context,
    const hkbGeneratorOutput** activeChildrenOutput,
    hkbGeneratorOutput& output,
    float timeOffset) const
{
    const hkbCharacter* character = context.m_character;
    const hkbGeneratorOutput* characterOutput = character->getGeneratorOutput();
    if (characterOutput->trackExists(hkbGeneratorOutput::TRACK_POSE) && !characterOutput->isPoseAdditive())
    {
        const hkQsTransformf* lastCharacterPose = character->getPoseLocal();
        const hkQsTransformf& lastCharacterWorldFromModel = character->getWorldFromModel();
        const hkaSkeleton* skeleton = character->getSetup()->m_animationSkeleton;
        hkbBlendingTransitionEffectUtils::generateInternal(
            *this,
            timeOffset,
            skeleton,
            lastCharacterWorldFromModel,
            lastCharacterPose,
            activeChildrenOutput,
            output);
    }
}
