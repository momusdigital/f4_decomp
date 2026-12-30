#pragma once
// The members of hkcdDynamicAabbTree by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkcdDynamicAabbTree
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    char m_shouldDeleteTree_m_bool;   // 0x10
    char pad11[0x7];
    void *m_treePtr;   // 0x18
};
}
