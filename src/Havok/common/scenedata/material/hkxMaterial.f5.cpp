// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkxAttributeHolder.h"

// @f4 0x141ab60a0  Havok/common/scenedata/material/hkxMaterial.cpp:85
struct hkxAttributeGroup;


class hkxMaterial : public hkxAttributeHolder
{
public:
    enum UVMappingAlgorithm : unsigned int;
    enum Transparency : unsigned char;

    struct TextureStage
    {
        hkRefVariant m_texture;     // src: reasoned names (Havok SDK hkxMaterial::TextureStage)
        int m_usageHint;
        int m_tcoordChannel;
    };

    struct Property
    {
        int m_key;               // src: reasoned names (Havok SDK hkxMaterial::Property)
        unsigned int m_value;
    };

    hkStringPtr m_name;
    hkArray<TextureStage, hkContainerHeapAllocator> m_stages;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkArray<hkRefPtr<hkxMaterial>, hkContainerHeapAllocator> m_subMaterials;
    hkRefVariant m_extraData;
    float m_uvMapScale[2];
    float m_uvMapOffset[2];
    float m_uvMapRotation;
    hkEnum<enum UVMappingAlgorithm, unsigned int> m_uvMapAlgorithm;
    float m_specularMultiplier;
    float m_specularExponent;
    hkEnum<enum Transparency, unsigned char> m_transparency;
    unsigned __int64 m_userData;
    hkArray<Property, hkContainerHeapAllocator> m_properties;

    hkBool hasProperty(int key) const;
    unsigned int getProperty(int key) const;

    bool equals(const hkxMaterial* other) const;
};

// The property value for a key, searched from the last property down; -1 when the key is absent.
// src: PC_PDB_2019 0x141ab6020 (this unit; defined here, out of line as in the game)
unsigned int hkxMaterial::getProperty(int key) const
{
    for (int i = m_properties.getSize() - 1; i >= 0; i--)
    {
        const Property& property = m_properties[i];
        if (property.m_key == key)
            return property.m_value;
    }
    return 0xffffffff;
}

// Whether a property with the key exists.
// src: PC_PDB_2019 0x141ab6060 (this unit; defined here, out of line as in the game)
hkBool hkxMaterial::hasProperty(int key) const
{
    for (int i = m_properties.getSize() - 1; i >= 0; i--)
    {
        if (m_properties[i].m_key == key)
            return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141ab60a0
bool hkxMaterial::equals(const hkxMaterial* other) const
{
    const int propertyCount = m_properties.getSize();
    const int stageCount = m_stages.getSize();
    const int subMaterialCount = m_subMaterials.getSize();

    if (m_name.compareTo(other->m_name.cString()) != 0
        || m_specularMultiplier != other->m_specularMultiplier
        || m_specularExponent != other->m_specularExponent
        || m_uvMapAlgorithm.val() != other->m_uvMapAlgorithm.val()
        || m_transparency.val() != other->m_transparency.val()
        || m_userData != other->m_userData
        || m_uvMapRotation != other->m_uvMapRotation
        || m_uvMapScale[0] != other->m_uvMapScale[0]
        || m_uvMapScale[1] != other->m_uvMapScale[1]
        || m_uvMapOffset[0] != other->m_uvMapOffset[0]
        || m_uvMapOffset[1] != other->m_uvMapOffset[1]
        || m_extraData.val() != other->m_extraData.val()
        || subMaterialCount != other->m_subMaterials.getSize()
        || stageCount != other->m_stages.getSize()
        || propertyCount != other->m_properties.getSize())
        return false;

    if (!m_diffuseColor.allEqual<4>(other->m_diffuseColor, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;

    if (!m_ambientColor.allEqual<4>(other->m_ambientColor, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;

    if (!m_specularColor.allEqual<4>(other->m_specularColor, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;

    if (!m_emissiveColor.allEqual<4>(other->m_emissiveColor, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        return false;

    for (int i = 0; i < stageCount; ++i)
    {
        const TextureStage& stage = m_stages[i];
        const TextureStage& otherStage = other->m_stages[i];
        if (stage.m_tcoordChannel != otherStage.m_tcoordChannel
            || stage.m_usageHint != otherStage.m_usageHint
            || stage.m_texture.val() != otherStage.m_texture.val())
            return false;
    }

    // Q14: the 64-bit index, the size guard and the pointer walk give the game's registers; the plain
    // for (int i...) m_properties[i] loop compiles one address operand order off in the stage loop above.
    __int64 propertyIndex = 0;
    if (propertyIndex < propertyCount)
    {
        const Property* property = m_properties.begin();
        for (; propertyIndex < propertyCount; ++property, ++propertyIndex)
        {
            const Property& entry = *property;
            if (!other->hasProperty(entry.m_key))
                return false;
            if (other->getProperty(entry.m_key) != entry.m_value)
                return false;
        }
    }

    for (int i = 0; i < subMaterialCount; ++i)
    {
        if (!m_subMaterials[i]->equals(other->m_subMaterials[i]))
            return false;
    }

    return true;
}
