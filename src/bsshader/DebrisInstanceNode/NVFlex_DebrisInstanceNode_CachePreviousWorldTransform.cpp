#include "f4_common.h"
// Note: NDEBUG states the unit's release build; the pack omits it (library L0787).
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>

// src: PC_PDB_2019 0x142834ed0
using namespace DirectX;

struct NiTransform {
    XMFLOAT4A r0, r1, r2, r3;
};
struct NiAVObject {
    char pad[0x70];
    NiTransform m_kWorld;
    char pad2[0x10];
    NiTransform m_kPreviousWorld;
};

extern "C" const XMVECTORI32 DirectX_g_XMMask3;
extern "C" const XMVECTORF32 DirectX_g_XMIdentityR3;

namespace NVFlex {
struct DebrisData {
    float transform[12];
    float previousTransform[12];
};
struct DebrisInstanceNode {
    char pad[0x148];
    NiAVObject* m_geom;
    DebrisData m_data;
    void CachePreviousWorldTransform();
};
}

static inline XMMATRIX GetXMFromNiNoAdjust(const NiTransform& kNi)
{
    XMVECTOR t = XMLoadFloat4A(&kNi.r3);
    XMVECTOR s = XMVectorSplatW(t);
    return XMMATRIX(XMVectorMultiply(XMLoadFloat4A(&kNi.r0), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r1), s), XMVectorMultiply(XMLoadFloat4A(&kNi.r2), s), XMVectorOrInt(XMVectorAndInt(DirectX_g_XMMask3, t), DirectX_g_XMIdentityR3));
}

void NVFlex::DebrisInstanceNode::CachePreviousWorldTransform()
{
    XMFLOAT4X4A transform;
    XMStoreFloat4x4A(&transform, XMMatrixTranspose(GetXMFromNiNoAdjust(m_geom->m_kPreviousWorld)));
    const unsigned __int64* s = reinterpret_cast<const unsigned __int64*>(&transform);
    unsigned __int64* d = reinterpret_cast<unsigned __int64*>(m_data.previousTransform);
    int n = 6;
    while (n--)
        *d++ = *s++;
}
