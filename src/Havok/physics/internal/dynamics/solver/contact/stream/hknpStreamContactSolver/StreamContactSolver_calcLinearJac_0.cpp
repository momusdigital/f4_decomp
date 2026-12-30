#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

namespace StreamContactSolver
{
	template <int N>
	__forceinline void calcEffMass(const hkVector4f& angAxisA, const hkVector4f& invInertiaA, const hkVector4f& angAxisB, const hkVector4f& invInertiaB, const hkSimdFloat32& effmFactor, hkSimdFloat32& jacEffm)
	{
		hkVector4f sqA; sqA.setMul(angAxisA, angAxisA); sqA.zeroComponent<3>();
		hkVector4f sum; sum.setMul(sqA, invInertiaA);
		hkVector4f invMass;
		if (N == 0)
		{
			hkVector4f sqB; sqB.setMul(angAxisB, angAxisB); sqB.zeroComponent<3>();
			sum.addMul(sqB, invInertiaB);
			invMass.setAdd(invInertiaA, invInertiaB);
		}
		else
		{
			invMass = invInertiaA;
		}
		sum.setW(invMass);
		jacEffm.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(effmFactor, sum.horizontalAdd<4>());
	}

	template <int N>
	void calcLinearJac(const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA, const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB, const hkVector4f& position, const hkVector4f& direction, const hkSimdFloat32& effmFactor, hkVector4f* __restrict jacAngA, hkVector4f* __restrict jacAngB, hkSimdFloat32& jacEffm)
	{
		hkVector4f armB;
		hkVector4f angAxisBL;
		hkVector4f armA;
		armA.setSub(position, comA);
		armB.setSub(position, comB);
		hkVector4f angAxisAL;
		angAxisAL.setCross(armA, direction);
		angAxisBL.setCross(direction, armB);
		hkVector4f angAxisA;
		angAxisA._setRotatedInverseDir(orientA, angAxisAL);
		hkVector4f angAxisB;
		angAxisB._setRotatedInverseDir(orientB, angAxisBL);
		*jacAngA = angAxisA;
		if (N == 0) { *jacAngB = angAxisB; } else { jacAngB->setZero(); }
		calcEffMass<N>(angAxisA, invInertiaA, angAxisB, invInertiaB, effmFactor, jacEffm);
	}
}

// src: PC_PDB_2019 0x1416c8470
template void StreamContactSolver::calcLinearJac<0>(const hkVector4f&, const hkRotationf&, const hkVector4f&, const hkVector4f&, const hkRotationf&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkSimdFloat32&, hkVector4f* __restrict, hkVector4f* __restrict, hkSimdFloat32&);
