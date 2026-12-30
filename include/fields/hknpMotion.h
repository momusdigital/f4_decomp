#pragma once
// The members of hknpMotion by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpMotion
{
    char pad00[0x28];
    unsigned int m_firstAttachedBodyId_m_value;   // 0x28
    unsigned int m_solverId_m_value;   // 0x2c
    char pad30[0x6];
    short m_integrationFactor_m_value;   // 0x36
    unsigned short m_motionPropertiesId_m_value;   // 0x38
    short m_maxLinearAccelerationDistancePerStep_m_value;   // 0x3a
    short m_maxRotationToPreventTunneling_m_value;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    char pad40[0x40];
};
}
