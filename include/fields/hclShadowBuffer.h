#pragma once
// The members of hclShadowBuffer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hclShadowBuffer
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_positions_m_bufferStart;   // 0x10
    unsigned int m_positions_m_numElements;   // 0x18
    unsigned char m_positions_m_stride;   // 0x1c
    char pad1d[0x3];
    unsigned int m_positions_m_flags;   // 0x20
    char pad24[0x4];
    void *m_triangles_m_bufferStart;   // 0x28
    unsigned int m_triangles_m_numElements;   // 0x30
    unsigned char m_triangles_m_stride;   // 0x34
    char m_triangles_m_use16BitsIndices_m_bool;   // 0x35
    char pad36[0x2];
    void *m_normals_m_bufferStart;   // 0x38
    unsigned int m_normals_m_numElements;   // 0x40
    unsigned char m_normals_m_stride;   // 0x44
    char pad45[0x3];
    unsigned int m_normals_m_flags;   // 0x48
    char pad4c[0x4];
    void *m_tangents_m_bufferStart;   // 0x50
    unsigned int m_tangents_m_numElements;   // 0x58
    unsigned char m_tangents_m_stride;   // 0x5c
    char pad5d[0x3];
    unsigned int m_tangents_m_flags;   // 0x60
    char pad64[0x4];
    void *m_biTangents_m_bufferStart;   // 0x68
    unsigned int m_biTangents_m_numElements;   // 0x70
    unsigned char m_biTangents_m_stride;   // 0x74
    char pad75[0x3];
    unsigned int m_biTangents_m_flags;   // 0x78
    char pad7c[0x84];
    unsigned int m_currentShadowIndex;   // 0x100
    char pad104[0xc];
    void *m_definition;   // 0x110
    char pad118[0x8];
};
}
