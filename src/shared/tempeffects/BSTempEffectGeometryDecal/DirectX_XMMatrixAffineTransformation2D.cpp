#include "f4_common.h"
#include <dxgiformat.h>
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#define XMMatrixAffineTransformation2D XMMatrixAffineTransformation2D_header
#include <DirectXMath.h>
#undef XMMatrixAffineTransformation2D

// src: PC_PDB_2019 0x140733ff0
// src: DirectXMath (Windows 8 SDK) DirectXMathMatrix.inl, XMMatrixAffineTransformation2D (MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORI32 DirectX_g_XMSelect1100;   // g_XMSelect1100
extern const XMVECTORI32 DirectX_g_XMMaskX;   // g_XMMaskX
extern const XMVECTORI32 DirectX_g_XMMaskY;   // g_XMMaskY
extern const XMVECTORI32 DirectX_g_XMMaskZ;   // g_XMMaskZ
extern const XMVECTORF32 DirectX_g_XMIdentityR3;   // g_XMIdentityR3
extern const XMVECTORF32 DirectX_g_XMOne;   // g_XMOne
extern const XMVECTORF32 DirectX_g_XMIdentityR2;   // g_XMIdentityR2
extern const XMVECTORF32 DirectX_g_XMNegateX;   // g_XMNegateX

static inline XMMATRIX ScalingFromVector(FXMVECTOR Scale)
{
    XMMATRIX M;
    M.r[0] = _mm_and_ps(Scale, DirectX_g_XMMaskX);
    M.r[1] = _mm_and_ps(Scale, DirectX_g_XMMaskY);
    M.r[2] = _mm_and_ps(Scale, DirectX_g_XMMaskZ);
    M.r[3] = DirectX_g_XMIdentityR3.v;
    return M;
}

static inline XMMATRIX RotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
    M.r[1] = vCos;
    M.r[2] = DirectX_g_XMIdentityR2.v;
    M.r[3] = DirectX_g_XMIdentityR3.v;
    return M;
}

namespace DirectX
{

XMMATRIX XMMatrixAffineTransformation2D(FXMVECTOR Scaling, FXMVECTOR RotationOrigin, float Rotation, FXMVECTOR Translation)
{
    XMVECTOR VScaling        = XMVectorSelect(DirectX_g_XMOne.v, Scaling, DirectX_g_XMSelect1100.v);
    XMMATRIX MScaling        = ScalingFromVector(VScaling);
    XMVECTOR VRotationOrigin = XMVectorSelect(DirectX_g_XMSelect1100.v, RotationOrigin, DirectX_g_XMSelect1100.v);
    XMMATRIX MRotation       = RotationZ(Rotation);
    XMVECTOR VTranslation    = XMVectorSelect(DirectX_g_XMSelect1100.v, Translation, DirectX_g_XMSelect1100.v);

    XMMATRIX M;
    M      = MScaling;
    M.r[3] = XMVectorSubtract(M.r[3], VRotationOrigin);
    M      = XMMatrixMultiply(M, MRotation);
    M.r[3] = XMVectorAdd(M.r[3], VRotationOrigin);
    M.r[3] = XMVectorAdd(M.r[3], VTranslation);
    return M;
}

}
