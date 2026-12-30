#pragma once
// The members of hkObjectResource by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkObjectResource
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_topLevelObject_m_object;   // 0x10
    void *m_topLevelObject_m_class;   // 0x18
    void *m_classRegistry_m_pntr;   // 0x20
    void *m_typeRegistry_m_pntr;   // 0x28
};
}
