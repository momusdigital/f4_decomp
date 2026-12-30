// hkMemoryMeshMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMeshMaterial.h"
#include "types/hkStringPtr.h"
#include "types/hkVector4f.h"

class hkMeshMaterial;
class hkMeshTexture;

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    virtual ~hkMemoryMeshMaterial();
    virtual bool equals(const hkMeshMaterial *);
    virtual int getNumTextures() const;
    virtual unsigned __int64 getUserData() const;
    virtual void setUserData(unsigned __int64);
    virtual void setTesselationFactor(float);
    virtual void setDisplacementAmount(float);
    int reserveTextureSlot(hkMeshTexture *);

    hkStringPtr m_materialName;   // 0x10
    __declspec(align(8)) uint8_t m_textures[0x10];   // hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>, 0x18
    hkVector4f m_diffuseColor;   // 0x30
    hkVector4f m_ambientColor;   // 0x40
    hkVector4f m_specularColor;   // 0x50
    hkVector4f m_emissiveColor;   // 0x60
    unsigned __int64 m_userData;   // 0x70
    float m_tesselationFactor;   // 0x78
    float m_displacementAmount;   // 0x7c
};   // 0x80
