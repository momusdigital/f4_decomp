#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: PC_PDB_2019 0x14169cad0
// aTc = aTb * bTc, where bTc is the inverse (transpose) of the rotation cTb.
void hkMatrix3f::setMulInverse(const hkMatrix3f& aTb, const hkRotationf& cTb)
{
	hkMatrix3f bTc;
	bTc._setTranspose(cTb);

	const hkVector4f a0 = aTb.getColumn<0>();
	const hkVector4f a2 = aTb.getColumn<2>();
	const hkVector4f a1 = aTb.getColumn<1>();

	hkMatrix3f aTc;
	for (int i = 2; i >= 0; i--)
	{
		const hkVector4f& column = bTc.getColumn(i);
		hkVector4f y; y.setBroadcast<1>(column);
		hkVector4f x; x.setBroadcast<0>(column);
		hkVector4f z; z.setBroadcast<2>(column);

		hkVector4f& out = aTc.getColumn(i);
		out.setMul(y, a1);
		out.addMul(x, a0);
		out.addMul(z, a2);
	}
	*this = aTc;
}
