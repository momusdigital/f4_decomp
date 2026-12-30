#pragma once
// The members of hkpBallAndSocketConstraintData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkpBallAndSocketConstraintData
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned __int64 m_userData;   // 0x10
    char pad18[0x8];
    unsigned short m_atoms_m_pivots_m_type_m_storage;   // 0x20
    char pad22[0x2e];
    unsigned short m_atoms_m_setupStabilization_m_type_m_storage;   // 0x50
    char m_atoms_m_setupStabilization_m_enabled_m_bool;   // 0x52
    char pad53[0x1];
    float m_atoms_m_setupStabilization_m_maxLinImpulse;   // 0x54
    float m_atoms_m_setupStabilization_m_maxAngImpulse;   // 0x58
    float m_atoms_m_setupStabilization_m_maxAngle;   // 0x5c
    unsigned short m_atoms_m_ballSocket_m_type_m_storage;   // 0x60
    unsigned char m_atoms_m_ballSocket_m_solvingMethod_m_storage;   // 0x62
    unsigned char m_atoms_m_ballSocket_m_bodiesToNotify;   // 0x63
    unsigned char m_atoms_m_ballSocket_m_velocityStabilizationFactor_m_value;   // 0x64
    char m_atoms_m_ballSocket_m_enableLinearImpulseLimit_m_bool;   // 0x65
    char pad66[0x2];
    float m_atoms_m_ballSocket_m_breachImpulse;   // 0x68
    float m_atoms_m_ballSocket_m_inertiaStabilizationFactor;   // 0x6c
};
}
