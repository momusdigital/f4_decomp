#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkLocalFrame.h"

class hkaSkeleton;

// Layout of hkbGeneratorOutput::Tracks, which the shared header only forward-declares.
// src: PDB 1.10.155
struct GeneratorTracks
{
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
    };

    struct Header
    {
        __int16 m_capacity;
        __int16 m_numData;
        __int16 m_dataOffset;
        __int16 m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags;   // hkFlags<enum hkbGeneratorOutput::TrackFlags, signed char>
        signed char m_type;    // hkEnum<enum hkbGeneratorOutput::TrackTypes, signed char>
    };

    MasterHeader m_masterHeader;
    Header m_trackHeaders[1];
};

// src: PDB 1.10.155
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeleton>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    __int16 m_currentLod;
    __int16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkReferencedObject> m_ragdollDriver;
    hkRefPtr<hkReferencedObject> m_ragdollInterface;
    hkRefPtr<hkReferencedObject> m_characterControllerDriver;
    hkRefPtr<hkReferencedObject> m_footIkDriver;
    hkRefPtr<hkReferencedObject> m_handIkDriver;
    hkRefPtr<hkReferencedObject> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};

// src: PDB 1.10.155
class hkbHandle : public hkReferencedObject
{
public:
    const hkLocalFrame* m_frame;
    hkRefPtr<hkReferencedObject> m_rigidBody;
    hkbCharacter* m_character;
    __int16 m_animationBoneIndex;
};

// The modifier itself and its layout.  // src: PDB 1.10.155
class hkbSenseHandleModifier
{
public:
    enum SensingMode
    {
        SENSE_IN_NEARBY_RIGID_BODIES = 0,
        SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER = 1,
        SENSE_IN_OTHER_CHARACTER_RIGID_BODIES = 2,
        SENSE_IN_THIS_CHARACTER_RIGID_BODIES = 3,
        SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES = 4,
        SENSE_IN_GIVEN_RIGID_BODY = 5,
        SENSE_IN_OTHER_CHARACTER_SKELETON = 6,
        SENSE_IN_THIS_CHARACTER_SKELETON = 7,
        SENSE_IN_GIVEN_CHARACTER_SKELETON = 8,
        SENSE_IN_GIVEN_LOCAL_FRAME_GROUP = 9,
    };

    virtual void modify( const hkbContext& context, hkbGeneratorOutput& inOut );   // vtable +0xb8

    char m_base[0x50];                       // the hkbModifier base subobject
    hkbHandle m_handle;                      // 0x58
    hkVector4f m_sensorLocalOffset;          // 0x90
    hkArray<void*, hkContainerHeapAllocator> m_ranges;   // 0xa0
    hkRefPtr<hkbHandle> m_handleOut;         // 0xb0
    hkRefPtr<hkbHandle> m_handleIn;          // 0xb8
    hkStringPtr m_localFrameName;            // 0xc0
    hkStringPtr m_sensorLocalFrameName;      // 0xc8
    float m_minDistance;                     // 0xd0
    float m_maxDistance;                     // 0xd4
    float m_distanceOut;                     // 0xd8
    unsigned int m_collisionFilterInfo;      // 0xdc
    __int16 m_sensorRagdollBoneIndex;        // 0xe0
    __int16 m_sensorAnimationBoneIndex;      // 0xe2
    hkEnum<SensingMode, signed char> m_sensingMode;      // 0xe4
    hkBool m_extrapolateSensorPosition;      // 0xe5
    hkBool m_keepFirstSensedHandle;          // 0xe6
    hkBool m_foundHandleOut;                 // 0xe7
    float m_timeSinceLastModify;             // 0xe8
    int m_rangeIndexForEventToSendNextUpdate;   // 0xec
};

bool hkbGeneratorOutputUtils_isBoneWithinRange( hkbGeneratorOutput& inOut, const hkaSkeleton* skeleton, __int16 boneIndex, bool isRagdoll );   // hkbGeneratorOutputUtils::isBoneWithinRange
void hkbSenseHandleModifier_computeSensorPosWS( hkbSenseHandleModifier* self, const hkbContext& context, const hkbGeneratorOutput& inOut, hkVector4f& sensorPosWS );   // hkbSenseHandleModifier::computeSensorPosWS
void hkbSenseHandleModifier_computeMinAndMaxDistance( hkbSenseHandleModifier* self, float& minDistance, float& maxDistance );   // hkbSenseHandleModifier::computeMinAndMaxDistance
void hkbSenseHandleModifier_senseInRigidBodies( hkbSenseHandleModifier* self, const hkVector4f& sensorPosWS, float minDistance, float maxDistance, const hkbContext& context );   // hkbSenseHandleModifier::senseInRigidBodies
void hkbSenseHandleModifier_senseInSkeletons( hkbSenseHandleModifier* self, const hkVector4f& sensorPosWS, float minDistance, float maxDistance, const hkbContext& context );   // hkbSenseHandleModifier::senseInSkeletons
void hkbSenseHandleModifier_senseInGroup( hkbSenseHandleModifier* self, const hkVector4f& sensorPosWS, float minDistance, float maxDistance, const hkbContext& context );   // hkbSenseHandleModifier::senseInGroup
void hkbSenseHandleModifier_setOutputProperties( hkbSenseHandleModifier* self );   // hkbSenseHandleModifier::setOutputProperties

// Senses a handle at the sensor position of this modifier and writes it to the output
// tracks, unless the handle found on an earlier frame is kept.
// src: PC_PDB_2019 0x141ef3b20
void hkbSenseHandleModifier::modify( const hkbContext& context, hkbGeneratorOutput& inOut )
{
	// Sense again only when the handle from an earlier frame is not kept and the caller
	// still wants the tracks this modifier writes.
	if ( !( ( ( m_handle.m_rigidBody || m_handle.m_character ) && m_keepFirstSensedHandle ) ||
			reinterpret_cast<const GeneratorTracks*>( inOut.m_tracks )->m_masterHeader.m_numTracks <= 2 ||
			( reinterpret_cast<const GeneratorTracks*>( inOut.m_tracks )[1].m_trackHeaders[0].m_flags & 0x10 ) ) )
	{
		hkbHandle& handle = m_handle;
		handle.m_frame = 0;
		handle.m_rigidBody = 0;
		handle.m_character = 0;
		handle.m_animationBoneIndex = -1;

		const hkaSkeleton* animationSkeleton = context.m_character->m_setup->m_animationSkeleton;
		const __int16 sensorAnimationBoneIndex = m_sensorAnimationBoneIndex;
		if ( sensorAnimationBoneIndex >= 0 &&
			 !hkbGeneratorOutputUtils_isBoneWithinRange( inOut, animationSkeleton, sensorAnimationBoneIndex, false ) )
		{
			m_foundHandleOut = false;
			m_timeSinceLastModify = 0.0f;
			return;
		}

		hkVector4f sensorPosWS;
		float minDistance;
		float maxDistance;

		hkbSenseHandleModifier_computeSensorPosWS( this, context, inOut, sensorPosWS );
		hkbSenseHandleModifier_computeMinAndMaxDistance( this, minDistance, maxDistance );

		if ( m_sensingMode == SENSE_IN_GIVEN_LOCAL_FRAME_GROUP )
		{
			hkbSenseHandleModifier_senseInGroup( this, sensorPosWS, minDistance, maxDistance, context );
		}
		else if ( m_sensingMode >= SENSE_IN_OTHER_CHARACTER_SKELETON )
		{
			hkbSenseHandleModifier_senseInSkeletons( this, sensorPosWS, minDistance, maxDistance, context );
		}
		else
		{
			hkbSenseHandleModifier_senseInRigidBodies( this, sensorPosWS, minDistance, maxDistance, context );
		}
	}

	hkbSenseHandleModifier_setOutputProperties( this );
	m_timeSinceLastModify = 0.0f;
}
