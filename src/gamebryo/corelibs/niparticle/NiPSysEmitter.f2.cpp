// Functions of gamebryo/corelibs/niparticle/NiPSysEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <cmath>
#include <math.h>
#include "shared/NiColorA.h"
#include "types/NiParticleInfo.h"

// @f4 0x141c63020  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:255
namespace ns_NiPSysEmitter_IsEqual {
// NiPSysEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the speed, declination, planar angle, color, radius and life span values are the same.


bool NiColorA_operator_ne(const NiColorA* left, const NiColorA* right);
struct NiPSysEmitter
{
	char pad00[0x34];
	float m_fSpeed;  // +0x34
	float m_fSpeedVar;  // +0x38
	float m_fDeclination;  // +0x3C
	float m_fDeclinationVar;  // +0x40
	float m_fPlanarAngle;  // +0x44
	float m_fPlanarAngleVar;  // +0x48
	NiColorA field4C;  // +0x4C
	float m_fInitialRadius;  // +0x5C
	float m_fRadiusVar;  // +0x60
	float m_fLifeSpan;  // +0x64
	float m_fLifeSpanVar;  // +0x68
};

bool NiPSysModifier_IsEqual(NiPSysEmitter* self, NiPSysEmitter* other);

bool NiPSysEmitter_IsEqual(NiPSysEmitter* self, NiPSysEmitter* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && pkObject->m_fSpeed == self->m_fSpeed
		&& pkObject->m_fSpeedVar == self->m_fSpeedVar
		&& pkObject->m_fDeclination == self->m_fDeclination
		&& pkObject->m_fDeclinationVar == self->m_fDeclinationVar
		&& pkObject->m_fPlanarAngle == self->m_fPlanarAngle
		&& pkObject->m_fPlanarAngleVar == self->m_fPlanarAngleVar
		&& !NiColorA_operator_ne(&pkObject->field4C, &self->field4C)
		&& pkObject->m_fInitialRadius == self->m_fInitialRadius
		&& pkObject->m_fRadiusVar == self->m_fRadiusVar
		&& pkObject->m_fLifeSpan == self->m_fLifeSpan
		&& pkObject->m_fLifeSpanVar == self->m_fLifeSpanVar;
}
}   // namespace ns_NiPSysEmitter_IsEqual

// @f4 0x141c63110  gamebryo/corelibs/niparticle/NiPSysEmitter.cpp:80
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiPSysEmitter_EmitParticles {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace BSRandom
{
    float Float0To1();
    float Float(float fMin, float fMax);
    unsigned int UnsignedInt(unsigned int uiMax);
}

// the engine's 512-entry sine and cosine lookup tables and 2*pi
extern float s_fSinTableA[512];
extern float s_fCosTableA[512];
extern float NI_TWO_PI_NiPSysEmitter;
// global scale applied to every emitter's particle count
extern float NiParticles_fGlobalEmissionScaleS;
// the particle index AddParticle returns when the system is full
extern const unsigned short NiPSysData_INVALID_PARTICLE;

inline float NiFastSin(float fAngle)
{
    return s_fSinTableA[(int)(fAngle * (512.0f / NI_TWO_PI_NiPSysEmitter)) & 511];
}

inline float NiFastCos(float fAngle)
{
    return s_fCosTableA[(int)(fAngle * (512.0f / NI_TWO_PI_NiPSysEmitter)) & 511];
}

class NiObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Slot3();
    virtual void Slot4();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
};


class NiParticlesData : public NiObject
{
public:
    unsigned char pad_0010[0x28];
    NiPoint3* m_pkVertex;
    NiColorA* m_pkColor;
    float* m_pfRadii;
    float* m_pfSizes;
    unsigned char pad_0058[0x18];
    unsigned char* m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    unsigned char pad_007c[0x14];
};

class NiPSysData : public NiParticlesData
{
public:
    virtual unsigned short AddParticle();

    NiParticleInfo* m_pkParticleInfo;
};


class NiParticleSystem
{
public:
    void InitializeNewParticle(unsigned short usNewParticle, NiPoint3* pkVerts);

    unsigned char pad_0000[0x70];
    NiTransform m_kWorld;
    unsigned char pad_00b0[0xb0];
    NiParticlesData* m_spModelData;
    unsigned char pad_0168[0x28];
    float fLODSizeScale;
};

class NiPSysModifier : public NiObject
{
public:
    virtual void SetSystemPointer();

    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysEmitter : public NiPSysModifier
{
public:
    virtual void EmitParticles(float fTime, unsigned int uiNumParticles, const float* pfAges);
    virtual void ComputeInitialPositionAndVelocity(NiPoint3& kPosition, NiPoint3& kVelocity);
    virtual float QEmitRateMultiplier();
    virtual float QRadiusMultiplier();

    float fEmissionRemainder;
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    NiColorA m_kInitialColor;
    float m_fInitialRadius;
    float m_fRadiusVar;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fScale;
};

// src: PC_PDB_2019 0x141c63110; structure from the New Vegas twin NiPSysEmitter::EmitParticles;
// virtual name ComputeInitialPositionAndVelocity from Gamebryo 2.6 NiParticle/NiPSEmitter.cpp (NiPSEmitter::EmitParticles)
void NiPSysEmitter::EmitParticles(float fTime, unsigned int uiNumParticles, const float* pfAges)
{
    NiPSysData* pkData = static_cast<NiPSysData*>(m_pkTarget->m_spModelData);

    float* pfRadii = pkData->m_pfRadii;
    float* pfSizes = pkData->m_pfSizes;
    unsigned char* pucTextureIndex = pkData->m_pucTextureIndices;
    unsigned int uiSubTexCount = pkData->m_uiSubTextureOffsetCount;

    float fCountScale = QEmitRateMultiplier();
    float fRadiusScale = QRadiusMultiplier();

    float fNumParticles = (float)uiNumParticles * NiParticles_fGlobalEmissionScaleS * fCountScale + fEmissionRemainder;
    unsigned int uiNewParticles = (unsigned int)fNumParticles;
    fEmissionRemainder = fNumParticles - (float)uiNewParticles;

    if (uiNewParticles == 0)
        return;

    NiPoint3* pkVertex = pkData->m_pkVertex;
    NiColorA* pkColor = pkData->m_pkColor;

    for (unsigned int ui = 0; ui < uiNewParticles; ui++)
    {
        float fAge = pfAges[ui];
        if (fAge <= 0.0f)
            fAge = 0.0f;

        float fLifeSpan = m_fLifeSpan + (BSRandom::Float0To1() - 0.5f) * m_fLifeSpanVar;
        if (fLifeSpan <= 0.0f)
            fLifeSpan = 1e-06f;
        if (fAge > fLifeSpan)
            continue;

        unsigned short usNewIndex = pkData->AddParticle();
        if (usNewIndex == NiPSysData_INVALID_PARTICLE)
            break;

        NiParticleInfo* pkNewParticle = &pkData->m_pkParticleInfo[usNewIndex];

        float fSpeed = m_fSpeed + (BSRandom::Float0To1() - 0.5f) * m_fSpeedVar;
        float fDec = m_fDeclination + BSRandom::Float(-1.0f, 1.0f) * m_fDeclinationVar;
        float fPlan = m_fPlanarAngle + BSRandom::Float(-1.0f, 1.0f) * m_fPlanarAngleVar;

        float fSinDec = NiFastSin(fDec);
        NiPoint3 kDir(fSinDec * NiFastCos(fPlan), fSinDec * NiFastSin(fPlan), NiFastCos(fDec));

        pkNewParticle->m_kVelocity = kDir * fSpeed;
        pkNewParticle->m_fAge = fAge;
        pkNewParticle->m_fLifeSpan = fLifeSpan;
        pkNewParticle->m_usGeneration = 0;
        pkNewParticle->sSubTexFrame = -1;

        pkVertex[usNewIndex] = m_pkTarget->m_kWorld.m_Translate;
        ComputeInitialPositionAndVelocity(pkVertex[usNewIndex], pkNewParticle->m_kVelocity);

        if (pkColor)
            pkColor[usNewIndex] = m_kInitialColor;

        if (pfRadii)
            pfRadii[usNewIndex] = (m_fInitialRadius + BSRandom::Float(-1.0f, 1.0f) * m_fRadiusVar) * m_fScale
                * m_pkTarget->fLODSizeScale * fRadiusScale;

        if (pfSizes)
            pfSizes[usNewIndex] = 1.0f;

        if (pucTextureIndex)
            pucTextureIndex[usNewIndex] = (unsigned char)BSRandom::UnsignedInt(uiSubTexCount);

        pkNewParticle->m_fLastUpdate = fTime - pkNewParticle->m_fAge;

        m_pkTarget->InitializeNewParticle(usNewIndex, pkVertex);
    }
}
}   // namespace ns_NiPSysEmitter_EmitParticles
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x142af2820  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter = result;
}

// @f4 0x142af2840  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysEmitter;

void init_ISQRT_FACTOR_NiPSysEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysEmitter = result;
}
