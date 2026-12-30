// src: rebuilt from the listing and PDB layouts (hkcdPlanarGeometryPredicates.cpp is not in the SDK); max component per SDK hkVector4d.inl getIndexOfMaxComponent<3> (line 379); the clamped double->int conversion is Havok 2014 SDK hkIntVector::setConvertF32toS32(hkVector4dParameter) (Common/Base/Math/Vector/Sse/hkSseIntVector.inl:1301-1323, HK_FORCE_INLINE) written out verbatim with its static two31 constant bound to the game's hkIntVector_setConvertF32toS32_two31_2; hkVector4dComparison_maskToComparison_hkcdPlanarGeometry is the prelude's double mask table, rebound to this unit's copy at hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates (16-byte aligned in the image) as the prelude does for HK_MASKTOCMP_F
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates   // this unit's double mask table
#define hkVector4Comparison_maskToLastIndex hkVector4Comparison_maskToLastIndex_2
extern "C" __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_hkcdPlanarGeometryPredicates[4*2];
#include "hkPlanarPrelude.h"

extern "C" const double real_c1e0000000000000;              // -2147483648.0
extern "C" const hkSingleDouble64 hkIntVector_setConvertF32toS32_two31_2;    // (2^31, 2^31)
extern "C" const hkSingleDouble64 g_vectordConstants_18_xy_m128d_f64_0;    // (0.5, 0.5)
extern "C" const hkQuadUint xmm_00000001000000010000000100000001;          // (1, 1, 1, 1)

void hkcdPlanarGeometryPredicates::approximateEdgeDirectionFast(PlaneParam planeA, PlaneParam planeB, hkIntVector& edgeDirectionOut)
{
    hkVector4d dir;
    dir.setCross(planeA.getApproxEquation(), planeB.getApproxEquation());
    hkVector4d absDir; absDir.setAbs(dir);
    const int axis = absDir.getIndexOfMaxComponent<3>();
    hkSimdDouble64 scale;
    scale.setDiv<HK_ACC_FULL,HK_DIV_IGNORE>(hkSimdDouble64::fromFloat(real_c1e0000000000000), dir.getComponent(axis));
    dir.mul(scale);
    dir.m_quad.xy = _mm_add_pd(dir.m_quad.xy, g_vectordConstants_18_xy_m128d_f64_0);
    dir.m_quad.zw = _mm_add_pd(dir.m_quad.zw, g_vectordConstants_18_xy_m128d_f64_0);
    __m128d overflowXY = _mm_cmpge_pd(dir.m_quad.xy, hkIntVector_setConvertF32toS32_two31_2);
    __m128d overflowZW = _mm_cmpge_pd(dir.m_quad.zw, hkIntVector_setConvertF32toS32_two31_2);
    __m128i resultXY = _mm_cvttpd_epi32(dir.m_quad.xy);
    __m128i resultZW = _mm_cvttpd_epi32(dir.m_quad.zw);
    resultXY = _mm_xor_si128(resultXY, _mm_shuffle_epi32(_mm_castpd_si128(overflowXY), 0x88));
    resultZW = _mm_xor_si128(resultZW, _mm_shuffle_epi32(_mm_castpd_si128(overflowZW), 0x88));
    __m128i v = _mm_castps_si128(_mm_movelh_ps(_mm_castsi128_ps(resultXY), _mm_castsi128_ps(resultZW)));
    hkIntVector iv; iv.m_quad = v;
    hkIntVector one; one.m_quad = xmm_00000001000000010000000100000001;
    hkIntVector b; b.setShiftRight32<1>(iv);
    b.setAnd(b, one);
    edgeDirectionOut.setShiftRight32<2>(iv);
    edgeDirectionOut.setAddU32(edgeDirectionOut, b);
}
