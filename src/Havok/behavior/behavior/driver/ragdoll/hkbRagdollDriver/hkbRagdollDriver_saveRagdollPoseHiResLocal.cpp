#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

// The skeleton types this unit reads.  // src: PDB 1.10.155
class hkaSkeletonMapper;

// src: PDB 1.10.155
class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

// src: PDB 1.10.155
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;                                                   // 0x10
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;           // 0x18
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;                   // 0x28
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;    // 0x38
};

// src: PDB 1.10.155
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeleton>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;   // 0x10
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;                                               // 0x20
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;                          // 0x28
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;                                            // 0x20
    __int16 m_currentLod;                                                   // 0x28
    __int16 m_numTracksInLod;                                               // 0x2a
    hkbGeneratorOutput* m_generatorOutput;                                  // 0x30
    hkStringPtr m_name;                                                     // 0x38
    hkRefPtr<hkReferencedObject> m_ragdollDriver;                           // 0x40
    hkRefPtr<hkReferencedObject> m_ragdollInterface;                        // 0x48
    hkRefPtr<hkReferencedObject> m_characterControllerDriver;               // 0x50
    hkRefPtr<hkReferencedObject> m_footIkDriver;                            // 0x58
    hkRefPtr<hkReferencedObject> m_handIkDriver;                            // 0x60
    hkRefPtr<hkReferencedObject> m_dockingDriver;                           // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                         // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;                                    // 0x78
};

// The ragdoll interface, with the virtual functions this unit calls.  // src: PDB 1.10.155
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld();                                                     // 0x20
    virtual hkbRagdollInterface* clone();                                         // 0x28
    virtual void scaleBy( float scale );                                          // 0x30
    virtual hkReferencedObject* getRigidBodyOfBone( int boneIndex );              // 0x38
    virtual hkReferencedObject* getConstraintOfBone( int boneIndex );             // 0x40
    virtual void updateConstraints();                                             // 0x48
    virtual const hkaSkeleton* getSkeleton();                                     // 0x50
    virtual void setSkeleton( hkaSkeleton* skeleton );                            // 0x58
    virtual void getPoseWorldSpace( hkQsTransformf* poseWorldOut );               // 0x60
    virtual void setPoseWorldSpace( const hkQsTransformf* poseWorld );            // 0x68
    virtual void addToWorld( hkbPhysicsInterface* physicsInterface );             // 0x70
    virtual void removeFromWorld();                                               // 0x78
    virtual void setRigidBodyDisabled( hkReferencedObject* rigidBody, bool disabled );   // 0x80
    virtual bool isRigidBodyDisabled( hkReferencedObject* rigidBody );            // 0x88
    virtual bool isAnyRigidBodyDisabled();                                        // 0x90
    virtual bool isBoneDisabled( int boneIndex );                                 // 0x98
    virtual hkResult* addRagdollToWorld( hkResult* result, hkbPhysicsInterface* physicsInterface );   // 0xa0
    virtual void setDisabledRigidBodiesSize( hkInt16 size );                      // 0xa8
    virtual int getDisabledRigidBodySize();                                       // 0xb0
};

// src: PDB 1.10.155
struct hkbWorldFromModelModeData
{
    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    signed char m_mode;
};

class hkbRagdollController;

// src: PDB 1.10.155
class hkbRagdollDriver : public hkReferencedObject
{
protected:
    void saveRagdollPoseHiResLocal( const hkbContext& context, hkbGeneratorOutput& output );

public:
    float m_ragdollBlendOutTime;                                                  // 0x10
    hkbWorldFromModelModeData m_worldFromModelModeData;                           // 0x14
    hkBool m_autoAddRemoveRagdollToWorld;                                         // 0x1c
    hkBool m_useAsynchronousStepping;                                             // 0x1d
    hkBool m_wroteTransformToCharacter;                                           // 0x1e
    hkQsTransformf m_lastWorldFromModel;                                          // 0x20
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;                   // 0x50
    hkPointerMap<hkReferencedObject*, unsigned int, hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;   // 0x58
    hkbCharacter* m_character;                                                    // 0x68
    hkbRagdollInterface* m_ragdollInterface;                                      // 0x70
    hkQsTransformf* m_ragdollPoseWS;                                              // 0x78
    hkbRagdollController* m_ragdollPoweredController;                             // 0x80
    hkbRagdollController* m_ragdollRigidBodyController;                           // 0x88
    hkQsTransformf* m_ragdollPoseHiResLocal;                                      // 0x90
    hkQsTransformf* m_lastPoseLocal;                                              // 0x98
    int m_lastNumPoseLocal;                                                       // 0xa0
    float m_lastFrameRigidBodyOnFraction;                                         // 0xa4
    float m_lastFramePoweredOnFraction;                                           // 0xa8
    float m_timeRigidBodyControllerActive;                                        // 0xac
    float m_ragdollBlendOutTimeElapsed;                                           // 0xb0
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;                             // 0xb4
    hkBool m_firstGenerateAfterRigidBodyControllerActive;                         // 0xb5
    hkBool m_firstGenerateAfterPoweredControllerActive;                           // 0xb6
    hkBool m_isEnabled;                                                           // 0xb7
    hkBool m_isPoweredControllerEnabled;                                          // 0xb8
    hkBool m_isRigidBodyControllerEnabled;                                        // 0xb9
    hkBool m_ragdollPoseWasUsed;                                                  // 0xba
    hkBool m_allBonesKeyframed;                                                   // 0xbb
    hkBool m_lastDriveHadPoweredRagdoll;                                          // 0xbc
};

// The track block of the generator output, which the shared header only forward-declares.  // src: PDB 1.10.155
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
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        signed char m_flags;
        signed char m_type;
    };

    MasterHeader m_masterHeader;
    Header m_trackHeaders[1];
};

// src: PDB 1.10.155
class hkaSkeletonUtils
{
public:
    static void transformLocalPoseToModelPose( int numTransforms, const hkInt16* parentIndices,
                                               const hkQsTransformf* __restrict poseLocal, hkQsTransformf* __restrict poseModelOut );
    static void transformModelPoseToLocalPose( int numTransforms, const hkInt16* parentIndices,
                                               const hkQsTransformf* __restrict poseModel, hkQsTransformf* __restrict poseLocalOut );
    static void transformWorldPoseToModelPose( int numTransforms, const hkQsTransformf& worldFromModel,
                                               const hkQsTransformf* __restrict poseWorld, hkQsTransformf* __restrict poseModelOut );
    static void transformWorldPoseToLocalPose( int numTransforms, const hkInt16* parentIndices,
                                               const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseWorld,
                                               hkQsTransformf* __restrict poseLocalOut );
};

// src: PDB 1.10.155
class hkbLodUtils
{
public:
    static void mapRagdollPoseUsingPartialLocalPose( const hkQsTransformf* poseModel, const hkbGeneratorOutput& output,
                                                     const hkaSkeletonMapper* mapper, hkQsTransformf* poseModelOut );
};

// A stack buffer that frees itself at the end of its scope.  // src: PC_PDB_2019 0x141701f80
template <typename T>
class hkLocalBuffer
{
public:
    hkLocalBuffer( int n, const char* what = nullptr ) : m_n( n ) { m_p = hkAllocateStack<T>( n, what ); }
    ~hkLocalBuffer() { hkDeallocateStack<T>( m_p, m_n ); }
    T& operator[]( int i ) const { return m_p[i]; }
    T* begin() const { return m_p; }

private:
    T* m_p;
    int m_n;
};

// Keeps the ragdoll pose in the ragdoll's bone space for a later frame, mapping the generators'
// world space pose through the ragdoll skeleton.
// src: PC_PDB_2019 0x141700650
void hkbRagdollDriver::saveRagdollPoseHiResLocal( const hkbContext& context, hkbGeneratorOutput& output )
{
	if ( m_ragdollPoseHiResLocal == nullptr && m_ragdollPoseWS != nullptr )
	{
		const hkaSkeleton* animationSkeleton = m_character->m_setup->m_animationSkeleton;
		const int numAnimationBones = animationSkeleton->m_bones.getSize();
		const int numPoseLocal = static_cast<hkInt16>( m_ragdollInterface->getSkeleton()->m_bones.getSize() );

		m_ragdollPoseHiResLocal = hkAllocate<hkQsTransformf>( numAnimationBones, 0 );

		hkLocalBuffer<hkQsTransformf> poseModel( numPoseLocal );

		if ( m_ragdollInterface != nullptr &&
			 m_ragdollInterface->isAnyRigidBodyDisabled() &&
			 m_ragdollInterface->getSkeleton() != nullptr &&
			 m_ragdollInterface->getSkeleton()->m_referencePose.getSize() >= numPoseLocal )
		{
			hkLocalBuffer<hkQsTransformf> poseLocal( numPoseLocal );
			m_ragdollPoseWasUsed = true;

			const hkQsTransformf* poseWS = m_ragdollPoseWS;
			const GeneratorTracks* tracks = reinterpret_cast<const GeneratorTracks*>( output.m_tracks );
			const hkQsTransformf* poseWorld = reinterpret_cast<const hkQsTransformf*>(
				reinterpret_cast<const char*>( tracks ) + tracks->m_trackHeaders[0].m_dataOffset );

			hkaSkeletonUtils::transformWorldPoseToLocalPose( numPoseLocal,
				m_ragdollInterface->getSkeleton()->m_parentIndices.begin(), *poseWorld, poseWS, poseLocal.begin() );

			int numDisabled = m_ragdollInterface->getDisabledRigidBodySize();
			if ( numPoseLocal < numDisabled )
				numDisabled = numPoseLocal;

			for ( int bone = 0; bone < numDisabled; ++bone )
			{
				if ( m_ragdollInterface->isBoneDisabled( bone ) )
					poseLocal[bone] = m_ragdollInterface->getSkeleton()->m_referencePose[bone];
			}

			hkaSkeletonUtils::transformLocalPoseToModelPose( numPoseLocal,
				m_ragdollInterface->getSkeleton()->m_parentIndices.begin(), poseLocal.begin(), poseModel.begin() );

		}
		else
		{
			const GeneratorTracks* tracks = reinterpret_cast<const GeneratorTracks*>( output.m_tracks );
			const hkQsTransformf* poseWorld = reinterpret_cast<const hkQsTransformf*>(
				reinterpret_cast<const char*>( tracks ) + tracks->m_trackHeaders[0].m_dataOffset );

			hkaSkeletonUtils::transformWorldPoseToModelPose( numPoseLocal, *poseWorld, m_ragdollPoseWS, poseModel.begin() );
		}

		hkLocalBuffer<hkQsTransformf> mappedPose( numAnimationBones );

		hkbLodUtils::mapRagdollPoseUsingPartialLocalPose( poseModel.begin(), output,
			context.m_character->m_setup->m_ragdollToAnimationSkeletonMapper, mappedPose.begin() );

		const GeneratorTracks* tracks = reinterpret_cast<const GeneratorTracks*>( output.m_tracks );
		int numData = 0;
		if ( tracks->m_masterHeader.m_numTracks > 2 && ( tracks->m_trackHeaders[2].m_flags & 0x10 ) == 0 )
			numData = tracks->m_trackHeaders[2].m_numData;

		hkaSkeletonUtils::transformModelPoseToLocalPose( numData, animationSkeleton->m_parentIndices.begin(),
			mappedPose.begin(), m_ragdollPoseHiResLocal );

	}
}
