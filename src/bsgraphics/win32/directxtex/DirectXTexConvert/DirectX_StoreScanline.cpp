#define NDEBUG 1
#include "f4_common.h"
#include <algorithm>
#include <dxgiformat.h>
#define XMConvertVectorFloatToInt XMConvertVectorFloatToInt_hdr
#define XMConvertVectorFloatToUInt XMConvertVectorFloatToUInt_hdr
#define XMVectorRound XMVectorRound_hdr
#define XMVectorClamp XMVectorClamp_hdr
#define XMStoreFloat4A XMStoreFloat4A_hdr
#define XMVectorMultiply XMVectorMultiply_hdr
#define XMStoreFloat XMStoreFloat_hdr
#define XMStoreFloat2 XMStoreFloat2_hdr
#define XMStoreFloat3 XMStoreFloat3_hdr
#define XMStoreFloat4 XMStoreFloat4_hdr
#define XMVectorGetY XMVectorGetY_hdr
#define XMVectorGetX XMVectorGetX_hdr
#define XMStoreInt XMStoreInt_hdr
#define XMStoreSInt2 XMStoreSInt2_hdr
#define XMStoreSInt3 XMStoreSInt3_hdr
#define XMStoreSInt4 XMStoreSInt4_hdr
#define XMVectorZero XMVectorZero_hdr
#define XMVectorSaturate XMVectorSaturate_hdr
#define XMVectorMultiplyAdd XMVectorMultiplyAdd_hdr
#define XMVectorTruncate XMVectorTruncate_hdr
#define XMStoreUInt2 XMStoreUInt2_hdr
#define XMStoreUInt3 XMStoreUInt3_hdr
#define XMStoreUInt4 XMStoreUInt4_hdr
#define XMVectorGetW XMVectorGetW_hdr
#define XMVectorPermute XMVectorPermute_hdr
#define XMVectorSelect XMVectorSelect_hdr
#define XMVectorSplatY XMVectorSplatY_hdr
#define XMStoreByte2 XMStoreByte2_hdr
#define XMStoreByte4 XMStoreByte4_hdr
#define XMStoreByteN2 XMStoreByteN2_hdr
#define XMStoreByteN4 XMStoreByteN4_hdr
#define XMStoreHalf2 XMStoreHalf2_hdr
#define XMStoreHalf4 XMStoreHalf4_hdr
#define XMStoreShort2 XMStoreShort2_hdr
#define XMStoreShort4 XMStoreShort4_hdr
#define XMStoreShortN2 XMStoreShortN2_hdr
#define XMStoreShortN4 XMStoreShortN4_hdr
#define XMStoreU555 XMStoreU555_hdr
#define XMStoreU565 XMStoreU565_hdr
#define XMStoreUByte2 XMStoreUByte2_hdr
#define XMStoreUByte4 XMStoreUByte4_hdr
#define XMStoreUByteN2 XMStoreUByteN2_hdr
#define XMStoreUByteN4 XMStoreUByteN4_hdr
#define XMStoreUDec4 XMStoreUDec4_hdr
#define XMStoreUDecN4 XMStoreUDecN4_hdr
#define XMStoreUShort2 XMStoreUShort2_hdr
#define XMStoreUShort4 XMStoreUShort4_hdr
#define XMStoreUShortN2 XMStoreUShortN2_hdr
#define XMStoreUShortN4 XMStoreUShortN4_hdr
#define XMVectorPermute XMVectorPermute_hdr
#define PermuteHelper PermuteHelper_hdr
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#undef XMConvertVectorFloatToInt
#undef XMConvertVectorFloatToUInt
#undef XMVectorRound
#undef XMVectorClamp
#undef XMStoreFloat4A
#undef XMVectorMultiply
#undef XMStoreFloat
#undef XMStoreFloat2
#undef XMStoreFloat3
#undef XMStoreFloat4
#undef XMVectorGetY
#undef XMVectorGetX
#undef XMStoreInt
#undef XMStoreSInt2
#undef XMStoreSInt3
#undef XMStoreSInt4
#undef XMVectorZero
#undef XMVectorSaturate
#undef XMVectorMultiplyAdd
#undef XMVectorTruncate
#undef XMStoreUInt2
#undef XMStoreUInt3
#undef XMStoreUInt4
#undef XMVectorGetW
#undef XMVectorPermute
#undef XMVectorSelect
#undef XMVectorSplatY
#undef XMStoreByte2
#undef XMStoreByte4
#undef XMStoreByteN2
#undef XMStoreByteN4
#undef XMStoreHalf2
#undef XMStoreHalf4
#undef XMStoreShort2
#undef XMStoreShort4
#undef XMStoreShortN2
#undef XMStoreShortN4
#undef XMStoreU555
#undef XMStoreU565
#undef XMStoreUByte2
#undef XMStoreUByte4
#undef XMStoreUByteN2
#undef XMStoreUByteN4
#undef XMStoreUDec4
#undef XMStoreUDecN4
#undef XMStoreUShort2
#undef XMStoreUShort4
#undef XMStoreUShortN2
#undef XMStoreUShortN4
#undef XMVectorPermute
#undef PermuteHelper

// src: PC_PDB_2019 0x141d42770
// src: DirectXTex jan2013 DirectXTexConvert.cpp
// src: Windows SDK 8.0 DirectXMath.h, DirectXMathConvert.inl, DirectXMathVector.inl, DirectXPackedVector.inl

using namespace DirectX;
using namespace DirectX::PackedVector;

extern const XMVECTORF32 DirectX_g_XMIdentityR3;
extern const XMVECTORF32 DirectX_g_XMOne;
extern const XMVECTORF32 DirectX_g_XMZero;
extern const XMVECTORI32 DirectX_g_XMSelect1110;
extern const XMVECTORI32 DirectX_g_XMNegativeZero;
extern const XMVECTORF32 DirectX_g_XMNegativeOne;
extern const XMVECTORI32 DirectX_g_XMAbsMask;
extern const XMVECTORF32 DirectX_g_XMNoFraction;
extern const XMVECTORF32 DirectX_g_XMOneHalf;
extern const XMVECTORF32 DirectX_g_XMMaxInt;
extern const XMVECTORF32 DirectX_g_XMMaxUInt;
extern const XMVECTORF32 DirectX_g_XMUnsignedFix;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShortN2_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShort2_Min;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShort2_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUShortN2_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUShort2_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByteN2_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByte2_Min;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByte2_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUByteN2_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUByte2_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreU565_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShortN4_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShort4_Min;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreShort4_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUShortN4_Scale;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUShort4_Max;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUDecN4_ScaleUDecN4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreUDecN4_MaskUDecN4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUDec4_MaxUDec4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUDec4_ScaleUDec4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreUDec4_MaskUDec4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUByte4_MaxUByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreUByte4_ScaleUByte4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreUByte4_MaskUByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByteN4_ScaleByteN4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreByteN4_MaskByteN4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByte4_MinByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByte4_MaxByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreByte4_ScaleByte4;
extern const XMVECTORI32 DirectX_PackedVector_XMStoreByte4_MaskByte4;
extern const XMVECTORF32 DirectX_PackedVector_XMStoreU555_Max;
extern const XMVECTORF32 clamp_DirectXTexConvert;
extern const XMVECTORU32 DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask;
extern XMVECTORI32 select1101;
extern XMVECTORF32 s_Scale_DirectXTexConvert_DirectX_StoreScanline;
extern XMVECTORF32 s_Scale_DirectXTexConvert_4;

namespace DirectX
{

namespace Internal
{
    template<uint32_t Shuffle, bool WhichX, bool WhichY, bool WhichZ, bool WhichW> struct PermuteHelper
    {
        static XMVECTOR Permute(FXMVECTOR v1, FXMVECTOR v2)
        {


            XMVECTOR shuffled1 = _mm_shuffle_ps(v1, v1, Shuffle);
            XMVECTOR shuffled2 = _mm_shuffle_ps(v2, v2, Shuffle);

            XMVECTOR masked1 = _mm_andnot_ps(DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask, shuffled1);
            XMVECTOR masked2 = _mm_and_ps(DirectX_Internal_PermuteHelper_198_0_0_0_1_Permute_selectMask, shuffled2);

            return _mm_or_ps(masked1, masked2);
        }
    };

    template<uint32_t Shuffle> struct PermuteHelper<Shuffle, false, false, false, false>
    {
        static XMVECTOR Permute(FXMVECTOR v1, FXMVECTOR v2) { return _mm_shuffle_ps(v1, v1, Shuffle); }
    };

    template<uint32_t Shuffle> struct PermuteHelper<Shuffle, true, true, true, true>
    {
        static XMVECTOR Permute(FXMVECTOR v1, FXMVECTOR v2) { return _mm_shuffle_ps(v2, v2, Shuffle); }
    };

    template<uint32_t Shuffle> struct PermuteHelper<Shuffle, false, false, true, true>
    {
        static XMVECTOR Permute(FXMVECTOR v1, FXMVECTOR v2) { return _mm_shuffle_ps(v1, v2, Shuffle); }
    };

    template<uint32_t Shuffle> struct PermuteHelper<Shuffle, true, true, false, false>
    {
        static XMVECTOR Permute(FXMVECTOR v1, FXMVECTOR v2) { return _mm_shuffle_ps(v2, v1, Shuffle); }
    };
}

template<uint32_t PermuteX, uint32_t PermuteY, uint32_t PermuteZ, uint32_t PermuteW>
inline XMVECTOR XMVectorPermute(FXMVECTOR V1, FXMVECTOR V2)
{
    const uint32_t Shuffle = _MM_SHUFFLE(PermuteW & 3, PermuteZ & 3, PermuteY & 3, PermuteX & 3);

    const bool WhichX = PermuteX > 3;
    const bool WhichY = PermuteY > 3;
    const bool WhichZ = PermuteZ > 3;
    const bool WhichW = PermuteW > 3;

    return Internal::PermuteHelper<Shuffle, WhichX, WhichY, WhichZ, WhichW>::Permute(V1, V2);
}

inline XMVECTOR XMConvertVectorFloatToInt
(
    FXMVECTOR    VFloat,
    uint32_t     MulExponent
)
{
    XMVECTOR vResult = _mm_set_ps1((float)(1U << MulExponent));
    vResult = _mm_mul_ps(vResult,VFloat);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult,DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResult = _mm_and_ps(vOverflow,DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow,_mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow,vResult);
    return vOverflow;
}

inline XMVECTOR XMConvertVectorFloatToUInt
(
    FXMVECTOR     VFloat,
    uint32_t      MulExponent
)
{
    XMVECTOR vResult = _mm_set_ps1(static_cast<float>(1U << MulExponent));
    vResult = _mm_mul_ps(vResult,VFloat);
    vResult = _mm_max_ps(vResult,DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult,DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult,vValue);
    vValue = _mm_and_ps(vValue,vMask);
    vResult = _mm_sub_ps(vResult,vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask,DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti),vMask);
    vResult = _mm_or_ps(vResult,vOverflow);
    return vResult;
}

inline XMVECTOR XMVectorRound
(
    FXMVECTOR V
)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V),DirectX_g_XMAbsMask);
    vTest = _mm_cmplt_epi32(vTest,DirectX_g_XMNoFraction);
    __m128i vInt = _mm_cvtps_epi32(V);
    XMVECTOR vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult,reinterpret_cast<const XMVECTOR *>(&vTest)[0]);
    vTest = _mm_andnot_si128(vTest,_mm_castps_si128(V));
    vResult = _mm_or_ps(vResult,reinterpret_cast<const XMVECTOR *>(&vTest)[0]);
    return vResult;
}

inline XMVECTOR XMVectorClamp
(
    FXMVECTOR V,
    FXMVECTOR Min,
    FXMVECTOR Max
)
{
    XMVECTOR vResult;
    vResult = _mm_max_ps(Min,V);
    vResult = _mm_min_ps(vResult,Max);
    return vResult;
}

inline void XMStoreFloat4A
(
    XMFLOAT4A*   pDestination,
    FXMVECTOR     V
)
{
    _mm_store_ps( &pDestination->x, V );
}

inline XMVECTOR XMVectorMultiply
(
    FXMVECTOR V1,
    FXMVECTOR V2
)
{
    return _mm_mul_ps( V1, V2 );
}

inline void XMStoreFloat
(
    float*    pDestination,
    FXMVECTOR V
)
{
    _mm_store_ss( pDestination, V );
}

inline void XMStoreFloat2
(
    XMFLOAT2* pDestination,
    FXMVECTOR  V
)
{
    XMVECTOR T = _mm_shuffle_ps(V,V,_MM_SHUFFLE( 1, 1, 1, 1 ));
    _mm_store_ss( &pDestination->x, V );
    _mm_store_ss( &pDestination->y, T );
}

inline void XMStoreFloat3
(
    XMFLOAT3* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR T1 = _mm_shuffle_ps(V,V,_MM_SHUFFLE(1,1,1,1));
    XMVECTOR T2 = _mm_shuffle_ps(V,V,_MM_SHUFFLE(2,2,2,2));
    _mm_store_ss( &pDestination->x, V );
    _mm_store_ss( &pDestination->y, T1 );
    _mm_store_ss( &pDestination->z, T2 );
}

inline void XMStoreFloat4
(
    XMFLOAT4* pDestination,
    FXMVECTOR  V
)
{
    _mm_storeu_ps( &pDestination->x, V );
}

inline float XMVectorGetY(FXMVECTOR V)
{
    XMVECTOR vTemp = _mm_shuffle_ps(V,V,_MM_SHUFFLE(1,1,1,1));
    return _mm_cvtss_f32(vTemp);
}

inline float XMVectorGetX(FXMVECTOR V)
{
    return _mm_cvtss_f32(V);
}

inline void XMStoreInt
(
    uint32_t*    pDestination,
    FXMVECTOR V
)
{
    _mm_store_ss( reinterpret_cast<float*>(pDestination), V );
}

inline void XMStoreSInt2
(
    XMINT2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vOverflow = _mm_cmpgt_ps(V,DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(V);
    XMVECTOR vResult = _mm_and_ps(vOverflow,DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow,_mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow,vResult);
    XMVECTOR T = _mm_shuffle_ps(vOverflow,vOverflow,_MM_SHUFFLE( 1, 1, 1, 1 ));
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->x), vOverflow );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->y), T );
}

inline void XMStoreSInt3
(
    XMINT3* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vOverflow = _mm_cmpgt_ps(V,DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(V);
    XMVECTOR vResult = _mm_and_ps(vOverflow,DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow,_mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow,vResult);
    XMVECTOR T1 = _mm_shuffle_ps(vOverflow,vOverflow,_MM_SHUFFLE(1,1,1,1));
    XMVECTOR T2 = _mm_shuffle_ps(vOverflow,vOverflow,_MM_SHUFFLE(2,2,2,2));
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->x), vOverflow );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->y), T1 );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->z), T2 );
}

inline void XMStoreSInt4
(
    XMINT4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vOverflow = _mm_cmpgt_ps(V,DirectX_g_XMMaxInt);
    __m128i vResulti = _mm_cvttps_epi32(V);
    XMVECTOR vResult = _mm_and_ps(vOverflow,DirectX_g_XMAbsMask);
    vOverflow = _mm_andnot_ps(vOverflow,_mm_castsi128_ps(vResulti));
    vOverflow = _mm_or_ps(vOverflow,vResult);
    _mm_storeu_si128( reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(vOverflow) );
}

inline XMVECTOR XMVectorZero()
{
    return _mm_setzero_ps();
}

inline XMVECTOR XMVectorSaturate
(
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    return _mm_min_ps(vResult,DirectX_g_XMOne);
}

inline XMVECTOR XMVectorMultiplyAdd
(
    FXMVECTOR V1,
    FXMVECTOR V2,
    FXMVECTOR V3
)
{
    XMVECTOR vResult = _mm_mul_ps( V1, V2 );
    return _mm_add_ps(vResult, V3 );
}

inline XMVECTOR XMVectorTruncate
(
    FXMVECTOR V
)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V),DirectX_g_XMAbsMask);
    vTest = _mm_cmplt_epi32(vTest,DirectX_g_XMNoFraction);
    __m128i vInt = _mm_cvttps_epi32(V);
    XMVECTOR vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult,reinterpret_cast<const XMVECTOR *>(&vTest)[0]);
    vTest = _mm_andnot_si128(vTest,_mm_castps_si128(V));
    vResult = _mm_or_ps(vResult,reinterpret_cast<const XMVECTOR *>(&vTest)[0]);
    return vResult;
}

inline void XMStoreUInt2
(
    XMUINT2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult,DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult,vValue);
    vValue = _mm_and_ps(vValue,vMask);
    vResult = _mm_sub_ps(vResult,vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask,DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti),vMask);
    vResult = _mm_or_ps(vResult,vOverflow);
    XMVECTOR T = _mm_shuffle_ps(vResult,vResult,_MM_SHUFFLE( 1, 1, 1, 1 ));
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->x), vResult );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->y), T );
}

inline void XMStoreUInt3
(
    XMUINT3* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult,DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult,vValue);
    vValue = _mm_and_ps(vValue,vMask);
    vResult = _mm_sub_ps(vResult,vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask,DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti),vMask);
    vResult = _mm_or_ps(vResult,vOverflow);
    XMVECTOR T1 = _mm_shuffle_ps(vResult,vResult,_MM_SHUFFLE(1,1,1,1));
    XMVECTOR T2 = _mm_shuffle_ps(vResult,vResult,_MM_SHUFFLE(2,2,2,2));
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->x), vResult );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->y), T1 );
    _mm_store_ss( reinterpret_cast<float*>(&pDestination->z), T2 );
}

inline void XMStoreUInt4
(
    XMUINT4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    XMVECTOR vOverflow = _mm_cmpgt_ps(vResult,DirectX_g_XMMaxUInt);
    XMVECTOR vValue = DirectX_g_XMUnsignedFix;
    XMVECTOR vMask = _mm_cmpge_ps(vResult,vValue);
    vValue = _mm_and_ps(vValue,vMask);
    vResult = _mm_sub_ps(vResult,vValue);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vMask = _mm_and_ps(vMask,DirectX_g_XMNegativeZero);
    vResult = _mm_xor_ps(_mm_castsi128_ps(vResulti),vMask);
    vResult = _mm_or_ps(vResult,vOverflow);
    _mm_storeu_si128( reinterpret_cast<__m128i*>(pDestination), _mm_castps_si128(vResult) );
}

inline float XMVectorGetW(FXMVECTOR V)
{
    XMVECTOR vTemp = _mm_shuffle_ps(V,V,_MM_SHUFFLE(3,3,3,3));
    return _mm_cvtss_f32(vTemp);
}

inline XMVECTOR XMVectorPermute
(
    FXMVECTOR V1,
    FXMVECTOR V2,
    uint32_t PermuteX,
    uint32_t PermuteY,
    uint32_t PermuteZ,
    uint32_t PermuteW
)
{
    _Analysis_assume_( PermuteX <= 7 && PermuteY <= 7 && PermuteZ <= 7 && PermuteW <= 7 );
    const uint32_t *aPtr[2];
    aPtr[0] = (const uint32_t* )(&V1);
    aPtr[1] = (const uint32_t* )(&V2);
    XMVECTOR Result;
    uint32_t *pWork = (uint32_t*)(&Result);
    const uint32_t i0 = PermuteX & 3;
    const uint32_t vi0 = PermuteX >> 2;
    pWork[0] = aPtr[vi0][i0];
    const uint32_t i1 = PermuteY & 3;
    const uint32_t vi1 = PermuteY >> 2;
    pWork[1] = aPtr[vi1][i1];
    const uint32_t i2 = PermuteZ & 3;
    const uint32_t vi2 = PermuteZ >> 2;
    pWork[2] = aPtr[vi2][i2];
    const uint32_t i3 = PermuteW & 3;
    const uint32_t vi3 = PermuteW >> 2;
    pWork[3] = aPtr[vi3][i3];
    return Result;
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

inline XMVECTOR XMVectorSplatY
(
    FXMVECTOR V
)
{
    return _mm_shuffle_ps(V,V,_MM_SHUFFLE(1, 1, 1, 1));
}

namespace PackedVector
{

inline void XMStoreByte2
(
    XMBYTE2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR N = XMVectorClamp(V, DirectX_PackedVector_XMStoreByte2_Min, DirectX_PackedVector_XMStoreByte2_Max);
    N = XMVectorRound(N);
    XMFLOAT4A tmp;
    XMStoreFloat4A( &tmp, N );
    pDestination->x = (int8_t)tmp.x;
    pDestination->y = (int8_t)tmp.y;
}

inline void XMStoreByte4
(
    XMBYTE4*  pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_PackedVector_XMStoreByte4_MinByte4);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreByte4_MaxByte4);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreByte4_ScaleByte4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreByte4_MaskByte4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreByteN2
(
    XMBYTEN2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR N = XMVectorClamp(V, DirectX_g_XMNegativeOne.v, DirectX_g_XMOne.v);
    N = XMVectorMultiply(N, DirectX_PackedVector_XMStoreByteN2_Scale.v);
    N = XMVectorRound(N);
    XMFLOAT4A tmp;
    XMStoreFloat4A( &tmp, N );
    pDestination->x = (int8_t)tmp.x;
    pDestination->y = (int8_t)tmp.y;
}

inline void XMStoreByteN4
(
    XMBYTEN4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMNegativeOne);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreByteN4_ScaleByteN4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreByteN4_MaskByteN4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreHalf2
(
    XMHALF2* pDestination,
    FXMVECTOR V
)
{
    pDestination->x = XMConvertFloatToHalf(XMVectorGetX(V));
    pDestination->y = XMConvertFloatToHalf(XMVectorGetY(V));
}

inline void XMStoreHalf4
(
    XMHALF4* pDestination,
    FXMVECTOR V
)
{
    XMFLOAT4A t;
    XMStoreFloat4A(&t, V );
    pDestination->x = XMConvertFloatToHalf(t.x);
    pDestination->y = XMConvertFloatToHalf(t.y);
    pDestination->z = XMConvertFloatToHalf(t.z);
    pDestination->w = XMConvertFloatToHalf(t.w);
}

inline void XMStoreShort2
(
    XMSHORT2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_PackedVector_XMStoreShort2_Min);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreShort2_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    vInt = _mm_packs_epi32(vInt,vInt);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->x),_mm_castsi128_ps(vInt));
}

inline void XMStoreShort4
(
    XMSHORT4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_PackedVector_XMStoreShort4_Min);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreShort4_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    vInt = _mm_packs_epi32(vInt,vInt);
    _mm_store_sd(reinterpret_cast<double *>(&pDestination->x),_mm_castsi128_pd(vInt));
}

inline void XMStoreShortN2
(
    XMSHORTN2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMNegativeOne);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreShortN2_Scale);
    __m128i vResulti = _mm_cvtps_epi32(vResult);
    vResulti = _mm_packs_epi32(vResulti,vResulti);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->x),_mm_castsi128_ps(vResulti));
}

inline void XMStoreShortN4
(
    XMSHORTN4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMNegativeOne);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreShortN4_Scale);
    __m128i vResulti = _mm_cvtps_epi32(vResult);
    vResulti = _mm_packs_epi32(vResulti,vResulti);
    _mm_store_sd(reinterpret_cast<double *>(&pDestination->x),_mm_castsi128_pd(vResulti));
}

inline void XMStoreU555
(
     XMU555* pDestination,
     FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreU555_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    uint16_t x = static_cast<uint16_t>(_mm_extract_epi16(vInt,0));
    uint16_t y = static_cast<uint16_t>(_mm_extract_epi16(vInt,2));
    uint16_t z = static_cast<uint16_t>(_mm_extract_epi16(vInt,4));
    uint16_t w = static_cast<uint16_t>(_mm_extract_epi16(vInt,6));
    pDestination->v = ((w) ? 0x8000 : 0) |
                      ((z & 0x1F) << 10) |
                      ((y & 0x1F) << 5) |
                      ((x & 0x1F));
}

inline void XMStoreU565
(
    XMU565* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreU565_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    uint16_t x = static_cast<uint16_t>(_mm_extract_epi16(vInt,0));
    uint16_t y = static_cast<uint16_t>(_mm_extract_epi16(vInt,2));
    uint16_t z = static_cast<uint16_t>(_mm_extract_epi16(vInt,4));
    pDestination->v = ((z & 0x1F) << 11) |
                      ((y & 0x3F) << 5) |
                      ((x & 0x1F));
}

inline void XMStoreUByte2
(
    XMUBYTE2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR N = XMVectorClamp(V, XMVectorZero(), DirectX_PackedVector_XMStoreUByte2_Max);
    N = XMVectorRound(N);
    XMFLOAT4A tmp;
    XMStoreFloat4A( &tmp, N );
    pDestination->x = (uint8_t)tmp.x;
    pDestination->y = (uint8_t)tmp.y;
}

inline void XMStoreUByte4
(
    XMUBYTE4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreUByte4_MaxUByte4);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUByte4_ScaleUByte4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreUByte4_MaskUByte4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti2 = _mm_add_epi32(vResulti2,vResulti2);
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreUByteN2
(
    XMUBYTEN2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR N = XMVectorSaturate(V);
    N = XMVectorMultiplyAdd(N, DirectX_PackedVector_XMStoreUByteN2_Scale.v, DirectX_g_XMOneHalf.v);
    N = XMVectorTruncate(N);
    XMFLOAT4A tmp;
    XMStoreFloat4A( &tmp, N );
    pDestination->x = (uint8_t)tmp.x;
    pDestination->y = (uint8_t)tmp.y;
}

inline void XMStoreUByteN4
(
    XMUBYTEN4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti2 = _mm_add_epi32(vResulti2,vResulti2);
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreUDec4
(
    XMUDEC4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreUDec4_MaxUDec4);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUDec4_ScaleUDec4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreUDec4_MaskUDec4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti2 = _mm_add_epi32(vResulti2,vResulti2);
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreUDecN4
(
    XMUDECN4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUDecN4_ScaleUDecN4);
    __m128i vResulti = _mm_cvttps_epi32(vResult);
    vResulti = _mm_and_si128(vResulti,DirectX_PackedVector_XMStoreUDecN4_MaskUDecN4);
    __m128i vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(3,2,3,2));
    vResulti = _mm_or_si128(vResulti,vResulti2);
    vResulti2 = _mm_shuffle_epi32(vResulti,_MM_SHUFFLE(1,1,1,1));
    vResulti2 = _mm_add_epi32(vResulti2,vResulti2);
    vResulti = _mm_or_si128(vResulti,vResulti2);
    _mm_store_ss(reinterpret_cast<float *>(&pDestination->v),_mm_castsi128_ps(vResulti));
}

inline void XMStoreUShort2
(
    XMUSHORT2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreUShort2_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    pDestination->x = static_cast<int16_t>(_mm_extract_epi16(vInt,0));
    pDestination->y = static_cast<int16_t>(_mm_extract_epi16(vInt,2));
}

inline void XMStoreUShort4
(
    XMUSHORT4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_PackedVector_XMStoreUShort4_Max);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    pDestination->x = static_cast<int16_t>(_mm_extract_epi16(vInt,0));
    pDestination->y = static_cast<int16_t>(_mm_extract_epi16(vInt,2));
    pDestination->z = static_cast<int16_t>(_mm_extract_epi16(vInt,4));
    pDestination->w = static_cast<int16_t>(_mm_extract_epi16(vInt,6));
}

inline void XMStoreUShortN2
(
    XMUSHORTN2* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUShortN2_Scale);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    pDestination->x = static_cast<int16_t>(_mm_extract_epi16(vInt,0));
    pDestination->y = static_cast<int16_t>(_mm_extract_epi16(vInt,2));
}

inline void XMStoreUShortN4
(
    XMUSHORTN4* pDestination,
    FXMVECTOR V
)
{
    XMVECTOR vResult = _mm_max_ps(V,DirectX_g_XMZero);
    vResult = _mm_min_ps(vResult,DirectX_g_XMOne);
    vResult = _mm_mul_ps(vResult,DirectX_PackedVector_XMStoreUShortN4_Scale);
    __m128i vInt = _mm_cvtps_epi32(vResult);
    pDestination->x = static_cast<int16_t>(_mm_extract_epi16(vInt,0));
    pDestination->y = static_cast<int16_t>(_mm_extract_epi16(vInt,2));
    pDestination->z = static_cast<int16_t>(_mm_extract_epi16(vInt,4));
    pDestination->w = static_cast<int16_t>(_mm_extract_epi16(vInt,6));
}

}

bool _StoreScanline(void* pDestination, size_t size, DXGI_FORMAT format, const XMVECTOR* pSource, size_t count)
{
    const XMVECTOR* __restrict sPtr = pSource;
    if ( !sPtr )
        return false;
    const XMVECTOR* ePtr = pSource + count;
    switch( format )
    {
    case DXGI_FORMAT_R32G32B32A32_FLOAT:
                if (size >= sizeof(XMFLOAT4))
        {
            XMFLOAT4* __restrict dPtr = reinterpret_cast<XMFLOAT4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT4))
            {
                if (sPtr >= ePtr) break;
                XMStoreFloat4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32B32A32_UINT:
                if (size >= sizeof(XMUINT4))
        {
            XMUINT4* __restrict dPtr = reinterpret_cast<XMUINT4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUInt4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32B32A32_SINT:
                if (size >= sizeof(XMINT4))
        {
            XMINT4* __restrict dPtr = reinterpret_cast<XMINT4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT4))
            {
                if (sPtr >= ePtr) break;
                XMStoreSInt4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32B32_FLOAT:
                if (size >= sizeof(XMFLOAT3))
        {
            XMFLOAT3* __restrict dPtr = reinterpret_cast<XMFLOAT3*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3))
            {
                if (sPtr >= ePtr) break;
                XMStoreFloat3(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32B32_UINT:
                if (size >= sizeof(XMUINT3))
        {
            XMUINT3* __restrict dPtr = reinterpret_cast<XMUINT3*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT3))
            {
                if (sPtr >= ePtr) break;
                XMStoreUInt3(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32B32_SINT:
                if (size >= sizeof(XMINT3))
        {
            XMINT3* __restrict dPtr = reinterpret_cast<XMINT3*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT3))
            {
                if (sPtr >= ePtr) break;
                XMStoreSInt3(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16B16A16_FLOAT:
                if (size >= sizeof(XMHALF4))
        {
            XMHALF4* __restrict dPtr = reinterpret_cast<XMHALF4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMHALF4))
            {
                if (sPtr >= ePtr) break;
                XMStoreHalf4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16B16A16_UNORM:
                if (size >= sizeof(XMUSHORTN4))
        {
            XMUSHORTN4* __restrict dPtr = reinterpret_cast<XMUSHORTN4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORTN4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUShortN4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16B16A16_UINT:
                if (size >= sizeof(XMUSHORT4))
        {
            XMUSHORT4* __restrict dPtr = reinterpret_cast<XMUSHORT4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORT4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUShort4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16B16A16_SNORM:
                if (size >= sizeof(XMSHORTN4))
        {
            XMSHORTN4* __restrict dPtr = reinterpret_cast<XMSHORTN4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORTN4))
            {
                if (sPtr >= ePtr) break;
                XMStoreShortN4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16B16A16_SINT:
                if (size >= sizeof(XMSHORT4))
        {
            XMSHORT4* __restrict dPtr = reinterpret_cast<XMSHORT4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORT4))
            {
                if (sPtr >= ePtr) break;
                XMStoreShort4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32_FLOAT:
                if (size >= sizeof(XMFLOAT2))
        {
            XMFLOAT2* __restrict dPtr = reinterpret_cast<XMFLOAT2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT2))
            {
                if (sPtr >= ePtr) break;
                XMStoreFloat2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32_UINT:
                if (size >= sizeof(XMUINT2))
        {
            XMUINT2* __restrict dPtr = reinterpret_cast<XMUINT2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUINT2))
            {
                if (sPtr >= ePtr) break;
                XMStoreUInt2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R32G32_SINT:
                if (size >= sizeof(XMINT2))
        {
            XMINT2* __restrict dPtr = reinterpret_cast<XMINT2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMINT2))
            {
                if (sPtr >= ePtr) break;
                XMStoreSInt2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
        if ( size >= (sizeof(float)+sizeof(uint32_t)) )
        {
            float *dPtr = reinterpret_cast<float*>(pDestination);
            for( size_t icount = 0; icount < size; icount += (sizeof(float)+sizeof(uint32_t)) )
            {
                if ( sPtr >= ePtr ) break;
                XMFLOAT4 f;
                XMStoreFloat4( &f, *sPtr++ );
                dPtr[0] = f.x;
                uint8_t* ps8 = reinterpret_cast<uint8_t*>( &dPtr[1] );
                ps8[0] = static_cast<uint8_t>( std::min<float>( 255.f, std::max<float>( 0.f, f.y ) ) );
                ps8[1] = ps8[2] = ps8[3] = 0;
                dPtr += 2;
            }
        }
        return true;
    case DXGI_FORMAT_R10G10B10A2_UNORM:
    case DXGI_FORMAT_R10G10B10_XR_BIAS_A2_UNORM:
                if (size >= sizeof(XMUDECN4))
        {
            XMUDECN4* __restrict dPtr = reinterpret_cast<XMUDECN4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUDECN4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUDecN4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R10G10B10A2_UINT:
                if (size >= sizeof(XMUDEC4))
        {
            XMUDEC4* __restrict dPtr = reinterpret_cast<XMUDEC4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUDEC4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUDec4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R11G11B10_FLOAT:
                if (size >= sizeof(XMFLOAT3PK))
        {
            XMFLOAT3PK* __restrict dPtr = reinterpret_cast<XMFLOAT3PK*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3PK))
            {
                if (sPtr >= ePtr) break;
                XMStoreFloat3PK(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8B8A8_UNORM:
    case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
                if (size >= sizeof(XMUBYTEN4))
        {
            XMUBYTEN4* __restrict dPtr = reinterpret_cast<XMUBYTEN4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUByteN4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8B8A8_UINT:
                if (size >= sizeof(XMUBYTE4))
        {
            XMUBYTE4* __restrict dPtr = reinterpret_cast<XMUBYTE4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTE4))
            {
                if (sPtr >= ePtr) break;
                XMStoreUByte4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8B8A8_SNORM:
                if (size >= sizeof(XMBYTEN4))
        {
            XMBYTEN4* __restrict dPtr = reinterpret_cast<XMBYTEN4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTEN4))
            {
                if (sPtr >= ePtr) break;
                XMStoreByteN4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8B8A8_SINT:
                if (size >= sizeof(XMBYTE4))
        {
            XMBYTE4* __restrict dPtr = reinterpret_cast<XMBYTE4*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTE4))
            {
                if (sPtr >= ePtr) break;
                XMStoreByte4(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16_FLOAT:
                if (size >= sizeof(XMHALF2))
        {
            XMHALF2* __restrict dPtr = reinterpret_cast<XMHALF2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMHALF2))
            {
                if (sPtr >= ePtr) break;
                XMStoreHalf2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16_UNORM:
                if (size >= sizeof(XMUSHORTN2))
        {
            XMUSHORTN2* __restrict dPtr = reinterpret_cast<XMUSHORTN2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORTN2))
            {
                if (sPtr >= ePtr) break;
                XMStoreUShortN2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16_UINT:
                if (size >= sizeof(XMUSHORT2))
        {
            XMUSHORT2* __restrict dPtr = reinterpret_cast<XMUSHORT2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUSHORT2))
            {
                if (sPtr >= ePtr) break;
                XMStoreUShort2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16_SNORM:
                if (size >= sizeof(XMSHORTN2))
        {
            XMSHORTN2* __restrict dPtr = reinterpret_cast<XMSHORTN2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORTN2))
            {
                if (sPtr >= ePtr) break;
                XMStoreShortN2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16G16_SINT:
                if (size >= sizeof(XMSHORT2))
        {
            XMSHORT2* __restrict dPtr = reinterpret_cast<XMSHORT2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMSHORT2))
            {
                if (sPtr >= ePtr) break;
                XMStoreShort2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_D32_FLOAT:
    case DXGI_FORMAT_R32_FLOAT:
        if ( size >= sizeof(float) )
        {
            float * __restrict dPtr = reinterpret_cast<float*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(float) )
            {
                if ( sPtr >= ePtr ) break;
                XMStoreFloat( dPtr++, *(sPtr++) );
            }
        }
        return true;
    case DXGI_FORMAT_R32_UINT:
        if ( size >= sizeof(uint32_t) )
        {
            uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint32_t) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMConvertVectorFloatToUInt( *(sPtr++), 0 );
                XMStoreInt( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_R32_SINT:
        if ( size >= sizeof(uint32_t) )
        {
            uint32_t * __restrict dPtr = reinterpret_cast<uint32_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint32_t) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMConvertVectorFloatToInt( *(sPtr++), 0 );
                XMStoreInt( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_D24_UNORM_S8_UINT:
        if ( size >= sizeof(uint32_t) )
        {
            XMVECTOR zero = XMVectorZero();
            uint32_t *dPtr = reinterpret_cast<uint32_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint32_t) )
            {
                if ( sPtr >= ePtr ) break;
                XMFLOAT4 f;
                XMStoreFloat4( &f, XMVectorClamp( *sPtr++, zero, clamp_DirectXTexConvert ) );
                *dPtr++ = (static_cast<uint32_t>( f.x * 16777215.f ) & 0xFFFFFF)
                          | ((static_cast<uint32_t>( f.y ) & 0xFF) << 24);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8_UNORM:
                if (size >= sizeof(XMUBYTEN2))
        {
            XMUBYTEN2* __restrict dPtr = reinterpret_cast<XMUBYTEN2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN2))
            {
                if (sPtr >= ePtr) break;
                XMStoreUByteN2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8_UINT:
                if (size >= sizeof(XMUBYTE2))
        {
            XMUBYTE2* __restrict dPtr = reinterpret_cast<XMUBYTE2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMUBYTE2))
            {
                if (sPtr >= ePtr) break;
                XMStoreUByte2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8_SNORM:
                if (size >= sizeof(XMBYTEN2))
        {
            XMBYTEN2* __restrict dPtr = reinterpret_cast<XMBYTEN2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTEN2))
            {
                if (sPtr >= ePtr) break;
                XMStoreByteN2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8_SINT:
                if (size >= sizeof(XMBYTE2))
        {
            XMBYTE2* __restrict dPtr = reinterpret_cast<XMBYTE2*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMBYTE2))
            {
                if (sPtr >= ePtr) break;
                XMStoreByte2(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R16_FLOAT:
        if ( size >= sizeof(HALF) )
        {
            HALF * __restrict dPtr = reinterpret_cast<HALF*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(HALF) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                *(dPtr++) = XMConvertFloatToHalf(v);
            }
        }
        return true;
    case DXGI_FORMAT_D16_UNORM:
    case DXGI_FORMAT_R16_UNORM:
        if ( size >= sizeof(int16_t) )
        {
            int16_t * __restrict dPtr = reinterpret_cast<int16_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(int16_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 1.f ), 0.f );
                *(dPtr++) = static_cast<uint16_t>( v*65535.f + 0.5f );
            }
        }
        return true;
    case DXGI_FORMAT_R16_UINT:
        if ( size >= sizeof(uint16_t) )
        {
            uint16_t * __restrict dPtr = reinterpret_cast<uint16_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint16_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 65535.f ), 0.f );
                *(dPtr++) = static_cast<uint16_t>(v);
            }
        }
        return true;
    case DXGI_FORMAT_R16_SNORM:
        if ( size >= sizeof(int16_t) )
        {
            int16_t * __restrict dPtr = reinterpret_cast<int16_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(int16_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 1.f ), -1.f );
                *(dPtr++) = static_cast<uint16_t>( v * 32767.f );
            }
        }
        return true;
    case DXGI_FORMAT_R16_SINT:
        if ( size >= sizeof(int16_t) )
        {
            int16_t * __restrict dPtr = reinterpret_cast<int16_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(int16_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 32767.f ), -32767.f );
                *(dPtr++) = static_cast<int16_t>(v);
            }
        }
        return true;
    case DXGI_FORMAT_R8_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            uint8_t * __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 1.f ), 0.f );
                *(dPtr++) = static_cast<uint8_t>( v * 255.f);
            }
        }
        return true;
    case DXGI_FORMAT_R8_UINT:
        if ( size >= sizeof(uint8_t) )
        {
            uint8_t * __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 255.f ), 0.f );
                *(dPtr++) = static_cast<uint8_t>(v);
            }
        }
        return true;
    case DXGI_FORMAT_R8_SNORM:
        if ( size >= sizeof(char) )
        {
            char * __restrict dPtr = reinterpret_cast<char*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(char) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 1.f ), -1.f );
                *(dPtr++) = static_cast<char>( v * 127.f );
            }
        }
        return true;
    case DXGI_FORMAT_R8_SINT:
        if ( size >= sizeof(char) )
        {
            char * __restrict dPtr = reinterpret_cast<char*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(char) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetX( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 127.f ), -127.f );
                *(dPtr++) = static_cast<char>( v );
            }
        }
        return true;
    case DXGI_FORMAT_A8_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            uint8_t * __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                if ( sPtr >= ePtr ) break;
                float v = XMVectorGetW( *sPtr++ );
                v = std::max<float>( std::min<float>( v, 1.f ), 0.f );
                *(dPtr++) = static_cast<uint8_t>( v * 255.f);
            }
        }
        return true;
    case DXGI_FORMAT_R1_UNORM:
        if ( size >= sizeof(uint8_t) )
        {
            uint8_t * __restrict dPtr = reinterpret_cast<uint8_t*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(uint8_t) )
            {
                uint8_t pixels = 0;
                for( size_t bcount = 0; bcount < 8; ++bcount )
                {
                    if ( sPtr >= ePtr ) break;
                    float v = XMVectorGetX( *sPtr++ );
                    if ( v > 0.5f )
                        pixels |= 1 << bcount;
                }
                *(dPtr++) = pixels;
            }
        }
        return true;
    case DXGI_FORMAT_R9G9B9E5_SHAREDEXP:
                if (size >= sizeof(XMFLOAT3SE))
        {
            XMFLOAT3SE* __restrict dPtr = reinterpret_cast<XMFLOAT3SE*>(pDestination);
            for (size_t icount = 0; icount < size; icount += sizeof(XMFLOAT3SE))
            {
                if (sPtr >= ePtr) break;
                XMStoreFloat3SE(dPtr++, *sPtr++);
            }
        }
        return true;
    case DXGI_FORMAT_R8G8_B8G8_UNORM:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            XMUBYTEN4* __restrict dPtr = reinterpret_cast<XMUBYTEN4*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v0 = *sPtr++;
                XMVECTOR v1 = (sPtr < ePtr) ? XMVectorSplatY( *sPtr++ ) : XMVectorZero();
                XMVECTOR v = XMVectorSelect( v1, v0, DirectX_g_XMSelect1110 );
                XMStoreUByteN4( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_G8R8_G8B8_UNORM:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            XMUBYTEN4* __restrict dPtr = reinterpret_cast<XMUBYTEN4*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v0 = XMVectorSwizzle<1, 0, 3, 2>( *sPtr++ );
                XMVECTOR v1 = (sPtr < ePtr) ? XMVectorSplatY( *sPtr++ ) : XMVectorZero();
                XMVECTOR v = XMVectorSelect( v1, v0, select1101 );
                XMStoreUByteN4( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_B5G6R5_UNORM:
        if ( size >= sizeof(XMU565) )
        {
            XMU565 * __restrict dPtr = reinterpret_cast<XMU565*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMU565) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMVectorSwizzle<2, 1, 0, 3>( *sPtr++ );
                v = XMVectorMultiply( v, s_Scale_DirectXTexConvert_DirectX_StoreScanline );
                XMStoreU565( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_B5G5R5A1_UNORM:
        if ( size >= sizeof(XMU555) )
        {
            XMU555 * __restrict dPtr = reinterpret_cast<XMU555*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMU555) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMVectorSwizzle<2, 1, 0, 3>( *sPtr++ );
                v = XMVectorMultiply( v, s_Scale_DirectXTexConvert_4 );
                XMStoreU555( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_B8G8R8A8_UNORM:
    case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            XMUBYTEN4* __restrict dPtr = reinterpret_cast<XMUBYTEN4*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMVectorSwizzle<2, 1, 0, 3>( *sPtr++ );
                XMStoreUByteN4( dPtr++, v );
            }
        }
        return true;
    case DXGI_FORMAT_B8G8R8X8_UNORM:
    case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        if ( size >= sizeof(XMUBYTEN4) )
        {
            XMUBYTEN4* __restrict dPtr = reinterpret_cast<XMUBYTEN4*>(pDestination);
            for( size_t icount = 0; icount < size; icount += sizeof(XMUBYTEN4) )
            {
                if ( sPtr >= ePtr ) break;
                XMVECTOR v = XMVectorPermute<2, 1, 0, 7>( *sPtr++, DirectX_g_XMIdentityR3 );
                XMStoreUByteN4( dPtr++, v );
            }
        }
        return true;
    default:
        return false;
    }
}

}
