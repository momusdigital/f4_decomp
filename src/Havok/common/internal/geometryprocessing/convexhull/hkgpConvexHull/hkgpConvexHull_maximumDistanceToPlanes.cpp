#include "f4_common.h"
// This unit's copy of the integer vector constant table.
#define g_intVectorConstants g_intVectorConstants_2
extern "C" { extern __declspec(align(16)) const unsigned int g_intVectorConstants_2[][4]; }
#include "hkPlanarPrelude.h"

class hkgpConvexHull
{
public:
	int getNumPlanes() const;
	const hkVector4f& getPlane(int index) const;
	hkSimdFloat32 maximumDistanceToPlanes(const hkVector4f& point, int* planeIndexOut) const;
};

// src: PC_PDB_2019 0x141818e20
hkSimdFloat32 hkgpConvexHull::maximumDistanceToPlanes(const hkVector4f& point, int* planeIndexOut) const
{
	hkSimdFloat32 maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
	hkIntVector current; current.setZero();
	hkIntVector index; index.splatImmediate32<-1>();
	const hkIntVector one = hkIntVector::getConstant<HK_QUADINT_1>();
	for (int i = 0; i < getNumPlanes(); ++i)
	{
		const hkSimdFloat32 distance = getPlane(i).dot4xyz1(point);
		const hkVector4fComparison better = maxDistance.less(distance);
		maxDistance.setSelect(better, distance, maxDistance);
		index.setSelect(better, current, index);
		current.setAddU32(one, current);
	}
	if (planeIndexOut)
	{
		index.store<1>((hkUint32*)planeIndexOut);
	}
	return maxDistance;
}
