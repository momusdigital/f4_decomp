#pragma once
// The members of hkMultipleVertexBuffer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMultipleVertexBuffer
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x104];
    int m_vertexFormat_m_numElements;   // 0x110
    char pad114[0x4];
    void *m_lockedElements_m_data;   // 0x118
    int m_lockedElements_m_size;   // 0x120
    int m_lockedElements_m_capacityAndFlags;   // 0x124
    void *m_lockedBuffer_m_pntr;   // 0x128
    void *m_elementInfos_m_data;   // 0x130
    int m_elementInfos_m_size;   // 0x138
    int m_elementInfos_m_capacityAndFlags;   // 0x13c
    void *m_vertexBufferInfos_m_data;   // 0x140
    int m_vertexBufferInfos_m_size;   // 0x148
    int m_vertexBufferInfos_m_capacityAndFlags;   // 0x14c
    int m_numVertices;   // 0x150
    char m_isLocked_m_bool;   // 0x154
    char pad155[0x3];
    unsigned int m_updateCount;   // 0x158
    char m_writeLock_m_bool;   // 0x15c
    char m_isSharable_m_bool;   // 0x15d
    char m_constructionComplete_m_bool;   // 0x15e
    char pad15f[0x1];
};
}
