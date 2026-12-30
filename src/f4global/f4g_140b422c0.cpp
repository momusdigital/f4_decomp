#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include <xmmintrin.h>

// DirectXMath stand-in: the few parts this function uses, following DirectXMath 3.03 (Microsoft, MIT licence).
// The game calls its own out-of-line copy of XMScalarSinCos.
namespace DirectX
{
    typedef __m128 XMVECTOR;

    __declspec(align(16)) struct XMMATRIX
    {
        XMVECTOR r[4];

        XMMATRIX() {}
        XMMATRIX& operator=(const XMMATRIX& M) { r[0] = M.r[0]; r[1] = M.r[1]; r[2] = M.r[2]; r[3] = M.r[3]; return *this; }
    };

    __declspec(align(16)) struct XMVECTORF32
    {
        union
        {
            float f[4];
            XMVECTOR v;
        };
        operator XMVECTOR() const { return v; }
    };

}

// g_XMNegateZ: the shared map has no name for it yet
extern const DirectX::XMVECTORF32 DAT_142c6ae70;

namespace DirectX
{
    extern const XMVECTORF32 g_XMIdentityR1;
    extern const XMVECTORF32 g_XMIdentityR2;
    extern const XMVECTORF32 g_XMIdentityR3;
    extern const XMVECTORF32 g_XMNegateX;

    const float XM_PI = 3.141592654f;
    const float XM_2PI = 6.283185307f;
    const float XM_1DIV2PI = 0.159154943f;
    const float XM_PIDIV2 = 1.570796327f;

    inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
    {
        // Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
        float quotient = XM_1DIV2PI * Value;
        if (Value >= 0.0f)
        {
            quotient = (float)((int)(quotient + 0.5f));
        }
        else
        {
            quotient = (float)((int)(quotient - 0.5f));
        }
        float y = Value - XM_2PI * quotient;

        // Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
        float sign;
        if (y > XM_PIDIV2)
        {
            y = XM_PI - y;
            sign = -1.0f;
        }
        else if (y < -XM_PIDIV2)
        {
            y = -XM_PI - y;
            sign = -1.0f;
        }
        else
        {
            sign = +1.0f;
        }

        float y2 = y * y;

        // 11-degree minimax approximation
        *pSin = (((((-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f) * y2 + 0.0083333310f) * y2 - 0.16666667f) * y2 + 1.0f) * y;

        // 10-degree minimax approximation
        float p = ((((-2.6051615e-07f * y2 + 2.4760495e-05f) * y2 - 0.0013888378f) * y2 + 0.041666638f) * y2 - 0.5f) * y2 + 1.0f;
        *pCos = sign * p;
    }

    inline XMMATRIX XMMatrixRotationY(float Angle)
    {
        float SinAngle;
        float CosAngle;
        XMScalarSinCos(&SinAngle, &CosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(SinAngle);
        XMVECTOR vCos = _mm_set_ss(CosAngle);
        // x = sin, y = 0, z = cos, w = 0
        vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
        XMMATRIX M;
        M.r[2] = vSin;
        M.r[1] = g_XMIdentityR1;
        // x = cos, y = 0, z = sin, w = 0
        vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
        // x = cos, y = 0, z = -sin, w = 0
        vSin = _mm_mul_ps(vSin, DAT_142c6ae70);
        M.r[0] = vSin;
        M.r[3] = g_XMIdentityR3;
        return M;
    }

    inline XMMATRIX XMMatrixRotationZ(float Angle)
    {
        float SinAngle;
        float CosAngle;
        XMScalarSinCos(&SinAngle, &CosAngle, Angle);

        XMVECTOR vSin = _mm_set_ss(SinAngle);
        XMVECTOR vCos = _mm_set_ss(CosAngle);
        // x = cos, y = sin, z = 0, w = 0
        vCos = _mm_unpacklo_ps(vCos, vSin);
        XMMATRIX M;
        M.r[0] = vCos;
        // x = sin, y = cos, z = 0, w = 0
        vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
        // x = cos, y = -sin, z = 0, w = 0
        vCos = _mm_mul_ps(vCos, g_XMNegateX);
        M.r[1] = vCos;
        M.r[2] = g_XMIdentityR2;
        M.r[3] = g_XMIdentityR3;
        return M;
    }

}

// src: PC_PDB_2019 0x140b422c0 (function name and the local lookAt)
// src: PDB 1.10.155 (class, member and method names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)
// The shared TESObjectREFR header declares no primary virtuals, so the stand-in below declares the PDB's slots:
// the two the game calls (123 and the 139/140 pair, in reverse declaration order) at their PDB offsets, the rest
// by offset. Its secondary bases are inside the gap at 0x20.


// src: PDB 1.10.155 (members, the converting constructor and the dereference)
// src: PDB 1.10.155 (class, primary virtual slots 74-140, the size 0x110; gaps named by their vtable offset)
class TESObjectREFR : public TESForm
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual NiPoint3 GetLookingAtLocation() const;   // slot 123
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    // the Get3D overload pair, declared in reverse so the no-argument form lands in slot 140
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool) const;

    void SetLocationOnReference(const NiPoint3& arLocation);

    unsigned char unknown020[0xf0];   // 0x20
};

// src: PDB 1.10.155 (class, base; the size 0x490)
class Actor : public TESObjectREFR
{
public:
    unsigned char unknown110[0x380];
};

// src: PDB 1.10.155 (class, bases, members; the size 0x218)
class LooksMenu
{
public:
    void UpdateLookTarget();

    unsigned char unknown000[0xe0];
    unsigned char unknown0e0[0x108];
    NiPointer<TESObjectREFR> spLookTarget;   // 0x1e8
    unsigned char unknown1f0[0x28];
};

// Globals the shared map does not name (src: PDB 1.10.155 for their names)
extern unsigned int DAT_145a67440;            // LooksMenu::uiSelectedCharacter
extern TESObjectREFR* DAT_145a67408;          // LooksMenuUtils::pTarget2
extern TESObjectREFR* DAT_145a67400;          // LooksMenuUtils::pTarget1
extern float DAT_145a67434;                   // LooksMenuUtils::HeadTrackYaw
extern float DAT_145a67438;                   // LooksMenuUtils::HeadTrackPitch
extern const float DAT_142d1eef0;             // the -90 degree constant
extern float DAT_14377e194;                   // DEG_TO_RAD
extern __declspec(align(16)) NiPoint3A DAT_14377e3e0;   // LooksMenuUtils::InitialStickDirSC

// DirectXMath.h: the shuffle macro of its SSE bodies
#define XM_PERMUTE_PS(v, c) _mm_shuffle_ps(v, v, c)

// The engine's inline SIMD rotation and product helpers of NiMatrix3 (kept copies at the marked addresses).
// @f4-second-body 0x140187f70
void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRot = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRot.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRot.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, kRot.r[2]);
}

// @f4-second-body 0x1402bf470
void NiMatrix3::MakeYRotation(float fAngle)
{
    DirectX::XMMATRIX kRot = DirectX::XMMatrixRotationY(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRot.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRot.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, kRot.r[2]);
}

// src: PC_PDB_2019 0x14013e380 (the statement layout follows its line map, nimain/nimatrix3.inl 633-668)
// src: DirectXMath 3.03 DirectXMathMatrix.inl XMMatrixMultiply (the SSE row product this body is a three-row form of)
// @f4-second-body 0x14013e380
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    DirectX::XMMATRIX mResult;
    DirectX::XMVECTOR vW = _mm_load_ps(mat.m_pEntry[0].m_pt);
    const DirectX::XMVECTOR vRow0 = _mm_load_ps(m_pEntry[0].m_pt);
    const DirectX::XMVECTOR vRow1 = _mm_load_ps(m_pEntry[1].m_pt);
    const DirectX::XMVECTOR vRow2 = _mm_load_ps(m_pEntry[2].m_pt);
    DirectX::XMVECTOR vX = XM_PERMUTE_PS(vW, _MM_SHUFFLE(0, 0, 0, 0));
    DirectX::XMVECTOR vY = XM_PERMUTE_PS(vW, _MM_SHUFFLE(1, 1, 1, 1));
    DirectX::XMVECTOR vZ = XM_PERMUTE_PS(vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_load_ps(mat.m_pEntry[1].m_pt);
    vX = _mm_mul_ps(vX, vRow0);
    vY = _mm_mul_ps(vY, vRow1);
    vZ = _mm_mul_ps(vZ, vRow2);
    vX = _mm_add_ps(vX, vY);
    vX = _mm_add_ps(vX, vZ);
    mResult.r[0] = vX;
    vX = XM_PERMUTE_PS(vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = XM_PERMUTE_PS(vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = XM_PERMUTE_PS(vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_load_ps(mat.m_pEntry[2].m_pt);
    vX = _mm_mul_ps(vX, vRow0);
    vY = _mm_mul_ps(vY, vRow1);
    vZ = _mm_mul_ps(vZ, vRow2);
    vX = _mm_add_ps(vX, vY);
    vX = _mm_add_ps(vX, vZ);
    mResult.r[1] = vX;
    vX = XM_PERMUTE_PS(vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = XM_PERMUTE_PS(vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = XM_PERMUTE_PS(vW, _MM_SHUFFLE(2, 2, 2, 2));
    vX = _mm_mul_ps(vX, vRow0);
    vY = _mm_mul_ps(vY, vRow1);
    vZ = _mm_mul_ps(vZ, vRow2);
    vX = _mm_add_ps(vX, vY);
    vX = _mm_add_ps(vX, vZ);
    mResult.r[2] = vX;
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, mResult.r[0]);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, mResult.r[1]);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, mResult.r[2]);
    return kResult;
}

// The SIMD matrix-times-point product: the point's components weight the three rows.
inline NiPoint3A operator*(const NiMatrix3& kMat, const NiPoint3A& kPt)
{
    const __m128& kV = *reinterpret_cast<const __m128*>(&kPt);
    __m128 ty = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(1, 1, 1, 1)), *reinterpret_cast<const __m128*>(&kMat.m_pEntry[1]));
    __m128 tx = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(0, 0, 0, 0)), *reinterpret_cast<const __m128*>(&kMat.m_pEntry[0]));
    __m128 tz = _mm_mul_ps(_mm_shuffle_ps(kV, kV, _MM_SHUFFLE(2, 2, 2, 2)), *reinterpret_cast<const __m128*>(&kMat.m_pEntry[2]));
    __m128 vResult = _mm_add_ps(_mm_add_ps(ty, tx), tz);
    return NiPoint3A(vResult);
}

// src: PC_PDB_2019 0x140b422c0
void LooksMenu::UpdateLookTarget()
{
    if (spLookTarget)
    {
        TESObjectREFR* pTarget = 0;
        if (DAT_145a67440)
            pTarget = DAT_145a67408;
        if (!pTarget)
            pTarget = DAT_145a67400;

        Actor* pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;

        __declspec(align(16)) NiPoint3A lookAt = pActor->GetLookingAtLocation();
        NiAVObject* p3D = pActor->Get3D();

        NiMatrix3 worldRotation = p3D->m_kWorld.m_Rotate;
        NiMatrix3 headRotation;
        headRotation.MakeZRotation(-90.0f * DAT_14377e194);
        __declspec(align(16)) NiPoint3A lookDir = DAT_14377e3e0;
        NiMatrix3 pitchRotation;
        pitchRotation.MakeYRotation(DAT_145a67438 * DAT_14377e194);
        NiMatrix3 yawRotation;
        yawRotation.MakeZRotation(DAT_145a67434 * DAT_14377e194);
        lookDir = (pitchRotation * yawRotation) * lookDir;
        NiPoint3A prod = (headRotation * worldRotation) * lookDir;
        {
            __declspec(align(16)) NiPoint3A target;
            target = prod;
            target += lookAt;
            spLookTarget->SetLocationOnReference(target);
        }
    }
}
