// Functions of gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <cmath>
#include "types/NiParticleInfo.h"
#include "shared/NiColorA.h"

// @f4 0x141c7ae20  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:201
extern "C" void NiPSysFieldModifier_CopyMembers(void* self);

struct Cls {
    uint8_t unk00[0x50];
    float f50;
    float f54;
};

extern "C" void NiPSysTurbulenceFieldModifier_CopyMembers(Cls* self, Cls* dst)
{
    NiPSysFieldModifier_CopyMembers(self);
    float v = self->f50;
    if (v < 0.0001f) {
        dst->f50 = v;
        dst->f54 = 10000.0f;
        return;
    }
    dst->f50 = v;
    dst->f54 = 1.0f / v;
}

// @f4 0x141c7af80  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:276
namespace ns_NiPSysTurbulenceFieldModifier_IsEqual {
// NiPSysTurbulenceFieldModifier::IsEqual (vtable slot 31): equal when the base
// field-modifier data matches and both have the same frequency.

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;  // +0x50
};

bool NiPSysFieldModifier_IsEqual(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* other);

bool NiPSysTurbulenceFieldModifier_IsEqual(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* pkObject)
{
    if (!NiPSysFieldModifier_IsEqual(self, pkObject))
        return false;
    if (pkObject->frequency != self->frequency)
        return false;
    return true;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_IsEqual

// @f4 0x141c7b120  gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier.cpp:63
namespace ns_NiPSysTurbulenceFieldModifier_Update {
using namespace DirectX;


class NiPSysData {
public:
    char unknown00[0x14];
    unsigned short m_usActive;         // 0x14, count of live particles
    char unknown16[0x7a];
    NiParticleInfo* m_pkParticleInfo;  // 0x90
};


// src: PC_PDB_2019 0x141b12e50
namespace BSRandom {
float Float(float afMin, float afMax);
}

class NiPSysTurbulenceFieldModifier {
public:
    virtual ~NiPSysTurbulenceFieldModifier();
    virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*);

protected:
    // Spelled "Upate" in the game's own symbols.
    void UpateNoAttenuationNoDistance(float fTime, NiPSysData* pkData);
    void UpateNoAttenuation(float fTime, NiPSysData* pkData, const NiPoint3* apVerts);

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
    float m_fFrequency;            // 0x50
    float m_fFrequencyUpdateTime;  // 0x54
    float m_fLastUpdateTime;       // 0x58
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

inline NiPoint3 Sum(const NiPoint3& arLeft, const NiPoint3& arRight)
{
    NiPoint3 result = {arLeft.x + arRight.x, arLeft.y + arRight.y, arLeft.z + arRight.z};
    return result;
}

// Gives every particle near the field object a random push at a fixed rate, weaker with distance.
// src: PC_PDB_2019 0x141c7b120
bool NiPSysTurbulenceFieldModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    if (fTime >= m_fLastUpdateTime && fTime < m_fLastUpdateTime + m_fFrequencyUpdateTime)
        return true;

    m_fLastUpdateTime = fTime;
    if (m_fMagnitude == 0.0f || pkData->m_usActive == 0 || !m_pkFieldObj)
        return true;

    if (m_fAttenuation == 0.0f)
    {
        if (m_bUseMaxDistance)
            UpateNoAttenuation(fTime, pkData, apVerts);
        else
            UpateNoAttenuationNoDistance(fTime, pkData);
        return true;
    }

    Transform kTurbulence;
    const NiTransform* __restrict pkWorld = &m_pkFieldObj->m_kWorld;
    CopyRotation(kTurbulence.m_Rotate, &pkWorld->m_Rotate);
    const XMVECTOR turbulenceTranslate = LoadPoint(pkWorld->m_Translate);

    Transform kInvPSys;
    Transform kPSys;
    _mm_store_ps(&kTurbulence.m_Translate.x, turbulenceTranslate);
    const NiTransform* __restrict pkTargetWorld = &m_pkTarget->m_kWorld;
    kPSys = *pkTargetWorld;
    Invert(kPSys, kInvPSys);

    Transform kTurbulenceToPSys;
    {
        const NiTransform& kProduct = kInvPSys * kTurbulence;
        kTurbulenceToPSys.Set(kProduct);
    }

    for (unsigned short us = 0; us < pkData->m_usActive; us++)
    {
        NiPoint3& kVelocity = pkData->m_pkParticleInfo[us].m_kVelocity;
        const NiPoint3& kCenter = kTurbulenceToPSys.m_Translate;
        XMFLOAT3 kOffset(apVerts[us].x, apVerts[us].y, apVerts[us].z);
        kOffset.x -= kCenter.x;
        kOffset.y -= kCenter.y;
        kOffset.z -= kCenter.z;
        const float fDistance = sqrtf(kOffset.x * kOffset.x + kOffset.y * kOffset.y + kOffset.z * kOffset.z);
        if (m_bUseMaxDistance && fDistance > m_fMaxDistance)
            continue;

        NiPoint3 kPush;
        kPush.x = BSRandom::Float(-1.0f, 1.0f);
        kPush.y = BSRandom::Float(-1.0f, 1.0f);
        kPush.z = BSRandom::Float(-1.0f, 1.0f);
        const float fStrength = m_fMagnitude / (fDistance * m_fAttenuation + 1.0f);
        kPush.x *= fStrength;
        kPush.y *= fStrength;
        kPush.z *= fStrength;
        kVelocity = Sum(kVelocity, kPush);
    }
    return true;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_Update

// @f4 0x142af3e30  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier = result;
}

// @f4 0x142af3e50  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysTurbulenceFieldModifier;

void init_ISQRT_FACTOR_NiPSysTurbulenceFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysTurbulenceFieldModifier = result;
}
