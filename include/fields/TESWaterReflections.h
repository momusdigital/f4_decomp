#pragma once
// The members of TESWaterReflections by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct TESWaterReflections
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    unsigned short usFlags;   // 0x10
    char pad12[0x2];
    float ReflectWaterPlane_m_kNormal_x;   // 0x14
    float ReflectWaterPlane_m_kNormal_y;   // 0x18
    float ReflectWaterPlane_m_kNormal_z;   // 0x1c
    float ReflectWaterPlane_m_fConstant;   // 0x20
    char pad24[0x4];
    void *spCubeMapCamera_m_pObject;   // 0x28
    void *spSorter_m_pObject;   // 0x30
    void *pCullingProcess;   // 0x38
    void *spWaterMaterial_pPtr;   // 0x40
    float fReflectionUpdateTimer;   // 0x48
    unsigned int uiCurrentCubeMapFace;   // 0x4c
    char pad50[0x30];
    bool bActiveThisFrame;   // 0x80
    char pad81[0x7];
};
}
