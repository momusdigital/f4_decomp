#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

namespace Scaleform {
namespace Render {
class GradientRamp;
}
}
namespace Scaleform {
namespace Render {
class GradientRamp {
public:
    struct ColorType;
private:
    static void blendColors(unsigned char * c, ::Scaleform::Render::GradientRamp::ColorType const & c1, ::Scaleform::Render::GradientRamp::ColorType const & c2, int ratio, int maxRatio, float gamma);
};
}
}

float floorf_2(float);

// src: PC_PDB_2019 0x1423685e0
void Scaleform::Render::GradientRamp::blendColors(unsigned char * c, ::Scaleform::Render::GradientRamp::ColorType const & c1, ::Scaleform::Render::GradientRamp::ColorType const & c2, int ratio, int maxRatio, float gamma)
{
    uint8_t * a2 = (uint8_t *)&c1;
    uint8_t * a3 = (uint8_t *)&c2;
    float v1;

    v1 = (float)powf((float)(uint16_t)((short)((int)(((uint32_t)*(uint16_t *)a3 - (uint32_t)*(uint16_t *)a2) * ratio) / maxRatio) + *(uint16_t *)a2) / 65535.0f,gamma);
    v1 = floorf_2(v1 * 255.0f + 0.5f);
    *c = (uint8_t)(int64_t)v1;
    v1 = (float)powf((float)(uint16_t)((short)((int)(((uint32_t)*(uint16_t *)(a3 + 2) - (uint32_t)*(uint16_t *)(a2 + 2)) * ratio) / maxRatio) + *(uint16_t *)(a2 + 2)) / 65535.0f,gamma);
    v1 = floorf_2(v1 * 255.0f + 0.5f);
    c[1] = (uint8_t)(int64_t)v1;
    v1 = (float)powf((float)(uint16_t)((short)((int)(((uint32_t)*(uint16_t *)(a3 + 4) - (uint32_t)*(uint16_t *)(a2 + 4)) * ratio) / maxRatio) + *(uint16_t *)(a2 + 4)) / 65535.0f,gamma);
    v1 = floorf_2(v1 * 255.0f + 0.5f);
    c[2] = (uint8_t)(int64_t)v1;
    c[3] = (char)((int)(((uint32_t)*(uint16_t *)(a3 + 6) - (uint32_t)*(uint16_t *)(a2 + 6)) * ratio) / (maxRatio << 8 | maxRatio)) + (char)a2[6];
    return;
}
