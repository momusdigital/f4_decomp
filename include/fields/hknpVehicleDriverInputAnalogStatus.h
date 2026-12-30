#pragma once
// The members of hknpVehicleDriverInputAnalogStatus by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct hknpVehicleDriverInputAnalogStatus
{
    char pad00[0x8];
    unsigned int m_memSizeAndRefCount;   // 0x08
    char pad0c[0x4];
    float m_positionX;   // 0x10
    float m_positionY;   // 0x14
    char m_handbrakeButtonPressed_m_bool;   // 0x18
    char m_reverseButtonPressed_m_bool;   // 0x19
    char pad1a[0x6];
};
}
