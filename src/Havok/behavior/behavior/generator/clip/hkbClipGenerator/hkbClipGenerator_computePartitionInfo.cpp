#include "f4_common.h"
#include "hkbContext.h"
#include "types/hkaAnimation.h"

// Havok Behavior and Animation types the shared headers do not carry yet (layouts from the 2019 development symbols).
class hkaMirroredSkeleton;
struct hkbNodeChildInfo;   // element type of the child array the caller passes

class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        hkStringPtr m_name;             // 0x0
        hkInt16 m_startBoneIndex;       // 0x8
        hkInt16 m_numBones;             // 0xa
    };

    hkStringPtr m_name;                         // 0x10
    hkArray<hkInt16> m_parentIndices;           // 0x18
    hkArray<hkInt16> m_bones;                   // 0x28 (hkaBone)
    hkArray<hkQsTransformf> m_referencePose;    // 0x38
    hkArray<hkReal> m_referenceFloats;          // 0x48
    hkArray<hkStringPtr> m_floatSlots;          // 0x58
    hkArray<hkInt16> m_localFrames;             // 0x68 (LocalFrameOnBone)
    hkArray<Partition> m_partitions;            // 0x78
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    hkStringPtr m_originalSkeletonName;                 // 0x10
    hkRefPtr<hkaAnimation> m_animation;                 // 0x18
    hkArray<hkInt16> m_transformTrackToBoneIndices;     // 0x20
    hkArray<hkInt16> m_floatTrackToFloatSlotIndices;    // 0x30
    hkArray<hkInt16> m_partitionIndices;                // 0x40
    hkArray<hkInt16> m_partitionStarts;                 // 0x50
};

class hkaAnimationControl : public hkReferencedObject
{
public:
    hkReal m_currentDeltaFromExtractor;                         // 0x10
    hkUint32 unk14;                                             // 0x14
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkRefPtr<const hkaAnimationBinding> m_animationBinding;     // 0x38
};

class hkaDefaultAnimationControl : public hkaAnimationControl
{
};

// Maps the partitions of one skeleton's animation onto another skeleton.
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    hkRefPtr<const hkaSkeleton> m_skeletonA;      // 0x10
    hkRefPtr<const hkaSkeleton> m_skeletonB;      // 0x18
    hkArray<hkInt16> m_partitionMap;              // 0x20
};

class hkaDefaultAnimationControlMapperData : public hkReferencedObject
{
public:
    const hkaSkeletonMapper* m_mapper;              // 0x10
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    const hkaMirroredSkeleton* getMirroredSkeleton() const;   // 0x141879390

    hkUint64 unk10;                                // 0x10
    hkUint64 unk18;                                // 0x18
    const hkaSkeleton* m_animationSkeleton;         // 0x20
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkUint64 unk10;                                 // 0x10
    hkUint64 unk18;                                 // 0x18
    hkUint64 unk20;                                 // 0x20
    hkUint64 unk28;                                 // 0x28
    hkUint64 unk30;                                 // 0x30
    hkUint64 unk38;                                 // 0x38
    hkUint64 unk40;                                 // 0x40
    hkUint64 unk48;                                 // 0x48
    hkUint64 unk50;                                 // 0x50
    hkUint64 unk58;                                 // 0x58
    hkUint64 unk60;                                 // 0x60
    hkUint64 unk68;                                 // 0x68
    hkUint64 unk70;                                 // 0x70
    const hkbCharacterSetup* m_setup;               // 0x78
};

// The generator's partition table: a bone mask, a partition mask and the counts the child generators agree on.
class hkbGeneratorPartitionInfo
{
public:
    void initWithPartitionIndices(const hkaSkeleton& skeleton, const hkInt16* indices, int count);   // 0x141872530
    void initWithAllPartitions(const hkaSkeleton& skeleton);                                          // 0x141872680
    void mirror(const hkaSkeleton& skeleton, const hkaMirroredSkeleton& mirroredSkeleton);            // 0x141872770

    hkUint32 m_boneMask[8];         // 0x00
    hkUint32 m_partitionMask;       // 0x20
    hkInt16 m_numBones;             // 0x24
    hkInt16 m_numMaxPartitions;     // 0x26
};

class hkbClipTriggerArray;

class hkbClipGenerator : public hkReferencedObject
{
public:
    enum PlaybackMode
    {
        MODE_SINGLE_PLAY = 0,
        MODE_LOOPING = 1,
        MODE_USER_CONTROLLED = 2,
        MODE_PING_PONG = 3
    };

    enum Flags
    {
        FLAG_MIRROR = 4
    };

    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& activeChildren, const hkbContext& context);

    hkUint64 unk10;                                             // 0x10 (hkbBindable / hkbNode / hkbGenerator base)
    hkUint64 unk18;                                             // 0x18
    hkUint64 unk20;                                             // 0x20
    hkUint64 unk28;                                             // 0x28
    hkUint64 unk30;                                             // 0x30
    hkUint64 unk38;                                             // 0x38
    hkUint64 unk40;                                             // 0x40
    hkUint64 unk48;                                             // 0x48
    hkbGeneratorPartitionInfo m_partitionInfo;                 // 0x50
    hkUint64 unk78;                                             // 0x78
    hkUint64 unk80;                                             // 0x80
    hkStringPtr m_animationBundleName;                          // 0x88
    hkStringPtr m_animationName;                                // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                   // 0x98
    hkUint32 m_userPartitionMask;                               // 0xa0
    hkReal m_cropStartAmountLocalTime;                          // 0xa4
    hkReal m_cropEndAmountLocalTime;                            // 0xa8
    hkReal m_startTime;                                         // 0xac
    hkReal m_playbackSpeed;                                     // 0xb0
    hkReal m_enforcedDuration;                                  // 0xb4
    hkReal m_userControlledTimeFraction;                        // 0xb8
    hkInt16 m_animationBindingIndex;                            // 0xbc
    hkEnum<PlaybackMode, hkInt8> m_mode;                        // 0xbe
    hkInt8 m_flags;                                             // 0xbf
    hkArray<hkUint8> m_animDatas;                               // 0xc0 (hkaAnimationSampleOnlyJob::AnimationData)
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;    // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;           // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;         // 0xe0
    hkaAnimationBinding* m_binding;                             // 0xe8
    int m_numAnimationTracks;                                   // 0xf0
    hkUint32 unkF4;                                             // 0xf4
    hkQsTransformf m_extractedMotion;                           // 0x100
    hkArray<hkVector4f, hkContainerHeapAllocator> m_echos;      // 0x130 (hkbClipGenerator::Echo, 16 bytes)
    hkReal m_localTime;                                         // 0x140
    hkReal m_time;                                              // 0x144
    hkReal m_previousUserControlledTimeFraction;                // 0x148
    int m_bufferSize;                                           // 0x14c
    hkBool m_atEnd;                                             // 0x150
    hkBool m_ignoreStartTime;                                   // 0x151
    hkBool m_pingPongBackward;                                  // 0x152
};

struct hkaPartitionedAnimationUtility
{
    static void getMappedPartitionIndices(const hkInt16* partitionMap, const hkInt16* partitionIndices,
                                          int numPartitionIndices, const hkaSkeleton* skeletonB,
                                          hkInt16* partitionIndicesBOut);   // 0x1419895e0
};

// A short array whose first storage comes from the thread's Havok stack and that moves to the heap when it grows past
// the capacity it was built with.
template <typename T>
class hkStackArrayStandin : public hkArrayBase<T>
{
public:
    __forceinline explicit hkStackArrayStandin(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        m_stackMemory = this->m_data;
    }

    __forceinline void setSize(int size)
    {
        this->_setSize(hkContainerHeapAllocator::s_alloc, size);
    }

    __forceinline void release()
    {
        if (m_stackMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack(m_stackMemory, m_initialCapacity);
        this->_clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
    }

private:
    T* m_stackMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418ac380
void hkbClipGenerator::computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>& activeChildren, const hkbContext& context)
{
    // Q14: a check the optimizer folds away before the first read of this and context. With it the entry block does not
    // read the parameters, which puts the saved registers rbx, rsi and r13 into the parameter home slots ahead of the
    // hkResult temporary, as in the game's frame.
    bool guard = false;
    if (guard)
    {
        return;
    }

    const hkaDefaultAnimationControl* control = m_animationControl;
    if (!control)
    {
        return;
    }

    const hkaAnimationBinding* binding = control->m_animationBinding;
    if (!binding)
    {
        return;
    }

    const hkaSkeleton& skeleton = *context.m_character->m_setup->m_animationSkeleton;
    const int numPartitions = binding->m_partitionIndices.getSize();
    hkbGeneratorPartitionInfo& partitionInfo = m_partitionInfo;
    if (numPartitions > 0)
    {
        if (!m_mapperData)
        {
            partitionInfo.initWithPartitionIndices(skeleton, binding->m_partitionIndices.begin(), numPartitions);
        }
        else
        {
            const hkaSkeletonMapper* mapper = m_mapperData->m_mapper;
            hkStackArrayStandin<hkInt16> mappedParititonIndices(binding->m_partitionIndices.getSize());
            mappedParititonIndices.setSize(binding->m_partitionIndices.getSize());
            hkaPartitionedAnimationUtility::getMappedPartitionIndices(
                mapper->m_partitionMap.begin(), binding->m_partitionIndices.begin(), binding->m_partitionIndices.getSize(),
                mapper->m_skeletonB, mappedParititonIndices.begin());
            partitionInfo.initWithPartitionIndices(skeleton, mappedParititonIndices.begin(), mappedParititonIndices.getSize());
            mappedParititonIndices.release();
        }

        if (m_flags & FLAG_MIRROR)
        {
            const hkbCharacterSetup* setup = context.m_character->m_setup;
            const hkaMirroredSkeleton* mirroredSkeleton = setup->getMirroredSkeleton();
            partitionInfo.mirror(skeleton, *mirroredSkeleton);
        }
    }
    else if (skeleton.m_partitions.getSize() > 0)
    {
        partitionInfo.initWithAllPartitions(skeleton);
    }
}
