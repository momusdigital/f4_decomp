#pragma once
// The members of hclOutputConvertOperator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hclOutputConvertOperator
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    void *m_name_m_stringAndFlag;   // 0x10
    unsigned int m_type_m_storage;   // 0x18
    char pad1c[0x4];
    unsigned int m_userBufferIndex;   // 0x20
    unsigned int m_shadowBufferIndex;   // 0x24
    char pad28[0x28];
    unsigned char m_conversionInfo_m_numSlotsConverted;   // 0x50
    unsigned char m_conversionInfo_m_numElementsConverted;   // 0x51
    char pad52[0x6];
};
}
