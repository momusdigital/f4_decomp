// Functions of Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141888f20  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:23
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSampleAndCombineUtils_blendNormal {
// src: Havok 2014.1.0 (hkaSampleAndCombineUtils.h, hkaSkeleton.h/.inl, hkMonitorStream.h/.inl) and PC_PDB_2019 (0x141888f20)
// Layout header for hkaSampleAndCombineUtils::blendNormal (0x141888f20, 1052 bytes).

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaBone;
class hkaSampleAndCombineUtils;
class hkaSkeleton;
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
        __forceinline hkInt16 getEndBoneIndex() const { return m_startBoneIndex + m_numBones - 1; }
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
// Havok/animation/animation/playback/utilities/hkasampleandcombineutils.h:17  (size 0x1)
class hkaSampleAndCombineUtils
{
public:
    struct TransformBlendParameters;
    // Havok/animation/animation/playback/utilities/hkasampleandcombineutils.h:23  (size 0x38)
    struct TransformBlendParameters
    {
        const hkQsTransformf* m_animationTransformsIn;   // 0x0
        int m_maxTransformTrackIndex;   // 0x8
        int m_numBones;   // 0xc
        int m_numPartitionIndices;   // 0x10
        float m_masterWeight;   // 0x14
        const unsigned char* m_perBoneWeights;   // 0x18
        const short* m_trackToBoneMapping;   // 0x20
        const short* m_partitionIndices;   // 0x28
        const hkaSkeleton::Partition* m_skeletonPartitions;   // 0x30
    };
    static void blendNormal(hkaSampleAndCombineUtils::TransformBlendParameters & paramsIn, hkQsTransformf * accumulationPoseInOut, float * accumulatedPerBoneWeightsInOut);   // the target
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkaSampleAndCombineUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkaSampleAndCombineUtils::TransformBlendParameters hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 56 ? 1 : -1];
typedef char hkl_off1_m_animationTransformsIn[offsetof(hkl_t1, m_animationTransformsIn) == 0 ? 1 : -1];
typedef char hkl_off1_m_maxTransformTrackIndex[offsetof(hkl_t1, m_maxTransformTrackIndex) == 8 ? 1 : -1];
typedef char hkl_off1_m_numBones[offsetof(hkl_t1, m_numBones) == 12 ? 1 : -1];
typedef char hkl_off1_m_numPartitionIndices[offsetof(hkl_t1, m_numPartitionIndices) == 16 ? 1 : -1];
typedef char hkl_off1_m_masterWeight[offsetof(hkl_t1, m_masterWeight) == 20 ? 1 : -1];
typedef char hkl_off1_m_perBoneWeights[offsetof(hkl_t1, m_perBoneWeights) == 24 ? 1 : -1];
typedef char hkl_off1_m_trackToBoneMapping[offsetof(hkl_t1, m_trackToBoneMapping) == 32 ? 1 : -1];
typedef char hkl_off1_m_partitionIndices[offsetof(hkl_t1, m_partitionIndices) == 40 ? 1 : -1];
typedef char hkl_off1_m_skeletonPartitions[offsetof(hkl_t1, m_skeletonPartitions) == 48 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 0 ? 1 : -1];
typedef char hkl_off2_m_startBoneIndex[offsetof(hkl_t2, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off2_m_numBones[offsetof(hkl_t2, m_numBones) == 10 ? 1 : -1];
typedef hkaSkeleton hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 136 ? 1 : -1];
typedef char hkl_off3_m_name[offsetof(hkl_t3, m_name) == 16 ? 1 : -1];
typedef char hkl_off3_m_parentIndices[offsetof(hkl_t3, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off3_m_bones[offsetof(hkl_t3, m_bones) == 40 ? 1 : -1];
typedef char hkl_off3_m_referencePose[offsetof(hkl_t3, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off3_m_referenceFloats[offsetof(hkl_t3, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off3_m_floatSlots[offsetof(hkl_t3, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off3_m_localFrames[offsetof(hkl_t3, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off3_m_partitions[offsetof(hkl_t3, m_partitions) == 120 ? 1 : -1];

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h & hkMonitorStream.inl
class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { if (getEnd() < getCapacityMinus16()) { return true; } return false; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

void hkaSampleAndCombineUtils::blendNormal(hkaSampleAndCombineUtils::TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, float* accumulatedPerBoneWeightsInOut)
{
    hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
    if (_timerStreamPtr->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr->getEnd());
        h->m_commandAndMonitor = "TtBlendNormal";
        h->setTime();
        _timerStreamPtr->setEnd(reinterpret_cast<char*>(h + 1));
    }
    hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

    if (paramsIn.m_partitionIndices)
    {
        int p;
        int i = 0;
        for (p = 0; p < paramsIn.m_numPartitionIndices; p++)
        {
            const hkaSkeleton::Partition& part = paramsIn.m_skeletonPartitions[paramsIn.m_partitionIndices[p]];
            for (int b = part.m_startBoneIndex; b <= part.getEndBoneIndex(); i++, b++)
            {
                hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                accumulationPoseInOut[b].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[b]);
                aw.add(weight);
                aw.store<1>(&accumulatedPerBoneWeightsInOut[b]);
            }
        }
    }
    else
    {
        const __int64 n = paramsIn.m_maxTransformTrackIndex;
        if (paramsIn.m_trackToBoneMapping)
        {
            for (__int64 i = 0; i <= n; i++)
            {
                hkInt16 bone = paramsIn.m_trackToBoneMapping[i];
                if (bone >= 0 && (hkUint16)bone < paramsIn.m_numBones)
                {
                    hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                    weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                    accumulationPoseInOut[bone].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                    hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[bone]);
                    aw.add(weight);
                    aw.store<1>(&accumulatedPerBoneWeightsInOut[bone]);
                }
            }
        }
        else
        {
            int ib = 0;
            for (__int64 i = 0; i <= n; ib++, i++)
            {
                hkSimdFloat32 weight; weight.load<1>(&paramsIn.m_masterWeight);
                weight.mul(paramsIn.m_perBoneWeights ? (hkSimdFloat32::fromUint8(paramsIn.m_perBoneWeights[i]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                accumulationPoseInOut[i].blendAddMul(paramsIn.m_animationTransformsIn[i], weight);
                if (accumulatedPerBoneWeightsInOut)
                {
                    hkSimdFloat32 aw; aw.load<1>(&accumulatedPerBoneWeightsInOut[ib]);
                    aw.add(weight);
                    aw.store<1>(&accumulatedPerBoneWeightsInOut[ib]);
                }
            }
        }
    }
}

}   // namespace ns_hkaSampleAndCombineUtils_blendNormal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141889350  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:156
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSampleAndCombineUtils_blendAdditive {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;

        __forceinline void setTime()
        {
            hkUint64 ticks = __rdtsc();
            m_time0 = hkUint32(ticks);
        }
    };

    static __forceinline hkMonitorStream& getInstance() { return *hkMonitorStream__m_instance.getData(); }
    __forceinline hkBool memoryAvailable() { return m_end < m_capacityMinusReserve; }
    __forceinline char* getEnd() { return m_end; }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusReserve;
    hkBool m_isBufferAllocatedOnTheHeap;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkUint16 m_numBones;

        __forceinline hkInt16 getEndBoneIndex() const { return hkInt16(m_startBoneIndex + m_numBones - 1); }
    };
};

class hkaAnimationBinding
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2,
    };
};

class hkaAdditiveAnimationUtility
{
public:
    static void __cdecl applyAdditiveTransform(const hkQsTransformf& reference, const hkQsTransformf& additive, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& result);
};

class hkaSampleAndCombineUtils
{
public:
    struct TransformBlendParameters
    {
        const hkQsTransformf* m_animationTransformsIn;
        int m_maxTransformTrackIndex;
        int m_numBones;
        int m_numPartitionIndices;
        float m_masterWeight;
        const hkUint8* m_perBoneWeights;
        const hkInt16* m_trackToBoneMapping;
        const hkInt16* m_partitionIndices;
        const hkaSkeleton::Partition* m_skeletonPartitions;
    };

    static void __cdecl blendAdditive(TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, hkaAnimationBinding::BlendHint blendHint);
};

static __forceinline hkSimdFloat32 boneWeight(const hkaSampleAndCombineUtils::TransformBlendParameters& params, int trackIdx)
{
    // Q14: in-place mul of the master weight keeps the product in the master weight's register
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(params.m_masterWeight);
    weight.mul(params.m_perBoneWeights
        ? hkSimdFloat32::fromUint8(params.m_perBoneWeights[trackIdx]) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>()
        : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    return weight;
}

// src: PC_PDB_2019 0x141889350
void hkaSampleAndCombineUtils::blendAdditive(TransformBlendParameters& paramsIn, hkQsTransformf* accumulationPoseInOut, hkaAnimationBinding::BlendHint blendHint)
{
    hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
    if (monitorStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
        command->m_commandAndMonitor = "TtBlendAdditive";
        command->setTime();
        monitorStream.setEnd(reinterpret_cast<char*>(command + 1));
    }

    const int maxTrackIdx = paramsIn.m_maxTransformTrackIndex;

    // Q14: the partition branch is chosen by the partition index list, not by the partition array
    if (paramsIn.m_partitionIndices)
    {
        int trackIdx = 0;
        for (int p = 0; p < paramsIn.m_numPartitionIndices; ++p)
        {
            const hkaSkeleton::Partition& partition = paramsIn.m_skeletonPartitions[paramsIn.m_partitionIndices[p]];
            for (int boneIdx = partition.m_startBoneIndex; boneIdx <= partition.getEndBoneIndex(); ++boneIdx, ++trackIdx)
            {
                hkQsTransformf additiveResult;
                const hkSimdFloat32 weight = boneWeight(paramsIn, trackIdx);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[boneIdx], paramsIn.m_animationTransformsIn[trackIdx], blendHint, additiveResult);
                accumulationPoseInOut[boneIdx].setInterpolate4(accumulationPoseInOut[boneIdx], additiveResult, weight);
            }
        }
    }
    else if (paramsIn.m_trackToBoneMapping)
    {
        for (int t = 0; t <= maxTrackIdx; ++t)
        {
            // Q14: declared per track, before the bone test, for the load order after the call
            hkQsTransformf additiveResult;
            const hkInt16 boneIdx = paramsIn.m_trackToBoneMapping[t];
            if (boneIdx >= 0 && hkUint16(boneIdx) < paramsIn.m_numBones)
            {
                const hkSimdFloat32 weight = boneWeight(paramsIn, t);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[boneIdx], paramsIn.m_animationTransformsIn[t], blendHint, additiveResult);
                accumulationPoseInOut[boneIdx].setInterpolate4(accumulationPoseInOut[boneIdx], additiveResult, weight);
            }
        }
    }
    else
    {
        for (int t = 0; t <= maxTrackIdx; ++t)
        {
            if (t >= 0 && hkUint16(t) < paramsIn.m_numBones)
            {
                hkQsTransformf additiveResult;
                const hkSimdFloat32 weight = boneWeight(paramsIn, t);
                hkaAdditiveAnimationUtility::applyAdditiveTransform(accumulationPoseInOut[t], paramsIn.m_animationTransformsIn[t], blendHint, additiveResult);
                accumulationPoseInOut[t].setInterpolate4(accumulationPoseInOut[t], additiveResult, weight);
            }
        }
    }

    if (monitorStream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* command = reinterpret_cast<hkMonitorStream::TimerCommand*>(monitorStream.getEnd());
        command->m_commandAndMonitor = "Et";
        command->setTime();
        monitorStream.setEnd(reinterpret_cast<char*>(command + 1));
    }
}
}   // namespace ns_hkaSampleAndCombineUtils_blendAdditive
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141889910  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:94
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaSampleAndCombineUtils_blendNormalFloat {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


static __forceinline hkSimdFloat32 trackWeightFromUint8(const hkUint8& w)
{
    hkSimdFloat32 r;
    r.setFromUint8(w);
    r.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
    return r;
}

class hkaSampleAndCombineUtils {
public:
    struct FloatBlendParameters {
        const float* m_floatTracksIn;
        int m_maxFloatTrackIndex;
        int m_numFloatSlots;
        float m_masterWeight;
        const unsigned char* m_perFloatTrackWeights;
        const short* m_floatTrackToFloatSlotMapping;
    };
    static void blendNormalFloat(FloatBlendParameters& params, float* accumulationInOut, float* accumulatedWeightsInOut);
};

// src: PC_PDB_2019 0x141889910
void hkaSampleAndCombineUtils::blendNormalFloat(FloatBlendParameters& paramsIn, float* accumulationInOut, float* accumulatedWeightsInOut)
{
    const int maxIndex = paramsIn.m_maxFloatTrackIndex;
    if (paramsIn.m_floatTrackToFloatSlotMapping) {
        for (int i = 0; i <= maxIndex; i++) {
            const short slot = paramsIn.m_floatTrackToFloatSlotMapping[i];
            if (slot >= 0 && (hkUint16)slot < paramsIn.m_numFloatSlots) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(paramsIn.m_masterWeight);
    weight.mul(paramsIn.m_perFloatTrackWeights ? trackWeightFromUint8(paramsIn.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
                hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[slot]);
                hkSimdFloat32 value; value.load<1>(&paramsIn.m_floatTracksIn[i]);
                acc.setAddMul(acc, value, weight);
                acc.store<1>(&accumulationInOut[slot]);
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[slot]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[slot]);
            }
        }
    } else {
        for (int i = 0; i <= maxIndex; i++) {
    hkSimdFloat32 weight = hkSimdFloat32::fromFloat(paramsIn.m_masterWeight);
    weight.mul(paramsIn.m_perFloatTrackWeights ? trackWeightFromUint8(paramsIn.m_perFloatTrackWeights[i]) : hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            hkSimdFloat32 acc; acc.load<1>(&accumulationInOut[i]);
            hkSimdFloat32 value; value.load<1>(&paramsIn.m_floatTracksIn[i]);
            acc.setAddMul(acc, value, weight);
            acc.store<1>(&accumulationInOut[i]);
            if (accumulatedWeightsInOut) {
                hkSimdFloat32 accWeight; accWeight.load<1>(&accumulatedWeightsInOut[i]);
                accWeight.add(weight);
                accWeight.store<1>(&accumulatedWeightsInOut[i]);
            }
        }
    }
}
}   // namespace ns_hkaSampleAndCombineUtils_blendNormalFloat
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141889ac0  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:238
namespace ns_hkaSampleAndCombineUtils_getMaxTrackIndex {
struct hkBool { char m_bool; };

class hkaSampleAndCombineUtils
{
public:
    static int getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions);
};

// src: PC_PDB_2019 0x141889ac0
int hkaSampleAndCombineUtils::getMaxTrackIndex(const short* trackToBoneMapping, const unsigned char* perTrackWeights, unsigned int numBones, unsigned int numTracks, hkBool hasPartitions)
{
    if (trackToBoneMapping && !hasPartitions.m_bool)
    {
        for (int i = (int)numTracks - 1; i >= 0; --i)
        {
            short bone = trackToBoneMapping[i];
            if (bone >= 0 && (unsigned int)bone < numBones && (!perTrackWeights || perTrackWeights[i] > 0))
                return i;
        }
        return -1;
    }
    return (numTracks < numBones ? numTracks : numBones) - 1;
}
}   // namespace ns_hkaSampleAndCombineUtils_getMaxTrackIndex

// @f4 0x141889b20  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:269
namespace ns_hkaSampleAndCombineUtils_scaleTranslations {
typedef const hkSimdFloat32& hkSimdFloat32Parameter;




class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms);
};

// src: PC_PDB_2019 0x141889b20
void hkaSampleAndCombineUtils::scaleTranslations(float scaleR, hkQsTransformf* poseInOut, int numTransforms)
{
    const hkSimdFloat32 s = hkSimdFloat32::fromFloat(scaleR);
    for (int i = 0; i < numTransforms; i++)
        poseInOut[i].m_translation.mul(s);
}
}   // namespace ns_hkaSampleAndCombineUtils_scaleTranslations

// @f4 0x141889b60  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:278
namespace ns_hkaSampleAndCombineUtils_copyReferencePose_hkaSkeleton {
class hkQsTransformf;
struct hkaSkeleton {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name;
    uint64_t m_parentIndices_m_data;
    uint64_t unk20;
    uint64_t m_bones_m_data;
    uint32_t m_bones_m_size;
    uint32_t m_bones_m_capacityAndFlags;
    hkQsTransformf* m_referencePose_m_data;
    uint64_t unk40;
    void* m_referenceFloats_m_data;
    uint64_t unk50;
    uint64_t m_floatSlots_m_data;
    uint32_t m_floatSlots_m_size;
};

void hkaSampleAndCombineUtils_copyReferencePose_uint(void* a, void* b, void* c, uint32_t d, void* e, uint32_t f);

void hkaSampleAndCombineUtils_copyReferencePose_hkaSkeleton(hkQsTransformf* bonesOut, void* floatsOut, const hkaSkeleton* skeleton)
{
    uint32_t f = skeleton->m_floatSlots_m_size;
    uint32_t d = skeleton->m_bones_m_size;
    void* e = skeleton->m_referenceFloats_m_data;
    void* c = skeleton->m_referencePose_m_data;

    hkaSampleAndCombineUtils_copyReferencePose_uint(bonesOut, floatsOut, c, d, e, f);
}
}   // namespace ns_hkaSampleAndCombineUtils_copyReferencePose_hkaSkeleton

// @f4 0x141889b90  Havok/animation/animation/playback/utilities/hkaSampleAndCombineUtils.cpp:287
class hkaSampleAndCombineUtils
{
public:
    static void copyReferencePose(hkQsTransformf* pose, float* floats, const hkQsTransformf* referencePose,
                                  unsigned int numBones, const float* referenceFloats, unsigned int numFloats);
};

// src: PC_PDB_2019 0x141889b90
void hkaSampleAndCombineUtils::copyReferencePose(hkQsTransformf* pose, float* floats,
                                               const hkQsTransformf* referencePose, unsigned int numBones,
                                               const float* referenceFloats, unsigned int numFloats)
{
    hkString::memCpy16(pose, referencePose, static_cast<int>(numBones * (sizeof(hkQsTransformf) / 16)));
    hkString::memCpy4(floats, referenceFloats, static_cast<int>(numFloats));
}

// @f4 0x141889bf0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_unsigned_int_unsigned_int_hkaSampleAndCombineUtils(int apArg1, int apArg2)
{
    return ((unsigned int)apArg1 < (unsigned int)apArg2 ? apArg1 : apArg2);
}

// @f4 0x141889c00  Havok/common/base/container/array/hkarray.inl:480
namespace ns_hkArrayBase_float_begin {
// src: PC_PDB_2019 0x141889c00  hkArrayBase<float>::begin
struct hkArrayBase
{
    float* data;              // 0x00
    const float* begin() const;
};

const float* hkArrayBase::begin() const
{
    return data;
}
}   // namespace ns_hkArrayBase_float_begin

// @f4 0x141889c10  Havok/common/base/math/vector/hkSimdFloat32.inl:31
__m128* hkSimdFloat32_fromUint8(__m128* result, const uint8_t* value)
{
    int v = *value;
    __m128 x = _mm_cvtsi32_ss(_mm_setzero_ps(), v);
    *result = _mm_shuffle_ps(x, x, 0);
    return result;
}
