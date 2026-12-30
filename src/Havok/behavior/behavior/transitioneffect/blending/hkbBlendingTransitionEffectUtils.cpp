// Functions of Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbVariableBindingSet.h"

// @f4 0x141fc88f0  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectUtils.cpp:24
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_INTERN")
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator;

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Storage>
struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;

    __forceinline hkBitFieldStorage(hkUint32* buffer, int startBit, int numBits)
        : m_words(buffer, (numBits + 31) >> 5, (numBits + 31) >> 5)
        , m_numBits(numBits)
    {
        (void)startBit;
    }

    __forceinline int getOffset() const { return 0; }
    __forceinline int getSize() const { return m_numBits; }
};

template <typename Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(hkUint32* buffer, int startBit, int numBits)
        : m_storage(buffer, startBit, numBits)
    {
    }

    __forceinline hkBool32 get(int bitIndex) const
    {
        const int wordIdx = (bitIndex >> 5) - m_storage.getOffset();
        return (m_storage.m_words[wordIdx] >> (bitIndex & 31)) & 1;
    }

    Storage m_storage;
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:
    typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > > Base;

    __forceinline hkBitField(hkUint32* buffer, int startBit, int numBits)
        : Base(buffer, startBit, numBits)
    {
    }

    ~hkBitField();
};

class hkMonitorStream
{
public:
    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    static __forceinline hkMonitorStream& __cdecl getInstance()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return *hkMonitorStream__m_instance.getData();
    }

    __forceinline char* __cdecl getEnd() const { return m_end.val(); }
    __forceinline char* __cdecl getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool __cdecl memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd(reinterpret_cast<char*>(h + 1)); } }
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, "T", OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "E", 0); }

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;

    __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }

    __forceinline bool hasBoneIndex(const hkInt16 boneIndex) const
    {
        hkBitField bitField(const_cast<hkUint32*>(m_boneMask), 0, 256);
        return !hasPartitions() || (bitField.get(boneIndex) != 0);
    }
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
    enum PoseTracks
    {
        TRACK_WORLD_FROM_MODEL = 0,
        TRACK_EXTRACTED_MOTION = 1,
        TRACK_POSE = 2
    };

    enum FeatureTracks
    {
        TRACK_DOCKING_CONTROLS = 7
    };

    enum PhysicsRequiredTracks
    {
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS = 13,
        TRACK_POWERED_RAGDOLL_CONTROLS = 15
    };

    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 16
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        hkInt8 m_unused[8];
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

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
    };
    Tracks* m_tracks;
    bool m_deleteTracks;

public:
    class ConstTrack
    {
    public:
        Tracks::TrackHeader* m_header;
        hkReal* m_data;

        __forceinline ConstTrack(Tracks::TrackHeader* header, hkReal* data) : m_header(header), m_data(data) {}
        __forceinline const Tracks::TrackHeader* getTrackHeader() const { return m_header; }
        __forceinline const hkReal* getData() const { return m_data; }
        __forceinline const hkReal* getDataReal() const { return m_data; }
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }
        __forceinline hkReal getOnFraction() const { return m_header->m_onFraction; }
        __forceinline bool isValid() const { return m_header->m_onFraction > 0.0f; }
    };

    class Track : public ConstTrack
    {
    public:
        __forceinline Track(Tracks::TrackHeader* header, hkReal* data) : ConstTrack(header, data) {}
        __forceinline hkReal* accessData() { return m_data; }
        __forceinline hkReal* accessDataReal() { return m_data; }
        __forceinline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline void setDataReal(int index, const hkReal& data) { m_data[index] = data; }
        __forceinline void setOnFraction(hkReal onFraction) { m_header->m_onFraction = onFraction; }
    };

    __forceinline const Tracks::TrackMasterHeader& getTrackMasterHeader() const { return m_tracks->m_masterHeader; }
    __forceinline int getNumTracks() const { return m_tracks->m_masterHeader.m_numTracks; }
    __forceinline const Tracks::TrackHeader& getTrackHeader(int trackId) const { return m_tracks->m_trackHeaders[trackId]; }

    __forceinline bool trackExists(int trackId) const
    {
        return (m_tracks->m_masterHeader.m_numTracks > trackId) &&
               m_tracks->m_trackHeaders[trackId].m_flags.noneIsSet(Tracks::TRACK_FLAG_DISABLED);
    }

    __forceinline bool isValid(int trackId) const
    {
        if (!trackExists(trackId))
        {
            return false;
        }
        return m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f;
    }

    __forceinline Tracks::TrackHeader& accessTrackHeader(int trackId)
    {
        return m_tracks->m_trackHeaders[trackId];
    }

    __forceinline const hkReal* getTrackData(int trackId) const
    {
        return reinterpret_cast<const hkReal*>(hkAddByteOffsetConst(m_tracks, getTrackHeader(trackId).m_dataOffset));
    }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        Tracks::TrackHeader* header = &m_tracks->m_trackHeaders[trackId];
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackId].m_dataOffset));
        return ConstTrack(header, data);
    }

    __forceinline hkReal* accessTrackData(int trackId)
    {
        return reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, accessTrackHeader(trackId).m_dataOffset));
    }
    __forceinline Track accessTrack(int trackId)
    {
        Tracks::TrackHeader* header = &m_tracks->m_trackHeaders[trackId];
        hkReal* data = reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackId].m_dataOffset));
        return Track(header, data);
    }

    __forceinline int getNumData(int trackId) const
    {
        if (trackExists(trackId))
        {
            return m_tracks->m_trackHeaders[trackId].m_numData;
        }
        return 0;
    }

    __forceinline int getNumPoseLocal() const { return getNumData(Tracks::TRACK_POSE); }

    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(Tracks::TRACK_POSE))
        {
            return m_tracks->m_trackHeaders[Tracks::TRACK_POSE].m_numData + 1;
        }
        return 0;
    }

    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(hkAddByteOffsetConst(m_tracks, m_tracks->m_trackHeaders[trackId].m_dataOffset));
    }

    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId)
    {
        return reinterpret_cast<hkQsTransformf*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackId].m_dataOffset));
    }

    __forceinline hkReal* accessTrackDataReal(int trackId)
    {
        return reinterpret_cast<hkReal*>(hkAddByteOffset(m_tracks, m_tracks->m_trackHeaders[trackId].m_dataOffset));
    }

    __forceinline const hkQsTransformf& getWorldFromModel() const { return *getTrackDataQsTransform(Tracks::TRACK_WORLD_FROM_MODEL); }
    __forceinline hkQsTransformf& accessWorldFromModel() { return *accessTrackDataQsTransform(Tracks::TRACK_WORLD_FROM_MODEL); }
    __forceinline const hkQsTransformf& getExtractedMotion() const { return *getTrackDataQsTransform(Tracks::TRACK_EXTRACTED_MOTION); }
    __forceinline const hkQsTransformf* getPoseLocal() const { return getTrackDataQsTransform(Tracks::TRACK_POSE); }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(Tracks::TRACK_POSE); }

    __forceinline const hkReal* getBoneWeights() const
    {
        ConstTrack track = getTrack(Tracks::TRACK_POSE);
        return hkAddByteOffsetConst(track.getDataReal(), track.getNumData() * sizeof(hkQsTransformf));
    }

    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() + HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights()));
    }
};

struct hkbDockingControlData
{
    hkReal m_dockingBlend;
    hkReal m_previousDockingBlend;
    hkReal m_timeOffset;
    hkReal m_dockingBone;
    hkQsTransformf m_modelSpaceTarget;
};

struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};

class hkbBlendCurveUtils
{
public:
    enum BlendCurve
    {
        BLEND_CURVE_SMOOTH = 0,
        BLEND_CURVE_LINEAR = 1,
        BLEND_CURVE_LINEAR_TO_SMOOTH = 2,
        BLEND_CURVE_SMOOTH_TO_LINEAR = 3
    };

    static hkReal evaluateBlendCurve(int curve, hkReal alpha);
};

class hkbGeneratorOutputUtils
{
public:
    static void copyGeneratorOutput(const hkbGeneratorOutput& source, hkbGeneratorOutput& destination);
    static void blendOutputs(const hkaSkeleton* skeleton, const hkbGeneratorOutput& fromOutput, const hkbGeneratorOutput& toOutput, hkReal blendWeight, hkbGeneratorOutput& output);
    static bool isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton, hkInt16 boneIndex, hkInt16 numBones);
};

class hkbLodUtils
{
public:
    static void transformLocalBoneToModelBone(int boneIndex, const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, hkQsTransformf& modelFromBoneOut);
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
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
    enum SelfTransitionMode
    {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC = 0,
        SELF_TRANSITION_MODE_CONTINUE = 1,
        SELF_TRANSITION_MODE_RESET = 2,
        SELF_TRANSITION_MODE_BLEND = 3
    };

    enum EventMode
    {
        EVENT_MODE_DEFAULT = 0,
        EVENT_MODE_PROCESS_ALL = 1,
        EVENT_MODE_IGNORE_FROM_GENERATOR = 2,
        EVENT_MODE_IGNORE_TO_GENERATOR = 3
    };

    hkEnum<SelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkEnum<EventMode, hkInt8> m_eventMode;
    hkEnum<EventMode, hkInt8> m_defaultEventMode;
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    enum FlagBits
    {
        FLAG_NONE = 0,
        FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1,
        FLAG_SYNC = 2,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION = 8
    };

    enum EndMode
    {
        END_MODE_NONE = 0,
        END_MODE_TRANSITION_UNTIL_END_OF_FROM_GENERATOR = 1,
        END_MODE_CAP_DURATION_AT_END_OF_FROM_GENERATOR = 2
    };

    hkReal m_duration;
    hkReal m_toGeneratorStartTimeFraction;
    hkFlags<FlagBits, hkUint16> m_flags;
    hkEnum<EndMode, hkInt8> m_endMode;
    hkEnum<hkbBlendCurveUtils::BlendCurve, hkInt8> m_blendCurve;
    hkInt16 m_alignmentBone;
    mutable hkVector4f m_fromPos;
    mutable hkQuaternionf m_fromRot;
    mutable hkVector4f m_toPos;
    mutable hkQuaternionf m_toRot;
    mutable hkVector4f m_lastPos;
    mutable hkQuaternionf m_lastRot;
    mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_characterPoseAtBeginningOfTransition;
    hkReal m_timeRemaining;
    hkReal m_timeInTransition;
    hkEnum<hkbTransitionEffect::SelfTransitionMode, hkInt8> m_toGeneratorSelfTranstitionMode;
    mutable hkBool m_initializeCharacterPose;
    mutable hkBool m_alignThisFrame;
    mutable hkBool m_alignmentFinished;
};

class hkbBlendingTransitionEffectUtils
{
public:
    static void generateInternal(
        const hkbBlendingTransitionEffect& gen,
        const float timeOffset,
        const hkaSkeleton* skeleton,
        const hkQsTransformf& lastCharacterWorldFromModel,
        const hkQsTransformf* lastCharacterPose,
        const hkbGeneratorOutput** const activeChildrenOutput,
        hkbGeneratorOutput& output);
};

static __forceinline hkReal getLinearBlendWeight(const hkbBlendingTransitionEffect& gen, const hkReal timeOffset, const hkReal weightWithoutDuration)
{
    const hkReal totalTime = gen.m_timeInTransition + gen.m_timeRemaining;
    const hkReal timeInTransition = hkMath::min2(gen.m_timeInTransition + timeOffset, totalTime);
    return hkMath::min2(1.0f, (totalTime == 0.0f) ? weightWithoutDuration : (timeInTransition / totalTime));
}

// src: PC_PDB_2019 0x141fc88f0
void hkbBlendingTransitionEffectUtils::generateInternal(
    const hkbBlendingTransitionEffect& gen,
    const float timeOffset,
    const hkaSkeleton* skeleton,
    const hkQsTransformf& lastCharacterWorldFromModel,
    const hkQsTransformf* lastCharacterPose,
    const hkbGeneratorOutput** const activeChildrenOutput,
    hkbGeneratorOutput& output)
{
    HK_TIMER_BEGIN("hkbBlendingTransitionEffectUtils::generateInternal", HK_NULL);

    if (gen.m_fromGenerator == gen.m_toGenerator)
    {
        if (&output != activeChildrenOutput[0])
        {
            hkbGeneratorOutputUtils::copyGeneratorOutput(*activeChildrenOutput[0], output);
        }
    }
    else
    {
        const hkbGeneratorOutput* fromOutput = activeChildrenOutput[1];
        const hkbGeneratorOutput* toOutput = activeChildrenOutput[0];

        if (fromOutput->isValid(hkbGeneratorOutput::Tracks::TRACK_POWERED_RAGDOLL_CONTROLS) &&
            !fromOutput->isValid(hkbGeneratorOutput::Tracks::TRACK_RIGID_BODY_RAGDOLL_CONTROLS) &&
            toOutput->isValid(hkbGeneratorOutput::Tracks::TRACK_RIGID_BODY_RAGDOLL_CONTROLS) &&
            fromOutput->trackExists(hkbGeneratorOutput::Tracks::TRACK_POSE))
        {
            const_cast<hkbGeneratorOutput*>(fromOutput)->accessTrack(hkbGeneratorOutput::Tracks::TRACK_POWERED_RAGDOLL_CONTROLS).setOnFraction(0.0f);

            int numBones = fromOutput->getNumPoseLocal();
            const hkQsTransformf* srcPose = !gen.m_characterPoseAtBeginningOfTransition.isEmpty()
                ? gen.m_characterPoseAtBeginningOfTransition.begin()
                : lastCharacterPose;
            hkString::memCpy(const_cast<hkbGeneratorOutput*>(fromOutput)->accessPoseLocal(), srcPose, numBones * static_cast<int>(sizeof(hkQsTransformf)));

            gen.m_initializeCharacterPose = true;
        }

        if (fromOutput->isValid(hkbGeneratorOutput::Tracks::TRACK_DOCKING_CONTROLS) &&
            toOutput->isValid(hkbGeneratorOutput::Tracks::TRACK_DOCKING_CONTROLS))
        {
            hkbDockingControlData* fromDockingControls = reinterpret_cast<hkbDockingControlData*>(
                const_cast<hkbGeneratorOutput*>(fromOutput)->accessTrackDataReal(hkbGeneratorOutput::Tracks::TRACK_DOCKING_CONTROLS));
            fromDockingControls->m_dockingBlend = 0.0f;
            fromDockingControls->m_previousDockingBlend = 0.0f;
        }

        const hkReal totalTime = gen.m_timeInTransition + gen.m_timeRemaining;
        const hkReal timeInTransition = hkMath::min2(gen.m_timeInTransition + timeOffset, totalTime);
        hkReal blendWeight = hkMath::min2(1.0f, (totalTime == 0.0f) ? 0.0f : (timeInTransition / totalTime));
        blendWeight = hkbBlendCurveUtils::evaluateBlendCurve(gen.m_blendCurve, blendWeight);

        hkbGeneratorOutputUtils::blendOutputs(skeleton, *fromOutput, *toOutput, blendWeight, output);

        if (gen.m_flags.anyIsSet(hkbBlendingTransitionEffect::FLAG_IGNORE_FROM_WORLD_FROM_MODEL))
        {
            output.accessWorldFromModel() = toOutput->getWorldFromModel();
        }
        else if (gen.m_flags.anyIsSet(hkbBlendingTransitionEffect::FLAG_IGNORE_TO_WORLD_FROM_MODEL))
        {
            output.accessWorldFromModel() = fromOutput->getWorldFromModel();
        }
        else if (gen.m_flags.anyIsSet(hkbBlendingTransitionEffect::FLAG_IGNORE_TO_WORLD_FROM_MODEL_ROTATION))
        {
            output.accessWorldFromModel().m_rotation = fromOutput->getWorldFromModel().m_rotation;
        }
    }

    if (hkbGeneratorOutputUtils::isBoneWithinRange(output, *skeleton, gen.m_alignmentBone, 0) &&
        (gen.m_fromGenerator != gen.m_toGenerator))
    {
        const hkbGeneratorOutput* fromOutput = activeChildrenOutput[1];
        const hkbGeneratorOutput* toOutput = activeChildrenOutput[0];

        if (!fromOutput->trackExists(hkbGeneratorOutput::Tracks::TRACK_POSE) ||
            !toOutput->trackExists(hkbGeneratorOutput::Tracks::TRACK_POSE))
        {
            return;
        }

        const hkbGeneratorPartitionInfo& fromPartitionInfo = fromOutput->getPartitionInfo();
        const hkbGeneratorPartitionInfo& toPartitionInfo = toOutput->getPartitionInfo();

        hkQsTransformf fromWorldFromModel;
        hkQsTransformf toWorldFromModel;

        if (gen.m_alignThisFrame)
        {
            gen.m_alignThisFrame = false;

            hkQsTransformf fromModelFromBone;
            hkbLodUtils::transformLocalBoneToModelBone(gen.m_alignmentBone, *fromOutput, skeleton, fromModelFromBone);

            hkQsTransformf toModelFromBone;
            hkbLodUtils::transformLocalBoneToModelBone(gen.m_alignmentBone, *toOutput, skeleton, toModelFromBone);

            fromWorldFromModel = fromOutput->getWorldFromModel();
            hkQsTransformf fromWorldFromBone;
            fromWorldFromBone.setMul(fromWorldFromModel, fromModelFromBone);
            toWorldFromModel.setMulMulInverse(fromWorldFromBone, toModelFromBone);
        }
        else
        {
            fromWorldFromModel = hkQsTransformf(gen.m_fromPos, gen.m_fromRot);
            toWorldFromModel = hkQsTransformf(gen.m_toPos, gen.m_toRot);

            hkQsTransformf lastWorldFromModel;
            lastWorldFromModel.set(gen.m_lastPos, gen.m_lastRot);
            hkQsTransformf delta;
            delta.setMulMulInverse(lastCharacterWorldFromModel, lastWorldFromModel);
            fromWorldFromModel.setMul(delta, fromWorldFromModel);
            toWorldFromModel.setMul(delta, toWorldFromModel);

            if (fromOutput->trackExists(hkbGeneratorOutput::Tracks::TRACK_EXTRACTED_MOTION))
            {
                const hkQsTransformf fromMotion = fromOutput->getExtractedMotion();
                fromWorldFromModel.setMul(fromWorldFromModel, fromMotion);
            }

            if (toOutput->trackExists(hkbGeneratorOutput::Tracks::TRACK_EXTRACTED_MOTION))
            {
                const hkQsTransformf toMotion = toOutput->getExtractedMotion();
                toWorldFromModel.setMul(toWorldFromModel, toMotion);
            }
        }

        gen.m_fromPos = fromWorldFromModel.m_translation;
        gen.m_fromRot = fromWorldFromModel.m_rotation;
        gen.m_toPos = toWorldFromModel.m_translation;
        gen.m_toRot = toWorldFromModel.m_rotation;

        const hkReal unscaledBlendWeight = getLinearBlendWeight(gen, timeOffset, 1.0f);
        const hkReal blendWeight = hkbBlendCurveUtils::evaluateBlendCurve(gen.m_blendCurve, unscaledBlendWeight);

        if (hkMath::equal(unscaledBlendWeight, 1.0f, 0.01f))
        {
            gen.m_alignmentFinished = true;
        }

        const hkSimdFloat32 blendWeightSimd(blendWeight);
        hkQsTransformf worldFromModel;
        worldFromModel.setInterpolate4(fromWorldFromModel, toWorldFromModel, blendWeightSimd);
        output.accessWorldFromModel() = worldFromModel;
        gen.m_lastPos = worldFromModel.m_translation;
        gen.m_lastRot = worldFromModel.m_rotation;

        {
            hkLocalArray<hkInt16> boneIndices(output.getNumPoseLocal());
            hkInt16 b = gen.m_alignmentBone;
            while (b >= 0)
            {
                boneIndices.pushBack(b);
                b = skeleton->m_parentIndices[b];
            }

            hkQsTransformf fromModelFromBone(hkQsTransformf::IDENTITY);
            hkQsTransformf toModelFromBone(hkQsTransformf::IDENTITY);
            hkQsTransformf worldFromParentBone(hkQsTransformf::IDENTITY);

            const hkQsTransformf* fromPoseLocal = fromOutput->getPoseLocal();
            const hkQsTransformf* toPoseLocal = toOutput->getPoseLocal();

            for (int i = boneIndices.getSize() - 1; i >= 0; --i)
            {
                const hkInt16 boneIndex = boneIndices[i];
                fromModelFromBone.setMul(fromModelFromBone, fromPartitionInfo.hasBoneIndex(boneIndex) ? fromPoseLocal[boneIndex] : skeleton->m_referencePose[boneIndex]);
                toModelFromBone.setMul(toModelFromBone, toPartitionInfo.hasBoneIndex(boneIndex) ? toPoseLocal[boneIndex] : skeleton->m_referencePose[boneIndex]);

                // Q14: the from and to bones in world space. Nothing below reads these two results. That there are two
                // transform multiplies here is inferred from the compiled code, and which transforms they take is a
                // guess: the PDB lists no locals for them.
                hkQsTransformf fromWorldFromBone;
                fromWorldFromBone.setMul(fromWorldFromModel, fromModelFromBone);
                hkQsTransformf toWorldFromBone;
                toWorldFromBone.setMul(toWorldFromModel, toModelFromBone);

                hkQsTransformf worldFromBone;
                worldFromBone.setInterpolate4(fromModelFromBone, toModelFromBone, blendWeightSimd);
                output.accessPoseLocal()[boneIndex].setMulInverseMul(worldFromParentBone, worldFromBone);
                worldFromParentBone = worldFromBone;
            }
        }
    }

    HK_TIMER_END();
}
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_INTERN")
