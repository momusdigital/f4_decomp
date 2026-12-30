// src: Havok 2014 hkSseMathFuncs.inl hkMath::sin(hkDouble64) -> twoSin (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl, twoSin at 1293, wrapper sin(hkDouble64) at 2115-2120); twoSin body comes from the shared hkPlanarPrelude; constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_cosCoeff0 hkMath_hkSse_D_cosCoeff0
#define hkSse_D_cosCoeff1 hkMath_hkSse_D_cosCoeff1
#define hkSse_D_cosCoeff2 hkMath_hkSse_D_cosCoeff2
#define hkSse_D_cosCoeff3 hkMath_hkSse_D_cosCoeff3
#define hkSse_D_cosCoeff4 hkMath_hkSse_D_cosCoeff4
#define hkSse_D_cosCoeff5 hkMath_hkSse_D_cosCoeff5
#define hkSse_D_DP1 hkMath_hkSse_D_DP1
#define hkSse_D_DP2 hkMath_hkSse_D_DP2
#define hkSse_D_DP3 hkMath_hkSse_D_DP3
#define hkSse_D_fourOverPi hkMath_hkSse_D_fourOverPi
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_D_sinCoeff0 hkMath_hkSse_D_sinCoeff0
#define hkSse_D_sinCoeff1 hkMath_hkSse_D_sinCoeff1
#define hkSse_D_sinCoeff2 hkMath_hkSse_D_sinCoeff2
#define hkSse_D_sinCoeff3 hkMath_hkSse_D_sinCoeff3
#define hkSse_D_sinCoeff4 hkMath_hkSse_D_sinCoeff4
#define hkSse_D_sinCoeff5 hkMath_hkSse_D_sinCoeff5
#define hkSse_doubleHalf hkMath_hkSse_doubleHalf
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#include "hkPlanarPrelude.h"

double hkMath_sin_hkQuaterniond(const double r)
{
	__m128d rr = _mm_load_sd(&r);
	__m128d s = hkMath::twoSin(rr);
	return _mm_cvtsd_f64(s);
}

