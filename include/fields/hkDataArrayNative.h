#pragma once
// The members of hkDataArrayNative by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkDataArrayNative
{
    char pad00[0x8];
    unsigned int m_memSizeAndExternalCount;   // 0x08
    int m_count;   // 0x0c
    void *m_world;   // 0x10
    void *m_address;   // 0x18
    int m_arraySize;   // 0x20
    int m_elementStride;   // 0x24
    int m_nativeType;   // 0x28
    int m_nativeSubType;   // 0x2c
    void *m_class;   // 0x30
    void *m_dataType;   // 0x38
    int m_tupleCount;   // 0x40
    char pad44[0x4];
    void *m_arrayObject;   // 0x48
};
}
