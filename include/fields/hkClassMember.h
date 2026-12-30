#pragma once
// The members of hkClassMember by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkClassMember
{
    void *m_name;   // 0x00
    void *m_class;   // 0x08
    void *m_enum;   // 0x10
    unsigned char m_type_m_storage;   // 0x18
    unsigned char m_subtype_m_storage;   // 0x19
    short m_cArraySize;   // 0x1a
    unsigned short m_flags_m_storage;   // 0x1c
    unsigned short m_offset;   // 0x1e
    void *m_attributes;   // 0x20
};
}
