// Functions of Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaAnimation.h"

// @f4 0x1419ad250  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:263
// src: Havok 2014.1.0 SDK, Common/Base/Math/QsTransform/hkQsTransformf.h and the
// container/memory headers in hkPlanarPrelude.h (hkQsTransformf, hkVector4f,
// hkQuaternionf, hkArray, hkLifoAllocator, hkMemoryRouter, hkString::memSet,
// hkAllocateStack, hkDeallocateStack).
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/Control/Default/hkaDefaultAnimationControl.h
// (hkaDefaultAnimationControlMapperData layout) and .../Control/hkaAnimationControl.h
// (hkaAnimationControl m_localTime, getFutureTime).
// src: PC_PDB_2019 0x1419ad250 (function name)


// stand-in for the SDK's hkLocalBuffer (Common/Base/Container/LocalArray/hkLocalBuffer.h), shaped on its
// source (count kept as a member, stack allocation in the constructor, stack free in the destructor); not verified
template <typename T>
class hkFixedArray
{
public:
    T* m_data;
    int m_size;
    inline T* begin() { return m_data; }
    inline T& operator[](int i) { return m_data[i]; }
};
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int n, const char* name = 0)
    {
        this->m_data = hkAllocateStack<T>(n, name);
        this->m_size = n;
    }
    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(this->m_data, this->m_size);
    }
};

class hkaDefaultAnimationControlMapperData;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkaMirroredSkeleton;
class hkbClipGeneratorUtils;

class hkaAnimationBinding
{
public:
    // src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };

    uint64_t unk00;

    uint64_t unk08;
    hkStringPtr m_originalSkeletonName;
    hkRefPtr<hkaAnimation> m_animation;
    hkArray<short, hkContainerHeapAllocator> m_transformTrackToBoneIndices;
    hkArray<short, hkContainerHeapAllocator> m_floatTrackToFloatSlotIndices;
    hkArray<short, hkContainerHeapAllocator> m_partitionIndices;
    uint64_t unk50;
};


class hkaDefaultAnimationControl
{
public:
    virtual void unknownVirtual000();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    // slot 5 (+0x28): src: PC_PDB_2019 (callee signature in the pack facts)
    virtual void getFutureTime(float stepDelta, float& localTimeOut, int& loopsOut) const;

    uint64_t unk08;
    float m_localTime;
    uint32_t m_weight;
    uint64_t m_transformTrackWeights_m_data;
    uint64_t unk20;
    uint64_t m_floatTrackWeights_m_data;
    uint64_t unk30;
    hkaAnimationBinding* m_binding;
    uint64_t m_listeners_m_data;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t m_masterWeight;
    float m_playbackSpeed;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint32_t m_easeStatus;
    float m_cropStartAmountLocalTime;
};

class hkaSkeleton
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_name_m_stringAndFlag;
    uint64_t m_parentIndices_m_data;
    uint64_t unk20;
    uint64_t m_bones_m_data;
    uint64_t unk30;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    uint64_t m_floatSlots_m_data;
    uint64_t unk60;
    uint64_t m_localFrames_m_data;
    uint64_t unk70;
    uint64_t m_partitions_m_data;
    uint64_t unk80;
};

class hkaSkeletonMapper
{
public:
    uint64_t unk00;
    uint64_t unk08;
    const hkaSkeleton* m_skeletonA;
    const hkaSkeleton* m_skeletonB;
    hkArray<short, hkContainerHeapAllocator> m_partitionMap;
    uint64_t m_mapping_m_simpleMappingPartitionRanges_m_data;
    uint64_t unk38;
    uint64_t m_mapping_m_chainMappingPartitionRanges_m_data;
    uint64_t unk48;
    uint64_t m_mapping_m_simpleMappings_m_data;
    uint64_t unk58;
    uint64_t m_mapping_m_chainMappings_m_data;
    uint64_t unk68;
    uint64_t m_mapping_m_unmappedBones_m_data;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;

    void mapPoseLocalSpace(const hkQsTransformf* tracksIn, hkQsTransformf* tracksOut,
                           const hkArray<short, hkContainerHeapAllocator>& trackToBoneIndices,
                           hkaAnimationBinding::BlendHint blendHint, bool useWeightHints,
                           const float* boneWeightsIn, float* boneWeightsOut) const;
    void mapPoseLocalSpace(const hkQsTransformf* tracksIn, hkQsTransformf* tracksOut,
                           const short* srcToDstIndices, const short* dstToSrcIndices,
                           hkaAnimationBinding::BlendHint blendHint,
                           const float* boneWeightsIn, float* boneWeightsOut) const;
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/Control/Default/hkaDefaultAnimationControl.h
class hkaDefaultAnimationControlMapperData
{
public:
    uint64_t unk00;
    uint64_t unk08;
    const hkaSkeletonMapper* m_mapper;
    hkArray<short, hkContainerHeapAllocator> m_srcBoneToTrackIndices;
    hkArray<short, hkContainerHeapAllocator> m_dstBoneToTrackIndices;
    hkArray<short, hkContainerHeapAllocator> m_dstTrackToBoneIndices;
};

class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask;
    short m_numBones;
    short m_numMaxPartitions;
    uint64_t unk28;
    uint64_t unk30;
};

class hkbClipGenerator
{
public:
    struct Echo
    {
        float m_offsetLocalTime;
        float m_weight;
        float m_dwdt;
        uint32_t unk0c;
    };

    uint64_t unk00;

    uint64_t unk08;

    uint64_t m_variableBindingSet_m_pntr;

    uint64_t m_cachedBindables_m_data;

    uint64_t unk20;

    uint64_t unk28;

    uint64_t m_userData;

    uint64_t m_name_m_stringAndFlag;

    uint64_t unk40;

    uint64_t m_nodeInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    uint64_t m_animationBundleName_m_stringAndFlag;
    uint64_t m_animationName_m_stringAndFlag;
    uint64_t m_triggers_m_pntr;
    unsigned int m_userPartitionMask;
    uint32_t m_cropStartAmountLocalTime;
    uint64_t unka8;
    uint64_t unkb0;
    uint32_t m_userControlledTimeFraction;
    uint16_t m_animationBindingIndex;
    signed char m_mode;
    signed char m_flags;
    uint64_t m_animDatas_m_data;
    uint64_t unkc8;
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;
    uint64_t m_originalTriggers_m_pntr;
    hkaDefaultAnimationControlMapperData* m_mapperData;
    uint64_t m_binding;
    uint64_t unkf0;
    uint64_t unkf8;
    hkQsTransformf m_extractedMotion;
    hkArray<Echo, hkContainerHeapAllocator> m_echos;
    float m_localTime;
    uint32_t m_time;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;

private:
    friend class hkbClipGeneratorUtils;
    void computeBeginAndEndLocalTime(const float timeOffset, float& beginLocalTime, float& beginAnimLocalTime,
                                     float& endLocalAndAnimTime, int& loops, bool& endOfClip) const;
    void computeMotion(const hkaMirroredSkeleton* mirroredSkeleton, const float characterScale,
                       const float beginAnimLocalTime, const float endLocalAndAnimTime, const int loops,
                       hkQsTransformf& offsetMotion) const;
};

// Layout unproven beyond the offsets this function touches (see note): the track
// infos sit in a row of 0x10-byte entries starting at +0x10 in Tracks.
class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        struct TrackInfo
        {
            short unknown000;
            short m_numData;
            short m_offset;
            float m_weight;
            unsigned char m_flags;
            uint8_t unk0d;
            uint16_t unk0e;
        };

        uint32_t unk00;
        int m_numTracks;
        uint64_t unk08;
        TrackInfo m_trackInfos[6];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;

    // stand-in inline accessors for the generator output's track headers (pose, world-from-model,
    // extracted motion, partition info), written in the SDK's accessor style; layouts inferred from use
    bool trackExists(int track) const
    {
        return track < m_tracks->m_numTracks && (m_tracks->m_trackInfos[track].m_flags & 0x10) == 0;
    }

    hkQsTransformf& accessWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackInfos[0].m_offset);
    }

    int getNumPoseLocal() const
    {
        return trackExists(2) ? m_tracks->m_trackInfos[2].m_numData : 0;
    }

    hkQsTransformf* accessPoseLocal()
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackInfos[2].m_offset);
    }

    hkbGeneratorPartitionInfo* accessPartitionInfo()
    {
        hkQsTransformf* poseLocal = accessPoseLocal();
        const int numBoneWeights = trackExists(2) ? m_tracks->m_trackInfos[2].m_numData + 1 : 0;
        return reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<char*>(poseLocal + m_tracks->m_trackInfos[2].m_numData) +
                                                            ((numBoneWeights + 3) & ~3) * sizeof(float));
    }

    hkQsTransformf& accessExtractedMotion()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackInfos[1].m_offset);
    }
};

class hkaPartitionedAnimationUtility
{
public:
    static short getNumMappedPartitionBones(const short* boneToPartitionIndices, const short* partitionIndices,
                                            int numPartitionIndices, const hkaSkeleton* skeleton);
    static void getMappedPartitionIndices(const short* boneToPartitionIndices, const short* partitionIndices,
                                          int numPartitionIndices, const hkaSkeleton* skeleton, short* mappedIndices);
    static void setPartitionPoseToReference(const hkaSkeleton* skeleton, const short* partitionIndices,
                                            int numPartitionIndices, hkQsTransformf* poseOut);
};

class hkaSampleAndCombineUtils
{
public:
    static void scaleTranslations(float scale, hkQsTransformf* tracks, int numTracks);
};

class hkbGeneratorOutputUtils
{
public:
    static void forceDensePose(hkbGeneratorOutput& output, const hkQsTransformf* referencePose);
};

class hkbClipGeneratorUtils
{
public:
    static void decompressAnimation(const hkbClipGenerator& clip, int trackIndex, float localTime,
                                    const hkQsTransformf* referencePose, const float* referenceFloats,
                                    int numTransformTracks, int numFloatTracks,
                                    hkQsTransformf* transformTracksOut, float* floatTracksOut);
    static void generateWeightedFloatSlots(int numFloatTracks, float* floatTracks, int numOutputFloats,
                                           const hkaAnimationBinding& binding, float weight, float* outputFloats);
    static void blendInFloatSlots(int numFloatTracks, float* floatTracks, int numOutputFloats,
                                  const hkaAnimationBinding& binding, float weight, float* outputFloats);
    static void applyUserPartitions(const hkbClipGenerator& clip, const hkaSkeleton* animationSkeleton,
                                    hkbGeneratorOutput& output);
    static void convertTrackPoseToBonePose(int numTracks, hkQsTransformf* tracks, hkbGeneratorOutput& output,
                                           const hkArray<short, hkContainerHeapAllocator>& trackToBoneIndices,
                                           const short* partitionIndices, const short numPartitionIndices,
                                           const hkaDefaultAnimationControlMapperData* mapperData,
                                           const hkQsTransformf* referencePose, bool isAdditive,
                                           const hkaSkeleton* animationSkeleton,
                                           const hkaMirroredSkeleton* mirroredSkeleton,
                                           const hkbGeneratorPartitionInfo& partitionInfo, bool setBoneWeights);
    // src: PC_PDB_2019 0x1419ad250
    static void generateInternal(const hkbClipGenerator& clip, const hkaAnimationBinding& binding, float timeOffset,
                                 const hkQsTransformf& oldWorldFromModel, const hkaMirroredSkeleton* mirroredSkeleton,
                                 float characterScale, const hkaSkeleton* animationSkeleton, int numTransformTracks,
                                 int numFloatTracks, hkaAnimationBinding::BlendHint blendHint,
                                 hkbGeneratorOutput& output);
};

// Q14: Reconstruct the unscaled pose product with the quaternion imaginary
// component copied by value and the projection computed via setDot. Operations follow the Havok transform helpers.
__forceinline void composeMotion(hkQsTransformf& world, const hkQsTransformf& oldWorld,
                          const hkQsTransformf& motion)
{
    const hkQuaternionf& quat = oldWorld.m_rotation;
    const hkVector4f& direction = motion.m_translation;
    const hkVector4f imag = quat.getImag();
    hkSimdFloat32 projection; projection.setDot<3>(imag, direction);
    const hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    const hkSimdFloat32 factor = qreal * qreal - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f rotated;
    rotated.setMul(direction, factor);
    rotated.addMul(imag, projection);
    hkVector4f cross;
    cross.setCross(imag, direction);
    rotated.addMul(cross, qreal);
    rotated.add(rotated);
    world.m_translation.setAdd(oldWorld.m_translation, rotated);
    world.m_rotation.setMul(oldWorld.m_rotation, motion.m_rotation);
    world.m_scale.setMul(oldWorld.m_scale, motion.m_scale);
}

// Q14: copy one 32-bit slot at a time, using the fixed byte distance between
// the two buffers on the Windows flat address space.
__forceinline void copyFloatSlots(float* output, const float* input, int count)
{
    const hkUint32* src = reinterpret_cast<const hkUint32*>(input);
    hkUint32* dst = reinterpret_cast<hkUint32*>(output);
    int i = 0;
    if (count > 0)
    {
        const uintptr_t bytes = reinterpret_cast<uintptr_t>(dst) - reinterpret_cast<uintptr_t>(src);
        do
        {
            *reinterpret_cast<hkUint32*>(reinterpret_cast<uintptr_t>(src) + bytes) = *src;
            ++src;
        } while (++i < count);
    }
}

// Q14: specialized unit-weight echo normalization. Use the Havok MID
// reciprocal, clamp reductions close to unity, and normalize rotation and scale.
__forceinline void getInverseWeight(hkSimdFloat32& reciprocal, hkSimdFloat32Parameter totalWeight)
{
    reciprocal.setReciprocal<HK_ACC_MID,HK_DIV_SET_ZERO>(totalWeight);
    const hkSingleFloat32 unit = g_vectorfConstants[HK_QUADREAL_1];
    const hkSingleFloat32 distance = hkMath::quadFabs(_mm_sub_ps(reciprocal.m_real, unit));
    const hkSingleFloat32 nearUnit = _mm_cmple_ps(distance, g_vectorfConstants[HK_QUADREAL_EPS]);
    reciprocal.m_real = _mm_or_ps(_mm_andnot_ps(nearUnit, _mm_load_ps(reciprocal.m_real.m128_f32)), _mm_and_ps(nearUnit, unit));
}

__forceinline void normalizeEcho(hkQsTransformf& pose, hkSimdFloat32Parameter totalWeight)
{
    const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
    hkSimdFloat32 absWeight;
    absWeight.setAbs(totalWeight);
    if (absWeight < eps)
    {
        pose.setIdentity();
        return;
    }
    hkSimdFloat32 reciprocal;
    getInverseWeight(reciprocal, totalWeight);
    pose.m_translation.mul(reciprocal);
    pose.m_scale.mul(reciprocal);
    const hkSimdFloat32 quatNorm = pose.m_rotation.m_vec.lengthSquared<4>();
    hkQuaternionf normRotation = pose.m_rotation;
    normRotation.normalize();
    pose.m_rotation.m_vec.setSelect(quatNorm.less(eps), hkVector4f::getConstant<HK_QUADREAL_0001>(), normRotation.m_vec);
    const hkSimdFloat32 scaleNorm = pose.m_scale.lengthSquared<3>();
    const hkVector4fComparison smallScale = scaleNorm.less(eps);
    pose.m_scale.setSelect(smallScale, hkVector4f::getConstant<HK_QUADREAL_1>(), pose.m_scale);
}

// src: PC_PDB_2019 0x1419ad250 (function name)
// src: PDB 1.10.155 (parameter and local names)
void hkbClipGeneratorUtils::generateInternal(const hkbClipGenerator& clip, const hkaAnimationBinding& binding,
                                             float timeOffset, const hkQsTransformf& oldWorldFromModel,
                                             const hkaMirroredSkeleton* mirroredSkeleton, float characterScale,
                                             const hkaSkeleton* animationSkeleton, int numTransformTracks,
                                             int numFloatTracks, hkaAnimationBinding::BlendHint blendHint,
                                             hkbGeneratorOutput& output)
{
    hkQsTransformf offsetMotion;
    float localTime = clip.m_localTime;
    // the character scale held as the SDK's four-lane value

    if (timeOffset > 0.0f)
    {
        // the time outputs are declared inside the branch that uses them
        float beginLocalTime;
        float beginAnimLocalTime;
        float endLocalAndAnimTime;
        int loops;
        bool endOfClip;
        clip.computeBeginAndEndLocalTime(timeOffset, beginLocalTime, beginAnimLocalTime, endLocalAndAnimTime, loops, endOfClip);
        // the computed motion goes into a temporary and is then copied into offsetMotion
        hkQsTransformf motion;
        clip.computeMotion(mirroredSkeleton, characterScale, beginAnimLocalTime, endLocalAndAnimTime, loops, motion);
        localTime = endLocalAndAnimTime;
        offsetMotion = motion;
        clip.m_animationControl->m_localTime = localTime;
    }
    else
    {
        offsetMotion = clip.m_extractedMotion;
    }

    hkQsTransformf& worldFromModel = output.accessWorldFromModel();
    composeMotion(worldFromModel, oldWorldFromModel, offsetMotion);
    output.m_tracks->m_trackInfos[0].m_weight = 1.0f;
    if (output.trackExists(1))
    {
        output.accessExtractedMotion() = offsetMotion;
        output.m_tracks->m_trackInfos[1].m_weight = 1.0f;
    }

    if (output.getNumPoseLocal() == 0)
        return;

    float* outputFloats = 0;
    int numOutputFloats = 0;
    const float* referenceFloats = animationSkeleton->m_referenceFloats.begin();
    const hkQsTransformf* referencePose = animationSkeleton->m_referencePose.begin();
    if (output.trackExists(5))
    {
        numOutputFloats = output.m_tracks->m_trackInfos[5].m_numData;
        outputFloats = reinterpret_cast<float*>(reinterpret_cast<char*>(output.m_tracks) + output.m_tracks->m_trackInfos[5].m_offset);
        if (numOutputFloats > 0)
        {
            copyFloatSlots(outputFloats, referenceFloats, numOutputFloats * sizeof(float) / sizeof(hkUint32));
            output.m_tracks->m_trackInfos[5].m_weight = 1.0f;
        }
    }

    hkLocalBuffer<hkQsTransformf> transformTracks((numTransformTracks + 3) & ~3);
    hkLocalBuffer<float> floatTracks((numFloatTracks + 3) & ~3);

    if (clip.m_echos.getSize() == 0)
    {
        decompressAnimation(clip, 0, localTime, referencePose, referenceFloats, numTransformTracks, numFloatTracks,
                            transformTracks.begin(), floatTracks.begin());
        if (numOutputFloats > 0)
            generateWeightedFloatSlots(numFloatTracks, floatTracks.begin(), numOutputFloats, binding, 1.0f, outputFloats);
    }
    else
    {
        hkString::memSet(transformTracks.begin(), 0, numTransformTracks * sizeof(hkQsTransformf));
        float totalWeight = 0.0f;
        for (int echoIndex = 0; echoIndex < clip.m_echos.getSize() + 1; ++echoIndex)
        {
            hkLocalBuffer<hkQsTransformf> echoTracks(numTransformTracks);
            const bool isMainTrack = echoIndex == clip.m_echos.getSize();
            const float weight = isMainTrack ? 1.0f - totalWeight : clip.m_echos[echoIndex].m_weight;
            totalWeight += echoIndex < clip.m_echos.getSize() ? weight : 0.0f;
            const float echoTime = isMainTrack ? 0.0f : clip.m_echos[echoIndex].m_offsetLocalTime;

            float futureTime;
            int futureLoops;
            float savedPlaybackSpeed = clip.m_animationControl->m_playbackSpeed;
            clip.m_animationControl->m_playbackSpeed = 1.0f;
            clip.m_animationControl->getFutureTime(echoTime, futureTime, futureLoops);
            clip.m_animationControl->m_playbackSpeed = savedPlaybackSpeed;
            if (clip.m_mode == 0 && futureLoops != 0)
                futureTime = clip.m_animationControl->m_binding->m_animation.val()->m_duration + clip.m_animationControl->m_cropStartAmountLocalTime;

            decompressAnimation(clip, echoIndex, futureTime, referencePose, referenceFloats, numTransformTracks, numFloatTracks,
                                echoTracks.begin(), floatTracks.begin());
            for (short i = 0; i < numTransformTracks; ++i)
                transformTracks[i].blendAddMul(echoTracks[i], weight);
            if (numOutputFloats > 0)
            {
                if (echoIndex == 0)
                    generateWeightedFloatSlots(numFloatTracks, floatTracks.begin(), numOutputFloats, binding, weight, outputFloats);
                else
                    blendInFloatSlots(numFloatTracks, floatTracks.begin(), numOutputFloats, binding, weight, outputFloats);
            }
        }

        for (short i = 0; i < numTransformTracks; ++i)
            normalizeEcho(transformTracks[i], hkSimdFloat32(1.0f));
    }

    const hkArray<short, hkContainerHeapAllocator>& bindingPartitionIndices = binding.m_partitionIndices;
    short numPartitionIndices = (short)binding.m_partitionIndices.getSize();
    hkLocalBuffer<short> partitionIndices(numPartitionIndices);
    hkQsTransformf* mappedTracks;
    int numMappedTracks = numTransformTracks;
    const hkaDefaultAnimationControlMapperData* mapperDataInit = clip.m_mapperData;
    if (mapperDataInit == 0)
    {
        mappedTracks = transformTracks.begin();
    }
    else
    {
        bool usePartitions = clip.m_partitionInfo.m_numMaxPartitions > 0 && numPartitionIndices > 0;
        const hkaSkeletonMapper* mapper = mapperDataInit->m_mapper;
        if (!usePartitions)
        {
            numMappedTracks = mapperDataInit->m_dstTrackToBoneIndices.getSize();
        }
        else
        {
            numMappedTracks = hkaPartitionedAnimationUtility::getNumMappedPartitionBones(
                mapper->m_partitionMap.begin(), bindingPartitionIndices.begin(), numPartitionIndices, mapper->m_skeletonB);
        }
        mappedTracks = hkAllocateStack<hkQsTransformf>(numMappedTracks);
        const hkaSkeleton* skeletonB = mapper->m_skeletonB;
        if (usePartitions)
        {
            hkaPartitionedAnimationUtility::getMappedPartitionIndices(mapper->m_partitionMap.begin(), bindingPartitionIndices.begin(),
                                                                      bindingPartitionIndices.getSize(), skeletonB,
                                                                      partitionIndices.begin());
            hkaPartitionedAnimationUtility::setPartitionPoseToReference(mapper->m_skeletonB, partitionIndices.begin(), numPartitionIndices,
                                                                        mappedTracks);
            mapper->mapPoseLocalSpace(transformTracks.begin(), mappedTracks, bindingPartitionIndices, blendHint, false, 0, 0);
        }
        else
        {
            for (short i = 0; i < numMappedTracks; ++i)
                mappedTracks[i] = skeletonB->m_referencePose.begin()[mapperDataInit->m_dstTrackToBoneIndices.begin()[i]];
            mapper->mapPoseLocalSpace(transformTracks.begin(), mappedTracks, clip.m_mapperData->m_srcBoneToTrackIndices.begin(),
                                      clip.m_mapperData->m_dstBoneToTrackIndices.begin(), blendHint, 0, 0);
        }
    }

    if (output.trackExists(2))
    {
        const int numPose = output.getNumPoseLocal();
        hkQsTransformf* pose = output.accessPoseLocal();
        hkString::memSet16(pose, &hkVector4f::getZero(), numPose * sizeof(hkQsTransformf) / 16);
        int numBoneWeights = output.trackExists(2) ? output.m_tracks->m_trackInfos[2].m_numData + 1 : 0;
        hkString::memSet4(output.accessPoseLocal() + output.m_tracks->m_trackInfos[2].m_numData, 0,
                          numBoneWeights * sizeof(float) / sizeof(hkUint32));
    }

    const hkaDefaultAnimationControlMapperData* mapperData = clip.m_mapperData;
    const short* partitionIndicesToUse = mapperData == 0 ? bindingPartitionIndices.begin() : partitionIndices.begin();
    const hkArray<short, hkContainerHeapAllocator>& trackToBoneIndices =
        mapperData == 0 ? binding.m_transformTrackToBoneIndices : mapperData->m_dstTrackToBoneIndices;
    const bool isAdditive = blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED || blendHint == hkaAnimationBinding::ADDITIVE;
    convertTrackPoseToBonePose(numMappedTracks, mappedTracks, output, trackToBoneIndices,
                               partitionIndicesToUse, numPartitionIndices,
                               mapperData, referencePose, isAdditive, animationSkeleton, mirroredSkeleton,
                               clip.m_partitionInfo, true);
    if (clip.m_userPartitionMask > 0 && output.getNumPoseLocal() > 0)
        applyUserPartitions(clip, animationSkeleton, output);

    if (clip.m_mapperData != 0)
        hkDeallocateStack<hkQsTransformf>(mappedTracks, numMappedTracks);

    if (output.trackExists(2))
    {
        hkQsTransformf* poseLocal = output.accessPoseLocal();
        hkaSampleAndCombineUtils::scaleTranslations(characterScale, poseLocal, output.m_tracks->m_trackInfos[2].m_numData);
        if (!isAdditive)
        {
            const hkbGeneratorPartitionInfo* partitionInfo = output.accessPartitionInfo();
            if (partitionInfo->m_numMaxPartitions <= 0 || (partitionInfo->m_boneMask[0] & 1) != 0)
                poseLocal->m_scale.mul(characterScale);
        }
    }

    if ((clip.m_flags & 8) != 0)
        hkbGeneratorOutputUtils::forceDensePose(output, isAdditive ? 0 : referencePose);

    output.m_tracks->m_trackInfos[2].m_weight = 1.0f;
    if (isAdditive)
    {
        signed char poseAdditiveFlag = blendHint == hkaAnimationBinding::ADDITIVE ? 1 : 2;
        if ((poseAdditiveFlag == 2) ^ (poseAdditiveFlag == 1))
            output.m_tracks->m_trackInfos[2].m_flags |= (unsigned char)poseAdditiveFlag;
    }
}
