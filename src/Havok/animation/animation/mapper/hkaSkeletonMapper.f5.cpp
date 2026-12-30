// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x1418733e0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:73
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSkeletonMapper_mapPose_hkQsTransformf {
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.h:60-64 (mapPose signature);
// layouts and offsets from PC_PDB_2019 via donors/141876e40.cpp (same TU, hkaSkeletonMapper.obj);
// body structure from the fnv twin at /tmp/fnvfull/src/fallout/ai/actor_o2_nood_variant.cpp:3386-3529,
// verified against the 1.10.163 listing at 0x1418733e0.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h (member order; offsets from the listing)
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType
    {
        HK_RAGDOLL_MAPPING = 0,
        HK_RETARGETING_MAPPING = 1
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
    struct PartitionMappingRange
    {
        int m_startMappingIndex;   // 0x0
        int m_numMappings;   // 0x4
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
    struct SimpleMapping
    {
        short m_boneA;   // 0x0
        short m_boneB;   // 0x2
        hkQsTransformf m_aFromBTransform;   // 0x10
    };
    // src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapperData.h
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
// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.h:23-45,226
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    enum ConstraintSource
    {
        NO_CONSTRAINTS = 0,
        REFERENCE_POSE = 1,
        CURRENT_POSE = 2
    };
    void mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace, ConstraintSource source) const;   // the target 0x1418733e0
    hkaSkeletonMapperData m_mapping;   // 0x10
};
// src: Havok 2014.1.0 SDK Animation/Animation/Rig/hkaSkeleton.h (member order; verified offsets from donors/141876e40.cpp)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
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
// src: Havok 2014.1.0 SDK Animation/Animation/Rig/hkaBone.h
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};

// src: Havok 2014.1.0 SDK Animation/Animation/Utils/hkaSkeletonUtils.h (callee signatures; addresses in the shared map)
class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& skeleton, short startBoneIndex, short endBoneIndex, hkArray<short,hkContainerHeapAllocator>& chainBones);   // callee 0x141886730
    static void enforceSkeletonConstraintsModelSpace(const hkaSkeleton& skeleton, hkQsTransformf* poseBModelSpace);   // callee 0x1418863a0
    static void enforcePoseConstraintsModelSpace(const hkaSkeleton& skeleton, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace);   // callee 0x141886510
};

// src: PC_PDB_2019 _normalize3TwoAtOnce (static, params A and B) at 0x141876ef0 in this TU (next to
// setMulWithScaling at 0x141876e40); it has no entry in the shared map, so it is carried here by address
// and defined with its body, as the listing shows: both squared lengths packed into one vector, one
// reciprocal square root with midpoint refinement, then both vectors scaled in place.
static void normalize3TwoAtOnce(hkVector4f& A, hkVector4f& B)
{
    hkVector4f lenSq;
    lenSq.setAll(A.lengthSquared<3>());
    lenSq.setXYZ_W(lenSq, B.lengthSquared<3>());
    const hkSimdFloat32 invLenSq = hkSimdFloat32::convert(lenSq.m_quad).sqrtInverse<HK_ACC_MID,HK_SQRT_SET_ZERO>();
    hkVector4f invLenSqVec;
    invLenSqVec.m_quad = invLenSq.m_real;
    A.mul(invLenSqVec.getComponent<0>());
    B.mul(invLenSqVec.getComponent<3>());
}

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h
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
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1.0 hkMonitorStream / hkTimerEntry layout; the record helpers below are the game's inlined
// HK_TIMER_BEGIN_LIST / HK_TIMER_SPLIT_LIST / HK_TIMER_END_LIST expansions (label store, __rdtsc tick store,
// cursor advance), as in donors/141efe840.cpp. TimerBeginListCommand is 0x18 bytes, TimerCommand 0x10.
struct hkTimerEntry { const char* m_label; unsigned int m_ticks; unsigned int m_ticks1; };
struct hkTimerBeginListEntry { const char* m_label; unsigned int m_ticks; unsigned int m_ticks1; const char* m_nameOfFirstSplit; };
struct hkMonitorStreamHolder { unsigned __int64 m_start; hkTimerEntry* m_cursor; unsigned __int64 m_pad; hkTimerEntry* m_end; };
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
// src: the thread-local hkMonitorStream instance slot read at every timer site in the listing (hkMonitorStream_m_instance).
extern unsigned long hkMonitorStream_m_instance;
// src: the HK_TIMER_END_LIST label "lt" (command "l" + type "t" + empty name) at 0x142dba830 in the listing.
extern const char str_lt[];


// src: Havok 2014.1.0 SDK Animation/Animation/Mapper/hkaSkeletonMapper.cpp, mapPose (model-space mapping)
void hkaSkeletonMapper::mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace, hkQsTransformf* poseBModelSpace, ConstraintSource source) const
{
    {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerBeginListEntry* h = reinterpret_cast<hkTimerBeginListEntry*>(mStream.m_cursor);
            h->m_label = "LtMapPoseModelSpace";
            h->m_nameOfFirstSplit = "Stinit";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = reinterpret_cast<hkTimerEntry*>(h + 1);
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = mStream.m_cursor;
            h->m_label = "StsimpleMappings";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numSimpleMappings = m_mapping.m_simpleMappings.getSize();
        for (int i = 0; i < numSimpleMappings; i++)
        {
            hkMath::prefetch128((const char*)&m_mapping.m_simpleMappings[i] + 128);
            const hkaSkeletonMapperData::SimpleMapping& simpleMapping = m_mapping.m_simpleMappings[i];
            poseBModelSpace[simpleMapping.m_boneB].setMul(poseAModelSpace[simpleMapping.m_boneA], simpleMapping.m_aFromBTransform);
            hkMath::prefetch128((const char*)&poseAModelSpace[simpleMapping.m_boneA] + 128);
            hkMath::prefetch128((const char*)&poseBModelSpace[simpleMapping.m_boneB] + 128);
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = mStream.m_cursor;
            h->m_label = "StchainMappings";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numChainMappings = m_mapping.m_chainMappings.getSize();
        for (int i = 0; i < numChainMappings; i++)
        {
            const hkaSkeletonMapperData::ChainMapping& chainMapping = m_mapping.m_chainMappings[i];
            const short startBoneA = chainMapping.m_startBoneA;
            const short endBoneA = chainMapping.m_endBoneA;
            const short startBoneB = chainMapping.m_startBoneB;
            const short endBoneB = chainMapping.m_endBoneB;

            poseBModelSpace[startBoneB].setMul(poseAModelSpace[startBoneA], chainMapping.m_startAFromBTransform);

            hkLocalArray<short> chainBones(endBoneB - startBoneB + 1);
            hkaSkeletonUtils::getBoneChain(*m_mapping.m_skeletonB.val(), startBoneB, endBoneB, chainBones);

            hkVector4f currentEndModelSpacePos;
            currentEndModelSpacePos = originalPoseBLocalSpace[endBoneB].m_translation;
            for (int b = chainBones.getSize() - 2; b >= 1; b--)
            {
                const short bone = chainBones[b];
                currentEndModelSpacePos._setTransformedPos(originalPoseBLocalSpace[bone], currentEndModelSpacePos);
            }
            currentEndModelSpacePos._setTransformedPos(poseBModelSpace[startBoneB], currentEndModelSpacePos);

            {
                const hkVector4f& startModelSpacePos = poseBModelSpace[startBoneB].m_translation;
                hkQsTransformf desiredEndModelSpace;
                desiredEndModelSpace.setMul(poseAModelSpace[endBoneA], chainMapping.m_endAFromBTransform);
                const hkVector4f& desiredEndModelSpacePos = desiredEndModelSpace.m_translation;

                hkVector4f currentDirection;
                currentDirection.setSub(currentEndModelSpacePos, startModelSpacePos);
                hkVector4f desiredDirection;
                desiredDirection.setSub(desiredEndModelSpacePos, startModelSpacePos);

                hkQuaternionf rotationQuaternion;
                if (currentDirection.allExactlyEqualZero<3>() | desiredDirection.allExactlyEqualZero<3>())
                {
                    rotationQuaternion.setIdentity();
                }
                else
                {
                    normalize3TwoAtOnce(currentDirection, desiredDirection);
                    hkQuaternionUtil::_computeShortestRotation(currentDirection, desiredDirection, rotationQuaternion);
                }
                hkQuaternionf currentRot = poseBModelSpace[startBoneB].m_rotation;
                hkQuaternionf temp;
                temp.setMul(rotationQuaternion, currentRot);
                poseBModelSpace[startBoneB].m_rotation = temp;
            }

            for (int b = 1; b < chainBones.getSize() - 1; b++)
            {
                const short childIdx = chainBones[b];
                const short parentIdx = chainBones[b - 1];
                const hkQsTransformf& parentFromChild = originalPoseBLocalSpace[childIdx];
                const hkQsTransformf& modelFromParent = poseBModelSpace[parentIdx];
                poseBModelSpace[childIdx].setMul(modelFromParent, parentFromChild);
            }
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = mStream.m_cursor;
            h->m_label = "StunmappedBones";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        const int numUnmappedBones = m_mapping.m_unmappedBones.getSize();
        if (m_mapping.m_keepUnmappedLocal)
        {
            for (int i = 0; i < numUnmappedBones; i++)
            {
                const short boneIdx = m_mapping.m_unmappedBones[i];
                const short parentIdx = m_mapping.m_skeletonB.val()->m_parentIndices[boneIdx];
                if (parentIdx != -1)
                {
                    const hkQsTransformf& parentFromChild = originalPoseBLocalSpace[boneIdx];
                    const hkQsTransformf& modelFromParent = poseBModelSpace[parentIdx];
                    poseBModelSpace[boneIdx].setMul(modelFromParent, parentFromChild);
                }
                else
                {
                    poseBModelSpace[boneIdx] = originalPoseBLocalSpace[boneIdx];
                }
            }
        }
    }

    {
        {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = mStream.m_cursor;
            h->m_label = "StenforceConstraints";
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }

        switch (source)
        {
        case REFERENCE_POSE:
            hkaSkeletonUtils::enforceSkeletonConstraintsModelSpace(*m_mapping.m_skeletonB.val(), poseBModelSpace);
            break;
        case CURRENT_POSE:
            hkaSkeletonUtils::enforcePoseConstraintsModelSpace(*m_mapping.m_skeletonB.val(), originalPoseBLocalSpace, poseBModelSpace);
            break;
        }
    }

    {
        hkMonitorStreamHolder& mStream = *(hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance);
        if (mStream.m_cursor < mStream.m_end)
        {
            hkTimerEntry* h = mStream.m_cursor;
            h->m_label = str_lt;
            h->m_ticks = (unsigned int)__rdtsc();
            mStream.m_cursor = h + 1;
        }
    }
}
}   // namespace ns_hkaSkeletonMapper_mapPose_hkQsTransformf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141875440  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:301
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN_LIST")
#pragma push_macro("HK_TIMER_END_LIST")
#pragma push_macro("HK_TIMER_SPLIT_LIST")
namespace ns_hkaSkeletonMapper_mapPoseLocalSpaceInternal {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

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

	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;
	};

	static hkMonitorStream& __cdecl getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* __cdecl getEnd() { return m_end.val(); }
	__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool __cdecl memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_TIMER_BEGIN_LIST(NAME, FIRSTSPLIT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTSPLIT; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "St" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "lt"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

template <typename T>
class hkFixedArray
{
public:
	__forceinline T* begin() { return m_data; }
	__forceinline const T* begin() const { return m_data; }
	__forceinline T& operator[](int i) { return m_data[i]; }
	__forceinline const T& operator[](int i) const { return m_data[i]; }
	__forceinline int getSize() const { return m_size; }

protected:
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int n, const char* what = 0)
	{
		(void)what;
		this->m_data = hkAllocateStack<T>(n, what);
		this->m_size = n;
	}

	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack<T>(this->m_data, this->m_size);
	}
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
		: m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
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
			hkArray<T, hkContainerHeapAllocator>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};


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
	hkArray<hkQsTransformf> m_referencePose;
	hkArray<hkReal> m_referenceFloats;
	hkArray<hkStringPtr> m_floatSlots;
	hkArray<LocalFrameOnBone> m_localFrames;
	hkArray<Partition> m_partitions;
};


class hkaAnimationBinding : public hkReferencedObject
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};

	hkStringPtr m_originalSkeletonName;
	hkRefPtr<hkaAnimation> m_animation;
	hkArray<hkInt16> m_transformTrackToBoneIndices;
	hkArray<hkInt16> m_floatTrackToFloatSlotIndices;
	hkArray<hkInt16> m_partitionIndices;
	hkEnum<BlendHint, hkInt8> m_blendHint;
};

class hkaPartitionedAnimationUtility
{
public:
	static hkInt16 __cdecl getNumberOfBonesInPartitions(const hkArray<hkaSkeleton::Partition>& partitions);
	static void __cdecl getPartitionsFromIndices(const hkaSkeleton* skeleton, const hkArray<hkInt16>& partitionIndices, hkArray<hkaSkeleton::Partition>& partitionsOut);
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
		hkQsTransformf m_aFromBTransform;
	};

	struct ChainMapping
	{
		hkInt16 m_startBoneA;
		hkInt16 m_endBoneA;
		hkInt16 m_startBoneB;
		hkInt16 m_endBoneB;
		hkQsTransformf m_startAFromBTransform;
		hkQsTransformf m_endAFromBTransform;
	};

	hkRefPtr<const hkaSkeleton> m_skeletonA;
	hkRefPtr<const hkaSkeleton> m_skeletonB;
	hkArray<hkInt16> m_partitionMap;
	hkArray<PartitionMappingRange> m_simpleMappingPartitionRanges;
	hkArray<PartitionMappingRange> m_chainMappingPartitionRanges;
	hkArray<SimpleMapping> m_simpleMappings;
	hkArray<ChainMapping> m_chainMappings;
	hkArray<hkInt16> m_unmappedBones;
	hkQsTransformf m_extractedMotionMapping;
	hkBool m_keepUnmappedLocal;
	hkEnum<MappingType, hkInt32> m_mappingType;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
	static void __cdecl combinedPoseFromAdditivePoseAndReferencePose(
		const hkQsTransformf* additivePose,
		const hkQsTransformf* referencePose,
		const hkInt16* boneToTrackIndices,
		int startBoneIndex,
		int numBones,
		hkaAnimationBinding::BlendHint additiveHint,
		hkQsTransformf* combinedPoseOut);

	static void __cdecl additivePoseFromCombinedPoseAndReferencePose(
		const hkQsTransformf* combinedPose,
		const hkQsTransformf* referencePose,
		const hkInt16* boneToTrackIndices,
		int startBoneIndex,
		int numBones,
		hkaAnimationBinding::BlendHint additiveHint,
		hkQsTransformf* additivePoseOut);

	hkaSkeletonMapperData m_mapping;

private:
	static void __cdecl setMulWithScaling(
		hkaSkeletonMapperData::MappingType type,
		hkQsTransformf& dst,
		const hkQsTransformf& map,
		const hkQsTransformf& src);

	static void __cdecl mapPoseLocalSpaceInternal(
		const hkaSkeletonMapperData& mapping,
		const hkQsTransformf* poseALocalSpaceOriginal,
		hkQsTransformf* poseBLocalSpaceInOut,
		const hkInt16* boneToTrackIndicesA,
		const hkInt16* boneToTrackIndicesB,
		const hkArray<hkInt16>& partitionIndicesA,
		hkaAnimationBinding::BlendHint blendHint,
		bool mapToFullPose,
		const hkReal* weightsA,
		hkReal* weightsBOut);
};

// src: PC_PDB_2019 0x141876ef0 (_normalize3TwoAtOnce)
// @f4-second-body 0x141876ef0
static void normalize3TwoAtOnce(hkVector4f& A, hkVector4f& B)
{
	hkVector4f lenA;
	lenA.setAll(A.lengthSquared<3>());
	hkVector4f lenSq;
	lenSq.setXYZ_W(lenA, B.lengthSquared<3>());
	lenSq.setSqrtInverse(lenSq);
	A.mul(lenSq.getComponent<0>());
	B.mul(lenSq.getComponent<3>());
}

// src: PC_PDB_2019 0x141876f90 (_getBoneIndexFromPartition)
// @f4-second-body 0x141876f90
static int getBoneIndexFromPartition(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
	return mapToFullPose ? boneIndex : boneIndex - partitionStartIndex + offset;
}

// src: PC_PDB_2019 0x141875440
void hkaSkeletonMapper::mapPoseLocalSpaceInternal(
	const hkaSkeletonMapperData& mapping,
	const hkQsTransformf* poseALocalSpaceOriginal,
	hkQsTransformf* poseBLocalSpaceInOut,
	const hkInt16* boneToTrackIndicesA,
	const hkInt16* boneToTrackIndicesB,
	const hkArray<hkInt16>& partitionIndicesA,
	hkaAnimationBinding::BlendHint blendHint,
	bool mapToFullPose,
	const hkReal* weightsA,
	hkReal* weightsBOut)
{
	HK_TIMER_BEGIN_LIST("MapPoseLocalSpace", "init");

	hkLocalArray<hkaSkeleton::Partition> partitionListA(partitionIndicesA.getSize());
	hkaPartitionedAnimationUtility::getPartitionsFromIndices(mapping.m_skeletonA, partitionIndicesA, partitionListA);

	hkLocalArray<hkaSkeleton::Partition> mappedPartitionListB(partitionIndicesA.getSize());
	for (int i = 0; i < partitionIndicesA.getSize(); i++)
	{
		const int partitionIndexB = mapping.m_partitionMap[partitionIndicesA[i]];
		if (partitionIndexB >= 0)
		{
			mappedPartitionListB.pushBack(mapping.m_skeletonB->m_partitions[partitionIndexB]);
		}
	}

	HK_TIMER_SPLIT_LIST("simpleMappings");

	const bool isAdditive = (blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED || blendHint == hkaAnimationBinding::ADDITIVE);
	const bool isUnpartitioned = partitionIndicesA.isEmpty();

	const hkInt16 numBonesA = (isUnpartitioned || mapToFullPose)
		? static_cast<hkInt16>(mapping.m_skeletonA->m_bones.getSize())
		: hkaPartitionedAnimationUtility::getNumberOfBonesInPartitions(partitionListA);
	const hkInt16 numBonesB = (isUnpartitioned || mapToFullPose)
		? static_cast<hkInt16>(mapping.m_skeletonB->m_bones.getSize())
		: hkaPartitionedAnimationUtility::getNumberOfBonesInPartitions(mappedPartitionListB);

	hkLocalBuffer<hkQsTransformf> poseALocalSpaceTemp(numBonesA);
	const hkQsTransformf* poseALocalSpace;

	int numTempWeights = 0;
	if (weightsBOut == 0)
	{
		numTempWeights = hkMath::max2(numBonesA, numBonesB);
		weightsBOut = hkAllocateStack<hkReal>(numTempWeights);
		weightsA = weightsBOut;
	}

	const bool hasBoneToTrackIndices = (boneToTrackIndicesA != 0) && (boneToTrackIndicesB != 0);

	if (isAdditive)
	{
		combinedPoseFromAdditivePoseAndReferencePose(
			poseALocalSpaceOriginal,
			mapping.m_skeletonA->m_referencePose.begin(),
			boneToTrackIndicesA,
			0,
			numBonesA,
			blendHint,
			poseALocalSpaceTemp.begin());
		poseALocalSpace = poseALocalSpaceTemp.begin();
	}
	else
	{
		poseALocalSpace = poseALocalSpaceOriginal;
	}

	if (!isUnpartitioned)
	{
		const int numPartitionsB = mapping.m_skeletonB->m_partitions.getSize();
		hkLocalBuffer<hkInt16> partitionOffsetsB(numPartitionsB);
		hkString::memSet(partitionOffsetsB.begin(), 0, numPartitionsB * sizeof(hkInt16));

		for (int i = 0; i < partitionIndicesA.getSize(); i++)
		{
			const int partitionIndexB = mapping.m_partitionMap[partitionIndicesA[i]];
			for (int j = partitionIndexB + 1; j < mapping.m_skeletonB->m_partitions.getSize(); j++)
			{
				partitionOffsetsB[j] += mapping.m_skeletonB->m_partitions[partitionIndexB].m_numBones;
			}
		}

		int boneOffsetA = 0;
		for (int p = 0; p < partitionIndicesA.getSize(); p++)
		{
			const int partitionIndexA = partitionIndicesA[p];
			const int partitionIndexB = mapping.m_partitionMap[partitionIndexA];

			if (partitionIndexB < 0)
			{
				continue;
			}

			const hkaSkeleton::Partition& partitionA = mapping.m_skeletonA->m_partitions[partitionIndexA];
			const hkaSkeleton::Partition& partitionB = mapping.m_skeletonB->m_partitions[partitionIndexB];

			const int simpleStart = mapping.m_simpleMappingPartitionRanges[partitionIndexA].m_startMappingIndex;
			const int numSimple = mapping.m_simpleMappingPartitionRanges[partitionIndexA].m_numMappings;
			for (int i = 0; i < numSimple; i++)
			{
				const int mappingIndex = simpleStart + i;
				hkMath::prefetch128(mapping.m_simpleMappings.begin() + mappingIndex + 2);

				const hkaSkeletonMapperData::SimpleMapping& simple = mapping.m_simpleMappings[mappingIndex];
				const int boneIndexA = getBoneIndexFromPartition(mapToFullPose, simple.m_boneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int boneIndexB = getBoneIndexFromPartition(mapToFullPose, simple.m_boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);

				setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[boneIndexB], simple.m_aFromBTransform, poseALocalSpace[boneIndexA]);
				weightsBOut[boneIndexB] = weightsA[boneIndexA];

				hkMath::prefetch128(hkAddByteOffsetConst(&poseALocalSpace[boneIndexA], 128));
				hkMath::prefetch128(hkAddByteOffset(&poseBLocalSpaceInOut[boneIndexB], 128));
			}

			const int chainStart = mapping.m_chainMappingPartitionRanges[partitionIndexA].m_startMappingIndex;
			const int numChains = mapping.m_chainMappingPartitionRanges[partitionIndexA].m_numMappings;
			for (int i = 0; i < numChains; i++)
			{
				const hkaSkeletonMapperData::ChainMapping& chain = mapping.m_chainMappings[chainStart + i];

				hkVector4f endPosA;
				endPosA.setZero();
				hkVector4f endPosB;
				endPosB.setZero();
				hkSimdFloat32 chainLengthA;
				chainLengthA.setZero();

				bool chainValid = true;
				for (hkInt16 boneA = chain.m_endBoneA; boneA > chain.m_startBoneA; boneA = mapping.m_skeletonA->m_parentIndices[boneA])
				{
					const int boneIndexA = getBoneIndexFromPartition(mapToFullPose, boneA, partitionA.m_startBoneIndex, boneOffsetA);
					if (boneIndexA < 0 || (numTempWeights == 0 && weightsA[boneIndexA] == 0.0f))
					{
						chainValid = false;
						break;
					}

					const hkQsTransformf& transA = poseALocalSpace[boneIndexA];
					endPosA._setRotatedDir(transA.m_rotation, endPosA);
					endPosA.add(transA.m_translation);
					chainLengthA = chainLengthA + transA.m_translation.length<3>();
				}

				if (!chainValid)
				{
					continue;
				}

				const int startBoneCheckA = getBoneIndexFromPartition(mapToFullPose, chain.m_startBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				if (numTempWeights <= 0 && weightsA[startBoneCheckA] == 0.0f)
				{
					continue;
				}

				hkVector4f chainScale;
				chainScale.setMul(chain.m_endAFromBTransform.m_scale, chainLengthA);

				int numChainBonesB = 1;
				for (hkInt16 boneB = chain.m_endBoneB; boneB > chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
				{
					const int boneIndexB = getBoneIndexFromPartition(mapToFullPose, boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
					hkQsTransformf& transB = poseBLocalSpaceInOut[boneIndexB];
					hkVector4f scaledTrans = transB.getTranslation();
					scaledTrans.mul(chainScale);
					transB.setTranslation(scaledTrans);
					endPosB._setRotatedDir(transB.m_rotation, endPosB);
					endPosB.add(transB.m_translation);
					numChainBonesB++;
				}

				const int startBoneIndexA = getBoneIndexFromPartition(mapToFullPose, chain.m_startBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int startBoneIndexB = getBoneIndexFromPartition(mapToFullPose, chain.m_startBoneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
				const int endBoneIndexA = getBoneIndexFromPartition(mapToFullPose, chain.m_endBoneA, partitionA.m_startBoneIndex, boneOffsetA);
				const int endBoneIndexB = getBoneIndexFromPartition(mapToFullPose, chain.m_endBoneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);

				setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[startBoneIndexB], chain.m_startAFromBTransform, poseALocalSpace[startBoneIndexA]);

				normalize3TwoAtOnce(endPosA, endPosB);

				hkQuaternionf shortestRotation;
				hkQuaternionUtil::_computeShortestRotation(endPosB, endPosA, shortestRotation);

				hkQuaternionf chainStartRot;
				chainStartRot.m_vec = chain.m_endAFromBTransform.m_translation;

				hkQuaternionf deltaRot;
				deltaRot.setMulInverse(shortestRotation, chainStartRot);

				poseBLocalSpaceInOut[startBoneIndexB].m_rotation.mul(deltaRot);
				poseBLocalSpaceInOut[endBoneIndexB].m_rotation.setMul(chain.m_endAFromBTransform.m_rotation, poseALocalSpace[endBoneIndexA].m_rotation);

				if (numTempWeights == 0)
				{
					hkSimdFloat32 startWeight;
					startWeight.load<1>(&weightsA[startBoneIndexA]);
					hkSimdFloat32 currentWeight;
					currentWeight.load<1>(&weightsA[endBoneIndexA]);
					const hkSimdFloat32 weightDelta = (startWeight - currentWeight) / hkSimdFloat32::fromInt32(numChainBonesB - 1);

					for (hkInt16 boneB = chain.m_endBoneB; boneB >= chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
					{
						const int boneIndexB = getBoneIndexFromPartition(mapToFullPose, boneB, partitionB.m_startBoneIndex, partitionOffsetsB[partitionIndexB]);
						currentWeight.store<1>(&weightsBOut[boneIndexB]);
						currentWeight.add(weightDelta);
					}
				}
			}

			boneOffsetA += partitionA.m_numBones;
		}
	}
	else
	{
		const int numSimpleMappings = mapping.m_simpleMappings.getSize();
		for (int i = 0; i < numSimpleMappings; i++)
		{
			hkMath::prefetch128(mapping.m_simpleMappings.begin() + i + 2);
			const hkaSkeletonMapperData::SimpleMapping& simple = mapping.m_simpleMappings[i];
			int boneA = simple.m_boneA;
			int boneB = simple.m_boneB;
			if (hasBoneToTrackIndices)
			{
				boneA = boneToTrackIndicesA[boneA];
				if (boneA < 0)
				{
					continue;
				}
				boneB = boneToTrackIndicesB[boneB];
			}
			setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[boneB], simple.m_aFromBTransform, poseALocalSpace[boneA]);
			weightsBOut[boneB] = weightsA[boneA];
			hkMath::prefetch128(hkAddByteOffsetConst(&poseALocalSpace[boneA], 128));
			hkMath::prefetch128(hkAddByteOffset(&poseBLocalSpaceInOut[boneB], 128));
		}

		HK_TIMER_SPLIT_LIST("chainMappings");

		const int numChainMappings = mapping.m_chainMappings.getSize();
		for (int i = 0; i < numChainMappings; i++)
		{
			const hkaSkeletonMapperData::ChainMapping& chain = mapping.m_chainMappings[i];
			hkVector4f endPosA;
			endPosA.setZero();
			hkVector4f endPosB;
			endPosB.setZero();
			hkSimdFloat32 chainLengthA;
			chainLengthA.setZero();

			bool chainValid = true;
			for (hkInt16 boneA = chain.m_endBoneA; boneA > chain.m_startBoneA; boneA = mapping.m_skeletonA->m_parentIndices[boneA])
			{
				const hkInt16 trackA = hasBoneToTrackIndices ? boneToTrackIndicesA[boneA] : boneA;
				if (trackA < 0 || (numTempWeights == 0 && weightsA[boneA] == 0.0f))
				{
					chainValid = false;
					break;
				}
				const hkQsTransformf& transA = poseALocalSpace[trackA];
				endPosA._setRotatedDir(transA.m_rotation, endPosA);
				endPosA.add(transA.m_translation);
				chainLengthA = chainLengthA + transA.m_translation.length<3>();
			}

			if (hasBoneToTrackIndices)
			{
				if (!chainValid || boneToTrackIndicesA[chain.m_startBoneA] < 0)
				{
					continue;
				}
				if (numTempWeights <= 0 && weightsA[chain.m_startBoneA] == 0.0f)
				{
					continue;
				}
			}
			else
			{
				if (!chainValid)
				{
					continue;
				}
			}

			hkVector4f chainScale;
			chainScale.setMul(chain.m_endAFromBTransform.m_scale, chainLengthA);

			int numChainBonesB = 1;
			for (hkInt16 boneB = chain.m_endBoneB; boneB > chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
			{
				const hkInt16 trackB = hasBoneToTrackIndices ? boneToTrackIndicesB[boneB] : boneB;
				hkQsTransformf& transB = poseBLocalSpaceInOut[trackB];
				transB.m_translation.mul(chainScale);
				endPosB._setRotatedDir(transB.m_rotation, endPosB);
				endPosB.add(transB.m_translation);
				numChainBonesB++;
			}

			int startBoneIndexA = chain.m_startBoneA;
			int startBoneIndexB = chain.m_startBoneB;
			int endBoneIndexA = chain.m_endBoneA;
			int endBoneIndexB = chain.m_endBoneB;
			if (hasBoneToTrackIndices)
			{
				startBoneIndexA = boneToTrackIndicesA[startBoneIndexA];
				startBoneIndexB = boneToTrackIndicesB[startBoneIndexB];
				endBoneIndexA = boneToTrackIndicesA[endBoneIndexA];
				endBoneIndexB = boneToTrackIndicesB[endBoneIndexB];
			}

			setMulWithScaling(mapping.m_mappingType, poseBLocalSpaceInOut[startBoneIndexB], chain.m_startAFromBTransform, poseALocalSpace[startBoneIndexA]);
			normalize3TwoAtOnce(endPosA, endPosB);

			hkQuaternionf shortestRotation;
			hkQuaternionUtil::_computeShortestRotation(endPosB, endPosA, shortestRotation);

			hkQuaternionf chainStartRot;
			chainStartRot.m_vec = chain.m_endAFromBTransform.m_translation;

			hkQuaternionf deltaRot;
			deltaRot.setMulInverse(shortestRotation, chainStartRot);

			poseBLocalSpaceInOut[startBoneIndexB].m_rotation.mul(deltaRot);
			poseBLocalSpaceInOut[endBoneIndexB].m_rotation.setMul(chain.m_endAFromBTransform.m_rotation, poseALocalSpace[endBoneIndexA].m_rotation);

			if (numTempWeights == 0)
			{
				hkSimdFloat32 startWeight;
				startWeight.load<1>(&weightsA[startBoneIndexA]);
				hkSimdFloat32 currentWeight;
				currentWeight.load<1>(&weightsA[endBoneIndexA]);
				const hkSimdFloat32 weightDelta = (startWeight - currentWeight) / hkSimdFloat32::fromInt32(numChainBonesB - 1);
				for (hkInt16 boneB = chain.m_endBoneB; boneB >= chain.m_startBoneB; boneB = mapping.m_skeletonB->m_parentIndices[boneB])
				{
					const hkInt16 trackB = hasBoneToTrackIndices ? boneToTrackIndicesB[boneB] : boneB;
					currentWeight.store<1>(&weightsBOut[trackB]);
					currentWeight.add(weightDelta);
				}
			}
		}
	}

	if (isAdditive)
	{
		additivePoseFromCombinedPoseAndReferencePose(
			poseBLocalSpaceInOut,
			mapping.m_skeletonB->m_referencePose.begin(),
			boneToTrackIndicesB,
			0,
			numBonesB,
			blendHint,
			poseBLocalSpaceInOut);
	}

	if (numTempWeights > 0)
	{
		hkDeallocateStack<hkReal>(weightsBOut, numTempWeights);
	}

	HK_TIMER_END_LIST();
}
}   // namespace ns_hkaSkeletonMapper_mapPoseLocalSpaceInternal
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN_LIST")
#pragma pop_macro("HK_TIMER_END_LIST")
#pragma pop_macro("HK_TIMER_SPLIT_LIST")
