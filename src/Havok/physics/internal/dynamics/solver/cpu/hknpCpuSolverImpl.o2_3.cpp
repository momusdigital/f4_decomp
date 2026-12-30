// Functions of Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x141a7c4e0  Havok/physics/internal/dynamics/motion/hknpInternalMotionUtil.inl:66
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
// hkMath::hkSse_floatThree and hkMath::hkSse_floatHalf are not bound in the shared map yet. Their 16-byte constants
// (3.0f x4 and 0.5f x4) sit at 0x142db9ea0 and 0x142db9eb0, so the prelude's declarations are named by placeholder.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define HK_DISABLE_MATH_CONSTRUCTORS

// hknpMotionUtil's static constants, as emitted in this unit (hknpCpuSolverImpl.obj): piTo512 (512/pi), nearlyOne (0.999), max255 (255).
extern const hkVector4f hknpMotionUtil_piTo512_hknpCpuSolverImpl;	// hknpMotionUtil_piTo512
extern const hkVector4f hknpMotionUtil_nearlyOne_hknpCpuSolverImpl;	// hknpMotionUtil_nearlyOne
extern const hkVector4f hknpMotionUtil_max255_hknpCpuSolverImpl;	// hknpMotionUtil_max255


class hknpBody
{
public:
	hkUint8 m_pad00[0x7c];
	hkHalf m_radiusOfComPositionChange;
};

namespace hknpInternalMotionUtilFunctions
{
	// src: PC_PDB_2019 0x141a7c4e0
	// The radius is a packed hkVector4 (radius, 0, 0, 0); it multiplies angVel as a hkSimdReal operand.
	void calcMxAngDeltaU8(const hknpSolverInfo& solverInfo, const hkMxVector<1>& deltaAngle, const hknpBody** bodies, hkIntVector* angDeltaU8Out, hkVector4f* deltaDistOut)
	{
		hkVector4f radius; radius.load<1>(&bodies[0]->m_radiusOfComPositionChange);
		hkMxReal<1> angVelSqrd; angVelSqrd.setDot<3>(deltaAngle, deltaAngle);
		hkVector4f angVelSqrdMx; angVelSqrdMx.setZero(); angVelSqrd.storePacked(angVelSqrdMx);
		angVelSqrdMx.add(hkVector4f::getConstant<HK_QUADREAL_EPS_SQRD>());
		hkVector4f angVelInv; angVelInv.setSqrtInverse(angVelSqrdMx);
		hkVector4f angVel; angVel.setMul(angVelInv, angVelSqrdMx);

		deltaDistOut->setMul(angVel, hkSimdFloat32::convert(radius.m_quad));

		angVel.mul(hknpMotionUtil_piTo512_hknpCpuSolverImpl);
		angVel.add(hknpMotionUtil_nearlyOne_hknpCpuSolverImpl);
		angVel.setMin(angVel, hknpMotionUtil_max255_hknpCpuSolverImpl);
		angDeltaU8Out->setConvertF32toU32(angVel);
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
