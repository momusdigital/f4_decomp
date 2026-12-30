#pragma once
// The members of hkMemoryStreamReader by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMemoryStreamReader
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_buf;   // 0x10
    int m_bufCurrent;   // 0x18
    int m_bufSize;   // 0x1c
    int m_memType;   // 0x20
    char m_hitEof_m_bool;   // 0x24
    char pad25[0x3];
};
}
