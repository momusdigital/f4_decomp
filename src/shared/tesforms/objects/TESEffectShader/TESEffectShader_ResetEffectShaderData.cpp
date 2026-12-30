#include "NiPoint2.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

class NiTexture : public NiRefObject {};

static inline void setTexture(NiPointer<NiTexture>& texture, NiTexture* replacement)
{
    NiTexture* old = texture.m_pObject;
    if (old != replacement) {
        if (replacement)
            replacement->IncRefCount();
        texture.m_pObject = replacement;
        if (old)
            old->DecRefCount();
    }
}

struct NiColorA {
    float r, g, b, a;
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}

    NiColorA operator*(float scale) const {
        NiColorA result = *this;
        result.r *= scale;
        result.g *= scale;
        result.b *= scale;
        result.a *= scale;
        return result;
    }
};

static unsigned char red(unsigned color) {
    return static_cast<unsigned char>(color);
}

static unsigned char green(unsigned color) {
    return static_cast<unsigned char>(static_cast<unsigned short>(color) >> 8);
}

static unsigned char blue(unsigned color) {
    return static_cast<unsigned char>(color >> 16);
}

struct TESEffectShader {
    unsigned char formAndTextures[0x50];
    int sourceBlend, blendOperation, depthCompare;
    unsigned Data_uiFillColor1;
    float fillFadeIn, fillHold, fillFadeOut, fillPersistentRatio;
    float fillPulseAmplitude, fillPulseFrequency, textureSpeedU, textureSpeedV;
    float edgeFalloff;
    unsigned Data_uiEdgeColor;
    float edgeFadeIn, edgeHold, edgeFadeOut, edgePersistentRatio;
    float edgePulseAmplitude, edgePulseFrequency, fillAlpha, edgeAlpha;
    int destinationBlend;
    unsigned char particleSettings[8];
    float alphaTest;
    unsigned char animationSettings[0x30];
    unsigned Data_uiFlags;
    float scaleU, scaleV;

    bool flag(unsigned bit) const { return ((Data_uiFlags >> bit) & 1) != 0; }
};

struct NiAVObject {
    unsigned char effectData[0xbc];
    float m_kWorldBound_m_fRadius;
};

struct BSEffectShaderData {
    unsigned uiRefCount;
    void* pNodeFilterFunction;
    NiPointer<NiTexture> fillTexture, paletteTexture, holesTexture;
    unsigned eTextureClampMode;
    NiColorA fill, edge;
    float baseAlpha, fillLevel, edgeLevel;
    NiPoint2 offset;
    float scaleU, scaleV;
    float edgeFalloff, diameter;
    unsigned sourceBlend, destinationBlend, depthCompare;
    unsigned char alphaTest;
    bool option1, option2, option6, option7, option8, option9, option11;
};

extern NiTexture* BSGraphics_gState_pDefaultTexEffectMap_m_pObject;
extern NiTexture* BSGraphics_gState_pDefaultTextureBlack_m_pObject;
extern unsigned BlendModeTranslate[], ZTestTranslate[];

void TESEffectShader_ResetEffectShaderData(const TESEffectShader& form, BSEffectShaderData& arData, NiAVObject* apObject,
                   NiTexture* apTex, NiTexture* apBlockOutTex, NiTexture* apPaletteTex)
{
    unsigned fill = form.Data_uiFillColor1;
    unsigned edge = form.Data_uiEdgeColor;
    if (apTex)
        setTexture(arData.fillTexture, apTex);
    else
        setTexture(arData.fillTexture, BSGraphics_gState_pDefaultTexEffectMap_m_pObject);
    if ((form.flag(1) || form.flag(2)) && !apPaletteTex)
        apPaletteTex = BSGraphics_gState_pDefaultTextureBlack_m_pObject;
    if (apPaletteTex)
        setTexture(arData.paletteTexture, apPaletteTex);
    if (apBlockOutTex)
        setTexture(arData.holesTexture, apBlockOutTex);

    const float channelScale = 1.0f / 255.0f;
    arData.fill = NiColorA(red(fill), green(fill), blue(fill), 0.0f) * channelScale;
    arData.edge = NiColorA(red(edge), green(edge), blue(edge), 0.0f) * channelScale;
    arData.fillLevel = form.fillFadeIn == 0.0f && form.fillHold == 0.0f ? form.fillAlpha : 0.0f;
    arData.edgeLevel = form.edgeFadeIn == 0.0f && form.edgeHold == 0.0f ? form.edgeAlpha : 0.0f;
    arData.offset.x = 0.0f;
    arData.offset.y = 0.0f;
    arData.scaleU = form.scaleU;
    arData.scaleV = form.scaleV;
    arData.edgeFalloff = form.edgeFalloff;
    if (apObject)
        arData.diameter = apObject->m_kWorldBound_m_fRadius * 2.0f;
    arData.sourceBlend = BlendModeTranslate[form.sourceBlend];
    arData.destinationBlend = BlendModeTranslate[form.destinationBlend];
    arData.depthCompare = ZTestTranslate[form.depthCompare];
    arData.alphaTest = static_cast<unsigned char>(form.alphaTest);
    arData.option1 = form.flag(1);
    arData.option2 = form.flag(2);
    arData.option6 = form.flag(6);
    arData.option7 = form.flag(7);
    arData.option8 = form.flag(8);
    arData.option9 = form.flag(9);
    arData.option11 = form.flag(11);
    if (form.flag(4))
        arData.edge = NiColorA(red(edge) - 255.0f, green(edge) - 255.0f, blue(edge) - 255.0f, 0.0f) * channelScale;
    else
        arData.edge = NiColorA(red(edge), green(edge), blue(edge), 0.0f) * channelScale;
}
