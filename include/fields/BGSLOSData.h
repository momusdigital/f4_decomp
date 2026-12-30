#pragma once
// The members of BGSLOSData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSLOSData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *pLOSData;   // 0x10
    void *pQuadGridOffsetArray;   // 0x18
    unsigned int uiLOSDataSize;   // 0x20
    unsigned short usIndexCount;   // 0x24
    char pad26[0x2];
};
}
