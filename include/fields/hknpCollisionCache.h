#pragma once
// The members of hknpCollisionCache by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpCollisionCache
{
    unsigned int m_bodyA_m_value;   // 0x00
    unsigned int m_bodyB_m_value;   // 0x04
    unsigned char m_type_m_storage;   // 0x08
    unsigned char m_sizeDiv16;   // 0x09
    char pad0a[0x2];
    unsigned short m_linearTim;   // 0x0c
    unsigned short m_qualityFlagsOrTriggerFlags_m_storage;   // 0x0e
};
}
