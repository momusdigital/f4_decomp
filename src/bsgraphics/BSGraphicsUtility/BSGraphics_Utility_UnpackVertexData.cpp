#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <DirectXMath.h>
#include "shared/NiColorA.h"



namespace DirectX {
namespace PackedVector {
float XMConvertHalfToFloat(uint16_t value);
}
}

__declspec(align(16)) extern const float xmm_437f0000437f0000437f0000437f0000[4];   // 255.0f in every lane
extern const __m128 xmm_40000000400000004000000040000000;   // 2.0f in every lane
extern const __m128 xmm_3f8000003f8000003f8000003f800000;   // 1.0f in every lane
extern const float real_3b808081;    // 1/255

namespace BSGraphics {
namespace Utility {

// The descriptor stores the stride and optional attribute offsets in four-byte units.
// src: PC_PDB_2019 0x141d2a450
void UnpackVertexData(const unsigned char* apVertices, unsigned short auiIndex, unsigned __int64 auiVertexDesc,
                      NiPoint3& arPosition, NiPoint2& arTexCoord0, NiPoint2& arTexCoord1, NiPoint3& arNormal,
                      NiPoint3& arBinormal, NiPoint3& arTangent, NiColorA& arColor, NiColorA& arSkinBoneWeights,
                      unsigned char& arBoneIndex0, unsigned char& arBoneIndex1, unsigned char& arBoneIndex2,
                      unsigned char& arBoneIndex3)
{
    float fNormalW = 0.0f;
    unsigned int uiPacked;
    const unsigned int uiVertexStride = static_cast<unsigned int>(auiVertexDesc << 2) & 0x3C;
    unsigned __int64 uiVertexOffset = uiVertexStride * auiIndex;

    const unsigned char* pVertex = apVertices + auiIndex * uiVertexStride;
    __m128 vPosition = {
        DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(pVertex)),
        DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(pVertex + 2)),
        DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(pVertex + 4)),
        DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(pVertex + 6))
    };

    _mm_storel_epi64(reinterpret_cast<__m128i*>(&arPosition.x), _mm_castps_si128(vPosition));
    arPosition.z = _mm_cvtss_f32(_mm_shuffle_ps(vPosition, vPosition, _MM_SHUFFLE(2, 2, 2, 2)));

    const float fPositionW = DirectX::XMVectorGetW(vPosition);

    unsigned int uiTexCoord0Offset = static_cast<unsigned int>(auiVertexDesc >> 6) & 0x3C;
    if (uiTexCoord0Offset > 0)
    {
        unsigned __int64 uiTexCoord0 = uiVertexOffset + uiTexCoord0Offset;
        __m128 vTexCoord0 = {
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiTexCoord0)),
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiTexCoord0 + 2)),
            0.0f, 0.0f
        };
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&arTexCoord0.x), _mm_castps_si128(vTexCoord0));
    }

    unsigned int uiTexCoord1Offset = static_cast<unsigned int>(auiVertexDesc >> 10) & 0x3C;
    if (uiTexCoord1Offset > 0)
    {
        unsigned __int64 uiTexCoord1 = uiVertexOffset + uiTexCoord1Offset;
        __m128 vTexCoord1 = {
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiTexCoord1)),
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiTexCoord1 + 2)),
            0.0f, 0.0f
        };
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&arTexCoord1.x), _mm_castps_si128(vTexCoord1));
    }

    unsigned int uiNormalOffset = static_cast<unsigned int>(auiVertexDesc >> 14) & 0x3C;
    if (uiNormalOffset > 0)
    {
        uiPacked = *reinterpret_cast<const unsigned int*>(apVertices + uiVertexOffset + uiNormalOffset);
        const unsigned char* pBytes = reinterpret_cast<const unsigned char*>(&uiPacked);
        __m128 vNormal = _mm_div_ps(DirectX::g_XMOne.v, _mm_load_ps(xmm_437f0000437f0000437f0000437f0000));
        const __m128 vBytes = _mm_set_ps(static_cast<float>(pBytes[3]), static_cast<float>(pBytes[2]), static_cast<float>(pBytes[1]), static_cast<float>(pBytes[0]));
        vNormal = _mm_mul_ps(vNormal, vBytes);
        vNormal = _mm_mul_ps(vNormal, xmm_40000000400000004000000040000000);
        vNormal = _mm_sub_ps(vNormal, xmm_3f8000003f8000003f8000003f800000);
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&arNormal.x), _mm_castps_si128(vNormal));
        arNormal.z = _mm_cvtss_f32(_mm_shuffle_ps(vNormal, vNormal, _MM_SHUFFLE(2, 2, 2, 2)));
        fNormalW = _mm_cvtss_f32(_mm_shuffle_ps(vNormal, vNormal, _MM_SHUFFLE(3, 3, 3, 3)));
    }

    unsigned int uiBinormalOffset = static_cast<unsigned int>(auiVertexDesc >> 18) & 0x3C;
    if (uiBinormalOffset > 0)
    {
        uiPacked = *reinterpret_cast<const unsigned int*>(apVertices + uiVertexOffset + uiBinormalOffset);
        const unsigned char* pBytes = reinterpret_cast<const unsigned char*>(&uiPacked);
        __m128 vBinormal = _mm_div_ps(DirectX::g_XMOne.v, _mm_load_ps(xmm_437f0000437f0000437f0000437f0000));
        const __m128 vBytes = _mm_set_ps(static_cast<float>(pBytes[3]), static_cast<float>(pBytes[2]), static_cast<float>(pBytes[1]), static_cast<float>(pBytes[0]));
        vBinormal = _mm_mul_ps(vBinormal, vBytes);
        vBinormal = _mm_mul_ps(vBinormal, xmm_40000000400000004000000040000000);
        vBinormal = _mm_sub_ps(vBinormal, xmm_3f8000003f8000003f8000003f800000);
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&arBinormal.x), _mm_castps_si128(vBinormal));
        arBinormal.z = _mm_cvtss_f32(_mm_shuffle_ps(vBinormal, vBinormal, _MM_SHUFFLE(2, 2, 2, 2)));
        arTangent.x = fPositionW;
        arTangent.y = fNormalW;
        arTangent.z = _mm_cvtss_f32(_mm_shuffle_ps(vBinormal, vBinormal, _MM_SHUFFLE(3, 3, 3, 3)));
    }

    if (((auiVertexDesc >> 22) & 0x3C) > 0)
    {
        const float fColorScale = real_3b808081;
        const unsigned int uiColorOffset = static_cast<unsigned int>(auiVertexDesc >> 22) & 0x3C;
        const unsigned int uiColor = *reinterpret_cast<const unsigned int*>(apVertices + uiVertexOffset + uiColorOffset);
        arColor.r = static_cast<float>(uiColor & 0xFF) * fColorScale;
        arColor.g = static_cast<float>((uiColor >> 8) & 0xFF) * fColorScale;
        arColor.b = static_cast<float>((uiColor >> 16) & 0xFF) * fColorScale;
        arColor.a = static_cast<float>((uiColor >> 24) & 0xFF) * fColorScale;
    }

    unsigned int uiSkinOffset = static_cast<unsigned int>(auiVertexDesc >> 26) & 0x3C;
    if (uiSkinOffset > 0)
    {
        unsigned __int64 uiWeights = uiVertexOffset + uiSkinOffset;
        __m128 vSkinBoneWeights = {
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiWeights)),
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiWeights + 2)),
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiWeights + 4)),
            DirectX::PackedVector::XMConvertHalfToFloat(*reinterpret_cast<const uint16_t*>(apVertices + uiWeights + 6))
        };
        _mm_store_ps(&arSkinBoneWeights.r, vSkinBoneWeights);
        arBoneIndex0 = apVertices[uiWeights + 8];
        arBoneIndex1 = apVertices[uiWeights + 9];
        arBoneIndex2 = apVertices[uiWeights + 10];
        arBoneIndex3 = apVertices[uiWeights + 11];
    }
}

}
}
