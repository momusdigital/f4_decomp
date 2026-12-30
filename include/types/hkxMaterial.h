// hkxMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkVector4f.h"
#include "types/hkxAttributeHolder.h"

class hkBool;

class hkxMaterial : public hkxAttributeHolder
{
public:
    virtual ~hkxMaterial();
    void sortTextureStageOrder();
    void addProperty(int, int);
    unsigned int getProperty(int) const;
    hkBool hasProperty(int) const;
    bool equals(const hkxMaterial *) const;

    hkStringPtr m_name;   // 0x20
    __declspec(align(8)) uint8_t m_stages[0x10];   // hkArray<hkxMaterial::TextureStage,hkContainerHeapAllocator>, 0x28
    hkVector4f m_diffuseColor;   // 0x40
    hkVector4f m_ambientColor;   // 0x50
    hkVector4f m_specularColor;   // 0x60
    hkVector4f m_emissiveColor;   // 0x70
    __declspec(align(8)) uint8_t m_subMaterials[0x10];   // hkArray<hkRefPtr<hkxMaterial>,hkContainerHeapAllocator>, 0x80
    __declspec(align(8)) uint8_t m_extraData[0x8];   // hkRefVariant, 0x90
    float m_uvMapScale[2];   // 0x98
    float m_uvMapOffset[2];   // 0xa0
    float m_uvMapRotation;   // 0xa8
    __declspec(align(4)) uint8_t m_uvMapAlgorithm[0x4];   // hkEnum<enum hkxMaterial::UVMappingAlgorithm,unsigned int>, 0xac
    float m_specularMultiplier;   // 0xb0
    float m_specularExponent;   // 0xb4
    uint8_t m_transparency[0x1];   // hkEnum<enum hkxMaterial::Transparency,unsigned char>, 0xb8
    unsigned __int64 m_userData;   // 0xc0
    __declspec(align(8)) uint8_t m_properties[0x10];   // hkArray<hkxMaterial::Property,hkContainerHeapAllocator>, 0xc8
};   // 0xe0
