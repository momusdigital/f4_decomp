#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>

using namespace DirectX;

extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 0x14055a5e0
void NiMatrix3::MultiplyTranspose(const NiPoint3A& arSrc, NiPoint3A& arDest) const
{
    XMVECTOR v = _mm_load_ps(&arSrc.x);
    XMMATRIX m(_mm_load_ps(&m_pEntry[0].v.x), _mm_load_ps(&m_pEntry[1].v.x), _mm_load_ps(&m_pEntry[2].v.x), DirectX_g_XMIdentityR3);
    m = XMMatrixTranspose(m);

    NiPoint3A kResult = NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), m.r[1]));
    NiPoint3A kTemp = NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0)), m.r[0]));
    kResult += kTemp;
    kTemp = NiPoint3A(_mm_mul_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)), m.r[2]));
    kResult += kTemp;

    arDest = kResult;
}
