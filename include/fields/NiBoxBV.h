#pragma once
// The members of NiBoxBV by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct NiBoxBV
{
    char pad00[0x8];
    float m_kBox_m_kCenter_x;   // 0x08
    float m_kBox_m_kCenter_y;   // 0x0c
    float m_kBox_m_kCenter_z;   // 0x10
    char pad14[0x34];
};
}
