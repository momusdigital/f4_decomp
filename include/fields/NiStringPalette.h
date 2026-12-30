#pragma once
// The members of NiStringPalette by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiStringPalette
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    void *m_pcBuffer;   // 0x10
    unsigned int m_uiAllocatedSize;   // 0x18
    unsigned int m_uiEndOfBuffer;   // 0x1c
};
}
