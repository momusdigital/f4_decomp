#include "f4_common.h"
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>
using namespace DirectX;
// src: PC_PDB_2019 0x142835090

struct NiTransform {
    XMFLOAT4A r0, r1, r2, r3;
};

extern "C" const XMVECTORI32 DirectX_g_XMMask3;
extern "C" const XMVECTORF32 DirectX_g_XMIdentityR3;
namespace BSShaderUtil {
XMMATRIX GetXMFromNiNoAdjust(const NiTransform& kNi);
}

XMMATRIX BSShaderUtil::GetXMFromNiNoAdjust(const NiTransform& kNi)
{
    XMVECTOR t = XMLoadFloat4A(&kNi.r3);
    XMVECTOR s = XMVectorSplatW(t);
    return XMMATRIX(XMVectorMultiply(XMLoadFloat4A(&kNi.r0), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r1), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r2), s), XMVectorOrInt(XMVectorAndInt(DirectX_g_XMMask3, t), DirectX_g_XMIdentityR3));
}

