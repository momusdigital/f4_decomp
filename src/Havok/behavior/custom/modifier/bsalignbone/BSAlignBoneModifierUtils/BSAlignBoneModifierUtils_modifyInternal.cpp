#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include <intrin.h>
#include <cstdint>

extern const float real_41200000;
extern const float real_3e800000;

struct hkbModifier : hkReferencedObject
{
    std::uint64_t m_modifierState0;
    std::uint64_t m_modifierState1;
    std::uint64_t m_modifierState2;
    std::uint64_t m_modifierState3;
    std::uint64_t m_modifierState4;
    std::uint64_t m_modifierState5;
    std::uint64_t m_modifierState6;
    std::uint64_t m_modifierState7;
    std::uint64_t m_modifierState8;
};

class BSAlignBoneModifier : public hkbModifier
{
public:
    std::int8_t m_context;
    short m_boneIndex;
    hkStringPtr m_targetName;
    hkBool m_rotation;
    hkBool m_translation;
    hkBool m_mirrored;
    short m_weaponBoneIndex;
    short m_weaponMirroredBoneIndex;
    hkBool m_debugVisuals;
    hkBool m_debugMode;
    hkVector4f m_debugTargetLocation;
    hkQuaternionf m_debugTargetRotation;
    hkBool m_hasTarget;
    hkQsTransformf m_targetMS;
};

struct hkaSkeleton;
struct hkbCharacterSetup;

class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    std::uint64_t m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbRagdollInterface* m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};

struct hkbCharacterSetup : hkReferencedObject
{
    hkArray<hkRefPtr<const hkaSkeleton>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

struct hkaSkeleton : hkReferencedObject
{
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
};

class hkaPose
{
public:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;
};

// The generator output's track buffer: a master header followed by one header per track.
struct GeneratorOutputTracks
{
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkFloat32 m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];
};

enum { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

static __forceinline GeneratorOutputTracks* tracksOf(const hkbGeneratorOutput& output)
{
    return reinterpret_cast<GeneratorOutputTracks*>(output.m_tracks);
}

// A view of one track of the generator output: its header and its data.
class GeneratorOutputTrack
{
public:
    GeneratorOutputTrack(GeneratorOutputTracks::TrackHeader* header, float* data) : m_header(header), m_data(data) {}

    hkInt16 getNumData() const { return m_header->m_numData; }
    hkQsTransformf* getDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }

private:
    GeneratorOutputTracks::TrackHeader* m_header;
    float* m_data;
};

static __forceinline GeneratorOutputTrack getTrack(hkbGeneratorOutput& output, int trackId)
{
    GeneratorOutputTracks* tracks = tracksOf(output);
    return GeneratorOutputTrack(&tracks->m_trackHeaders[trackId],
        reinterpret_cast<float*>(reinterpret_cast<char*>(tracks) + tracks->m_trackHeaders[trackId].m_dataOffset));
}

static __forceinline bool hasTrack(const hkbGeneratorOutput& output, int track)
{
    return track < tracksOf(output)->m_numTracks && !(tracksOf(output)->m_trackHeaders[track].m_flags & 16);
}

extern "C" hkQsTransformf* hkaPose_calculateBoneModelSpace(hkaPose*, int);

static __forceinline const hkQsTransformf& getBoneModelSpace(hkaPose& pose, int boneIdx)
{
    if (!(pose.m_boneFlags[boneIdx] & 2))
        return pose.m_modelPose[boneIdx];
    return *hkaPose_calculateBoneModelSpace(&pose, boneIdx);
}
extern "C" void BSCustomUtils_DrawDebugTripod(const hkQsTransformf*, float);

class BSAlignBoneModifierUtils
{
public:
    static void modifyInternal(BSAlignBoneModifier& arMod, const hkbContext& arContextC,
        hkbGeneratorOutput& arInOut, hkaPose& arPose);
};

// src: PC_PDB_2019 0x141ffe350
void BSAlignBoneModifierUtils::modifyInternal(BSAlignBoneModifier& arMod, const hkbContext& arContextC,
    hkbGeneratorOutput& arInOut, hkaPose& arPose)
{
    if (arMod.m_debugVisuals && arMod.m_hasTarget)
        BSCustomUtils_DrawDebugTripod(&arMod.m_targetMS, real_3e800000);

    const short boneIndex = arMod.m_boneIndex;
    if (boneIndex != -1)
    {
        const int numPoseLocal = hasTrack(arInOut, TRACK_POSE) ? getTrack(arInOut, TRACK_POSE).getNumData() : 0;

        if (boneIndex < numPoseLocal)
        {
            hkQsTransformf* boneTrack = &getTrack(arInOut, TRACK_POSE).getDataQsTransform()[boneIndex];
            const hkaSkeleton* skeleton = arContextC.m_character->m_setup.val()->m_animationSkeleton.val();
            const hkQsTransformf* modelTransform = &getBoneModelSpace(arPose, skeleton->m_parentIndices[boneIndex]);

            if (arMod.m_hasTarget)
            {
                hkQsTransformf boneLocal;
                boneLocal.setMulInverseMul(*modelTransform, arMod.m_targetMS);
                if (arMod.m_rotation)
                    boneTrack->m_rotation = boneLocal.getRotation();
                if (arMod.m_translation)
                    boneTrack->m_translation = boneLocal.getTranslation();
            }

            if (arMod.m_debugVisuals)
            {
                hkQsTransformf boneWS;
                boneWS.setMul(*modelTransform, *boneTrack);
                const hkQsTransformf* rootTrack = getTrack(arInOut, TRACK_WORLD_FROM_MODEL).getDataQsTransform();
                boneWS.setMul(*rootTrack, boneWS);
                BSCustomUtils_DrawDebugTripod(&boneWS, real_41200000);
            }
        }
    }
}
