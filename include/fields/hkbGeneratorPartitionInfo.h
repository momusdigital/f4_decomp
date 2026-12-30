#pragma once
// The members of hkbGeneratorPartitionInfo by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkbGeneratorPartitionInfo
{
    char pad00[0x24];
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
}
