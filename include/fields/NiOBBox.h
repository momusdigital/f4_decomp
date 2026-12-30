#pragma once
// The members of NiOBBox by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiOBBox
{
    float m_center_x;   // 0x00
    float m_center_y;   // 0x04
    float m_center_z;   // 0x08
    char pad0c[0x30];
    float m_wCenter_x;   // 0x3c
    float m_wCenter_y;   // 0x40
    float m_wCenter_z;   // 0x44
    char pad48[0x30];
    void *m_pRoot;   // 0x78
};
}
