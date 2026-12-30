// Functions of Havok/animation/animation/mapper/hkaSkeletonMapperUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419a4b20  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:184
namespace ns_hkaSkeletonMapperUtils_createPartitionMapping {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h, hkaSkeleton.inl
class hkLocalFrame;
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
			hkStringPtr m_name;
			hkInt16 m_startBoneIndex;
			hkInt16 m_numBones;
		};

		__forceinline hkInt16 getPartitionIndexFromName( const char* partitionName ) const
		{
			const int numPartitions = m_partitions.getSize();

			for ( hkInt16 i = 0; i < numPartitions; ++i )
			{
				if ( hkString::strCmp( partitionName, m_partitions[i].m_name ) == 0 )
				{
					return i;
				}
			}

			return -1;
		}

		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<class hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
		hkArray<struct LocalFrameOnBone> m_localFrames;
		hkArray<struct Partition> m_partitions;
};

// Havok 2014.1 hkaSkeletonMapperData.h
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
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkInt16 m_boneA;
			hkInt16 m_boneB;
			hkQsTransform m_aFromBTransform;
		};

		struct ChainMapping
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkInt16 m_startBoneA;
			hkInt16 m_endBoneA;
			hkInt16 m_startBoneB;
			hkInt16 m_endBoneB;
			hkQsTransform m_startAFromBTransform;
			hkQsTransform m_endAFromBTransform;
		};

		struct PartitionMappingRange
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			int m_startMappingIndex;
			int m_numMappings;
		};

		hkRefPtr<const hkaSkeleton> m_skeletonA;
		hkRefPtr<const hkaSkeleton> m_skeletonB;
		hkArray<hkInt16> m_partitionMap;
		hkArray<struct PartitionMappingRange> m_simpleMappingPartitionRanges;
		hkArray<struct PartitionMappingRange> m_chainMappingPartitionRanges;
		hkArray<struct SimpleMapping> m_simpleMappings;
		hkArray<struct ChainMapping> m_chainMappings;
		hkArray<hkInt16> m_unmappedBones;
		hkQsTransform m_extractedMotionMapping;
		hkBool m_keepUnmappedLocal;
		hkEnum< hkaSkeletonMapperData::MappingType, hkInt32 > m_mappingType;
};

// Havok 2014.1 hkaSkeletonUtils.h
typedef int (__cdecl* hkStringCompareFunc)(const char*, const char*);

// Havok 2014.1 hkaSkeletonMapperUtils.h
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

				hkEnum< hkaSkeletonMapperUtils::ExtractedMotionParams::ExtractedMotionMode, hkInt32 > m_mode;
				hkInt32 m_extractedMotionBoneA;
				hkInt32 m_extractedMotionBoneB;
				hkReal m_extractedMotionFactorA;
				hkReal m_extractedMotionFactorB;
		};

		struct Params
		{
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
			hkEnum< hkaSkeletonMapperData::MappingType, hkInt32 > m_mappingType;
			ExtractedMotionParams m_motionParams;
		};

		static bool __cdecl createPartitionMapping(const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA);
};

// hkError::messageWarning (not in the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// hkSingleton<hkError>::s_instance (not in the shared map)
extern hkError* hkSingleton_hkError_s_instance;

// src: PC_PDB_2019 0x1419a4b20
bool hkaSkeletonMapperUtils::createPartitionMapping(const Params& params, hkaSkeletonMapperData& aToB, hkaSkeletonMapperData& bToA)
{
	if ( params.m_mappingType == hkaSkeletonMapperData::HK_RETARGETING_MAPPING )
	{
		aToB.m_mappingType = hkaSkeletonMapperData::HK_RETARGETING_MAPPING;
		bToA.m_mappingType = params.m_mappingType;

		hkArray<hkInt16>& partitionMapAtoB = aToB.m_partitionMap;
		hkArray<hkInt16>& partitionMapBtoA = bToA.m_partitionMap;
		partitionMapAtoB.clear();
		partitionMapBtoA.clear();

		const hkaSkeleton* skelA = params.m_skeletonA;
		const hkaSkeleton* skelB = params.m_skeletonB;

		const int numPartitions = skelA->m_partitions.getSize();
		if ( numPartitions != skelB->m_partitions.getSize() )
		{
			return false;
		}

		partitionMapAtoB.setSize( numPartitions, -1 );
		partitionMapBtoA.setSize( numPartitions, -1 );

		const int numUserMappings = params.m_userPartitionMappingsAtoB.getSize();
		for ( int i = 0; i < numUserMappings; i++ )
		{
			const UserMapping& mapping = params.m_userPartitionMappingsAtoB[i];
			hkInt16 partitionA = skelA->getPartitionIndexFromName( mapping.m_boneIn );
			hkInt16 partitionB = skelB->getPartitionIndexFromName( mapping.m_boneOut );

			if ( partitionA != -1 && partitionB != -1 )
			{
				partitionMapAtoB[partitionA] = partitionB;
				partitionMapBtoA[partitionB] = partitionA;
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Couldn't find partition for mapping (" << mapping.m_boneIn << " - " << mapping.m_boneOut << ")";
				hkError_messageWarning(0xaa1c6bb4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 228);
			}
		}

		if ( params.m_autodetectPartitionMap )
		{
			for ( hkInt16 partitionA = 0; partitionA < numPartitions; partitionA++ )
			{
				for ( hkInt16 partitionB = 0; partitionB < numPartitions; partitionB++ )
				{
					const char* nameA = skelA->m_partitions[partitionA].m_name;
					const char* nameB = skelB->m_partitions[partitionB].m_name;
					if ( hkString::strCmp( nameA, nameB ) == 0 &&
						 partitionMapAtoB[partitionA] == -1 && partitionMapBtoA[partitionB] == -1 )
					{
						partitionMapAtoB[partitionA] = partitionB;
						partitionMapBtoA[partitionB] = partitionA;
						break;
					}
				}
			}
		}

		bool ok = true;
		for ( int i = 0; i < numPartitions; i++ )
		{
			if ( partitionMapAtoB[i] == -1 )
			{
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Couldn't find partition for mapping: " << skelA->m_partitions[i].m_name.cString();
					hkError_messageWarning(0xab1c6ba4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 261);
				}
				ok = false;
			}
			else if ( partitionMapBtoA[i] == -1 )
			{
				{
					char assertBuf[512];
					hkErrStream ostr(assertBuf, sizeof(assertBuf));
					ostr << "Couldn't find partition for mapping: " << skelB->m_partitions[i].m_name.cString();
					hkError_messageWarning(0xab6ba1c4, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 266);
				}
				ok = false;
			}
		}

		if ( ok )
		{
			hkaSkeletonMapperData::PartitionMappingRange range;
			range.m_startMappingIndex = -1;
			range.m_numMappings = 0;

			aToB.m_simpleMappingPartitionRanges.setSize( numPartitions, range );
			aToB.m_chainMappingPartitionRanges.setSize( numPartitions, range );
			bToA.m_simpleMappingPartitionRanges.setSize( numPartitions, range );
			bToA.m_chainMappingPartitionRanges.setSize( numPartitions, range );

			hkSingleton_hkError_s_instance->sectionBegin( 0x54e4323e, "hkaSkeletonMapperUtils::createPartitionMapping" );
			for ( int i = 0; i < numPartitions; i++ )
			{
				char reportBuf[512];
				hkErrStream ostr(reportBuf, sizeof(reportBuf));
				ostr << "Creating partition map " << params.m_skeletonA->m_partitions[i].m_name << " - " << params.m_skeletonB->m_partitions[ partitionMapAtoB[i] ].m_name;
				hkError::messageReport(-1, reportBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 289);
			}
			hkSingleton_hkError_s_instance->sectionEnd();
		}

		return ok;

	}

	return true;
}
}   // namespace ns_hkaSkeletonMapperUtils_createPartitionMapping

// @f4 0x1419a85e0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1032
namespace ns_hkaSkeletonMapperUtils_lockTranslationsAutomatically {
extern hkError *hkSingleton_hkError_s_instance;
extern const char str_Mapper_hkaSkeletonMapperUtils_cpp[];
extern int hkError_messageWarning(int id, const char *description, const char *file,
                         int line);
struct hkaBone {
  hkStringPtr m_name;
  hkBool m_lockTranslation;
};
class hkaSkeleton : public hkReferencedObject {
public:
  hkStringPtr m_name;
  hkArray<short> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkaSkeletonMapperData {
public:
  struct SimpleMapping {
    short m_boneA, m_boneB;
    hkQsTransformf m_aFromBTransform;
  };
  hkRefPtr<const hkaSkeleton> m_skeletonA, m_skeletonB;
  hkArray<short> m_partitionMap;
  struct PartitionMappingRange;
  hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges,
      m_chainMappingPartitionRanges;
  hkArray<SimpleMapping> m_simpleMappings;
};
class hkaSkeletonMapperUtils {
public:
  static hkResult lockTranslationsAutomatically(const hkaSkeletonMapperData &);
};
// src: PC_PDB_2019 0x1419a85e0
hkResult hkaSkeletonMapperUtils::lockTranslationsAutomatically(
    const hkaSkeletonMapperData &mapperData) {
  hkaSkeleton &a = *const_cast<hkaSkeleton *>(mapperData.m_skeletonA.val());
  hkaSkeleton &b = *const_cast<hkaSkeleton *>(mapperData.m_skeletonB.val());
  hkArray<hkaBone> &bonesA = a.m_bones;
  int boneA = a.m_bones.getSize(), boneB = b.m_bones.getSize();
  for (int i = 0; i < mapperData.m_simpleMappings.getSize(); ++i) {
    const hkaSkeletonMapperData::SimpleMapping &map =
        mapperData.m_simpleMappings[i];
    if (map.m_boneA < boneA) {
      if (map.m_boneB < boneB) {
        boneA = map.m_boneA;
        boneB = map.m_boneB;
        break;
      } else {
        {
          char assertBuf[512];
          hkErrStream ostr(assertBuf, sizeof(assertBuf));
          ostr << "Invalid mapping - cannot lock translation based on it";
          hkError_messageWarning(0xabba782a, assertBuf, str_Mapper_hkaSkeletonMapperUtils_cpp, 1052);
        }
        return HK_FAILURE;
      }
    }
  }
  if (boneA == a.m_bones.getSize()) {
    {
      char assertBuf[512];
      hkErrStream ostr(assertBuf, sizeof(assertBuf));
      ostr << "Invalid mapping - cannot lock translations based on it";
      hkError_messageWarning(0xabba782a, assertBuf, str_Mapper_hkaSkeletonMapperUtils_cpp, 1061);
    }
    return HK_FAILURE;
  }
  hkSingleton_hkError_s_instance->sectionBegin(0x87e5654e, "lockTranslationsAutomatically");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << a.m_name << " from bone "
         << bonesA[boneA].m_name;
    hkError::messageReport(-1, reportBuf, str_Mapper_hkaSkeletonMapperUtils_cpp, 1069);
  }
  for (int i = 0; i < a.m_bones.getSize(); ++i)
    bonesA[i].m_lockTranslation = i > boneA;
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Locking translations in skeleton " << b.m_name << " from bone "
         << b.m_bones[boneB].m_name;
    hkError::messageReport(-1, reportBuf, str_Mapper_hkaSkeletonMapperUtils_cpp, 1078);
  }
  for (int i = 0; i < b.m_bones.getSize(); ++i)
    b.m_bones[i].m_lockTranslation = i > boneB;
  hkSingleton_hkError_s_instance->sectionEnd();
  return HK_SUCCESS;
}
}   // namespace ns_hkaSkeletonMapperUtils_lockTranslationsAutomatically

// @f4 0x1419a8990  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1121
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: rebuilt from the listing and PDB layouts; type 0 hand-inlines Havok 2014 SDK hkQsTransformf.inl:112-124 (setInverse) and :260-270 (setMul)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapperData;
class hkaSkeletonMapperUtils;
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType {};   // enumerators are not in the PDB facts
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:103  (size 0x8)
    struct PartitionMappingRange
    {
        int m_startMappingIndex;   // 0x0
        int m_numMappings;   // 0x4
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:41  (size 0x40)
    struct SimpleMapping
    {
        short m_boneA;   // 0x0
        short m_boneB;   // 0x2
        hkQsTransformf m_aFromBTransform;   // 0x10
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:66  (size 0x70)
    struct ChainMapping
    {
        short m_startBoneA;   // 0x0
        short m_endBoneA;   // 0x2
        short m_startBoneB;   // 0x4
        short m_endBoneB;   // 0x6
        hkQsTransformf m_startAFromBTransform;   // 0x10
        hkQsTransformf m_endAFromBTransform;   // 0x40
    };
    hkRefPtr<hkaSkeleton const > m_skeletonA;   // 0x0
    hkRefPtr<hkaSkeleton const > m_skeletonB;   // 0x8
    hkArray<short,hkContainerHeapAllocator> m_partitionMap;   // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_simpleMappingPartitionRanges;   // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_chainMappingPartitionRanges;   // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator> m_simpleMappings;   // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator> m_chainMappings;   // 0x50
    hkArray<short,hkContainerHeapAllocator> m_unmappedBones;   // 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType,int> m_mappingType;   // 0xa4
};
class hkaSkeletonMapperUtils
{
public:
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType type, hkQsTransformf const & a, hkQsTransformf const & b, hkQsTransformf & mapOut, float tolerance, float defaultScaleR);   // the target
public:
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
extern "C" int hkError_messageWarning(int id, char const * description, char const * file, int line);   // hkError::messageAssert (its decorated name ?messageAssert@hkError@@SAHHPEBD0H@Z is not in the checker's symbol map, so the call binds by address)

void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType type, hkQsTransformf const & a, hkQsTransformf const & b, hkQsTransformf & mapOut, float tolerance, float defaultScaleR)
{
    if (type == 0)
    {
        hkQsTransformf h;
        h.m_translation.setRotatedInverseDir(a.m_rotation, a.m_translation);
        h.m_translation.setNeg<4>(h.m_translation);
        h.m_rotation.setInverse(a.m_rotation);
        h.m_scale.setReciprocal(a.m_scale);
        h.m_scale.zeroComponent<3>();
        hkVector4f extraTrans;
        extraTrans._setRotatedDir(h.m_rotation, b.m_translation);
        mapOut.m_translation.setAdd(h.m_translation, extraTrans);
        mapOut.m_rotation.setMul(h.m_rotation, b.m_rotation);
        mapOut.m_scale.setMul(h.m_scale, b.m_scale);
    }
    else if (type == 1)
    {
        const hkSimdFloat32 tol = hkSimdFloat32::fromFloat(tolerance);
        if (!tol.isGreaterEqualZero())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Tolerance must be positive";
            hkError_messageWarning(0xabba39c3, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1134);
        }
        const hkSimdFloat32 tolSq = tol * tol;
        const hkSimdFloat32 lenA = a.m_translation.lengthSquared<3>();
        const hkSimdFloat32 lenB = b.m_translation.lengthSquared<3>();
        const hkVector4fComparison aSmall = lenA.lessEqual(tolSq);
        const hkVector4fComparison bSmall = lenB.lessEqual(tolSq);
        hkVector4fComparison diff;
        diff.setXor(aSmall, bSmall);
        hkVector4fComparison either;
        either.setOr(aSmall, bSmall);
        if (diff.anyIsSet())
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Attempt to map a zero length bone to a non-zero length bone.  This may result in poor accuracy.";
            hkError_messageWarning(0xabba2b94, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1150);
        }
        hkSimdFloat32 def = hkSimdFloat32::fromFloat(defaultScaleR);
        hkSimdFloat32 ratio;
        ratio.setReciprocal(lenA);
        ratio = ratio * lenB;
        hkSimdFloat32 s = ratio.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        s.setSelect(either, def, s);
        mapOut.m_scale.setAll(s);
        mapOut.m_rotation.setMulInverse(b.m_rotation, a.m_rotation);
        mapOut.m_translation.setAddMul(b.m_translation, a.m_translation, -s);
    }
    else
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Unsupported mapping type";
        hkError_messageWarning(0xabbaef91, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1167);
    }
    if (!mapOut.isOk())
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Mapping is invalid";
        hkError_messageWarning(0xabba10fc, assertBuf, "Mapper\\hkaSkeletonMapperUtils.cpp", 1172);
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419aa010  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.h:171
namespace ns_hkaSkeletonMapperUtils_Params_ctor {
// Copying skeleton mapper build parameters: the skeletons, name comparison function, tolerances, detection switches,
// mapping type and motion extraction settings are copied directly; the user mapping and chain lists are assigned.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton;

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };
};

class hkaSkeletonMapperUtils
{
public:
    struct UserMapping
    {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain
    {
        const char* m_start;
        const char* m_end;
    };

    struct ExtractedMotionParams
    {
        int m_value00;   // field names not known
        int m_value04;
        int m_value08;
        int m_value0C;
        int m_value10;
    };

    typedef int(__cdecl* CompareNamesFunction)(const char* str1, const char* str2);

    struct Params
    {
        Params(const Params& other);

        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        CompareNamesFunction m_compareNames;
        hkReal m_positionMatchTolerance;
        hkReal m_rotationMatchTolerance;
        hkArray<UserMapping, ContainerHeap> m_userPartitionMappingsAtoB;
        hkArray<UserChain, ContainerHeap> m_userChains;
        hkArray<UserMapping, ContainerHeap> m_userMappingsAtoB;
        hkArray<UserMapping, ContainerHeap> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkEnum<hkaSkeletonMapperData::MappingType, hkInt32> m_mappingType;
        ExtractedMotionParams m_motionParams;
    };
};

// src: PC_PDB_2019 0x1419aa010
hkaSkeletonMapperUtils::Params::Params(const Params& other)
    : m_skeletonA(other.m_skeletonA), m_skeletonB(other.m_skeletonB), m_compareNames(other.m_compareNames),
      m_positionMatchTolerance(other.m_positionMatchTolerance), m_rotationMatchTolerance(other.m_rotationMatchTolerance),
      m_autodetectPartitionMap(other.m_autodetectPartitionMap), m_autodetectSimple(other.m_autodetectSimple),
      m_autodetectChains(other.m_autodetectChains), m_mappingType(other.m_mappingType), m_motionParams(other.m_motionParams)
{
    m_userPartitionMappingsAtoB = other.m_userPartitionMappingsAtoB;
    m_userChains = other.m_userChains;
    m_userMappingsAtoB = other.m_userMappingsAtoB;
    m_userMappingsBtoA = other.m_userMappingsBtoA;
}
}   // namespace ns_hkaSkeletonMapperUtils_Params_ctor
