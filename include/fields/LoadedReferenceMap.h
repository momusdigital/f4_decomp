#pragma once
// The members of LoadedReferenceMap by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct LoadedReferenceMap
{
    unsigned int Lock_uiWriterThread;   // 0x00
    unsigned int Lock_uiLock;   // 0x04
    char pad08[0xc];
    unsigned int ReferenceMap_uiSize;   // 0x14
    unsigned int ReferenceMap_uiFree;   // 0x18
    unsigned int ReferenceMap_uiLastFree;   // 0x1c
    void *ReferenceMap_pTerminator;   // 0x20
    char pad28[0x8];
    void *ReferenceMap_pTable;   // 0x30
};
}
