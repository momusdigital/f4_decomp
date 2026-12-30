#pragma once
// The members of BSTempEffectGeometryDecal by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct BSTempEffectGeometryDecal
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    float fLifetime;   // 0x10
    char pad14[0x4];
    void *pCell;   // 0x18
    float fAge;   // 0x20
    bool bInitialized;   // 0x24
    char pad25[0x3];
    unsigned int uiEffectID;   // 0x28
    char pad2c[0x4];
    void *pCSData;   // 0x30
    void *hBaseTexture_pEntry;   // 0x38
    void *spDecalGeometry_m_pObject;   // 0x40
    void *spGeometry_m_pObject;   // 0x48
    void *pOldIndex;   // 0x50
    void *spParent_m_pObject;   // 0x58
    void *spDecalParent_m_pObject;   // 0x60
    char pad68[0x38];
    float pOrigin_x;   // 0xa0
    float pOrigin_y;   // 0xa4
    float pOrigin_z;   // 0xa8
    float pVector_x;   // 0xac
    float pVector_y;   // 0xb0
    float pVector_z;   // 0xb4
    float fScale;   // 0xb8
    int iNumVerts;   // 0xbc
    unsigned int iBodyParts;   // 0xc0
    float fDecalRotation;   // 0xc4
    unsigned char SubTex;   // 0xc8
    bool bDecalLoaded;   // 0xc9
    bool bFading;   // 0xca
    char padcb[0x5];
};
}
