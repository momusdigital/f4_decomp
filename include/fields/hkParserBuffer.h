#pragma once
// The members of hkParserBuffer by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkParserBuffer
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    int m_bufferStart;   // 0x10
    int m_lexemeStart;   // 0x14
    void *m_pos;   // 0x18
    void *m_buffer_m_data;   // 0x20
    int m_buffer_m_size;   // 0x28
    int m_buffer_m_capacityAndFlags;   // 0x2c
    void *m_reader;   // 0x30
    int m_row;   // 0x38
    int m_col;   // 0x3c
};
}
