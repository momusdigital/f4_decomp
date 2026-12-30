#pragma once
// The members of hkMemoryMeshVertexBuffer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMemoryMeshVertexBuffer
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x104];
    int m_format_m_numElements;   // 0x110
    char pad114[0x84];
    void *m_memory_m_data;   // 0x198
    int m_memory_m_size;   // 0x1a0
    int m_memory_m_capacityAndFlags;   // 0x1a4
    int m_vertexStride;   // 0x1a8
    char m_locked_m_bool;   // 0x1ac
    char pad1ad[0x3];
    int m_numVertices;   // 0x1b0
    char m_isBigEndian_m_bool;   // 0x1b4
    char m_isSharable_m_bool;   // 0x1b5
    char pad1b6[0x2];
};
}
