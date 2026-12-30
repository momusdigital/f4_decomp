#pragma once
// The members of hknpVehicleInstance by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpVehicleInstance
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    unsigned __int64 m_userData;   // 0x10
    unsigned int m_bodyId_m_value;   // 0x18
    char pad1c[0x4];
    void *m_world;   // 0x20
    void *m_data;   // 0x28
    void *m_driverInput;   // 0x30
    void *m_steering;   // 0x38
    void *m_engine;   // 0x40
    void *m_transmission;   // 0x48
    void *m_brake;   // 0x50
    void *m_suspension;   // 0x58
    void *m_aerodynamics;   // 0x60
    void *m_wheelCollide;   // 0x68
    void *m_tyreMarks;   // 0x70
    void *m_velocityDamper;   // 0x78
    void *m_wheelsInfo_m_data;   // 0x80
    int m_wheelsInfo_m_size;   // 0x88
    int m_wheelsInfo_m_capacityAndFlags;   // 0x8c
    char pad90[0x48];
    void *m_deviceStatus;   // 0xd8
    void *m_isFixed_m_data;   // 0xe0
    int m_isFixed_m_size;   // 0xe8
    int m_isFixed_m_capacityAndFlags;   // 0xec
    float m_wheelsTimeSinceMaxPedalInput;   // 0xf0
    char m_tryingToReverse_m_bool;   // 0xf4
    char padf5[0x3];
    float m_torque;   // 0xf8
    float m_rpm;   // 0xfc
    float m_mainSteeringAngle;   // 0x100
    float m_mainSteeringAngleAssumingNoReduction;   // 0x104
    void *m_wheelsSteeringAngle_m_data;   // 0x108
    int m_wheelsSteeringAngle_m_size;   // 0x110
    int m_wheelsSteeringAngle_m_capacityAndFlags;   // 0x114
    char m_isReversing_m_bool;   // 0x118
    signed char m_currentGear;   // 0x119
    char m_delayed_m_bool;   // 0x11a
    char pad11b[0x1];
    float m_clutchDelayCountdown;   // 0x11c
};
}
