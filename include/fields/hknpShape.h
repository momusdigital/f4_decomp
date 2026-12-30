#pragma once
// The members of hknpShape by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpShape
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_flags_m_storage;   // 0x10
    unsigned char m_numShapeKeyBits;   // 0x12
    unsigned char m_dispatchType_m_storage;   // 0x13
    float m_convexRadius;   // 0x14
    unsigned __int64 m_userData;   // 0x18
    void *m_properties;   // 0x20
    char pad28[0x8];
};
}
