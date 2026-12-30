// Shared header: kit hkPlanarPrelude.h
// src: PC_PDB_2019 0x1416c9560 (hknp* and StreamContactSolver structs, enums, and inline helpers)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: PC_PDB_2019
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline unsigned int isLastIteration() const { return (unsigned int)(m_flags & 2); }
};



// src: PC_PDB_2019
struct hknpStreamContactJacobian
{
	unsigned char m_type;
	unsigned char m_flags;
	unsigned char m_numPoints;
	unsigned char m_frictionType;
	unsigned char m_modTypes;
	unsigned char m_manifoldType;
	unsigned char m_clipImpulseFraction;
	unsigned char m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned int m_solverVelIdA;
	unsigned int m_solverVelIdB;
	float m_clipMaxImpulse;
	unsigned int m_padding1;
	hkVector4f m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	unsigned short m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

// src: PC_PDB_2019
struct hknpStreamContactSolverTypes
{
	struct JacModHdr
	{
		unsigned int m_bodyFlags;
		unsigned char m_modTypes;
		unsigned char m_pad1[11];
	};

	struct JacModSurfaceVel
	{
		hkVector4f m_deltaRhs;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019
class hknpSolverVelocity;

// src: PC_PDB_2019 0x1416c9560
namespace StreamContactSolver
{
	enum FrictionType
	{
		JH_NO_FRICTION = 0,
		JH_FRICTION_3D = 3,
		JH_FRICTION_3D_ITER = 4,
		JH_NUM_FRICTION_TYPES = 5
	};

	enum ModifierType
	{
		MODIFIER_NONE = 0x0,
		MODIFIER_MASSCHANGER = 0x1,
		MODIFIER_SURFACEVEL = 0x2,
		MODIFIER_FUNC_BEGIN = 0x4,
		MODIFIER_FUNC_POSTSOLVE = 0x4,
		MODIFIER_FUNC_CLIPPED = 0x8,
		MODIFIER_FUNC_TOI = 0x10,
		MODIFIER_MFOLD_DATA = 0x1c
	};

	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	struct PairVelocities
	{
		hkVector4f m_angVelA;
		hkVector4f m_angVelB;
		hkVector4f m_linVelA;
		hkVector4f m_linVelB;
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4f m_invMassA;
		hkVector4f m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdFloat32 m_iterSumImpulses;
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;
	};

	template <int I>
	__forceinline hkSimdFloat32 el(const hkVector4f& v) { return v.getComponent<I>(); }
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return el<0>(v); }
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return el<1>(v); }
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return el<2>(v); }

	template <typename T>
	__forceinline T* byteOffset(const hknpStreamContactJacobian* jh, int offset)
	{
		return (T*)((char*)jh + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return (int)sizeof(hknpStreamContactJacobian) + (numPoints << 5) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f& linear,
		const hkVector4f* angular,
		hkVector4f& linVelA,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& linVelB,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f linfA; linfA.setMul(linear, invMassA.getW());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getW()); }
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		linVelA.addMul(linfA, impulse);
		if (!ONE_BODY) { linVelB.subMul(linfB, impulse); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline void applyAngularImpulse(
		const hkSimdFloat32& impulse,
		const hkVector4f* angular,
		hkVector4f& angVelA,
		const hkVector4f& invMassA,
		hkVector4f& angVelB,
		const hkVector4f& invMassB)
	{
		hkVector4f angfA; angfA.setMul(angular[0], invMassA);
		hkVector4f angfB;
		if (!ONE_BODY)
		{
			angfB.setMul(angular[1], invMassB);
		}
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY)
		{
			angVelB.addMul(angfB, impulse);
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hknpSolverStep& step,
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		hkVector4f b;
		if (!ONE_BODY) { b.setMul(jac.m_angular[1], angVelB); }
		hkVector4f c; c.setMul(jac.m_linear0, velAminusB);
		if (!ONE_BODY) { a.add(b); }
		a.add(c);
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hknpSolverStep& step,
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		(void)step;
		hkVector4f a; a.setMul(jac.m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(jac.m_angular[1], angVelB);
			a.add(b);
		}
		hkSimdFloat32 vel; vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline void calc3dFrictionVelDiffs(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		hkSimdFloat32& dv0,
		hkSimdFloat32& dv1,
		hkSimdFloat32& dva)
	{
		hkVector4f velAminusB;
		if (ONE_BODY)
		{
			velAminusB = accum.m_linVelA;
		}
		else
		{
			velAminusB.setSub(accum.m_linVelA, accum.m_linVelB);
		}
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), el0(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), el1(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), el2(sv->m_deltaRhs), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(step, jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(step, jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

	// src: PC_PDB_2019
	template <bool ONE_BODY>
	__forceinline void solve3dFrictionOrig(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		const hkSimdFloat32& maxImpulse,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 dv0, dv1, dva;
		calc3dFrictionVelDiffs<ONE_BODY>(step, jh, jf, accum, dv0, dv1, dva);

		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		hkSimdFloat32 invJac01; invJac01.load<1>(&jf->m_invJac01);
		hkSimdFloat32 imp0 = jf->m_jacDir0.getUserValueSr() * dv0 + invJac01 * dv1;
		hkSimdFloat32 imp1 = jf->m_jacDir1.getUserValueSr() * dv1 + invJac01 * dv0;

		hkSimdFloat32 maxSquared = maxImpulse * maxImpulse;
		hkSimdFloat32 sumSqrLinFrictionImpulses = imp0 * imp0 + imp1 * imp1;
		hkSimdFloat32 impSquared = sumSqrLinFrictionImpulses + angularImp * angularImp;

		if (impSquared.isGreater(maxSquared))
		{
			if (maxSquared.isEqualZero())
			{
				state->frictionFraction = 0.0f;
				return;
			}

			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jf->m_contactRadius);
			hkSimdFloat32 angVel = dva * frictionRadius;
			hkSimdFloat32 linVelSqr = dv0 * dv0 + dv1 * dv1;
			hkSimdFloat32 angVelSqr = angVel * angVel;
			linVelSqr.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());

			hkSimdFloat32 relLinFrictionImportance;
			relLinFrictionImportance.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linVelSqr, angVelSqr);
			// Q14: evaluated before setMin/setMax to match disassembly order (rsqrtps before minps/maxps; PC_PDB_2019 places sqrtInverse after setMax).
			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 relAngFrictionImportance = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - relLinFrictionImportance;
			relAngFrictionImportance.setMax(relAngFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 maxLinFriction; maxLinFriction.setMul(relLinFrictionImportance, maxImpulse);
			hkSimdFloat32 maxAngFriction; maxAngFriction.setMul(relAngFrictionImportance, maxImpulse);

			hkSimdFloat32 linFrictionMultiplier; linFrictionMultiplier.setMul(maxLinFriction, invLen);
			linFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linFrictionMultiplier);

			hkSimdFloat32 angFrictionImpulse; angFrictionImpulse.setAbs(angularImp);
			hkSimdFloat32 angFrictionMultiplier;
			angFrictionMultiplier.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngFriction, angFrictionImpulse);
			angFrictionMultiplier.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angFrictionMultiplier);

			imp0 = imp0 * linFrictionMultiplier;
			imp1 = imp1 * linFrictionMultiplier;
			angularImp = angularImp * angFrictionMultiplier;

			if (step.isLastIteration())
			{
				hkSimdFloat32 minMultiplier; minMultiplier.setMin(linFrictionMultiplier, angFrictionMultiplier);
				minMultiplier.mul(hkSimdFloat32::getConstant<HK_QUADREAL_15>());
				hkSimdFloat32 maxMultiplier; maxMultiplier.setMax(linFrictionMultiplier, angFrictionMultiplier);
				hkSimdFloat32 multiplier; multiplier.setMin(minMultiplier, maxMultiplier);
				multiplier.store<1>(&state->frictionFraction);
			}
		}
		else
		{
			state->frictionFraction = 1.0f;
		}

		hkSimdFloat32 contactRadius; contactRadius.load<1>(&jf->m_contactRadius);
		applyImpulse<ONE_BODY>(imp0, jf->m_jacDir0.m_linear0, jf->m_jacDir0.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		applyImpulse<ONE_BODY>(imp1, jf->m_jacDir1.m_linear0, jf->m_jacDir1.m_angular, accum.m_linVelA, accum.m_angVelA, accum.m_invMassA, accum.m_linVelB, accum.m_angVelB, accum.m_invMassB);
		angularImp.mul(contactRadius);
		applyAngularImpulse<ONE_BODY>(angularImp, jf->m_jacAng.m_angular, accum.m_angVelA, accum.m_invMassA, accum.m_angVelB, accum.m_invMassB);
	}

	// src: PC_PDB_2019 0x1416c9560
	template <bool ONE_BODY>
	void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			hkSimdFloat32 iterFrict; iterFrict.load<1>(&jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template void solve3dFriction<false>(const hknpSolverStep&, const hknpStreamContactJacobian*, const Jac3dFriction*, VelocityAccumulator&, SolveStateHdr*);
}
