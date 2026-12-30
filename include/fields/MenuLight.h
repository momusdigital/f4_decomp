#pragma once
// The members of MenuLight by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct MenuLight
{
    float Color_r;   // 0x00
    float Color_g;   // 0x04
    float Color_b;   // 0x08
    float Location_x;   // 0x0c
    float Location_y;   // 0x10
    float Location_z;   // 0x14
    float fRadius;   // 0x18
    float fDimmerValue;   // 0x1c
    void *spLight_m_pObject;   // 0x20
    void *pNext;   // 0x28
    void *pNode;   // 0x30
    bool bAttachedToNode;   // 0x38
    char pad39[0x7];
};
}
