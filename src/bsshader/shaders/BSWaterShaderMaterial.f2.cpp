// Functions of bsshader/shaders/BSWaterShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/BSShaderMaterial.h"

// @f4 0x14288a650  bsshader/shaders/BSWaterShaderMaterial.cpp:149

struct WaterParameterVector {
    float x, y, z, w;
};

class BSWaterShaderMaterial : public BSShaderMaterial {
public:
    class NiTexture* textures[4];
    WaterParameterVector shallowColor;
    WaterParameterVector deepColor;
    WaterParameterVector reflectionColor;
    WaterParameterVector underwaterFogColor;
    WaterParameterVector lightSiltColor;
    WaterParameterVector darkSiltColor;
    WaterParameterVector specularReflectionAndAlpha;
    WaterParameterVector noiseDepthAndSparkle;
    WaterParameterVector surfaceAndNormals;
    WaterParameterVector fogAlpha;
    WaterParameterVector fogAndFresnel;
    WaterParameterVector motion[2];
    WaterParameterVector uvScales;
    WaterParameterVector waveAmplitudes;
    WaterParameterVector waterPlane;
    unsigned int options[2];
    unsigned char materialFlags[2];
    bool screenSpaceReflections;
    bool DoIsCopy(const BSShaderMaterial* other);
};

// src: RTTI and the DoIsCopy virtual slot of BSShaderMaterial.
bool BSWaterShaderMaterial::DoIsCopy(const BSShaderMaterial* apMaterial)
{
    const BSWaterShaderMaterial* water = static_cast<const BSWaterShaderMaterial*>(apMaterial);
    const float tolerance = 0.001f;
    return fabsf(shallowColor.x - water->shallowColor.x) < tolerance &&
           fabsf(shallowColor.y - water->shallowColor.y) < tolerance &&
           fabsf(shallowColor.z - water->shallowColor.z) < tolerance &&
           fabsf(shallowColor.w - water->shallowColor.w) < tolerance &&
           fabsf(deepColor.x - water->deepColor.x) < tolerance &&
           fabsf(deepColor.y - water->deepColor.y) < tolerance &&
           fabsf(deepColor.z - water->deepColor.z) < tolerance &&
           fabsf(deepColor.w - water->deepColor.w) < tolerance &&
           fabsf(specularReflectionAndAlpha.x - water->specularReflectionAndAlpha.x) < tolerance &&
           fabsf(specularReflectionAndAlpha.y - water->specularReflectionAndAlpha.y) < tolerance &&
           fabsf(specularReflectionAndAlpha.z - water->specularReflectionAndAlpha.z) < tolerance &&
           fabsf(specularReflectionAndAlpha.w - water->specularReflectionAndAlpha.w) < tolerance &&
           fabsf(noiseDepthAndSparkle.x - water->noiseDepthAndSparkle.x) < tolerance &&
           fabsf(noiseDepthAndSparkle.y - water->noiseDepthAndSparkle.y) < tolerance &&
           fabsf(noiseDepthAndSparkle.z - water->noiseDepthAndSparkle.z) < tolerance &&
           fabsf(noiseDepthAndSparkle.w - water->noiseDepthAndSparkle.w) < tolerance &&
           fabsf(surfaceAndNormals.x - water->surfaceAndNormals.x) < tolerance &&
           fabsf(surfaceAndNormals.y - water->surfaceAndNormals.y) < tolerance &&
           fabsf(surfaceAndNormals.z - water->surfaceAndNormals.z) < tolerance &&
           fabsf(surfaceAndNormals.w - water->surfaceAndNormals.w) < tolerance &&
           fabsf(fogAlpha.x - water->fogAlpha.x) < tolerance &&
           fabsf(fogAlpha.y - water->fogAlpha.y) < tolerance &&
           fabsf(fogAlpha.z - water->fogAlpha.z) < tolerance &&
           fabsf(fogAlpha.w - water->fogAlpha.w) < tolerance &&
           fabsf(fogAndFresnel.x - water->fogAndFresnel.x) < tolerance &&
           fabsf(fogAndFresnel.y - water->fogAndFresnel.y) < tolerance &&
           fabsf(fogAndFresnel.z - water->fogAndFresnel.z) < tolerance &&
           fabsf(fogAndFresnel.w - water->fogAndFresnel.w) < tolerance &&
           fabsf(uvScales.x - water->uvScales.x) < tolerance &&
           fabsf(uvScales.y - water->uvScales.y) < tolerance &&
           fabsf(uvScales.z - water->uvScales.z) < tolerance &&
           fabsf(uvScales.w - water->uvScales.w) < tolerance &&
           fabsf(waveAmplitudes.x - water->waveAmplitudes.x) < tolerance &&
           fabsf(waveAmplitudes.y - water->waveAmplitudes.y) < tolerance &&
           fabsf(waveAmplitudes.z - water->waveAmplitudes.z) < tolerance &&
           fabsf(waveAmplitudes.w - water->waveAmplitudes.w) < tolerance &&
           options[0] == water->options[0] &&
           options[1] == water->options[1] &&
           screenSpaceReflections == water->screenSpaceReflections;
}
