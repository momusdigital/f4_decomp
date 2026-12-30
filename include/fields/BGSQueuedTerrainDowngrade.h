#pragma once
// The members of BGSQueuedTerrainDowngrade by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSQueuedTerrainDowngrade
{
    char pad00[0x8];
    void *pNode;   // 0x08
    int eContentType;   // 0x10
    bool bCancelled;   // 0x14
    char pad15[0x3];
    void *NewChunk_pEntry;   // 0x18
};
}
