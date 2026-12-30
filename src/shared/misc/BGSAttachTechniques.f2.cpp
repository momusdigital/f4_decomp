// Functions of shared/misc/BGSAttachTechniques in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSLight.h"

// @f4 0x140171b80  shared/misc/BGSAttachTechniques.cpp:387
// <lambda_588fdbb5bb064797202acd47243c5d9e>::operator()
// src: PC_PDB_2019 0x140171b80
class NiRTTI
{
public:
    const char* pcName;
    const NiRTTI* pBaseRTTI;
};

extern NiRTTI NiPointLight_ms_RTTI; // RTTI the light must derive from

namespace BSVisit { enum BSVisitControl { kContinue = 0, kStop = 1 }; }

class NiLight
{
public:
    virtual void Fn00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    char pad08[0x170];
    float fValue; // +0x178
};

class NiAVObject
{
public:
    virtual void Fn00();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual void Fn03(); virtual void Fn04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual NiLight* IsLight(); // slot 20
};

class ShadowSceneNode
{
public:
    BSLight* GetLight(NiLight* apLight);
    BSLight* AddLight(NiLight* apLight, bool abFlag);
};

struct Lambda
{
    ShadowSceneNode*& rpNode;
    BSVisit::BSVisitControl operator()(NiAVObject* apObject) const;
};

BSVisit::BSVisitControl Lambda::operator()(NiAVObject* apObject) const
{
    if (apObject)
    {
        NiLight* light = apObject->IsLight();
        if (light && !rpNode->GetLight(light))
        {
            for (const NiRTTI* rtti = light->GetRTTI(); rtti; rtti = rtti->pBaseRTTI)
            {
                if (rtti == &NiPointLight_ms_RTTI)
                {
                    if (light->fValue == 0.0f)
                        light->fValue = 2.0f;
                    break;
                }
            }
            rpNode->AddLight(light, true);
        }
    }
    return BSVisit::kContinue;
}
