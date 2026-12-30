// Functions of shared/tesforms/objects/TESEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include <math.h>
#include "types/BGSSoundDescriptorForm.h"
#include "types/EffectShaderData.h"
#include "types/TESModel.h"

// @f4 0x140311dd0  shared/tesforms/objects/TESEffectShader.cpp:612
namespace ns_TESEffectShader_AnimateEffectShader {
extern const float real_3b808081;
static float NI_TWO_PI_TESEffectShader = 6.28318548f;
extern SettingT<GameSettingCollection> fEffectShaderFillEdgeMinFadeRate;

class NiColorA {
  public:
    float r, g, b, a;

    NiColorA() {}
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    NiColorA(const NiColorA& value) : r(value.r), g(value.g), b(value.b), a(value.a) {}
    NiColorA(unsigned color) {
        r = static_cast<unsigned char>(color);
        g = static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8);
        b = static_cast<unsigned char>(color >> 16);
        a = 0.0f;
    }
    NiColorA& operator*=(float scale) {
        r *= scale;
        g *= scale;
        b *= scale;
        a *= scale;
        return *this;
    }
};

class BSEffectShaderData {
  public:
    char textures[0x2c];
    NiColorA FillColor, RimColor;
    float fBaseFillScale, fBaseFillAlpha, fBaseRimAlpha;
    float fUOffset, fVOffset;
    char renderState[0x1c];
    unsigned char ucAlphaTestRef;
};


namespace BSResource {
struct ID;
}


class TESEffectShader : public TESForm, public TESModel {
    EffectShaderData Data;

  public:
    void AnimateEffectShader(BSEffectShaderData* apData, float afTimeDelta, float afAlphaTime,
                             float afTime, bool abFade);
};

// The call passes the receiver first, then three floats in registers and the fade flag on the stack.
// @f4-second-body 0x140312360
float TESEffectShader_AnimateValue(TESEffectShader* self, float afCurrentValue, float afTimeDelta, float afTime,
                    bool abFade, float afFadeIn, float afFadeOut, float afFullTime, float afFullValue,
                    float afPersistentValue, float afMinFadeRate) {
    float result;
    if (abFade && afTime > afFadeIn + afFullTime) {
        if (afFadeOut > 0.0f) {
            float rate = (afPersistentValue != 0.0f ? afPersistentValue : afFullValue) / afFadeOut;
            if (rate < afMinFadeRate)
                rate = afMinFadeRate;
            afCurrentValue -= rate * afTimeDelta;
            result = 0.0f > afCurrentValue ? 0.0f : afCurrentValue;
        } else {
            result = 0.0f;
        }
    } else if (afTime < afFadeIn) {
        float next = afTimeDelta / afFadeIn * afFullValue + afCurrentValue;
        result = afFullValue < next ? afFullValue : next;
    } else if ((afTime -= afFadeIn) < afFullTime) {
        result = afFullValue;
    } else if ((afTime -= afFullTime) < afFadeOut) {
        afCurrentValue -= fabsf(afFullValue - afPersistentValue) * (afTimeDelta / afFadeOut);
        result = afPersistentValue > afCurrentValue ? afPersistentValue : afCurrentValue;
    } else {
        result = afPersistentValue;
    }
    return result;
}

extern NiColorA AnimateValueT_NiColorA(const float* apKeyTimes, const NiColorA* apKeyValues, unsigned auiNumKeys,
                              float afCurrentTime);

static inline float clampToRange(float value, float low, float high) {
    if (value > high)
        value = high;
    else if (value < low)
        value = low;
    return value;
}

static inline float animateKeys(const float* times, const float* values, unsigned count, float time) {
    const float t = clampToRange(time, times[0], times[count - 1]);
    unsigned next = 0;
    while (next < count && t > times[next])
        ++next;
    unsigned prev = next ? next - 1 : 0;
    const float& end = times[next];
    const float& start = times[prev];
    if (start != end)
        return (t - start) / (end - start) * (values[next] - values[prev]) + values[prev];
    return values[prev];
}

// src: PC_PDB_2019 0x140311dd0
void TESEffectShader::AnimateEffectShader(BSEffectShaderData* apData, float afTimeDelta,
                                          float afAlphaTime, float afTime, bool abFade) {
    if (!apData)
        return;

    NiColorA fillColorA[3];
    fillColorA[0] = NiColorA(Data.uiFillColor1);
    fillColorA[0] *= real_3b808081;
    fillColorA[1] = NiColorA(Data.uiFillColor2);
    fillColorA[1] *= real_3b808081;
    fillColorA[2] = NiColorA(Data.uiFillColor3);
    fillColorA[2] *= real_3b808081;
    NiColorA newFillColor = AnimateValueT_NiColorA(Data.fFillColorTimeA, fillColorA, 3, afTime);
    apData->FillColor = newFillColor;
    apData->fBaseFillScale = animateKeys(Data.fFillColorTimeA, Data.fFillColorScaleA, 3, afTime);

    apData->fBaseFillAlpha = TESEffectShader_AnimateValue(
        this, apData->fBaseFillAlpha, afTimeDelta, afAlphaTime, abFade, Data.fFillAlphaFadeInTime,
        Data.fFillAlphaFadeOutTime, Data.fFillAlphaFullTime, Data.fFillAlphaFullPercent,
        Data.fFillAlphaPersistentPercent, fEffectShaderFillEdgeMinFadeRate.Float());
    float phase = afTime * NI_TWO_PI_TESEffectShader;
    apData->FillColor.a =
        clampToRange(apData->fBaseFillAlpha * (1.0f + sinf(phase * Data.fFillAlphaPulseFrequency) *
                                                          Data.fFillAlphaPulseAmplitude),
                     0.0f, 1.0f);

    apData->fBaseRimAlpha = TESEffectShader_AnimateValue(
        this, apData->fBaseRimAlpha, afTimeDelta, afAlphaTime, abFade, Data.fEdgeAlphaFadeInTime,
        Data.fEdgeAlphaFadeOutTime, Data.fEdgeAlphaFullTime, Data.fEdgeAlphaFullPercent,
        Data.fEdgeAlphaPersistentPercent, fEffectShaderFillEdgeMinFadeRate.Float());
    apData->RimColor.a =
        clampToRange(apData->fBaseRimAlpha * (1.0f + sinf(phase * Data.fEdgeAlphaPulseFrequency) *
                                                         Data.fEdgeAlphaPulseAmplitude),
                     0.0f, 1.0f);

    apData->fUOffset += afTimeDelta * Data.fFillTextureUAnimSpeed;
    apData->fVOffset += afTimeDelta * Data.fFillTextureVAnimSpeed;

    unsigned alphaRef;
    if (Data.fAlphaTestStartTime == Data.fAlphaTestEndTime) {
        alphaRef = static_cast<unsigned>(Data.fAlphaTestStartValue);
    } else {
        float t = clampToRange(afTime, Data.fAlphaTestStartTime, Data.fAlphaTestEndTime);
        alphaRef = static_cast<unsigned>((t - Data.fAlphaTestStartTime) /
                                             (Data.fAlphaTestEndTime - Data.fAlphaTestStartTime) *
                                             (Data.fAlphaTestEndValue - Data.fAlphaTestStartValue) +
                                         Data.fAlphaTestStartValue);
    }
    apData->ucAlphaTestRef = static_cast<unsigned char>(alphaRef);
}
}   // namespace ns_TESEffectShader_AnimateEffectShader

// @f4 0x140312360  shared/tesforms/objects/TESEffectShader.cpp:691
class TESEffectShader
{
public:
    float AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade, float afFadeIn,
        float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue, float afMinFadeRate);
};

// src: PC_PDB_2019 0x140312360
float TESEffectShader::AnimateValue(float afCurrentValue, float afTimeDelta, float afTime, bool abFade,
    float afFadeIn, float afFadeOut, float afFullTime, float afFullValue, float afPersistentValue,
    float afMinFadeRate)
{
    float value;
    if (abFade && afTime > afFadeIn + afFullTime)
    {
        value = 0.0f;
        if (afFadeOut > value)
        {
            float fadeRate = afPersistentValue != value ? afPersistentValue : afFullValue;
            fadeRate /= afFadeOut;
            fadeRate = fadeRate >= afMinFadeRate ? fadeRate : afMinFadeRate;
            const float fadedValue = afCurrentValue - fadeRate * afTimeDelta;
            if (fadedValue >= value)
                value = fadedValue;
        }
    }
    else if (!(afTime >= afFadeIn))
    {
        value = afFullValue;
        const float fadedValue = (afTimeDelta / afFadeIn) * value + afCurrentValue;
        if (value >= fadedValue)
            value = fadedValue;
    }
    else if (!((afTime -= afFadeIn) >= afFullTime))
    {
        value = afFullValue;
    }
    else if (!((afTime -= afFullTime) >= afFadeOut))
    {
        const float valueDifference = afFullValue - afPersistentValue;
        const float fadeRange = valueDifference < 0.0f ? -valueDifference : valueDifference;
        const float fadedValue = afCurrentValue - fadeRange * (afTimeDelta / afFadeOut);
        value = afPersistentValue > fadedValue ? afPersistentValue : fadedValue;
    }
    else
    {
        value = afPersistentValue;
    }
    return value;
}

// @f4 0x140312b10  shared/tesforms/objects/TESEffectShader.cpp:78
namespace ns_AnimateValueT_NiColorA {
class NiColorA {
public:
	float r;
	float g;
	float b;
	float a;

	NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
	NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}

	NiColorA& operator+=(const NiColorA& kOther) {
		r += kOther.r;
		g += kOther.g;
		b += kOther.b;
		a += kOther.a;
		return *this;
	}
	NiColorA& operator-=(const NiColorA& kOther) {
		r -= kOther.r;
		g -= kOther.g;
		b -= kOther.b;
		a -= kOther.a;
		return *this;
	}
	NiColorA& operator*=(float fScalar) {
		r *= fScalar;
		g *= fScalar;
		b *= fScalar;
		a *= fScalar;
		return *this;
	}
	NiColorA operator+(const NiColorA& kOther) const {
		NiColorA kResult = *this;
		kResult += kOther;
		return kResult;
	}
	NiColorA operator-(const NiColorA& kOther) const {
		NiColorA kResult = *this;
		kResult -= kOther;
		return kResult;
	}
	NiColorA operator*(float fScalar) const {
		NiColorA kResult = *this;
		kResult *= fScalar;
		return kResult;
	}
};

// src: PC_PDB_2019 0x140312b10
NiColorA AnimateValueT_NiColorA(const float* apKeyTimes, const NiColorA* apKeyValues, unsigned int auiNumKeys, float afCurrentTime)
{
	NiColorA kResult;
	if (auiNumKeys != 0) {
		float fLastTime = apKeyTimes[auiNumKeys - 1];
		float fFirstTime = apKeyTimes[0];
		float fTime = afCurrentTime;
		if (fTime > fLastTime) {
			fTime = fLastTime;
		} else if (fTime < fFirstTime) {
			fTime = fFirstTime;
		}

		unsigned int uiHigh = 0;
		while (uiHigh < auiNumKeys && fTime > apKeyTimes[uiHigh]) {
			uiHigh++;
		}
		unsigned int uiLow = 0;
		if (uiHigh != 0) {
			uiLow = uiHigh - 1;
		}

		float fLowTime = apKeyTimes[uiLow];
		float fHighTime = apKeyTimes[uiHigh];
		if (fLowTime != fHighTime) {
			float fT = (fTime - fLowTime) / (fHighTime - fLowTime);
			kResult = apKeyValues[uiLow] + (apKeyValues[uiHigh] - apKeyValues[uiLow]) * fT;
		} else {
			kResult = apKeyValues[uiLow];
		}
	}
	return kResult;
}
}   // namespace ns_AnimateValueT_NiColorA

// @f4 0x1403132a0  gamebryo/corelibs/nimain/win32/NiMath.inl:127
// The smaller of two floats.
float NiMin(float a, float b)
{
    return a < b ? a : b;
}
