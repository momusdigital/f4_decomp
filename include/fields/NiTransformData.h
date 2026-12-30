#pragma once
// The members of NiTransformData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiTransformData
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short m_usNumRotKeys;   // 0x10
    unsigned short m_usNumPosKeys;   // 0x12
    unsigned short m_usNumScaleKeys;   // 0x14
    char pad16[0x2];
    int m_eRotType;   // 0x18
    int m_ePosType;   // 0x1c
    int m_eScaleType;   // 0x20
    unsigned char m_ucRotSize;   // 0x24
    unsigned char m_ucPosSize;   // 0x25
    unsigned char m_ucScaleSize;   // 0x26
    char pad27[0x1];
    void *m_pkRotKeys;   // 0x28
    void *m_pkPosKeys;   // 0x30
    void *m_pkScaleKeys;   // 0x38
};
}
