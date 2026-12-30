// Functions of gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include "types/NiParticleInfo.h"
#include "shared/NiColorA.h"

// @f4 0x141c773c0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:47
namespace ns_NiPSysRadialFieldModifier_Update {
using namespace DirectX;


class NiPSysData {
public:
    char unknown00[0x14];
    unsigned short m_usActive;         // 0x14, count of live particles
    char unknown16[0x7a];
    NiParticleInfo* m_pkParticleInfo;  // 0x90
};


class NiPSysRadialFieldModifier {
public:
    virtual ~NiPSysRadialFieldModifier();
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*);

protected:
    void UpdateNoAttenuationNoDirNoDist(float fTime, NiPSysData* pkData, NiPoint3* apVerts);

    char unknown08[0x18];
    NiAVObject* m_pkTarget;      // 0x20
    char unknown28[8];
    NiAVObject* m_pkFieldObj;    // 0x30
    float m_fMagnitude;          // 0x38
    float m_fAttenuation;        // 0x3c
    bool m_bUseMaxDistance;      // 0x40
    float m_fMaxDistance;        // 0x44
    float m_fMaxDistanceSqr;     // 0x48
    char unknown4C[4];
    float m_fRadialType;         // 0x50
};

static_assert(sizeof(NiTransform) == 0x40, "transform size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(sizeof(NiParticleInfo) == 0x20, "particle size");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x90, "particle array");

inline XMVECTOR LoadRow(const NiPoint4& arRow) { return _mm_load_ps(arRow.m_pt); }
inline XMVECTOR LoadPoint(const NiPoint3& arPoint) { return _mm_load_ps(&arPoint.x); }

inline void CopyRotation(NiMatrix3& arDest, const NiMatrix3* __restrict apSource)
{
    _mm_store_ps(arDest.m_pEntry[0].m_pt, LoadRow(apSource->m_pEntry[0]));
    _mm_store_ps(arDest.m_pEntry[1].m_pt, LoadRow(apSource->m_pEntry[1]));
    _mm_store_ps(arDest.m_pEntry[2].m_pt, LoadRow(apSource->m_pEntry[2]));
}

// A transform that starts at scale one.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
    Transform& operator=(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        _mm_store_ps(&m_Translate.x, LoadPoint(arOther.m_Translate));
        return *this;
    }
    void Set(const NiTransform& arOther)
    {
        m_Rotate = arOther.m_Rotate;
        m_Translate = arOther.m_Translate;
        m_fScale = arOther.m_fScale;
    }
};

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    result = _mm_shuffle_ps(result, result, 0x27);
    return result;
}

inline XMVECTOR Rotate(FXMVECTOR aVector, FXMVECTOR aRow0, FXMVECTOR aRow1, FXMVECTOR aRow2)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, aRow0);
    y = _mm_mul_ps(y, aRow1);
    z = _mm_mul_ps(z, aRow2);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// NiTransform::Invert
inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    XMVECTOR r0 = LoadRow(arSource.m_Rotate.m_pEntry[0]);
    XMVECTOR r1 = LoadRow(arSource.m_Rotate.m_pEntry[1]);
    XMVECTOR r2 = LoadRow(arSource.m_Rotate.m_pEntry[2]);
    XMVECTOR r3 = g_XMIdentityR3;
    const XMVECTOR translate = LoadPoint(arSource.m_Translate);
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);

    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), r0, r1, r2);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

// Pushes each particle that has aged since its last update away from the field object, weaker with distance.
// src: PC_PDB_2019 0x141c773c0
bool NiPSysRadialFieldModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    if (m_fMagnitude == 0.0f || pkData->m_usActive == 0 || !m_pkFieldObj)
        return true;

    if (!m_bUseMaxDistance && (m_fAttenuation == 0.0f || m_fRadialType == 0.0f))
    {
        UpdateNoAttenuationNoDirNoDist(fTime, pkData, apVerts);
        return true;
    }

    Transform kRadial;
    const NiTransform* __restrict pkWorld = &m_pkFieldObj->m_kWorld;
    CopyRotation(kRadial.m_Rotate, &pkWorld->m_Rotate);
    const XMVECTOR radialTranslate = LoadPoint(pkWorld->m_Translate);

    Transform kInvPSys;
    Transform kPSys;
    _mm_store_ps(&kRadial.m_Translate.x, radialTranslate);
    const NiTransform* __restrict pkTargetWorld = &m_pkTarget->m_kWorld;
    kPSys = *pkTargetWorld;
    Invert(kPSys, kInvPSys);

    Transform kRadialToPSys;
    {
        const NiTransform& kProduct = kInvPSys * kRadial;
        kRadialToPSys.Set(kProduct);
    }

    const float fHalfAttenuation = m_fAttenuation * 0.5f;
    for (unsigned short us = 0; us < pkData->m_usActive; us++)
    {
        NiParticleInfo& kInfo = pkData->m_pkParticleInfo[us];
        const float fDelta = fTime - kInfo.m_fLastUpdate;
        if (fDelta < 0.0f || fDelta == 0.0f)
            continue;

        const NiPoint3& kTo = kRadialToPSys.m_Translate;
        XMFLOAT3 kPush(apVerts[us].x - kTo.x, apVerts[us].y - kTo.y,
                       apVerts[us].z - kTo.z);
        const float fDistanceSqr = kPush.x * kPush.x + kPush.y * kPush.y + kPush.z * kPush.z;
        if (m_bUseMaxDistance && fDistanceSqr > m_fMaxDistanceSqr)
            continue;

        float fStrength;
        if (m_fAttenuation != 0.0f && fDistanceSqr != 0.0f)
        {
            float fFalloff = powf(fDistanceSqr, fHalfAttenuation) * m_fRadialType;
            if (fFalloff < 1.0f)
                fFalloff = 1.0f;
            fStrength = fDelta * m_fMagnitude / fFalloff;
        }
        else
        {
            fStrength = fDelta * m_fMagnitude;
        }
        kPush.x *= fStrength;
        kPush.z *= fStrength;
        kPush.y *= fStrength;
        kInfo.m_kVelocity.x += kPush.x;
        kInfo.m_kVelocity.y += kPush.y;
        kInfo.m_kVelocity.z += kPush.z;
    }
    return true;
}
}   // namespace ns_NiPSysRadialFieldModifier_Update
