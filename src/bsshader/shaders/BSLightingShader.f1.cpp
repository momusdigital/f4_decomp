// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include "NiPoint3A.h"

// @f4 0x1428a09f0  bsshader/shaders/BSLightingShader.cpp:100
namespace ns_GenerateProjectionMatrix {
using namespace DirectX;


class NiMatrix3
{
public:
    NiPoint3A entry[3]; // three aligned matrix rows
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const __m128 DirectX_g_XMIdentityR3; // g_XMIdentityR3 (0, 0, 0, 1)
extern const __m128 DirectX_g_XMNegIdentityR1; // g_XMNegIdentityR1 (0, -1, 0, 0)
extern const __m128 DirectX_g_XMIdentityR0; // g_XMIdentityR0 (1, 0, 0, 0)
extern const __m128 DirectX_g_XMIdentityR2; // g_XMIdentityR2 (0, 0, 1, 0)
extern const __m128 DirectX_g_XMMask3; // g_XMMask3 (x, y, z bits set, w clear)

class BSShaderUtil
{
public:
    // Same body as the game copy at 0x142835090.
    static XMMATRIX GetXMFromNiNoAdjust(const NiTransform& arTransform)
    {
        XMVECTOR vTranslateScale = _mm_load_ps(&arTransform.m_Translate.x);
        XMVECTOR vScale = XMVectorSplatW(vTranslateScale);
        return XMMATRIX(XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[0].x), vScale),
                        XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[1].x), vScale),
                        XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[2].x), vScale),
                        XMVectorOrInt(XMVectorAndInt(vTranslateScale, DirectX_g_XMMask3), DirectX_g_XMIdentityR3));
    }
};

namespace
{
    // src: PC_PDB_2019 0x1428a09f0
    void GenerateProjectionMatrix(const NiTransform& aObjectWorldTrans, XMMATRIX& arOutProjection, bool abModelSpace)
    {
        XMMATRIX kProjection(DirectX_g_XMNegIdentityR1, DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR2, DirectX_g_XMIdentityR3);
        if (abModelSpace)
        {
            arOutProjection = kProjection;
        }
        else
        {
            arOutProjection = BSShaderUtil::GetXMFromNiNoAdjust(aObjectWorldTrans);
            arOutProjection *= kProjection;
        }
    }
}
}   // namespace ns_GenerateProjectionMatrix
