#pragma once
// The members of hkpPointToPlaneConstraintData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkpPointToPlaneConstraintData
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned __int64 m_userData;   // 0x10
    char pad18[0x8];
    unsigned short m_atoms_m_transforms_m_type_m_storage;   // 0x20
    char pad22[0x8e];
    unsigned short m_atoms_m_lin_m_type_m_storage;   // 0xb0
    unsigned char m_atoms_m_lin_m_axisIndex;   // 0xb2
    char padb3[0xd];
};
}
