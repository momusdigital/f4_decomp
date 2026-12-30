#pragma once
// The members of BSMultiBoundCapsule by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSMultiBoundCapsule
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    int kCullResult;   // 0x10
    char pad14[0x4];
    float PointA_x;   // 0x18
    float PointA_y;   // 0x1c
    float PointA_z;   // 0x20
    float PointB_x;   // 0x24
    float PointB_y;   // 0x28
    float PointB_z;   // 0x2c
    float Radius;   // 0x30
    char pad34[0x4];
};
}
