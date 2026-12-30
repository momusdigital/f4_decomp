// Functions of bsshader/ImageSpaceEffectRadialBlur in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/Viewport.h"
#include "types/ImageSpaceEffectRadialBlur.h"

// @f4 0x142899fb0  bsshader/ImageSpaceEffectRadialBlur.cpp:91
struct GlobalData
{
    uint8_t unknown000[0xf0];
    float unknown0f0;
};

extern uint8_t ImageSpaceEffectRadialBlur_bDisable;
extern GlobalData* ImageSpaceManager_pInstance;
extern uint8_t bDoRadialBlur_uValue_str;

bool ImageSpaceEffectRadialBlur_IsActive()
{
    if (ImageSpaceEffectRadialBlur_bDisable == 0 && ImageSpaceManager_pInstance->unknown0f0 > 0.0f && bDoRadialBlur_uValue_str != 0)
        return true;
    return false;
}

// @f4 0x14289a0b0  bsshader/ImageSpaceEffectRadialBlur.cpp:100
struct NiPoint2 {
    float x, y;
    NiPoint2 operator+(const NiPoint2 &p) const {
        NiPoint2 v = {x + p.x, y + p.y};
        return v;
    }
    NiPoint2 operator*(const NiPoint2 &p) const {
        NiPoint2 v = {x * p.x, y * p.y};
        return v;
    }
    NiPoint2 operator-(const NiPoint2 &other) const {
        NiPoint2 d = *this;
        d.x -= other.x;
        d.y -= other.y;
        return d;
    }
};
struct NiBound {
    float x, y, z, radius;
};
struct ProjectionMatrix {
    float element[16];

    float projectRow(unsigned row, float x, float y, float z) const {
        const float *coefficient = element + 4 * row;
        return coefficient[0] * x + coefficient[1] * y + coefficient[2] * z + coefficient[3];
    }
};
struct ProjectionCamera {
    char sceneObject[0x120];
    ProjectionMatrix transform;
    char frustumState[0x24];
    Viewport viewport;
    ProjectionMatrix getTransform() const {
        ProjectionMatrix copy;
        const float *source = transform.element;
        float *destination = copy.element;
        while (destination != copy.element + 16)
            *destination++ = *source++;
        return copy;
    }
};
extern ProjectionCamera *ImageSpaceEffectRadialBlur_pWorldCamera;

void ImageSpaceEffectRadialBlur::GetBoundParams(const NiBound &sphere, NiPoint2 &aCenter, float &afStartBias) {
    float x = sphere.x, y = sphere.y, z = sphere.z;
    bool behind = false;
    ProjectionMatrix m_aafWorldToCam = ImageSpaceEffectRadialBlur_pWorldCamera->getTransform();
    Viewport view = ImageSpaceEffectRadialBlur_pWorldCamera->viewport;
    float w = m_aafWorldToCam.projectRow(3, x, y, z);
    if (w < 0.0f)
        behind = true;
    float inverse = 1.0f / fabsf(w);
    float sx = m_aafWorldToCam.projectRow(0, x, y, z) * inverse;
    float sy = m_aafWorldToCam.projectRow(1, x, y, z) * inverse;
    if ((sx >= -1.0f && sx <= 1.0f && sy >= -1.0f && sy <= 1.0f) || !behind) {
        float upper = z + sphere.radius;
        float upperW = m_aafWorldToCam.projectRow(3, x, y, upper);
        float scale = 1.0f / upperW;
        NiPoint2 kcenter = {sx, 1.0f - sy};
        float upperX = m_aafWorldToCam.projectRow(0, x, y, upper) * scale;
        float upperY = m_aafWorldToCam.projectRow(1, x, y, upper) * scale;
        NiPoint2 edge = {upperX, 1.0f - upperY};
        NiPoint2 distance = kcenter - edge;
        afStartBias = sqrtf(distance.x * distance.x + distance.y * distance.y) * 0.5f;
        if (afStartBias > 0.5f)
            afStartBias = 0.5f;
    } else {
        afStartBias = 0.3f;
    }
    NiPoint2 normalized = {sx, sy};
    NiPoint2 halfExtent = {(view.right - view.left) * 0.5f, (view.top - view.bottom) * 0.5f};
    NiPoint2 midpoint = {(view.left + view.right) * 0.5f, (view.top + view.bottom) * 0.5f};
    NiPoint2 screen = normalized * halfExtent + midpoint;
    screen.y = 1.0f - screen.y;
    if (screen.x > 1.0f)
        screen.x = 1.0f;
    else if (screen.x < 0.0f)
        screen.x = 0.0f;
    if (screen.y > 1.0f)
        screen.y = 1.0f;
    else if (screen.y < 0.0f)
        screen.y = 0.0f;
    if (behind)
        screen.x = screen.x <= 0.0f ? 0.0f : 1.0f;
    aCenter = screen;
}
