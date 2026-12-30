#include "NiPointer_NiTexture.h"
#include "BSFixedString.h"
#include "NiRefObject.h"

class NiTexture : public NiRefObject {};

extern void BSShaderManager_GetTexture(const char* apFilename, bool abCheckHardDrive,
                          NiPointer<NiTexture>& aspTexture, bool abCubeMap,
                          bool abSRGB, bool abAllowDegrade);
extern NiTexture* BSGraphics_gState_pDefaultTextureWhite_m_pObject;

static inline void AssignTexture(NiPointer<NiTexture>& target, NiTexture* texture) {
    NiTexture* old = target.m_pObject;
    if (old != texture) {
        if (texture)
            texture->IncRefCount();
        target.m_pObject = texture;
        if (old)
            old->DecRefCount();
    }
}

class BSEffectShaderMaterial {
public:
    void LoadTextures(bool abCheckHD);
    unsigned char shaderMaterial[0x38];
    float kFalloffData[4];
    float kBaseColor[4];
    NiPointer<NiTexture> spBaseTexture;
    NiPointer<NiTexture> spGrayscaleTexture;
    NiPointer<NiTexture> spEnvMap;
    NiPointer<NiTexture> spEnvMapMask;
    NiPointer<NiTexture> spNormalMap;
    float fSoftFalloffDepth;
    float fBaseColorScale;
    BSFixedString strTextureFilename;
    BSFixedString strGrayscaleTextureFilename;
    BSFixedString strEnvmapFilename;
    BSFixedString strEnvmapMaskFilename;
    BSFixedString strNormalFilename;
    float fEnvmapScale;
    unsigned char ucTextureClampMode;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

// src: PC_PDB_2019 0x142884cc0
void BSEffectShaderMaterial::LoadTextures(bool abCheckHD) {
    const char* textureFilename = strTextureFilename.QString();
    if (textureFilename && *textureFilename) {
        NiPointer<NiTexture> sptex = {0};
        BSShaderManager_GetTexture(strTextureFilename.QString(), abCheckHD, sptex, false, true, true);
        if (sptex.m_pObject)
            AssignTexture(spBaseTexture, sptex.m_pObject);
        if (sptex.m_pObject)
            sptex.m_pObject->DecRefCount();
    }
    const char* grayscaleTextureFilename = strGrayscaleTextureFilename.QString();
    if (grayscaleTextureFilename && *grayscaleTextureFilename) {
        NiPointer<NiTexture> sptex = {0};
        BSShaderManager_GetTexture(strGrayscaleTextureFilename.QString(), abCheckHD, sptex, false, true, true);
        if (sptex.m_pObject)
            AssignTexture(spGrayscaleTexture, sptex.m_pObject);
        if (sptex.m_pObject)
            sptex.m_pObject->DecRefCount();
    }
    const char* envmapFilename = strEnvmapFilename.QString();
    if (envmapFilename && *envmapFilename) {
        NiPointer<NiTexture> sptex = {0};
        BSShaderManager_GetTexture(strEnvmapFilename.QString(), abCheckHD, sptex, true, true, true);
        if (sptex.m_pObject)
            AssignTexture(spEnvMap, sptex.m_pObject);
        if (sptex.m_pObject)
            sptex.m_pObject->DecRefCount();
    }
    const char* envmapMaskFilename = strEnvmapMaskFilename.QString();
    if (envmapMaskFilename && *envmapMaskFilename) {
        NiPointer<NiTexture> sptex = {0};
        BSShaderManager_GetTexture(strEnvmapMaskFilename.QString(), abCheckHD, sptex, false, false, true);
        if (sptex.m_pObject)
            AssignTexture(spEnvMapMask, sptex.m_pObject);
        else
            AssignTexture(spEnvMapMask, BSGraphics_gState_pDefaultTextureWhite_m_pObject);
        NiTexture* texture = sptex.m_pObject;
        if (texture)
            texture->DecRefCount();
    }
    const char* normalFilename = strNormalFilename.QString();
    if (normalFilename && *normalFilename) {
        NiPointer<NiTexture> sptex = {0};
        BSShaderManager_GetTexture(strNormalFilename.QString(), abCheckHD, sptex, false, false, true);
        if (sptex.m_pObject)
            AssignTexture(spNormalMap, sptex.m_pObject);
        if (sptex.m_pObject)
            sptex.m_pObject->DecRefCount();
    }
}
