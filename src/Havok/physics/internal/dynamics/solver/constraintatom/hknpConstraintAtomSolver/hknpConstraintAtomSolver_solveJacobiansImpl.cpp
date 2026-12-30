// hknpConstraintAtomSolver::solveJacobiansImpl  // src: PC_PDB_2019 0x1417a0f40
#include "f4_common.h"
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "shared/hkpSolverResults.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hknpImmediateConstraintIdDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"
#include "types/hkp1dMotorSolverInfo.h"

class hknpSimulationThreadContext;


struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

namespace hkBlockStreamBase
{
	struct Block
	{
		char m_gap0;
	};

	class Range
	{
		Block* m_startBlock;
		unsigned short m_startByteLocation;
		unsigned short m_startBlockNumElements;
		int m_numElements;
	};

	class Reader
	{
	protected:
		__forceinline const void* access() const { return m_currentByteLocation; }
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return nextLocation;
			}
			return advanceToNewBlock();
		}
		const void* advanceToNewBlock();
	public:
		void setToRange(const Range* range);
		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Modifier : public Reader
	{
	public:
		__forceinline void setToRange(const Range* range) { Reader::setToRange(range); }
	protected:
		__forceinline void* advanceAndAccessNext(int thisElemSize)
		{
			const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
			m_currentByteLocation = nextLocation;
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				return const_cast<void*>((const void*)nextLocation);
			}
			return advanceToNewBlock();
		}
		__forceinline void* access() { return const_cast<void*>(Reader::access()); }
		void* advanceToNewBlock();
	public:
		hkThreadLocalBlockStreamAllocator* m_allocator;
	};
}

template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename TAccessed>
		__forceinline const TAccessed* advanceAndAccessNext(int thisElemSize)
		{
			return (const TAccessed*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
		__forceinline const T* access() const { return hkBlockStreamBase::Reader::access(); }
		template <typename TAccessed>
		__forceinline const TAccessed* access() const { return (const TAccessed*)hkBlockStreamBase::Reader::access(); }
	};

	class Modifier : public hkBlockStreamBase::Modifier
	{
	public:
		template <typename TAccessed>
		__forceinline TAccessed* advanceAndAccessNext(int thisElemSize)
		{
			return (TAccessed*)hkBlockStreamBase::Modifier::advanceAndAccessNext(thisElemSize);
		}
		__forceinline T* access() { return hkBlockStreamBase::Modifier::access(); }
		template <typename TAccessed>
		__forceinline TAccessed* access() { return (TAccessed*)hkBlockStreamBase::Modifier::access(); }
	};
};

typedef hkBlockStream<unsigned char>::Reader hknpCsUint8Reader;

struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline hkBool32 isLastIteration() const { return m_flags.val() & 2; }
};

class hkpJacobianSchema
{
public:
	enum SchemaType
	{
		SCHEMA_TYPE_END = 0,
		SCHEMA_TYPE_HEADER = 1,
		SCHEMA_TYPE_GOTO = 2,
		SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER = 3,
		SCHEMA_TYPE_SIMPLE_BEGIN = 4,
		SCHEMA_TYPE_1D_BILATERAL = 5,
		SCHEMA_TYPE_1D_BILATERAL_WITH_IMPULSE_LIMIT = 6,
		SCHEMA_TYPE_1D_BILATERAL_USER_TAU = 7,
		SCHEMA_TYPE_1D_LINEAR_LIMITS = 8,
		SCHEMA_TYPE_1D_FRICTION = 9,
		SCHEMA_TYPE_1D_LINEAR_MOTOR = 10,
		SCHEMA_TYPE_1D_PULLEY = 11,
		SCHEMA_TYPE_1D_ANGULAR = 12,
		SCHEMA_TYPE_1D_ANGULAR_LIMITS = 13,
		SCHEMA_TYPE_1D_ANGULAR_FRICTION = 14,
		SCHEMA_TYPE_1D_ANGULAR_MOTOR = 15,
		SCHEMA_TYPE_STABLE_BALLSOCKET = 16,
		SCHEMA_TYPE_NP_STABLE_BALLSOCKET = 17,
		SCHEMA_TYPE_STABLE_STIFFSPRING = 18,
		SCHEMA_TYPE_NP_STABLE_STIFFSPRING = 19,
		SCHEMA_TYPE_SET_MASS = 29,
		SCHEMA_TYPE_SET_CENTER_OF_MASS = 31,
		SCHEMA_TYPE_NP_3D_ANGULAR = 33,
		SCHEMA_TYPE_NP_DEFORMABLE_LIN_3D = 36,
		SCHEMA_TYPE_NP_DEFORMABLE_ANG_3D = 37
	};

	static __forceinline SchemaType getType(const hkpJacobianSchema* s)
	{
		return (SchemaType)reinterpret_cast<const unsigned char*>(s)[0];
	}
};

class hknpJacobianHeaderSchema
{
public:
	unsigned char m_typeLittleEndian;
	unsigned char m_solverResultStriding;
	unsigned char m_flags;
	unsigned char m_typeBigEndian;
	hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyASolverIndex;
	hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyBSolverIndex;
	unsigned char m_cellIndexA;
	unsigned char m_cellIndexB;
	unsigned char m_isLinkFlipped;
	unsigned char m_schemaSizeDiv16;
	hkpSolverResults* m_solverResultInMainMemory;
	hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
	hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateConstraintId;
	unsigned short m_padding;
};

struct hknpAtomSolverStep : public hknpSolverStep
{
	hkPadSpu<const hknpJacobianHeaderSchema*> m_headerSchema;
};

struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	struct DeactivationInfo
	{
		float m_linearVelocityThresholdInv;
		float m_angularVelocityThresholdInv;
		float m_slowObjectVelocityMultiplier;
		float m_relativeSleepVelocityThreshold;
		float m_maxDistSqrd[2];
		float m_maxRotSqrd[2];
	};
	DeactivationInfo m_deactivationInfo[6];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

class hknpSolverVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector0() const { return reinterpret_cast<const hkVector4f*>(m_linearVelocity); }
	__forceinline hkVector4f* vector0() { return reinterpret_cast<hkVector4f*>(m_linearVelocity); }
	__forceinline const hkVector4f* vector1() const { return vector0() + 1; }
	__forceinline hkVector4f* vector1() { return vector0() + 1; }

	__forceinline void getLinearVelocity(hkVector4f& v) const { v = *vector0(); }
	__forceinline void getAngularVelocity(hkVector4f& v) const
	{
		v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		v.zeroComponent<3>();
	}
	__forceinline void getInvInertias(hkVector4f& v) const
	{
		hkHalf8Util::unpackSecond(*vector1(), v);
	}
	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f ang;
		ang.setPermutation<hkVectorPermutation::YZXX>(angVel);
		vector0()->setXYZ_W(linVel, ang);
		ang.store<2, HK_IO_SIMD_ALIGNED>(reinterpret_cast<float*>(vector1()));
	}
};

class hknpSolverSumVelocity
{
public:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	unsigned int m_originalMotionId;
	unsigned short m_motionPropertiesId;
	hkHalf m_angularSpeedLimit;

	__forceinline const hkVector4f* vector0() const { return reinterpret_cast<const hkVector4f*>(m_linearVelocity); }
	__forceinline void getLinearVelocity(hkVector4f& v) const { v = *vector0(); }
	__forceinline void getAngularVelocity(hkVector4f& v) const
	{
		v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		v.zeroComponent<3>();
	}
};

class hknpCsJacAndTempsRange : public hkBlockStreamBase::Range
{
public:
	hkBlockStreamBase::Range m_tempsRange;
	char m_gap20[0x20];
};
class hknpCsAtomJacRange : public hknpCsJacAndTempsRange {};

class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline hkSimdFloat32 getAngularRhsSr() const { return m_angular[1].getComponent<3>(); }
};

class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};

class hkp2Lin2AngJacobian
{
public:
	hkVector4f m_linear[2];
	hkVector4f m_angular[2];
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear[0].getComponent<3>(); }
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
};


class hkpJacobian1dBilateralSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
};

class hkpJacobian1dAngularSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jac;
};

class hkpJacobian1dAngularLimitsSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jac;
	float m_minRhs;
	float m_maxRhs;
	float m_tau;
	float m_padding;
};

class hkpJacobian1dAngularFrictionSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jac;
	float m_maxImpulse;
	unsigned int m_frictionIndex;
	unsigned int m_padding[2];
};

class hkpJacobian1dAngularMotorSchema : public hkpJacobianSchema
{
public:
	hkp2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	unsigned int m_motorIndex;
	unsigned int m_padding[2];
};

class hkpJacobian1dFrictionSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_maxImpulse;
	float m_padding[3];
};

class hkpJacobian1dBilateralUserTauSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_tau;
	float m_damping;
	float m_padding[2];
};

class hkpJacobian1dLinearLimitsSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_minRhs;
	float m_maxRhs;
	float m_padding[2];
};

class hkpJacobian1dLinearMotorSchema : public hkpJacobianSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	float m_padding[3];
};

class hkpJacobian1dPulleySchema : public hkpJacobianSchema
{
public:
	hkp2Lin2AngJacobian m_jac;
};

class hkpJacobianShiftSolverResultsPointerSchema : public hkpJacobianSchema
{
public:
	unsigned int m_padding_1;
	unsigned char m_numSolverResultsToSkip;
	unsigned char m_pad[3];
	unsigned int m_padding2[2];
};

class hkpJacobianSetMassSchema : public hkpJacobianSchema
{
public:
	hkVector4f m_invMass0;
	hkVector4f m_invMass1;
};

class hkpJacobianSetCenterOfMassSchema : public hkpJacobianSchema
{
public:
	hkMatrix3f m_angToLinVelA;
	hkMatrix3f m_angToLinVelB;
};

class hkpStableBallSocketSchema
{
public:
	hkVector4f m_data0;
	hkVector4f m_armVecA;
	hkVector4f m_armVecB;
	hkVector4f m_data1;
};

class hknpStableBallSocketSchema : public hkpStableBallSocketSchema
{
public:
	hkVector4f m_comAinWorld;
	hkQuaternionf m_coreQworldA;
	hkVector4f m_comBinWorld;
	hkQuaternionf m_coreQworldB;
};

class hkpStableStiffSpringSchema
{
public:
	hkVector4f m_data0;
	hkVector4f m_armVecA;
	hkVector4f m_armVecB;
};

class hknpStableStiffSpringSchema : public hkpStableStiffSpringSchema
{
public:
	hkVector4f m_comAinWorld;
	hkQuaternionf m_coreQworldA;
	hkVector4f m_comBinWorld;
	hkQuaternionf m_coreQworldB;
};

class hkpStableAngularSchema3d
{
public:
	hkVector4f m_data;
	hkQuaternionf m_pivotA;
	hkQuaternionf m_pivotB;
};

class hknpStableAngularSchema3d : public hkpStableAngularSchema3d
{
public:
	hkVector4f m_worldComA;
	hkVector4f m_worldComB;
	hkQuaternionf m_coreFromWorldA;
	hkQuaternionf m_coreFromWorldB;
};

class hkpDeformableLinSchema
{
public:
	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkVector4f m_pivotA;
	hkVector4f m_pivotB;
	hkVector4f m_offsetA;
	hkVector4f m_offsetB;
};

class hknpDeformableLinSchema : public hkpDeformableLinSchema
{
public:
	hkVector4f m_worldComA;
	hkVector4f m_worldComB;
	hkQuaternionf m_coreFromWorldA;
	hkQuaternionf m_coreFromWorldB;
};

class hkpDeformableAngSchema
{
public:
	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkQuaternionf m_coreFromPivotA;
	hkQuaternionf m_coreFromPivotB;
	hkQuaternionf m_pivotFromOffsetA;
	hkQuaternionf m_pivotFromOffsetB;
};

class hknpDeformableAngSchema : public hkpDeformableAngSchema
{
public:
	hkVector4f m_worldComA;
	hkVector4f m_worldComB;
	hkQuaternionf m_coreFromWorldA;
	hkQuaternionf m_coreFromWorldB;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		__forceinline void load(const hknpSolverSumVelocity* sumVel, const hknpSolverVelocity* vel)
		{
			vel->getLinearVelocity(m_linearVel);
			vel->getAngularVelocity(m_angularVel);
			vel->getInvInertias(m_invMasses);
			sumVel->getLinearVelocity(m_sumLinearVel);
			sumVel->getAngularVelocity(m_sumAngularVel);
		}

		__forceinline const hkVector4f& getSumAngularVel() const { return m_sumAngularVel; }
		__forceinline void store(hknpSolverVelocity* vel) const
		{
			vel->setVelocity(m_linearVel, m_angularVel);
		}
	};
}

namespace hkSolver
{
	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getAngularDv0(const hkp2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info)
	{
		hkVector4f a; a.setMul(bodyA->m_angularVel, jac.m_angular[0]);
		hkVector4f b; b.setMul(bodyB->m_angularVel, jac.m_angular[1]);
		a.add(b);
		return jac.getAngularRhsSr() - a.horizontalAdd<3>();
	}

	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getLinearDv0(const hkp1Lin2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info)
	{
		hkVector4f linDiff; linDiff.setSub(bodyA->m_linearVel, bodyB->m_linearVel);
		hkVector4f a; a.setMul(bodyA->m_angularVel, jac.m_angular[0]);
		hkVector4f b; b.setMul(bodyB->m_angularVel, jac.m_angular[1]);
		linDiff.mul(jac.m_linear0);
		b.add(a);
		b.add(linDiff);
		return jac.getRhsSr() - b.horizontalAdd<3>();
	}

	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getDv2Lin2Ang(const hkp2Lin2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info)
	{
		hkVector4f linA; linA.setMul(bodyA->m_linearVel, jac.m_linear[0]);
		hkVector4f linB; linB.setMul(bodyB->m_linearVel, jac.m_linear[1]);
		hkVector4f angA; angA.setMul(bodyA->m_angularVel, jac.m_angular[0]);
		hkVector4f angB; angB.setMul(bodyB->m_angularVel, jac.m_angular[1]);
		linA.sub(linB);
		angA.add(angB);
		linA.add(angA);
		return jac.getRhsSr() - linA.horizontalAdd<3>();
	}

	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(const hkp1Lin2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customRhs)
	{
		hkVector4f dLinA; dLinA.setSub(bodyA->m_linearVel, bodyA->m_sumLinearVel);
		hkVector4f dLinB; dLinB.setSub(bodyB->m_linearVel, bodyB->m_sumLinearVel);
		hkVector4f dLin; dLin.setSub(dLinA, dLinB);
		hkVector4f dAngA; dAngA.setSub(bodyA->m_angularVel, bodyA->getSumAngularVel());
		hkVector4f dAngB; dAngB.setSub(bodyB->m_angularVel, bodyB->getSumAngularVel());
		hkVector4f a; a.setMul(dAngA, jac.m_angular[0]);
		hkVector4f b; b.setMul(dAngB, jac.m_angular[1]);
		hkVector4f l; l.setMul(dLin, jac.m_linear0);
		a.add(b);
		a.add(l);
		a.mul(damping);

		hkVector4f sLin; sLin.setSub(bodyA->m_sumLinearVel, bodyB->m_sumLinearVel);
		sLin.mul(jac.m_linear0);
		hkVector4f sAngA; sAngA.setMul(bodyA->getSumAngularVel(), jac.m_angular[0]);
		hkVector4f sAngB; sAngB.setMul(bodyB->getSumAngularVel(), jac.m_angular[1]);
		sAngB.add(sAngA);
		sAngB.add(sLin);
		sAngB.mul(info.m_invIntegrateVelocityFactor.getComponent<0>() * tau);
		a.add(sAngB);
		return customRhs * tau - a.horizontalAdd<3>();
	}

	template <typename Accumulator>
	__forceinline void applyAngularImpulse(const hkSimdFloat32& deltaImpulse, const hkp2AngJacobian& jac, Accumulator* __restrict bodyA, Accumulator* __restrict bodyB, const hkSimdFloat32& appliedImpulse, hkpSolverElemTemp* __restrict temp)
	{
		hkVector4f impA; impA.setMul(deltaImpulse, bodyA->m_invMasses);
		hkVector4f impB; impB.setMul(deltaImpulse, bodyB->m_invMasses);
		hkSimdFloat32 applied = appliedImpulse + deltaImpulse;
		hkVector4f wA; wA.setAddMul(bodyA->m_angularVel, jac.m_angular[0], impA);
		hkVector4f wB; wB.setAddMul(bodyB->m_angularVel, jac.m_angular[1], impB);
		bodyA->m_angularVel = wA;
		bodyB->m_angularVel = wB;
		applied.store<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
	}

	template <typename Accumulator>
	__forceinline void applyAngularImpulse(const hkSimdFloat32& deltaImpulse, const hkp2AngJacobian& jac, Accumulator* __restrict bodyA, Accumulator* __restrict bodyB, hkpSolverElemTemp* __restrict temp)
	{
		hkVector4f impA; impA.setMul(deltaImpulse, bodyA->m_invMasses);
		hkVector4f impB; impB.setMul(deltaImpulse, bodyB->m_invMasses);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
		applied = applied + deltaImpulse;
		hkVector4f wA; wA.setAddMul(bodyA->m_angularVel, jac.m_angular[0], impA);
		hkVector4f wB; wB.setAddMul(bodyB->m_angularVel, jac.m_angular[1], impB);
		bodyA->m_angularVel = wA;
		bodyB->m_angularVel = wB;
		applied.store<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
	}

	template <typename Accumulator>
	__forceinline void applyImpulse(const hkSimdFloat32& deltaImpulse, const hkp1Lin2AngJacobian& jac, Accumulator* __restrict bodyA, Accumulator* __restrict bodyB, hkpSolverElemTemp* __restrict temp)
	{
		hkVector4f impA; impA.setMul(deltaImpulse, bodyA->m_invMasses);
		hkVector4f impB; impB.setMul(deltaImpulse, bodyB->m_invMasses);
		hkVector4f linImpA; linImpA.setBroadcast<3>(impA);
		hkVector4f linImpB; linImpB.setBroadcast<3>(impB);
		linImpA.mul(jac.m_linear0);
		linImpB.mul(jac.m_linear0);
		bodyA->m_linearVel.add(linImpA);
		bodyB->m_linearVel.sub(linImpB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
		bodyA->m_angularVel.add(impA);
		bodyB->m_angularVel.add(impB);
		applied = applied + deltaImpulse;
		applied.store<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
	}

	template <typename Accumulator>
	__forceinline void applyImpulse2Lin2Ang(const hkSimdFloat32& deltaImpulse, const hkp2Lin2AngJacobian& jac, Accumulator* __restrict bodyA, Accumulator* __restrict bodyB, hkpSolverElemTemp* __restrict temp)
	{
		hkVector4f impA; impA.setMul(deltaImpulse, bodyA->m_invMasses);
		hkVector4f impB; impB.setMul(deltaImpulse, bodyB->m_invMasses);
		hkVector4f linImpA; linImpA.setBroadcast<3>(impA);
		hkVector4f linImpB; linImpB.setBroadcast<3>(impB);
		linImpA.mul(jac.m_linear[0]);
		linImpB.mul(jac.m_linear[1]);
		bodyA->m_linearVel.add(linImpA);
		bodyB->m_linearVel.sub(linImpB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
		bodyA->m_angularVel.add(impA);
		bodyB->m_angularVel.add(impB);
		applied = applied + deltaImpulse;
		applied.store<1, HK_IO_NOT_CACHED>(&temp->m_impulseApplied);
	}

	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(const hkp2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customRhs)
	{
		hkVector4f sumD;
		{
			hkVector4f diffA = bodyA->m_angularVel; diffA.sub(bodyA->getSumAngularVel());
			hkVector4f diffB = bodyB->m_angularVel; diffB.sub(bodyB->getSumAngularVel());
			hkVector4f a; a.setMul(diffA, jac.m_angular[0]);
			hkVector4f b; b.setMul(diffB, jac.m_angular[1]);
			sumD.setAdd(a, b);
		}
		hkVector4f sumA; sumA.setMul(bodyA->getSumAngularVel(), jac.m_angular[0]);
		hkVector4f sumB; sumB.setMul(bodyB->getSumAngularVel(), jac.m_angular[1]);
		hkVector4f sumS; sumS.setAdd(sumA, sumB);
		sumS.mul(info.m_invIntegrateVelocityFactor.getComponent<0>() * tau);
		sumD.mul(damping);
		hkVector4f total; total.setAdd(sumD, sumS);
		return customRhs * tau - total.horizontalAdd<3>();
	}

	template <typename Accumulator, typename SolverInfo>
	__forceinline hkSimdFloat32 getAngularDv0UserTau(const hkp2AngJacobian& jac, const Accumulator* __restrict bodyA, const Accumulator* __restrict bodyB, const SolverInfo& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping)
	{
		return getAngularDv0UserTauWithCustomRhs(jac, bodyA, bodyB, info, tau, damping, jac.getAngularRhsSr());
	}
}
namespace hknpAtomSolverFunctions
{
	template <typename Accumulator, typename SolverInfo>
	void getFuturePositions(const SolverInfo& solverInfo, const Accumulator* mA, const hkVector4f& comAInWorld, const hkQuaternionf& coreQworldA, const Accumulator* mB, const hkVector4f& comBInWorld, const hkQuaternionf& coreQworldB, hkQTransform* __restrict futurePosOutA, hkQTransform* __restrict futurePosOutB)
	{
		hkSimdFloat32 dt; dt.load<1, HK_IO_SIMD_ALIGNED>(&solverInfo.m_deltaTime);
		futurePosOutA->m_translation.setAddMul(comAInWorld, mA->m_linearVel, dt);
		futurePosOutB->m_translation.setAddMul(comBInWorld, mB->m_linearVel, dt);
		hkVector4f angA; angA.setMul(mA->m_angularVel, dt);
		hkVector4f angB; angB.setMul(mB->m_angularVel, dt);
		hkSimdFloat32 halfDt = dt * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
		hkQuaternionf dqA; dqA.m_vec.setMul(angA, halfDt); dqA.m_vec.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkQuaternionf dqB; dqB.m_vec.setMul(angB, halfDt); dqB.m_vec.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		futurePosOutA->m_rotation.setMul(dqA, coreQworldA);
		futurePosOutB->m_rotation.setMul(dqB, coreQworldB);
	}

	template <typename AccumulatorPtr>
	void solveLinear3D(const hkMatrix3f& K, const hkSimdFloat32& erp, const hkSimdFloat32& maxImpulse, const hkVector4f& armA, const hkVector4f& armB, const hkVector4f& error, const hkSimdFloat32& invMassA, const hkSimdFloat32& invMassB, const hkQuaternionf& qA, const hkQuaternionf& qB, AccumulatorPtr& regA, AccumulatorPtr& regB, hkpSolverElemTemp* __restrict temps, const hkSimdFloat32& impulsesMultiplier)
	{
		hkVector4f impulse; impulse._setRotatedDir(K, error);
		impulse.mul(erp);
		hkVector4f linImpA; linImpA.setMul(impulse, invMassA);
		hkVector4f linImpB; linImpB.setMul(impulse, invMassB);
		regA->m_linearVel.add(linImpA);
		regB->m_linearVel.sub(linImpB);
		hkVector4f torqA; torqA.setCross(armA, impulse);
		hkVector4f torqB; torqB.setCross(armB, impulse);
		hkVector4f localTorqA; localTorqA._setRotatedInverseDir(qA, torqA);
		hkVector4f localTorqB; localTorqB._setRotatedInverseDir(qB, torqB);
		localTorqA.mul(regA->m_invMasses);
		localTorqB.mul(regB->m_invMasses);
		regA->m_angularVel.add(localTorqA);
		regB->m_angularVel.sub(localTorqB);
		hkVector4f applied; applied.load<3, HK_IO_NATIVE_ALIGNED>(&temps[0].m_impulseApplied);
		applied.addMul(impulse, impulsesMultiplier);
		applied.store<3, HK_IO_NATIVE_ALIGNED>(&temps[0].m_impulseApplied);
	}

	template <typename Accumulator>
	void solveQuatAngular3D(const hkSimdFloat32& erp, const hkSimdFloat32& maxImpulse, const hkQuaternionf& lA, const hkQuaternionf& lB, const hkQuaternionf& qA, const hkQuaternionf& qB, Accumulator* __restrict regA, Accumulator* __restrict regB, hkpSolverElemTemp* __restrict temps, const hkSimdFloat32& impulsesMultiplier);

	template <typename Accumulator>
	void solveDeformableLinConstraint(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableLinSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template <typename Accumulator>
	void solveDeformableAngConstraint(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableAngSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template <typename AccumulatorPtr, typename SolverInfo, typename SolverStep>
	void solveStableBallSocket(const SolverInfo& info, const SolverStep& step, const hknpStableBallSocketSchema& schema, AccumulatorPtr& regA, AccumulatorPtr& regB, hkpSolverElemTemp* __restrict temps)
	{
		hkQTransform futureA, futureB;
		getFuturePositions(info, regA, schema.m_comAinWorld, schema.m_coreQworldA, regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureA, &futureB);
		hkVector4f armA; armA._setRotatedDir(futureA.m_rotation, schema.m_armVecA);
		hkVector4f armB; armB._setRotatedDir(futureB.m_rotation, schema.m_armVecB);
		hkVector4f posA; posA.setAdd(futureA.m_translation, armA);
		hkVector4f posB; posB.setAdd(futureB.m_translation, armB);
		hkVector4f error; error.setSub(posB, posA);
		hkMatrix3f K; K.setIdentity();
		hkSimdFloat32 erp = schema.m_data0.getComponent<1>();
		hkSimdFloat32 maxImp = schema.m_data0.getComponent<2>();
		hkSimdFloat32 invMassA = regA->m_invMasses.getComponent<3>();
		hkSimdFloat32 invMassB = regB->m_invMasses.getComponent<3>();
		hkSimdFloat32 mult = schema.m_comAinWorld.getComponent<3>();
		solveLinear3D(K, erp, maxImp, armA, armB, error, invMassA, invMassB, futureA.m_rotation, futureB.m_rotation, regA, regB, temps, mult);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep, typename Schema>
	void solveStableStiffSpring(const SolverInfo& info, const SolverStep& step, const Schema& schema, Accumulator* __restrict regA, Accumulator* __restrict regB, hkpSolverElemTemp* __restrict temps)
	{
		hkQTransform futureA, futureB;
		getFuturePositions(info, regA, schema.m_comAinWorld, schema.m_coreQworldA, regB, schema.m_comBinWorld, schema.m_coreQworldB, &futureA, &futureB);
		hkVector4f armA; armA._setRotatedDir(futureA.m_rotation, schema.m_armVecA);
		hkVector4f armB; armB._setRotatedDir(futureB.m_rotation, schema.m_armVecB);
		hkVector4f posA; posA.setAdd(futureA.m_translation, armA);
		hkVector4f posB; posB.setAdd(futureB.m_translation, armB);
		hkVector4f delta; delta.setSub(posB, posA);
		hkSimdFloat32 erp = schema.m_data0.getComponent<1>();
		hkVector4f impulse; impulse.setMul(delta, erp);
		hkVector4f linA; linA.setMul(impulse, regA->m_invMasses.getComponent<3>());
		hkVector4f linB; linB.setMul(impulse, regB->m_invMasses.getComponent<3>());
		regA->m_linearVel.add(linA);
		regB->m_linearVel.sub(linB);
		hkVector4f torqA; torqA.setCross(armA, impulse);
		hkVector4f torqB; torqB.setCross(armB, impulse);
		regA->m_angularVel.addMul(torqA, regA->m_invMasses);
		regB->m_angularVel.subMul(torqB, regB->m_invMasses);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NOT_CACHED>(&temps[0].m_impulseApplied);
		applied = applied + impulse.getComponent<0>();
		applied.store<1, HK_IO_NOT_CACHED>(&temps[0].m_impulseApplied);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solveStableAngularConstraint3d(const SolverInfo& info, const SolverStep& step, const hknpStableAngularSchema3d& schema, Accumulator* __restrict regA, Accumulator* __restrict regB, hkpSolverElemTemp* __restrict temps)
	{
		hkQTransform futureA, futureB;
		getFuturePositions(info, regA, schema.m_worldComA, schema.m_coreFromWorldA, regB, schema.m_worldComB, schema.m_coreFromWorldB, &futureA, &futureB);
		hkSimdFloat32 erp = schema.m_data.getComponent<1>();
		hkSimdFloat32 maxImp = schema.m_data.getComponent<2>();
		hkSimdFloat32 mult = schema.m_worldComA.getComponent<3>();
		solveQuatAngular3D(erp, maxImp, schema.m_pivotA, schema.m_pivotB, futureA.m_rotation, futureB.m_rotation, regA, regB, temps, mult);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solveDeformableLinConstraintNpStub(const SolverInfo& solverInfo, const SolverStep& step, const hknpDeformableLinSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkQTransform coreToWorldA, coreToWorldB;
		getFuturePositions(solverInfo, mA, schema.m_worldComA, schema.m_coreFromWorldA, mB, schema.m_worldComB, schema.m_coreFromWorldB, &coreToWorldA, &coreToWorldB);
		solveDeformableLinConstraint(coreToWorldA, coreToWorldB, schema, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solveDeformableAngConstraintNpStub(const SolverInfo& solverInfo, const SolverStep& step, const hknpDeformableAngSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkQTransform coreToWorldA, coreToWorldB;
		getFuturePositions(solverInfo, mA, schema.m_worldComA, schema.m_coreFromWorldA, mB, schema.m_worldComB, schema.m_coreFromWorldB, &coreToWorldA, &coreToWorldB);
		solveDeformableAngConstraint(coreToWorldA, coreToWorldB, schema, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solve1dBilateralWithImpulseLimit(const SolverInfo& info, const SolverStep& step, const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 applied; applied.load<1, HK_IO_NATIVE_ALIGNED>(&temps[0].m_impulseApplied);
		hkSimdFloat32 maxImp = schema.m_jac.m_angular[1].getComponent<3>();
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 negMax = hkSimdFloat32::getConstant<HK_QUADREAL_0>() - maxImp;
		hkSimdFloat32 lo = negMax - applied;
		hkSimdFloat32 hi = maxImp - applied;
		impulse.setMax(lo, impulse);
		impulse.setMin(hi, impulse);
		hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solve1dBilateralUserTau(const SolverInfo& info, const SolverStep& step, const hkpJacobian1dBilateralUserTauSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, tau, damping, schema.m_jac.getRhsSr());
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solve1dLinLimits(const SolverInfo& info, const SolverStep& step, const hkpJacobian1dLinearLimitsSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 minRhs; minRhs.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_minRhs);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NATIVE_ALIGNED>(&temps[0].m_impulseApplied);
		hkSimdFloat32 negApplied = hkSimdFloat32::getConstant<HK_QUADREAL_0>() - applied;
		hkSimdFloat32 effMass = schema.m_jac.getEffMassSr();
		hkSimdFloat32 impulse = (dv0 - minRhs) * effMass;
		if (impulse > negApplied)
		{
			hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
		}
		else
		{
			hkSimdFloat32 maxRhs; maxRhs.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_maxRhs);
			hkSimdFloat32 impulse2 = (dv0 - maxRhs) * effMass;
			if (impulse2 < negApplied)
			{
				hkSolver::applyImpulse(impulse2, schema.m_jac, mA, mB, temps);
			}
		}
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solve1dLinearMotor(const hknpSimulationThreadContext* tl, const SolverInfo& info, const SolverStep& step, const hkpJacobian1dLinearMotorSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		const hkp1dMotorSolverInfo& mi = schema.m_motorSolverInfo;
		hkSimdFloat32 motorVel; motorVel.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_velocity);
		hkSimdFloat32 customRhs = motorVel * step.m_intregratePositionFactor + schema.m_jac.getRhsSr();
		hkSimdFloat32 motorTau; motorTau.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_tau);
		hkSimdFloat32 motorDamping; motorDamping.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImp; maxImp.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImp; minImp.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_minImpulsePerSubstep);
		if (impulse > maxImp)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxImp, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
			impulse = maxImp;
		}
		else if (impulse < minImp)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(minImp, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
			impulse = minImp;
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	void solvePulley(const SolverInfo& info, const SolverStep& step, const hkpJacobian1dPulleySchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv0 = hkSolver::getDv2Lin2Ang(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSolver::applyImpulse2Lin2Ang(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dAngular(const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dAngularSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dAngFriction(const hknpSimulationThreadContext* tl, const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dAngularFrictionSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImpulse; maxImpulse.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_maxImpulse);
		hkSimdFloat32 absImp; absImp.setAbs(impulse);
		if (absImp > maxImpulse)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxImpulse, absImp);
			impulse.setFlipSign(maxImpulse, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dAngLimits(const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dAngularLimitsSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1, HK_IO_SIMD_ALIGNED>(&info.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0UserTau(schema.m_jac, mA, mB, info, tau, damping);
		hkSimdFloat32 applied; applied.load<1, HK_IO_NATIVE_ALIGNED>(&temps[0].m_impulseApplied);
		hkSimdFloat32 negApplied = -applied;
		hkSimdFloat32 minRhs; minRhs.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_minRhs);
		hkSimdFloat32 impulse = (dv0 - minRhs) * schema.m_jac.getEffMassSr();
		if (impulse > negApplied)
		{
			hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, applied, temps);
		}
		else
		{
			hkSimdFloat32 maxRhs; maxRhs.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_maxRhs);
			dv0 = (dv0 - maxRhs) * schema.m_jac.getEffMassSr();
			if (dv0 < negApplied)
			{
				hkSolver::applyAngularImpulse(dv0, schema.m_jac, mA, mB, applied, temps);
			}
		}
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dAngularMotor(const hknpSimulationThreadContext* tl, const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dAngularMotorSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		const hkp1dMotorSolverInfo& mi = schema.m_motorSolverInfo;
		hkSimdFloat32 motorVel; motorVel.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_velocity);
		hkSimdFloat32 customRhs = schema.m_jac.getAngularRhsSr() + motorVel * solverStep.m_intregratePositionFactor;
		hkSimdFloat32 motorTau; motorTau.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_tau);
		hkSimdFloat32 motorDamping; motorDamping.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImp; maxImp.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImp; minImp.load<1, HK_IO_SIMD_ALIGNED>(&mi.m_minImpulsePerSubstep);
		if (impulse > maxImp)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxImp, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
			impulse = maxImp;
		}
		else if (impulse < minImp)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(minImp, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
			impulse = minImp;
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dBilateral(const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dBilateralSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
	}

	template <typename Accumulator, typename SolverInfo, typename SolverStep>
	__forceinline void solve1dFriction(const hknpSimulationThreadContext* tl, const SolverInfo& info, const SolverStep& solverStep, const hkpJacobian1dFrictionSchema& schema, Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, mA, mB, info);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 absImp; absImp.setAbs(impulse);
		hkSimdFloat32 maxImpulse; maxImpulse.load<1, HK_IO_SIMD_ALIGNED>(&schema.m_maxImpulse);
		if (absImp > maxImpulse)
		{
			hkSimdFloat32 factor; factor.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(maxImpulse, absImp);
			impulse.setFlipSign(maxImpulse, impulse);
			factor.store<1, HK_IO_SIMD_ALIGNED>(&temps[1].m_usedImpulseFactor);
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(impulse, schema.m_jac, mA, mB, temps);
	}
}

class hknpConstraintAtomSolver
{
protected:
	static void exportImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo& npInfo, const hknpCsAtomJacRange& jacobians, const hkBlockStreamBase::Range& tempsRange, const hknpSolverSumVelocity* __restrict solverSumVelAStream, hknpSolverVelocity* __restrict solverVelAStream, const hknpSolverSumVelocity* __restrict solverSumVelBStream, hknpSolverVelocity* __restrict solverVelBStream);
	static void solveJacobiansImpl(const hknpSimulationThreadContext* tl, const hknpSolverInfo& npInfo, const hknpSolverStep& solverStepIn, const hknpCsAtomJacRange* jacobians, const hkBlockStreamBase::Range* tempsRange, const hknpSolverSumVelocity* __restrict solverSumVelAStream, hknpSolverVelocity* __restrict solverVelAStream, const hknpSolverSumVelocity* __restrict solverSumVelBStream, hknpSolverVelocity* __restrict solverVelBStream);
};

// src: PC_PDB_2019 0x1417a0f40
void hknpConstraintAtomSolver::solveJacobiansImpl(
	const hknpSimulationThreadContext* tl,
	const hknpSolverInfo& npInfo,
	const hknpSolverStep& solverStepIn,
	const hknpCsAtomJacRange* jacobians,
	const hkBlockStreamBase::Range* tempsRange,
	const hknpSolverSumVelocity* __restrict solverSumVelAStream,
	hknpSolverVelocity* __restrict solverVelAStream,
	const hknpSolverSumVelocity* __restrict solverSumVelBStream,
	hknpSolverVelocity* __restrict solverVelBStream)
{
	hkpSolverInfo info;
	info.m_damping = npInfo.m_damping.getReal();
	info.m_tau = npInfo.m_tau;
	info.m_deltaTime = npInfo.m_subStepDeltaTime.getReal();
	info.m_invIntegrateVelocityFactor.setAll(npInfo.m_dampDivTau);

	hknpAtomSolverStep solverStep;
	solverStep.m_currentStep = solverStepIn.m_currentStep;
	solverStep.m_intregratePositionFactor = solverStepIn.m_intregratePositionFactor;
	solverStep.m_flags = solverStepIn.m_flags;

	hknpCsUint8Reader schemaReader;
	schemaReader.setToRange(jacobians);

	hkBlockStream<unsigned char>::Modifier tempsModifier;
	tempsModifier.setToRange(tempsRange);

	hkPadSpu<hknpSolverVelocity*> solverVel[2];
	solverVel[0] = solverVelAStream;
	solverVel[1] = solverVelBStream;

	hkPadSpu<const hknpSolverSumVelocity*> solverSumVel[2];
	solverSumVel[0] = solverSumVelAStream;
	solverSumVel[1] = solverSumVelBStream;

	hknpVelocityAccumulator mABuffer;
	hknpVelocityAccumulator mBBuffer;
	hknpVelocityAccumulator* __restrict mA = &mABuffer;
	hknpVelocityAccumulator* __restrict mB = &mBBuffer;

	const hkpJacobianSchema* schemasEnd;
	for (const hknpJacobianHeaderSchema* __restrict schemas = schemaReader.access<hknpJacobianHeaderSchema>();
		schemas;
		schemas = schemaReader.advanceAndAccessNext<hknpJacobianHeaderSchema>((int)hkGetByteOffset(schemas, schemasEnd)))
	{
		int tempsCount = *tempsModifier.access<int>();
		hkpSolverElemTemp* __restrict temps = tempsModifier.advanceAndAccessNext<hkpSolverElemTemp>(sizeof(int));
		if ((solverStep.m_flags.val() & 1) && tempsCount > 0)
		{
			hkString::memSet4(temps, 0, (tempsCount * sizeof(hkpSolverElemTemp)) >> 2);
		}

		schemasEnd = hkAddByteOffsetConst((const hkpJacobianSchema*)schemas, schemas->m_schemaSizeDiv16 << 4);
		int flipped = schemas->m_isLinkFlipped;
		hknpSolverVelocity* __restrict velA = &solverVel[flipped].val()[schemas->m_bodyASolverIndex.value()];
		hknpSolverVelocity* __restrict velB = &solverVel[1 - flipped].val()[schemas->m_bodyBSolverIndex.value()];
		const hknpSolverSumVelocity* sumVelA = &solverSumVel[flipped].val()[schemas->m_bodyASolverIndex.value()];
		const hknpSolverSumVelocity* sumVelB = &solverSumVel[1 - flipped].val()[schemas->m_bodyBSolverIndex.value()];

		mA->load(sumVelA, velA);
		mB->load(sumVelB, velB);
		hkpSolverResults* __restrict solverOut = schemas->m_solverResultInMainMemory;
		int srStride = schemas->m_solverResultStriding;
		solverStep.m_headerSchema = schemas;

		hkPadSpu<const hkpJacobianSchema*> com = (const hkpJacobianSchema*)(schemas + 1);

		while (com.val() < schemasEnd)
		{
			const hkpJacobianSchema* __restrict rcom = com.val();
			hkpJacobianSchema::SchemaType type = hkpJacobianSchema::getType(com.val());
			switch (type)
			{
			case hkpJacobianSchema::SCHEMA_TYPE_END:
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_SHIFT_SOLVER_RESULTS_POINTER:
			{
				const hkpJacobianShiftSolverResultsPointerSchema* shift = (const hkpJacobianShiftSolverResultsPointerSchema*)rcom;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * shift->m_numSolverResultsToSkip);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobianShiftSolverResultsPointerSchema));
				break;
			}
			case hkpJacobianSchema::SCHEMA_TYPE_NP_STABLE_BALLSOCKET:
				hknpAtomSolverFunctions::solveStableBallSocket(info, solverStep, *(const hknpStableBallSocketSchema*)com.val(), mA, mB, temps);
				temps += 3;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 3);
				com = hkAddByteOffsetConst(com.val(), sizeof(hknpStableBallSocketSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_NP_STABLE_STIFFSPRING:
				{ const hknpStableStiffSpringSchema* __restrict schema = (const hknpStableStiffSpringSchema*)com.val(); hknpAtomSolverFunctions::solveStableStiffSpring(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hknpStableStiffSpringSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_NP_3D_ANGULAR:
				{ const hknpStableAngularSchema3d* __restrict schema = (const hknpStableAngularSchema3d*)com.val(); hknpAtomSolverFunctions::solveStableAngularConstraint3d(info, solverStep, *schema, mA, mB, temps); }
				temps += 3;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 3);
				com = hkAddByteOffsetConst(com.val(), sizeof(hknpStableAngularSchema3d));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_NP_DEFORMABLE_LIN_3D:
				{ const hknpDeformableLinSchema* __restrict schema = (const hknpDeformableLinSchema*)com.val(); hknpAtomSolverFunctions::solveDeformableLinConstraintNpStub(info, solverStep, *schema, mA, mB, temps); }
				temps += 3;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 3);
				com = hkAddByteOffsetConst(com.val(), sizeof(hknpDeformableLinSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_NP_DEFORMABLE_ANG_3D:
				{ const hknpDeformableAngSchema* __restrict schema = (const hknpDeformableAngSchema*)com.val(); hknpAtomSolverFunctions::solveDeformableAngConstraintNpStub(info, solverStep, *schema, mA, mB, temps); }
				temps += 3;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 3);
				com = hkAddByteOffsetConst(com.val(), sizeof(hknpDeformableAngSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_FRICTION:
				{ const hkpJacobian1dAngularFrictionSchema* schema = (const hkpJacobian1dAngularFrictionSchema*)rcom; hknpAtomSolverFunctions::solve1dAngFriction(tl, info, solverStep, *schema, mA, mB, temps, solverOut); }
				temps += 2;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 2);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dAngularFrictionSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_LIMITS:
				{ const hkpJacobian1dAngularLimitsSchema* schema = (const hkpJacobian1dAngularLimitsSchema*)com.val(); hknpAtomSolverFunctions::solve1dAngLimits(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dAngularLimitsSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR_MOTOR:
				{ const hkpJacobian1dAngularMotorSchema* schema = (const hkpJacobian1dAngularMotorSchema*)com.val(); hknpAtomSolverFunctions::solve1dAngularMotor(tl, info, solverStep, *schema, mA, mB, temps, solverOut); }
				temps += 2;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 2);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dAngularMotorSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_ANGULAR:
				{ const hkpJacobian1dAngularSchema* schema = (const hkpJacobian1dAngularSchema*)rcom; hknpAtomSolverFunctions::solve1dAngular(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dAngularSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL:
				{ const hkpJacobian1dBilateralSchema* schema = (const hkpJacobian1dBilateralSchema*)rcom; hknpAtomSolverFunctions::solve1dBilateral(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dBilateralSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL_WITH_IMPULSE_LIMIT:
				{ const hkpJacobian1dBilateralSchema* __restrict schema = (const hkpJacobian1dBilateralSchema*)com.val(); hknpAtomSolverFunctions::solve1dBilateralWithImpulseLimit(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dBilateralSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_BILATERAL_USER_TAU:
				{ const hkpJacobian1dBilateralUserTauSchema* __restrict schema = (const hkpJacobian1dBilateralUserTauSchema*)com.val(); hknpAtomSolverFunctions::solve1dBilateralUserTau(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dBilateralUserTauSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_FRICTION:
				{ const hkpJacobian1dFrictionSchema* schema = (const hkpJacobian1dFrictionSchema*)rcom; hknpAtomSolverFunctions::solve1dFriction(tl, info, solverStep, *schema, mA, mB, temps, solverOut); }
				temps += 2;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 2);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dFrictionSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_LIMITS:
				{ const hkpJacobian1dLinearLimitsSchema* __restrict schema = (const hkpJacobian1dLinearLimitsSchema*)com.val(); hknpAtomSolverFunctions::solve1dLinLimits(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dLinearLimitsSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_LINEAR_MOTOR:
				{ const hkpJacobian1dLinearMotorSchema* __restrict schema = (const hkpJacobian1dLinearMotorSchema*)com.val(); hknpAtomSolverFunctions::solve1dLinearMotor(tl, info, solverStep, *schema, mA, mB, temps, solverOut); }
				temps += 2;
				solverOut = hkAddByteOffset(solverOut, (short)srStride * 2);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dLinearMotorSchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_1D_PULLEY:
				{ const hkpJacobian1dPulleySchema* __restrict schema = (const hkpJacobian1dPulleySchema*)com.val(); hknpAtomSolverFunctions::solvePulley(info, solverStep, *schema, mA, mB, temps); }
				temps += 1;
				solverOut = hkAddByteOffset(solverOut, (short)srStride);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobian1dPulleySchema));
				break;
			case hkpJacobianSchema::SCHEMA_TYPE_SET_MASS:
			{
				const hkpJacobianSetMassSchema* setMass = (const hkpJacobianSetMassSchema*)rcom;
				mA->m_invMasses = setMass->m_invMass0;
				mB->m_invMasses = setMass->m_invMass1;
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobianSetMassSchema));
				break;
			}
			case hkpJacobianSchema::SCHEMA_TYPE_SET_CENTER_OF_MASS:
			{
				const hkpJacobianSetCenterOfMassSchema* setCom = (const hkpJacobianSetCenterOfMassSchema*)rcom;
				hkVector4f deltaVelA; deltaVelA._setRotatedDir(setCom->m_angToLinVelA, mA->m_angularVel);
				hkVector4f deltaVelB; deltaVelB._setRotatedDir(setCom->m_angToLinVelB, mB->m_angularVel);
				hkVector4f deltaSumVelA; deltaSumVelA._setRotatedDir(setCom->m_angToLinVelA, mA->m_sumAngularVel);
				hkVector4f deltaSumVelB; deltaSumVelB._setRotatedDir(setCom->m_angToLinVelB, mB->m_sumAngularVel);
				mA->m_linearVel.add(deltaVelA);
				mA->m_sumLinearVel.add(deltaSumVelA);
				mB->m_linearVel.add(deltaVelB);
				mB->m_sumAngularVel.add(deltaSumVelB);
				com = hkAddByteOffsetConst(com.val(), sizeof(hkpJacobianSetCenterOfMassSchema));
				break;
			}
			default:
				com = schemasEnd;
				break;
			}
		}

		mA->store(velA);
		mB->store(velB);

		tempsModifier.advanceAndAccessNext<hkpSolverElemTemp>(tempsCount * (int)sizeof(hkpSolverElemTemp));
	}

	if (solverStepIn.isLastIteration())
	{
		exportImpl(tl, npInfo, *jacobians, *tempsRange, solverSumVelAStream, solverVelAStream, solverSumVelBStream, solverVelBStream);
	}
}
