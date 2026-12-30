#pragma once
// The members of BSDecalStructuredBufferManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSDecalStructuredBufferManager
{
    char pad00[0x10];
    void *pOutputBuffer;   // 0x10
    unsigned int BufferSize;   // 0x18
    unsigned int AverageSize;   // 0x1c
    unsigned int RemainingFrameCount;   // 0x20
    unsigned int BufferIndex;   // 0x24
};
}
