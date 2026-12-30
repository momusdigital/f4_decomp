#pragma once
// The members of hknpVehicleRayCastWheelCollide by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpVehicleRayCastWheelCollide
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    char m_alreadyUsed_m_bool;   // 0x10
    unsigned char m_type_m_storage;   // 0x11
    char pad12[0x2];
    unsigned int m_wheelCollisionFilterInfo;   // 0x14
};
}
