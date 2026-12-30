// src: rebuilt from the listing and PDB layouts using SDK inlines: havokstuff 2014SDK Common/Base/Math/QTransform/hkQTransformf.inl:37-41 (set(q,t)) and :153-160 (_setMul), hkQuaternionf setAndNormalize (prelude)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkQTransformf::setMul(const hkQTransformf& qt1, const hkTransformf& t2)
{
	hkQuaternionf q;
	q.setAndNormalize(t2.getRotation());
	hkQTransformf tmp;
	tmp.set(q, t2.getTranslation());
	_setMul(qt1, tmp);
}
