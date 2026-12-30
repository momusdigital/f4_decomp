// Functions of Havok/common/scenedata/classes/reflections/hkxMaterialReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a97eb0  Havok/common/scenedata/material/hkxMaterial.h:34
// src: PC_PDB_2019 0x141a97eb0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkxAttributeHolder
{
public:
    virtual ~hkxAttributeHolder();

    uint8_t pad08[0x18];
};


class hkxMaterial : public hkxAttributeHolder
{
public:
    hkxMaterial(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 20
    uint8_t m_stages[0x18];   // 28 hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>
    uint8_t m_diffuseColor[0x10];   // 40 hkVector4f
    uint8_t m_ambientColor[0x10];   // 50 hkVector4f
    uint8_t m_specularColor[0x10];   // 60 hkVector4f
    uint8_t m_emissiveColor[0x10];   // 70 hkVector4f
    uint8_t m_subMaterials[0x10];   // 80 hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>
    uint8_t m_extraData[0x8];   // 90 hkRefVariant
    uint8_t m_uvMapScale[0x8];   // 98 float[8B]
    uint8_t m_uvMapOffset[0x8];   // A0 float[8B]
    float m_uvMapRotation;   // A8
    uint8_t m_uvMapAlgorithm[0x4];   // AC hkEnum<enum hkxMaterial::UVMappingAlgorithm,unsigned int>
    float m_specularMultiplier;   // B0
    float m_specularExponent;   // B4
    uint8_t m_transparency[0x8];   // B8 hkEnum<enum hkxMaterial::Transparency,unsigned char>
    unsigned __int64 m_userData;   // C0
    uint8_t m_properties[0x18];   // C8 hkArray<hkxMaterial::Property,hkContainerHeapAllocator>
};

hkxMaterial::hkxMaterial(hkFinishLoadedObjectFlag f)
    : m_name(f)
{
}
