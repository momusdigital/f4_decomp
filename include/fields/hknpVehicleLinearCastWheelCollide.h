#pragma once
// The members of hknpVehicleLinearCastWheelCollide by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpVehicleLinearCastWheelCollide
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    char m_alreadyUsed_m_bool;   // 0x10
    unsigned char m_type_m_storage;   // 0x11
    char pad12[0x2];
    unsigned int m_wheelCollisionFilterInfo;   // 0x14
    void *m_wheelStates_m_data;   // 0x18
    int m_wheelStates_m_size;   // 0x20
    int m_wheelStates_m_capacityAndFlags;   // 0x24
    float m_maxExtraPenetration;   // 0x28
    float m_startPointTolerance;   // 0x2c
    unsigned int m_chassisBody_m_value;   // 0x30
    char pad34[0x4];
};
}
