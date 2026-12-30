// Functions of bsshader/BSShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "types/BSShaderProperty.h"

// @f4 0x1427bc430  bsshader/BSShaderProperty.cpp:434
extern float real_3f800000;

float BSShaderProperty_SetAlpha(BSShaderProperty* self, float afAlpha)
{
    const float value1 = self->fAlpha;
    const float value51 = real_3f800000;
    if (value1 < value51) {
        if (!(afAlpha < value51)) {
            self->iLastRenderPassState = 0x7fffffff;
        }
    } else {
        if (afAlpha < value51) {
            self->iLastRenderPassState = 0x7fffffff;
        } else {
            if (!(value1 >= value51)) {
                if (!(afAlpha < value51)) {
                    self->iLastRenderPassState = 0x7fffffff;
                }
            }
        }
    }
    self->fAlpha = afAlpha;
    return value51;
}

// @f4 0x1427bc8e0  bsshader/BSShaderProperty.cpp:741
template<class T> inline T Smaller(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Larger(const T& a, const T& b) { return a > b ? a : b; }


// src: PC_PDB_2019 0x1427bc8e0
bool BSShaderProperty::ProcessFadingLODFeature(float afCurrentLod, float afFadeStart, float afFadeEnd, float& afFadeAmount)
{
    if (afCurrentLod > afFadeEnd)
    {
        afFadeAmount = 0.0f;
        return false;
    }
    if (afCurrentLod >= afFadeStart && afCurrentLod <= afFadeEnd)
    {
        const float ratio = (afCurrentLod - afFadeEnd) / (afFadeStart - afFadeEnd);
        afFadeAmount = Smaller(Larger(ratio, 0.0f), 1.0f);
    }
    else
    {
        afFadeAmount = 1.0f;
    }
    return true;
}
