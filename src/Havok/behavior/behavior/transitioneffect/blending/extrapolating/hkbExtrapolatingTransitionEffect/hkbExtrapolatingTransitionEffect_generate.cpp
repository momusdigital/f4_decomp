#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "types/hkaMirroredSkeleton.h"
#include "types/hkCriticalSection.h"

class hkaSkeleton;
class hkbNodeInfo;
class hkbCharacterData;
class hkaSkeletonMapper;
class hkbSymbolIdMap;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbAnimationBindingSet;

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGeneratorSyncInfo
{
public:
    struct SyncPoint { hkInt32 m_id; hkReal m_time; };
    struct ActiveInterval { SyncPoint m_syncPoints[2]; hkReal m_fraction; };
    SyncPoint m_syncPoints[16];
    hkReal m_duration;
    hkReal m_localTime;
    hkReal m_playbackSpeed;
    hkInt8 m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    hkReal m_nativePlaybackSpeed;
};

struct hkbGeneratorOutput::Tracks
{
    enum TrackFlags { TRACK_FLAG_DISABLED = 0x10 };
    struct TrackMasterHeader { hkInt32 m_numBytes; hkInt32 m_numTracks; hkInt8 m_unused[8]; };
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkInt8 m_type;
    };
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

class hkbGeneratorOutputAccess
{
public:
    typedef hkbGeneratorOutput::Tracks Tracks;
    enum StandardTracks { TRACK_WORLD_FROM_MODEL = 0, TRACK_EXTRACTED_MOTION = 1, TRACK_POSE = 2 };
    class ConstTrack
    {
    public:
        Tracks::TrackHeader* m_header;
        hkReal* m_data;
        __forceinline ConstTrack(Tracks::TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        __forceinline const hkReal* getDataReal() const { return m_data; }
        __forceinline int getNumData() const { return m_header->m_numData; }
    };
    class Track : public ConstTrack
    {
    public:
        __forceinline Track(Tracks::TrackHeader* header, hkReal* data) : ConstTrack(header, data) {}
        __forceinline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline hkReal* accessDataReal() { return m_data; }
    };
    static __forceinline Tracks::TrackHeader& getHeader(const hkbGeneratorOutput& output, int trackId)
    {
        return output.m_tracks->m_trackHeaders[trackId];
    }
    static __forceinline int getNumTracks(const hkbGeneratorOutput& output) { return output.m_tracks->m_masterHeader.m_numTracks; }
    static __forceinline bool trackExists(const hkbGeneratorOutput& output, int trackId)
    {
        return (getNumTracks(output) > trackId) &&
               getHeader(output, trackId).m_flags.noneIsSet(Tracks::TRACK_FLAG_DISABLED);
    }
    static __forceinline ConstTrack getTrack(const hkbGeneratorOutput& output, int trackId)
    {
        Tracks::TrackHeader* header = &getHeader(output, trackId);
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(output.m_tracks, getHeader(output, trackId).m_dataOffset));
        return ConstTrack(header, data);
    }
    static __forceinline Track accessTrack(hkbGeneratorOutput& output, int trackId)
    {
        Tracks::TrackHeader* header = &getHeader(output, trackId);
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(output.m_tracks, getHeader(output, trackId).m_dataOffset));
        return Track(header, data);
    }
    static __forceinline const hkQsTransformf* getTrackDataQsTransform(const hkbGeneratorOutput& output, int trackId)
    {
        return reinterpret_cast<const hkQsTransformf*>(hkAddByteOffsetConst(output.m_tracks, getHeader(output, trackId).m_dataOffset));
    }
    static __forceinline hkQsTransformf* accessTrackDataQsTransform(hkbGeneratorOutput& output, int trackId)
    {
        return reinterpret_cast<hkQsTransformf*>(hkAddByteOffset(output.m_tracks, getHeader(output, trackId).m_dataOffset));
    }
    static __forceinline int getNumPoseLocal(const hkbGeneratorOutput& output) { if (trackExists(output, TRACK_POSE)) return getHeader(output, TRACK_POSE).m_numData; return 0; }
    static __forceinline int getNumBoneWeights(const hkbGeneratorOutput& output) { if (trackExists(output, TRACK_POSE)) return getHeader(output, TRACK_POSE).m_numData + 1; return 0; }
    static __forceinline const hkQsTransformf& getWorldFromModel(const hkbGeneratorOutput& output) { return *getTrack(output, TRACK_WORLD_FROM_MODEL).getDataQsTransform(); }
    static __forceinline hkQsTransformf& accessWorldFromModel(hkbGeneratorOutput& output) { return *accessTrack(output, TRACK_WORLD_FROM_MODEL).accessDataQsTransform(); }
    static __forceinline const hkQsTransformf& getExtractedMotion(const hkbGeneratorOutput& output) { return *getTrack(output, TRACK_EXTRACTED_MOTION).getDataQsTransform(); }
    static __forceinline hkQsTransformf& accessExtractedMotion(hkbGeneratorOutput& output) { return *accessTrack(output, TRACK_EXTRACTED_MOTION).accessDataQsTransform(); }
    static __forceinline const hkQsTransformf* getPoseLocal(const hkbGeneratorOutput& output) { return getTrackDataQsTransform(output, TRACK_POSE); }
    static __forceinline hkQsTransformf* accessPoseLocal(hkbGeneratorOutput& output) { return accessTrackDataQsTransform(output, TRACK_POSE); }
    static __forceinline const hkReal* getBoneWeights(const hkbGeneratorOutput& output)
    {
        ConstTrack track = getTrack(output, TRACK_POSE);
        return hkAddByteOffsetConst(track.getDataReal(), track.getNumData() * sizeof(hkQsTransformf));
    }
    static __forceinline hkReal* accessBoneWeights(hkbGeneratorOutput& output)
    {
        Track track = accessTrack(output, TRACK_POSE);
        return hkAddByteOffset(track.accessDataReal(), track.getNumData() * sizeof(hkQsTransformf));
    }
    static __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo(const hkbGeneratorOutput& output)
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights(output) + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights(output)));
    }
    static __forceinline hkbGeneratorPartitionInfo& accessPartitionInfo(hkbGeneratorOutput& output)
    {
        return const_cast<hkbGeneratorPartitionInfo&>(getPartitionInfo(output));
    }
};


static __forceinline bool TrackExistsDirect(const hkbGeneratorOutput& o, int trackId)
{
    return (o.m_tracks->m_masterHeader.m_numTracks > trackId) &&
           o.m_tracks->m_trackHeaders[trackId].m_flags.noneIsSet(hkbGeneratorOutput::Tracks::TRACK_FLAG_DISABLED);
}
static __forceinline int GetNumBoneWeightsDirect(const hkbGeneratorOutput& o)
{
    if (TrackExistsDirect(o, hkbGeneratorOutputAccess::TRACK_POSE))
    {
        return o.m_tracks->m_trackHeaders[hkbGeneratorOutputAccess::TRACK_POSE].m_numData + 1;
    }
    return 0;
}
static __forceinline const hkQsTransformf* GetPoseLocalDirect(const hkbGeneratorOutput& o)
{
    return reinterpret_cast<const hkQsTransformf*>(hkAddByteOffsetConst(o.m_tracks, o.m_tracks->m_trackHeaders[hkbGeneratorOutputAccess::TRACK_POSE].m_dataOffset));
}
static __forceinline const hkReal* GetBoneWeightsDirect(const hkbGeneratorOutput& o)
{
    hkbGeneratorOutputAccess::ConstTrack track(
        &o.m_tracks->m_trackHeaders[hkbGeneratorOutputAccess::TRACK_POSE],
        reinterpret_cast<hkReal*>(hkAddByteOffset(o.m_tracks, o.m_tracks->m_trackHeaders[hkbGeneratorOutputAccess::TRACK_POSE].m_dataOffset)));
    return hkAddByteOffsetConst(track.getDataReal(), track.getNumData() * sizeof(hkQsTransformf));
}
static __forceinline const hkbGeneratorPartitionInfo& GetPartitionInfoDirect(const hkbGeneratorOutput& o)
{
    return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(GetBoneWeightsDirect(o) + HK_NEXT_MULTIPLE_OF(4, GetNumBoneWeightsDirect(o)));
}

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    const char* m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;

    __forceinline const hkQsTransformf& getWorldFromModel() const { return hkbGeneratorOutputAccess::getWorldFromModel(*m_generatorOutput); }
    __forceinline const hkbCharacterSetup* getSetup() const { return m_setup.val(); }
};

class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination);
    static void copyTrackData(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination, bool copyAllTracks);
    static void blendPoses(
        const hkaSkeleton* skeleton,
        const hkQsTransformf* poseA,
        const float* boneWeightsA,
        const hkbGeneratorPartitionInfo& partitionInfoA,
        int numBonesA,
        const hkQsTransformf* poseB,
        const float* boneWeightsB,
        const hkbGeneratorPartitionInfo& partitionInfoB,
        int numBonesB,
        float weight,
        hkQsTransformf* outputPose,
        float* outputBoneWeights,
        const hkbGeneratorPartitionInfo& outputPartitionInfo,
        int numOutputBones);
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    const char* m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbTransitionEffect : public hkbGenerator
{
public:
    hkInt8 m_selfTransitionMode;
    hkInt8 m_eventMode;
    hkInt8 m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    enum FlagBits
    {
        FLAG_NONE = 0x0,
        FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 0x1,
        FLAG_SYNC = 0x2,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL = 0x4,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION = 0x8
    };

    hkReal m_duration;
    hkReal m_toGeneratorStartTimeFraction;
    hkFlags<FlagBits, hkUint16> m_flags;
    hkInt8 m_endMode;
    hkInt8 m_blendCurve;
    hkInt16 m_alignmentBone;
    hkVector4f m_fromPos;
    hkQuaternionf m_fromRot;
    hkVector4f m_toPos;
    hkQuaternionf m_toRot;
    hkVector4f m_lastPos;
    hkQuaternionf m_lastRot;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;
    hkReal m_timeRemaining;
    hkReal m_timeInTransition;
    hkInt8 m_toGeneratorSelfTranstitionMode;
    hkBool m_initializeCharacterPose;
    hkBool m_alignThisFrame;
    hkBool m_alignmentFinished;
};

class hkbExtrapolatingTransitionEffect : public hkbBlendingTransitionEffect
{
public:
    virtual void generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const;

    hkbGeneratorSyncInfo m_fromGeneratorSyncInfo;
    mutable hkbGeneratorPartitionInfo m_fromGeneratorPartitionInfo;
    mutable hkQsTransformf m_worldFromModel;
    mutable hkQsTransformf m_motion;
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_pose;
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_additivePose;
    mutable hkArray<hkReal, hkContainerHeapAllocator> m_boneWeights;
    hkReal m_toGeneratorDuration;
    mutable hkBool m_isFromGeneratorActive;
    mutable hkBool m_gotPose;
    mutable hkBool m_gotAdditivePose;
};

static __forceinline void composeRotations(hkQuaternionf& out, const hkQuaternionf& q0, const hkQuaternionf& q1)
{
    const hkVector4f q0Imag = q0.getImag();
    const hkVector4f q1Imag = q1.getImag();
    const hkSimdFloat32 q0Real = q0.getRealPart();
    const hkSimdFloat32 q1Real = q1.getRealPart();
    hkVector4f vec;
    vec.setCross(q0Imag, q1Imag);
    const __m128 scalar = _mm_mul_ps(q1Real.m_real, q0Real.m_real);
    const __m128 right = _mm_mul_ps(q0Imag.m_quad, q1Real.m_real);
    const __m128 left = _mm_mul_ps(q1Imag.m_quad, q0Real.m_real);
    vec.m_quad = _mm_add_ps(vec.m_quad, left);
    vec.m_quad = _mm_add_ps(vec.m_quad, right);
    const hkSimdFloat32 w = hkSimdFloat32::convert(scalar) - q0Imag.dot<3>(q1Imag);
    out.m_vec.setXYZ_W(vec, w);
}
static __forceinline void composePose(hkQsTransformf& t, const hkQsTransformf& aTb, const hkQsTransformf& bTc)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(aTb.m_rotation, bTc.m_translation);
    t.m_translation.setAdd(aTb.m_translation, extraTrans);
    composeRotations(t.m_rotation, aTb.m_rotation, bTc.m_rotation);
    t.m_scale.setMul(aTb.m_scale, bTc.m_scale);
}

static __forceinline void blendTransformParts(hkQsTransformf& dst, const hkQsTransformf& linearSource, const hkQsTransformf& rotationSource, hkSimdFloat32Parameter weight)
{
    dst.m_translation.addMul(weight, linearSource.m_translation);
    dst.m_scale.addMul(weight, linearSource.m_scale);
    const hkVector4fComparison flip = dst.m_rotation.m_vec.dot<4>(rotationSource.m_rotation.m_vec).lessZero();
    hkVector4f rotation;
    rotation.setFlipSign(rotationSource.m_rotation.m_vec, flip);
    dst.m_rotation.m_vec.addMul(weight, rotation);
}

// src: PC_PDB_2019 0x141ed59a0
void hkbExtrapolatingTransitionEffect::generate(const hkbContext& context, const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output, float timeOffset) const
{
    if (m_fromGenerator == m_toGenerator)
    {
        if (&output != activeChildrenOutput[0])
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
        }
        return;
    }

    hkbGeneratorOutput& out = output;
    int numBones = hkbGeneratorOutputAccess::getNumPoseLocal(out);

    if (!m_gotPose)
    {
        const hkbGeneratorOutput* fromOutput = activeChildrenOutput[0];
        m_gotPose = true;
        m_worldFromModel = hkbGeneratorOutputAccess::getWorldFromModel(*fromOutput);

        if (numBones > 0)
        {
            m_pose.reserveExactly(numBones);
            m_pose.setSize(numBones);

            hkString::memCpy16(m_pose.begin(), hkbGeneratorOutputAccess::getPoseLocal(*fromOutput), static_cast<int>((numBones * sizeof(hkQsTransformf)) >> 4));

            int numBoneWeights = hkbGeneratorOutputAccess::getNumBoneWeights(*fromOutput);
            m_boneWeights.reserveExactly(numBoneWeights);
            m_boneWeights.setSize(numBoneWeights);

            hkString::memCpy4(m_boneWeights.begin(), hkbGeneratorOutputAccess::getBoneWeights(*fromOutput), static_cast<int>((numBoneWeights * sizeof(float)) >> 2));

            m_fromGeneratorPartitionInfo = hkbGeneratorOutputAccess::getPartitionInfo(*fromOutput);
        }

        if (&output != activeChildrenOutput[0])
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
        }
    }
    else if (!m_gotAdditivePose)
    {
        if (m_isFromGeneratorActive)
        {
            const hkbGeneratorOutput* fromOutput = activeChildrenOutput[0];
            m_motion = hkbGeneratorOutputAccess::getExtractedMotion(*fromOutput);

            if (numBones > 0 && numBones == m_pose.getSize())
            {
                m_gotAdditivePose = true;
                m_additivePose.reserveExactly(numBones);
                m_additivePose.setSize(numBones);

                const hkQsTransformf* fromPose = hkbGeneratorOutputAccess::getPoseLocal(*fromOutput);
                hkQsTransformf* pose = m_pose.begin();

                for (int i = 0; i < numBones; ++i)
                {
                    m_additivePose[i].setMulMulInverse(fromPose[i], pose[i]);
                }

                hkString::memCpy16(m_pose.begin(), fromPose, static_cast<int>((numBones * sizeof(hkQsTransformf)) >> 4));
            }
        }

        if (&output != activeChildrenOutput[0])
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
        }
    }
    else
    {
        if (numBones != m_pose.getSize())
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
            return;
        }

        const float duration = m_timeInTransition + m_timeRemaining;
        const float timeInTransition = hkMath::min2(m_timeInTransition + timeOffset, duration);
        float weight = duration;
        if (duration != 0.0f)
        {
            weight = timeInTransition / duration;
        }

        for (int i = 0; i < numBones; ++i)
        {
            hkQsTransformf* pose = m_pose.begin();
            hkQsTransformf temp;
            composePose(temp, m_additivePose[i], pose[i]);
            pose[i] = temp;
        }

        m_worldFromModel.setMul(context.m_character->getWorldFromModel(), m_motion);

        hkbGeneratorOutputUtils::copyTrackData(*activeChildrenOutput[0], output, true);

        const hkbGeneratorOutput* toOutput = activeChildrenOutput[0];
        if (hkbGeneratorOutputAccess::trackExists(*toOutput, hkbGeneratorOutputAccess::TRACK_POSE) && hkbGeneratorOutputAccess::trackExists(output, hkbGeneratorOutputAccess::TRACK_POSE))
        {
            hkbGeneratorOutputUtils::blendPoses(
                context.m_character->getSetup()->m_animationSkeleton.val(),
                m_pose.begin(),
                m_boneWeights.begin(),
                m_fromGeneratorPartitionInfo,
                numBones,
                GetPoseLocalDirect(*toOutput),
                GetBoneWeightsDirect(*toOutput),
                GetPartitionInfoDirect(*toOutput),
                numBones,
                weight,
                hkbGeneratorOutputAccess::accessPoseLocal(output),
                hkbGeneratorOutputAccess::accessBoneWeights(output),
                hkbGeneratorOutputAccess::accessPartitionInfo(output),
                numBones);
        }

        if (m_flags.anyIsSet(FLAG_IGNORE_FROM_WORLD_FROM_MODEL))
        {
            hkbGeneratorOutputAccess::accessWorldFromModel(out) = hkbGeneratorOutputAccess::getWorldFromModel(*activeChildrenOutput[0]);
        }
        else if (m_flags.anyIsSet(FLAG_IGNORE_TO_WORLD_FROM_MODEL))
        {
            hkbGeneratorOutputAccess::accessWorldFromModel(out) = m_worldFromModel;
        }
        else if (m_flags.anyIsSet(FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION))
        {
            hkQsTransformf& outputWorldFromModel = hkbGeneratorOutputAccess::accessWorldFromModel(out);
            outputWorldFromModel.setZero();
            outputWorldFromModel.blendAddMul(m_worldFromModel, 1.0f - weight);
            outputWorldFromModel.blendAddMul(hkbGeneratorOutputAccess::getWorldFromModel(*activeChildrenOutput[0]), weight);
            outputWorldFromModel.blendNormalize();
            outputWorldFromModel.m_rotation = m_worldFromModel.m_rotation;

            if (hkbGeneratorOutputAccess::trackExists(out, hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
            {
                hkQsTransformf& outputMotion = hkbGeneratorOutputAccess::accessExtractedMotion(out);
                outputMotion.setZero();
                outputMotion.blendAddMul(m_motion, 1.0f - weight);
                outputMotion.blendAddMul(hkbGeneratorOutputAccess::getExtractedMotion(*activeChildrenOutput[0]), weight);
                outputMotion.blendNormalize();
                outputMotion.m_rotation = m_motion.m_rotation;
            }
        }
        else
        {
            hkQsTransformf& outputWorldFromModel = hkbGeneratorOutputAccess::accessWorldFromModel(output);
            outputWorldFromModel.setZero();
            outputWorldFromModel.blendAddMul(m_worldFromModel, 1.0f - weight);
            outputWorldFromModel.blendAddMul(hkbGeneratorOutputAccess::getWorldFromModel(*activeChildrenOutput[0]), weight);
            outputWorldFromModel.blendNormalize();

            if (hkbGeneratorOutputAccess::trackExists(output, hkbGeneratorOutputAccess::TRACK_EXTRACTED_MOTION))
            {
                hkQsTransformf& outputMotion = hkbGeneratorOutputAccess::accessExtractedMotion(output);

                const hkQsTransformf& rotationSource = m_motion;
                outputMotion.setZero();
                blendTransformParts(outputMotion, m_motion, rotationSource, 1.0f - weight);
                outputMotion.blendAddMul(hkbGeneratorOutputAccess::getExtractedMotion(*activeChildrenOutput[0]), weight);
                outputMotion.blendNormalize();
            }
        }
    }
}
