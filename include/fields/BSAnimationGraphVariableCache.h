#pragma once
// The members of BSAnimationGraphVariableCache by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSAnimationGraphVariableCache
{
    void *VariableCacheA_pBuffer;   // 0x00
    unsigned int VariableCacheA_iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int VariableCacheA_iSize;   // 0x10
    char pad14[0x4];
    void *VariableQuickLookupA_pBuffer;   // 0x18
    unsigned int VariableQuickLookupA_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int VariableQuickLookupA_iSize;   // 0x28
    char pad2c[0x4];
    void *rLock;   // 0x30
    void *spGraphToCacheFor_pPtr;   // 0x38
};
}
