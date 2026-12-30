// Functions of Havok/animation/animation/mapper/hkaSkeletonMapperUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>
#include <cstdint>
#include <intrin.h>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "types/hkaSkeletonMapperUtils.h"
#include "types/Match.h"
#include "enums/BoneMapValidityResult.h"

// @f4 0x1419a47e0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1191
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_computeExtractedMotionTransforms {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

struct hkaSkeletonMapperData { enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
struct hkaSkeletonMapperUtils {
    struct ExtractedMotionParams {
        enum ExtractedMotionMode { SKELETON_BOUNDS, MOTION_BONE, MANUAL };
        hkEnum<ExtractedMotionMode,int> m_mode;
        int m_extractedMotionBoneA, m_extractedMotionBoneB;
        float m_extractedMotionFactorA, m_extractedMotionFactorB;
        static void getPoseMinMax(const hkQsTransformf*, int, hkVector4f&, hkVector4f&);
        void computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType, const hkQsTransformf*, int,
            const hkQsTransformf*, int, hkQsTransformf&, hkQsTransformf&);
    };
};

// src: PC_PDB_2019 0x1419a47e0
void hkaSkeletonMapperUtils::ExtractedMotionParams::computeExtractedMotionTransforms(hkaSkeletonMapperData::MappingType type,
    const hkQsTransformf* poseAMS, int numBonesA, const hkQsTransformf* poseBMS, int numBonesB,
    hkQsTransformf& aMotionOut, hkQsTransformf& bMotionOut) {
    aMotionOut.setIdentity();
    bMotionOut.setIdentity();
    hkSimdFloat32 scaleAB = hkSimdFloat32::fromFloat(m_extractedMotionFactorB / m_extractedMotionFactorA);
    hkSimdFloat32 scaleBA = hkSimdFloat32::fromFloat(m_extractedMotionFactorA / m_extractedMotionFactorB);
    if (m_mode == SKELETON_BOUNDS) {
        hkVector4f aMin, aMax, bMin, bMax;
        getPoseMinMax(poseAMS, numBonesA, aMin, aMax);
        getPoseMinMax(poseBMS, numBonesB, bMin, bMax);
        aMax.sub(aMin);
        bMax.sub(bMin);
        hkSimdFloat32 lengthA = aMax.length<3>();
        hkSimdFloat32 lengthB = bMax.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else if (m_mode == MOTION_BONE) {
        hkSimdFloat32 lengthA = poseAMS[m_extractedMotionBoneA].m_translation.length<3>();
        hkSimdFloat32 lengthB = poseBMS[m_extractedMotionBoneB].m_translation.length<3>();
        hkVector4f av, bv, ab;
        hkSimdFloat32 ratioBA;
        av.setAll(lengthA);
        bv.setAll(lengthB);
        ab.setDiv(bv, av);
        ab.mul(scaleAB);
        ratioBA.setDiv(lengthA, lengthB);
        aMotionOut.m_scale = ab;
        ratioBA.mul(scaleBA);
        bMotionOut.m_scale.setAll(ratioBA);
    } else {
        aMotionOut.m_scale.setAll(scaleAB);
        bMotionOut.m_scale.setAll(scaleBA);
    }
}
}   // namespace ns_hkaSkeletonMapperUtils_ExtractedMotionParams_computeExtractedMotionTransforms
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419a4ad0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1178
// static void hkaSkeletonMapperUtils::ExtractedMotionParams::getPoseMinMax(hkQsTransformf const* poseModelSpace, int numBones, hkVector4f& minOut, hkVector4f& maxOut)
// src: PC_PDB_2019 0x1419a4ad0
extern const __m128 g_vectorfConstants_33_m128_f32_0; // hkVector4f constant: HK_QUADREAL_MAX
extern const __m128 g_vectorfConstants_38_m128_f32_0; // hkVector4f constant: HK_QUADREAL_MINUS_MAX

struct LocalHkQsTransformf
{
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

void hkaSkeletonMapperUtils_ExtractedMotionParams_getPoseMinMax(const LocalHkQsTransformf* poseModelSpace, int numBones, __m128& minOut, __m128& maxOut)
{
    minOut = g_vectorfConstants_33_m128_f32_0;
    maxOut = g_vectorfConstants_38_m128_f32_0;
    for (int i = 0; i < numBones; i++)
    {
        minOut = _mm_min_ps(minOut, poseModelSpace[i].m_translation);
        maxOut = _mm_max_ps(maxOut, poseModelSpace[i].m_translation);
    }
}

// @f4 0x1419a8930  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1116
namespace ns_hkaSkeletonMapperUtils_computeMappingTransform_short {
class hkaSkeletonMapperData { public: enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING }; };
class hkaSkeletonMapperUtils {
private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf& a, const hkQsTransformf& b, hkQsTransformf& out, float w1, float w2);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& out, float w1, float w2);
};

// src: PC_PDB_2019 0x1419a8930
void hkaSkeletonMapperUtils::computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType, const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB, hkQsTransformf& mapOut, float localSpaceTolerance, float defaultLocalSpaceScale) {
    computeMappingTransform(mappingType, poseA[boneA], poseB[boneB], mapOut, localSpaceTolerance, defaultLocalSpaceScale);
}
}   // namespace ns_hkaSkeletonMapperUtils_computeMappingTransform_short

// @f4 0x1419a8e30  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1278
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSkeletonMapperUtils_computeChainMapping {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSkeleton;
class hkaSkeletonMapperData {
public:
    enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING };
    struct ChainMapping {
        short m_startBoneA, m_endBoneA, m_startBoneB, m_endBoneB;
        hkQsTransformf m_startAFromBTransform, m_endAFromBTransform;
    };
};

class hkaSkeletonMapperUtils {
    static void computeChainMapping(hkaSkeletonMapperData::MappingType type,
        const hkaSkeleton* skeletonA, const hkQsTransformf* poseA, short startA, short endA,
        const hkaSkeleton* skeletonB, const hkQsTransformf* poseB, short startB, short endB,
        hkaSkeletonMapperData::ChainMapping& mapAFromBOut);
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType mappingType,
        const hkQsTransformf* poseA, short boneA, const hkQsTransformf* poseB, short boneB,
        hkQsTransformf& mapOut, float localSpaceTolerance, float defaultLocalSpaceScale);
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
};

// @f4-second-body 0x1419a9280
void hkaSkeletonMapperUtils_computeChainLengthAndPosition(const hkaSkeleton* skeleton, const hkQsTransformf* pose, short start, short end,
                   float& lengthOut, hkVector4f& posOut) {
    hkSimdFloat32 length;
    length.setZero();
    posOut.setZero();
    for (short bone = end; bone > start; bone = skeleton->m_parentIndices[bone]) {
        const hkQsTransformf& transform = pose[bone];
        const hkVector4f offset = posOut;
        posOut._setRotatedDir(transform.m_rotation, offset);
        posOut.add(transform.m_translation);
        length.add(transform.m_translation.length<3>());
    }
    lengthOut = length.getReal();
}

// src: PC_PDB_2019 0x1419a8e30
void hkaSkeletonMapperUtils::computeChainMapping(hkaSkeletonMapperData::MappingType type,
    const hkaSkeleton* skeletonA, const hkQsTransformf* poseA, short startA, short endA,
    const hkaSkeleton* skeletonB, const hkQsTransformf* poseB, short startB, short endB,
    hkaSkeletonMapperData::ChainMapping& mapAFromBOut) {
    mapAFromBOut.m_startBoneA = startA;
    mapAFromBOut.m_endBoneA = endA;
    mapAFromBOut.m_startBoneB = startB;
    mapAFromBOut.m_endBoneB = endB;
    computeMappingTransform(type, poseA, startA, poseB, startB, mapAFromBOut.m_startAFromBTransform, 1e-5f, 1.0f);

    float lengthA, lengthB;
    hkVector4f endPosA, endPosB;
    hkaSkeletonMapperUtils_computeChainLengthAndPosition(skeletonA, poseA, startA, endA, lengthA, endPosA);
    hkaSkeletonMapperUtils_computeChainLengthAndPosition(skeletonB, poseB, startB, endB, lengthB, endPosB);
    endPosA.normalize<3>();
    endPosB.normalize<3>();
    hkQuaternionf shortestRotation;
    hkQuaternionUtilImpl<float>::_computeShortestRotation(endPosB, endPosA, shortestRotation);
    hkQsTransformf& endTransform = mapAFromBOut.m_endAFromBTransform;
    endTransform.m_translation = shortestRotation.m_vec;
    hkVector4f length;
    length.setAll(lengthA);
    length.setReciprocal(length);
    endTransform.setScale(length);
    endTransform.m_rotation.setInverseMul(poseA[endA].m_rotation, poseB[endB].m_rotation);
}
}   // namespace ns_hkaSkeletonMapperUtils_computeChainMapping
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a9280  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1255
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// Bind the stock Havok math constants used in this unit.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};


// src: PC_PDB_2019 0x1419a9280
void hkaSkeletonMapperUtils::computeChainLengthAndPosition(const hkaSkeleton* skeleton,
                                                          const hkQsTransformf* localPose, short startBone,
                                                          short endBone, float& chainLength,
                                                          hkVector4f& chainPosition)
{
    hkSimdFloat32 length;
    length.setZero();
    chainPosition.setZero();
    for (short bone = endBone; bone > startBone; bone = skeleton->m_parentIndices[bone]) {
        const hkQsTransformf& local = localPose[bone];
        const hkVector4f& imaginary = local.getRotation().getImag();
        const hkVector4f position = chainPosition;
        const hkSimdFloat32 real = imaginary.getComponent<3>();
        const hkSimdFloat32 dot = imaginary.dot<3>(position);
        hkVector4f cross;
        cross.setCross(imaginary, position);
        hkVector4f rotated;
        hkVector4f parallel;
        parallel.setMul(position, real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
        rotated.setMul(imaginary, dot);
        rotated.add(parallel);
        rotated.addMul(cross, real);
        chainPosition.setAdd(rotated, rotated);
        chainPosition.add(local.getTranslation());
        length.add(local.getTranslation().length<3>());
    }
    chainLength = length.getReal();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419a93d0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1323
namespace ns_hkaSkeletonMapperUtils_checkRotation {
class hkaSkeleton;

class hkaSkeletonMapperUtils
{
public:
	struct Params
	{
		const hkaSkeleton* m_skeletonA;
		const hkaSkeleton* m_skeletonB;
		void* m_compareNames;
		hkReal m_positionMatchTolerance;
		hkReal m_rotationMatchTolerance;
		hkUint8 m_pad20[0x44];
		int m_mappingType;
		hkUint8 m_pad68[0x18];
	};

	static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform);
};

// src: PC_PDB_2019 0x1419a93d0
bool hkaSkeletonMapperUtils::checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aToBTransform, const hkQsTransformf& bToATransform)
{
	if (params.m_mappingType != 1)
	{
		return true;
	}
	const hkReal angleA = hkMath::fabs(aToBTransform.getRotation().getAngle());
	const hkReal angleB = hkMath::fabs(bToATransform.getRotation().getAngle());
	const hkReal maxAngle = hkMath::max2(angleA, angleB);
	if (maxAngle > params.m_rotationMatchTolerance)
	{
		return false;
	}
	return true;
}
}   // namespace ns_hkaSkeletonMapperUtils_checkRotation

// @f4 0x1419a9480  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:1359
namespace ns_hkaSkeletonMapperUtils_addUserMappings {
// src: PC_PDB_2019 (hkaSkeleton, 136 bytes); only the type is needed here.
class hkaSkeleton;

// src: PC_PDB_2019 (hkaSkeletonUtils)
class hkaSkeletonUtils {
public:
    typedef int (*StringCompareFunc)(const char*, const char*);
    static hkInt16 findBoneWithName(const hkaSkeleton& skeleton, const char* name, StringCompareFunc compare);
};

// src: PC_PDB_2019 (hkaSkeletonMapperData, 176 bytes)
class hkaSkeletonMapperData {
public:
    enum MappingType { HK_RAGDOLL_MAPPING, HK_RETARGETING_MAPPING };

    struct SimpleMapping {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct PartitionMappingRange {
        int m_startMappingIndex;
        int m_numMappings;
    };

    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkArray<hkInt16> m_partitionMap;
    hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping> m_simpleMappings;
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils)
class hkaSkeletonMapperUtils {
public:
    struct UserMapping {
        const char* m_boneIn;
        const char* m_boneOut;
    };

    struct UserChain;

    struct Params {
        const hkaSkeleton* m_skeletonA;
        const hkaSkeleton* m_skeletonB;
        hkaSkeletonUtils::StringCompareFunc m_compareNames;
        float m_positionMatchTolerance;
        float m_rotationMatchTolerance;
        hkArray<UserMapping> m_userPartitionMappingsAtoB;
        hkArray<UserChain> m_userChains;
        hkArray<UserMapping> m_userMappingsAtoB;
        hkArray<UserMapping> m_userMappingsBtoA;
        hkBool m_autodetectPartitionMap;
        hkBool m_autodetectSimple;
        hkBool m_autodetectChains;
        hkaSkeletonMapperData::MappingType m_mappingType;
    };

private:
    static void computeMappingTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf* poseA, hkInt16 boneA, const hkQsTransformf* poseB, hkInt16 boneB, hkQsTransformf& aFromBOut, float positionTolerance, float rotationTolerance);
    static bool checkRotation(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, hkInt16 boneA, hkInt16 boneB, const hkQsTransformf& aFromB, const hkQsTransformf& bFromA);
    static void addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA);
};

// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt (PDB name; not bound in the symbol map).
void hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>* array, hkMemoryAllocator& alloc, int i, const hkaSkeletonMapperData::SimpleMapping& t);

// g_vectorfConstants[HK_QUADREAL_0001] and [HK_QUADREAL_1]
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

// File-static helpers of hkaSkeletonMapperUtils.cpp (PDB: _isBoneMapValid, _invalidBoneMapWarning,
// _updatePartitionMappingRangesAndGetIndex).
int isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkArray<hkInt16>& partitionMap, const hkaSkeletonMapperUtils::Params& params);
void invalidBoneMapWarning(int result, const hkaSkeletonMapperUtils::UserMapping& mapping);
int updatePartitionMappingRangesAndGetIndex(hkInt16 bone, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& ranges, const hkaSkeletonMapperData& data, int numMappings);

// src: PC_PDB_2019 0x1419a9480
void hkaSkeletonMapperUtils::addUserMappings(const Params& params, const hkaSkeleton* skeletonA, const hkaSkeleton* skeletonB, const hkQsTransformf* poseA, const hkQsTransformf* poseB, const hkArray<UserMapping>& userMappingsAtoB, hkaSkeletonMapperData& aToB, hkArray<hkInt16>& map_BtoA)
{
    const int numMappings = userMappingsAtoB.getSize();
    for (int i = 0; i < numMappings; i++)
    {
        const UserMapping& userMapping = userMappingsAtoB[i];
        const hkInt16 boneA = hkaSkeletonUtils::findBoneWithName(*skeletonA, userMapping.m_boneIn, params.m_compareNames);
        const hkInt16 boneB = hkaSkeletonUtils::findBoneWithName(*skeletonB, userMapping.m_boneOut, params.m_compareNames);

        int result = isBoneMapValid(boneA, boneB, skeletonA, skeletonB, aToB.m_partitionMap, params);
        if (result == 0)
        {
            hkaSkeletonMapperData::SimpleMapping simpleMapping;
            simpleMapping.m_boneA = boneA;
            simpleMapping.m_boneB = boneB;
            // hkQsTransformf::setIdentity, with the g_vectorfConstants entries the symbol map does not bind
            simpleMapping.m_aFromBTransform.m_translation.setZero();
            simpleMapping.m_aFromBTransform.m_rotation.m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
            simpleMapping.m_aFromBTransform.m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
            computeMappingTransform(params.m_mappingType, poseA, boneA, poseB, boneB, simpleMapping.m_aFromBTransform, params.m_positionMatchTolerance, 1.0f);

            int index = updatePartitionMappingRangesAndGetIndex(boneA, aToB.m_simpleMappingPartitionRanges, aToB, aToB.m_simpleMappings.getSize());
            hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt(&aToB.m_simpleMappings, hkContainerHeapAllocator::s_alloc, index, simpleMapping);
            map_BtoA[boneB] = boneA;

            checkRotation(params, skeletonA, skeletonB, boneA, boneB, simpleMapping.m_aFromBTransform, simpleMapping.m_aFromBTransform);
        }
        else
        {
            invalidBoneMapWarning(result, userMapping);
        }
    }
}
}   // namespace ns_hkaSkeletonMapperUtils_addUserMappings

// @f4 0x1419a9690  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:39
namespace ns_isBoneMapValid {
class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        uint64_t uiUnknown00;      // meaning unknown
        hkInt16 startBoneIndex;    // guessed name: first bone of the partition
        hkInt16 boneCount;         // guessed name: bones in the partition

        // guessed name
        hkBool32 containsBone(hkInt16 boneIndex) const
        {
            const int boneIndexInt = boneIndex;   // widen once for both tests
            return (startBoneIndex <= boneIndexInt) & (boneIndexInt < startBoneIndex + boneCount);
        }
    };

    hkInt16 getPartitionIndexForBone(hkInt16 boneIndex) const
    {
        for (hkInt16 i = 0; i < m_partitions.getSize(); ++i)
        {
            if (m_partitions[i].containsBone(boneIndex))
            {
                return i;
            }
        }
        return -1;
    }

    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    uint64_t uiUnknown28;   // m_bones (hkArray), not used here
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;   // m_referencePose (hkArray), not used here
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;   // m_referenceFloats (hkArray), not used here
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;   // m_floatSlots (hkArray), not used here
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;   // m_localFrames (hkArray), not used here
    uint64_t uiUnknown70;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperUtils
{
public:
    struct Params   // guessed name
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
        uint32_t uiUnknown60;   // meaning unknown
        int iCheckPartitions;   // guessed name: 0 skips the partition test
    };
};

// src: PC_PDB_2019 0x1419a9690
int _isBoneMapValid(hkInt16 boneA, hkInt16 boneB, const hkaSkeleton& skeletonA, const hkaSkeleton& skeletonB,
    const hkArray<hkInt16>& aToBPartitionMap, const hkaSkeletonMapperUtils::Params& params)
{
    if (boneA == -1 || boneB == -1)
    {
        return BONE_INDEX_IS_INVALID;
    }
    if (params.iCheckPartitions == 0 || skeletonA.m_partitions.getSize() == 0)
    {
        return BONE_MAP_IS_VALID;
    }
    int partitionA = skeletonA.getPartitionIndexForBone(boneA);
    int partitionB = skeletonB.getPartitionIndexForBone(boneB);
    if (partitionA == -1 || partitionB == -1)
    {
        return PARTITION_INDEX_IS_INVALID;
    }
    if (aToBPartitionMap[partitionA] != partitionB)
    {
        return BONE_MAP_IS_INVALID;
    }
    return BONE_MAP_IS_VALID;
}
}   // namespace ns_isBoneMapValid

// @f4 0x1419a97f0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:74
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_updatePartitionMappingRangesAndGetIndexInternal {
// updatePartitionMappingRangesAndGetIndexInternal: _updatePartitionMappingRangesAndGetIndexInternal  // src: Havok 2014.1.0 SDK, hkaAnimation.lib
// (hkaSkeletonMapperUtils.obj; its symbol and variable records). File-static in the original unit; the shared map does
// not name it, so it goes under its placeholder with external linkage.
// Written after the Havok 2014.1.0 SDK (Animation/Animation/Mapper/hkaSkeletonMapperData.h).
// Makes room for one more mapping in a partition: returns the mapping index it gets and shifts the start of every
// later partition that holds mappings.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Mapper/hkaSkeletonMapperData.h (the members this file uses); a private
// stand-in until include/ has the class
class hkaSkeletonMapperData
{
	public:
		struct PartitionMappingRange
		{
			int m_startMappingIndex;
			int m_numMappings;
		};

		hkUint8 unknown000[0x10];
		hkArray<hkInt16> m_partitionMap;
};

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaSkeletonMapperUtils.obj): hkaSkeletonMapperUtils.cpp is not shipped;
// the body follows its debug build (statement order, blocks, calls and variable names)
int updatePartitionMappingRangesAndGetIndexInternal( int partitionIndexA, hkArray<hkaSkeletonMapperData::PartitionMappingRange>& partitionMappingRanges, hkaSkeletonMapperData& aToB, const int numMappings )
{
	const int numPartitions = aToB.m_partitionMap.getSize();

	hkaSkeletonMapperData::PartitionMappingRange& partitionMappingRange = partitionMappingRanges[partitionIndexA];
	int mappingIndex = -1;

	if ( partitionMappingRange.m_startMappingIndex != -1 )
	{
		mappingIndex = partitionMappingRange.m_startMappingIndex + partitionMappingRange.m_numMappings;

		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}
	}
	else
	{
		for ( int i = partitionIndexA + 1; i < numPartitions; i++ )
		{
			if ( partitionMappingRanges[i].m_startMappingIndex != -1 )
			{
				if ( mappingIndex == -1 )
				{
					mappingIndex = partitionMappingRanges[i].m_startMappingIndex;
				}

				partitionMappingRanges[i].m_startMappingIndex++;
			}
		}

		if ( mappingIndex == -1 )
		{
			mappingIndex = numMappings;
		}

		partitionMappingRange.m_startMappingIndex = mappingIndex;
	}

	partitionMappingRange.m_numMappings++;

	return mappingIndex;
}
}   // namespace ns_updatePartitionMappingRangesAndGetIndexInternal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419a98c0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:126
namespace ns_updatePartitionMappingRangesAndGetIndex {
struct Partition {
    void* m_name;
    int16_t m_startBoneIndex;
    int16_t m_numBones;
    int32_t m_pad0c;
};

struct hkaSkeleton {
    unsigned char pad00[0x78];
    Partition* m_partitions;
    int32_t m_numPartitions;
};

struct hkaSkeletonMapperData {
    hkaSkeleton* m_skeletonA;
    unsigned char pad08[0x9c];
    int32_t m_mappingType;
};

int updatePartitionMappingRangesAndGetIndexInternal(int partitionIndex, void* partitionMappingRanges, hkaSkeletonMapperData* aToB, int numMappings);

// src: PC_PDB_2019 0x1419a98c0
int _updatePartitionMappingRangesAndGetIndex(int16_t boneA, void* partitionMappingRanges, hkaSkeletonMapperData& aToB, int numMappings)
{
    hkaSkeleton* skeletonA = aToB.m_skeletonA;
    int32_t count = skeletonA->m_numPartitions;
    int16_t index = 0;

    if (count > 0) {
        Partition* partitions = skeletonA->m_partitions;
        int32_t bone = boneA;
        do {
            Partition& partition = partitions[index];
            int32_t start = partition.m_startBoneIndex;
            int32_t end = start + partition.m_numBones;
            if ((bone < end) & (start <= bone))
                goto found;
            ++index;
        } while (index < count);
    }
    index = -1;
found:
    int partitionIndex = index;
    if (aToB.m_mappingType != 0 && partitionIndex != -1)
        return updatePartitionMappingRangesAndGetIndexInternal(partitionIndex, partitionMappingRanges, &aToB, numMappings);
    return numMappings;
}
}   // namespace ns_updatePartitionMappingRangesAndGetIndex

// @f4 0x1419a9980  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:140
extern uint8_t str_empty_7[];
extern uint8_t str_empty_59[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);

void invalidBoneMapWarning(int argument1,uint64_t *argument2)
{
  uint64_t value1;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  if (argument1 == 1) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(buffer228), (uint64_t)("Couldn\'t find bones for mapping ("));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(str_empty_59));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(str_empty_7));
    value1 = 0x8f;
  }
  else if (argument1 == 2) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(buffer228), (uint64_t)("Couldn\'t find partitions corresponding to the bones for mapping ("));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(str_empty_59));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(str_empty_7));
    value1 = 0x93;
  }
  else {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(buffer228), (uint64_t)("The bone mapping ("));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(*argument2));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(str_empty_59));
    value1 = hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(argument2[1]));
    hkOstream_operator_shl_char_2((uint64_t)(value1), (uint64_t)(") is incorrect as the partitions to which they belong conflicts with the partition map"));
    value1 = 0x97;
  }
  hkError_messageWarning((uint64_t)(0xabba1c64), (uint64_t)(buffer208), (uint64_t)("Mapper\\hkaSkeletonMapperUtils.cpp"), (uint64_t)(value1));
  hkErrStream_dtor((uint64_t)(buffer228));
  return;
}

// @f4 0x1419a9ae0  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:156
void getBoneRange(int argument1,int64_t argument2,int argument3,int *argument4,int *argument5)
{
  int value1;

  if ((argument3 == 0) || (*(int *)(argument2 + 0x80) == 0)) {
    *argument4 = 0;
    *argument5 = *(int *)(argument2 + 0x30);
    return;
  }
  value1 = (int)*(short *)(*(int64_t *)(argument2 + 0x78) + 8 + (int64_t)argument1 * 0x10);
  *argument4 = value1;
  *argument5 = *(short *)(*(int64_t *)(argument2 + 0x78) + 10 + (int64_t)argument1 * 0x10) + value1;
  return;
}

// @f4 0x1419a9b30  Havok/animation/animation/mapper/hkaSkeletonMapperUtils.cpp:171
namespace ns_isBoneWithinRange {
template <class T>
struct SkeletonArray {
    T* data;
    int size;
    int capacityAndFlags;
};

class hkaBone;
class hkQsTransform;

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        const char* name;
        short startBoneIndex;
        short numBones;
    };

    struct LocalFrameOnBone;
    const char* name;
    SkeletonArray<short> parentIndices;
    SkeletonArray<hkaBone> bones;
    SkeletonArray<hkQsTransform> referencePose;
    SkeletonArray<float> referenceFloats;
    SkeletonArray<const char*> floatSlots;
    SkeletonArray<LocalFrameOnBone> localFrames;
    SkeletonArray<Partition> partitions;
};

// src: PC_PDB_2019 0x1419a9b30
bool _isBoneWithinRange(int partitionIndex, const hkaSkeleton& skeleton, int mappingType, short boneIndex) {
    if (!mappingType || !skeleton.partitions.size)
        return true;

    const int bone = boneIndex;
    const hkaSkeleton::Partition& partition = skeleton.partitions.data[partitionIndex];
    const int first = partition.startBoneIndex;
    const int end = first + partition.numBones;
    const int beforeEnd = bone < end ? 1 : 0;
    const int atOrAfterStart = first <= bone ? 1 : 0;
    return (beforeEnd & atOrAfterStart) ? true : false;
}
}   // namespace ns_isBoneWithinRange

// @f4 0x1419a9b80  Havok/common/base/container/array/hkArrayUtil.inl:15
namespace ns_hkArrayUtil_construct_Match {
// src: PC_PDB_2019 (Match), 8 bytes
struct Match {
    uint8_t m_data[8];
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9b80
template void hkArrayUtil::construct<Match>(Match* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_Match

// @f4 0x1419a9b90  Havok/common/base/container/array/hkArrayUtil.inl:43
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_ChainMapping {



struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        short m_startBoneA;
        short m_endBoneA;
        short m_startBoneB;
        short m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
};
}

class hkArrayUtil
{
public:
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>);
};

// src: PC_PDB_2019 0x1419a9b90
// The plain-data overload: copies n elements by assignment.
template <typename T>
void hkArrayUtil::constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<true>)
{
    for (int i = 0; i < n; ++i)
    {
        t[i] = tcopy[i];
    }
}

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperData::ChainMapping>(
    hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping* tcopy, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_ChainMapping

// @f4 0x1419a9c30  Havok/common/base/container/array/hkArrayUtil.inl:43
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping {
struct hkQsTransformf {
    __m128 m_translation;  // 00
    __m128 m_rotation;     // 10
    __m128 m_scale;        // 20

    hkQsTransformf& operator=(const hkQsTransformf& other)
    {
        m_translation = other.m_translation;
        m_rotation = other.m_rotation;
        m_scale = other.m_scale;
        return *this;
    }
};

struct SimpleMapping {
    short m_boneA;                               // 00
    short m_boneB;                               // 02
    hkQsTransformf m_aFromBTransform;   // 10

    SimpleMapping& operator=(const SimpleMapping& other)
    {
        m_boneA = other.m_boneA;
        m_boneB = other.m_boneB;
        m_aFromBTransform = other.m_aFromBTransform;
        return *this;
    }
};

// src: PC_PDB_2019 0x1419a9c30 (hkArrayUtil::constructWithArray<hkaSkeletonMapperData::SimpleMapping>)
// Copy-constructs n mappings at t from tcopy.
void hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping(SimpleMapping* t, int n, const SimpleMapping* tcopy)
{
    for (int i = 0; i < n; i++) {
        t[i] = tcopy[i];
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperData_SimpleMapping

// @f4 0x1419a9c80  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserChain {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x1419a9c80 (hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>)
// src: PDB 1.10.155 (the size of hkaSkeletonMapperUtils::UserChain)
class hkaSkeletonMapperUtils
{
public:
    struct UserChain
    {
        uint8_t unknown000[0x10];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy[i]);
        }
    }
};

template void hkArrayUtil::constructWithArray<hkaSkeletonMapperUtils::UserChain>(
    hkaSkeletonMapperUtils::UserChain* t, int n, const hkaSkeletonMapperUtils::UserChain* tcopy, hkTrait::TypeIsClass);
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserChain

// @f4 0x1419a9cb0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping {
struct UserMapping
{
    UserMapping() {}
    UserMapping(const UserMapping& o) : a(o.a), b(o.b) {}
    uint64_t a;
    uint64_t b;
};

void hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping(UserMapping* t, int n, const UserMapping* tcopy)
{
    for (int i = 0; i < n; i++)
        ::new (t + i) UserMapping(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeletonMapperUtils_UserMapping

// @f4 0x1419a9ce0  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping {
struct hkaSkeletonMapperData
{
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

void hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping(hkaSkeletonMapperData::ChainMapping* t, int n, const hkaSkeletonMapperData::ChainMapping& tcopy)
{
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData_ChainMapping

// @f4 0x1419a9d70  Havok/common/base/container/array/hkArrayUtil.inl:24
namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData {
// src: PC_PDB_2019 0x1419a9d70
// hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkaSkeletonMapperData
{
public:
	struct PartitionMappingRange
	{
		int m_startMappingIndex;   // 0x0
		int m_numMappings;        // 0x4
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(hkaSkeletonMapperData::PartitionMappingRange* t, int n, hkaSkeletonMapperData::PartitionMappingRange const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkaSkeletonMapperData

// @f4 0x1419a9da0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_Match {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserMapping), 16 bytes
struct UserMapping {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9da0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>(hkaSkeletonMapperUtils::UserMapping* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_Match

// @f4 0x1419a9db0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserChain {
namespace hkaSkeletonMapperUtils {
// src: PC_PDB_2019 (hkaSkeletonMapperUtils::UserChain), 16 bytes
struct UserChain {
    uint8_t m_data[16];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419a9db0
template void hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserChain>(hkaSkeletonMapperUtils::UserChain* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserChain

// @f4 0x1419a9dc0  Havok/common/base/container/array/hkArrayUtil.inl:66
// The duplicate entry of hkArrayUtil::destruct<hkaSkeletonMapperUtils::UserMapping>:
// the real decorated name belongs to 0x1419a9da0, so this copy keeps its own name.
// src: PC_PDB_2019 0x1419a9dc0
extern "C" void hkArrayUtil_destruct_hkaSkeletonMapperUtils_UserMapping()
{
}

// @f4 0x1419aa420  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_Match_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x1419aa420
template <>
hkArray<Match, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_Match_hkContainerHeapAllocator_dtor

// @f4 0x1419aa480  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaSkeletonMapperUtils_UserChain_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa480)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaSkeletonMapperUtils_UserChain_hkContainerHeapAllocator_dtor

// @f4 0x1419aa4e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkaSkeletonMapperUtils_UserMapping_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419aa4e0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkaSkeletonMapperUtils_UserMapping_hkContainerHeapAllocator_dtor

// @f4 0x1419aa570
namespace ns_hkaSkeletonMapperUtils_Params_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct List {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct Params {
    uint8_t unk00[0x20];
    List m_userPartitionMappingsAtoB;
    List m_userChains;
    List m_userMappingsAtoB;
    List m_userMappingsBtoA;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

static inline void FreeList(List& list)
{
    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(list.data, (capacity & 0x3fffffff) * 16);
    list.data = 0;
    list.capacity = 0x80000000;
}

void hkaSkeletonMapperUtils_Params_dtor(Params* container)
{
    FreeList(container->m_userMappingsBtoA);
    FreeList(container->m_userMappingsAtoB);
    FreeList(container->m_userChains);
    FreeList(container->m_userPartitionMappingsAtoB);
}
}   // namespace ns_hkaSkeletonMapperUtils_Params_dtor

// @f4 0x1419aa670  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_UserChain {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkaSkeletonMapperUtils
{
struct UserChain
{
    uint64_t m_data;
    uint64_t m_size;
};
}


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa670
template <>
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserChain, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkaSkeletonMapperUtils::UserChain)));
    }

    const hkaSkeletonMapperUtils::UserChain* source = a.m_data;
    hkaSkeletonMapperUtils::UserChain* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkaSkeletonMapperUtils::UserChain* source2 = a.m_data + minSize;
    hkaSkeletonMapperUtils::UserChain* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkaSkeletonMapperUtils::UserChain* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_UserChain

// @f4 0x1419aa760  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_UserMapping {
struct hkResult { hkResult() {} int res; };
class hkMemoryAllocator;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkaSkeletonMapperUtils
{
    struct UserMapping
    {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        uint64_t m_lo;
        uint64_t m_hi;
    };
};

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class A>
struct hkArray : hkArrayBase<T>
{
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1419aa760
template <>
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperUtils::UserMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkaSkeletonMapperUtils::UserMapping UserMapping;
    int n = a.m_size;
    int numCommon = n > m_size ? m_size : n;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n)
    {
        int grown = capacity * 2;
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        hkArrayUtil::_reserve(allocator, this, n < grown ? grown : n, sizeof(hkaSkeletonMapperUtils::UserMapping));
    }
    const UserMapping* src = a.m_data;
    UserMapping* dst = m_data;
    for (int i = 0; i < numCommon; ++i)
        dst[i] = src[i];
    const UserMapping* tailSrc = a.m_data + numCommon;
    UserMapping* tail = m_data + numCommon;
    int numTail = n - numCommon;
    for (int i = 0; i < numTail; ++i)
        new (&tail[i]) UserMapping(tailSrc[i]);
    m_size = n;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_UserMapping

// @f4 0x1419aa8d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_Match_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_Match_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_Match_clearAndDeallocate

// @f4 0x1419aa930  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserChain_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa930)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserChain_clearAndDeallocate

// @f4 0x1419aa990  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserMapping_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419aa990)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserMapping_clearAndDeallocate

// @f4 0x1419aa9f0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_Match_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419aa9f0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Match>;
}   // namespace ns_hkArrayBase_Match_expandOne

// @f4 0x1419aaa40  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils {

class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one chain mapping)
void hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils(hkArrayBase<hkaSkeletonMapperData::ChainMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::ChainMapping* t)
{
    array._insertAt(alloc, i, t, 1);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils

// @f4 0x1419aaa60  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils_2 {
// src: PC_PDB_2019 0x1419aaa60
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.


class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
};

typedef hkaSkeletonMapperData::ChainMapping ChainMapping;

// The engine's dynamic array base: the storage, its size and its capacity with
// flags.
struct hkArrayBase
{
    ChainMapping* m_data;   // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// The engine's splice routine, called by its original address.
extern void hkArrayBase_hkaSkeletonMapperData_ChainMapping_spliceInto(hkArrayBase* pArray, hkMemoryAllocator& alloc, int i, int j,
                          ChainMapping const* t, int count);

// Inserts a run of chain mappings at an index: the run is spliced in at the
// front.
void hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils_2(hkArrayBase* pArray, hkMemoryAllocator& alloc, int index, ChainMapping const* p,
                   int numtoinsert)
{
    hkArrayBase_hkaSkeletonMapperData_ChainMapping_spliceInto(pArray, alloc, index, 0, p, numtoinsert);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_insertAt_hkaSkeletonMapperUtils_2

// @f4 0x1419aaa80  Havok/common/base/container/array/hkarray.inl:436
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt_hkaSkeletonMapperUtils {

class hkaSkeletonMapperData
{
public:
    struct SimpleMapping;
};

template <class T>
class hkArrayBase
{
public:
    void _insertAt(hkMemoryAllocator& alloc, int i, const T* p, int n);
};

// src: REASONED (no name in the shared symbol map; inserts one simple mapping)
void hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt(hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& array, hkMemoryAllocator& alloc,
                   int i, const hkaSkeletonMapperData::SimpleMapping* t)
{
    array._insertAt(alloc, i, t, 1);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt_hkaSkeletonMapperUtils

// @f4 0x1419aaaa0  Havok/common/base/container/array/hkarray.inl:400
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt_hkaSkeletonMapperUtils_2 {
// src: PC_PDB_2019 0x1419aaaa0
// hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkaSkeletonMapperData
{
public:
	struct SimpleMapping
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int index, T const* p, int numtoinsert)
{
	_spliceInto(alloc, index, 0, p, numtoinsert);
}

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_insertAt(hkMemoryAllocator& alloc, int i, hkaSkeletonMapperData::SimpleMapping const* t, int count);
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_insertAt_hkaSkeletonMapperUtils_2

// @f4 0x1419aaac0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_pushBack {
struct QwordArray;

struct ChainMapping
{
    uint16_t unk00;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint64_t unk08;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
};

struct EntryArray
{
    ChainMapping* data;
    int32_t size;
    uint32_t capacity;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkaSkeletonMapperData_ChainMapping_pushBack(EntryArray* array, void* alloc, const ChainMapping* t)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x70);

    ChainMapping* slot = array->data + array->size;
    slot->unk00 = t->unk00;
    slot->unk02 = t->unk02;
    slot->unk04 = t->unk04;
    slot->unk06 = t->unk06;
    slot->unk10 = t->unk10;
    slot->unk20 = t->unk20;
    slot->unk30 = t->unk30;
    slot->unk40 = t->unk40;
    slot->unk50 = t->unk50;
    slot->unk60 = t->unk60;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_pushBack

// @f4 0x1419aab60  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkaSkeletonMapperData_ChainMapping_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_reserve

// @f4 0x1419aabb0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_reserve

// @f4 0x1419aac00  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aac00
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_reserve

// @f4 0x1419aac50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserChain_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aac50
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserChain_reserve

// @f4 0x1419aaca0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserMapping_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419aaca0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperUtils_UserMapping_reserve

// @f4 0x1419aacf0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_setSize {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hkaSkeletonMapperData
{
public:
    struct PartitionMappingRange
    {
    public:
        void* unk00;
    };
};

// src: PC_PDB_2019 0x1419aacf0
template <>
void hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::_setSize(hkMemoryAllocator& alloc, int n, hkaSkeletonMapperData::PartitionMappingRange const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(hkaSkeletonMapperData::PartitionMappingRange)));
    }
    hkArrayUtil::destruct<hkaSkeletonMapperData::PartitionMappingRange>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<hkaSkeletonMapperData::PartitionMappingRange>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_setSize

// @f4 0x1419aad80  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_spliceInto {
typedef int16_t hkInt16;



namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}




class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    __forceinline hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    // Replaces numdel elements at index with numtoinsert copies from p (plain-data version).
    // src: PC_PDB_2019 0x1419aad80
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        const int newsize = m_size + numtoinsert - numdel;
        const int numtomove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numtomove * int(sizeof(T)));
        copy(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkaSkeletonMapperData::ChainMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel,
                                                                           const hkaSkeletonMapperData::ChainMapping* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_spliceInto

// @f4 0x1419aaed0  Havok/common/base/container/array/hkarray.inl:382
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_spliceInto {


namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1419aaed0
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};





class hkaSkeletonMapperData
{
public:
    struct SimpleMapping
    {
        short          m_boneA;
        short          m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template void hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkaSkeletonMapperData::SimpleMapping const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_spliceInto

// @f4 0x1419ab020  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_Match_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab020)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_Match_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419ab080  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_UserChain {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab080)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_UserChain

// @f4 0x1419ab0e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_UserMapping {
// src: PC_PDB_2019 0x140060630 (twin 0x1419ab0e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_UserMapping

// @f4 0x1419ab380  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_Match_hkContainerHeapAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_Match_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_Match_hkContainerHeapAllocator_expandOne

// @f4 0x1419ab400  Havok/animation/animation/rig/hkaSkeleton.inl:100
namespace ns_hkaSkeleton_getPartitionIndexForBone {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Partition
{
    uint8_t unknown000[0x8];
    short m_startBoneIndex;
    short m_numBones;
    uint8_t unknown00c[0x4];
};

struct hkaSkeleton
{
    uint8_t unknown000[0x78];
    Partition* partitions;
    int partitionCount;
    short getPartitionIndexForBone(short boneIndex) const;
};

short hkaSkeleton::getPartitionIndexForBone(short boneIndex) const
{
    int zero = 0;
    short index = (short)zero;
    int count = partitionCount;
    if (count > 0)
    {
        Partition* partitions = this->partitions;
        int target = boneIndex;
        for (; (int)index < count; ++index)
        {
            const Partition& partition = partitions[index];
            int before = zero;
            int after = zero;
            before = target < partition.m_startBoneIndex + partition.m_numBones;
            after = partition.m_startBoneIndex <= target;
            if (before & after)
                return index;
        }
    }
    return -1;
}
}   // namespace ns_hkaSkeleton_getPartitionIndexForBone

// @f4 0x1419ab4d0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkaSkeletonMapperData {
struct QwordArray;

struct ChainMapping
{
    uint16_t m_startBoneA;
    uint16_t m_endBoneA;
    uint16_t m_startBoneB;
    uint16_t m_endBoneB;
    uint64_t unk08;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
    __m128 unk60;
};

struct EntryArray
{
    ChainMapping* data;
    int32_t size;
    uint32_t capacity;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_pushBack_hkaSkeletonMapperData(EntryArray* array, const ChainMapping* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x70);

    ChainMapping* slot = array->data + array->size;
    slot->m_startBoneA = e->m_startBoneA;
    slot->m_endBoneA = e->m_endBoneA;
    slot->m_startBoneB = e->m_startBoneB;
    slot->m_endBoneB = e->m_endBoneB;
    slot->unk10 = e->unk10;
    slot->unk20 = e->unk20;
    slot->unk30 = e->unk30;
    slot->unk40 = e->unk40;
    slot->unk50 = e->unk50;
    slot->unk60 = e->unk60;

    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkaSkeletonMapperData

// @f4 0x1419ab570  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hkaSkeletonMapperData {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void setSize(int size, const T& fill);
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkaSkeletonMapperData { public: struct PartitionMappingRange { int m_startMappingIndex; int m_numMappings; }; };
typedef hkaSkeletonMapperData::PartitionMappingRange CState;

// src: PC_PDB_2019 0x1419ab570
template <>
void hkArray<CState, hkContainerHeapAllocator>::setSize(int size, const CState& fill) {
    reserve(size);
    const int numToFill = size - m_size;
    CState* dst = m_data + m_size;
    for (int i = 0; i < numToFill; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkaSkeletonMapperData
