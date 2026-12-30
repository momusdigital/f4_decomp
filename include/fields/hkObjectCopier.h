#pragma once
// The members of hkObjectCopier by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkObjectCopier
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned char m_layoutIn_m_rules_m_bytesInPointer;   // 0x10
    unsigned char m_layoutIn_m_rules_m_littleEndian;   // 0x11
    unsigned char m_layoutIn_m_rules_m_reusePaddingOptimization;   // 0x12
    unsigned char m_layoutIn_m_rules_m_emptyBaseClassOptimization;   // 0x13
    unsigned char m_layoutOut_m_rules_m_bytesInPointer;   // 0x14
    unsigned char m_layoutOut_m_rules_m_littleEndian;   // 0x15
    unsigned char m_layoutOut_m_rules_m_reusePaddingOptimization;   // 0x16
    unsigned char m_layoutOut_m_rules_m_emptyBaseClassOptimization;   // 0x17
    unsigned int m_flags_m_storage;   // 0x18
    char m_byteSwap_m_bool;   // 0x1c
    char pad1d[0x3];
};
}
