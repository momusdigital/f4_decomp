#pragma once
// The members of BSCompoundFrustum by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSCompoundFrustum
{
    void *kPlanes_pBuffer;   // 0x00
    unsigned int kPlanes_iAllocSize;   // 0x08
    char pad0c[0x4];
    unsigned int kPlanes_iSize;   // 0x10
    char pad14[0x4];
    void *kFunctionOperators_pBuffer;   // 0x18
    unsigned int kFunctionOperators_iAllocSize;   // 0x20
    char pad24[0x4];
    unsigned int kFunctionOperators_iSize;   // 0x28
    char pad2c[0x64];
    unsigned int kViewFrustum_m_uiActivePlanes;   // 0x90
    unsigned int kViewFrustum_m_uiBasePlaneStates;   // 0x94
    char pad98[0x8];
    float kViewPosition_x;   // 0xa0
    float kViewPosition_y;   // 0xa4
    float kViewPosition_z;   // 0xa8
    char padac[0x4];
    void *pCamera;   // 0xb0
    void *pCPUFeatures;   // 0xb8
    int iFreePlane;   // 0xc0
    int iFreeOp;   // 0xc4
    int iFirstOp;   // 0xc8
    bool bSkipViewFrustum;   // 0xcc
    bool bPrethreaded;   // 0xcd
    char padce[0x2];
};
}
