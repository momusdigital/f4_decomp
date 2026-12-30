#include "f4_common.h"
#include <dxgiformat.h>
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>

// src: PC_PDB_2019 0x141b92840 (NiMatrix3::FromEulerAnglesZXY)
// src: fnv_decomp (CC0) nimatrix3.cpp NiMatrix3::FromEulerAnglesZXY (structure)
// src: DirectXMath (Windows 8 SDK) XMMatrixRotationX/Y/Z, XMMatrixMultiply (MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DirectX_g_XMIdentityR0;   // g_XMIdentityR0
extern const XMVECTORF32 DirectX_g_XMIdentityR1;   // g_XMIdentityR1
extern const XMVECTORF32 DirectX_g_XMIdentityR2;   // g_XMIdentityR2
extern const XMVECTORF32 DirectX_g_XMIdentityR3;   // g_XMIdentityR3
extern const XMVECTORF32 DirectX_g_XMNegateX;   // g_XMNegateX
extern const XMVECTORF32 DirectX_g_XMNegateY;   // g_XMNegateY
extern const XMVECTORF32 DirectX_g_XMNegateZ;   // g_XMNegateZ

class NiMatrix3 {
public:
    XMVECTOR row[3];
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
};

static inline XMMATRIX RotX(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0;
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3,0,0,3));
    M.r[1] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,1,2,0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}

static inline XMMATRIX RotY(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    XMMATRIX M;
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3,0,3,0));
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    vSin = XM_PERMUTE_PS(vSin, _MM_SHUFFLE(3,0,1,2));
    vSin = _mm_mul_ps(vSin, DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}

static inline XMMATRIX RotZ(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2;
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}

void NiMatrix3::FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle)
{
    XMMATRIX kX = RotX(-fXAngle);
    XMMATRIX kY = RotY(-fYAngle);
    XMMATRIX kZ = RotZ(-fZAngle);
    XMMATRIX kM = XMMatrixMultiply(kY, kX);
    kM = XMMatrixMultiply(kM, kZ);
    row[0] = kM.r[0];
    row[1] = kM.r[1];
    row[2] = kM.r[2];
}
