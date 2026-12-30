// The game's Havok build has no math constructors, and its hkSimdFloat32 compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"
#include "types/Match.h"


// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaBone.h
class hkaBone
{
public:
	hkaBone() : m_lockTranslation( false ) {}
	hkaBone( const hkaBone& other ) { *this = other; }
	hkaBone& operator=( const hkaBone& other )
	{
		if ( this == &other )
		{
			return *this;
		}
		m_name = other.m_name;
		m_lockTranslation = other.m_lockTranslation;
		return *this;
	}
	hkaBone( hkFinishLoadedObjectFlag f ) : m_name( f ) {}

	hkStringPtr m_name;
	hkBool m_lockTranslation;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone
	{
		hkRefPtr<hkLocalFrame> m_localFrame;
		hkInt16 m_boneIndex;
	};

	struct Partition
	{
		Partition() : m_name( 0 ), m_startBoneIndex( -1 ), m_numBones( -1 ) {}
		Partition( hkInt16 startIndex, hkInt16 numBones ) : m_name( 0 ), m_startBoneIndex( startIndex ), m_numBones( numBones ) {}
		Partition( hkFinishLoadedObjectFlag f ) : m_name( f ) {}
		Partition( const Partition& partition ) : m_name( partition.m_name ), m_startBoneIndex( partition.m_startBoneIndex ), m_numBones( partition.m_numBones ) {}

		hkBool32 isBonePresentWithinPartition( hkInt16 boneIndex ) const;

		hkStringPtr m_name;
		hkInt16 m_startBoneIndex;
		hkInt16 m_numBones;
	};

	hkInt16 getPartitionIndexForBone( hkInt16 boneIndex ) const;

	hkStringPtr m_name;
	hkArray<hkInt16> m_parentIndices;
	hkArray<hkaBone> m_bones;
	hkArray<hkQsTransform> m_referencePose;
	hkArray<hkReal> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<LocalFrameOnBone> m_localFrames;
	hkArray<Partition> m_partitions;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaSkeleton.inl
inline hkBool32 hkaSkeleton::Partition::isBonePresentWithinPartition( hkInt16 boneIndex ) const
{
	return hkMath::intInRange( boneIndex, m_startBoneIndex, m_startBoneIndex + m_numBones );
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaSkeleton.inl
inline hkInt16 hkaSkeleton::getPartitionIndexForBone( hkInt16 boneIndex ) const
{
	const int numPartitions = m_partitions.getSize();

	for ( hkInt16 i = 0; i < numPartitions; ++i )
	{
		if ( m_partitions[i].isBonePresentWithinPartition( boneIndex ) )
		{
			return i;
		}
	}

	return -1;
}

// src: Havok 2014.1.0 SDK, Animation/Animation/Mapper/hkaSkeletonMapperData.h
class hkaSkeletonMapperData
{
public:
	enum MappingType
	{
		HK_RAGDOLL_MAPPING = 0,
		HK_RETARGETING_MAPPING = 1
	};

	struct SimpleMapping
	{
		hkBool::CompileTimeTrueType operator==( const hkTrait::TypeIsPod& ) const;

		SimpleMapping()
		{
			m_boneA = 0;
			m_boneB = 0;
			m_aFromBTransform.setIdentity();
		}

		hkInt16 m_boneA;
		hkInt16 m_boneB;
		hkQsTransform m_aFromBTransform;
	};

	struct ChainMapping
	{
		hkBool::CompileTimeTrueType operator==( const hkTrait::TypeIsPod& ) const;

		ChainMapping()
		{
			m_startBoneA = 0;
			m_endBoneA = 0;
			m_startBoneB = 0;
			m_endBoneB = 0;
			m_startAFromBTransform.setIdentity();
			m_endAFromBTransform.setIdentity();
		}

		hkInt16 m_startBoneA;
		hkInt16 m_endBoneA;
		hkInt16 m_startBoneB;
		hkInt16 m_endBoneB;
		hkQsTransform m_startAFromBTransform;
		hkQsTransform m_endAFromBTransform;
	};

	struct PartitionMappingRange
	{
		hkBool::CompileTimeTrueType operator==( const hkTrait::TypeIsPod& ) const;

		int m_startMappingIndex;
		int m_numMappings;
	};

	hkRefPtr<const hkaSkeleton> m_skeletonA;
	hkRefPtr<const hkaSkeleton> m_skeletonB;
	hkArray<hkInt16> m_partitionMap;
	hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
	hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
	hkArray<SimpleMapping> m_simpleMappings;
	hkArray<ChainMapping> m_chainMappings;
	hkArray<hkInt16> m_unmappedBones;
	hkQsTransform m_extractedMotionMapping;
	hkBool m_keepUnmappedLocal;
	hkEnum<MappingType, hkInt32> m_mappingType;
};

typedef int ( __cdecl* hkStringCompareFunc )( const char*, const char* );

// src: Havok 2014.1.0 SDK, Animation/Animation/Rig/hkaSkeletonUtils.h
class hkaSkeletonUtils
{
public:
	// The decorated name of this function has __restrict on both poses.
	static void __cdecl transformLocalPoseToModelPose( int numTransforms, const hkInt16* parentIndices,
			const hkQsTransform* __restrict poseLocal, hkQsTransform* __restrict poseModelOut );
	static hkInt16 __cdecl findBoneWithName( const hkaSkeleton& skeleton, const char* name, hkStringCompareFunc compare );
	static hkBool __cdecl getBoneChain( const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone, hkArray<hkInt16>& bonesOut );
	static hkBool __cdecl getBoneChainWithinPartition( const hkaSkeleton& skeleton, hkInt16 startBone, hkInt16 endBone, hkArray<hkInt16>& bonesOut );
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Mapper/hkaSkeletonMapperUtils.h
class hkaSkeletonMapperUtils
{
public:
	struct UserChain
	{
		const char* m_start;
		const char* m_end;
	};

	struct UserMapping
	{
		const char* m_boneIn;
		const char* m_boneOut;
	};

	class ExtractedMotionParams
	{
	public:
		enum ExtractedMotionMode
		{
			HK_USE_BOUNDING_BOX_DIAGONAL = 0,
			HK_USE_BONE_LENGTHS = 1,
			HK_USE_FACTORS_DIRECTLY = 2
		};

		void __cdecl computeExtractedMotionTransforms( hkaSkeletonMapperData::MappingType type, const hkQsTransform* poseAMS, hkInt32 numBonesA,
				const hkQsTransform* poseBMS, hkInt32 numBonesB, hkQsTransform& aMotionOut, hkQsTransform& bMotionOut );

		hkEnum<ExtractedMotionMode, hkInt32> m_mode;
		hkInt32 m_extractedMotionBoneA;
		hkInt32 m_extractedMotionBoneB;
		hkReal m_extractedMotionFactorA;
		hkReal m_extractedMotionFactorB;
	};

	struct Params
	{
		Params( const Params& other ) :
			m_skeletonA( other.m_skeletonA ),
			m_skeletonB( other.m_skeletonB ),
			m_compareNames( other.m_compareNames ),
			m_positionMatchTolerance( other.m_positionMatchTolerance ),
			m_rotationMatchTolerance( other.m_rotationMatchTolerance ),
			m_autodetectPartitionMap( other.m_autodetectPartitionMap ),
			m_autodetectSimple( other.m_autodetectSimple ),
			m_autodetectChains( other.m_autodetectChains ),
			m_mappingType( other.m_mappingType ),
			m_motionParams( other.m_motionParams )
		{
			m_userPartitionMappingsAtoB = other.m_userPartitionMappingsAtoB;
			m_userChains = other.m_userChains;
			m_userMappingsAtoB = other.m_userMappingsAtoB;
			m_userMappingsBtoA = other.m_userMappingsBtoA;
		}

		const hkaSkeleton* m_skeletonA;
		const hkaSkeleton* m_skeletonB;
		hkStringCompareFunc m_compareNames;
		hkReal m_positionMatchTolerance;
		hkReal m_rotationMatchTolerance;
		hkArray<UserMapping> m_userPartitionMappingsAtoB;
		hkArray<UserChain> m_userChains;
		hkArray<UserMapping> m_userMappingsAtoB;
		hkArray<UserMapping> m_userMappingsBtoA;
		hkBool m_autodetectPartitionMap;
		hkBool m_autodetectSimple;
		hkBool m_autodetectChains;
		hkEnum<hkaSkeletonMapperData::MappingType, hkInt32> m_mappingType;
		ExtractedMotionParams m_motionParams;
	};

	static bool __cdecl createPartitionMapping( const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA );
	static void __cdecl createMapping( const Params& originalParams, hkaSkeletonMapperData& originalAToB, hkaSkeletonMapperData& originalBToA );

private:
	static void __cdecl computeMappingTransform( hkaSkeletonMapperData::MappingType type, const hkQsTransform* poseA, hkInt16 boneA,
			const hkQsTransform* poseB, hkInt16 boneB, hkQsTransform& mapOut, hkReal tolerance = 1.0e-5f, hkReal defaultScale = 1.0f );
	static void __cdecl computeChainMapping( hkaSkeletonMapperData::MappingType type, const hkaSkeleton* skeletonA, const hkQsTransform* poseA,
			hkInt16 startA, hkInt16 endA, const hkaSkeleton* skeletonB, const hkQsTransform* poseB, hkInt16 startB, hkInt16 endB,
			hkaSkeletonMapperData::ChainMapping& mapAFromBOut );
	static bool __cdecl checkRotation( const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA,
			hkInt16 boneB, const hkQsTransform& aToBTransform, const hkQsTransform& bToATransform );
	static void __cdecl addUserMappings( const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB,
			const hkQsTransform* poseA, const hkQsTransform* poseB, const hkArray<UserMapping>& userMappingsAtoB,
			hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA );
};


extern "C" hkError* hkSingleton_hkError_s_instance;   // hkSingleton<hkError>::s_instance
// The library's hkSingleton<hkError>::getInstance, over the game's instance pointer.
inline hkError& __cdecl errorHandler() { return *hkSingleton_hkError_s_instance; }

// src: PDB 1.10.155 0x1419aaa40 (hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_insertAt)
void hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils( hkArrayBase<hkaSkeletonMapperData::ChainMapping>& array, hkMemoryAllocator& alloc, int i, const hkaSkeletonMapperData::ChainMapping& t )
{
	array._insertAt( alloc, i, &t, 1 );
}

// src: PDB 1.10.155 0x1419aaa80 (hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt)
void hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt( hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& array, hkMemoryAllocator& alloc, int i, const hkaSkeletonMapperData::SimpleMapping& t )
{
	array._insertAt( alloc, i, &t, 1 );
}

template <> inline void hkArray<hkaSkeletonMapperData::ChainMapping>::insertAt( int i, const hkaSkeletonMapperData::ChainMapping& e ) { hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils( *this, AllocatorType().get( this ), i, e ); }
template <> inline void hkArray<hkaSkeletonMapperData::SimpleMapping>::insertAt( int i, const hkaSkeletonMapperData::SimpleMapping& e ) { hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt( *this, AllocatorType().get( this ), i, e ); }

int hkError_messageWarning( int id, const char* description, const char* file, int line );   // hkError::messageWarning

// src: Havok 2014.1.0 SDK, Common/Base/System/Error/hkError.h
// Q14: the id, the file and the line held in locals, kept for the bytes (the PDB lists no such locals); with the three
// values written in the call 717 bytes differ (same size).
#define MAPPER_WARNING( ID, LINE, TEXT ) do { const int id = ID; const char* file = "Mapper\\hkaSkeletonMapperUtils.cpp"; const int line = LINE; char assertBuf[512]; hkErrStream ostr( assertBuf, sizeof( assertBuf ) ); ostr << TEXT; hkError_messageWarning( id, assertBuf, file, line ); } while ( 0 )
#define MAPPER_REPORT( LINE, TEXT ) do { char reportBuf[512]; hkErrStream ostr( reportBuf, sizeof( reportBuf ) ); ostr << TEXT; hkError::messageReport( -1, reportBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", LINE ); } while ( 0 )

int updatePartitionMappingRangesAndGetIndexInternal( int partitionIndexA, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& partitionMappingRanges, hkaSkeletonMapperData& aToB, const int numMappings );   // _updatePartitionMappingRangesAndGetIndexInternal

// src: PDB 1.10.155 0x1419a98c0 (_updatePartitionMappingRangesAndGetIndex)
static int updatePartitionMappingRangesAndGetIndex( hkInt16 boneA, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& partitionMappingRanges, hkaSkeletonMapperData& aToB, const int numMappings )
{
	int partitionIndex = aToB.m_skeletonA->getPartitionIndexForBone( boneA );

	if ( aToB.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING || partitionIndex == -1 )
	{
		return numMappings;
	}
	else
	{
		return updatePartitionMappingRangesAndGetIndexInternal( partitionIndex, partitionMappingRanges, aToB, numMappings );
	}
}

// src: PDB 1.10.155 0x1419a9ae0 (_getBoneRange)
static void getBoneRange( int partitionIndex, const hkaSkeleton& skeleton, hkaSkeletonMapperData::MappingType mappingType, int& startBoneIndex, int& numBones )
{
	if ( mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING || skeleton.m_partitions.getSize() == 0 )
	{
		startBoneIndex = 0;
		numBones = skeleton.m_bones.getSize();
	}
	else
	{
		startBoneIndex = skeleton.m_partitions[partitionIndex].m_startBoneIndex;
		numBones = startBoneIndex + skeleton.m_partitions[partitionIndex].m_numBones;
	}
}

// src: PDB 1.10.155 0x1419a9b30 (_isBoneWithinRange)
static bool isBoneWithinRange( int partitionIndex, const hkaSkeleton& skeleton, hkaSkeletonMapperData::MappingType mappingType, hkInt16 boneIndex )
{
	if ( mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING || skeleton.m_partitions.getSize() == 0 )
	{
		return true;
	}
	else
	{
		return skeleton.m_partitions[partitionIndex].isBonePresentWithinPartition( boneIndex ) ? true : false;
	}
}

int _isBoneMapValid( hkInt16 boneA, hkInt16 boneB, const hkaSkeleton& skeletonA, const hkaSkeleton& skeletonB, const hkArray<hkInt16>& aToBPartitionMap, const hkaSkeletonMapperUtils::Params& params );
void invalidBoneMapWarning( int result, const hkaSkeletonMapperUtils::UserMapping& mapping );   // _invalidBoneMapWarning

// src: PC_PDB_2019 0x1419a52c0
void __cdecl hkaSkeletonMapperUtils::createMapping( const Params& originalParams, hkaSkeletonMapperData& originalAToB, hkaSkeletonMapperData& originalBToA )
{
	errorHandler().sectionBegin( 0x54e4323e, "hkaSkeletonMapperUtils::createMapping" );

	if ( !createPartitionMapping( originalParams, originalAToB, originalBToA ) )
	{
		originalAToB.m_partitionMap.clear();
		originalBToA.m_partitionMap.clear();

		MAPPER_WARNING( 0xa782abba, 316, "All the partitions from the two skeletons do not match, so will have to abort." );
		errorHandler().sectionEnd();
		return;
	}

	// A ragdoll mapping always goes from the smaller skeleton to the larger one.
	bool swapped = false;
	Params params( originalParams );

	if ( params.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING && originalParams.m_skeletonA->m_bones.getSize() > originalParams.m_skeletonB->m_bones.getSize() )
	{
		params.m_skeletonA = originalParams.m_skeletonB;
		params.m_skeletonB = originalParams.m_skeletonA;

		params.m_userMappingsAtoB = originalParams.m_userMappingsBtoA;
		params.m_userMappingsBtoA = originalParams.m_userMappingsAtoB;

		swapped = true;
	}

	hkaSkeletonMapperData& forward = swapped ? originalBToA : originalAToB;
	hkaSkeletonMapperData& backward = swapped ? originalAToB : originalBToA;

	const int boneCountA = params.m_skeletonA->m_bones.getSize();
	const int boneCountB = params.m_skeletonB->m_bones.getSize();

	hkArray<hkQsTransform> modelSpaceA( boneCountA );
	hkaSkeletonUtils::transformLocalPoseToModelPose( boneCountA, params.m_skeletonA->m_parentIndices.begin(), params.m_skeletonA->m_referencePose.begin(), modelSpaceA.begin() );

	hkArray<hkQsTransform> modelSpaceB( boneCountB );
	hkaSkeletonUtils::transformLocalPoseToModelPose( boneCountB, params.m_skeletonB->m_parentIndices.begin(), params.m_skeletonB->m_referencePose.begin(), modelSpaceB.begin() );

	const hkQsTransform* referenceA = ( params.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING ) ? modelSpaceA.begin() : params.m_skeletonA->m_referencePose.begin();
	const hkQsTransform* referenceB = ( params.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING ) ? modelSpaceB.begin() : params.m_skeletonB->m_referencePose.begin();

	const int NOT_MAPPED = -1;
	const int INSIDE_CHAIN = -2;

	hkArray<hkInt16> map_AtoB( boneCountA, NOT_MAPPED );
	hkArray<hkInt16> map_BtoA( boneCountB, NOT_MAPPED );

	forward.m_mappingType = params.m_mappingType;
	backward.m_mappingType = params.m_mappingType;

	forward.m_skeletonA = params.m_skeletonA;
	forward.m_skeletonB = params.m_skeletonB;

	backward.m_skeletonA = params.m_skeletonB;
	backward.m_skeletonB = params.m_skeletonA;

	addUserMappings( params, params.m_skeletonA, params.m_skeletonB, referenceA, referenceB, params.m_userMappingsAtoB, forward, map_BtoA );
	addUserMappings( params, params.m_skeletonB, params.m_skeletonA, referenceB, referenceA, params.m_userMappingsBtoA, backward, map_AtoB );

	if ( params.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING )
	{
		const int userChainCount = params.m_userChains.getSize();
		for ( int idx = 0; idx < userChainCount; idx++ )
		{
			const UserChain& names = params.m_userChains[idx];

			hkInt16 firstA = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonA, names.m_start, params.m_compareNames );
			hkInt16 lastA = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonA, names.m_end, params.m_compareNames );

			hkInt16 firstB = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonB, names.m_start, params.m_compareNames );
			hkInt16 lastB = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonB, names.m_end, params.m_compareNames );

			if ( firstA < 0 && firstB < 0 )
			{
				MAPPER_WARNING( 0x38521c64, 413, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << "). Start bone not found in either skeleton." );
				continue;
			}

			if ( lastA < 0 && lastB < 0 )
			{
				MAPPER_WARNING( 0x38521c64, 419, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << "). End bone not found in either skeleton." );
				continue;
			}

			// An end that only one skeleton has is taken from the other skeleton's mapping.
			if ( firstA < 0 ) firstA = map_BtoA[firstB];
			if ( lastA < 0 ) lastA = map_BtoA[lastB];
			if ( firstB < 0 ) firstB = map_AtoB[firstA];
			if ( lastB < 0 ) lastB = map_AtoB[lastA];

			hkArray<hkInt16> chainA;
			hkArray<hkInt16> chainB;
			hkBool chainAok = hkaSkeletonUtils::getBoneChain( *params.m_skeletonA, firstA, lastA, chainA );
			hkBool chainBok = hkaSkeletonUtils::getBoneChain( *params.m_skeletonB, firstB, lastB, chainB );

			if ( !chainAok || !chainBok )
			{
				MAPPER_WARNING( 0xabba1c63, 438, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << ")" );
				continue;
			}

			const int lengthA = chainA.getSize();
			const int lengthB = chainB.getSize();

			if ( lengthA < 2 || lengthB < 2 )
			{
				MAPPER_WARNING( 0xabba1c64, 448, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << ")" );
				continue;
			}

			// The bones between the two ends must still be free.
			{
				// Q14: the mark of a free bone in a plain local, kept for the bytes (the PDB lists no such local); with NOT_MAPPED
				// itself in the check below 1827 bytes differ (same size).
				int freeBone = NOT_MAPPED;
				bool freeA = true;
				for ( int idxA = 1; idxA < lengthA - 1; idxA++ )
				{
					if ( map_AtoB[chainA[idxA]] != freeBone )
					{
						MAPPER_WARNING( 0xabba1c65, 460, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << ")" << " (" << params.m_skeletonA->m_bones[chainA[idxA]].m_name << " already matched)" );
						freeA = false;
					}
				}

				bool freeB = true;
				for ( int idxB = 1; idxB < lengthB - 1; idxB++ )
				{
					if ( map_BtoA[chainB[idxB]] != NOT_MAPPED )
					{
						MAPPER_WARNING( 0xabba1c66, 471, "Couldn't make a chain (" << names.m_start << " - " << names.m_end << ")" << " (" << params.m_skeletonB->m_bones[chainB[idxB]].m_name << " already matched)" );
						freeB = false;
					}
				}

				if ( !freeA || !freeB )
				{
					continue;
				}
			}

			{
				MAPPER_REPORT( 487, "Creating chain " << params.m_skeletonA->m_bones[firstA].m_name << " - " << params.m_skeletonA->m_bones[lastA].m_name );

				const hkQsTransform& firstPoseA = modelSpaceA[firstA];
				const hkQsTransform& firstPoseB = modelSpaceB[firstB];
				const hkQsTransform& lastPoseA = modelSpaceA[lastA];
				const hkQsTransform& lastPoseB = modelSpaceB[lastB];

				{
					hkaSkeletonMapperData::ChainMapping chainMappingAtoB;
					chainMappingAtoB.m_startBoneA = firstA;
					chainMappingAtoB.m_endBoneA = lastA;
					chainMappingAtoB.m_startBoneB = firstB;
					chainMappingAtoB.m_endBoneB = lastB;
					chainMappingAtoB.m_endAFromBTransform.setMulInverseMul( lastPoseA, lastPoseB );
					chainMappingAtoB.m_startAFromBTransform.setMulInverseMul( firstPoseA, firstPoseB );

					forward.m_chainMappings.pushBack( chainMappingAtoB );
				}

				{
					hkaSkeletonMapperData::ChainMapping chainMappingBtoA;
					chainMappingBtoA.m_startBoneA = firstB;
					chainMappingBtoA.m_endBoneA = lastB;
					chainMappingBtoA.m_startBoneB = firstA;
					chainMappingBtoA.m_endBoneB = lastA;
					chainMappingBtoA.m_endAFromBTransform.setMulInverseMul( lastPoseB, lastPoseA );
					chainMappingBtoA.m_startAFromBTransform.setMulInverseMul( firstPoseB, firstPoseA );

					backward.m_chainMappings.pushBack( chainMappingBtoA );
				}

				for ( int idxA = 1; idxA < lengthA - 1; idxA++ )
				{
					map_AtoB[chainA[idxA]] = INSIDE_CHAIN;
				}
				for ( int idxB = 1; idxB < lengthB - 1; idxB++ )
				{
					map_BtoA[chainB[idxB]] = INSIDE_CHAIN;
				}
			}
		}
	}
	else
	{
		// Retargeting names the chains of A and of B separately: they alternate in the list.
		const int userChainCount = params.m_userChains.getSize();
		for ( int idx = 0; idx < userChainCount / 2; idx++ )
		{
			const UserChain& namesA = params.m_userChains[2 * idx];
			const UserChain& namesB = params.m_userChains[2 * idx + 1];

			hkInt16 firstA = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonA, namesA.m_start, params.m_compareNames );
			hkInt16 lastA = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonA, namesA.m_end, params.m_compareNames );

			hkInt16 firstB = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonB, namesB.m_start, params.m_compareNames );
			hkInt16 lastB = hkaSkeletonUtils::findBoneWithName( *params.m_skeletonB, namesB.m_end, params.m_compareNames );

			if ( firstA < 0 || lastA < 0 )
			{
				MAPPER_WARNING( 0xabbaa938, 563, "Couldn't make a chain (" << namesA.m_start << " - " << namesA.m_end << "). Start or end bone not found." );
				continue;
			}

			if ( firstB < 0 || lastB < 0 )
			{
				MAPPER_WARNING( 0xabbaa938, 569, "Couldn't make a chain (" << namesB.m_start << " - " << namesB.m_end << "). Start or end bone not found." );
				continue;
			}

			hkArray<hkInt16> chainABones;
			hkArray<hkInt16> chainBBones;
			hkBool chainAok = hkaSkeletonUtils::getBoneChainWithinPartition( *params.m_skeletonA, firstA, lastA, chainABones );
			hkBool chainBok = hkaSkeletonUtils::getBoneChainWithinPartition( *params.m_skeletonB, firstB, lastB, chainBBones );

			if ( !chainAok )
			{
				MAPPER_WARNING( 0xabba1c63, 581, "Couldn't make a chain (" << namesA.m_start << " - " << namesA.m_end << ")" );
				continue;
			}

			if ( !chainBok )
			{
				MAPPER_WARNING( 0xabba1c63, 587, "Couldn't make a chain (" << namesB.m_start << " - " << namesB.m_end << ")" );
				continue;
			}

			const int lengthA = chainABones.getSize();
			const int lengthB = chainBBones.getSize();

			if ( lengthA < 2 )
			{
				MAPPER_WARNING( 0xabba1d64, 597, "Couldn't make a chain (" << namesA.m_start << " - " << namesA.m_end << ")" );
				continue;
			}

			if ( lengthB < 2 )
			{
				MAPPER_WARNING( 0xabba1d64, 604, "Couldn't make a chain (" << namesB.m_start << " - " << namesB.m_end << ")" );
				continue;
			}

			// Bones that are already mapped only give a warning here.
			{
				for ( int idxA = 0; idxA < lengthA; idxA++ )
				{
					if ( map_AtoB[chainABones[idxA]] != NOT_MAPPED )
					{
						const hkInt16 bone = chainABones[idxA];
						const char* name = params.m_skeletonA->m_bones[bone].m_name.cString();
						MAPPER_WARNING( 0xabba1d65, 617, "Couldn't make a chain (" << namesA.m_start << " - " << namesA.m_end << ") bone " << name << " is already mapped." );
					}
				}

				for ( int idxB = 0; idxB < lengthB; idxB++ )
				{
					if ( map_BtoA[chainBBones[idxB]] != NOT_MAPPED )
					{
						const hkInt16 bone = chainBBones[idxB];
						const char* name = params.m_skeletonB->m_bones[bone].m_name.cString();
						MAPPER_WARNING( 0xabba1d66, 629, "Couldn't make a chain (" << namesB.m_start << " - " << namesB.m_end << ") bone " << name << " is already mapped." );
					}
				}
			}

			{
				MAPPER_REPORT( 641, "Creating chains: " << "( " << namesA.m_start << ", " << namesA.m_end << " )   ( " << namesB.m_start << ", " << namesB.m_end << " )" );

				hkaSkeletonMapperData::ChainMapping chainMappingAFromB;
				hkaSkeletonMapperData::ChainMapping chainMappingBFromA;

				computeChainMapping( params.m_mappingType, params.m_skeletonA, referenceA, firstA, lastA, params.m_skeletonB, referenceB, firstB, lastB, chainMappingAFromB );
				computeChainMapping( params.m_mappingType, params.m_skeletonB, referenceB, firstB, lastB, params.m_skeletonA, referenceA, firstA, lastA, chainMappingBFromA );

				int insertIndexB = updatePartitionMappingRangesAndGetIndex( firstB, backward.m_chainMappingPartitionRanges, backward, backward.m_chainMappings.getSize() );
				backward.m_chainMappings.insertAt( insertIndexB, chainMappingBFromA );

				int insertIndexA = updatePartitionMappingRangesAndGetIndex( firstA, forward.m_chainMappingPartitionRanges, forward, forward.m_chainMappings.getSize() );
				forward.m_chainMappings.insertAt( insertIndexA, chainMappingAFromB );

				for ( int idxA = 0; idxA < lengthA; idxA++ )
				{
					map_AtoB[chainABones[idxA]] = INSIDE_CHAIN;
				}
				for ( int idxB = 0; idxB < lengthB; idxB++ )
				{
					map_BtoA[chainBBones[idxB]] = INSIDE_CHAIN;
				}
			}
		}
	}

	if ( params.m_autodetectSimple )
	{
		hkArray<Match> matches;

		// Names are compared unless a ragdoll mapping asks for a match by position.
		hkStringCompareFunc compareNames;
		if ( params.m_compareNames != 0 )
		{
			compareNames = params.m_compareNames;
		}
		else
		{
			if ( params.m_mappingType == hkaSkeletonMapperData::HK_RAGDOLL_MAPPING && params.m_positionMatchTolerance > 0.0f )
			{
				compareNames = 0;
			}
			else
			{
				compareNames = hkString::strCasecmp;
			}
		}

		// Q14: the parentheses count for the bytes: without them 1315 bytes differ (same size).
		hkReal tolSqrd = ( params.m_positionMatchTolerance * params.m_positionMatchTolerance );

		const int partitionCount = params.m_skeletonA->m_partitions.getSize();
		int partitionA = 0;
		do
		{
			int startBoneIndexA = 0;
			int _numBonesA = 0;
			getBoneRange( partitionA, *params.m_skeletonA, params.m_mappingType, startBoneIndexA, _numBonesA );

			int partitionB = ( params.m_mappingType != hkaSkeletonMapperData::HK_RAGDOLL_MAPPING && partitionCount ) ? forward.m_partitionMap[partitionA] : -1;

			int startBoneIndexB = 0;
			int _numBonesB = 0;
			getBoneRange( partitionB, *params.m_skeletonB, params.m_mappingType, startBoneIndexB, _numBonesB );

			for ( int boneA = startBoneIndexA; boneA < _numBonesA; boneA++ )
			{
				if ( compareNames )
				{
					for ( int boneB = startBoneIndexB; boneB < _numBonesB; boneB++ )
					{
						const char* boneNameA = params.m_skeletonA->m_bones[boneA].m_name;
						const char* boneNameB = params.m_skeletonB->m_bones[boneB].m_name;

						if ( compareNames( boneNameA, boneNameB ) == 0 )
						{
							Match& pair = matches.expandOne();
							pair.m_indexA = boneA;
							pair.m_indexB = boneB;
						}
					}
				}
				else
				{
					const hkQsTransform& bonePoseA = modelSpaceA[boneA];

					hkSimdReal nearest = hkSimdReal::fromFloat( 100000.0f );
					int nearestBone = -1;
					for ( int boneB = startBoneIndexB; boneB < _numBonesB; boneB++ )
					{
						const hkQsTransform& bonePoseB = modelSpaceB[boneB];

						hkVector4 offset;
						offset.setSub( bonePoseA.getTranslation(), bonePoseB.getTranslation() );
						hkSimdReal distance = offset.lengthSquared<3>();
						if ( distance < nearest )
						{
							nearest = distance;
							nearestBone = boneB;
						}
					}
					if ( nearest < hkSimdReal::fromFloat( tolSqrd ) )
					{
						Match& pair = matches.expandOne();
						pair.m_indexA = boneA;
						pair.m_indexB = nearestBone;
					}
				}
			}

			partitionA++;
		}
		while ( partitionA < partitionCount );

		const int matchCount = matches.getSize();
		for ( int idx = 0; idx < matchCount; idx++ )
		{
			const hkInt16 mappedA = hkInt16( matches[idx].m_indexA );
			const hkInt16 mappedB = hkInt16( matches[idx].m_indexB );

			if ( map_AtoB[mappedA] != NOT_MAPPED || map_BtoA[mappedB] != NOT_MAPPED )
			{
				continue;
			}

			{
				hkaSkeletonMapperData::SimpleMapping simpleMappingAtoB;
				simpleMappingAtoB.m_boneA = mappedA;
				simpleMappingAtoB.m_boneB = mappedB;

				computeMappingTransform( params.m_mappingType, referenceA, mappedA, referenceB, mappedB, simpleMappingAtoB.m_aFromBTransform, params.m_positionMatchTolerance );

				int insertIndex = updatePartitionMappingRangesAndGetIndex( mappedA, forward.m_simpleMappingPartitionRanges, forward, forward.m_simpleMappings.getSize() );
				forward.m_simpleMappings.insertAt( insertIndex, simpleMappingAtoB );
			}

			{
				hkaSkeletonMapperData::SimpleMapping simpleMappingBtoA;
				simpleMappingBtoA.m_boneA = mappedB;
				simpleMappingBtoA.m_boneB = mappedA;

				computeMappingTransform( params.m_mappingType, referenceB, mappedB, referenceA, mappedA, simpleMappingBtoA.m_aFromBTransform, params.m_positionMatchTolerance );

				int insertIndex = updatePartitionMappingRangesAndGetIndex( mappedB, backward.m_simpleMappingPartitionRanges, backward, backward.m_simpleMappings.getSize() );
				backward.m_simpleMappings.insertAt( insertIndex, simpleMappingBtoA );
			}

			checkRotation( params, params.m_skeletonA, params.m_skeletonB, mappedA, mappedB, forward.m_simpleMappings.back().m_aFromBTransform, backward.m_simpleMappings.back().m_aFromBTransform );

			map_AtoB[mappedA] = mappedB;
			map_BtoA[mappedB] = mappedA;

			MAPPER_REPORT( 832, "Matching " << params.m_skeletonA->m_bones[mappedA].m_name );
		}
	}

	if ( params.m_autodetectChains )
	{
		const int partitionCount = params.m_skeletonA->m_partitions.getSize();
		int partition = 0;
		do
		{
			int startBoneIndexA = 0;
			int _numBonesA = 0;
			getBoneRange( partition, *params.m_skeletonA, params.m_mappingType, startBoneIndexA, _numBonesA );

			for ( int bone = startBoneIndexA; bone < _numBonesA; bone++ )
			{
				if ( map_AtoB[bone] < 0 )
				{
					continue;
				}

				const hkInt16 lastA = hkInt16( bone );
				const hkInt16 lastB = map_AtoB[bone];

				// Walk up past the free bones to the next mapped ancestor.
				hkInt16 firstA = params.m_skeletonA->m_parentIndices[bone];
				while ( firstA != -1 && NOT_MAPPED == map_AtoB[firstA] && isBoneWithinRange( partition, *params.m_skeletonA, params.m_mappingType, firstA ) )
				{
					firstA = params.m_skeletonA->m_parentIndices[firstA];
				}

				if ( -1 == firstA || INSIDE_CHAIN == map_AtoB[firstA] || !isBoneWithinRange( partition, *params.m_skeletonA, params.m_mappingType, firstA ) )
				{
					continue;
				}

				const hkInt16 firstB = map_AtoB[firstA];

				hkArray<hkInt16> chainA;
				hkArray<hkInt16> chainB;
				hkBool chainAok = hkaSkeletonUtils::getBoneChain( *params.m_skeletonA, firstA, lastA, chainA );
				hkBool chainBok = hkaSkeletonUtils::getBoneChain( *params.m_skeletonB, firstB, lastB, chainB );

				if ( !chainAok || !chainBok )
				{
					continue;
				}

				const int lengthA = chainA.getSize();
				const int lengthB = chainB.getSize();

				// Two bones that follow each other in both skeletons need no chain.
				if ( lengthA == 2 && lengthB == 2 )
				{
					continue;
				}

				{
					bool chainFree = true;
					for ( int idxB = 1; idxB < lengthB - 1; idxB++ )
					{
						if ( map_BtoA[chainB[idxB]] != NOT_MAPPED )
						{
							chainFree = false;
						}
					}
					if ( !chainFree ) continue;
				}

				{
					MAPPER_REPORT( 919, "Creating chain " << params.m_skeletonA->m_bones[firstA].m_name << " - " << params.m_skeletonA->m_bones[lastA].m_name );

					const hkQsTransform& firstPoseA = modelSpaceA[firstA];
					const hkQsTransform& firstPoseB = modelSpaceB[firstB];
					const hkQsTransform& lastPoseA = modelSpaceA[lastA];
					const hkQsTransform& lastPoseB = modelSpaceB[lastB];

					{
						hkaSkeletonMapperData::ChainMapping chainMappingAtoB;
						chainMappingAtoB.m_startBoneA = firstA;
						chainMappingAtoB.m_endBoneA = lastA;
						chainMappingAtoB.m_startBoneB = firstB;
						chainMappingAtoB.m_endBoneB = lastB;
						chainMappingAtoB.m_endAFromBTransform.setMulInverseMul( lastPoseA, lastPoseB );
						chainMappingAtoB.m_startAFromBTransform.setMulInverseMul( firstPoseA, firstPoseB );

						int insertIndexA = updatePartitionMappingRangesAndGetIndex( firstA, forward.m_chainMappingPartitionRanges, forward, forward.m_chainMappings.getSize() );
						forward.m_chainMappings.insertAt( insertIndexA, chainMappingAtoB );
					}

					{
						hkaSkeletonMapperData::ChainMapping chainMappingBtoA;
						chainMappingBtoA.m_startBoneA = firstB;
						chainMappingBtoA.m_endBoneA = lastB;
						chainMappingBtoA.m_startBoneB = firstA;
						chainMappingBtoA.m_endBoneB = lastA;
						chainMappingBtoA.m_endAFromBTransform.setMulInverseMul( lastPoseB, lastPoseA );
						chainMappingBtoA.m_startAFromBTransform.setMulInverseMul( firstPoseB, firstPoseA );

						int insertIndexB = updatePartitionMappingRangesAndGetIndex( firstB, backward.m_chainMappingPartitionRanges, backward, backward.m_chainMappings.getSize() );
						backward.m_chainMappings.insertAt( insertIndexB, chainMappingBtoA );
					}

					for ( int idxA = 1; idxA < lengthA - 1; idxA++ )
					{
						map_AtoB[chainA[idxA]] = INSIDE_CHAIN;
					}
					for ( int idxB = 1; idxB < lengthB - 1; idxB++ )
					{
						map_BtoA[chainB[idxB]] = INSIDE_CHAIN;
					}
				}
			}

			partition++;
		}
		while ( partition < partitionCount );
	}

	{
		for ( int idxB = 0; idxB < boneCountB; idxB++ )
		{
			if ( NOT_MAPPED == map_BtoA[idxB] )
			{
				forward.m_unmappedBones.pushBack( hkInt16( idxB ) );
			}
		}

		for ( int idxA = 0; idxA < boneCountA; idxA++ )
		{
			if ( NOT_MAPPED == map_AtoB[idxA] )
			{
				backward.m_unmappedBones.pushBack( hkInt16( idxA ) );
			}
		}

		forward.m_keepUnmappedLocal = true;
		backward.m_keepUnmappedLocal = true;
	}

	// The extracted motion belongs to the caller's order of the two skeletons.
	originalAToB.m_extractedMotionMapping.setIdentity();
	originalBToA.m_extractedMotionMapping.setIdentity();

	if ( params.m_mappingType == hkaSkeletonMapperData::HK_RETARGETING_MAPPING )
	{
		params.m_motionParams.computeExtractedMotionTransforms( params.m_mappingType, modelSpaceA.begin(), boneCountA, modelSpaceB.begin(), boneCountB, originalAToB.m_extractedMotionMapping, originalBToA.m_extractedMotionMapping );
	}

	errorHandler().sectionEnd();
}

// src: PC_PDB_2019 0x1419a9480
void __cdecl hkaSkeletonMapperUtils::addUserMappings( const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB,
		const hkQsTransform* poseA, const hkQsTransform* poseB, const hkArray<UserMapping>& userMappingsAtoB,
		hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA )
{
	const int userMappingCount = userMappingsAtoB.getSize();
	for ( int idx = 0; idx < userMappingCount; idx++ )
	{
		const UserMapping& userMapping = userMappingsAtoB[idx];

		const hkInt16 fromBone = hkaSkeletonUtils::findBoneWithName( *skeletonA, userMapping.m_boneIn, params.m_compareNames );
		const hkInt16 toBone = hkaSkeletonUtils::findBoneWithName( *skeletonB, userMapping.m_boneOut, params.m_compareNames );

		const int invalidReason = _isBoneMapValid( fromBone, toBone, *skeletonA, *skeletonB, aToB.m_partitionMap, params );
		if ( invalidReason == 0 )
		{
			hkaSkeletonMapperData::SimpleMapping userSimple;
			userSimple.m_boneA = fromBone;
			userSimple.m_boneB = toBone;

			computeMappingTransform( params.m_mappingType, poseA, fromBone, poseB, toBone, userSimple.m_aFromBTransform, params.m_positionMatchTolerance );

			int insertIndex = updatePartitionMappingRangesAndGetIndex( fromBone, aToB.m_simpleMappingPartitionRanges, aToB, aToB.m_simpleMappings.getSize() );
			aToB.m_simpleMappings.insertAt( insertIndex, userSimple );

			map_BtoA[toBone] = fromBone;

			checkRotation( params, skeletonA, skeletonB, fromBone, toBone, userSimple.m_aFromBTransform, userSimple.m_aFromBTransform );
		}
		else
		{
			invalidBoneMapWarning( invalidReason, userMapping );
		}
	}
}
