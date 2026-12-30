#pragma once
// The members of BGSSaveGameBuffer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BGSSaveGameBuffer
{
    char pad00[0x8];
    void *Buffer_pBuffer;   // 0x08
    unsigned int iBufferSize;   // 0x10
    unsigned int iBufferPosition;   // 0x14
};
}
