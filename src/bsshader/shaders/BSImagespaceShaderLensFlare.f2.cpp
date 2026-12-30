// Functions of bsshader/shaders/BSImagespaceShaderLensFlare in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "shared/BSTArrayIterator.h"
#include "types/ImageSpaceShaderParam.h"

// @f4 0x142818b80  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:412
namespace ns_BSImagespaceShaderLensFlare_SetupVisLightData {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColorA {
    float r, g, b, a;
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x138 - 0xb0];
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
};

class BSLight {
public:
    char pad[0xb8];
    NiLight* spLight;
    char pad2[0x164 - 0xc0];
    unsigned LensFlareLastFrame;
    unsigned LensFlareFrameCount;
    unsigned LensFlareIndex;
    char pad3[0x188 - 0x170];
    BSLensFlareRenderData* pLensFlare;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() const {
        T* first = static_cast<T*>(this->data);
        if (!size)
            first = 0;
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(!size ? 0 : static_cast<T*>(this->data) + size); }
};

extern void* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern unsigned NumLensFlareLights;
extern unsigned SunFrameCount;
extern unsigned SunLastFrame;
extern unsigned SunIndex;
extern BSTArray<BSLight*, BSTArrayHeapAllocator> BSImagespaceShaderLensFlare_SceneLights;
extern NiPoint3 BSImagespaceShaderLensFlare_SunPos;
extern NiColorA LightPosData[16];
extern float BSImagespaceShaderLensFlare_SunColor_a;
extern unsigned BSGraphics_gState_uiFrameCount;
extern NiColorA NiColorA_BLACK;
extern float fLensFlareFalloffRange_uValue_str;

class BSImagespaceShaderLensFlare {
public:
    static void SetupVisLightData(const NiCamera& arCamera);
};

// src: PC_PDB_2019 0x142818b80
void BSImagespaceShaderLensFlare::SetupVisLightData(const NiCamera& arCamera) {
    BSLight* pneedsfreeindex[16];
    NiColorA needsfreeindexcolor[16];
    bool usedIndex[16] = {};
    unsigned needsFreeIndexCount = 0;

    NumLensFlareLights = 0;
    if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
        NiPoint3 lensFlareOrigin;
        lensFlareOrigin = BSImagespaceShaderLensFlare_SunPos + arCamera.world.translate;
        NiColorA col = NiColorA_BLACK;
        if (BSImagespaceShaderLensFlare_SunColor_a > 0.0f && arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
            NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
            camDir.Unitize();
            NiPoint3 sunDir = BSImagespaceShaderLensFlare_SunPos;
            sunDir.Unitize();
            if (camDir.Dot(sunDir) > 0.0f) {
                col.b = 1.0f;
                col.g = 1.0f - col.g;
                if (BSGraphics_gState_uiFrameCount == SunLastFrame + 1) {
                    ++SunFrameCount;
                    usedIndex[SunIndex] = true;
                    LightPosData[SunIndex] = col;
                } else {
                    SunFrameCount = 1;
                    pneedsfreeindex[needsFreeIndexCount] = 0;
                    needsfreeindexcolor[needsFreeIndexCount] = col;
                    ++needsFreeIndexCount;
                }
                SunLastFrame = BSGraphics_gState_uiFrameCount;
                ++NumLensFlareLights;
            }
        }
    }

    for (BSLight* light : BSImagespaceShaderLensFlare_SceneLights) {
        if (needsFreeIndexCount < 15) {
            NiLight* nl = light->spLight;
            BSLensFlareRenderData* flare = light->pLensFlare;
            NiPoint3 lensFlareOrigin = nl->world.translate;
            NiColorA col = NiColorA_BLACK;
            if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, col.r, col.g, col.b, 1.0e-5f)) {
                NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
                camDir.Unitize();
                NiPoint3 toLight = lensFlareOrigin - arCamera.world.translate;
                float distance = toLight.Length();
                float t = (distance - nl->radius * flare->radius);
                if (!(t > 0.0f))
                    t = 0.0f;
                t = t / fLensFlareFalloffRange_uValue_str;
                if (!(t < 1.0f))
                    t = 1.0f;
                float fade = 1.0f - t;
                toLight.Unitize();
                if (camDir.Dot(toLight) > 0.0f && fade > 0.0f) {
                    col.g = 1.0f - col.g;
                    if (BSGraphics_gState_uiFrameCount == light->LensFlareLastFrame + 1) {
                        ++light->LensFlareFrameCount;
                        usedIndex[light->LensFlareIndex] = true;
                        LightPosData[light->LensFlareIndex] = col;
                    } else {
                        light->LensFlareFrameCount = 1;
                        needsfreeindexcolor[needsFreeIndexCount] = col;
                        pneedsfreeindex[needsFreeIndexCount] = light;
                        ++needsFreeIndexCount;
                    }
                    light->LensFlareLastFrame = BSGraphics_gState_uiFrameCount;
                    if (++NumLensFlareLights > 16)
                        break;
                }
            }
        }
    }

    unsigned freeIndex = 0;
    for (unsigned i = 0; i < needsFreeIndexCount; ++i) {
        unsigned slot;
        do {
            slot = freeIndex++;
        } while (usedIndex[slot] && freeIndex < 16);
        if (freeIndex < 16) {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareIndex = freeIndex - 1;
                LightPosData[freeIndex - 1] = needsfreeindexcolor[i];
            } else {
                SunIndex = freeIndex - 1;
                LightPosData[freeIndex - 1] = needsfreeindexcolor[i];
            }
        } else {
            BSLight* light = pneedsfreeindex[i];
            if (light) {
                light->LensFlareFrameCount = 1;
                light->LensFlareLastFrame = BSGraphics_gState_uiFrameCount - 10;
            } else {
                SunFrameCount = 1;
                SunLastFrame = BSGraphics_gState_uiFrameCount - 10;
            }
        }
    }
}
}   // namespace ns_BSImagespaceShaderLensFlare_SetupVisLightData

// @f4 0x142819560  bsshader/shaders/BSImagespaceShaderLensFlare.cpp:201
namespace ns_BSImagespaceShaderLensFlare_SetupLensFlare {
class NiPoint3 {
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3& o) const { return NiPoint3(x + o.x, y + o.y, z + o.z); }
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    float Dot(const NiPoint3& o) const { return x * o.x + y * o.y + z * o.z; }
    float Length() const { return sqrtf(Dot(*this)); }
    float Unitize() {
        float length = Length();
        if (length > 1.0e-6f) {
            float inverse = 1.0f / length;
            x *= inverse;
            y *= inverse;
            z *= inverse;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return length;
    }
};

struct NiColor {
    float r, g, b;
    NiColor() {}
    NiColor(float ar, float ag, float ab) : r(ar), g(ag), b(ab) {}
    NiColor& operator+=(const NiColor& c) { r += c.r; g += c.g; b += c.b; return *this; }
    NiColor& operator-=(const NiColor& c) { r -= c.r; g -= c.g; b -= c.b; return *this; }
    NiColor& operator*=(float f) { r *= f; g *= f; b *= f; return *this; }
};

struct NiPoint4 {
    float x, y, z, w;
};

struct NiTransform {
    NiPoint4 rotate[3];
    NiPoint3 translate;
    float scale;
};

class NiCamera {
public:
    char pad[0x70];
    NiTransform world;
    bool WorldPtToScreenPt3(const NiPoint3& kPt, float& fBx, float& fBy, float& fBz, float fZeroTolerance) const;
};

class NiLight {
public:
    char pad[0x70];
    NiTransform world;
    char pad2[0x12c - 0xb0];
    NiColor diffuse;
    float radius;
};

struct BSLensFlareRenderData {
    float radius;
    float colorLerp;
};

class BSLight {
public:
    char pad[0xa4];
    float spotFalloff;
    char pad1[0xb8 - 0xa8];
    NiLight* spLight;
    char pad2[0x180 - 0xc0];
    unsigned lightType;
    char pad3[0x188 - 0x184];
    BSLensFlareRenderData* pLensFlare;
};

struct SkyLike {
    char pad[0x1f8];
    BSLight* sunLight;
};


extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern SkyLike* BSShaderManager_St;
extern NiPoint3 BSImagespaceShaderLensFlare_SunPos;
extern float BSImagespaceShaderLensFlare_SunColor_a;
extern float fAlpha_2;
extern float fLensFlareFalloffRange_uValue_str;
extern NiColor NiColor_WHITE;
extern NiColor InfluencedColor;
extern unsigned BSGraphics_gState_uiBackBufferWidth;
extern unsigned BSGraphics_gState_uiBackBufferHeight;

class BSImagespaceShaderLensFlare {
public:
    char pad[0x240];
    ImageSpaceShaderParam Param;
    char pad2[0x348 - 0x240 - 144];
    float fAngle;
    float fLensFlareAlignment;

    bool SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight);
};

static inline NiColor Sub(const NiColor& a, const NiColor& b) {
    NiColor c = a;
    c -= b;
    return c;
}

static inline float Clamp01(float v) {
    if (v > 1.0f)
        v = 1.0f;
    else if (v < 0.0f)
        v = 0.0f;
    return v;
}

// src: PC_PDB_2019 0x142819560
bool BSImagespaceShaderLensFlare::SetupLensFlare(const NiCamera& arCamera, const BSLight* apLight) {
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
    if (!lensFlare)
        return false;

    bool bSun = !apLight;
    if (!apLight)
        apLight = BSShaderManager_St->sunLight;
    NiLight* nl = apLight->spLight;

    NiPoint3 lensFlareOrigin;
    if (bSun) {
        lensFlareOrigin = BSImagespaceShaderLensFlare_SunPos + arCamera.world.translate;
        fAlpha_2 = BSImagespaceShaderLensFlare_SunColor_a;
    } else {
        lensFlareOrigin = nl->world.translate;
        fAlpha_2 = 1.0f;
    }

    NiColor kColor = apLight->spLight->diffuse;
    NiColor kDiff;
    kDiff = Sub(kColor, NiColor_WHITE);
    NiColor kRes;
    kRes = NiColor(NiColor_WHITE.r, NiColor_WHITE.g, NiColor_WHITE.b);
    kDiff *= lensFlare->colorLerp;
    kRes += kDiff;
    InfluencedColor = kRes;

    float fx, fy, fz;
    if (arCamera.WorldPtToScreenPt3(lensFlareOrigin, fx, fy, fz, 1.0e-5f)) {
        if (bSun)
            fz = 1.0f;

        NiPoint3 camDir(arCamera.world.rotate[0].x, arCamera.world.rotate[0].y, arCamera.world.rotate[0].z);
        camDir.Unitize();

        NiPoint3 dir = bSun ? BSImagespaceShaderLensFlare_SunPos : lensFlareOrigin - arCamera.world.translate;
        if (!bSun) {
            float distance = dir.Length();
            float t = distance - nl->radius * lensFlare->radius;
            if (!(t > 0.0f))
                t = 0.0f;
            t = t / fLensFlareFalloffRange_uValue_str;
            if (!(t < 1.0f))
                t = 1.0f;
            float fade = 1.0f - t;
            fAlpha_2 = fade;
            if (apLight->lightType == 6) {
                NiPoint3 lightDir(-nl->world.rotate[0].x, -nl->world.rotate[0].y, -nl->world.rotate[0].z);
                dir.Unitize();
                float d = Clamp01(dir.Dot(lightDir));
                float a = Clamp01(apLight->spotFalloff);
                float f = 0.0f;
                if (a < 1.0f)
                    f = Clamp01((1.0f - d) / (1.0f - a));
                fAlpha_2 *= 1.0f - f;
            }
        }

        dir.Unitize();
        float alignment = dir.Dot(camDir);
        fLensFlareAlignment = alignment;
        if (alignment > 0.0f && fAlpha_2 > 0.0f) {
            Param.SetVertexConstant(1, fx, fy, fz, 0.0f);
            float aspect = (float)BSGraphics_gState_uiBackBufferWidth / (float)BSGraphics_gState_uiBackBufferHeight;
            fAngle = atan2f((fy - 0.5f) / aspect, fx - 0.5f);
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSImagespaceShaderLensFlare_SetupLensFlare
