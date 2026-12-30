#define NDEBUG
#include "f4_common.h"
#define XMMatrixRotationX XMMatrixRotationX_sdk
#include <DirectXMath.h>
#undef XMMatrixRotationX
// g_XMIdentityR0, g_XMIdentityR3, g_XMNegateY
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMIdentityR0;
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMIdentityR3;
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMNegateY;
namespace DirectX {
XMMATRIX XMMatrixRotationX (float Angle);
// src: PC_PDB_2019 0x1403dead0
XMMATRIX XMMatrixRotationX
(
    float Angle
)
{
    float    SinAngle;
    float    CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    // x = 0,y = cos,z = sin, w = 0
    vCos = _mm_shuffle_ps(vCos,vSin,_MM_SHUFFLE(3,0,0,3));
    XMMATRIX M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    // x = 0,y = sin,z = cos, w = 0
    vCos = XM_PERMUTE_PS(vCos,_MM_SHUFFLE(3,1,2,0));
    // x = 0,y = -sin,z = cos, w = 0
    vCos = _mm_mul_ps(vCos,DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}
}
