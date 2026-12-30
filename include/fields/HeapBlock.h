#pragma once
// The members of HeapBlock by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HeapBlock
{
    unsigned __int64 uiMemSize;   // 0x00
    void *pPrevious;   // 0x08
    char pad10[0x8];
    void *pNextFree;   // 0x18
};
}
