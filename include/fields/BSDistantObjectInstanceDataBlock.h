#pragma once
// The members of BSDistantObjectInstanceDataBlock by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSDistantObjectInstanceDataBlock
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pData;   // 0x10
    void *pIDs;   // 0x18
    unsigned int uiInstanceCount;   // 0x20
    unsigned int uiObject;   // 0x24
};
}
