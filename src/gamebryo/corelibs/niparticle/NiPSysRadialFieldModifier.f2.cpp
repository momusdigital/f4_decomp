// Functions of gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <math.h>
#include <cmath>
#include "types/NiParticleInfo.h"

// @f4 0x141c77330  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:29

// Stand-in for NiPSysFieldModifier (src: RTTI); its constructor is NiPSysFieldModifier_ctor_char.
class NiPSysFieldModifier_ctor_char_
{
public:
    NiPSysFieldModifier_ctor_char_(const char* pcName, NiAVObject* pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance) throw();
    virtual ~NiPSysFieldModifier_ctor_char_();

    char pad08[0x50 - 0x8];
};

// src: RTTI (class name)
// src: PC_PDB_2019 0x141c77330
class NiPSysRadialFieldModifier : public NiPSysFieldModifier_ctor_char_
{
public:
    NiPSysRadialFieldModifier(const char* pcName, NiAVObject* pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, float fRadialType) throw();
    virtual ~NiPSysRadialFieldModifier();

    float m_fRadialType;    // 0x50
};

NiPSysRadialFieldModifier::NiPSysRadialFieldModifier(const char* pcName, NiAVObject* pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, float fRadialType) throw()
    : NiPSysFieldModifier_ctor_char_(pcName, pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance, fMaxDistance)
{
    m_fRadialType = fRadialType;
    m_fRadialType = (m_fRadialType < 0.0f) ? 0.0f : m_fRadialType;
    m_fRadialType = (m_fRadialType > 1.0f) ? 1.0f : m_fRadialType;
}

// @f4 0x141c778a0  gamebryo/corelibs/niparticle/NiPSysRadialFieldModifier.cpp:160
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_NiPSysRadialFieldModifier_UpdateNoAttenuationNoDirNoDist {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
using namespace DirectX;


class NiPSysData {
public:
    char unknown00[0x14];
    unsigned short m_usActive;         // 0x14, count of live particles
    char unknown16[0x7a];
    NiParticleInfo* m_pkParticleInfo;  // 0x90
};

class NiPSysRadialFieldModifier {
protected:
    void UpdateNoAttenuationNoDirNoDist(float fTime, NiPSysData* pkData, NiPoint3* apVerts);

    char unknown00[0x20];
    NiAVObject* m_pkTarget;      // 0x20
    char unknown28[8];
    NiAVObject* m_pkFieldObj;    // 0x30
    float m_fMagnitude;          // 0x38
};

static_assert(sizeof(NiTransform) == 0x40, "transform size");
static_assert(offsetof(NiAVObject, m_kWorld) == 0x70, "world transform");
static_assert(sizeof(NiParticleInfo) == 0x20, "particle size");
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x90, "particle array");

inline XMVECTOR LoadRow(const NiPoint4& arRow) { return _mm_load_ps(arRow.m_pt); }

inline XMMATRIX LoadMatrix(const NiMatrix3& arMatrix)
{
    return XMMATRIX(LoadRow(arMatrix.m_pEntry[0]), LoadRow(arMatrix.m_pEntry[1]), LoadRow(arMatrix.m_pEntry[2]),
                    g_XMIdentityR3);
}

inline void StoreMatrix(NiMatrix3& arDest, CXMMATRIX arMatrix)
{
    _mm_store_ps(arDest.m_pEntry[0].m_pt, arMatrix.r[0]);
    _mm_store_ps(arDest.m_pEntry[1].m_pt, arMatrix.r[1]);
    _mm_store_ps(arDest.m_pEntry[2].m_pt, arMatrix.r[2]);
}

// A transform that starts at scale one and is copied four floats at a time.
struct Transform : NiTransform {
    Transform() { m_fScale = 1.0f; }
    Transform(const NiTransform& arSource) { Copy(arSource); }
    Transform(const Transform& arSource) { Copy(arSource); }
    Transform& operator=(const Transform& arSource)
    {
        Copy(arSource);
        return *this;
    }

    void Copy(const NiTransform& arSource)
    {
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, LoadRow(arSource.m_Rotate.m_pEntry[0]));
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, LoadRow(arSource.m_Rotate.m_pEntry[1]));
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, LoadRow(arSource.m_Rotate.m_pEntry[2]));
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&arSource.m_Translate.x));
    }
};

inline XMVECTOR Rotate(FXMVECTOR aVector, CXMMATRIX arMatrix)
{
    XMVECTOR x = XMVectorSplatX(aVector);
    XMVECTOR y = XMVectorSplatY(aVector);
    XMVECTOR z = XMVectorSplatZ(aVector);
    x = _mm_mul_ps(x, arMatrix.r[0]);
    y = _mm_mul_ps(y, arMatrix.r[1]);
    z = _mm_mul_ps(z, arMatrix.r[2]);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

// Puts the scale into the fourth lane, beside the translation.
inline XMVECTOR SetW(FXMVECTOR aVector, FXMVECTOR aScale)
{
    XMVECTOR result = _mm_shuffle_ps(aVector, aVector, 0x27);
    result = _mm_move_ss(result, aScale);
    result = _mm_shuffle_ps(result, result, 0x27);
    return result;
}

// NiTransform::Invert
inline void Invert(const NiTransform& arSource, NiTransform& arDest)
{
    const XMMATRIX rotate = LoadMatrix(arSource.m_Rotate);
    const XMVECTOR translate = _mm_load_ps(&arSource.m_Translate.x);
    const XMMATRIX inverse = XMMatrixTranspose(rotate);
    const XMVECTOR scale = XMVectorReciprocal(XMVectorSplatW(translate));
    const XMVECTOR moved = Rotate(XMVectorNegate(translate), inverse);
    const XMVECTOR result = SetW(_mm_mul_ps(moved, scale), scale);
    StoreMatrix(arDest.m_Rotate, inverse);
    _mm_store_ps(&arDest.m_Translate.x, result);
}

// NiTransform::operator*: the parent's rotation and scale act on the child, then the parent's translation is added.
inline Transform Multiply(const NiTransform& arParent, const NiTransform& arChild)
{
    Transform product;
    const XMMATRIX parent = LoadMatrix(arParent.m_Rotate);
    const XMMATRIX child = LoadMatrix(arChild.m_Rotate);
    const XMVECTOR parentMove = _mm_load_ps(&arParent.m_Translate.x);
    const XMVECTOR childMove = _mm_load_ps(&arChild.m_Translate.x);
    XMMATRIX rotate;
    rotate.r[0] = Rotate(child.r[0], parent);
    rotate.r[1] = Rotate(child.r[1], parent);
    rotate.r[2] = Rotate(child.r[2], parent);
    const XMVECTOR turned = Rotate(childMove, LoadMatrix(arParent.m_Rotate));
    const XMVECTOR withScale = _mm_or_ps(_mm_and_ps(childMove, g_XMMaskW), _mm_and_ps(turned, g_XMMask3));
    const XMVECTOR translate = _mm_add_ps(_mm_mul_ps(withScale, XMVectorSplatW(parentMove)),
                                          _mm_and_ps(parentMove, g_XMMask3));
    StoreMatrix(product.m_Rotate, rotate);
    _mm_store_ps(&product.m_Translate.x, translate);
    return product;
}

// Pushes each particle that has aged since its last update away from the field object, by the same strength at any
// distance.
// src: PC_PDB_2019 0x141c778a0
void NiPSysRadialFieldModifier::UpdateNoAttenuationNoDirNoDist(float fTime, NiPSysData* pkData, NiPoint3* apVerts)
{
    Transform kRadial;
    kRadial = m_pkFieldObj->m_kWorld;
    Transform kInvPSys;
    const NiTransform& kPSys = m_pkTarget->m_kWorld;
    Invert(kPSys, kInvPSys);
    Transform kRadialToPSys;
    kRadialToPSys = Multiply(kInvPSys, kRadial);

    const float fMagnitude = m_fMagnitude;
    for (unsigned short us = 0; us < pkData->m_usActive; us++)
    {
        NiParticleInfo& kInfo = pkData->m_pkParticleInfo[us];
        const float fDelta = fTime - kInfo.m_fLastUpdate;
        if (fDelta >= 0.0f && fDelta != 0.0f)
        {
            XMFLOAT3 kPush(apVerts->x - kRadialToPSys.m_Translate.x, apVerts->y - kRadialToPSys.m_Translate.y,
                           apVerts->z - kRadialToPSys.m_Translate.z);
            const float fStrength = fDelta * fMagnitude;
            kPush.x *= fStrength;
            kPush.y *= fStrength;
            kPush.z *= fStrength;
            kInfo.m_kVelocity.x += kPush.x;
            kInfo.m_kVelocity.y += kPush.y;
            kInfo.m_kVelocity.z += kPush.z;
            ++apVerts;
        }
    }
}
}   // namespace ns_NiPSysRadialFieldModifier_UpdateNoAttenuationNoDirNoDist
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x142af3b90  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysRadialFieldModifier = result;
}

// @f4 0x142af3bb0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysRadialFieldModifier;

void init_ISQRT_FACTOR_NiPSysRadialFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysRadialFieldModifier = result;
}
