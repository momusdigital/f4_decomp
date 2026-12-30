#pragma once
// The members of hkPseudoRandomGenerator by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkPseudoRandomGenerator
{
    unsigned int m_seed;   // 0x00
    unsigned int m_current;   // 0x04
};
}
