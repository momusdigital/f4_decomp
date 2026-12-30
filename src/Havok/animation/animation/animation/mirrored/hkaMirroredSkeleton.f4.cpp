// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkaMirroredSkeleton.h"

// @f4 0x141987010  Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton.cpp:370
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
class hkaPose {
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose, m_modelPose;
    hkArray<unsigned> m_boneFlags;
    hkBool m_modelInSync, m_localInSync;
    hkArray<float> m_floatSlotValues;
public:
    __forceinline hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false) {
        int bones = skeleton->m_bones.getSize();
        int aligned = (bones + 3) & ~3;
        m_modelPose.reserveExactly(aligned);
        m_localPose.reserveExactly(aligned);
        m_boneFlags.reserveExactly(aligned);
        m_modelPose.setSize(bones);
        m_localPose.setSize(bones);
        m_boneFlags.setSize(bones);
        int floats = m_skeleton->m_floatSlots.getSize();
        m_floatSlotValues.reserveExactly((floats + 3) & ~3);
        m_floatSlotValues.setSize(floats, 0.0f);
    }
    ~hkaPose();
    void setToReferencePose();
};
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseModelSpace(const hkaPose*);
// src: PC_PDB_2019 0x141987010
void hkaMirroredSkeleton::setAllBoneInvariantsFromReferencePose(const hkQuaternionf& worldAxis, float tolerance) {
    hkaPose pose(m_skeleton);
    pose.setToReferencePose();
    setAllBoneInvariantsFromSymmetricPose(worldAxis, tolerance, hkaPose_getSyncedPoseModelSpace(&pose).begin());
}

// @f4 0x141987a10  Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton.cpp:322
namespace ns_hkaMirroredSkeleton_computePartitionPairingFromNames {
// src: PC_PDB_2019 0x141987a10
// hkaMirroredSkeleton::computePartitionPairingFromNames
// Minimal stand-ins for the Havok types this function touches.


// src: PC_PDB_2019 0x141987a10
template <typename T>
class hkArrayBase
{
public:
    T* m_data;                                            // +0x00
    int m_size;                                           // +0x08
    int m_capacityAndFlags;                               // +0x0c
};

// A skeleton partition: name followed by its bone-index range.
// src: PC_PDB_2019 0x141987a10
class Partition
{
public:
    hkStringPtr m_name;                                   // +0x00
    char m_remainder[8];                                  // +0x08
};

// Only the partition array is read by this function.
// src: PC_PDB_2019 0x141987a10
class hkaSkeleton
{
public:
    char m_remainder[120];                                // +0x00
    Partition* m_partitions;                    // +0x78
    int m_numPartitions;                                  // +0x80
    char m_tail[4];                                       // +0x84
};

// The engine's container allocator; the fifth slot of its vtable frees a block.
class Allocator;
class AllocatorVTable
{
public:
    void* m_slots[4];                                                        // +0x00
    void (*m_deallocate)(Allocator* allocator, char const* block, unsigned int size); // +0x20
};
class Allocator
{
public:
    AllocatorVTable* m_vtable;                                               // +0x00
};
extern "C" Allocator hkContainerTempAllocator_s_alloc;

// src: PC_PDB_2019 0x141987a10
class hkStringBuf
{
public:
    enum ReplaceType
    {
        REPLACE_ALL = 0,
        REPLACE_FIRST = 1,
    };

    char* m_data;                                         // +0x00
    int m_length;                                         // +0x08
    int m_capacityAndFlags;                               // +0x0c
    char m_storage[0x80];                                 // +0x10

    hkStringBuf(char const* text);
    unsigned int replace(char const* search, char const* replacement, ReplaceType type);

    ~hkStringBuf()
    {
        int capacity = m_capacityAndFlags;
        m_length = 0;
        if (capacity >= 0)
        {
            hkContainerTempAllocator_s_alloc.m_vtable->m_deallocate(&hkContainerTempAllocator_s_alloc, m_data, (unsigned int)(capacity & 0x3fffffff));
        }
    }
};

// hkStringBuf::compareToIgnoreCase
extern "C" int hkStringBuf_compareTo(hkStringBuf const* buf, char const* text);

class hkaMirroredSkeleton
{
public:
    static void computePartitionPairingFromNames(
        hkArrayBase<hkStringPtr> const& ltag,
        hkArrayBase<hkStringPtr> const& rtag,
        hkaSkeleton const* skeleton,
        short* partitionPairMap);
};

// src: PC_PDB_2019 0x141987a10
void hkaMirroredSkeleton::computePartitionPairingFromNames(
    hkArrayBase<hkStringPtr> const& ltag,
    hkArrayBase<hkStringPtr> const& rtag,
    hkaSkeleton const* skeleton,
    short* partitionPairMap)
{
    int const numPartitions = skeleton->m_numPartitions;
    for (short i = 0; i < numPartitions; ++i)
    {
        short unique = i;
        for (int j = 0; j < ltag.m_size; ++j)
        {
            hkStringBuf name(skeleton->m_partitions[i].m_name.cString());
            char temporary[2] = { (char)0xff, 0 };
            name.replace(ltag.m_data[j].cString(), temporary, hkStringBuf::REPLACE_FIRST);
            name.replace(rtag.m_data[j].cString(), ltag.m_data[j].cString(), hkStringBuf::REPLACE_FIRST);
            name.replace(temporary, rtag.m_data[j].cString(), hkStringBuf::REPLACE_FIRST);
            for (char k = 0; k < numPartitions; ++k)
            {
                if (k == i) continue;
                if (hkStringBuf_compareTo(&name, skeleton->m_partitions[k].m_name.cString()) == 0)
                {
                    unique = k;
                    break;
                }
            }
            if (unique != i) break;
        }
        partitionPairMap[i] = unique;
    }
}
}   // namespace ns_hkaMirroredSkeleton_computePartitionPairingFromNames
