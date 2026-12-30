#pragma once
// The members of hkMT19937RandomGenerator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkMT19937RandomGenerator
{
    unsigned short m_index;   // 0x00
    char pad02[0x6];
    void *m_state;   // 0x08
};
}
