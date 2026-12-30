// Functions of Havok/common/base/math/matrix/hkMatrix4Util in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkMatrix4Util
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419ed500  Havok/common/base/math/matrix/hkMatrix4Util.cpp:148
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkMatrix4Util
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace __hkMatrix4UtilAlgo
{
// src: Havok 2013.2.0 SDK, hkMatrix4Util.cpp
// src: PC_PDB_2019 0x1419ed500
hkResult __cdecl setInverse(const hkMatrix4f& m, hkMatrix4f& out, hkSimdFloat32Parameter epsilon)
{
	hkVector4f a, b, c;
	hkVector4f r1, r2, r3, tt, tt2;
	hkVector4f sum;
	hkVector4f m0, m1, m2, m3;
	hkVector4f t0, t1;

	hkVector4fComparison pnpn; pnpn.set<hkVector4ComparisonMask::MASK_XZ>();
	hkVector4fComparison npnp; npnp.set<hkVector4ComparisonMask::MASK_YW>();

	const hkVector4f* cols = &(m.getColumn<0>());

	tt = cols[3];
	tt2.setPermutation<hkVectorPermutation::YZWX>(cols[2]);
	c.setMul(tt2, tt);
	t0.setPermutation<hkVectorPermutation::ZWXY>(tt);
	a.setMul(tt2, t0);
	t0.setPermutation<hkVectorPermutation::WXYZ>(tt);
	b.setMul(tt2, t0);

	t0.setPermutation<hkVectorPermutation::YZWX>(a);
	t1.setPermutation<hkVectorPermutation::ZWXY>(c);
	r1.setSub(t0, t1);
	t0.setPermutation<hkVectorPermutation::ZWXY>(b);
	r2.setSub(t0, b);
	t0.setPermutation<hkVectorPermutation::YZWX>(c);
	r3.setSub(a, t0);

	tt = cols[1];
	a.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.setMul(a, r1);
	b.setPermutation<hkVectorPermutation::ZWXY>(tt);
	sum.addMul(b, r2);
	c.setPermutation<hkVectorPermutation::WXYZ>(tt);
	sum.addMul(c, r3);

	hkVector4f detTmp; detTmp.setMul(sum, cols[0]);
	hkVector4f detTmp2; detTmp2.setFlipSign(detTmp, pnpn);
	hkSimdFloat32 det = detTmp2.horizontalAdd<4>();
	hkSimdFloat32 absDet; absDet.setAbs(det);

	if (absDet.isLess(epsilon))
	{
		return HK_FAILURE;
	}

	m0.setFlipSign(sum, pnpn);

	tt.setPermutation<hkVectorPermutation::YZWX>(cols[0]);
	sum.setMul(tt, r1);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r2);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r3);
	m1.setFlipSign(sum, npnp);

	tt.setPermutation<hkVectorPermutation::YZWX>(cols[0]);
	a.setMul(tt, b);
	b.setMul(tt, c);
	c.setMul(tt, cols[1]);

	t0.setPermutation<hkVectorPermutation::YZWX>(a);
	t1.setPermutation<hkVectorPermutation::ZWXY>(c);
	r1.setSub(t0, t1);
	t0.setPermutation<hkVectorPermutation::ZWXY>(b);
	r2.setSub(t0, b);
	t0.setPermutation<hkVectorPermutation::YZWX>(c);
	r3.setSub(a, t0);

	tt.setPermutation<hkVectorPermutation::YZWX>(cols[3]);
	sum.setMul(tt, r1);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r2);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r3);
	m2.setFlipSign(sum, pnpn);

	hkSimdFloat32 recipDet;
	recipDet.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(det);

	m0.mul(recipDet);
	m1.mul(recipDet);
	m2.mul(recipDet);

	tt.setPermutation<hkVectorPermutation::YZWX>(cols[2]);
	sum.setMul(tt, r1);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r2);
	tt.setPermutation<hkVectorPermutation::YZWX>(tt);
	sum.addMul(tt, r3);

	m3.setFlipSign(sum, npnp);
	m3.mul(recipDet);

	out.setRows(m0, m1, m2, m3);

	return HK_SUCCESS;
}
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
