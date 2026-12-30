#pragma once
// The members of PipboyThrottleManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PipboyThrottleManager
{
    char pad00[0xc];
    unsigned int ValueMap_uiSize;   // 0x0c
    unsigned int ValueMap_uiFree;   // 0x10
    unsigned int ValueMap_uiLastFree;   // 0x14
    void *ValueMap_pTerminator;   // 0x18
    char pad20[0x8];
    void *ValueMap_pTable;   // 0x28
};
}
