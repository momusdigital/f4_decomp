#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"


extern const hkClass hkMemoryMeshMaterialClass;

class hkMeshTexture : public hkReferencedObject
{
public:
    class Sampler;
    enum Format : int;
    enum FilterMode : int;
    enum TextureUsageType : int { DOMINANTS = 12 };

    virtual void getData(hkUint8*& data, int& size, Format& format) = 0;
    virtual void setData(hkUint8* data, int size, Format format) = 0;
    virtual Sampler* createSampler() const = 0;
    virtual Format getFormat() const = 0;
    virtual const char* getFilename() const = 0;
    virtual void setFilename(const char* name) = 0;
    virtual bool hasMipMaps() const = 0;
    virtual void setHasMipMaps(bool hasMipMaps) = 0;
    virtual FilterMode getFilterMode() const = 0;
    virtual void setFilterMode(FilterMode filter) = 0;
    virtual TextureUsageType getUsageHint() const = 0;
    virtual void setUsageHint(TextureUsageType usage) = 0;
    virtual int getTextureCoordChannel() const = 0;
    virtual void setTextureCoordChannel(int channel) = 0;
    virtual bool isReadOnly() const = 0;
    virtual bool equals(const hkMeshTexture* other) const = 0;
};

struct hkVertexFormat;

class hkMemoryMeshMaterial : public hkMeshMaterial
{
public:
    virtual bool equals(const hkMeshMaterial* other);

private:
    hkStringPtr m_materialName;
    hkArray<hkRefPtr<hkMeshTexture>> m_textures;
    hkVector4f m_diffuseColor;
    hkVector4f m_ambientColor;
    hkVector4f m_specularColor;
    hkVector4f m_emissiveColor;
    hkUlong m_userData;
    hkReal m_tesselationFactor;
    hkReal m_displacementAmount;
};

// src: PC_PDB_2019 0x141f59d10
bool hkMemoryMeshMaterial::equals(const hkMeshMaterial* other)
{
    if (!hkMemoryMeshMaterialClass.equals(other->getClassType()))
        return false;
    if (other->getDisplacementAmount() != m_displacementAmount || other->getTesselationFactor() != m_tesselationFactor)
        return false;

    const hkMemoryMeshMaterial* material = static_cast<const hkMemoryMeshMaterial*>(other);
    if (m_materialName.compareTo(material->m_materialName.cString()) != 0)
        return false;
    if (m_textures.getSize() != material->m_textures.getSize())
        return false;

    for (int i = m_textures.getSize() - 1; i >= 0; --i) {
        if (m_textures[i] && m_textures[i]->getUsageHint() == hkMeshTexture::DOMINANTS)
            continue;
        if (!m_textures[i]->equals(material->m_textures[i]))
            return false;
    }

    hkVector4fComparison albedo, effect, colors;
    albedo.setAnd(m_diffuseColor.equal(material->m_diffuseColor), m_ambientColor.equal(material->m_ambientColor));
    effect.setAnd(m_specularColor.equal(material->m_specularColor), m_emissiveColor.equal(material->m_emissiveColor));
    colors.setAnd(albedo, effect);
    if (!colors.allAreSet())
        return false;
    return true;
}
