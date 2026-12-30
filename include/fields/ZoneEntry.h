#pragma once
// The members of ZoneEntry by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct ZoneEntry
{
    char pad00[0x8];
    unsigned int uiFlags;   // 0x08
    char pad0c[0x4];
    void *pNext;   // 0x10
    unsigned int BodyId_m_value;   // 0x18
    unsigned int hRef_iBits;   // 0x1c
    void *pTargets;   // 0x20
};
}
