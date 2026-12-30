// Functions of shared/sky/Atmosphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "shared/NiFrustum.h"
#include "NiObjectNET.h"
#include "NiAVObject.h"
#include "types/BSTriShape.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "types/NiProperty.h"
#include "types/SceneGraph.h"

// @f4 0x140644bd0  shared/sky/Atmosphere.cpp:139
namespace ns_Atmosphere_Update {
// 0x140644bd0 Atmosphere::Update
// src: PC_PDB_2019 0x140644bd0 (Atmosphere, Sky, BSFogProperty, NiCamera layouts; BSGraphics::State / FogStateType
//      layout; FogStateType::FogStateType 0x140645410 and State::SetFogState 0x1406457a0 bodies as listed)
// src: ext/skyrim_decomp_2026-11-28/reconstruction/skyrim_shared/sky/Atmosphere_40b950.cpp:15 (statement order)
// src: fnv_decomp src/fallout_shared/sky/atmosphere.cpp:283 (Atmosphere::Update twin)




class NiColorA
{
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

class NiPoint4
{
public:
    NiPoint4() {}
    const NiPoint4& operator=(const NiPoint4& kPt)
    {
        x = kPt.x;
        y = kPt.y;
        z = kPt.z;
        w = kPt.w;
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};




class NiFogProperty : public NiProperty
{
public:
    uint16_t m_uFlags;
    float m_fDepth;
    NiColor m_kNearColor;
    NiColor m_kFarColor;
};

class BSFogProperty : public NiFogProperty
{
public:
    void SetDistance(float afStart, float afEnd)
    {
        fStartDistance = afStart;
        fEndDistance = afEnd;
    }

    void SetWaterDistance(float afStart, float afEnd)
    {
        fStartWaterDistance = afStart;
        fEndWaterDistance = afEnd;
    }

    float fStartDistance;
    float fEndDistance;
    float fStartWaterDistance;
    float fEndWaterDistance;
    float kPlane[4];
    float fFalloff;
    float fHeight;
    NiColor kWaterColor;
    float fPower;
    float fClamp;
};



class BSShaderManager
{
public:
    static BSFogProperty* GetFogProperty(int iIndex);
    static void SetFogProperty(int iIndex, BSFogProperty* pkFogProperty);
};

namespace BSGraphics
{
    struct FogStateType
    {
        FogStateType() : Power(0.0f), Clamp(0.0f), HighDensityScale(0.0f), fpadding(0.0f) {}

        NiPoint4 RangeData;
        NiColor NearLowColor;
        float Power;
        NiColor NearHighColor;
        float Clamp;
        NiColor FarLowColor;
        float HighDensityScale;
        NiColor FarHighColor;
        float fpadding;
        NiPoint4 HighLowRangeData;
    };

    class State
    {
    public:
        void SetFogState(const FogStateType& kState) { FogState = kState; }

        unsigned int iCurrentFrame;
        float fOffsetX;
        float fOffsetY;
        unsigned int iCurrentFrameOffset;
        unsigned int iPreviousFrameOffset;
        FogStateType FogState;
    };
}


class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME = 2,
        SM_FULL = 3
    };

    virtual ~Sky();
    unsigned char pad_0008[0xA0];
    NiColor SkyColor[19];
    unsigned char pad_018C[0x178];
    NiColor WaterFogColor;
    NiColor SunSpecularColor;
    float fWindSpeed;
    float fWindAngle;
    float fWindTurbulence;
    float fFogDistances[8];
    float fFogHeight;
    float fFogPower;
    float fFogClamp;
    float fFogHighDensityScale;
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
};

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<NiNode> spRoot;
};

class Atmosphere : public SkyObject
{
public:
    virtual void Update(Sky* apSky, float afSecondsPassed);

    NiPointer<BSTriShape> spAtmosphere;
    NiPointer<BSFogProperty> spFog;
    NiPointer<NiNode> spSkyQuadNode;
    NiPointer<BSTriShape> spSkyQuad;
    bool bUpdateFogDistance;
};

extern NiColorA BSSkyShader_pSkyColor[3];   // BSSkyShader::pSkyColor

extern bool Atmosphere_bOverrideFogDistance;                  // Atmosphere::bOverrideFogDistance
extern BSGraphics::State BSGraphics_gState;     // BSGraphics::gState
extern SceneGraph* Main_spWorldRoot;           // Main::spWorldRoot
extern int Main_iSceneIsComplex;                   // Main::iSceneIsComplex

void Atmosphere::Update(Sky* apSky, float afSecondsPassed)
{
    if (!apSky)
    {
        return;
    }

    if (BSShaderManager::GetFogProperty(0) != spFog)
    {
        BSShaderManager::SetFogProperty(0, spFog);
    }

    SkyObject::Update(apSky, afSecondsPassed);

    if (apSky->eMode == Sky::SM_SKYDOME || apSky->eMode == Sky::SM_FULL)
    {
        if (!spAtmosphere)
        {
            return;
        }

        BSSkyShader_pSkyColor[0] = NiColorA(apSky->SkyColor[8].r, apSky->SkyColor[8].g, apSky->SkyColor[8].b, 1.0f);
        BSSkyShader_pSkyColor[1] = NiColorA(apSky->SkyColor[7].r, apSky->SkyColor[7].g, apSky->SkyColor[7].b, 1.0f);
        BSSkyShader_pSkyColor[2] = NiColorA(apSky->SkyColor[0].r, apSky->SkyColor[0].g, apSky->SkyColor[0].b, 1.0f);
    }

    if (spFog)
    {
        if (apSky->fFogDistances[1] > apSky->fFogDistances[0])
        {
            spFog->m_uFlags |= 1;
        }
        else
        {
            spFog->m_uFlags &= 0xFFFE;
        }

        if (bUpdateFogDistance)
        {
            spFog->SetDistance(apSky->fFogDistances[0], apSky->fFogDistances[1]);
            spFog->fPower = apSky->fFogPower;
            spFog->fClamp = apSky->fFogClamp;
        }

        spFog->m_kNearColor = apSky->SkyColor[1];
        spFog->m_kFarColor = apSky->SkyColor[12];
        spFog->fHeight = apSky->fFogHeight;
        spFog->SetWaterDistance(apSky->fFogDistances[2], apSky->fFogDistances[3]);
        spFog->kWaterColor = apSky->WaterFogColor;

        BSGraphics::FogStateType kFogState;
        if (Atmosphere_bOverrideFogDistance)
        {
            kFogState.RangeData.Set(spFog->fStartDistance, spFog->fEndDistance, apSky->fFogDistances[4], apSky->fFogDistances[5]);
            kFogState.HighLowRangeData.Set(apSky->fFogDistances[4], apSky->fFogDistances[5], apSky->fFogDistances[4], apSky->fFogDistances[7]);
        }
        else
        {
            kFogState.RangeData.Set(apSky->fFogDistances[0], apSky->fFogDistances[1], apSky->fFogDistances[4], apSky->fFogDistances[5]);
            kFogState.HighLowRangeData.Set(apSky->fFogDistances[4], apSky->fFogDistances[5], apSky->fFogDistances[6], apSky->fFogDistances[7]);
        }

        kFogState.NearLowColor = apSky->SkyColor[1];
        kFogState.Power = apSky->fFogPower;
        kFogState.NearHighColor = apSky->SkyColor[17];
        kFogState.Clamp = apSky->fFogClamp;
        kFogState.FarLowColor = apSky->SkyColor[12];
        kFogState.HighDensityScale = apSky->fFogHighDensityScale;
        kFogState.FarHighColor = apSky->SkyColor[18];
        BSGraphics_gState.SetFogState(kFogState);
    }

    if (bUpdateFogDistance)
    {
        float fFar = Main_spWorldRoot->GetFarDistance();
        NiCamera* pCamera = Main_spWorldRoot->spCamera;
        if (pCamera && Main_iSceneIsComplex == 0)
        {
            NiFrustum kfrustum = pCamera->m_kViewFrustum;
            if (fFar != kfrustum.m_fFar)
            {
                kfrustum.m_fFar = fFar;
                pCamera->m_fMaxFarNearRatio = fFar / kfrustum.m_fNear;
                pCamera->SetViewFrustum(kfrustum);
            }
        }
    }
}
}   // namespace ns_Atmosphere_Update
