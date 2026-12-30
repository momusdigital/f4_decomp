// Functions of shared/tesforms/character/BGSSceneActionStartScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1402c98e0  shared/tesforms/character/BGSScene.h:482
float BGSScene_GetMaxDialogueDistanceRaw(uint64_t);

extern float fAIInDialogueModeWithPlayerDistance_uValue_str;

float BGSScene_GetMaxDialogueDistance(uint64_t self)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(self + 0xb0);
    const float callResult181 = BGSScene_GetMaxDialogueDistanceRaw((value41 != 0) ? value41 : self);
    if (callResult181 != _mm_cvtss_f32(_mm_setzero_ps())) {
        return callResult181;
    } else {
        const float value311 = fAIInDialogueModeWithPlayerDistance_uValue_str;
        return value311;
    }
}
