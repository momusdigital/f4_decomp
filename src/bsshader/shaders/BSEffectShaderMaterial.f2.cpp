// Functions of bsshader/shaders/BSEffectShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x142885060  bsshader/shaders/BSEffectShaderMaterial.cpp:138
// BSEffectShaderMaterial::DoIsCopy  // src: PDB 1.10.155
// Layout of the fields this comparison touches; the game type is defined in the
// shared headers' source tree, only the needed fields are reproduced here.
struct BSEffectShaderMaterial {
    char base[0x38];
    float kFalloffDataR;
    float kFalloffDataG;
    float kFalloffDataB;
    float kFalloffDataA;
    float kBaseColorR;
    float kBaseColorG;
    float kBaseColorB;
    float kBaseColorA;
    char textures[0x28];
    float fSoftFalloffDepth;
    float fBaseColorScale;
    const char* strTextureFilename;
    const char* strGrayscaleTextureFilename;
    const char* strEnvmapFilename;
    const char* strEnvmapMaskFilename;
    const char* strNormalFilename;
    float fEnvmapScale;
    unsigned char ucTextureClampMode;
    unsigned char ucLightingInfluence;
    unsigned char ucEnvmapMinLOD;
};

bool BSEffectShaderMaterial_DoIsCopy(const BSEffectShaderMaterial* a, const BSEffectShaderMaterial* apMaterial)
{
    return fabsf(a->kFalloffDataR - apMaterial->kFalloffDataR) < 0.001f
        && fabsf(a->kFalloffDataG - apMaterial->kFalloffDataG) < 0.001f
        && fabsf(a->kFalloffDataB - apMaterial->kFalloffDataB) < 0.001f
        && fabsf(a->kFalloffDataA - apMaterial->kFalloffDataA) < 0.001f
        && fabsf(a->fSoftFalloffDepth - apMaterial->fSoftFalloffDepth) <= 0.001f
        && fabsf(a->kBaseColorR - apMaterial->kBaseColorR) < 0.001f
        && fabsf(a->kBaseColorG - apMaterial->kBaseColorG) < 0.001f
        && fabsf(a->kBaseColorB - apMaterial->kBaseColorB) < 0.001f
        && fabsf(a->kBaseColorA - apMaterial->kBaseColorA) < 0.001f
        && fabsf(a->fBaseColorScale - apMaterial->fBaseColorScale) <= 0.001f
        && a->ucTextureClampMode == apMaterial->ucTextureClampMode
        && a->ucLightingInfluence == apMaterial->ucLightingInfluence
        && a->ucEnvmapMinLOD == apMaterial->ucEnvmapMinLOD
        && fabsf(a->fEnvmapScale - apMaterial->fEnvmapScale) <= 0.001f
        && a->strTextureFilename == apMaterial->strTextureFilename
        && a->strGrayscaleTextureFilename == apMaterial->strGrayscaleTextureFilename
        && a->strEnvmapFilename == apMaterial->strEnvmapFilename
        && a->strNormalFilename == apMaterial->strNormalFilename
        && a->strEnvmapMaskFilename == apMaterial->strEnvmapMaskFilename;
}
