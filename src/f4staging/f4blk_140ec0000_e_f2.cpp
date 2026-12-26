// src/f4staging/f4blk_140ec0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <string.h>
#include <math.h>

// @f4 0x140ecefb0
namespace f4m_140ecefb0 {
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INISettingCollection> bPipboyEffectColorOnLight;
extern SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh;
extern SettingT<INISettingCollection> strPipboyScreenGlowEffect;

class BSShaderMaterial
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual int GetFeature() const;
};

class BSEffectShaderMaterial : public BSShaderMaterial
{
public:
    uint8_t materialData[0x40];
    float baseColorR;
    float baseColorG;
    float baseColorB;
};

class BSShaderProperty
{
public:
    uint8_t propertyData[0x58];
    BSEffectShaderMaterial* material;
};

class BSGeometry;
class NiNode;

class NiAVObject
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual NiNode* IsNode();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual BSGeometry* IsGeometry();
    virtual void Reserved48();
    virtual void Reserved50();
    virtual void Reserved58();
    virtual void Reserved60();
    virtual void Reserved68();
    virtual void Reserved70();
    virtual void Reserved78();
    virtual void Reserved80();
    virtual void Reserved88();
    virtual void Reserved90();
    virtual void Reserved98();
    virtual void ReservedA0();
    virtual void ReservedA8();
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void ReservedD0();
    virtual void ReservedD8();
    virtual void ReservedE0();
    virtual void ReservedE8();
    virtual void ReservedF0();
    virtual void ReservedF8();
    virtual void Reserved100();
    virtual void Reserved108();
    virtual void Reserved110();
    virtual void Reserved118();
    virtual void Reserved120();
    virtual void Reserved128();
    virtual void Reserved130();
    virtual void Reserved138();
    virtual void Reserved140();
    virtual void Reserved148();
    virtual void Reserved150();
    virtual void Reserved158();
    virtual void Reserved160();
    virtual void SetAppCulled(bool culled);

    void* reserved08;
    BSFixedString name;
    uint8_t objectData[0xf0];
    uint8_t flags;
};

class BSGeometry : public NiAVObject
{
public:
    uint8_t geometryData[0x28];
    BSShaderProperty* shaderProperty;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// Applies the Pip-Boy screen glow colour to every glow mesh below a node and shows or hides it.
struct GlowMeshVisitor
{
    const bool* recurse;
    const bool* show;

    BSContainer::ForEachResult operator()(NiAVObject* child) const;
};

class NiNode : public NiAVObject
{
public:
    BSContainer::ForEachResult FUN_140ecefb0(const GlowMeshVisitor& visitor) const;

    uint8_t nodeData[0x18];
    NiAVObject** children;
    uint16_t childCapacity;
    uint16_t childCount;
};

inline void UpdateGlowMeshes(NiAVObject* object, bool recurse, bool show)
{
    if (NiNode* node = object->IsNode()) {
        GlowMeshVisitor visitor = { &recurse, &show };
        node->FUN_140ecefb0(visitor);
    }
}

inline float ClampChannel(float value)
{
    if (value > 1.0f)
        value = 1.0f;
    else if (value < 0.0f)
        value = 0.0f;
    return value;
}

inline BSContainer::ForEachResult GlowMeshVisitor::operator()(NiAVObject* child) const
{
    if (child->IsNode()) {
        if (*recurse)
        {
            const bool recurseChildren = *recurse;
            const bool showChildren = *show;
            UpdateGlowMeshes(child, recurseChildren, showChildren);
        }
        return BSContainer::Continue;
    }

    const char* prefix = strPipboyScreenGlowEffect.uValue.str;
    if (_strnicmp(child->name.QString(), prefix, strlen(prefix)) == 0 && (child->flags & 1) == *show) {
        if (*show && bPipboyEffectColorOnLight.uValue.b) {
            BSGeometry* geometry = child->IsGeometry();
            if (geometry && geometry->shaderProperty) {
                BSEffectShaderMaterial* material = geometry->shaderProperty->material;
                if (material && material->GetFeature() == 1) {
                    float red = fPipboyEffectColorR.uValue.f;
                    float green = fPipboyEffectColorG.uValue.f;
                    float blue = fPipboyEffectColorB.uValue.f;
                    const float luminance = sqrtf(red * red * 0.75f + green * green * 0.89f + blue * blue * 0.8f);
                    const float saturation = fPipboyEffectColorSaturationMesh.uValue.f;
                    red = (red - luminance) * saturation + luminance;
                    green = (green - luminance) * saturation + luminance;
                    blue = (blue - luminance) * saturation + luminance;
                    red = ClampChannel(red);
                    green = ClampChannel(green);
                    blue = ClampChannel(blue);
                    material->baseColorR = red;
                    material->baseColorG = green;
                    material->baseColorB = blue;
                }
            }
        }
        child->SetAppCulled(!*show);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult NiNode::FUN_140ecefb0(const GlowMeshVisitor& visitor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (uint32_t index = 0; result == BSContainer::Continue && index < childCount; ++index) {
        NiAVObject* child = children[index];
        if (child)
            result = visitor(child);
    }
    return result;
}
}   // namespace f4m_140ecefb0
