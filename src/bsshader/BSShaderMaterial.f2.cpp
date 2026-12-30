// Functions of bsshader/BSShaderMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include "NiPoint2.h"
#include "types/BSShaderMaterial.h"

// @f4 0x14283abc0  bsshader/BSShaderMaterial.cpp:114



bool BSShaderMaterial::IsCopy(const BSShaderMaterial* apMaterial) const
{
    return GetType() == apMaterial->GetType()
        && fabsf(kTexCoordOffset[0].x - apMaterial->kTexCoordOffset[0].x) < 0.001f
        && fabsf(kTexCoordOffset[0].y - apMaterial->kTexCoordOffset[0].y) < 0.001f
        && fabsf(kTexCoordScale[0].x - apMaterial->kTexCoordScale[0].x) < 0.001f
        && fabsf(kTexCoordScale[0].y - apMaterial->kTexCoordScale[0].y) < 0.001f
        && DoIsCopy(apMaterial);
}
