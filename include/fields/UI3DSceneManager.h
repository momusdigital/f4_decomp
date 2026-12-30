#pragma once
// The members of UI3DSceneManager by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct UI3DSceneManager
{
    char pad00[0x8];
    void *p3dInterfaceCullingProcess;   // 0x08
    void *sp3dInterfaceAccum_m_pObject;   // 0x10
    void *spUICamera_m_pObject;   // 0x18
    unsigned int ScenegraphLock_OwningThread;   // 0x20
    unsigned int ScenegraphLock_uiLockCount;   // 0x24
    void *pShadowNode;   // 0x28
    char pad30[0x40];
    void *LightingSchemes_pBuffer;   // 0x70
    unsigned int LightingSchemes_iAllocSize;   // 0x78
    char pad7c[0x4];
    unsigned int LightingSchemes_iSize;   // 0x80
    char pad84[0x4];
    int eLightScheme;   // 0x88
    char pad8c[0x4];
    void *LightSchemeStackA_pBuffer;   // 0x90
    unsigned int LightSchemeStackA_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int LightSchemeStackA_iSize;   // 0xa0
    char pada4[0x4];
    void *ImageSpaceMods_pBuffer;   // 0xa8
    unsigned int ImageSpaceMods_iAllocSize;   // 0xb0
    char padb4[0x4];
    unsigned int ImageSpaceMods_iSize;   // 0xb8
    char padbc[0x4];
    float kLastCameraTranslate_x;   // 0xc0
    float kLastCameraTranslate_y;   // 0xc4
    float kLastCameraTranslate_z;   // 0xc8
    char padcc[0x34];
    float kLastCameraFrustum_m_fLeft;   // 0x100
    float kLastCameraFrustum_m_fRight;   // 0x104
    float kLastCameraFrustum_m_fTop;   // 0x108
    float kLastCameraFrustum_m_fBottom;   // 0x10c
    float kLastCameraFrustum_m_fNear;   // 0x110
    float kLastCameraFrustum_m_fFar;   // 0x114
    bool kLastCameraFrustum_m_bOrtho;   // 0x118
    char pad119[0x7];
};
}
