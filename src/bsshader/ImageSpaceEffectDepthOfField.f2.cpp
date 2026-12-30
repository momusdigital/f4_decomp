// Functions of bsshader/ImageSpaceEffectDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/NiTPrimitiveArray.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"
#include "types/BSTriShape.h"
#include "types/ImageSpaceBaseData.h"
#include "types/ImageSpaceModData.h"
#include "types/ImageSpaceData.h"
#include "types/ImageSpaceLUTData.h"
#include "types/ImageSpaceManager.h"
#include "types/ImageSpaceEffectDepthOfField.h"

// @f4 0x1428d0e10  bsshader/ImageSpaceEffectDepthOfField.cpp:283
class NiTexture;
namespace BSGraphics { class Texture; }
extern bool bScreenSpaceBokeh_uValue_str;
extern bool ImageSpaceEffectHDR_UsePipboyScreenMask;
extern bool bDoDepthOfField_uValue_str;
extern unsigned int BSShaderManager_St_uiCameraInWaterState;
extern ImageSpaceManager* ImageSpaceManager_pInstance;

// src: PC_PDB_2019 0x1428d0e10
bool ImageSpaceEffectDepthOfField::IsActive() const {
    ImageSpaceManager* manager = ImageSpaceManager_pInstance;
    if (bScreenSpaceBokeh_uValue_str && manager->UseBokehDepthOfField &&
        manager->ForceNoBokehDepthOfField == 0 && ImageSpaceEffectHDR_UsePipboyScreenMask)
        return false;

    const bool inRange = BSShaderManager_St_uiCameraInWaterState - 1 <= 1;
    const bool positive = 0.0f < manager->kCurrentEOFData.kModData.fDataA[13];
    const ImageSpaceBaseData* underwater = manager->pUnderwaterBaseData;
    const bool underwaterPositive = underwater ? 0.0f < underwater->fDOFDataA[0] : false;
    return (positive || underwaterPositive) && bDoDepthOfField_uValue_str && !inRange;
}

// @f4 0x1428d0e90  bsshader/ImageSpaceEffectDepthOfField.cpp:298
namespace ns_ImageSpaceEffectDepthOfField_DoDepth {
// Only the one field this function reads is known.
struct TimedState {
    uint8_t unknown_000[0x10c];
    float remaining;
};

extern TimedState* ImageSpaceManager_pInstance;

// True while the value at +0x10c of the global state is above zero.
bool ImageSpaceEffectDepthOfField_DoDepth()
{
    return ImageSpaceManager_pInstance->remaining > 0.0f;
}
}   // namespace ns_ImageSpaceEffectDepthOfField_DoDepth
