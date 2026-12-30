#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "types/hkbCharacterControllerModifierControlData.h"

// hkbGeneratorOutput::Tracks (struct, 0x20): the master header, then one header per track
struct hkbGeneratorOutput::Tracks
{
    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;    // 0x00
        hkInt32 m_numTracks;   // 0x04
        hkInt8 m_unused[8];    // 0x08
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;           // 0x00
        hkInt16 m_numData;            // 0x02
        hkInt16 m_dataOffset;         // 0x04
        hkInt16 m_elementSizeBytes;   // 0x06
        hkReal m_onFraction;          // 0x08
        hkInt8 m_flags;               // 0x0c
        hkInt8 m_type;                // 0x0d
    };

    TrackMasterHeader m_masterHeader;   // 0x00
    TrackHeader m_trackHeaders[1];      // 0x10
};

// The track of the character controller's control data, and the flag that marks a track as not in use
enum
{
    TRACK_CHARACTER_CONTROLLER_CONTROL_DATA = 12,
    TRACK_FLAG_INVALID = 0x10
};


// The character controller track's data (0x40): every field is a real, as the generator output stores them
struct hkbCharacterControllerControlData
{
    hkVector4f m_desiredVelocity;       // 0x00
    hkReal m_verticalGain;              // 0x10
    hkReal m_horizontalCatchUpGain;     // 0x14
    hkReal m_maxVerticalSeparation;     // 0x18
    hkReal m_maxHorizontalSeparation;   // 0x1c
    hkReal m_motionMode;                // 0x20
    hkReal m_initialVelocityAdded;      // 0x24
    hkReal m_initialVelocityCoordinates;   // 0x28
    hkReal m_forceDownwardMomentum;     // 0x2c
    hkReal m_applyGravity;              // 0x30
};

// Stand-in for hkbModifier (0x58): only its size matters here; its fields are not touched
class hkbModifier
{
public:
    virtual ~hkbModifier();

    hkUint64 unk08;   // 0x08
    hkUint64 unk10;   // 0x10
    hkUint64 unk18;   // 0x18
    hkUint64 unk20;   // 0x20
    hkUint64 unk28;   // 0x28
    hkUint64 unk30;   // 0x30
    hkUint64 unk38;   // 0x38
    hkUint64 unk40;   // 0x40
    hkUint64 unk48;   // 0x48
    hkUint64 unk50;   // 0x50
};

// src: PC_PDB_2019 (hkbCharacterControllerModifier, 0xb0; hkbModifier at 0)
class hkbCharacterControllerModifier : public hkbModifier
{
public:
    enum InitialVelocityCoordinates
    {
        INITIAL_VELOCITY_IN_WORLD_COORDINATES = 0,
        INITIAL_VELOCITY_IN_MODEL_COORDINATES = 1
    };

    enum MotionMode
    {
        MOTION_MODE_FOLLOW_ANIMATION = 0,
        MOTION_MODE_DYNAMIC = 1
    };

    hkbCharacterControllerModifierControlData m_controlData;                     // 0x58
    hkVector4f m_initialVelocity;                                                // 0x70
    hkEnum<InitialVelocityCoordinates, hkInt8> m_initialVelocityCoordinates;     // 0x80
    hkEnum<MotionMode, hkInt8> m_motionMode;                                     // 0x81
    hkBool m_forceDownwardMomentum;                                              // 0x82
    hkBool m_applyGravity;                                                       // 0x83
    hkBool m_setInitialVelocity;                                                 // 0x84
    hkBool m_isTouchingGround;                                                   // 0x85
    hkVector4f m_gravity;                                                        // 0x90
    hkBool m_isInitialVelocityAdded;                                             // 0xa0
};

class hkbCharacterControllerModifierUtils
{
public:
    static void characterControllersModifierModify(hkbCharacterControllerModifier& mod, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141fc9ef0
void hkbCharacterControllerModifierUtils::characterControllersModifierModify(hkbCharacterControllerModifier& mod, hkbGeneratorOutput& inOut)
{
    if (inOut.m_tracks->m_masterHeader.m_numTracks > TRACK_CHARACTER_CONTROLLER_CONTROL_DATA
        && !(inOut.m_tracks->m_trackHeaders[TRACK_CHARACTER_CONTROLLER_CONTROL_DATA].m_flags & TRACK_FLAG_INVALID))
    {
        hkbCharacterControllerControlData controlData;
        controlData.m_initialVelocityAdded = 0.0f;
        controlData.m_verticalGain = mod.m_controlData.m_verticalGain;
        controlData.m_horizontalCatchUpGain = mod.m_controlData.m_horizontalCatchUpGain;
        controlData.m_maxHorizontalSeparation = mod.m_controlData.m_maxHorizontalSeparation;
        controlData.m_maxVerticalSeparation = mod.m_controlData.m_maxVerticalSeparation;
        controlData.m_motionMode = hkReal(mod.m_motionMode);
        controlData.m_initialVelocityCoordinates = hkReal(mod.m_initialVelocityCoordinates);
        controlData.m_desiredVelocity = mod.m_initialVelocity;
        controlData.m_forceDownwardMomentum = hkReal(mod.m_forceDownwardMomentum);
        controlData.m_applyGravity = hkReal(mod.m_applyGravity);

        if (mod.m_motionMode == hkbCharacterControllerModifier::MOTION_MODE_DYNAMIC && mod.m_setInitialVelocity
            && !mod.m_isInitialVelocityAdded)
        {
            mod.m_isInitialVelocityAdded = true;
            controlData.m_initialVelocityAdded = 1.0f;
        }

        hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
        hkbGeneratorOutput::Tracks::TrackHeader& header = tracks->m_trackHeaders[TRACK_CHARACTER_CONTROLLER_CONTROL_DATA];
        hkbCharacterControllerControlData* pData =
            reinterpret_cast<hkbCharacterControllerControlData*>(reinterpret_cast<char*>(tracks) + header.m_dataOffset);
        if (header.m_numData > 0)
        {
            hkMemUtil::memCpyOneAligned<sizeof(hkbCharacterControllerControlData), 16>(pData, &controlData);
            header.m_onFraction = 1.0f;
        }
    }
}
