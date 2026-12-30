#pragma once
// The members of LoadedAreaBound by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct LoadedAreaBound
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x24];
    void *pCurrentCell;   // 0x30
    void *pWorld;   // 0x38
    bool bRecomputeBounds;   // 0x40
    char pad41[0xf];
};
}
