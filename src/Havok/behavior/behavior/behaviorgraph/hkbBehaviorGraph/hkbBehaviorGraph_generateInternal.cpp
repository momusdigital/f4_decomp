#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"

extern const char str_Ttgenerate[], str_Ttgive_back_to_output_pool[];
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char *getEnd() { return m_end.val(); }
    __forceinline char *getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char *ptr) { m_end = ptr; }

    hkPadSpu<char *> m_start;
    hkPadSpu<char *> m_end;
    hkPadSpu<char *> m_capacity;
    hkPadSpu<char *> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : public Command {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };
};

// The SDK's timer macros (hkMonitorStream.inl), each on one line; the names are the game's own command strings.
#define HK_TIMER_INTERN(STREAM, NAME) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand *__restrict h = reinterpret_cast<hkMonitorStream::TimerCommand *>((STREAM).getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); (STREAM).setEnd((char *)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME); }
#define HK_TIMER_END(NAME) { hkMonitorStream &mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME); }

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};

template <typename T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray() {
        if (wasReallocated() != true)
            hkArray<T>::clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T *m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph;
class hkbGenerator;
struct hkbNodeInfo;
extern int hkBitFieldBase_countOnes(const unsigned int *words, int numBits);
extern void hkbGeneratorPartitionInfo_ctor(void *self);

class hkbGeneratorPartitionInfo {
  public:
    __forceinline void *operator new(hk_size_t, void *p) { return p; }
    __forceinline void operator delete(void *, void *) {}
    hkbGeneratorPartitionInfo() { hkbGeneratorPartitionInfo_ctor(this); }
    void setNumLodBones(const hkaSkeleton &skeleton, hkInt16 numLodBones);
    __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
    __forceinline hkInt16 getNumBones() const { return m_numBones; }
    __forceinline bool isAllPartitions() const {
        // Q14: the count is read into a local before countOnes; the game keeps it in a register across the call.
        const hkInt16 numMaxPartitions = m_numMaxPartitions;
        return numMaxPartitions <= 0 ||
               static_cast<hkInt16>(hkBitFieldBase_countOnes(m_partitionMask, 32)) == numMaxPartitions;
    }
    __forceinline bool hasSameNumBones(const hkbGeneratorPartitionInfo &info, hkInt16 numBonesInOutput) const {
        return (isAllPartitions() && info.isAllPartitions()) || m_numBones == numBonesInOutput;
    }
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

// hkbGeneratorOutput::TrackHeader and TrackMasterHeader: the kit's hkbGeneratorOutput.h has no nested headers yet.
struct hkbGeneratorOutputTrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkFlags<int, hkInt8> m_flags;
    hkInt8 m_type;
};
struct hkbGeneratorOutputTrackMasterHeader {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
};
struct hkbGeneratorOutput::Tracks {
    hkbGeneratorOutputTrackMasterHeader m_masterHeader;
    hkbGeneratorOutputTrackHeader m_trackHeaders[1];
};

// Inline accessors of hkbGeneratorOutput (the kit's header holds the data members only).
enum { TRACK_WORLD_FROM_MODEL = 0, TRACK_POSE = 2 };
static __forceinline bool trackExists(const hkbGeneratorOutput &out, int trackId) {
    return out.m_tracks->m_masterHeader.m_numTracks > trackId &&
           !out.m_tracks->m_trackHeaders[trackId].m_flags.anyIsSet(0x10);
}
static __forceinline int getNumPoseLocal(const hkbGeneratorOutput &out) {
    if (trackExists(out, TRACK_POSE))
        return out.m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
    return 0;
}
static __forceinline int getNumBoneWeights(const hkbGeneratorOutput &out) {
    if (trackExists(out, TRACK_POSE))
        return out.m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
    return 0;
}
static __forceinline hkReal *accessTrackData(hkbGeneratorOutput &out, int trackId) {
    return reinterpret_cast<hkReal *>(reinterpret_cast<char *>(out.m_tracks) +
                                      out.m_tracks->m_trackHeaders[trackId].m_dataOffset);
}
// hkbGeneratorOutput::Track
struct hkbGeneratorOutputTrack {
    __forceinline hkbGeneratorOutputTrack(hkbGeneratorOutputTrackHeader *header, hkReal *data)
        : m_header(header), m_data(data) {}
    __forceinline hkQsTransformf *accessDataQsTransform() { return reinterpret_cast<hkQsTransformf *>(m_data); }
    __forceinline int getNumData() const { return m_header->m_numData; }
    hkbGeneratorOutputTrackHeader *m_header;
    hkReal *m_data;
};
static __forceinline hkbGeneratorOutputTrack accessTrack(hkbGeneratorOutput &out, int trackId) {
    hkbGeneratorOutputTrackHeader *header = &out.m_tracks->m_trackHeaders[trackId];
    return hkbGeneratorOutputTrack(header, accessTrackData(out, trackId));
}
static __forceinline hkReal *accessBoneWeights(hkbGeneratorOutput &out) {
    hkbGeneratorOutputTrack trackInfo = accessTrack(out, TRACK_POSE);
    return reinterpret_cast<hkReal *>(trackInfo.accessDataQsTransform() + trackInfo.getNumData());
}
static __forceinline hkbGeneratorPartitionInfo &accessPartitionInfo(hkbGeneratorOutput &out) {
    return *reinterpret_cast<hkbGeneratorPartitionInfo *>(accessBoneWeights(out) +
                                                          HK_NEXT_MULTIPLE_OF(4, getNumBoneWeights(out)));
}
static __forceinline void clearTracks(hkbGeneratorOutput &out) {
    for (int i = 0; i < out.m_tracks->m_masterHeader.m_numTracks; i++) {
        out.m_tracks->m_trackHeaders[i].m_onFraction = 0.0f;
        out.m_tracks->m_trackHeaders[i].m_flags.andWith(~3);
        if (out.m_tracks->m_trackHeaders[i].m_flags.anyIsSet(12))
            out.m_tracks->m_trackHeaders[i].m_numData = 0;
    }
}

class hkbCharacterSetup {
  public:
    char m_configuration[0x20];
    const hkaSkeleton *m_animationSkeleton;
};
class hkbCharacter {
  public:
    char m_configuration[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char m_runtime[0x40];
    hkbCharacterSetup *m_setup;
    hkbBehaviorGraph *m_behaviorGraph;
};
struct hkbSyncVariableSetup {
    __declspec(align(16)) class hkbVariableValueSet *m_variableValues;
    hkbVariableValueSet *m_characterPropertyValues;
    const int *m_variableIdMap, *m_characterPropertyIdMap;
    class hkbVariableInfo *m_variableInfos, *m_characterPropertyInfos;
    class hkbVariableBounds *m_variableBounds;
    int m_numVariableInfos, m_numCharacterPropertyInfos, m_numMinMaxVariableValues;
    bool m_hasEnableChanged;
    void setRootBehavior(hkbBehaviorGraph &);
    void setCurrentBehavior(hkbBehaviorGraph &);
    void setCharacterSetup(const hkbCharacterSetup &);
};
class hkbGeneratorOutputListener {
  public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void process(const hkbGenerator *, const hkbGeneratorOutput &);
};
class hkbGenerator {
  public:
    virtual void v00();
    virtual void v01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual int copyVariablesToMembers(hkbSyncVariableSetup &, hkbBehaviorGraph &, bool);
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, hkReal);
    virtual bool canRecycleOutput() const;
    char m_state[0x43 - 8];
    hkUint8 m_type;
    hkbNodeInfo *m_nodeInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
};

struct hkbNodeChildInfo {
    hkbGenerator *m_node;
    hkbGenerator *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    enum Flags { FLAG_IGNORE_EVENTS = 1, FLAG_IS_GENERATOR = 1 << 1 };
    hkbGenerator *m_nodeTemplate, *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbGenerator *m_rootwardmostParentClone, *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents, m_countParents;
    hkFlags<Flags, hkInt8> m_flags;
    bool isGenerator() const { return m_flags.anyIsSet(FLAG_IS_GENERATOR); }
};
class hkbBehaviorGraph {
  public:
    class GenerateWorkingData {
      public:
        typedef hkPointerMap<hkbGenerator *, hkbGeneratorOutput *> NodeToOutputMap;
        NodeToOutputMap m_nodeToOutputMap;
        hkbBehaviorGraph &m_behaviorGraph;
        hkbContext &m_context;
        hkbGeneratorOutput &m_output;
        hkVector4f *m_outputTracksBuffer;
        hkUint32 *m_outputTracksBufferOffset;
        hkReal *m_timeOffsets;
        GenerateWorkingData *m_nextData;
        hkReal m_timeOffset;
        hkInt32 m_nodeIndex;
    };
    char m_generator[0xe0];
    hkArray<hkbNodeInfo *> *m_activeNodes;
    char m_runtime[0x1ae - 0xe8];
    hkBool m_checkNodeValidity;
    void generateInternal(GenerateWorkingData &data);
};
// hkbGeneratorOutputUtils statics
extern int hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut);
extern void hkbGeneratorOutputUtils_initOffsets(hkbGeneratorOutput::Tracks *tracks);
extern void hkbGeneratorOutputUtils_copyTrackData(const hkbGeneratorOutput &from, hkbGeneratorOutput &to, bool copyPoseTrack);
extern void hkbGeneratorOutputUtils_copyDataToRootGeneratorOutput(const hkbGeneratorOutput &generatorOutputIn, const hkaSkeleton *skeleton,
                          hkbGeneratorOutput &rootGeneratorOutput);
// hkbReferencePoseGeneratorUtils::generateInternal
extern void hkbReferencePoseGeneratorUtils_generateInternal(const hkQsTransformf &oldWorldFromModel, const hkQsTransformf *referencePose,
                          int numSkeletonBones, hkbGeneratorOutput &output);
// src: PC_PDB_2019 0x14173f250
void hkbBehaviorGraph::generateInternal(GenerateWorkingData &data) {
    hkbSyncVariableSetup syncVariableSetup;
    syncVariableSetup.setRootBehavior(*this);
    syncVariableSetup.setCharacterSetup(*data.m_context.m_character->m_setup);
    data.m_context.m_syncVariableSetup = &syncVariableSetup;
    hkbBehaviorGraph *currentBehavior = 0;
    hkLocalArray<hkbGeneratorOutput *> outputPool(16);
    hkLocalArray<hkbGeneratorOutput *> outputStack(16);
    const hkArray<hkbNodeInfo *> &activeNodes = *data.m_behaviorGraph.m_activeNodes;
    hkStringPtr errorString;
    while (data.m_nodeIndex < activeNodes.getSize()) {
        hkbNodeInfo *nodeInfo = activeNodes[data.m_nodeIndex];
        if (!nodeInfo->isGenerator()) {
            data.m_nodeIndex++;
            continue;
        }
        bool recycled = false;
        hkbGenerator *generator = nodeInfo->m_nodeClone;
        const int numChildren = nodeInfo->m_activeChildren.getSize();
        const hkInt16 numPoseLocal = static_cast<hkInt16>(getNumPoseLocal(data.m_output));
        hkbGeneratorPartitionInfo &partitionInfo = generator->m_partitionInfo;
        if (trackExists(data.m_output, TRACK_POSE) && partitionInfo.hasPartitions())
            partitionInfo.setNumLodBones(*data.m_context.m_character->m_setup->m_animationSkeleton, numPoseLocal);
        hkbGeneratorOutput *output = 0;
        if (numChildren > 0 && generator->canRecycleOutput()) {
            hkbGenerator *child = nodeInfo->m_activeChildren[0].m_nodeClone;
            if (child->m_nodeInfo->m_numParents == 1 && hkUint8(child->m_type - 1) <= 62 &&
                partitionInfo.hasSameNumBones(child->m_partitionInfo, numPoseLocal)) {
                output = data.m_nodeToOutputMap.getWithDefault(child, 0);
                if (getNumPoseLocal(*output) > 0)
                    accessPartitionInfo(*output) = partitionInfo;
                recycled = true;
            }
        }
        if (!recycled) {
            output = data.m_nodeToOutputMap.getWithDefault(nodeInfo->m_nodeClone, 0);
            if (output == 0) {
                hkInt16 numBones = static_cast<hkInt16>(getNumPoseLocal(data.m_output));
                if (partitionInfo.hasPartitions())
                    numBones = partitionInfo.getNumBones();
                for (int i = outputPool.getSize() - 1; i >= 0; i--) {
                    if (getNumPoseLocal(*outputPool[i]) == numBones) {
                        output = outputPool[i];
                        outputPool.removeAt(i);
                        break;
                    }
                }
                if (output == 0) {
                    const int numBytes = hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes(data.m_output.m_tracks->m_masterHeader.m_numBytes,
                                                       getNumPoseLocal(data.m_output), numBones);
                    hkbGeneratorOutput::Tracks *tracks = reinterpret_cast<hkbGeneratorOutput::Tracks *>(
                        hkAllocateStack<hkVector4f>(numBytes >> 4));
                    tracks->m_masterHeader.m_numBytes = numBytes;
                    output = hkAllocateStack<hkbGeneratorOutput>(1);
                    // Q14: the SDK's placement-new hkbGeneratorOutput(tracks); the kit's class has no constructor.
                    if (output != 0) {
                        output->m_tracks = tracks;
                        output->m_deleteTracks = false;
                    }
                    const int numTracks = data.m_output.m_tracks->m_masterHeader.m_numTracks;
                    const int bufferBytes = output->m_tracks->m_masterHeader.m_numBytes;
                    hkString::memCpy16NonEmpty(
                        output->m_tracks, data.m_output.m_tracks,
                        (int(sizeof(hkbGeneratorOutputTrackHeader)) * (numTracks + 1)) >> 4);
                    output->m_tracks->m_masterHeader.m_numBytes = bufferBytes;
                    for (int i = 0; i < numTracks; i++)
                        output->m_tracks->m_trackHeaders[i].m_onFraction = 0.0f;
                    if (getNumPoseLocal(data.m_output) != numBones) {
                        output->m_tracks->m_trackHeaders[TRACK_POSE].m_capacity = numBones;
                        output->m_tracks->m_trackHeaders[TRACK_POSE].m_numData = numBones;
                        hkbGeneratorOutputUtils_initOffsets(tracks);
                    }
                    outputStack.pushBack(output);
                }
                clearTracks(*output);
                hkbGeneratorOutputUtils_copyTrackData(data.m_output, *output, false);
            }
            if (trackExists(*output, TRACK_POSE))
                accessPartitionInfo(*output) = partitionInfo;
        }
        const hkbGeneratorOutput **activeChildrenOutput = hkAllocateStack<const hkbGeneratorOutput *>(numChildren);
        int numActiveChildOutputs = 0;
        for (int i = 0; i < numChildren; i++) {
            hkbGenerator *child = nodeInfo->m_activeChildren[i].m_nodeClone;
            if (child->m_nodeInfo->isGenerator())
                activeChildrenOutput[numActiveChildOutputs++] = data.m_nodeToOutputMap.getWithDefault(child, 0);
        }
        data.m_context.m_behavior = nodeInfo->m_behavior;
        HK_TIMER_BEGIN(str_Ttgenerate);
        if (nodeInfo->m_behavior != currentBehavior) {
            currentBehavior = nodeInfo->m_behavior;
            syncVariableSetup.setCurrentBehavior(*currentBehavior);
        }
        const int reverse = generator->copyVariablesToMembers(syncVariableSetup, *this, false);
        hkbBehaviorGraph *rootBehavior = data.m_context.m_rootBehavior ? data.m_context.m_rootBehavior
                                                                        : data.m_context.m_character->m_behaviorGraph;
        if (!rootBehavior->m_checkNodeValidity || generator->isValid(data.m_context.m_character, errorString)) {
            const hkReal timeOffset = (data.m_timeOffsets == 0) ? 0.0f : data.m_timeOffsets[data.m_nodeIndex];
            generator->generate(data.m_context, activeChildrenOutput, *output, timeOffset);
            if (reverse)
                generator->copyVariablesToMembers(syncVariableSetup, *this, true);
        } else {
            const hkbCharacter *character = data.m_context.m_character;
            const hkaSkeleton *skeleton = character->m_setup->m_animationSkeleton;
            const hkQsTransformf &worldFromModel = *reinterpret_cast<const hkQsTransformf *>(
                accessTrackData(*character->m_generatorOutput, TRACK_WORLD_FROM_MODEL));
            hkbReferencePoseGeneratorUtils_generateInternal(worldFromModel, skeleton->m_referencePose.begin(), skeleton->m_bones.getSize(), *output);
        }
        if (data.m_timeOffsets == 0 && data.m_context.m_generatorOutputListener)
            data.m_context.m_generatorOutputListener->process(nodeInfo->m_nodeTemplate, *output);
        HK_TIMER_END(str_Et);
        data.m_nodeToOutputMap.insert(nodeInfo->m_nodeClone, output);
        HK_TIMER_BEGIN(str_Ttgive_back_to_output_pool);
        for (int i = 0; i < numChildren; i++) {
            hkbGenerator *child = nodeInfo->m_activeChildren[i].m_nodeClone;
            hkbNodeInfo *childInfo = child->m_nodeInfo;
            if (childInfo->isGenerator()) {
                childInfo->m_countParents++;
                if (childInfo->m_numParents == childInfo->m_countParents) {
                    childInfo->m_countParents = 0;
                    if (!recycled)
                        outputPool.pushBack(data.m_nodeToOutputMap.getValue(data.m_nodeToOutputMap.findKey(child)));
                }
            }
        }
        HK_TIMER_END(str_Et);
        if (data.m_nodeIndex == activeNodes.getSize() - 1 && output != &data.m_output) {
            hkbGeneratorOutputUtils_copyDataToRootGeneratorOutput(*output, data.m_context.m_character->m_setup->m_animationSkeleton, data.m_output);
            if (trackExists(data.m_output, TRACK_POSE))
                new (&accessPartitionInfo(data.m_output)) hkbGeneratorPartitionInfo();
            outputPool.pushBack(data.m_nodeToOutputMap.getValue(data.m_nodeToOutputMap.findKey(generator)));
        }
        data.m_nodeIndex++;
        hkDeallocateStack(activeChildrenOutput, numChildren);
    }
    for (int i = outputStack.getSize() - 1; i >= 0; i--) {
        hkbGeneratorOutput *output = outputStack[i];
        hkbGeneratorOutput::Tracks *tracks = output->m_tracks;
        const int numBytes = tracks->m_masterHeader.m_numBytes;
        hkDeallocateStack(output, 1);
        hkDeallocateStack(reinterpret_cast<hkVector4f *>(tracks), numBytes >> 4);
    }
    data.m_context.m_syncVariableSetup = 0;
}
