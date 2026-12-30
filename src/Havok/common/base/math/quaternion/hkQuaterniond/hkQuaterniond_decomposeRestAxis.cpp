#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Q14: setInverseMul and normalize written out by hand; the kit's inline functions
// (axisRot.setInverseMul; axisRot.normalize()) schedule the dot product earlier than the game,
// and a result kept in a separate local vector first places the last copy after a multiply.
static __forceinline void InvMulNorm(hkQuaterniond& self, hkQuaterniondParameter q0, hkQuaterniondParameter q1)
{
	const hkVector4d q0Imag = q0.getImag();
	const hkVector4d q1Imag = q1.getImag();

	hkVector4d xyz;
	xyz.setCross(q1Imag, q0Imag);
	xyz.addMul(q0.getRealPart(), q1Imag);
	xyz.subMul(q1.getRealPart(), q0Imag);
	const hkSimdDouble64 w = q0Imag.dot<4>(q1Imag);
	hkVector4d& v = self.m_vec;
	v.setXYZ_W(xyz, w);
	v.normalize<4,HK_ACC_MID,HK_SQRT_IGNORE>();
}

// src: PC_PDB_2019 0x141aae600
void hkQuaterniond::decomposeRestAxis(hkVector4dParameter axis, hkQuaterniond& restOut, hkSimdDouble64& angleOut) const
{
	restOut = *this;
	restOut.removeAxisComponent(axis);

	hkQuaterniond axisRot;
	InvMulNorm(axisRot, restOut, *this);

	const hkVector4d rot = axisRot.getImag();
	hkSimdDouble64 a = axisRot.getAngleSr();
	const hkSimdDouble64 sign = axis.dot<3>(rot) * rot.getComponent<3>();
	angleOut.setFlipSign(a, sign);
}
