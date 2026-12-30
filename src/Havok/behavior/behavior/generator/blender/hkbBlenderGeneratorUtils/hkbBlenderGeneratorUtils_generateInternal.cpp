#include "f4_common.h"
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpCompressedMeshShape
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"

class hkMonitorStream;
extern "C" hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;
extern "C" const char str_Trying_to_mix_deprecated_and_current_add[];
extern int hkError_messageWarning(int id, const char* description, const char* file, int line);

// The SDK's monitor stream and timer macros (hkMonitorStream.h, hkMonitorStream.inl)
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }
    char* getEnd() { return m_end.val(); }
    char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    void setEnd(char* ptr) { m_end = ptr; }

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
        void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };
};

#define HK_TIMER_INTERN(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN_LIST(NAME1, NAME2) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Lt" NAME1; h->m_nameOfFirstSplit = "St" NAME2; h->setTime(); mStream.setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME) HK_TIMER_INTERN("Tt" NAME)
#define HK_TIMER_END() HK_TIMER_INTERN("Et")
#define HK_TIMER_SPLIT_LIST(NAME) HK_TIMER_INTERN("St" NAME)
#define HK_TIMER_END_LIST() HK_TIMER_INTERN("lt")

// The SDK's stack buffer (Common/Base/Container/LocalArray/hkLocalBuffer.h)
template <typename T>
class hkFixedArray
{
public:
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }

protected:
    __forceinline hkFixedArray() {}
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }
};

class hkaSkeleton;
class hkbNodeInfo;
class hkbGeneratorSyncInfo;

class hkaAnimationBinding
{
public:
    enum BlendHint { NORMAL = 0, ADDITIVE_DEPRECATED = 1, ADDITIVE = 2 };
};


class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

class hkbBoneWeightArray : public hkbBindable
{
public:
    hkArray<float> m_boneWeights;
};

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
    hkRefPtr<hkbGenerator> m_generator;
    __forceinline float getWorldFromModelWeight() const { return m_worldFromModelWeight; }
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
    float m_weight;
    float m_worldFromModelWeight;
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    enum { FLAG_FORCE_DENSE_POSE = 0x40, FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS = 0x80 };

    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<ChildInternalState> m_childrenInternalStates;
    hkArray<hkInt16> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

// The generator output and its accessors (hkbGeneratorOutput.h, hkbGeneratorOutput.inl). The disabled-track
// test follows the game. TRACK_FLAG_DISABLED is our name. The SDK forces its track accessors inline.
class hkbGeneratorOutput
{
public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
    enum TrackTypes { TRACK_TYPE_REAL, TRACK_TYPE_QSTRANSFORM, TRACK_TYPE_BINARY };
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 16
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };
    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        char m_unused[8];
    };
    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        __forceinline const TrackHeader* getTrackHeader() const { return m_header; }
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }

    protected:
        TrackHeader* m_header;
        hkReal* m_data;
    };
    class Track : public ConstTrack
    {
    public:
        __forceinline Track(TrackHeader* header, hkReal* data) : ConstTrack(header, data) {}
        __forceinline void setValid() { m_header->m_onFraction = 1.0f; }
        __forceinline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
    };

    // Q14: getTrackHeader(int) is ours. Both track factories obtain the header through an inline accessor.
    __forceinline TrackHeader& getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }
    __forceinline bool trackExists(int trackId) const
    {
        return m_tracks->m_masterHeader.m_numTracks > trackId && !m_tracks->m_trackHeaders[trackId].m_flags.get(TRACK_FLAG_DISABLED);
    }
    // Q14: setValid goes through accessTrack and Track::setValid
    __forceinline void setValid(int trackId) { accessTrack(trackId).setValid(); }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &getTrackHeader(trackId);
        hkReal* data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline Track accessTrack(int trackId)
    {
        // Q14: name the header and data in both factories, and the returned track only here.
        TrackHeader* header = &accessTrackHeader(trackId);
        hkReal* data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        Track track(header, data);
        return track;
    }
    __forceinline TrackHeader& accessTrackHeader(int trackId) { return m_tracks->m_trackHeaders[trackId]; }
    __forceinline int getNumTracks() const { return m_tracks->m_masterHeader.m_numTracks; }

    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        const hkQsTransformf* p = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const { return *getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    __forceinline const hkQsTransformf& getExtractedMotion() const { return *getTrackDataQsTransform(TRACK_EXTRACTED_MOTION); }
    __forceinline const hkQsTransformf* getPoseLocal() const { return getTrackDataQsTransform(TRACK_POSE); }
    __forceinline const hkReal* getBoneWeights() const
    {
        const ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const hkReal*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline int getNumPoseLocal() const
    {
        if (trackExists(TRACK_POSE))
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
        return 0;
    }
    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE))
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
        return 0;
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }

    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId)
    {
        hkQsTransformf* p = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return p;
    }
    __forceinline hkQsTransformf& accessWorldFromModel() { return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    // Q14: mulWorldFromModel is our inline helper for the in-place product.
    __forceinline void mulWorldFromModel(const hkQsTransformf& transform) { accessWorldFromModel().setMulEq(transform); }
    __forceinline hkQsTransformf& accessExtractedMotion() { return *accessTrackDataQsTransform(TRACK_EXTRACTED_MOTION); }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(TRACK_POSE); }
    __forceinline hkReal* accessBoneWeights()
    {
        Track trackInfo = accessTrack(TRACK_POSE);
        return reinterpret_cast<hkReal*>(trackInfo.accessDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline hkbGeneratorPartitionInfo& accessPartitionInfo()
    {
        return *reinterpret_cast<hkbGeneratorPartitionInfo*>(accessBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }
    __forceinline bool isPoseAdditive() const
    {
        return getTrack(TRACK_POSE).getTrackHeader()->m_flags.get(TRACK_FLAG_ADDITIVE_POSE | TRACK_FLAG_ADDITIVE_DEPRECATED_POSE) != 0;
    }
    // Q14: getPoseAdditiveFlag is our name. Zero means a nonadditive pose.
    __forceinline unsigned char getPoseAdditiveFlag() const
    {
        if (isPoseAdditive())
            return getTrack(TRACK_POSE).getTrackHeader()->m_flags.anyIsSet(TRACK_FLAG_ADDITIVE_POSE) ? TRACK_FLAG_ADDITIVE_POSE : TRACK_FLAG_ADDITIVE_DEPRECATED_POSE;
        return 0;
    }
    __forceinline void clearPoseData()
    {
        if (trackExists(TRACK_POSE))
        {
            const int numPoseLocal = getNumPoseLocal();
            hkQsTransformf* poseLocal = accessTrackDataQsTransform(TRACK_POSE);
            hkString::memSet16(poseLocal, &hkVector4f::getZero(), (sizeof(hkQsTransformf) * numPoseLocal) >> 4);
            const int numBoneWeights = getNumBoneWeights();
            hkReal* boneWeights = accessBoneWeights();
            hkString::memSet4(boneWeights, 0, (sizeof(hkReal) * numBoneWeights) >> 2);
        }
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static void zeroTracks(hkbGeneratorOutput&);
    static void blendInTracks(const hkbGeneratorOutput&, float, hkbGeneratorOutput&, float*, float*, unsigned);
    static void normalizeTracks(float*, float*, hkbGeneratorOutput&);
    static void scaleTracks(float, hkbGeneratorOutput&);
    static void normalizeTracksOnFraction(float, hkbGeneratorOutput&);
    static void copyGeneratorOutput(const hkbGeneratorOutput&, hkbGeneratorOutput&);
    static bool isOutputPoseDense(float*, int);
    static void forceDensePose(hkbGeneratorOutput&, const hkQsTransformf*);
    static void blendPose(const hkaSkeleton*, const hkQsTransformf*, const float*, const hkbGeneratorPartitionInfo&,
                          int, float, hkQsTransformf*, float*, const hkbGeneratorPartitionInfo&);
    static void blendAdditivePose(const hkaSkeleton*, const hkQsTransformf*, const float*, const hkbGeneratorPartitionInfo&,
                                  int, float, signed char, hkQsTransformf*, const hkbGeneratorPartitionInfo&);
    static void subtractPose(const hkaSkeleton*, const hkQsTransformf*, const float*, const hkbGeneratorPartitionInfo&,
                             int, float, hkQsTransformf*, const hkbGeneratorPartitionInfo&);
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput&);
};

class hkaAdditiveAnimationUtility
{
public:
    static void applyAdditiveTransform(const hkQsTransformf&, const hkQsTransformf&, hkaAnimationBinding::BlendHint,
                                       hkQsTransformf&);
};

class hkbBlenderGeneratorUtils
{
public:
    // Q14: scaleBone is our inline helper. Scale translation and scale together before normalizing the rotation.
    static __forceinline void scaleBone(hkQsTransformf& transform, const hkSimdFloat32& inverseWeight)
    {
        transform.m_translation.mul(inverseWeight);
        transform.m_scale.mul(inverseWeight);
    }

    static float getGeneratorWeight(const hkbBlenderGenerator&, int);
    static void generateInternal(const hkbBlenderGenerator&, const hkbGeneratorOutput**, hkbGeneratorOutput&,
                                 const hkQsTransformf&, const hkaSkeleton*, const hkQsTransformf*);
};

static_assert(sizeof(hkbGenerator) == 0x88, "Generator layout");
static_assert(sizeof(hkbBlenderGenerator) == 0xe0, "Blender generator layout");
static_assert(offsetof(hkbBlenderGenerator, m_numActiveChildren) == 0xd4, "Active child count offset");
static_assert(offsetof(hkbBlenderGeneratorChild, m_worldFromModelWeight) == 0x44, "World transform weight offset");
static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output layout");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header layout");
static_assert(offsetof(hkbGeneratorOutput::Tracks, m_trackHeaders) == 0x10, "First track header offset");

// src: PC_PDB_2019 0x1418cefc0
void hkbBlenderGeneratorUtils::generateInternal(const hkbBlenderGenerator& gen,
    const hkbGeneratorOutput** activeChildrenOutput, hkbGeneratorOutput& output,
    const hkQsTransformf& initialWorldFromModel, const hkaSkeleton* skeleton, const hkQsTransformf* referencePose)
{
    typedef hkbGeneratorOutput Output;
    const int numActiveChildren = gen.m_numActiveChildren;
    hkLocalBuffer<int> activeChildIndices(numActiveChildren);
    int numActive = 0;
    for (int i = 0; i < gen.m_children.getSize(); ++i)
    {
        if (gen.m_childrenInternalStates[i].m_isActive)
            activeChildIndices[numActive++] = i;
    }

    const bool forceDensePose = (gen.m_flags & hkbBlenderGenerator::FLAG_FORCE_DENSE_POSE) != 0;
    const float referencePoseWeightThreshold = gen.m_referencePoseWeightThreshold;
    if (numActiveChildren == 1 && referencePoseWeightThreshold == 0.0f)
    {
        if (&output != activeChildrenOutput[0])
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);

        const hkbBlenderGeneratorChild& child = *gen.m_children[activeChildIndices[0]];
        if (child.getWorldFromModelWeight() == 0.0f)
        {
            output.accessWorldFromModel() = initialWorldFromModel;
            if (output.trackExists(Output::TRACK_EXTRACTED_MOTION))
                output.accessExtractedMotion().setIdentity();
        }

        const int numBones = output.getNumPoseLocal();
        if (numBones > 0)
        {
            float* outputWeights = output.accessBoneWeights();
            const hkbBoneWeightArray* weightArray = child.m_boneWeights;
            int numWeights = 0;
            const float* weights = nullptr;
            if (weightArray)
            {
                numWeights = weightArray->m_boneWeights.getSize();
                weights = weightArray->m_boneWeights.begin();
            }
            bool dense = true;
            for (int bone = 0; bone < numBones; ++bone)
            {
                outputWeights[bone] = outputWeights[bone] * (bone < numWeights ? weights[bone] : 1.0f);
                // Q14: convert each weight to bool before accumulating the dense flag.
                dense &= static_cast<bool>(outputWeights[bone]);
            }
            outputWeights[numBones] = static_cast<float>(dense);
            if (forceDensePose)
            {
                const bool additive = activeChildrenOutput[0]->isPoseAdditive();
                hkbGeneratorOutputUtils::forceDensePose(output, additive ? nullptr : referencePose);
            }
        }
    }
    else
    {
        HK_TIMER_BEGIN_LIST("hkbBlenderGeneratorUtils::generateInternal", "init");
        output.setValid(Output::TRACK_WORLD_FROM_MODEL);
        if (output.trackExists(Output::TRACK_EXTRACTED_MOTION))
            output.setValid(Output::TRACK_EXTRACTED_MOTION);
        const int numPoseBones = output.getNumPoseLocal();
        if (numPoseBones > 0)
            output.setValid(Output::TRACK_POSE);

        float totalGeneratorWeight = 0.0f;
        float totalMotionWeight = 0.0f;
        const int numTracks = output.getNumTracks();
        hkLocalBuffer<float> trackWeights(numTracks);
        hkString::memSet4(trackWeights.begin(), 0, numTracks);

        const int numSparseTrackWeights = hkbGeneratorOutputUtils::computeNumSparseTrackWeights(output);
        hkLocalBuffer<float> sparseTrackWeights(numSparseTrackWeights);
        HK_TIMER_SPLIT_LIST("zeroTracks");
        hkbGeneratorOutputUtils::zeroTracks(output);
        HK_TIMER_SPLIT_LIST("clear pose");

        const int lastBlendType = gen.m_doSubtractiveBlend ? 2 : 1;
        const int numChildBlendTypes = gen.m_numActiveChildren;
        hkLocalBuffer<int> childBlendTypes(numChildBlendTypes);
        bool allChildrenAdditive;
        unsigned char blendTypeMask = 0;
        if (numPoseBones > 0)
        {
            allChildrenAdditive = numActiveChildren > 0;
            for (int i = 0; i < numActiveChildren; ++i)
            {
                childBlendTypes[i] = activeChildrenOutput[i]->isPoseAdditive();
                allChildrenAdditive &= activeChildrenOutput[i]->isPoseAdditive();
                if (blendTypeMask != 0 && (blendTypeMask | activeChildrenOutput[i]->getPoseAdditiveFlag()) != blendTypeMask)
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << str_Trying_to_mix_deprecated_and_current_add;
                    hkError_messageWarning(0xabe00007, assertBuf, "Generator\\Blender\\hkbBlenderGeneratorUtils.cpp", 162);
                }
                blendTypeMask |= activeChildrenOutput[i]->getPoseAdditiveFlag();
            }
            if (gen.m_doSubtractiveBlend)
            {
                childBlendTypes[numActiveChildren - 1] = 2;
                if (blendTypeMask != 0 && (blendTypeMask | Output::TRACK_FLAG_ADDITIVE_POSE) != blendTypeMask)
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << str_Trying_to_mix_deprecated_and_current_add;
                    hkError_messageWarning(0xabe00007, assertBuf, "Generator\\Blender\\hkbBlenderGeneratorUtils.cpp", 181);
                }
                blendTypeMask |= Output::TRACK_FLAG_ADDITIVE_POSE;
            }
        }
        else
        {
            hkString::memSet(childBlendTypes.begin(), 0, numActiveChildren * sizeof(int));
            allChildrenAdditive = false;
        }

        if (allChildrenAdditive)
        {
            output.accessWorldFromModel().setIdentity();
            if (output.trackExists(Output::TRACK_EXTRACTED_MOTION))
                output.accessExtractedMotion().setIdentity();
            for (int bone = 0; bone < numPoseBones; ++bone)
            {
                output.accessPoseLocal()[bone].setIdentity();
                output.accessBoneWeights()[bone] = 1.0f;
            }
        }
        else
        {
            output.accessWorldFromModel().setZero();
            if (output.trackExists(Output::TRACK_EXTRACTED_MOTION))
                output.accessExtractedMotion().setZero();
            if (numPoseBones > 0)
                output.clearPoseData();
        }

        HK_TIMER_SPLIT_LIST("blend loop");
        hkQsTransformf* outputPose;
        float* outputBoneWeights;
        hkbGeneratorPartitionInfo* outputPartitionInfo;
        if (numPoseBones > 0)
        {
            outputPose = output.accessPoseLocal();
            outputBoneWeights = output.accessBoneWeights();
            outputPartitionInfo = &output.accessPartitionInfo();
        }
        else
        {
            outputPose = nullptr;
            outputBoneWeights = nullptr;
            outputPartitionInfo = nullptr;
        }

        for (int blendType = 0; blendType <= lastBlendType; ++blendType)
        {
            for (int activeChildIndex = 0; activeChildIndex < numActiveChildren; ++activeChildIndex)
            {
                // Q14: the child output is read as a pointer, then bound to a reference
                const hkbGeneratorOutput* childOutputPtr = activeChildrenOutput[activeChildIndex];
                const Output& childOutput = *childOutputPtr;
                if (blendType != childBlendTypes[activeChildIndex])
                    continue;

                const int childIndex = activeChildIndices[activeChildIndex];
                const hkbBlenderGeneratorChild& child = *gen.m_children[childIndex];
                const hkQsTransformf* childPose = nullptr;
                const float* childSampledBoneWeights = nullptr;
                const hkbGeneratorPartitionInfo* childPartitionInfo = nullptr;
                if (numPoseBones > 0)
                {
                    childPose = childOutput.getPoseLocal();
                    childSampledBoneWeights = childOutput.getBoneWeights();
                    childPartitionInfo = &childOutput.getPartitionInfo();
                }

                const float childWeight = getGeneratorWeight(gen, childIndex);
                int boneMaskSize = 0;
                const float* boneMask = nullptr;
                if (child.m_boneWeights)
                {
                    boneMaskSize = child.m_boneWeights->m_boneWeights.getSize();
                    boneMask = child.m_boneWeights->m_boneWeights.begin();
                }

                const int numChildPoseBones = childOutput.getNumPoseLocal();
                hkLocalBuffer<float> childBoneWeights(numChildPoseBones);
                // Q14: convert the byte count to four-byte words for memCpy4.
                hkString::memCpy4(childBoneWeights.begin(), childSampledBoneWeights, numChildPoseBones * sizeof(float) / sizeof(hkUint32));
                if (boneMaskSize > 0)
                {
                    for (int boneIndex = 0; boneIndex < numChildPoseBones; ++boneIndex)
                    {
                        childBoneWeights[boneIndex] *= (boneIndex < boneMaskSize ? boneMask[boneIndex] : 1.0f);
                    }
                }

                switch (blendType)
                {
                // Q14: case order 0, 1, 2 follows the order of the locals in the PDB
                case 0:
                {
                    if (childWeight > 1.192092896e-07f)
                    {
                        HK_TIMER_BEGIN("blend bones");
                        totalGeneratorWeight += childWeight;
                        if (numPoseBones > 0)
                        {
                            hkbGeneratorOutputUtils::blendPose(skeleton, childPose, childBoneWeights.begin(),
                                *childPartitionInfo, childOutput.getNumPoseLocal(), childWeight,
                                outputPose, outputBoneWeights, *outputPartitionInfo);
                        }

                        const float worldFromModelWeight = childWeight * child.getWorldFromModelWeight();
                        hkSimdFloat32 transformWeight(worldFromModelWeight);
                        output.accessWorldFromModel().blendAddMul(
                            childOutput.getWorldFromModel(), transformWeight);
                        if (output.trackExists(Output::TRACK_EXTRACTED_MOTION) &&
                            childOutput.trackExists(Output::TRACK_EXTRACTED_MOTION))
                        {
                            output.accessExtractedMotion().blendAddMul(
                                childOutput.getExtractedMotion(), transformWeight);
                        }
                        totalMotionWeight += worldFromModelWeight;
                        HK_TIMER_END();
                    }

                    HK_TIMER_BEGIN("blend tracks");
                    hkbGeneratorOutputUtils::blendInTracks(childOutput, childWeight, output,
                        trackWeights.begin(), sparseTrackWeights.begin(), 0);
                    HK_TIMER_END();
                    break;
                }
                case 1:
                {
                    if (!(childWeight > 1.192092896e-07f))
                        break;

                    HK_TIMER_BEGIN("add bones");
                    if (numPoseBones > 0)
                    {
                        hkbGeneratorOutputUtils::blendAdditivePose(skeleton, childPose, childBoneWeights.begin(),
                            *childPartitionInfo, childOutput.getNumPoseLocal(), childWeight, childOutput.getPoseAdditiveFlag(),
                            outputPose, *outputPartitionInfo);
                    }
                    HK_TIMER_END();

                    if (gen.m_flags & hkbBlenderGenerator::FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS)
                    {
                        const float worldFromModelWeight = childWeight * child.getWorldFromModelWeight();
                        const hkaAnimationBinding::BlendHint blendHint = (childOutput.getPoseAdditiveFlag() & 1)
                            ? hkaAnimationBinding::ADDITIVE : hkaAnimationBinding::ADDITIVE_DEPRECATED;
                        hkQsTransformf additiveResult;
                        hkaAdditiveAnimationUtility::applyAdditiveTransform(output.accessWorldFromModel(),
                            childOutput.getWorldFromModel(),
                            blendHint, additiveResult);
                        hkSimdFloat32 transformWeight(worldFromModelWeight);
                        output.accessWorldFromModel().setInterpolate4(output.accessWorldFromModel(), additiveResult, transformWeight);

                        if (output.trackExists(Output::TRACK_EXTRACTED_MOTION) &&
                            childOutput.trackExists(Output::TRACK_EXTRACTED_MOTION))
                        {
                            hkQsTransformf motionResult;
                            motionResult.setMul(childOutput.getExtractedMotion(), output.accessExtractedMotion());
                            output.accessExtractedMotion().setInterpolate4(output.accessExtractedMotion(), motionResult, transformWeight);
                        }
                    }

                    HK_TIMER_BEGIN("add tracks");
                    hkbGeneratorOutputUtils::blendInTracks(childOutput, childWeight, output,
                        trackWeights.begin(), sparseTrackWeights.begin(), 0);
                    HK_TIMER_END();
                    break;
                }
                case 2:
                {
                    HK_TIMER_BEGIN("subtract bones");
                    if (numPoseBones != 0)
                    {
                        hkbGeneratorOutputUtils::subtractPose(skeleton, childPose, childBoneWeights.begin(),
                            *childPartitionInfo, childOutput.getNumPoseLocal(), childWeight,
                            outputPose, *outputPartitionInfo);
                    }

                    if (gen.m_flags & hkbBlenderGenerator::FLAG_BLEND_MOTION_OF_ADDITIVE_ANIMATIONS)
                    {
                        hkSimdFloat32 transformWeight(childWeight * child.getWorldFromModelWeight());
                        {
                            hkQsTransformf inverseA;
                            hkQsTransformf attenuatedA;
                            attenuatedA.setInterpolate4(output.accessWorldFromModel(),
                                childOutput.getWorldFromModel(), transformWeight);
                            inverseA.setInverse(attenuatedA);
                            // Q14: setMulEq here, setMul through a reference for the motion below
                            output.mulWorldFromModel(inverseA);
                        }

                        if (output.trackExists(Output::TRACK_EXTRACTED_MOTION) &&
                            childOutput.trackExists(Output::TRACK_EXTRACTED_MOTION))
                        {
                            hkQsTransformf attenuatedAMotion;
                            // Q14: read the output directly through the typed track accessor for this interpolation.
                            attenuatedAMotion.setInterpolate4(
                                *output.accessTrackDataQsTransform(Output::TRACK_EXTRACTED_MOTION),
                                childOutput.getExtractedMotion(), transformWeight);
                            hkQsTransformf inverseAMotion;
                            inverseAMotion.setInverse(attenuatedAMotion);
                            hkQsTransformf& motion = output.accessExtractedMotion();
                            motion.setMul(motion, inverseAMotion);
                        }
                    }
                    else
                    {
                        output.accessWorldFromModel().setIdentity();
                        if (output.trackExists(Output::TRACK_EXTRACTED_MOTION))
                            output.accessExtractedMotion().setIdentity();
                    }
                    HK_TIMER_END();

                    HK_TIMER_BEGIN("subtract tracks");
                    hkbGeneratorOutputUtils::blendInTracks(childOutput, -1.0f, output,
                        trackWeights.begin(), sparseTrackWeights.begin(), 0);
                    hkbGeneratorOutputUtils::scaleTracks(childWeight, output);
                    HK_TIMER_END();
                    break;
                }
                }

            }

            if (!((!allChildrenAdditive && blendType == 0) || (allChildrenAdditive && blendType == 1)))
                continue;

            HK_TIMER_BEGIN("Compute Sparseness");
            bool outputPoseDense = false;
            if (numPoseBones > 0)
            {
                outputPoseDense = hkbGeneratorOutputUtils::isOutputPoseDense(outputBoneWeights, numPoseBones);
                // Q14: the dense flag is a named local
                const bool poseDense = forceDensePose || outputPoseDense;
                outputBoneWeights[numPoseBones] = static_cast<float>(poseDense);
            }
            HK_TIMER_END();

            if (allChildrenAdditive) {
                continue;
            }

            HK_TIMER_BEGIN("add reference pose");
            for (int bone = 0; bone < numPoseBones; ++bone) {
                const float weight = outputBoneWeights[bone];
                if (weight > 0.0f) {
                    if (weight <= referencePoseWeightThreshold) {
                        // Q14: keep both zero tests from the original, with zero first for the bone weight.
                        const float referenceWeight = (referencePoseWeightThreshold == 0.0f && 0.0f == weight) ? 1.0f : referencePoseWeightThreshold - weight;
                        hkSimdFloat32 referenceWeightSimd(referenceWeight);
                        outputPose[bone].blendAddMul(referencePose[bone], referenceWeightSimd);
                        outputBoneWeights[bone] += referenceWeight;
                    }
                } else {
                    outputPose[bone] = referencePose[bone];
                }
            }

            // Q14: include the threshold in the reference blend with a direct comparison.
            if (totalMotionWeight <= referencePoseWeightThreshold) {
                const float referenceWeight = (referencePoseWeightThreshold == 0.0f && totalMotionWeight == 0.0f)
                    ? 1.0f : referencePoseWeightThreshold - totalMotionWeight;
                hkSimdFloat32 weight(referenceWeight);
                output.accessWorldFromModel().blendAddMul(initialWorldFromModel, weight);
                if (output.trackExists(Output::TRACK_EXTRACTED_MOTION)) {
                    output.accessExtractedMotion().blendAddMul(hkQsTransformf::getIdentity(), weight);
                }
                totalMotionWeight += referenceWeight;
            }
            HK_TIMER_END();

            HK_TIMER_BEGIN("normalize");
            hkSimdFloat32 transformWeight(totalMotionWeight);
            output.accessWorldFromModel().blendNormalize(transformWeight);
            if (output.trackExists(Output::TRACK_EXTRACTED_MOTION)) {
                // Q14: broadcast the motion weight separately for the extracted motion.
                hkSimdFloat32 motionWeight(totalMotionWeight);
                output.accessExtractedMotion().blendNormalize(motionWeight);
            }

            if (numPoseBones > 0) {
                if (outputPoseDense) {
                    hkQsTransformf::fastRenormalizeBatch(outputPose, outputBoneWeights, numPoseBones);
                } else {
                    for (int bone = 0; bone < numPoseBones; ++bone) {
                        if (outputBoneWeights[bone] > 0.0f) {
                            // Q14: the weight is read from the array each time, with no local
                            hkSimdFloat32 boneWeightSimd(outputBoneWeights[bone]);
                            hkSimdFloat32 inverseWeight;
                            inverseWeight.setDiv(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), boneWeightSimd);
                            scaleBone(outputPose[bone], inverseWeight);
                            outputPose[bone].m_rotation.normalize();
                        }
                        if (forceDensePose) {
                            outputBoneWeights[bone] = 1.0f;
                        }
                    }
                }
            }
            hkbGeneratorOutputUtils::normalizeTracks(trackWeights.begin(), sparseTrackWeights.begin(), output);
            hkbGeneratorOutputUtils::normalizeTracksOnFraction(totalGeneratorWeight, output);
            HK_TIMER_END();
        }

        if (forceDensePose && allChildrenAdditive && numPoseBones > 0) {
            hkbGeneratorOutputUtils::forceDensePose(output, nullptr);
        }
        // Q14: XOR the two additive-mode tests.
        if ((allChildrenAdditive || gen.m_doSubtractiveBlend) && numPoseBones > 0 &&
            ((blendTypeMask == Output::TRACK_FLAG_ADDITIVE_DEPRECATED_POSE) ^ (blendTypeMask == Output::TRACK_FLAG_ADDITIVE_POSE))) {
            output.accessTrackHeader(Output::TRACK_POSE).m_flags.orWith(blendTypeMask);
        }
        HK_TIMER_END_LIST();
    }
}
