#pragma once
// The members of hkaMirroredSkeleton by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkaMirroredSkeleton
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_bonePairMap;   // 0x10
    void *m_partitionPairMap;   // 0x18
    void *m_skeleton;   // 0x20
    void *m_parentIndices;   // 0x28
    int m_numBones;   // 0x30
    char pad34[0x4];
    void *m_boneInvariants;   // 0x38
    void *m_annotationNameMap_m_map_m_elem;   // 0x40
    int m_annotationNameMap_m_map_m_numElems;   // 0x48
    int m_annotationNameMap_m_map_m_hashMod;   // 0x4c
    char pad50[0x8];
    void *m_partitions;   // 0x58
    short m_numPartitions;   // 0x60
    char pad62[0x6];
};
}
