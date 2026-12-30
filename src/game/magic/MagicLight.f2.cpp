// Functions of game/magic/MagicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/BSLight.h"
#include "types/NiNode.h"
#include "types/OBJ_LIGH.h"

// @f4 0x140c6a410  game/magic/MagicLight.cpp:117
// src: PC_PDB_2019 0x140c6a410 (function name and parameter)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes no
// member names are gaps named by their offset)

class NiLight;


// src: PDB 1.10.155 (the constructor, the members at their offsets, static members, the size, 0xc)
class NiColor
{
public:
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    void ExtractRGB(unsigned int auiValue);
    void ExtractRGB(unsigned char auiR, unsigned char auiG, unsigned char auiB);

    NiColor& operator*=(float fScalar)
    {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }

    static const NiColor WHITE;
    static const NiColor BLACK;
    static const NiColor GREY;
    static const NiColor RED;
    static const NiColor GREEN;
    static const NiColor BLUE;
    static const NiColor YELLOW;
    static const NiColor PURPLE;
    static const NiColor CYAN;

    float r;
    float g;
    float b;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x18)
struct REFR_LIGHT
{
    NiPointer<NiLight> spLight;
    NiPointer<BSLight> spBSLight;
    float fWantDimmer;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x170; the ranges before the colour members are gaps)
class NiLight
{
public:
    uint8_t unknown000[0x120];
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x28];
};


// src: PDB 1.10.155 (members at their offsets, the size, 0x1c0; the bases and the members this function does
// not touch are gaps named by their offset)
class TESObjectLIGH
{
public:
    unsigned int GetColor() { return data.color; }
    void Update(const REFR_LIGHT& arLightData, TESObjectREFR* apRequester, float afDeltaTime);

    uint8_t unknown000[0x148];
    OBJ_LIGH data;
    uint8_t unknown180[0x40];
};

// src: PDB 1.10.155 (the constructors, the destructor, the members at their offsets, the size, 0x38)
class MagicLight
{
public:
    MagicLight(unsigned int aiLightID, NiAVObject* apObj);
    MagicLight(unsigned int aiLightID, TESObjectREFR* apRef);
    ~MagicLight();

    void Update(float afDelta);

    NiPointer<NiNode> pParent;
    TESObjectLIGH* pLightObject;
    REFR_LIGHT LightData;
    float fFadeTimer;
    float fFadeTargetTime;
    bool bFadeIn;
};

void MagicLight::Update(float afDelta)
{
    if (pLightObject)
    {
        if (fFadeTargetTime > 0.0f)
        {
            fFadeTimer += afDelta;
            unsigned int ucolor = pLightObject->GetColor();
            // Q14: the middle byte is taken through an unsigned short, kept for the bytes (the PDB lists no such shaping;
            // the plain mask, the unsigned char casts alone and the int cast each make the target DIFFER)
            NiColor color(static_cast<float>(static_cast<unsigned char>(ucolor)),
                          static_cast<float>(static_cast<unsigned char>(static_cast<unsigned short>(ucolor) >> 8)),
                          static_cast<float>(static_cast<unsigned char>(ucolor >> 16)));
            float fLightScale;
            if (bFadeIn)
                fLightScale = fFadeTimer / fFadeTargetTime;
            else
                fLightScale = 1.0f - fFadeTimer / fFadeTargetTime;
            if (fLightScale > 1.0f)
            {
                fFadeTargetTime = 0.0f;
                fLightScale = 1.0f;
            }
            else if (fLightScale < 0.0f)
            {
                fFadeTargetTime = 0.0f;
                fLightScale = 0.0f;
            }
            color *= fLightScale / 255.0f;
            LightData.spLight->m_kDiff = color;
        }
        pLightObject->Update(LightData, 0, afDelta);
    }
}
