#define NDEBUG
#include "f4_common.h"
#define XMMatrixRotationY XMMatrixRotationY_sdk
#include <DirectXMath.h>
#undef XMMatrixRotationY
// g_XMIdentityR1, g_XMIdentityR3, g_XMNegateZ
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMIdentityR1;
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMIdentityR3;
extern "C" const DirectX::XMVECTORF32 DirectX_g_XMNegateZ;
namespace DirectX {
XMMATRIX XMMatrixRotationY (float Angle);
// src: PC_PDB_2019 0x1402c0860
XMMATRIX XMMatrixRotationY
(
    float Angle
)
{
    float    SinAngle;
    float    CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    // x = sin,y = 0,z = cos, w = 0
    vSin = _mm_shuffle_ps(vSin,vCos,_MM_SHUFFLE(3,0,3,0));
    XMMATRIX M;
    M.r[2] = vSin;
    M.r[1] = DirectX_g_XMIdentityR1;
    // x = cos,y = 0,z = sin, w = 0
    vSin = XM_PERMUTE_PS(vSin,_MM_SHUFFLE(3,0,1,2));
    // x = cos,y = 0,z = -sin, w = 0
    vSin = _mm_mul_ps(vSin,DirectX_g_XMNegateZ);
    M.r[0] = vSin;
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}
}
