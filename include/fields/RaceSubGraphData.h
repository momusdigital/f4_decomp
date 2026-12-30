#pragma once
// The members of RaceSubGraphData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct RaceSubGraphData
{
    char pad00[0x1f0];
    unsigned int OwnedRaceA_iSize;   // 0x1f0
    char pad1f4[0x4];
    unsigned char ucUseCount;   // 0x1f8
    char pad1f9[0x7];
};
}
