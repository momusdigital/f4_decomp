#pragma once
// The members of hknpSetBodyMotionCommand by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpSetBodyMotionCommand
{
    unsigned short m_sizePaddedTo16;   // 0x00
    unsigned char m_filterBits;   // 0x02
    unsigned char m_primaryType_m_storage;   // 0x03
    unsigned short m_secondaryType;   // 0x04
    char pad06[0x2];
    unsigned int m_bodyId_m_value;   // 0x08
    unsigned int m_motionId_m_value;   // 0x0c
    unsigned char m_cacheBehavior;   // 0x10
    char pad11[0x3];
};
}
