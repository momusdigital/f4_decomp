// src: rebuilt from the listing and PDB layouts using SDK inlines: havokstuff 2014SDK Common/Base/Math/QTransform/hkQTransformf.inl:37-41 (set(q,t)) and :153-160 (_setMul), hkQuaternionf setAndNormalize (prelude); same shape as sibling 142005eb0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#include "hkPlanarPrelude.h"
void hkQTransformf::setMul(const hkTransformf& t1, const hkTransformf& t2)
{
	hkQuaternionf q1;
	q1.setAndNormalize(t1.getRotation());
	hkQuaternionf q2;
	q2.setAndNormalize(t2.getRotation());
	hkQTransformf tmp;
	tmp.set(q2, t2.getTranslation());
	hkQTransformf a;
	a.set(q1, t1.getTranslation());
	_setMul(a, tmp);
}
