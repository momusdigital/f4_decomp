// Functions of Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include "shared/hkBitFieldStorage.h"

// @f4 0x142020580  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:630
namespace ns_hkbCpuUtils_canModifyOnSpu {
struct hkbModifier;

struct hkbModifier
{
    uint8_t pad0[0x43];
    unsigned char m_type; // +0x43
};


bool hkbCpuUtils_canModifyOnSpu(hkbModifier* mod)
{
    return (mod->m_type < 0x5c);
}
}   // namespace ns_hkbCpuUtils_canModifyOnSpu

// @f4 0x142020b10  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:892
namespace ns_hkbCpuUtils_computeSpuBytes_hkbModifier {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
class hkMonitorStream {
public:
    struct TimerCommand {
        const char* name;
        unsigned time0, time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    void timer(const char* name) {
        if (m_end < m_capacityMinus16) {
            TimerCommand* t = reinterpret_cast<TimerCommand*>(m_end);
            t->name = name;
            t->time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char*>(t + 1);
        }
    }
};

struct hkbGeneratorOutput {
    enum TrackFlags { TRACK_FLAG_16 = 16 };
    enum TrackTypes {};
    struct TrackHeader {
        short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, signed char> m_flags;
        hkEnum<TrackTypes, signed char> m_type;
    };
    struct TrackMasterHeader {
        int m_numBytes, m_numTracks;
        char m_unused[8];
    };
    struct Tracks {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
        int poseSize() const {
            return m_masterHeader.m_numTracks > 2 && m_trackHeaders[2].m_flags.noneIsSet(TRACK_FLAG_16)
                       ? m_trackHeaders[2].m_numData
                       : 0;
        }
        hkQsTransformf* data(int track) {
            return reinterpret_cast<hkQsTransformf*>(this +
                                                     m_trackHeaders[track].m_dataOffset);
        }
    };
    Tracks* m_tracks;
};
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
};
struct hkbCharacterSetup { char m_setupData[32]; const hkaSkeleton* m_animationSkeleton; };
struct hkbCharacter { char m_characterData[120]; hkbCharacterSetup* m_setup; };
struct hkbContext { hkbCharacter* m_character; };
class hkbBehaviorGraph {
public:
    class GenerateWorkingData {
    public:
        char m_nodeToOutputMap[16];
        hkbBehaviorGraph& m_behaviorGraph;
        const hkbContext& m_context;
        hkbGeneratorOutput& m_output;
    };
};
class hkbModifier {
public:
    char m_bindableData[67]; unsigned char m_type;
    char m_nodeInfoAndEnable[20];
};
struct hkbBoneIndexArray { char m_bindable[48]; hkArray<short> m_boneIndices; };
struct hkbBoneWeightArray { char m_bindable[48]; hkArray<float> m_boneWeights; };
struct hkbPoweredRagdollControlsModifier : hkbModifier {
    char m_controlData[40]; hkbBoneIndexArray* m_bones; hkUlong m_worldFromModelModeData;
    hkbBoneWeightArray* m_boneWeights;
};
struct hkbRigidBodyRagdollControlsModifier : hkbModifier {
    char m_controlData[72]; hkbBoneIndexArray* m_bones;
};
struct hkbKeyframeBonesModifier : hkbModifier {
    struct KeyframeInfo;
    hkArray<KeyframeInfo> m_keyframeInfo;
    hkbBoneIndexArray* m_keyframedBonesList;
};
struct hkbAttributeModifier : hkbModifier {
    struct Assignment { int m_attributeIndex; float m_value; };
    hkArray<Assignment> m_assignments;
};
class hkbCpuUtils {
public:
    static int computeSpuBytesForMirroredSkeleton(const hkaSkeleton&);
    static int computeSpuBytes(hkbModifier*, hkbBehaviorGraph::GenerateWorkingData&);
};

static inline int alignedTransferSize(int bytes) { return (bytes + 127) & ~127; }

// src: PC_PDB_2019 0x142020b10
int hkbCpuUtils::computeSpuBytes(hkbModifier* node, hkbBehaviorGraph::GenerateWorkingData& data) {
    hkMonitorStream::getInstance()->timer("TtcomputeSpuBytes - Mod");
    int size = 0;
    switch (node->m_type) {
        case 0x48: size = 128; break;
    case 0x4b: size = 128; break;
    case 0x4c: size = 128; break;
    case 0x4d: size = 128; break;
    case 0x4e: size = 128; break;
    case 0x52: size = 128; break;
    case 0x54: size = 128; break;
    case 0x57: size = 128; break;
    case 0x55: {
        const hkbPoweredRagdollControlsModifier* controls = static_cast<hkbPoweredRagdollControlsModifier*>(node);
        size = 256;
        if (controls->m_bones) size += alignedTransferSize(2 * controls->m_bones->m_boneIndices.getSize());
        if (controls->m_boneWeights) size += alignedTransferSize(4 * controls->m_boneWeights->m_boneWeights.getSize());
        break;
    }
    case 0x56: {
        const hkbRigidBodyRagdollControlsModifier* controls = static_cast<hkbRigidBodyRagdollControlsModifier*>(node);
        size = 256;
        if (controls->m_bones) size += alignedTransferSize(2 * controls->m_bones->m_boneIndices.getSize());
        break;
    }
    case 0x4f: {
        const hkbKeyframeBonesModifier* keys = static_cast<hkbKeyframeBonesModifier*>(node);
        size = 128;
        if (keys->m_keyframedBonesList) size += alignedTransferSize(2 * keys->m_keyframedBonesList->m_boneIndices.getSize());
        if (keys->m_keyframeInfo.getSize() > 0) size += alignedTransferSize(48 * keys->m_keyframeInfo.getSize());
        break;
    }
        case 0x42: size = 256; break;
    case 0x58: size = 256; break;
    case 0x5b: size = 256; break;
    case 0x41: {
        const hkbAttributeModifier* attributes = static_cast<hkbAttributeModifier*>(node);
        size = 128;
        if (attributes->m_assignments.getSize() > 0) size += alignedTransferSize(8 * attributes->m_assignments.getSize());
        break;
    }
    case 0x51:
        size = 128 + computeSpuBytesForMirroredSkeleton(*data.m_context.m_character->m_setup->m_animationSkeleton);
        size += alignedTransferSize(48 * data.m_output.m_tracks->poseSize());
        break;
    case 0x50:
        size = 256 + alignedTransferSize(2 * data.m_context.m_character->m_setup->m_animationSkeleton->m_parentIndices.getSize());
        break;
    }
    hkMonitorStream::getInstance()->timer(str_Et);
    return size;
}
}   // namespace ns_hkbCpuUtils_computeSpuBytes_hkbModifier

// @f4 0x142020d80  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:1106
namespace ns_hkbCpuUtils_computeSpuBytesForBehavior {
struct hkbGenerator
{
    uint8_t pad00[0xc8];
};

struct hkbBehaviorGraphData
{
    uint8_t pad00[0x18];
    int m_attributeDefaults_m_size;
    uint8_t pad1c[0xc];
    int m_variableInfos_m_size;
    uint8_t pad2c[0xc];
    int m_characterPropertyInfos_m_size;
};

struct hkbBehaviorGraph
{
    hkbGenerator base;
    hkbBehaviorGraphData* m_spuData;
};

class hkbCpuUtils
{
public:
    // src: PC_PDB_2019
    static int computeSpuBytesForBehavior(hkbBehaviorGraph const& behavior);
};

int hkbCpuUtils::computeSpuBytesForBehavior(hkbBehaviorGraph const& behavior)
{
    int totalBytes = 0;
    hkbBehaviorGraphData const* data = behavior.m_spuData;
    if (data)
    {
        const int transitionCount = data->m_variableInfos_m_size;
        const int stateMachineCount = data->m_characterPropertyInfos_m_size;
        totalBytes += (data->m_attributeDefaults_m_size * 4 + 127) & ~127;
        totalBytes += (transitionCount * 6 + 127) & ~127;
        totalBytes += (transitionCount * 4 + 127) & ~127;
        totalBytes += (stateMachineCount * 6 + 127) & ~127;
        totalBytes += (stateMachineCount * 4 + 127) & ~127;
    }
    return totalBytes;
}
}   // namespace ns_hkbCpuUtils_computeSpuBytesForBehavior

// @f4 0x142020df0  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:1128
int64_t hkbCpuUtils_computeSpuBytesForMirroredSkeleton(int64_t animationSkeleton)
{
  return (uint64_t)
         ((*(int *)(animationSkeleton + 0x30) * 0x10 + 0x8fU & 0xffffff80) +
         ((*(int *)(animationSkeleton + 0x30) * 2 + 0x7fU & 0xffffff80) + 0x40) * 2) +
         ((uint64_t)*(uint32_t *)(animationSkeleton + 0x80) * 2 + 0x7f & 0xffffffffffffff80);
}

// @f4 0x142020e30  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:1148
namespace ns_hkbCpuUtils_flattenModifiers {
struct hkbModifier;
struct BehaviorGraph;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

class hkbNodeChildInfo;
struct hkbNodeInfo
{
    uint8_t pad0[0x28];
    hkbNodeChildInfo* m_activeChildren_m_data;
    int32_t m_activeChildren_m_size;
};

class hkbVariableBindingSet;
struct hkbModifier
{
    uint8_t pad0[0x10];
    hkbVariableBindingSet* m_variableBindingSet;
    uint8_t pad18[0x2b];
    uint8_t m_type;
    uint8_t pad44[0x4];
    hkbNodeInfo* m_nodeInfo;
    uint8_t m_enable;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);

void hkbCpuUtils_flattenModifiers(hkbModifier* __restrict rootModifierClone, BehaviorGraph& rootBehavior, Object* modifiersLeafFirst)
{
    hkbNodeInfo* behaviorData = rootModifierClone->m_nodeInfo;
    int count = behaviorData->m_activeChildren_m_size;
    if (0 == count)
    {
        int key = rootModifierClone->m_type;
        switch (key)
        {
        case 64: case 73: case 74: case 83: case 89:
            return;
        default:
            break;
        }
        if (modifiersLeafFirst->m8 == (modifiersLeafFirst->mc & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, modifiersLeafFirst, 8);
        }
        *(hkbModifier**)((uint8_t*)modifiersLeafFirst->m0 + (int64_t)modifiersLeafFirst->m8 * 8) = rootModifierClone;
        modifiersLeafFirst->m8 = 1 + (modifiersLeafFirst->m8);
        return;
    }
    if (rootModifierClone->m_enable == 0)
    {
        return;
    }
    if (rootModifierClone->m_variableBindingSet != 0)
    {
        if ((&modifiersLeafFirst->m8)[0] == (modifiersLeafFirst->mc & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, modifiersLeafFirst, 8);
        }
        *(hkbModifier**)((uint8_t*)modifiersLeafFirst->m0 + (int64_t)modifiersLeafFirst->m8 * 8) = rootModifierClone;
        modifiersLeafFirst->m8 = modifiersLeafFirst->m8 + 1;
    }
    int64_t remaining = count;
    if (remaining > 0)
    {
        int64_t offset;
        offset = 0;
        do
        {
            hkbModifier* child;
            child = *(hkbModifier**)((uint8_t*)behaviorData->m_activeChildren_m_data + offset + 8);
            hkbCpuUtils_flattenModifiers(child, rootBehavior, modifiersLeafFirst);
            offset += 0x18;
        } while (--remaining != 0);
    }
}
}   // namespace ns_hkbCpuUtils_flattenModifiers

// @f4 0x142020f40  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:72
// src: PC_PDB_2019 0x142020f40
int _getOutputIndexFromPool(hkArray<int>& outputPoolIndices, hkArray<hkUint16>& outputPoolSizes, hkUint16 numBonesForGenerator)
{
    int outputIndex = -1;
    for (int i = outputPoolIndices.getSize() - 1; i >= 0; --i)
    {
        if (outputPoolSizes[i] == numBonesForGenerator)
        {
            outputIndex = outputPoolIndices[i];
            outputPoolIndices.removeAt(i);
            outputPoolSizes.removeAt(i);
            break;
        }
    }
    return outputIndex;
}

// @f4 0x142020fe0  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:649
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace ns_computeMapperDataSizeForSpu {
// Havok's round-up-to-alignment macro.
#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE) (((VALUE) + ((ALIGNMENT) - 1)) & (~((ALIGNMENT) - 1)))

class hkLocalFrame;

class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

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

    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransform> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING = 0,
        HK_RETARGETING_MAPPING = 1
    };

    struct PartitionMappingRange
    {
        int m_startMappingIndex;
        int m_numMappings;
    };

    struct SimpleMapping
    {
        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransform m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransform m_startAFromBTransform;
        hkQsTransform m_endAFromBTransform;
    };

    hkRefPtr<hkaSkeleton> m_skeletonA;
    hkRefPtr<hkaSkeleton> m_skeletonB;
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

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkaSkeletonMapperData m_mapping;
};

// Name and fields are guesses: a mapper plus three bone index arrays.
class hkbMapperData : public hkReferencedObject
{
public:
    const hkaSkeletonMapper* m_mapper;
    hkArray<hkInt16> m_boneIndicesA;        // guessed name
    hkArray<hkInt16> m_boneIndicesB;        // guessed name
    hkArray<hkInt16> m_boneIndicesC;        // guessed name
};

class hkbCpuUtils
{
public:
    static int computeMapperDataSizeForSpu(const hkbMapperData& mapperData, bool isClipAdditive);
};

// src: PC_PDB_2019 0x142020fe0
int hkbCpuUtils::computeMapperDataSizeForSpu(const hkbMapperData& mapperData, bool isClipAdditive)
{
    const hkaSkeletonMapper* mapper = mapperData.m_mapper;
    const hkaSkeletonMapperData& mapping = mapper->m_mapping;

    int size = HK_NEXT_MULTIPLE_OF(128, sizeof(hkbMapperData));
    size += HK_NEXT_MULTIPLE_OF(128, mapperData.m_boneIndicesA.getSize() * sizeof(hkInt16));
    size += HK_NEXT_MULTIPLE_OF(128, mapperData.m_boneIndicesB.getSize() * sizeof(hkInt16));
    size += HK_NEXT_MULTIPLE_OF(128, mapperData.m_boneIndicesC.getSize() * sizeof(hkInt16));

    size += HK_NEXT_MULTIPLE_OF(128, sizeof(hkaSkeletonMapper));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_unmappedBones.getSize() * sizeof(hkInt16));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_simpleMappings.getSize() * sizeof(hkaSkeletonMapperData::SimpleMapping));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_chainMappings.getSize() * sizeof(hkaSkeletonMapperData::ChainMapping));

    size += HK_NEXT_MULTIPLE_OF(128, sizeof(hkaSkeleton));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonA->m_parentIndices.getSize() * sizeof(hkInt16));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonA->m_bones.getSize() * sizeof(hkaBone));

    size += HK_NEXT_MULTIPLE_OF(128, sizeof(hkaSkeleton));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonB->m_parentIndices.getSize() * sizeof(hkInt16));
    size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonB->m_bones.getSize() * sizeof(hkaBone));

    if (mapping.m_mappingType == hkaSkeletonMapperData::HK_RETARGETING_MAPPING)
    {
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_partitionMap.getSize());
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_simpleMappingPartitionRanges.getSize() * sizeof(hkaSkeletonMapperData::PartitionMappingRange));
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_chainMappingPartitionRanges.getSize() * sizeof(hkaSkeletonMapperData::PartitionMappingRange));
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonA->m_partitions.getSize() * sizeof(hkaSkeleton::Partition));
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonA->m_referencePose.getSize() * sizeof(hkQsTransform));
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonA->m_referencePose.getSize() * sizeof(hkQsTransform));
        size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonB->m_referencePose.getSize() * sizeof(hkQsTransform));
        if (isClipAdditive)
        {
            size += HK_NEXT_MULTIPLE_OF(128, mapping.m_skeletonB->m_bones.getSize() * sizeof(hkQsTransform));
        }
    }
    return size;
}
}   // namespace ns_computeMapperDataSizeForSpu
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x142021170  Havok/behavior/behavior/multithreaded/cpu/hkbCpuUtils.cpp:58
namespace ns_canRecycleOutput {

// Forced inline: Havok HK_FORCE_INLINE SSE2 hkMath::countBitsSet
static __forceinline int hkCountBitsSet(unsigned int value)
{
    const __m128i m1 = _mm_set1_epi8(0x55);
    const __m128i m2 = _mm_set1_epi8(0x33);
    const __m128i m4 = _mm_set1_epi8(0x0f);

    __m128i v = _mm_cvtsi32_si128(static_cast<int>(value));
    v = _mm_add_epi8(_mm_and_si128(v, m1), _mm_and_si128(_mm_srli_epi16(v, 1), m1));
    v = _mm_add_epi8(_mm_and_si128(v, m2), _mm_and_si128(_mm_srli_epi16(v, 2), m2));
    v = _mm_and_si128(_mm_add_epi8(v, _mm_srli_epi16(v, 4)), m4);
    __m128i acc = _mm_sad_epu8(v, _mm_setzero_si128());
    acc = _mm_add_epi32(_mm_shuffle_epi32(acc, _MM_SHUFFLE(1, 0, 3, 2)), acc);
    return _mm_cvtsi128_si32(acc);
}

template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits)
    {
        int count = 0;
        int numShifts = (numBits - 1) & 31;
        unsigned int mask = ((~(~0u << numShifts)) << 1) | 1u;
        int numWords = (numBits + 31) >> 5;
        for (int i = numWords - 1; i >= 0; --i) {
            unsigned int c = words[i] & mask;
            mask = 0xffffffffu;
            count += hkCountBitsSet(c);
        }
        return count;
    }
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > hkBitField;

struct hkbGeneratorPartitionInfo
{
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32,
    };

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool hasPartitions() const
    {
        return m_numMaxPartitions > 0;
    }

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool isAllPartitions() const
    {
        return !hasPartitions() || ((short)hkBitField::countOnes(m_partitionMask, MAX_NUM_PARTITIONS) == m_numMaxPartitions);
    }

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool hasSameNumBones(const hkbGeneratorPartitionInfo& info, short numBonesInOutput) const
    {
        return (isAllPartitions() && info.isAllPartitions()) || m_numBones == numBonesInOutput;
    }

    unsigned int m_boneMask[(MAX_NUM_BONES + 31) / 32];
    unsigned int m_partitionMask[(MAX_NUM_PARTITIONS + 31) / 32];
    short m_numBones;
    short m_numMaxPartitions;
};

class hkbNode;
class hkbBehaviorGraph;

struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    char m_ignoreEvents;
    char m_reset;
    char m_syncToParent;
    char m_stopped;
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
};

class hkbNode : public hkReferencedObject
{
public:
    virtual void collectBindables(); virtual void copyVariablesToMembers(); virtual void copyVariableToEnable(); virtual void activate();
    virtual void update(); virtual void handleEvent(); virtual void deactivate(); virtual void getMaxNumChildren();
    virtual void getChildren(); virtual void isValid(); virtual void precompute(); virtual void cloneNode();
    virtual void createInternalState(); virtual void getInternalState(); virtual void getInternalStateUser(); virtual void setInternalState();
    virtual void setInternalStateUser(); virtual void getActiveEvents(); virtual void getActiveVariablesSpecial();

    char m_bindablePad[0x30 - 0x10];
    unsigned long long m_userData;
    const char* m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbNode
{
public:
    virtual void generate() const = 0;
    virtual bool canRecycleOutput() const;

    // Forced inline: Havok HK_FORCE_INLINE in hkbGenerator.inl
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return m_partitionInfo;
    }

    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    char m_pad[4];
};

// src: Havok Behavior SDK (hkbCpuUtils output recycling check)
bool canRecycleOutput(const hkbNodeInfo& nodeInfo, const void* data, short numBonesInOutput)
{
    const hkbGenerator* gen = static_cast<const hkbGenerator*>(nodeInfo.m_nodeClone);
    if (nodeInfo.m_activeChildren.getSize() > 0 || gen->m_type == 6) {
        if (gen->canRecycleOutput()) {
            const hkbGenerator* childGen = static_cast<const hkbGenerator*>(nodeInfo.m_activeChildren[0].m_nodeClone);
            if (childGen->m_nodeInfo->m_numParents == 1) {
                if (gen->getPartitionInfo().hasSameNumBones(childGen->getPartitionInfo(), numBonesInOutput)) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_canRecycleOutput

// @f4 0x142021230  Havok/behavior/behavior/generator/script/hkbScriptGenerator.h:70
int hkStringPtr_getLength(void* obj);

float hkbScriptGenerator_hasGenerateScript(char* obj)
{
    int result = hkStringPtr_getLength(obj + 0xa0);
    return (float)(result != 0);
}
