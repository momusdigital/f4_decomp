#define NDEBUG 1
#include "f4_common.h"
#include <algorithm>
#include <dxgiformat.h>
#define XMConvertVectorIntToFloat XMConvertVectorIntToFloat_hdr
#define XMConvertVectorUIntToFloat XMConvertVectorUIntToFloat_hdr
#define XMLoadFloat XMLoadFloat_hdr
#define XMLoadFloat2 XMLoadFloat2_hdr
#define XMLoadFloat3 XMLoadFloat3_hdr
#define XMLoadInt XMLoadInt_hdr
#define XMLoadSInt2 XMLoadSInt2_hdr
#define XMLoadSInt3 XMLoadSInt3_hdr
#define XMLoadSInt4 XMLoadSInt4_hdr
#define XMLoadUInt2 XMLoadUInt2_hdr
#define XMLoadUInt3 XMLoadUInt3_hdr
#define XMLoadUInt4 XMLoadUInt4_hdr
#define XMVectorMultiply XMVectorMultiply_hdr
#define XMVectorSelect XMVectorSelect_hdr
#define XMVectorSet XMVectorSet_hdr
#define XMLoadByte2 XMLoadByte2_hdr
#define XMLoadByte4 XMLoadByte4_hdr
#define XMLoadByteN4 XMLoadByteN4_hdr
#define XMLoadHalf2 XMLoadHalf2_hdr
#define XMLoadHalf4 XMLoadHalf4_hdr
#define XMLoadShort2 XMLoadShort2_hdr
#define XMLoadShort4 XMLoadShort4_hdr
#define XMLoadShortN2 XMLoadShortN2_hdr
#define XMLoadShortN4 XMLoadShortN4_hdr
#define XMLoadU555 XMLoadU555_hdr
#define XMLoadU565 XMLoadU565_hdr
#define XMLoadUByte2 XMLoadUByte2_hdr
#define XMLoadUByte4 XMLoadUByte4_hdr
#define XMLoadUByteN2 XMLoadUByteN2_hdr
#define XMLoadUByteN4 XMLoadUByteN4_hdr
#define XMLoadUDec4 XMLoadUDec4_hdr
#define XMLoadUDecN4 XMLoadUDecN4_hdr
#define XMLoadUShort2 XMLoadUShort2_hdr
#define XMLoadUShort4 XMLoadUShort4_hdr
#define XMLoadUShortN2 XMLoadUShortN2_hdr
#define XMLoadUShortN4 XMLoadUShortN4_hdr
#define XMVectorPermute XMVectorPermute_hdr
#define PermuteHelper PermuteHelper_hdr
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#undef XMConvertVectorIntToFloat
#undef XMConvertVectorUIntToFloat
#undef XMLoadFloat
#undef XMLoadFloat2
#undef XMLoadFloat3
#undef XMLoadInt
#undef XMLoadSInt2
#undef XMLoadSInt3
#undef XMLoadSInt4
#undef XMLoadUInt2
#undef XMLoadUInt3
#undef XMLoadUInt4
#undef XMVectorMultiply
#undef XMVectorSelect
#undef XMVectorSet
#undef XMLoadByte2
#undef XMLoadByte4
#undef XMLoadByteN4
#undef XMLoadHalf2
#undef XMLoadHalf4
#undef XMLoadShort2
#undef XMLoadShort4
#undef XMLoadShortN2
#undef XMLoadShortN4
#undef XMLoadU555
#undef XMLoadU565
#undef XMLoadUByte2
#undef XMLoadUByte4
#undef XMLoadUByteN2
#undef XMLoadUByteN4
#undef XMLoadUDec4
#undef XMLoadUDecN4
#undef XMLoadUShort2
#undef XMLoadUShort4
#undef XMLoadUShortN2
#undef XMLoadUShortN4
#undef XMVectorPermute
#undef PermuteHelper

// src: PC_PDB_2019 0x141d40d30
// src: DirectXTex jan2013 DirectXTexConvert.cpp
// src: Windows SDK 8.0 DirectXMath.h, DirectXMathConvert.inl, DirectXMathVector.inl, DirectXPackedVector.inl

using namespace DirectX;
using namespace DirectX::PackedVector;

extern const XMVECTORF32 DirectX_g_XMIdentityR3;
extern const XMVECTORI32 DirectX_g_XMSelect1110;
extern const XMVECTORI32 DirectX_g_XMMaskX16Y16Z16W16;
extern const XMVECTORI32 DirectX_g_XMFlipX16Y16Z16W16;
extern const XMVECTORF32 DirectX_g_XMFixX16Y16Z16W16;
extern const XMVECTORF32 DirectX_g_XMFixupY16W16;
extern const XMVECTORI32 DirectX_g_XMNegativeZero;
extern const XMVECTORF32 DirectX_g_XMNegativeOne;
extern const XMVECTORI32 DirectX_g_XMSelect1100;
extern const XMVECTORF32 DirectX_g_XMFixUnsigned;
extern const XMVECTORI32 DirectX_g_XMMaskX16Y16;
extern const XMVECTORI32 DirectX_g_XMFlipX16Y16;
extern const XMVECTORF32 DirectX_g_XMFixX16Y16;
extern const XMVECTORF32 DirectX_g_XMNormalizeX16Y16;
extern const XMVECTORF32 DirectX_g_XMNormalizeX16Y16Z16W16;
extern const XMVECTORI32 DirectX_g_XMSelect1000;
extern const XMVECTORF32 DirectX_g_XMFixupY16;
extern const XMVECTORI32 DirectX_g_XMFlipY;
extern const XMVECTORI32 DirectX_g_XMFlipW;
extern const XMVECTORI32 DirectX_g_XMFlipZW;
extern const XMVECTORI32 DirectX_g_XMMaskDec4;
extern const XMVECTORF32 DirectX_g_XMAddUDec4;
extern const XMVECTORF32 DirectX_g_XMMulDec4;
extern const XMVECTORI32 DirectX_g_XMMaskByte4;
extern const XMVECTORI32 DirectX_g_XMXorByte4;
extern const XMVECTORF32 DirectX_g_XMAddByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShortN2_FixupY16;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShortN2_FixaddY16;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShort2_FixaddY16;
extern const XMVECTORI32 DirectX_PackedVector_XMLoadU565_U565And;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadU565_U565Mul;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShortN4_FixupY16W16;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShortN4_FixaddY16W16;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUShort4_FixaddY16W16;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUDecN4_UDecN4Mul;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUByteN4_LoadUByteN4Mul;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadUByte4_LoadUByte4Mul;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadByteN4_LoadByteN4Mul;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadByte4_LoadByte4Mul;
extern const XMVECTORI32 DirectX_PackedVector_XMLoadU555_U555And;
extern const XMVECTORF32 DirectX_PackedVector_XMLoadU555_U555Mul;
extern XMVECTORF32 s_Scale_DirectXTexConvert;
extern XMVECTORF32 s_Scale_DirectXTexConvert_DirectX_LoadScanline;

namespace DirectX
{


inline XMVECTOR XMConvertVectorIntToFloat
(
    FXMVECTOR    VInt,
    uint32_t     DivExponent
)
{
    XMVECTOR vResult = _mm_cvtepi32_ps(_mm_castps_si128(VInt));
    uint32_t uScale = 0x3F800000U - (DivExponent << 23);
    __m128i vScale = _mm_set1_epi32(uScale);
    vResult = _mm_mul_ps(vResult,_mm_castsi128_ps(vScale));
    return vResult;
}

inline XMVECTOR XMConvertVectorUIntToFloat
(
    FXMVECTOR     VUInt,
    uint32_t      DivExponent
)
{
    XMVECTOR vMask = _mm_and_ps(VUInt,DirectX_g_XMNegativeZero);
    XMVECTOR vResult = _mm_xor_ps(VUInt,vMask);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask),31);
    vMask = _mm_and_ps(_mm_castsi128_ps(iMask),DirectX_g_XMFixUnsigned);
    vResult = _mm_add_ps(vResult,vMask);
    uint32_t uScale = 0x3F800000U - (DivExponent << 23);
    iMask = _mm_set1_epi32(uScale);
    vResult = _mm_mul_ps(vResult,_mm_castsi128_ps(iMask));
    return vResult;
}

inline XMVECTOR XMLoadFloat(const float* pSource)
{
    return _mm_load_ss( pSource );
}

inline XMVECTOR XMLoadFloat2
(
    const XMFLOAT2* pSource
)
{
    __m128 x = _mm_load_ss( &pSource->x );
    __m128 y = _mm_load_ss( &pSource->y );
    return _mm_unpacklo_ps( x, y );
}

inline XMVECTOR XMLoadFloat3
(
    const XMFLOAT3* pSource
)
{
    __m128 x = _mm_load_ss( &pSource->x );
    __m128 y = _mm_load_ss( &pSource->y );
    __m128 z = _mm_load_ss( &pSource->z );
    __m128 xy = _mm_unpacklo_ps( x, y );
    return _mm_movelh_ps( xy, z );
}

inline XMVECTOR XMLoadInt(const uint32_t* pSource)
{
    return _mm_load_ss( reinterpret_cast<const float*>(pSource) );
}

inline XMVECTOR XMLoadSInt2
(
    const XMINT2* pSource
)
{
    __m128 x = _mm_load_ss( reinterpret_cast<const float*>(&pSource->x) );
    __m128 y = _mm_load_ss( reinterpret_cast<const float*>(&pSource->y) );
    __m128 V = _mm_unpacklo_ps( x, y );
    return _mm_cvtepi32_ps(_mm_castps_si128(V));
}

inline XMVECTOR XMLoadSInt3
(
    const XMINT3* pSource
)
{
    __m128 x = _mm_load_ss( reinterpret_cast<const float*>(&pSource->x) );
    __m128 y = _mm_load_ss( reinterpret_cast<const float*>(&pSource->y) );
    __m128 z = _mm_load_ss( reinterpret_cast<const float*>(&pSource->z) );
    __m128 xy = _mm_unpacklo_ps( x, y );
    __m128 V = _mm_movelh_ps( xy, z );
    return _mm_cvtepi32_ps(_mm_castps_si128(V));
}

inline XMVECTOR XMLoadSInt4
(
    const XMINT4* pSource
)
{
    __m128i V = _mm_loadu_si128( reinterpret_cast<const __m128i*>(pSource) );
    return _mm_cvtepi32_ps(V);
}

inline XMVECTOR XMLoadUInt2
(
    const XMUINT2* pSource
)
{
    __m128 x = _mm_load_ss( reinterpret_cast<const float*>(&pSource->x) );
    __m128 y = _mm_load_ss( reinterpret_cast<const float*>(&pSource->y) );
    __m128 V = _mm_unpacklo_ps( x, y );
    XMVECTOR vMask = _mm_and_ps(V,DirectX_g_XMNegativeZero);
    XMVECTOR vResult = _mm_xor_ps(V,vMask);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask),31);
    vMask = _mm_and_ps(_mm_castsi128_ps(iMask),DirectX_g_XMFixUnsigned);
    vResult = _mm_add_ps(vResult,vMask);
    return vResult;
}

inline XMVECTOR XMLoadUInt3
(
    const XMUINT3* pSource
)
{
    __m128 x = _mm_load_ss( reinterpret_cast<const float*>(&pSource->x) );
    __m128 y = _mm_load_ss( reinterpret_cast<const float*>(&pSource->y) );
    __m128 z = _mm_load_ss( reinterpret_cast<const float*>(&pSource->z) );
    __m128 xy = _mm_unpacklo_ps( x, y );
    __m128 V = _mm_movelh_ps( xy, z );
    XMVECTOR vMask = _mm_and_ps(V,DirectX_g_XMNegativeZero);
    XMVECTOR vResult = _mm_xor_ps(V,vMask);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask),31);
    vMask = _mm_and_ps(_mm_castsi128_ps(iMask),DirectX_g_XMFixUnsigned);
    vResult = _mm_add_ps(vResult,vMask);
    return vResult;
}

inline XMVECTOR XMLoadUInt4
(
    const XMUINT4* pSource
)
{
    __m128i V = _mm_loadu_si128( reinterpret_cast<const __m128i*>(pSource) );
    XMVECTOR vMask = _mm_and_ps(_mm_castsi128_ps(V),DirectX_g_XMNegativeZero);
    XMVECTOR vResult = _mm_xor_ps(_mm_castsi128_ps(V),vMask);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    __m128i iMask = _mm_srai_epi32(_mm_castps_si128(vMask),31);
    vMask = _mm_and_ps(_mm_castsi128_ps(iMask),DirectX_g_XMFixUnsigned);
    vResult = _mm_add_ps(vResult,vMask);
    return vResult;
}

inline XMVECTOR XMVectorMultiply
(
    FXMVECTOR V1,
    FXMVECTOR V2
)
{
    return _mm_mul_ps( V1, V2 );
}

inline XMVECTOR XMVectorSelect
(
    FXMVECTOR V1,
    FXMVECTOR V2,
    FXMVECTOR Control
)
{
    XMVECTOR vTemp1 = _mm_andnot_ps(Control,V1);
    XMVECTOR vTemp2 = _mm_and_ps(V2,Control);
    return _mm_or_ps(vTemp1,vTemp2);
}

inline XMVECTOR XMVectorSet
(
    float x,
    float y,
    float z,
    float w
)
{
    return _mm_set_ps( w, z, y, x );
}

namespace PackedVector
{

inline XMVECTOR XMLoadByte2
(
    const XMBYTE2* pSource
)
{
    XMVECTORF32 vResult = {
        (float)pSource->x,
        (float)pSource->y,
        0.0f,
        0.0f
    };
    return vResult.v;
}

inline XMVECTOR XMLoadByte4
(
    const XMBYTE4* pSource
)
{
    XMVECTOR vTemp = _mm_load1_ps(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskByte4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMXorByte4);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddByte4);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadByte4_LoadByte4Mul);
    return vTemp;
}

inline XMVECTOR XMLoadByteN4
(
    const XMBYTEN4* pSource
)
{
    XMVECTOR vTemp = _mm_load1_ps(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskByte4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMXorByte4);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddByte4);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadByteN4_LoadByteN4Mul);
    return _mm_max_ps( vTemp, DirectX_g_XMNegativeOne );
}

inline XMVECTOR XMLoadHalf2
(
    const XMHALF2* pSource
)
{
    XMVECTORF32 vResult = {
        XMConvertHalfToFloat(pSource->x),
        XMConvertHalfToFloat(pSource->y),
        0.0f,
        0.0f
    };
    return vResult.v;
}

inline XMVECTOR XMLoadHalf4
(
    const XMHALF4* pSource
)
{
    XMVECTORF32 vResult = {
        XMConvertHalfToFloat(pSource->x),
        XMConvertHalfToFloat(pSource->y),
        XMConvertHalfToFloat(pSource->z),
        XMConvertHalfToFloat(pSource->w)
    };
    return vResult.v;
}

inline XMVECTOR XMLoadShort2
(
    const XMSHORT2* pSource
)
{
    __m128 vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskX16Y16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipX16Y16);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMFixX16Y16);
    return _mm_mul_ps(vTemp,DirectX_g_XMFixupY16);
}

inline XMVECTOR XMLoadShort4
(
    const XMSHORT4* pSource
)
{
    __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double *>(&pSource->x));
    __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd),DirectX_g_XMMaskX16Y16Z16W16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipX16Y16Z16W16);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMFixX16Y16Z16W16);
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMFixupY16W16);
    return _mm_shuffle_ps(vTemp,vTemp,_MM_SHUFFLE(3,1,2,0));
}

inline XMVECTOR XMLoadShortN2
(
    const XMSHORTN2* pSource
)
{
    __m128 vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskX16Y16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipX16Y16);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMFixX16Y16);
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMNormalizeX16Y16);
    return _mm_max_ps( vTemp, DirectX_g_XMNegativeOne );
}

inline XMVECTOR XMLoadShortN4
(
    const XMSHORTN4* pSource
)
{
    __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double *>(&pSource->x));
    __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd),DirectX_g_XMMaskX16Y16Z16W16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipX16Y16Z16W16);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMFixX16Y16Z16W16);
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMNormalizeX16Y16Z16W16);
    vTemp = _mm_shuffle_ps(vTemp,vTemp,_MM_SHUFFLE(3,1,2,0));
    return _mm_max_ps( vTemp, DirectX_g_XMNegativeOne );
}

inline XMVECTOR XMLoadU555
(
     const XMU555* pSource
)
{
    XMVECTOR vResult = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->v));
    vResult = _mm_and_ps(vResult,DirectX_PackedVector_XMLoadU555_U555And);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMLoadU555_U555Mul);
    return vResult;
}

inline XMVECTOR XMLoadU565
(
    const XMU565* pSource
)
{
    XMVECTOR vResult = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->v));
    vResult = _mm_and_ps(vResult,DirectX_PackedVector_XMLoadU565_U565And);
    vResult = _mm_cvtepi32_ps(_mm_castps_si128(vResult));
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMLoadU565_U565Mul);
    return vResult;
}

inline XMVECTOR XMLoadUByte2
(
    const XMUBYTE2* pSource
)
{
    XMVECTORF32 vResult = {
        (float)pSource->x,
        (float)pSource->y,
        0.0f,
        0.0f
    };
    return vResult.v;
}

inline XMVECTOR XMLoadUByte4
(
    const XMUBYTE4* pSource
)
{
    XMVECTOR vTemp = _mm_load1_ps(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskByte4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddUDec4);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadUByte4_LoadUByte4Mul);
    return vTemp;
}

inline XMVECTOR XMLoadUByteN2
(
    const XMUBYTEN2* pSource
)
{
    XMVECTORF32 vResult = {
        (float)pSource->x * (1.0f/255.0f),
        (float)pSource->y * (1.0f/255.0f),
        0.0f,
        0.0f
    };
    return vResult.v;
}

inline XMVECTOR XMLoadUByteN4
(
    const XMUBYTEN4* pSource
)
{
    XMVECTOR vTemp = _mm_load1_ps(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskByte4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddUDec4);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadUByteN4_LoadUByteN4Mul);
    return vTemp;
}

inline XMVECTOR XMLoadUDec4
(
    const XMUDEC4* pSource
)
{
    XMVECTOR vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->v));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskDec4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddUDec4);
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMMulDec4);
    return vTemp;
}

inline XMVECTOR XMLoadUDecN4
(
    const XMUDECN4* pSource
)
{
    XMVECTOR vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->v));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskDec4);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_g_XMAddUDec4);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadUDecN4_UDecN4Mul);
    return vTemp;
}

inline XMVECTOR XMLoadUShort2
(
    const XMUSHORT2* pSource
)
{
    __m128 vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskX16Y16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipY);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMFixupY16);
    vTemp = _mm_add_ps(vTemp,DirectX_PackedVector_XMLoadUShort2_FixaddY16);
    return vTemp;
}

inline XMVECTOR XMLoadUShort4
(
    const XMUSHORT4* pSource
)
{
    __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double *>(&pSource->x));
    __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd),DirectX_g_XMMaskX16Y16Z16W16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipZW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_mul_ps(vTemp,DirectX_g_XMFixupY16W16);
    vTemp = _mm_add_ps(vTemp,DirectX_PackedVector_XMLoadUShort4_FixaddY16W16);
    return _mm_shuffle_ps(vTemp,vTemp,_MM_SHUFFLE(3,1,2,0));
}

inline XMVECTOR XMLoadUShortN2
(
    const XMUSHORTN2* pSource
)
{
    __m128 vTemp = _mm_load_ps1(reinterpret_cast<const float *>(&pSource->x));
    vTemp = _mm_and_ps(vTemp,DirectX_g_XMMaskX16Y16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipY);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_PackedVector_XMLoadUShortN2_FixaddY16);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadUShortN2_FixupY16);
    return vTemp;
}

inline XMVECTOR XMLoadUShortN4
(
    const XMUSHORTN4* pSource
)
{
    __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double *>(&pSource->x));
    __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd),DirectX_g_XMMaskX16Y16Z16W16);
    vTemp = _mm_xor_ps(vTemp,DirectX_g_XMFlipZW);
    vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
    vTemp = _mm_add_ps(vTemp,DirectX_PackedVector_XMLoadUShortN4_FixaddY16W16);
    vTemp = _mm_mul_ps(vTemp,DirectX_PackedVector_XMLoadUShortN4_FixupY16W16);
    return _mm_shuffle_ps(vTemp,vTemp,_MM_SHUFFLE(3,1,2,0));
}

}

bool _LoadScanline(XMVECTOR* pDestination, size_t count, const void* pSource, size_t size, DXGI_FORMAT format)
{
    XMVECTOR* __restrict dPtr = pDestination;
    if ( !dPtr )
        return false;
    const XMVECTOR* ePtr = pDestination + count;
    switch( format )
    {
    case DXGI_FORMAT_R32G32B32A32_FLOAT:
        {
            size_t msize = (size > (sizeof(XMVECTOR)*count)) ? (sizeof(XMVECTOR)*count) : size;
            memcpy_s( dPtr, sizeof(XMVECTOR)*count, pSource, msize );
        }
        return true;
    case DXGI_FORMAT_R32G32B32A32_UINT:
                if (size >= sizeof(XMUINT4))
        {
            const XMUINT4* __restrict sPtr = reinterpret_cast<const XMUINT4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUInt4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32B32A32_SINT:
                if (size >= sizeof(XMINT4))
        {
            const XMINT4* __restrict sPtr = reinterpret_cast<const XMINT4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadSInt4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32B32_FLOAT:
                if (size >= sizeof(XMFLOAT3))
        {
            const XMFLOAT3* __restrict sPtr = reinterpret_cast<const XMFLOAT3*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3))
            {
                XMVECTOR v = XMLoadFloat3(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32B32_UINT:
                if (size >= sizeof(XMUINT3))
        {
            const XMUINT3* __restrict sPtr = reinterpret_cast<const XMUINT3*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT3))
            {
                XMVECTOR v = XMLoadUInt3(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32B32_SINT:
                if (size >= sizeof(XMINT3))
        {
            const XMINT3* __restrict sPtr = reinterpret_cast<const XMINT3*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT3))
            {
                XMVECTOR v = XMLoadSInt3(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16B16A16_FLOAT:
                if (size >= sizeof(XMHALF4))
        {
            const XMHALF4* __restrict sPtr = reinterpret_cast<const XMHALF4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMHALF4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadHalf4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16B16A16_UNORM:
                if (size >= sizeof(XMUSHORTN4))
        {
            const XMUSHORTN4* __restrict sPtr = reinterpret_cast<const XMUSHORTN4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORTN4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUShortN4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16B16A16_UINT:
                if (size >= sizeof(XMUSHORT4))
        {
            const XMUSHORT4* __restrict sPtr = reinterpret_cast<const XMUSHORT4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORT4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUShort4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16B16A16_SNORM:
                if (size >= sizeof(XMSHORTN4))
        {
            const XMSHORTN4* __restrict sPtr = reinterpret_cast<const XMSHORTN4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORTN4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadShortN4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16B16A16_SINT:
                if (size >= sizeof(XMSHORT4))
        {
            const XMSHORT4* __restrict sPtr = reinterpret_cast<const XMSHORT4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORT4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadShort4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32_FLOAT:
                if (size >= sizeof(XMFLOAT2))
        {
            const XMFLOAT2* __restrict sPtr = reinterpret_cast<const XMFLOAT2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT2))
            {
                XMVECTOR v = XMLoadFloat2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32_UINT:
                if (size >= sizeof(XMUINT2))
        {
            const XMUINT2* __restrict sPtr = reinterpret_cast<const XMUINT2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT2))
            {
                XMVECTOR v = XMLoadUInt2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32G32_SINT:
                if (size >= sizeof(XMINT2))
        {
            const XMINT2* __restrict sPtr = reinterpret_cast<const XMINT2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT2))
            {
                XMVECTOR v = XMLoadSInt2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
        if ( size >= (sizeof(float)+sizeof(uint32_t)) )
        {
            const float * sPtr = reinterpret_cast<const float*>(pSource);
            for( size_t icount = 0; icount < size; icount += (sizeof(float)+sizeof(uint32_t)) )
            {
                const uint8_t* ps8 = reinterpret_cast<const uint8_t*>( &sPtr[1] );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( sPtr[0], static_cast<float>( *ps8 ), 0.f, 1.f );
                sPtr += 2;
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R10G10B10A2_UNORM:
    case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
                if (size >= sizeof(XMUDECN4))
        {
            const XMUDECN4* __restrict sPtr = reinterpret_cast<const XMUDECN4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUDECN4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUDecN4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R10G10B10A2_UINT:
                if (size >= sizeof(XMUDEC4))
        {
            const XMUDEC4* __restrict sPtr = reinterpret_cast<const XMUDEC4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUDEC4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUDec4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R11G11B10_FLOAT:
                if (size >= sizeof(XMFLOAT3PK))
        {
            const XMFLOAT3PK* __restrict sPtr = reinterpret_cast<const XMFLOAT3PK*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3PK))
            {
                XMVECTOR v = XMLoadFloat3PK(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
                if (size >= sizeof(XMUBYTEN4))
        {
            const XMUBYTEN4* __restrict sPtr = reinterpret_cast<const XMUBYTEN4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUByteN4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8B8A8_UINT:
                if (size >= sizeof(XMUBYTE4))
        {
            const XMUBYTE4* __restrict sPtr = reinterpret_cast<const XMUBYTE4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTE4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadUByte4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8B8A8_SNORM:
                if (size >= sizeof(XMBYTEN4))
        {
            const XMBYTEN4* __restrict sPtr = reinterpret_cast<const XMBYTEN4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTEN4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadByteN4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8B8A8_SINT:
                if (size >= sizeof(XMBYTE4))
        {
            const XMBYTE4* __restrict sPtr = reinterpret_cast<const XMBYTE4*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTE4))
            {
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMLoadByte4(sPtr++);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16_FLOAT:
                if (size >= sizeof(XMHALF2))
        {
            const XMHALF2* __restrict sPtr = reinterpret_cast<const XMHALF2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMHALF2))
            {
                XMVECTOR v = XMLoadHalf2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16_UNORM:
                if (size >= sizeof(XMUSHORTN2))
        {
            const XMUSHORTN2* __restrict sPtr = reinterpret_cast<const XMUSHORTN2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORTN2))
            {
                XMVECTOR v = XMLoadUShortN2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16_UINT:
                if (size >= sizeof(XMUSHORT2))
        {
            const XMUSHORT2* __restrict sPtr = reinterpret_cast<const XMUSHORT2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORT2))
            {
                XMVECTOR v = XMLoadUShort2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16_SNORM:
                if (size >= sizeof(XMSHORTN2))
        {
            const XMSHORTN2* __restrict sPtr = reinterpret_cast<const XMSHORTN2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORTN2))
            {
                XMVECTOR v = XMLoadShortN2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16G16_SINT:
                if (size >= sizeof(XMSHORT2))
        {
            const XMSHORT2* __restrict sPtr = reinterpret_cast<const XMSHORT2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORT2))
            {
                XMVECTOR v = XMLoadShort2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_D32_FLOAT:
    case DXGI_FORMAT_R32_FLOAT:
        if ( size >= sizeof(float) )
        {
            const float* __restrict sPtr = reinterpret_cast<const float*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(float) )
            {
                XMVECTOR v = XMLoadFloat( sPtr++ );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1000 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32_UINT:
        if ( size >= sizeof(uint32_t) )
        {
            const uint32_t* __restrict sPtr = reinterpret_cast<const uint32_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint32_t) )
            {
                XMVECTOR v = XMLoadInt( sPtr++ );
                v = XMConvertVectorUIntToFloat( v, 0 );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1000 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R32_SINT:
        if ( size >= sizeof(int32_t) )
        {
            const int32_t * __restrict sPtr = reinterpret_cast<const int32_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(int32_t) )
            {
                XMVECTOR v = XMLoadInt( reinterpret_cast<const uint32_t*> (sPtr++) );
                v = XMConvertVectorIntToFloat( v, 0 );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1000 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_D24_UNORM_S8_UINT:
        if ( size >= sizeof(uint32_t) )
        {
            const uint32_t * sPtr = reinterpret_cast<const uint32_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint32_t) )
            {
                float d = static_cast<float>( *sPtr & 0xFFFFFF ) / 16777215.f;
                float s = static_cast<float>( ( *sPtr & 0xFF000000 ) >> 24 );
                ++sPtr;
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( d, s, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8_UNORM:
                if (size >= sizeof(XMUBYTEN2))
        {
            const XMUBYTEN2* __restrict sPtr = reinterpret_cast<const XMUBYTEN2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN2))
            {
                XMVECTOR v = XMLoadUByteN2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8_UINT:
                if (size >= sizeof(XMUBYTE2))
        {
            const XMUBYTE2* __restrict sPtr = reinterpret_cast<const XMUBYTE2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTE2))
            {
                XMVECTOR v = XMLoadUByte2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8_SNORM:
                if (size >= sizeof(XMBYTEN2))
        {
            const XMBYTEN2* __restrict sPtr = reinterpret_cast<const XMBYTEN2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTEN2))
            {
                XMVECTOR v = XMLoadByteN2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8_SINT:
                if (size >= sizeof(XMBYTE2))
        {
            const XMBYTE2* __restrict sPtr = reinterpret_cast<const XMBYTE2*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTE2))
            {
                XMVECTOR v = XMLoadByte2(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1100);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16_FLOAT:
        if ( size >= sizeof(HALF) )
        {
            const HALF * __restrict sPtr = reinterpret_cast<const HALF*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(HALF) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( XMConvertHalfToFloat(*sPtr++), 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_D16_UNORM:
    case DXGI_FORMAT_R16_UNORM:
        if ( size >= sizeof(uint16_t) )
        {
            const uint16_t* __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint16_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++) / 65535.f, 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16_UINT:
        if ( size >= sizeof(uint16_t) )
        {
            const uint16_t * __restrict sPtr = reinterpret_cast<const uint16_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint16_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++), 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16_SNORM:
        if ( size >= sizeof(int16_t) )
        {
            const int16_t * __restrict sPtr = reinterpret_cast<const int16_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(int16_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++) / 32767.f, 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R16_SINT:
        if ( size >= sizeof(int16_t) )
        {
            const int16_t * __restrict sPtr = reinterpret_cast<const int16_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(int16_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++), 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            const uint8_t * __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++) / 255.f, 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8_UINT:
        if ( size >= sizeof(uint8_t) )
        {
            const uint8_t * __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++), 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8_SNORM:
        if ( size >= sizeof(char) )
        {
            const char * __restrict sPtr = reinterpret_cast<const char*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(char) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++) / 127.f, 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8_SINT:
        if ( size >= sizeof(char) )
        {
            const char * __restrict sPtr = reinterpret_cast<const char*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(char) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( static_cast<float>(*sPtr++), 0.f, 0.f, 1.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_A8_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            const uint8_t * __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSet( 0.f, 0.f, 0.f, static_cast<float>(*sPtr++) / 255.f );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R1_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            const uint8_t * __restrict sPtr = reinterpret_cast<const uint8_t*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                for( size_t bcount = 0; bcount < 8; ++bcount )
                {
                    if ( dPtr >= ePtr ) break;
                    *(dPtr++) = XMVectorSet( (((*sPtr >> bcount) & 0x1) ? 1.f : 0.f), 0.f, 0.f, 1.f );
                }
                ++sPtr;
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R9G9B9E5_SHAREDEXP:
                if (size >= sizeof(XMFLOAT3SE))
        {
            const XMFLOAT3SE* __restrict sPtr = reinterpret_cast<const XMFLOAT3SE*>(pSource);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3SE))
            {
                XMVECTOR v = XMLoadFloat3SE(sPtr++);
                if (dPtr >= ePtr) break;
                *(dPtr++) = XMVectorSelect(DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110);
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            const XMUBYTEN4* __restrict sPtr = reinterpret_cast<const XMUBYTEN4*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                XMVECTOR v = XMLoadUByteN4( sPtr++ );
                XMVECTOR v1 = XMVectorSwizzle<0, 3, 2, 1>( v );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110 );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v1, DirectX_g_XMSelect1110 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            const XMUBYTEN4* __restrict sPtr = reinterpret_cast<const XMUBYTEN4*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                XMVECTOR v = XMLoadUByteN4( sPtr++ );
                XMVECTOR v0 = XMVectorSwizzle<1, 0, 3, 2>( v );
                XMVECTOR v1 = XMVectorSwizzle<1, 2, 3, 0>( v );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v0, DirectX_g_XMSelect1110 );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v1, DirectX_g_XMSelect1110 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_B5G6R5_UNORM:
        if ( size >= sizeof(XMU565) )
        {
            const XMU565 * __restrict sPtr = reinterpret_cast<const XMU565*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMU565) )
            {
                XMVECTOR v = XMLoadU565( sPtr++ );
                v = XMVectorMultiply( v, s_Scale_DirectXTexConvert );
                v = XMVectorSwizzle<2, 1, 0, 3>( v );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110 );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_B5G5R5A1_UNORM:
        if ( size >= sizeof(XMU555) )
        {
            const XMU555 * __restrict sPtr = reinterpret_cast<const XMU555*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMU555) )
            {
                XMVECTOR v = XMLoadU555( sPtr++ );
                v = XMVectorMultiply( v, s_Scale_DirectXTexConvert_DirectX_LoadScanline );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSwizzle<2, 1, 0, 3>( v );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            const XMUBYTEN4* __restrict sPtr = reinterpret_cast<const XMUBYTEN4*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                XMVECTOR v = XMLoadUByteN4( sPtr++ );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSwizzle<2, 1, 0, 3>( v );
            }
            return true;
        }
        return false;
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            const XMUBYTEN4* __restrict sPtr = reinterpret_cast<const XMUBYTEN4*>(pSource);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                XMVECTOR v = XMLoadUByteN4( sPtr++ );
                v = XMVectorSwizzle<2, 1, 0, 3>( v );
                if ( dPtr >= ePtr ) break;
                *(dPtr++) = XMVectorSelect( DirectX_g_XMIdentityR3, v, DirectX_g_XMSelect1110 );
            }
            return true;
        }
        return false;
    default:
        return false;
    }
}

}
