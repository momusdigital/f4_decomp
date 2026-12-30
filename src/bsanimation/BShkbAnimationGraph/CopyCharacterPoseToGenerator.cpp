#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"

class hkaSkeleton;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;

// The track header hkbGeneratorOutput::Tracks of the game's Havok build (0x40 bytes). The track data follows the
// header at m_dataOffset: m_numTracksInLod records of kTrackDataSize bytes each, then the bone weights.
// The game reads m_numTracks and m_flags again for every getNumTracksInLod().
struct hkbGeneratorOutput::Tracks
{
    unsigned int unk00;                // 0x00
    int m_numTracks;                   // 0x04  three or more tracks: the output has an LOD
    unsigned int unk08;                // 0x08
    unsigned int unk0C;                // 0x0C
    unsigned short m_retargetingSkeletonMappers_m_data;              // 0x10  one 0x10-byte entry per track type; SetNumData resets the first m_numTracks
    short unk12;                       // 0x12
    unsigned int unk14;                // 0x14
    unsigned int unk18;                // 0x18
    unsigned char unk1C;               // 0x1C
    unsigned char unk1D;               // 0x1D
    unsigned short unk1E;              // 0x1E
    unsigned int unk20;                // 0x20
    unsigned int unk24;                // 0x24
    unsigned int unk28;                // 0x28
    unsigned int unk2C;                // 0x2C
    unsigned short unk30;              // 0x30
    short m_numTracksInLod;            // 0x32
    short m_dataOffset;                // 0x34  byte offset of the track data behind this header
    unsigned short unk36;              // 0x36
    unsigned int unk38;                // 0x38
    unsigned char m_flags;             // 0x3C  bit 0x10: no LOD
    unsigned char unk3D;               // 0x3D
    unsigned short unk3E;              // 0x3E

    int getNumTracksInLod() const
    {
        if (m_numTracks <= 2 || (m_flags & 0x10) != 0)
            return 0;
        return m_numTracksInLod;
    }
};

// hkbGeneratorOutput::TrackData (the SDK's record of one track): 48 bytes.
const size_t kTrackDataSize = 48;

// The character's setup (havok/behavior/behavior/character/hkbcharactersetup.h); the members up to the skeleton
// keep their size as unnamed fields.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    void* m_retargetingSkeletonMappers_m_data;                        // 0x10
    void* unk18;                        // 0x18
    hkaSkeleton* m_skeleton;            // 0x20
};

// hkbCharacter (havok/behavior/behavior/character/hkbcharacter.h), layout from the PDB.
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;        // 0x10
    unsigned __int64 m_userData;                                                 // 0x20
    short m_currentLod;                                                          // 0x28
    short m_numTracksInLod;                                                      // 0x2A
    hkbGeneratorOutput* m_generatorOutput;                                       // 0x30
    hkStringPtr m_name;                                                          // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                                  // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                            // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;          // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                                    // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                                    // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                                  // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                              // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;                                         // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                                  // 0x80
    hkRefPtr<hkbProjectData> m_projectData;                                      // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                      // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                           // 0x98
    hkbWorld* m_world;                                                           // 0xA0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;      // 0xA8
    hkbEventQueue* m_eventQueue;                                                 // 0xB8
    void* m_characterLuaState;                                                   // 0xC0
    hkbProjectAssetManager* m_assetManager;                                      // 0xC8
    int m_capabilities;                                                          // 0xD0
    int m_effectiveCapabilities;                                                 // 0xD4
};

// SetNumData (0x141627e00): sizes arOutput for auiNumData tracks of the skeleton.
void SetNumData(hkbGeneratorOutput& arOutput, unsigned int auiNumData, const hkaSkeleton& arSkeleton);

namespace
{
    // src: PC_PDB_2019 0x141628590
    void CopyCharacterPoseToGenerator(hkbGeneratorOutput& arOutput, hkbCharacter& arCharacter)
    {
        hkaSkeleton* skeleton = arCharacter.m_setup->m_skeleton;
        SetNumData(arOutput, arCharacter.m_generatorOutput->m_tracks->getNumTracksInLod(), *skeleton);

        // The character's pose: the track data, then one weight per track (and one more) set to 1.
        hkbGeneratorOutput* srcOutput = arCharacter.m_generatorOutput;
        int srcCount = srcOutput->m_tracks->getNumTracksInLod();
        char* srcData = (char*)srcOutput->m_tracks + srcOutput->m_tracks->m_dataOffset;
        // Q14: the destination size is the source's track count, read again from the character's output.
        memcpy_s((char*)arOutput.m_tracks + arOutput.m_tracks->m_dataOffset,
                 arCharacter.m_generatorOutput->m_tracks->getNumTracksInLod() * kTrackDataSize,
                 srcData, srcCount * kTrackDataSize);

        int numTracks = arCharacter.m_generatorOutput->m_tracks->getNumTracksInLod();
        float* weights = (float*)((char*)arOutput.m_tracks + arOutput.m_tracks->m_numTracksInLod * kTrackDataSize
                                    + arOutput.m_tracks->m_dataOffset);
        for (int i = 0; i < numTracks + 1; ++i)
            weights[i] = 1.0f;
    }
}
