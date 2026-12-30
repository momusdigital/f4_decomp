// Functions of bsshader/ImageSpaceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14284c680  bsshader/ImageSpaceData.cpp:26
namespace ns_ImageSpaceBaseData_ctor {
#pragma pack(push, 1)
struct ImageSpaceBaseData
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned __int64 u34;
	unsigned __int64 u3c;
	unsigned __int64 u44;
	unsigned __int64 u4c;
	unsigned int u54;
};
#pragma pack(pop)

ImageSpaceBaseData* ImageSpaceBaseData_ctor(ImageSpaceBaseData* apThis)
{
	apThis->u0 = 0x40400000;
	apThis->u4 = 0x40e00000;
	apThis->u34 = 0;
	apThis->u3c = 0;
	apThis->u44 = 0;
	apThis->u54 = 0;
	apThis->u8 = 0x3f19999a;
	apThis->uc = 0x3f000000;
	apThis->u10 = 0x3e19999a;
	apThis->u14 = 0x3e19999a;
	apThis->u1c = 0x3fc00000;
	apThis->u18 = 0x3fe66666;
	apThis->u20 = 0x40600000;
	apThis->u24 = 0x3f666666;
	apThis->u28 = 0x3fc00000;
	apThis->u2c = 0x3f8ccccd;
	apThis->u4c = 0x40000000;
	return apThis;
}
}   // namespace ns_ImageSpaceBaseData_ctor

// @f4 0x14284c700  bsshader/ImageSpaceData.cpp:118
namespace ns_ImageSpaceBaseData_WeightedAdd {
struct Object2
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
};

struct ImageSpaceBaseData
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    float m40;
    float m44;
    float m48;
    float m4c;
    float m50;
    float m54;
};

void ImageSpaceBaseData_WeightedAdd(Object2* aOp1AndDest, ImageSpaceBaseData* aOp2, float afOp2Weigtht)
{
    aOp1AndDest->m0 = (afOp2Weigtht * aOp2->m0) + aOp1AndDest->m0;
    aOp1AndDest->m4 = (afOp2Weigtht * aOp2->m4) + aOp1AndDest->m4;
    aOp1AndDest->m8 = (afOp2Weigtht * aOp2->m8) + aOp1AndDest->m8;
    aOp1AndDest->mc = (afOp2Weigtht * aOp2->mc) + aOp1AndDest->mc;
    aOp1AndDest->m10 = (afOp2Weigtht * aOp2->m10) + aOp1AndDest->m10;
    aOp1AndDest->m14 = (afOp2Weigtht * aOp2->m14) + aOp1AndDest->m14;
    aOp1AndDest->m18 = (afOp2Weigtht * aOp2->m18) + aOp1AndDest->m18;
    aOp1AndDest->m1c = (afOp2Weigtht * aOp2->m1c) + aOp1AndDest->m1c;
    aOp1AndDest->m20 = (afOp2Weigtht * aOp2->m20) + aOp1AndDest->m20;
    aOp1AndDest->m24 = (afOp2Weigtht * aOp2->m24) + aOp1AndDest->m24;
    aOp1AndDest->m28 = (afOp2Weigtht * aOp2->m28) + aOp1AndDest->m28;
    aOp1AndDest->m2c = (afOp2Weigtht * aOp2->m2c) + aOp1AndDest->m2c;
    aOp1AndDest->m30 = (afOp2Weigtht * aOp2->m30) + aOp1AndDest->m30;
    aOp1AndDest->m34 = (afOp2Weigtht * aOp2->m34) + aOp1AndDest->m34;
    aOp1AndDest->m38 = (afOp2Weigtht * aOp2->m38) + aOp1AndDest->m38;
    aOp1AndDest->m3c = (afOp2Weigtht * aOp2->m3c) + aOp1AndDest->m3c;
    aOp1AndDest->m40 = (afOp2Weigtht * aOp2->m40) + aOp1AndDest->m40;
    aOp1AndDest->m44 = (afOp2Weigtht * aOp2->m44) + aOp1AndDest->m44;
    aOp1AndDest->m48 = (afOp2Weigtht * aOp2->m48) + aOp1AndDest->m48;
    aOp1AndDest->m50 = (afOp2Weigtht * aOp2->m50) + aOp1AndDest->m50;
    aOp1AndDest->m54 = (afOp2Weigtht * aOp2->m54) + aOp1AndDest->m54;

    uint32_t uiDst = (uint32_t)(__int64)(&aOp1AndDest->m4c)[0];
    uint32_t uiSrc = (uint32_t)(__int64)(&aOp2->m4c)[0];
    (&aOp1AndDest->m4c)[0] = (float)(__int64)((((uint32_t)((float)(__int64)(uiSrc >> 3) * afOp2Weigtht + (float)(__int64)(uiDst >> 3)) << 3) | ((uiSrc | uiDst) & 0xffffff87u)));
}
}   // namespace ns_ImageSpaceBaseData_WeightedAdd

// @f4 0x14284c8d0  bsshader/ImageSpaceData.cpp:151
struct ImageSpaceBaseData {
  struct HDR {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale,
        eyeAdaptStrength;
  } hdrData;

  struct Cinematic {
    float saturation, brightness, contrast;
  } cinematicData;

  struct Tint {
    float amount;
    struct Color {
      float red, green, blue;
    } color;
  } tintData;

  float dofData[6];
};

// src: modding community, ImageSpaceBaseData layout; interpolation inferred
// from the caller.
void ImageSpaceBaseData_Blend(ImageSpaceBaseData &result, const ImageSpaceBaseData &from,
                   const ImageSpaceBaseData &to, float fraction) {
  const float remaining = 1.0f - fraction;
  result.hdrData.eyeAdaptSpeed = remaining * from.hdrData.eyeAdaptSpeed +
                                 fraction * to.hdrData.eyeAdaptSpeed;
  result.hdrData.bloomBlurRadius = remaining * from.hdrData.bloomBlurRadius +
                                   fraction * to.hdrData.bloomBlurRadius;
  result.hdrData.bloomThreshold = remaining * from.hdrData.bloomThreshold +
                                  fraction * to.hdrData.bloomThreshold;
  result.hdrData.bloomScale =
      remaining * from.hdrData.bloomScale + fraction * to.hdrData.bloomScale;
  result.hdrData.receiveBloomThreshold =
      remaining * from.hdrData.receiveBloomThreshold +
      fraction * to.hdrData.receiveBloomThreshold;
  result.hdrData.white =
      remaining * from.hdrData.white + fraction * to.hdrData.white;
  result.hdrData.sunlightScale = remaining * from.hdrData.sunlightScale +
                                 fraction * to.hdrData.sunlightScale;
  result.hdrData.skyScale =
      remaining * from.hdrData.skyScale + fraction * to.hdrData.skyScale;
  result.hdrData.eyeAdaptStrength = remaining * from.hdrData.eyeAdaptStrength +
                                    fraction * to.hdrData.eyeAdaptStrength;
  result.cinematicData.saturation = remaining * from.cinematicData.saturation +
                                    fraction * to.cinematicData.saturation;
  result.cinematicData.brightness = remaining * from.cinematicData.brightness +
                                    fraction * to.cinematicData.brightness;
  result.cinematicData.contrast = remaining * from.cinematicData.contrast +
                                  fraction * to.cinematicData.contrast;
  result.tintData.amount =
      remaining * from.tintData.amount + fraction * to.tintData.amount;
  result.tintData.color.red =
      remaining * from.tintData.color.red + fraction * to.tintData.color.red;
  result.tintData.color.green = remaining * from.tintData.color.green +
                                fraction * to.tintData.color.green;
  result.tintData.color.blue =
      remaining * from.tintData.color.blue + fraction * to.tintData.color.blue;
  for (unsigned i = 0; i < 6; ++i)
    result.dofData[i] = remaining * from.dofData[i] + fraction * to.dofData[i];
}

// @f4 0x14284cb20  bsshader/ImageSpaceData.cpp:185
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFieldsACAnd58And60And68And70And8CAndA4And98(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 172) = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
    *reinterpret_cast<uint32_t*>(fields + 112) = 0;
    *reinterpret_cast<uint32_t*>(fields + 140) = 0;
    *reinterpret_cast<uint32_t*>(fields + 164) = 0;
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
}

// @f4 0x14284cb60  bsshader/ImageSpaceData.cpp:170
namespace ns_ImageSpaceData_SetBaseData {
struct ImageSpaceBaseData {
    uint32_t values[22];
};

struct Color {
    __forceinline void operator*=(const float& scale) {
        red *= scale;
        green *= scale;
        blue *= scale;
    }

    float red;
    float green;
    float blue;
};

struct ImageSpaceData {
    void ImageSpaceData_SetBaseData(const ImageSpaceBaseData& params);

    union {
        ImageSpaceBaseData kBaseData;
        struct {
            uint8_t unk00[0x30];
            float intensity;
            Color color;
        };
    };
    uint8_t unk58[0x50];
    float fHighestTintAmount;
};

// Copies the parameters and premultiplies the colour by the intensity.
void ImageSpaceData::ImageSpaceData_SetBaseData(const ImageSpaceBaseData& apBaseData) {
    kBaseData = apBaseData;
    fHighestTintAmount = intensity;
    color *= fHighestTintAmount;
}
}   // namespace ns_ImageSpaceData_SetBaseData

// @f4 0x14284cd30  bsshader/ImageSpaceData.cpp:255
extern __declspec(thread) unsigned int etMemContextS;

struct BlendParameters
{
    float channels[9];
    float color[3];
    float weight;
    float weightedColor[3];
};

struct BlendState : BlendParameters
{
    float otherParameters[26];
    float maximumWeight;
};

void ImageSpaceData_ApplyBaseModifier(BlendState& state, const BlendParameters& scale,
                   const BlendParameters& offset, float amount)
{
    const unsigned int previousContext = etMemContextS;
    etMemContextS = 31;

    for (int i = 0; i < 9; ++i)
        state.channels[i] -= (state.channels[i] - (state.channels[i] * scale.channels[i] + offset.channels[i])) * amount;
    for (int i = 0; i < 3; ++i)
        state.color[i] -= (state.color[i] - (state.color[i] * scale.color[i] + offset.color[i])) * amount;

    if (scale.weight > state.maximumWeight)
        state.maximumWeight = scale.weight;
    const float weight = scale.weight;
    state.weight += weight;
    for (int i = 0; i < 3; ++i)
        state.weightedColor[i] += weight * scale.weightedColor[i];

    etMemContextS = previousContext;
}

// @f4 0x14284cf90  bsshader/ImageSpaceData.cpp:292
struct Src {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    uint32_t u1c;
    uint32_t u20;
    uint32_t u24;
    uint32_t u28;
    uint32_t u2c;
    uint32_t u30;
    float f34;
    uint32_t u38;
    uint32_t u3c;
    float f40;
    float f44;
    uint32_t u48;
    float f4c;
};

struct Dst {
    uint8_t unk00[0x58];
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
    uint32_t u74;
    uint32_t u78;
    uint32_t u7c;
    uint32_t u80;
    uint32_t u84;
    uint32_t u88;
    float f8c;
    uint32_t u90;
    uint32_t u94;
    float f98;
    float f9c;
    uint32_t ua0;
    float fa4;
    uint32_t ua8;
    float fac;
};

extern "C" void ImageSpaceData_ApplyModifierData(Dst* self, Src* src)
{
    float v = src->f00;
    if (v > self->fac) {
        self->fac = v;
    }

    float x = src->f00;
    self->f58 = x + self->f58;
    self->f5c = x * src->f04 + self->f5c;
    self->f60 = x * src->f08 + self->f60;
    self->f64 = x * src->f0c + self->f64;

    float f102 = src->f10;
    if (f102 > self->f68) {
        self->f68 = f102;
    }

    float f142 = src->f14;
    if (f142 > self->f6c) {
        self->f6c = f142;
    }

    float f182 = src->f18;
    if (f182 > self->f70) {
        self->f70 = f182;
        self->u74 = src->u1c;
        self->u78 = src->u20;
        self->u7c = src->u24;
        self->u80 = src->u28;
        self->u84 = src->u2c;
        self->u88 = src->u30;
    }

    float f342 = src->f34;
    if (f342 > self->f8c) {
        self->f8c = f342;
        self->u90 = src->u38;
        self->u94 = src->u3c;
        self->ua0 = src->u48;
    }

    float f982 = self->f98;
    float v40 = src->f40;
    if (!(v40 > f982)) {
        v40 = f982;
    }
    self->f98 = v40;

    float v9c = self->f9c;
    float v44 = src->f44;
    if (!(v44 > v9c)) {
        v44 = v9c;
    }
    self->f9c = v44;

    self->fa4 = src->f4c * self->fa4;
}
