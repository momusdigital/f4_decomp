// src: Havok 2014 hkSseMathFuncs.inl hkMath::twoAcos (Common/Base/Math/Functions/Sse/hkSseMathFuncs.inl:2049-2055) -> twoAsin (same file); constants bound by #define to DAT_ addresses
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define hkSse_D_signMask hkMath_hkSse_D_signMask
#define hkSse_doubleOne hkMath_hkSse_doubleOne
#define hkSse_D_piOver2 hkMath_hkSse_D_piOver2
#define hkSse_D_piOver4 hkMath_hkSse_D_piOver4
#include "hkPlanarPrelude.h"

__m128d hkMath_twoAcos(const __m128d& xx)
{
	return hkMath::twoAcos(xx);
}
