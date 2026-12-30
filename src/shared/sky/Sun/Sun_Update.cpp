#define NDEBUG
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "Setting.h"
#include <DirectXMath.h>
#include <math.h>
#include "shared/NiColor.h"
#include "types/BGSLightingTemplate.h"

// Kit NiMatrix3.h declares MakeZRotation / MakeYRotation / operator* out of line;
// the game inlines these DirectXMath bodies here (Win8 SDK <DirectXMath.h>).
__forceinline void NiMatrix3::MakeZRotation(float fAngle) {
    DirectX::XMMATRIX m = DirectX::XMMatrixRotationZ(-fAngle);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[0].m_pt), m.r[0]);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[1].m_pt), m.r[1]);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[2].m_pt), m.r[2]);
}

__forceinline void NiMatrix3::MakeYRotation(float fAngle) {
    DirectX::XMMATRIX m = DirectX::XMMatrixRotationY(-fAngle);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[0].m_pt), m.r[0]);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[1].m_pt), m.r[1]);
    DirectX::XMStoreFloat4A(reinterpret_cast<DirectX::XMFLOAT4A *>(m_pEntry[2].m_pt), m.r[2]);
}

__forceinline NiMatrix3 NiMatrix3::operator*(const NiMatrix3 &mat) const {
    using namespace DirectX;
    NiMatrix3 kResult;
    XMVECTOR l0 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(m_pEntry[0].m_pt));
    XMVECTOR l1 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(m_pEntry[1].m_pt));
    XMVECTOR l2 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(m_pEntry[2].m_pt));

    XMVECTOR r0 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(mat.m_pEntry[0].m_pt));
    XMVECTOR r1 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(mat.m_pEntry[1].m_pt));
    XMVECTOR r2 = XMLoadFloat4A(reinterpret_cast<const XMFLOAT4A *>(mat.m_pEntry[2].m_pt));

    // Q14: Stage row 0 products through XMMATRIX t0 so row 0 issues movaps xmm0, xmm1
    // before movaps xmm5, xmm1 (matches the row-0 tie in 0x140d1a280 / 0x140fd1030 / 0x141c41380).
    XMMATRIX t0;
    t0.r[0] = XMVectorMultiply(XMVectorSplatX(r0), l0);
    t0.r[1] = XMVectorMultiply(XMVectorSplatY(r0), l1);
    t0.r[2] = XMVectorMultiply(XMVectorSplatZ(r0), l2);
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A *>(kResult.m_pEntry[0].m_pt), XMVectorAdd(XMVectorAdd(t0.r[1], t0.r[0]), t0.r[2]));

    XMVECTOR x = XMVectorMultiply(XMVectorSplatX(r1), l0);
    XMVECTOR y = XMVectorMultiply(XMVectorSplatY(r1), l1);
    XMVECTOR z = XMVectorMultiply(XMVectorSplatZ(r1), l2);
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A *>(kResult.m_pEntry[1].m_pt), XMVectorAdd(XMVectorAdd(y, x), z));

    x = XMVectorMultiply(XMVectorSplatX(r2), l0);
    y = XMVectorMultiply(XMVectorSplatY(r2), l1);
    z = XMVectorMultiply(XMVectorSplatZ(r2), l2);
    XMStoreFloat4A(reinterpret_cast<XMFLOAT4A *>(kResult.m_pEntry[2].m_pt), XMVectorAdd(XMVectorAdd(y, x), z));

    return kResult;
}

// Our helper name matching NiMatrix3::SetCol.
static __forceinline void SetMatrixCol(NiMatrix3 &kMat, unsigned int uiCol, const NiPoint3 &kPt) {
    kMat.m_pEntry[uiCol].Set(kPt.x, kPt.y, kPt.z, 0.0f);
}

// Our RAII guard name for the thread memory context (etMemContextS).
struct ScopedMemoryContext {
    uint32_t uiPrev;
    explicit ScopedMemoryContext(uint32_t uiCtx) : uiPrev(etMemContextS) { etMemContextS = uiCtx; }
    ~ScopedMemoryContext() { etMemContextS = uiPrev; }
};

class NiRTTI;


class NiColorA {
public:
    NiColorA() {}
    NiColorA(float ar, float ag, float ab, float aa) : r(ar), g(ag), b(ab), a(aa) {}
    float r;
    float g;
    float b;
    float a;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const; // +0x10
};

class NiProperty : public NiObject {};

class BSShaderProperty : public NiProperty {
public:
    uint8_t pad_0010[0x60];
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
    NiColorA VertexColor; // +0x70
};

class NiAVObject : public NiObject {
public:
    virtual void vfunc_03();
    virtual void vfunc_04();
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
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(bool abCulled); // +0x168 (slot 45)

    uint8_t pad_0010[0x20];
    NiTransform m_kLocal; // +0x30
    uint8_t pad_0070[0x98];
    uint64_t m_uFlags; // +0x108
    uint8_t pad_0110[0x10];

    // Bit 5 is NiAVObject::DISPLAY_OBJECT_MASK (PC_PDB_2019).
    bool GetDisplayObject() const { return ((m_uFlags >> 5) & 1) != 0; }
};

class NiNode : public NiAVObject {};
class NiBillboardNode : public NiNode {};

class BSGeometry : public NiAVObject {
public:
    uint8_t pad_0120[0x10];
    NiPointer<NiProperty> spProperties[2]; // +0x130, [1] at +0x138
};

class BSTriShape : public BSGeometry {};

class NiLight : public NiAVObject {
public:
    NiColor m_kAmb;  // +0x120
    NiColor m_kDiff; // +0x12c
    NiColor m_kSpec; // +0x138
    float m_fDimmer; // +0x144
    uint8_t pad_0148[0x28];
};

class NiDirectionalLight : public NiLight {
public:
    NiPoint3 m_kWorldDir; // +0x170
    NiColor kEffectColor; // +0x17c
};

class BSShaderAccumulator : public NiObject {};

class TESObjectCELL {
public:
    unsigned int GetDataDirectionalXY();
    unsigned int GetDataDirectionalZ();
};

extern unsigned int BGSLightingTemplate_GetDataDirectionalXY(BGSLightingTemplate *self); // BGSLightingTemplate::GetDataDirectionalXY

class TESWeather {
public:
    uint8_t pad_0000[0xa6c];
    unsigned char ucWeatherData[20]; // +0xa6c; [4] at +0xa70
};

class TES {
public:
    // Inline accessor matches the unthreaded two-level null test on tes / pInteriorCell (L0409).
    TESObjectCELL *GetInteriorCell() const { return pInteriorCell; }

    uint8_t pad_0000[0x20];
    NiNode *pObjRoot;             // +0x20
    uint8_t pad_0028[0x30];
    TESObjectCELL *pInteriorCell; // +0x58
};
extern TES *tes;

class Sky {
public:
    // Enumerator names SM_* are ours (PC_PDB_2019 names the enum Sky::SKY_MODE).
    enum SKY_MODE : unsigned int {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    uint8_t pad_0000[0x28];
    BGSLightingTemplate *pExtLightingOverride; // +0x28
    uint8_t pad_0030[0x18];
    TESWeather *pCurrentWeather;               // +0x48
    TESWeather *pLastWeather;                  // +0x50
    uint8_t pad_0058[0x50];
    NiColor SkyColor[19];                      // +0xa8
    uint8_t pad_018c[0x184];
    NiColor SunSpecularColor;                  // +0x310
    uint8_t pad_031c[0x3c];
    float fCurrentGameHour;                    // +0x358
    float fLastWeatherUpdate;                  // +0x35c
    float fCurrentWeatherPct;                  // +0x360
    uint8_t pad_0364[0x08];
    SKY_MODE eMode;                            // +0x36c

    float GetSunriseBegin();
    float GetSunriseEnd();
    float GetSunsetBegin();
    float GetSunsetEnd();
};

class SkyObject {
public:
    virtual ~SkyObject();
    virtual void Update(Sky *apSky, float afSecondsPassed);

    NiPointer<NiNode> spRoot; // +0x08
};

class Sun : public SkyObject {
protected:
    float GetSunOcclusionPercent();
public:
    virtual void Update(Sky *apSky, float afSecondsPassed);

    // Our helper name for the shared interior/non-full directional light rotation block.
    void UpdateInteriorLightDir(Sky *apSky);

    NiPointer<NiBillboardNode> spSunBaseNode;       // +0x10
    NiPointer<NiBillboardNode> spSunGlareNode;      // +0x18
    NiPointer<BSTriShape> spSunBase;                // +0x20
    NiPointer<BSTriShape> spSunQuery;               // +0x28
    NiPointer<BSTriShape> spSunGlare;               // +0x30
    NiPointer<NiDirectionalLight> spLight;          // +0x38
    NiPointer<NiDirectionalLight> spCloudLight;     // +0x40
    float fGlareScale;                              // +0x48
    bool bDoOcclusionTests;                         // +0x4c
    NiPointer<BSShaderAccumulator> spSunAccumulator;// +0x50
};

extern const NiMatrix3 NiMatrix3_IDENTITY;                     // NiMatrix3::IDENTITY
extern float DEG_TO_RAD_Sun;                               // deg-to-rad global
extern SettingT<GameSettingCollection> Sun_fSunMinimumGlareScale;     // Sun::fSunMinimumGlareScale
extern SettingT<GameSettingCollection> Sun_fSunReduceGlareSpeed;     // Sun::fSunReduceGlareSpeed
extern SettingT<GameSettingCollection> Sun_fSunAlphaTransTime;     // Sun::fSunAlphaTransTime
extern SettingT<GameSettingCollection> Sun_fSunXExtreme;     // Sun::fSunXExtreme
extern SettingT<GameSettingCollection> Sun_fSunYExtreme;     // Sun::fSunYExtreme
extern SettingT<GameSettingCollection> Sun_fSunShadowMinAngle;     // Sun::fSunShadowMinAngle
extern SettingT<GameSettingCollection> Sun_fSunShadowScale;     // Sun::fSunShadowScale
extern NiPoint3 BSImagespaceShaderLensFlare_SunPos;
extern NiColorA BSImagespaceShaderLensFlare_SunColor;
extern const NiRTTI BSSkyShaderProperty_ms_RTTI;                        // BSSkyShaderProperty::ms_RTTI

__forceinline void Sun::UpdateInteriorLightDir(Sky *apSky) {
    NiMatrix3 newSunRot = NiMatrix3_IDENTITY;
    TESObjectCELL *pCell = tes ? tes->GetInteriorCell() : 0;
    if (pCell) {
        NiMatrix3 matY;
        newSunRot.MakeZRotation(static_cast<float>(pCell->GetDataDirectionalXY()) * DEG_TO_RAD_Sun);
        matY.MakeYRotation(static_cast<float>(pCell->GetDataDirectionalZ()) * DEG_TO_RAD_Sun);
        newSunRot = newSunRot * matY;
    } else if (apSky->pExtLightingOverride) {
        NiMatrix3 matY;
        newSunRot.MakeZRotation(static_cast<float>(BGSLightingTemplate_GetDataDirectionalXY(apSky->pExtLightingOverride)) * DEG_TO_RAD_Sun);
        matY.MakeYRotation(static_cast<float>(apSky->pExtLightingOverride->GetDataDirectionalZ()) * DEG_TO_RAD_Sun);
        newSunRot = newSunRot * matY;
    } else {
        NiMatrix3 matY;
        newSunRot.MakeZRotation(45.0f * DEG_TO_RAD_Sun);
        matY.MakeYRotation(45.0f * DEG_TO_RAD_Sun);
        newSunRot = newSunRot * matY;
    }
    spLight->m_kLocal.m_Rotate = newSunRot;
}

// src: PC_PDB_2019 0x14065a8d0
void Sun::Update(Sky *apSky, float afSecondsPassed) {
    ScopedMemoryContext memCtx(0x5a);
    float fCurrentGameHour = apSky->fCurrentGameHour;
    SkyObject::Update(apSky, afSecondsPassed);

    if (apSky->eMode == Sky::SM_NONE) {
        UpdateInteriorLightDir(apSky);
        BSImagespaceShaderLensFlare_SunColor.a = 0.0f;
    } else if (apSky->eMode == Sky::SM_INTERIOR || apSky->eMode == Sky::SM_SKYDOME_ONLY) {
        UpdateInteriorLightDir(apSky);
        spSunGlareNode->SetAppCulled(true);
        spSunBaseNode->SetAppCulled(true);
        BSImagespaceShaderLensFlare_SunColor.a = 0.0f;
    } else if (apSky->eMode == Sky::SM_FULL) {
        spRoot->SetAppCulled(!spRoot->GetDisplayObject());

        float fSunriseMid = (apSky->GetSunriseEnd() + apSky->GetSunriseBegin()) * 0.5f;
        float fSunsetMid = (apSky->GetSunsetEnd() + apSky->GetSunsetBegin()) * 0.5f;
        float fHalfTrans = Sun_fSunAlphaTransTime.Float() * 0.5f;
        float fStartRise = fSunriseMid - fHalfTrans;
        float fEndRise = fSunriseMid + fHalfTrans;
        float fStartSet = fSunsetMid - fHalfTrans;
        float fEndSet = fSunsetMid + fHalfTrans;

        float fAlpha = 1.0f;
        if (fStartRise > fCurrentGameHour || fCurrentGameHour > fEndSet) {
            fAlpha = 0.0f;
        } else if (fStartRise < fCurrentGameHour && fCurrentGameHour < fEndRise) {
            fAlpha = (fCurrentGameHour - fStartRise) / (fEndRise - fStartRise);
        } else if (fStartSet < fCurrentGameHour && fCurrentGameHour < fEndSet) {
            fAlpha = 1.0f - (fCurrentGameHour - fStartSet) / (fEndSet - fStartSet);
        }

        TESWeather *pCurWeather = apSky->pCurrentWeather;
        TESWeather *pLastWeather = apSky->pLastWeather;
        float fWeatherPct = apSky->fCurrentWeatherPct;
        float fCurGlare = pCurWeather
            ? (static_cast<float>(pCurWeather->ucWeatherData[4]) / 255.0f) * (fWeatherPct * fAlpha)
            : fAlpha;
        float fLastGlare = pLastWeather
            ? ((1.0f - fWeatherPct) * fAlpha) * (static_cast<float>(pLastWeather->ucWeatherData[4]) / 255.0f)
            : 0.0f;
        float fGlareAlpha = fLastGlare + fCurGlare;

        if (spSunBase->spProperties[1] && spSunBase->spProperties[1]->GetRTTI() == &BSSkyShaderProperty_ms_RTTI) {
            BSSkyShaderProperty *pProp = static_cast<BSSkyShaderProperty *>(static_cast<NiProperty *>(spSunBase->spProperties[1]));
            if (pProp) {
                pProp->VertexColor = NiColorA(apSky->SkyColor[5].r, apSky->SkyColor[5].g, apSky->SkyColor[5].b, fAlpha);
            }
        }
        if (spSunGlare->spProperties[1] && spSunGlare->spProperties[1]->GetRTTI() == &BSSkyShaderProperty_ms_RTTI) {
            BSSkyShaderProperty *pProp = static_cast<BSSkyShaderProperty *>(static_cast<NiProperty *>(spSunGlare->spProperties[1]));
            if (pProp) {
                pProp->VertexColor = NiColorA(apSky->SkyColor[15].r, apSky->SkyColor[15].g, apSky->SkyColor[15].b, fGlareAlpha);
            }
        }

        BSImagespaceShaderLensFlare_SunColor = NiColorA(apSky->SkyColor[5].r, apSky->SkyColor[5].g, apSky->SkyColor[5].b, fAlpha);

        NiMatrix3 newSunRot = NiMatrix3_IDENTITY;
        float fSunXExtremeVal = Sun_fSunXExtreme.Float();
        float fSunX = 0.0f;
        if (fStartRise < fCurrentGameHour && fCurrentGameHour < fEndSet) {
            fSunX = (1.0f - ((fCurrentGameHour - fStartRise) / (fEndSet - fStartRise)) * 2.0f) * fSunXExtremeVal;
        } else if (fCurrentGameHour >= fEndSet) {
            fSunX = (((fCurrentGameHour - fEndSet) / (24.0f - (fEndSet - fStartRise))) * 2.0f - 1.0f) * fSunXExtremeVal;
        } else if (fCurrentGameHour <= fStartRise) {
            fSunX = ((((24.0f - fEndSet) + fCurrentGameHour) / (24.0f - (fEndSet - fStartRise))) * 2.0f - 1.0f) * fSunXExtremeVal;
        }

        float fSunY = Sun_fSunYExtreme.Float();
        float fSunMinAngle = Sun_fSunShadowMinAngle.Float() * DEG_TO_RAD_Sun;
        float fSunZ = fabsf(fSunXExtremeVal) - fabsf(fSunX);

        NiPoint3 lightDir(fSunX, fSunY, fSunZ);
        lightDir.Unitize();
        lightDir.z += Sun_fSunShadowScale.Float() * DEG_TO_RAD_Sun;
        if (fSunMinAngle > lightDir.z) {
            lightDir.z = fSunMinAngle;
        }
        lightDir = -lightDir;

        spRoot->m_kLocal.m_Translate = NiPoint3(fSunX, fSunY, fSunZ);
        spSunGlareNode->m_kLocal.m_Translate = NiPoint3(fSunX, fSunY, fSunZ);
        BSImagespaceShaderLensFlare_SunPos = NiPoint3(fSunX, fSunY, fSunZ);

        lightDir.Unitize();
        SetMatrixCol(newSunRot, 0, lightDir);
        spLight->m_kLocal.m_Rotate = newSunRot;

        if (tes && tes->pObjRoot) {
            float fStep = Sun_fSunReduceGlareSpeed.Float() * afSecondsPassed;
            bool bOccluded = GetSunOcclusionPercent() >= 1.0f;
            float fTargetGlare = powf(1.0f - GetSunOcclusionPercent(), 2.0f);
            bDoOcclusionTests = false;
            float fMinGlare = Sun_fSunMinimumGlareScale.Float();
            if (!bOccluded && fTargetGlare >= fMinGlare) {
                if (fGlareScale + fStep < fTargetGlare && fGlareScale < fTargetGlare) {
                    fGlareScale = fGlareScale + fStep;
                } else {
                    fGlareScale = fTargetGlare;
                }
                spSunGlareNode->SetAppCulled(false);
                spSunGlareNode->m_kLocal.m_fScale = fabsf(fGlareScale);
            } else {
                if (fGlareScale - fStep < fMinGlare) {
                    spSunGlareNode->SetAppCulled(true);
                    fGlareScale = 0.0f;
                } else {
                    spSunGlareNode->SetAppCulled(false);
                    fGlareScale -= fStep;
                    spSunGlareNode->m_kLocal.m_fScale = fabsf(fGlareScale);
                }
            }
            if (!spSunGlareNode->GetDisplayObject()) {
                spSunGlareNode->SetAppCulled(true);
            }
        }
        if (spSunBaseNode) {
            spSunBaseNode->SetAppCulled(false);
        }
    }

    spLight->m_kAmb = apSky->SkyColor[3];
    spLight->m_kDiff = apSky->SkyColor[4];
    spLight->m_kSpec = apSky->SunSpecularColor;
    spLight->kEffectColor = apSky->SkyColor[9];
    spCloudLight->m_kLocal.m_Rotate = spLight->m_kLocal.m_Rotate;
    spCloudLight->m_kAmb = apSky->SkyColor[11];
    spCloudLight->m_kDiff = apSky->SkyColor[10];
    spCloudLight->m_kSpec = apSky->SunSpecularColor;
}
