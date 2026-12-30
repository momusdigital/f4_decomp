#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"

class hkbVariableBindingSet;
struct hkbNodeInfo;

// src: reasoned from the binding and node state layouts
class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    bool m_areBindablesCached;
};

// src: reasoned from the node state layout
class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkUint8 m_cloneState;
    hkUint8 m_nodeType;
    hkbNodeInfo* m_nodeInfo;
};

// src: reasoned from the common modifier enable flag
class hkbModifier : public hkbNode
{
    bool m_enable;
};

// src: reasoned from the bone index array layout
class hkbBoneIndexArray : public hkbBindable
{
public:
    hkArray<hkInt16> m_boneIndices;
};

// src: reasoned from the ragdoll control parameters
struct __declspec(align(16)) hkbRigidBodyRagdollControlData
{
    float m_hierarchyGain;
    float m_velocityDamping;
    float m_accelerationGain;
    float m_velocityGain;
    float m_positionGain;
    float m_positionMaxLinearVelocity;
    float m_positionMaxAngularVelocity;
    float m_snapGain;
    float m_snapMaxLinearVelocity;
    float m_snapMaxAngularVelocity;
    float m_snapMaxLinearDistance;
    float m_snapMaxAngularDistance;
    float m_durationToBlend;
};

// src: PC_PDB_2019 0x141fccb50
class hkbRigidBodyRagdollControlsModifier : public hkbModifier
{
public:
    hkbRigidBodyRagdollControlData m_controlData;
    hkRefPtr<hkbBoneIndexArray> m_bones;
    float m_animationBlendFraction;
};

// src: reasoned from the generator output's packed track layout
struct TrackHeader
{
    hkInt16 m_capacity;
    hkInt16 m_numData;
    struct DataLayout
    {
        hkInt16 m_offset;
        hkInt16 m_elementSizeBytes;
    } m_dataLayout;
    float m_onFraction;
    hkUint8 m_flags;
    hkUint8 m_type;
};

// src: reasoned from the output track table layout
struct hkbGeneratorOutput::Tracks
{
    int m_numBytes;
    int m_numTracks;
    hkUlong m_trackMask;
    TrackHeader m_trackHeaders[1];  // The remaining headers follow in the same allocation.
};

// src: reasoned from the header and data pair passed to the overlay routine
struct Track
{
    TrackHeader* m_header;
    void* m_data;
};

// src: reasoned from the read-only overlay input
struct ConstTrack
{
    const TrackHeader* m_header;
    const void* m_data;
};

// src: reasoned from the track slots used for the controls and blend fractions
enum TrackId
{
    TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 13,
    TRACK_RIGID_BODY_RAGDOLL_BLEND = 14,
    TRACK_ANIMATION_BLEND = 19
};

// src: reasoned from the palette initialization and track availability check
enum TrackFlags
{
    TRACK_PALETTE = 4,
    TRACK_DISABLED = 16
};

extern const float real_3f800000;

void hkbGeneratorOutputUtils_overlayPaletteTrack(const ConstTrack& trackIn, Track& trackInOut);

// src: reasoned from the lifetime of the control track's stack storage
class RagdollTrackBuffer
{
public:
    explicit RagdollTrackBuffer(int size) : m_data(hkAllocateStack<char>(size)), m_size(size) {}
    ~RagdollTrackBuffer() { hkDeallocateStack(m_data, m_size); }

    char* data() const { return m_data; }

private:
    char* m_data;
    int m_size;
};

// src: PC_PDB_2019 0x141fccb50
class hkbRagdollModifierUtils
{
public:
    static void rigidBodyRagdollControlsModifierModify(
        const hkbRigidBodyRagdollControlsModifier& mod, hkbGeneratorOutput& inOut);

private:
    // src: PC_PDB_2019 0x141fcd310
    static void setRealTrackData(hkbGeneratorOutput& inOut, int trackId, float value);
};

// src: PC_PDB_2019 0x141fccb50
void hkbRagdollModifierUtils::rigidBodyRagdollControlsModifierModify(
    const hkbRigidBodyRagdollControlsModifier& mod, hkbGeneratorOutput& inOut)
{
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    if (tracks->m_numTracks > TRACK_RIGID_BODY_RAGDOLL_CONTROLS &&
        !(tracks->m_trackHeaders[TRACK_RIGID_BODY_RAGDOLL_CONTROLS].m_flags & TRACK_DISABLED))
    {
        // Q14: Set the data pointer and header pointer separately.
        Track trackInOut;
        const int dataOffset = tracks->m_trackHeaders[TRACK_RIGID_BODY_RAGDOLL_CONTROLS].m_dataLayout.m_offset;
        trackInOut.m_data = hkAddByteOffset(tracks, dataOffset);
        trackInOut.m_header = &tracks->m_trackHeaders[TRACK_RIGID_BODY_RAGDOLL_CONTROLS];
        const int capacity = trackInOut.m_header->m_capacity;
        if (capacity == 0) {
            return;
        }

        const int indexOffset = HK_NEXT_MULTIPLE_OF(16, capacity * trackInOut.m_header->m_dataLayout.m_elementSizeBytes);
        RagdollTrackBuffer scratch(indexOffset + capacity);
        char* buffer = scratch.data();
        hkUint8* indices = reinterpret_cast<hkUint8*>(buffer + indexOffset);
        // Q14: Copy the aligned control data one quad at a time.
        const hkQuadFloat32* controls = reinterpret_cast<const hkQuadFloat32*>(&mod.m_controlData);
        hkQuadFloat32* palette = reinterpret_cast<hkQuadFloat32*>(buffer);
        palette[0] = controls[0];
        palette[1] = controls[1];
        palette[2] = controls[2];
        palette[3] = controls[3];
        int numBones = 0;
        if (mod.m_bones.val()) {
            numBones = mod.m_bones->m_boneIndices.getSize();
        }
        hkString::memSet(indices, numBones ? -1 : 0, capacity);
        const hkLong selectedBoneCount = numBones;
        for (hkLong bone = 0; bone < selectedBoneCount; ++bone) {
            const hkInt16 boneIndex = mod.m_bones->m_boneIndices.begin()[bone];
            if (boneIndex < capacity) {
                indices[boneIndex] = 0;
            }
        }

        TrackHeader header;
        header.m_onFraction = real_3f800000;
        header.m_capacity = static_cast<hkInt16>(capacity);
        header.m_dataLayout.m_elementSizeBytes = sizeof(hkbRigidBodyRagdollControlData);
        header.m_dataLayout.m_offset = 0;
        header.m_numData = 1;
        header.m_flags = TRACK_PALETTE;
        header.m_type = 0;
        const ConstTrack trackIn = { &header, buffer };
        hkbGeneratorOutputUtils_overlayPaletteTrack(trackIn, trackInOut);
        trackInOut.m_header->m_onFraction = 1.0f;
    }

    setRealTrackData(inOut, TRACK_ANIMATION_BLEND, mod.m_animationBlendFraction);
    setRealTrackData(inOut, TRACK_RIGID_BODY_RAGDOLL_BLEND, mod.m_controlData.m_durationToBlend);
}
