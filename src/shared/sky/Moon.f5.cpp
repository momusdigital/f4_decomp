// Functions of shared/sky/Moon in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "Setting.h"
#include <math.h>
#include <intrin.h>
#include "shared/NiColor.h"
#include "types/NiBillboardNode.h"

// @f4 0x140647ce0  shared/sky/Moon.cpp:304
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Moon_Update {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiRTTI;
class NiColorA;

extern float Sky_GetSunriseBegin_fcache;
extern float Sky_GetSunriseEnd_fcache;
extern float Sky_GetSunsetBegin_fcache;
extern float Sky_GetSunsetEnd_fcache;
extern int32_t Moon_eCurrentPhase;
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern SettingT<GameSettingCollection> Sun_fSunAlphaTransTime;
extern SettingT<GameSettingCollection> Sun_fSunXExtreme;   // Sun::fSunXExtreme
extern SettingT<GameSettingCollection> Sun_fSunYExtreme;   // Sun::fSunYExtreme
extern const NiColor NiColor_BLACK;
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;

class NiColorA
{
public:
    NiColorA() {}
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void unknown018();
    virtual void unknown020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
};

class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

class NiProperty : public NiObjectNET
{
};

class NiAVObject : public NiObjectNET
{
public:
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty(NiProperty* property);
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool culled);
    virtual void GetObjectByName();

    uint8_t IsSwitchNode[0x8];
    NiTransform m_kLocal;
    // Q14: component-wise translation setter.
    void SetTranslate(const NiPoint3& v)
    {
        m_kLocal.m_Translate.x = v.x;
        m_kLocal.m_Translate.y = v.y;
        m_kLocal.m_Translate.z = v.z;
    }
    uint8_t IsNiGeometry[0x90];
    uint8_t ProcessClone[0x8];
    uint64_t m_uFlags;
    uint8_t StreamCanSkip[0x10];
};

class NiNode : public NiAVObject
{
};


class NiTexture : public NiObject
{
};

class BSShaderProperty : public NiProperty
{
};

class BSSkyShaderProperty : public BSShaderProperty
{
public:
    uint8_t IsSwitchNode[0x48];
    NiColorA kBlendColor;
    NiPointer<NiTexture> spBaseTexture;
};

class BSGeometry : public NiAVObject
{
public:
    uint8_t GetBlockAllocationSize[0x18];
    NiPointer<BSSkyShaderProperty> spShaderProperty;
};

class BSTriShape : public BSGeometry
{
};

class BSShaderManager
{
public:
    static void GetTexture(const char* name, bool demand, NiPointer<NiTexture>& texture, bool arg4, bool arg5, bool arg6);
};

struct BSStringT
{
    const char* pString;
    const char* QString() const { return pString ? pString : ""; }
    uint8_t unknown008[0x8];
};

class TESClimate
{
public:
    uint8_t unknown000[0x80];
    uint8_t ucSunriseBegin;
    uint8_t ucSunriseEnd;
    uint8_t ucSunsetBegin;
    uint8_t ucSunsetEnd;
};

class Stars
{
public:
    uint8_t unknown000[0x18];
    float fBlend;
};

class Sky
{
public:
    virtual ~Sky();

    float GetSunriseBegin()
    {
        if ((uiFlags & 0x200) && pCurrentClimate)
        {
            Sky_GetSunriseBegin_fcache = pCurrentClimate->ucSunriseBegin * 0.16666667f;
            uiFlags &= ~0x200u;
        }
        return Sky_GetSunriseBegin_fcache;
    }
    float GetSunriseEnd()
    {
        if ((uiFlags & 0x400) && pCurrentClimate)
        {
            Sky_GetSunriseEnd_fcache = pCurrentClimate->ucSunriseEnd * 0.16666667f;
            uiFlags &= ~0x400u;
        }
        return Sky_GetSunriseEnd_fcache;
    }
    float GetSunsetBegin()
    {
        if ((uiFlags & 0x800) && pCurrentClimate)
        {
            Sky_GetSunsetBegin_fcache = pCurrentClimate->ucSunsetBegin * 0.16666667f;
            uiFlags &= ~0x800u;
        }
        return Sky_GetSunsetBegin_fcache;
    }
    float GetSunsetEnd()
    {
        if ((uiFlags & 0x1000) && pCurrentClimate)
        {
            Sky_GetSunsetEnd_fcache = pCurrentClimate->ucSunsetEnd * 0.16666667f;
            uiFlags &= ~0x1000u;
        }
        return Sky_GetSunsetEnd_fcache;
    }

    uint8_t unknown008[0x38];
    TESClimate* pCurrentClimate;
    uint8_t IsTriStrips[0x30];
    Stars* pStars;
    uint8_t IsNiTriShape[0x28];
    NiColor SkyColor[19];
    uint8_t unknown18c[0x1cc];
    float fCurrentGameHour;
    uint8_t unknown35c[0x10];
    int eMode;
    uint8_t unknown370[0x24];
    unsigned int uiFlags;
};

class AutoMemContext
{
public:
    AutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }
    ~AutoMemContext()
    {
        etMemContextS = uiOldContext;
    }

private:
    uint32_t uiOldContext;
};

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual NiNode* GetRoot();
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<NiNode> spRoot;
};

class Moon : public SkyObject
{
public:
    enum UpdateStatus
    {
        US_NONE = 0,
        US_WHEN_HIDDEN = 1,
        US_NOW = 2
    };

    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<NiBillboardNode> spMoonBaseNode;
    NiPointer<NiNode> spMoonNode;
    NiPointer<NiNode> spShadowNode;
    NiPointer<BSTriShape> spMoonMesh;
    NiPointer<BSTriShape> spShadowMesh;
    BSStringT strTextures[8];
    float fAngleFadeStart;
    float fAngleFadeEnd;
    float fAngleShadowEarlyFade;
    float fSpeed;
    float fZOffset;
    unsigned int iSize;
    UpdateStatus eUpdateMoonTexture;
};

// Q14: clamp the moon's fade fraction to the visible range.
static inline float Fade(float x)
{
    if (x > 0.0f)
    {
        if (x >= 1.0f)
            return 1.0f;
    }
    else
        x = 0.0f;
    return x;
}

static inline float FadeRatio(float hour, float start, float end)
{
    return Fade((hour - start) / (end - start));
}

// src: PC_PDB_2019 0x140647ce0
void Moon::Update(Sky* apSky, float afSecondsPassed)
{
    AutoMemContext memContext(0x5a);
    SkyObject::Update(apSky, afSecondsPassed);

    if ((unsigned int)(apSky->eMode - 2) > 1)
        return;

    if (((uint8_t)(spRoot->m_uFlags >> 5) & 1) == 0)
    {
        spRoot->SetAppCulled(true);
        return;
    }

    float fHour = apSky->fCurrentGameHour;
    float fSunriseMid = (apSky->GetSunriseEnd() + apSky->GetSunriseBegin()) * 0.5f;
    float fSunsetMid = (apSky->GetSunsetEnd() + apSky->GetSunsetBegin()) * 0.5f;
    float fAngle = 0.0f;
    NiMatrix3 newSunRot;
    // Q14: the rotation copy is written as three aligned row moves so the rows stay in the frame
    __m128 kRow0 = _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[0].m_pt);
    __m128 kRow1 = _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[1].m_pt);
    _mm_store_ps(newSunRot.m_pEntry[0].m_pt, kRow0);
    __m128 kRow2 = _mm_load_ps(NiMatrix3_IDENTITY.m_pEntry[2].m_pt);
    _mm_store_ps(newSunRot.m_pEntry[1].m_pt, kRow1);
    _mm_store_ps(newSunRot.m_pEntry[2].m_pt, kRow2);
    float fGlare = Sun_fSunAlphaTransTime.Float() * 0.5f;
    float fSunX = Sun_fSunXExtreme.Float();
    float fSunrise = fSunriseMid - fGlare;
    float fSunset = fSunsetMid + fGlare;

    if (fSunrise < fHour && fHour < fSunset)
        fAngle = (1.0f - (fHour - fSunrise) / (fSunset - fSunrise) * 2.0f) * fSunX;
    else if (fHour >= fSunset)
        fAngle = ((fHour - fSunset) / (24.0f - (fSunset - fSunrise)) * 2.0f - 1.0f) * fSunX;
    else if (fHour <= fSunrise)
        fAngle = ((24.0f - fSunset + fHour) / (24.0f - (fSunset - fSunrise)) * 2.0f - 1.0f) * fSunX;

    NiPoint3 kDir(fAngle, Sun_fSunYExtreme.Float(), fabsf(fSunX) - fabsf(fAngle));
    kDir.Unitize();
    spRoot->SetTranslate(kDir * fSunX);

    // L0468, L0563: the two paths share the clamp, but only sunset uses the ratio helper.
    float fMoonAlpha;
    if (fHour >= fSunset + fGlare * fAngleFadeStart)
    {
        fMoonAlpha = FadeRatio(fHour, fSunset + fGlare * fAngleFadeStart,
            fSunset + fGlare * fAngleFadeEnd);
        goto fadeDone;
    }
    if (fHour <= fSunrise - fGlare * fAngleFadeStart)
    {
        fMoonAlpha = Fade((fHour - (fSunrise - fGlare * fAngleFadeStart)) /
            ((fSunrise - fGlare * fAngleFadeEnd) - (fSunrise - fGlare * fAngleFadeStart)));
        goto fadeDone;
    }
    fMoonAlpha = 0.0f;

fadeDone:
    float fShadowAlpha = fMoonAlpha;
    if (fMoonAlpha >= apSky->pStars->fBlend)
        fShadowAlpha = apSky->pStars->fBlend;

    bool bUpdateMoonTexture = eUpdateMoonTexture == US_NOW;
    bUpdateMoonTexture |= eUpdateMoonTexture == US_WHEN_HIDDEN && !(fMoonAlpha > 0.0f) && !(fShadowAlpha > 0.0f);
    if (bUpdateMoonTexture)
    {
        BSSkyShaderProperty* pShaderProperty = spMoonMesh->spShaderProperty;
        NiPointer<NiTexture> spTex;
        const char* pTextureName = strTextures[Moon_eCurrentPhase].pString ? strTextures[Moon_eCurrentPhase].pString : "";
        BSShaderManager::GetTexture(pTextureName, true, spTex, false, true, false);
        NiTexture* tex = spTex;
        if (tex)
            pShaderProperty->spBaseTexture = spTex;
        BSTriShape* mesh = spMoonMesh;
        if (tex) mesh->m_uFlags |= 0x20;
        else mesh->m_uFlags &= ~0x20ULL;
        eUpdateMoonTexture = US_NONE;
    }

    if (!(((fMoonAlpha > 0.0f) || (fShadowAlpha > 0.0f)) &&
          !(NiColor_BLACK.r == apSky->SkyColor[16].r &&
            NiColor_BLACK.g == apSky->SkyColor[16].g &&
            NiColor_BLACK.b == apSky->SkyColor[16].b)))
    {
        spRoot->SetAppCulled(true);
    }
    else
    {
        spRoot->SetAppCulled(false);

        if (fMoonAlpha > 0.0f && ((uint8_t)(spMoonMesh->m_uFlags >> 5) & 1) != 0)
        {
            spMoonNode->SetAppCulled(false);
            if (spMoonMesh->spShaderProperty &&
                spMoonMesh->spShaderProperty->GetRTTI() == &BSSkyShaderProperty_ms_RTTI)
            {
                BSSkyShaderProperty* pShaderProperty = spMoonMesh->spShaderProperty;
                if (pShaderProperty)
                {
                    pShaderProperty->kBlendColor = NiColorA(apSky->SkyColor[16].r, apSky->SkyColor[16].g, apSky->SkyColor[16].b, fMoonAlpha);
                }
            }
        }
        else
        {
            spMoonNode->SetAppCulled(true);
        }

        if (fShadowAlpha > 0.0f && ((uint8_t)(spShadowMesh->m_uFlags >> 5) & 1) != 0)
        {
            spShadowNode->SetAppCulled(false);
            if (spShadowMesh->spShaderProperty &&
                spShadowMesh->spShaderProperty->GetRTTI() == &BSSkyShaderProperty_ms_RTTI)
            {
                BSSkyShaderProperty* pShaderProperty = spShadowMesh->spShaderProperty;
                if (pShaderProperty)
                {
                    pShaderProperty->kBlendColor = NiColorA(apSky->SkyColor[0].r, apSky->SkyColor[0].g, apSky->SkyColor[0].b, fShadowAlpha);
                }
            }
        }
        else
        {
            spShadowNode->SetAppCulled(true);
        }
    }
}
}   // namespace ns_Moon_Update
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
