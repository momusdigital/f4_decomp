// src: PDB functions_linked _shuffleW in hkaQuantizedQuaternion.obj (params xInOut, yInOut, zInOut, wInOut, ix, iy)
// src: Havok 2013 hkSseIntVector.inl (hkIntVector shift16/or and equalS32) and hkVector4f::setSelect in hkPlanarPrelude.h
#define g_intVectorConstants g_intVectorConstants_2
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

void shuffleW(hkVector4f& xInOut, hkVector4f& yInOut, hkVector4f& zInOut, hkVector4f& wInOut, hkVector4fParameter ix, hkVector4fParameter iy)
{
	hkVector4f ixValue(ix);
	hkVector4f iyValue(iy);

	hkIntVector ixIndex;
	ixIndex.loadAsFloat32BitRepresentation(ixValue);
	ixIndex.setShiftRight16<15>(ixIndex);
	hkIntVector index;
	index.loadAsFloat32BitRepresentation(iyValue);
	index.setShiftRight16<15>(index);
	index.setShiftLeft16<1>(index);
	index.setOr(index, ixIndex);

	const hkVector4fComparison indexIs0 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_0>());
	const hkVector4fComparison indexIs1 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_1>());
	const hkVector4fComparison indexIs2 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_2>());
	const hkVector4fComparison indexIs3 = index.equalS32(hkIntVector::getConstant<HK_QUADINT_3>());

	hkVector4f x = xInOut;
	hkVector4f y = yInOut;
	hkVector4f z = zInOut;
	hkVector4f w = wInOut;

	xInOut.setSelect(indexIs0, w, x);
	yInOut.setSelect(indexIs1, w, y);
	yInOut.setSelect(indexIs0, x, yInOut);
	zInOut.setSelect(indexIs2, w, y);
	zInOut.setSelect(indexIs3, z, zInOut);
	wInOut.setSelect(indexIs3, w, z);
}
