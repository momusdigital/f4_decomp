// Functions of Havok/behavior/behavior/utils/hkbBlendCurveUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "havok_base.h"
#include <type_traits>
#include "types/hkbBlendCurveUtils.h"

// @f4 0x14172a880  Havok/behavior/behavior/utils/hkbBlendCurveUtils.cpp:13
namespace ns_hkbBlendCurveUtils_evaluateBlendCurve {
struct hkbBlendCurveUtils {
	enum BlendCurve { BLEND_CURVE_SMOOTH, BLEND_CURVE_LINEAR, BLEND_CURVE_LINEAR_TO_SMOOTH, BLEND_CURVE_SMOOTH_TO_LINEAR };
	static float evaluateBlendCurve(int blendCurve, float t);
};
// src: PC_PDB_2019 0x14172a880
float hkbBlendCurveUtils::evaluateBlendCurve(int blendCurve, float t)
{
	float t2 = t * t;
	float t3 = t2 * t;
	float result;
	switch (blendCurve) {
	case BLEND_CURVE_SMOOTH:
		result = 3.0f * t2 - 2.0f * t3;
		break;
	case BLEND_CURVE_LINEAR_TO_SMOOTH:
		result = -t3 + t2 + t;
		break;
	case BLEND_CURVE_SMOOTH_TO_LINEAR:
		result = -t3 + 2.0f * t2;
		break;
	default:
		result = t;
		break;
	}
	return hkMath::clamp<float, float, float>(result, 0.0f, 1.0f);
}
}   // namespace ns_hkbBlendCurveUtils_evaluateBlendCurve

// @f4 0x14172a910  Havok/behavior/behavior/utils/hkbBlendCurveUtils.cpp:47
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2



// src: PC_PDB_2019 0x14172a910
float hkbBlendCurveUtils::computeFractionOfRemaining(int curve, float tPrevious, float t) {
    const float previous = evaluateBlendCurve(curve, tPrevious);
    if (!hkMath::equal(previous, 1.0f))
        return (evaluateBlendCurve(curve, t) - previous) / (1.0f - previous);
    return 1.0f;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
