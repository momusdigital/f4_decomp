#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include "types/NiNode.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "shared/NiQuaternion.h"
#include "shared/NiColorA.h"
#include "types/BSGeometry.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/NiPSysModifier.h"
#include "types/NiPSysFieldModifier.h"
#include "types/NiParticleInfo.h"

// src: PC_PDB_2019. Only the portion of each class used here is declared.




class NiParticlesData : public NiObject
{
public:
    bool m_bIsOldRotatingParticlesObject;
    unsigned short m_usVertices;
    unsigned short m_usActive;
    __declspec(align(16)) NiBound m_kBound;
    NiQuaternion* m_pkRotations;
    NiPoint3* pPositions;
    NiColorA* pColors;
    float* m_pfRadii;
    float* m_pfSizes;
    float* m_pfRotationAngles;
    NiPoint3* m_pkRotationAxes;
    NiColorA* m_pkSubTextureOffsets;
    unsigned char* m_pucTextureIndices;
    unsigned int m_uiSubTextureOffsetCount;
    float fAspectRatio;
    float fSpeedToAspectAspect2;
    float fSpeedToAspectSpeed1;
    float fSpeedToAspectSpeed2;
    unsigned short usFlags;
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiPSysDragFieldModifier : public NiPSysFieldModifier
{
protected:
    void UpdateNoAttenuationNoDir(float, NiPSysData*, NiPoint3*);
    void UpdateNoAttenuationNoDirNoDist(float, NiPSysData*);
public:
    virtual bool Update(float, NiPSysData*, NiPoint3*, NiPoint3*, NiColorA*);
    bool m_bUseDirection;
    NiPoint3 m_kDirection;
};

static_assert(offsetof(NiAVObject, m_kWorld) == 112, "object transform");
static_assert(offsetof(NiPSysModifier, m_pkTarget) == 32, "system");
static_assert(offsetof(NiPSysFieldModifier, m_pkFieldObj) == 48, "field");
static_assert(offsetof(NiPSysDragFieldModifier, m_kDirection) == 84, "direction");
static_assert(offsetof(NiPSysData, m_usActive) == 20 && offsetof(NiPSysData, m_pkParticleInfo) == 144, "data");
static_assert(sizeof(NiParticleInfo) == 32 && offsetof(NiParticleInfo, m_fLastUpdate) == 20, "particle");
static_assert(sizeof(NiPSysData) == 176, "particle system data");
static_assert(sizeof(NiPSysDragFieldModifier) == 96, "drag field");

// Same-unit inline body of NiTransform::operator* (0x1401a0d00); stays out-of-line here while letting IPA prove operands do not escape.
inline NiTransform NiTransform::operator*(const NiTransform& xform) const
{
    using namespace DirectX;
    const XMVECTOR r0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR r1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR r2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR t0 = _mm_load_ps(&m_Translate.x);

    const XMVECTOR x0 = _mm_load_ps(xform.m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR x1 = _mm_load_ps(xform.m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR x2 = _mm_load_ps(xform.m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR xt = _mm_load_ps(&xform.m_Translate.x);

    const XMVECTOR o0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(x0), r1), _mm_mul_ps(XMVectorSplatX(x0), r0)), _mm_mul_ps(XMVectorSplatZ(x0), r2));
    const XMVECTOR o1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(x1), r1), _mm_mul_ps(XMVectorSplatX(x1), r0)), _mm_mul_ps(XMVectorSplatZ(x1), r2));
    const XMVECTOR o2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(x2), r1), _mm_mul_ps(XMVectorSplatX(x2), r0)), _mm_mul_ps(XMVectorSplatZ(x2), r2));
    XMVECTOR ot = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(xt), r1), _mm_mul_ps(XMVectorSplatX(xt), r0)), _mm_mul_ps(XMVectorSplatZ(xt), r2));
    ot = _mm_or_ps(_mm_and_ps(ot, g_XMMask3.v), _mm_and_ps(xt, g_XMMaskW.v));
    ot = _mm_add_ps(_mm_mul_ps(ot, XMVectorSplatW(t0)), _mm_and_ps(t0, g_XMMask3.v));

    NiTransform res;
    res.m_fScale = 1.0f;
    _mm_store_ps(res.m_Rotate.m_pEntry[0].m_pt, o0);
    _mm_store_ps(res.m_Rotate.m_pEntry[1].m_pt, o1);
    _mm_store_ps(res.m_Rotate.m_pEntry[2].m_pt, o2);
    _mm_store_ps(&res.m_Translate.x, ot);
    return res;
}

// Inline body of NiTransform::Invert (0x14000ae10).
inline void NiTransform::Invert(NiTransform& kDest) const
{
    using namespace DirectX;

    // The inverse rotation is the transpose of the basis.
    const XMVECTOR x = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    const XMVECTOR y = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    const XMVECTOR z = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    const XMVECTOR position = _mm_load_ps(&m_Translate.x);
    XMMATRIX rotation;
    rotation.r[0] = x;
    rotation.r[1] = y;
    rotation.r[2] = z;
    rotation.r[3] = g_XMIdentityR3.v;
    XMMATRIX inverse = XMMatrixTranspose(rotation);
    const XMVECTOR scale = _mm_div_ps(g_XMOne.v, XMVectorSplatW(position));
    const XMVECTOR negative = XMVectorNegate(position);
    const XMVECTOR offset = _mm_add_ps(_mm_add_ps(
        _mm_mul_ps(XMVectorSplatY(negative), inverse.r[1]),
        _mm_mul_ps(XMVectorSplatX(negative), inverse.r[0])),
        _mm_mul_ps(XMVectorSplatZ(negative), inverse.r[2]));
    XMVECTOR result = XMVectorMultiply(offset, scale);
    // Put the reciprocal scale in the fourth lane of the translation.
    result = _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, scale);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[0].m_pt, inverse.r[0]);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[1].m_pt, inverse.r[1]);
    _mm_store_ps(kDest.m_Rotate.m_pEntry[2].m_pt, inverse.r[2]);
    _mm_store_ps(&kDest.m_Translate.x, _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3)));
}

static inline void CopyWorldTransform(NiTransform& dest, const NiAVObject* obj)
{
    const NiTransform& world = obj->m_kWorld;
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, _mm_load_ps(world.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, _mm_load_ps(world.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, _mm_load_ps(world.m_Rotate.m_pEntry[2].m_pt));
    _mm_store_ps(&dest.m_Translate.x, _mm_load_ps(&world.m_Translate.x));
}

// src: PC_PDB_2019 0x141c6e4a0
bool NiPSysDragFieldModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apVerts, NiPoint3*, NiColorA*)
{
    if (m_fMagnitude == 0.0f || pkData->m_usActive == 0 || !m_pkFieldObj)
        return true;

    if (!m_bUseDirection && m_fAttenuation == 0.0f) {
        if (m_bUseMaxDistance)
            UpdateNoAttenuationNoDir(fTime, pkData, apVerts);
        else
            UpdateNoAttenuationNoDirNoDist(fTime, pkData);
        return true;
    }

    // Q14: Emulate NiTransform's default unit-scale constructor and aligned SIMD row copy (NiTransform.h omits constructors).
    const NiTransform& fieldWorld = m_pkFieldObj->m_kWorld;
    NiTransform kDrag;
    NiTransform kPSys;
    NiTransform kInvPSys;
    const __m128 fieldX = _mm_load_ps(fieldWorld.m_Rotate.m_pEntry[0].m_pt);
    const __m128 fieldY = _mm_load_ps(fieldWorld.m_Rotate.m_pEntry[1].m_pt);
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[0].m_pt, fieldX);
    kDrag.m_fScale = 1.0f;
    kPSys.m_fScale = 1.0f;
    kInvPSys.m_fScale = 1.0f;
    const __m128 fieldZ = _mm_load_ps(fieldWorld.m_Rotate.m_pEntry[2].m_pt);
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[2].m_pt, fieldZ);
    const __m128 fieldPosition = _mm_load_ps(&fieldWorld.m_Translate.x);
    _mm_store_ps(kDrag.m_Rotate.m_pEntry[1].m_pt, fieldY);
    _mm_store_ps(&kDrag.m_Translate.x, fieldPosition);
    CopyWorldTransform(kPSys, m_pkTarget);
    kPSys.Invert(kInvPSys);
    // Express the field center and axis in particle-system coordinates.
    const NiTransform kDragToPSys = kInvPSys * kDrag;

    // Directional fields assume a nonzero axis in field coordinates.
    NiPoint3 kDragAxis;
    if (m_bUseDirection && m_kDirection != NiPoint3::ZERO) {
        kDragAxis = kDragToPSys.m_Rotate * m_kDirection;
        kDragAxis.Unitize();
    }

    // Q14: Keep the center height available throughout the distance checks.
    const float centerZ = kDragToPSys.m_Translate.z;
    for (unsigned short i = 0; i < pkData->m_usActive; ++i) {
        NiParticleInfo& particle = pkData->m_pkParticleInfo[i];
        const float deltaTime = fTime - particle.m_fLastUpdate;
        if (deltaTime < 0.0f || deltaTime == 0.0f)
            continue;

        const NiPoint3 pos = apVerts[i];
        NiPoint3 offset;
        offset.x = pos.x - kDragToPSys.m_Translate.x;
        offset.y = pos.y - kDragToPSys.m_Translate.y;
        offset.z = pos.z - centerZ;
        const float distance = offset.Length();
        if (m_bUseMaxDistance && distance > m_fMaxDistance)
            continue;

        float alignment = 1.0f;
        if (m_bUseDirection) {
            NiPoint3 velocity = particle.m_kVelocity;
            const float speed = velocity.Length();
            if (speed > 1.0e-6f)
                velocity = velocity / speed;
            else
                velocity = NiPoint3(0.0f, 0.0f, 0.0f);
            alignment = kDragAxis.Dot(velocity);
        }

        const float drag = deltaTime * m_fMagnitude * alignment / (1.0f + distance * m_fAttenuation);
        if (drag < 1.0f) {
            // Q14: Compute the signed change before applying it to the velocity.
            const float amount = -drag;
            const NiPoint3 change = particle.m_kVelocity * amount;
            particle.m_kVelocity = particle.m_kVelocity + change;
        } else {
            particle.m_kVelocity = NiPoint3::ZERO;
        }
    }
    return true;
}
