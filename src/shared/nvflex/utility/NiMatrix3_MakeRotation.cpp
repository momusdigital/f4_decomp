#define NDEBUG
#include <DirectXMath.h>
#include "f4_common.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"




extern const DirectX::XMVECTORI32 DirectX_g_XMInfinity;  // DirectX::g_XMInfinity
extern const DirectX::XMVECTORI32 DirectX_g_XMQNaN;  // DirectX::g_XMQNaN
extern const DirectX::XMVECTORI32 DirectX_g_XMMask3;  // DirectX::g_XMMask3

inline DirectX::XMVECTOR XMVector3Normalize_14027f2b0(DirectX::FXMVECTOR V)
{
    DirectX::XMVECTOR vLengthSq = _mm_mul_ps(V,V);
    DirectX::XMVECTOR vTemp = XM_PERMUTE_PS(vLengthSq,_MM_SHUFFLE(2,1,2,1));
    vLengthSq = _mm_add_ss(vLengthSq,vTemp);
    vTemp = XM_PERMUTE_PS(vTemp,_MM_SHUFFLE(1,1,1,1));
    vLengthSq = _mm_add_ss(vLengthSq,vTemp);
    vLengthSq = XM_PERMUTE_PS(vLengthSq,_MM_SHUFFLE(0,0,0,0));
    DirectX::XMVECTOR vResult = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZeroMask = _mm_setzero_ps();
    vZeroMask = _mm_cmpneq_ps(vZeroMask,vResult);
    vLengthSq = _mm_cmpneq_ps(vLengthSq,DirectX_g_XMInfinity);
    vResult = _mm_div_ps(V,vResult);
    vResult = _mm_and_ps(vResult,vZeroMask);
    DirectX::XMVECTOR vTemp1 = _mm_andnot_ps(vLengthSq,DirectX_g_XMQNaN);
    DirectX::XMVECTOR vTemp2 = _mm_and_ps(vResult,vLengthSq);
    vResult = _mm_or_ps(vTemp1,vTemp2);
    return vResult;
}

inline DirectX::XMMATRIX XMMatrixRotationNormal_14027f2b0(DirectX::FXMVECTOR NormalAxis, float Angle)
{
    float    fSinAngle;
    float    fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    DirectX::XMVECTOR C2 = _mm_set_ps1(1.0f - fCosAngle);
    DirectX::XMVECTOR C1 = _mm_set_ps1(fCosAngle);
    DirectX::XMVECTOR C0 = _mm_set_ps1(fSinAngle);

    DirectX::XMVECTOR N0 = XM_PERMUTE_PS(NormalAxis,_MM_SHUFFLE(3,0,2,1));
    DirectX::XMVECTOR N1 = XM_PERMUTE_PS(NormalAxis,_MM_SHUFFLE(3,1,0,2));

    DirectX::XMVECTOR V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    DirectX::XMVECTOR R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    DirectX::XMVECTOR R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    DirectX::XMVECTOR R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0,R2);

    V0 = _mm_and_ps(R0,DirectX_g_XMMask3);
    DirectX::XMVECTOR V1 = _mm_shuffle_ps(R1,R2,_MM_SHUFFLE(2,1,2,0));
    V1 = XM_PERMUTE_PS(V1,_MM_SHUFFLE(0,3,2,1));
    DirectX::XMVECTOR V2 = _mm_shuffle_ps(R1,R2,_MM_SHUFFLE(0,0,1,1));
    V2 = XM_PERMUTE_PS(V2,_MM_SHUFFLE(2,0,2,0));

    R2 = _mm_shuffle_ps(V0,V1,_MM_SHUFFLE(1,0,3,0));
    R2 = XM_PERMUTE_PS(R2,_MM_SHUFFLE(1,3,2,0));

    DirectX::XMMATRIX M;
    M.r[0] = R2;

    R2 = _mm_shuffle_ps(V0,V1,_MM_SHUFFLE(3,2,3,1));
    R2 = XM_PERMUTE_PS(R2,_MM_SHUFFLE(1,3,0,2));
    M.r[1] = R2;

    V2 = _mm_shuffle_ps(V2,V0,_MM_SHUFFLE(3,2,1,0));
    M.r[2] = V2;
    M.r[3] = DirectX::g_XMIdentityR3.v;
    return M;
}

inline DirectX::XMMATRIX XMMatrixRotationAxis_14027f2b0(DirectX::FXMVECTOR Axis, float Angle)
{
    DirectX::XMVECTOR Normal = XMVector3Normalize_14027f2b0(Axis);
    return XMMatrixRotationNormal_14027f2b0(Normal, Angle);
}

// src: PC_PDB_2019 0x14027f2b0
void NiMatrix3::MakeRotation(float fAngle, float x, float y, float z)
{
    DirectX::XMVECTORF32 va = { x, y, z, 0.0f };
    DirectX::XMMATRIX kRot = XMMatrixRotationAxis_14027f2b0(va, -fAngle);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[0], kRot.r[0]);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[1], kRot.r[1]);
    DirectX::XMStoreFloat4A((DirectX::XMFLOAT4A*)&m_pEntry[2], kRot.r[2]);
}
