#pragma once
// The members of hkpLimitedHingeConstraintData by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hkpLimitedHingeConstraintData
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned __int64 m_userData;   // 0x10
    char pad18[0x8];
    unsigned short m_atoms_m_transforms_m_type_m_storage;   // 0x20
    char pad22[0x8e];
    unsigned short m_atoms_m_setupStabilization_m_type_m_storage;   // 0xb0
    char m_atoms_m_setupStabilization_m_enabled_m_bool;   // 0xb2
    char padb3[0x1];
    float m_atoms_m_setupStabilization_m_maxLinImpulse;   // 0xb4
    float m_atoms_m_setupStabilization_m_maxAngImpulse;   // 0xb8
    float m_atoms_m_setupStabilization_m_maxAngle;   // 0xbc
    unsigned short m_atoms_m_angMotor_m_type_m_storage;   // 0xc0
    char m_atoms_m_angMotor_m_isEnabled_m_bool;   // 0xc2
    unsigned char m_atoms_m_angMotor_m_motorAxis;   // 0xc3
    short m_atoms_m_angMotor_m_initializedOffset;   // 0xc4
    short m_atoms_m_angMotor_m_previousTargetAngleOffset;   // 0xc6
    short m_atoms_m_angMotor_m_correspondingAngLimitSolverResultOffset;   // 0xc8
    char padca[0x2];
    float m_atoms_m_angMotor_m_targetAngle;   // 0xcc
    void *m_atoms_m_angMotor_m_motor;   // 0xd0
    char padd8[0x10];
    unsigned short m_atoms_m_angFriction_m_type_m_storage;   // 0xe8
    unsigned char m_atoms_m_angFriction_m_isEnabled;   // 0xea
    unsigned char m_atoms_m_angFriction_m_firstFrictionAxis;   // 0xeb
    unsigned char m_atoms_m_angFriction_m_numFrictionAxes;   // 0xec
    char paded[0x3];
    float m_atoms_m_angFriction_m_maxFrictionTorque;   // 0xf0
    char padf4[0x4];
    unsigned short m_atoms_m_angLimit_m_type_m_storage;   // 0xf8
    unsigned char m_atoms_m_angLimit_m_isEnabled;   // 0xfa
    unsigned char m_atoms_m_angLimit_m_limitAxis;   // 0xfb
    float m_atoms_m_angLimit_m_minAngle;   // 0xfc
    float m_atoms_m_angLimit_m_maxAngle;   // 0x100
    float m_atoms_m_angLimit_m_angularLimitsTauFactor;   // 0x104
    unsigned short m_atoms_m_2dAng_m_type_m_storage;   // 0x108
    unsigned char m_atoms_m_2dAng_m_freeRotationAxis;   // 0x10a
    char pad10b[0xd];
    unsigned short m_atoms_m_ballSocket_m_type_m_storage;   // 0x118
    unsigned char m_atoms_m_ballSocket_m_solvingMethod_m_storage;   // 0x11a
    unsigned char m_atoms_m_ballSocket_m_bodiesToNotify;   // 0x11b
    unsigned char m_atoms_m_ballSocket_m_velocityStabilizationFactor_m_value;   // 0x11c
    char m_atoms_m_ballSocket_m_enableLinearImpulseLimit_m_bool;   // 0x11d
    char pad11e[0x2];
    float m_atoms_m_ballSocket_m_breachImpulse;   // 0x120
    float m_atoms_m_ballSocket_m_inertiaStabilizationFactor;   // 0x124
    char pad128[0x8];
};
}
