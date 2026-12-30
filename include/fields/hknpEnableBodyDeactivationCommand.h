#pragma once
// The members of hknpEnableBodyDeactivationCommand by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpEnableBodyDeactivationCommand
{
    unsigned short m_sizePaddedTo16;   // 0x00
    unsigned char m_filterBits;   // 0x02
    unsigned char m_primaryType_m_storage;   // 0x03
    unsigned short m_secondaryType;   // 0x04
    char pad06[0x2];
    unsigned int m_bodyId_m_value;   // 0x08
    char m_enableDeactivation_m_bool;   // 0x0c
    char pad0d[0x3];
};
}
