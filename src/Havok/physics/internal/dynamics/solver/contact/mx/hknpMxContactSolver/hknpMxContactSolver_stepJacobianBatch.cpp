#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hknpMxContactSolver
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"

class hknpSimulationThreadContext;
struct hknpManifoldCollisionCache;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpContactJacobian;
struct hknpStreamContactJacobian;

struct hknpBodyId
{
	hkUint32 m_value;
};

class hkCommand
{
public:
	hkUint16 m_sizePaddedTo16;
	hkUint8 m_filterBits;
	hkUint8 m_primaryType;
	hkUint16 m_secondaryType;
};


// Contact cache the solver reports the applied impulses into.
struct hknpManifoldCollisionCache
{
	hkUint8 m_pad0[0xb];
	hkUint8 m_propertiesOffsetDiv16;
	hkUint8 m_pad1[0x15 - 0xc];
	hkUint8 m_propertyKeysUsed;
	hkUint8 m_pad2[0x18 - 0x16];
	hkUint32 m_propertyOffsets;
	hkUint32 m_pad3;
	hkHalf m_frictionRhsMultiplier;

	__forceinline hkFloat32* getImpulsesApplied()
	{
		const int hasExtra = m_propertyKeysUsed & 1;
		const int propertySize = HK_NEXT_MULTIPLE_OF(16, (m_propertyOffsets & 0xf) * 4) * (1 - hasExtra);
		return reinterpret_cast<hkFloat32*>(reinterpret_cast<char*>(this) + (propertySize + (m_propertiesOffsetDiv16 + hasExtra * 4) * 16));
	}
};

namespace hknpContactJacobianTypes
{
	struct HeaderData
	{
		hkUint32 m_solverVelIdA;
		hkUint32 m_solverVelIdB;
		hknpBodyId m_bodyIdA;
		hknpBodyId m_bodyIdB;
		hkUint32 m_shapeKeyA;
		hkUint32 m_shapeKeyB;
		hkUint8 m_cellIndexA;
		hkUint8 m_cellIndexB;
		hkUint8 m_manifoldType;
		hkUint8 m_isLinkFlipped;
		hkUint8 m_numContactPoints;
		hkUint8 m_enableFriction;
		hkUint8 m_fractionOfClippedImpulseToApply;
		hkUint8 m_pad3;
		hkUint32 m_enabledModifiers;
		hkUint32 m_pad4;
		hknpManifoldCollisionCache* m_manifoldCache;
	};

	template <int MXLENGTH>
	struct ContactPointData
	{
		hkMxHalf8<MXLENGTH> m_angular;
		hkFloat32 m_effectiveMass[MXLENGTH];
		hkFloat32 m_rhs[MXLENGTH];
		hkFloat32 m_pad[2 * MXLENGTH];
	};
}

struct hknpContactFrictionJacobian
{
	hkFloat32 m_frictionEffMass[3];
	hkFloat32 m_frictionRadius;
	hkFloat32 m_frictionRhs[3];
	hkFloat32 m_maxFrictionImpulse;
	hkHalf m_deltaFrictionRhs[4];
	hkUint64 m_pad;
	hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

namespace hknpMxContactJacobianPacking
{
	// Unpacks the angular rows of four manifolds: every row holds one component of all of them.
	// Q14: INFERRED: only the four-manifold branch of unpackContactPointAngular calls it, and the row layout is an assumption. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	__forceinline void unpack(const hkMxVectorf<3>& rows, hkVector4f* __restrict v0, hkVector4f* __restrict v1)
	{
		hkMatrix4f packed; rows.storeTransposed4(packed);
		hkHalf8Util::unpackInterleaved(packed.getColumn<0>(), &v0[0], &v1[0]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<1>(), &v0[1], &v1[1]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<2>(), &v0[2], &v1[2]);
		hkHalf8Util::unpackInterleaved(packed.getColumn<3>(), &v0[3], &v1[3]);
	}
}

template <int MXLENGTH>
struct hknpMxContactJacobianBase
{
	hknpContactJacobianTypes::HeaderData m_manifoldData[MXLENGTH];
	hkUint8 m_disableNegImpulseClip;
	hkUint8 m_useIncreasedIterations;
	hkUint8 m_maxNumContactPoints;
	hkUint8 m_executeLastIterationOnly;
	hkFloat32 m_maxImpulsePerStep[MXLENGTH];
	__declspec(align(16)) hkFloat32 m_massChangerData[MXLENGTH];
	hkVector4f m_linear0[MXLENGTH];
	hknpContactJacobianTypes::ContactPointData<MXLENGTH> m_contactPointData[4];
	hknpContactFrictionJacobian m_friction[MXLENGTH];

	__forceinline static int getSizeOfJacobian() { return sizeof(hknpMxContactJacobianBase<MXLENGTH>); }

	__forceinline void unpackContactPointAngular(int pointIndex, hkMxVectorf<MXLENGTH>& angA, hkMxVectorf<MXLENGTH>& angB) const
	{
		if (MXLENGTH == 1)
		{
			m_contactPointData[pointIndex].m_angular.unpack(angA, angB);
		}
		else
		{
			// Q14: INFERRED: the angular rows of four manifolds. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
			hknpMxContactJacobianPacking::unpack(reinterpret_cast<const hkMxVectorf<3>&>(m_contactPointData[pointIndex].m_angular), angA.m_vec.v, angB.m_vec.v);
		}
	}
};

struct hknpContactSolverTemp
{
	hkFloat32 m_impulseApplied[4];
};

// Velocity of one body as the solver keeps it: linear and angular in 6 floats, then the packed inverse inertia and mass.
class hknpSolverVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline void getLinearVelocity(hkVector4f& v) const { v.load<4>(m_linearVelocity); }
	__forceinline void getAngularVelocity(hkVector4f& v) const { v.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity); v.zeroComponent(3); }
	__forceinline void getInvInertia(hkVector4f& v) const
	{
		hkHalf8Util::unpackSecond(*reinterpret_cast<const hkVector4f*>(&m_angularVelocity[1]), v);
	}
	__forceinline void setVelocity(hkVector4fParameter linVel, hkVector4fParameter angVel)
	{
		hkVector4f angYZX; angYZX.setPermutation<hkVectorPermutation::YZXX>(angVel);
		reinterpret_cast<hkVector4f*>(m_linearVelocity)->setXYZ_W(linVel, angYZX);
		angYZX.store<2>(&m_angularVelocity[1]);
	}
};

struct hknpSolverStep
{
	enum { FIRST_ITERATION = 1, LAST_ITERATION = 2 };

	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;

	__forceinline hkBool32 isFirstIteration() const { return m_flags & FIRST_ITERATION; }
	__forceinline hkBool32 isLastIteration() const { return m_flags & LAST_ITERATION; }
};

template <int MXLENGTH>
struct SolverVelocityPointers
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hkPadSpu<hknpSolverVelocity*> m_solverVel[2];
	hknpSolverVelocity* m_solverVelA[MXLENGTH];
	hknpSolverVelocity* m_solverVelB[MXLENGTH];
	hkUint32 m_isAnyDynamicB;

	__forceinline SolverVelocityPointers() : m_isAnyDynamicB(0) {}

	template <int I>
	__forceinline void exec()
	{
		const int isLinkFlipped = m_jac->m_manifoldData[I].m_isLinkFlipped;
		m_solverVelA[I] = m_solverVel[isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdA;
		m_solverVelB[I] = m_solverVel[1 - isLinkFlipped] + m_jac->m_manifoldData[I].m_solverVelIdB;
		m_isAnyDynamicB |= m_jac->m_manifoldData[I].m_solverVelIdB;
	}
};

struct hknpEventType
{
	enum Enum { MANIFOLD_STATUS = 1, CONTACT_IMPULSE = 3, CONTACT_IMPULSE_CLIPPED = 4 };
};

// Event of the physics engine: a command of the event dispatcher.
struct hknpEvent : public hkCommand
{
	__forceinline hknpEvent(hknpEventType::Enum type, int sizeInBytes)
	{
		m_filterBits = 0;
		m_primaryType = 3;
		m_secondaryType = hkUint16(type);
		m_sizePaddedTo16 = hkUint16(HK_NEXT_MULTIPLE_OF(16, sizeInBytes));
	}
};

struct hknpBinaryBodyEvent : public hknpEvent
{
	hknpBodyId m_bodyIds[2];

	__forceinline hknpBinaryBodyEvent(hknpEventType::Enum type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpEvent(type, sizeInBytes)
	{
		m_bodyIds[0] = bodyIdA;
		m_bodyIds[1] = bodyIdB;
	}
};

// Event of the contact solver about one manifold.
struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
	const void* m_contactJacobian;
	hkUint8 m_manifoldIndex;
	hkUint8 m_contactSolverType;

	hknpContactSolverEvent(hknpEventType::Enum type, int sizeInBytes, hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpBinaryBodyEvent(type, sizeInBytes, bodyIdA, bodyIdB)
	{
		m_contactJacobian = 0;
		m_manifoldIndex = 0;
		m_contactSolverType = 2;
	}
};

struct hknpInternalCommand
{
	enum Type { MOTION_WELD_TOI = 3 };
};

// Internal command sent when the solver clipped the impulse of a time-of-impact manifold.
struct hknpMotionWeldTOICommand : public hknpContactSolverEvent
{
	__forceinline hknpMotionWeldTOICommand(hknpBodyId bodyIdA, hknpBodyId bodyIdB) : hknpContactSolverEvent(hknpEventType::Enum(hknpInternalCommand::MOTION_WELD_TOI), sizeof(hknpMotionWeldTOICommand), bodyIdA, bodyIdB)
	{
		m_primaryType = 2;
	}
};

class hknpModifier
{
public:
	struct ContactSolverCallbackInput
	{
		const void* m_jacobian;
		const void* m_jacobianPpu;
		hknpManifoldCollisionCache* m_manifoldCache;
		int m_manifoldIndex;
		hkBool32 m_wasClipped;
	};

	virtual ~hknpModifier();
	// only the table slots of the next four matter here: their parameters are left out
	virtual void getEnabledFunctions();
	virtual void manifoldCreatedCallback();
	virtual void manifoldProcessCallback();
	virtual void manifoldDestroyedCallback();
	virtual void postContactJacobianSetup(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
		const hknpManifoldCollisionCache* cache, const hknpManifold* manifold, hknpContactJacobian* jacobian, int manifoldIndex);
	virtual void postContactJacobianReused(const hknpSimulationThreadContext& tl, const hknpSolverInfo& solverInfo, const hknpCdBodyBase& cdBodyA, const hknpCdBodyBase& cdBodyB,
		hknpManifoldCollisionCache* cache, hknpStreamContactJacobian* jacobian);
	virtual void postContactSolve(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkVector4f& contactImpulses, hkFloat32 frictionFactor);
	virtual void postContactImpulseClipped(const hknpSimulationThreadContext& tl, const ContactSolverCallbackInput& input, const hkFloat32& sumImpulsesUnclipped, const hkFloat32& sumImpulses);
};

class hknpModifierManager
{
public:
	enum FunctionType { FUNCTION_POST_CONTACT_SOLVE = 4, FUNCTION_POST_CONTACT_IMPULSE_CLIPPED = 5 };

	struct ModifierEntry
	{
		hkUint32 m_enablingFlags;
		hknpModifier* m_modifier;
	};
	struct ModifierEntries
	{
		hkUint32 m_allEnablingFlags;
		int m_numModifiers;
		ModifierEntry m_entries[8];
	};

	__forceinline hkBool32 isEnabled(FunctionType type, hkFlags<FunctionType, hkUint32> flags) const { return flags.anyIsSet(m_modifiersPerFunction[type].m_allEnablingFlags); }

	ModifierEntries m_modifiersPerFunction[6];
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<void*> m_world;
	hkPadSpu<const void*> m_qualities;
	hkPadSpu<hkUint32> m_numQualities;
	hkPadSpu<const void*> m_materials;
	hkPadSpu<hkUint32> m_numMaterials;
	hkPadSpu<const void*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkUint8 m_pad[0x3a0 - 0x38];
	hkPadSpu<hkBlockStreamCommandWriter*> m_commandWriter;

	__forceinline void execCommand(const hkCommand& command) const { m_commandWriter->exec(command); }
};

// Velocities, masses and accumulated impulses of the bodies of one Mx contact jacobian, which holds one or four manifolds.
// A contact value (rhs, impulse, activity) holds one number per manifold: manifold k uses component k, vector k and element k of temps.
template <int MXLENGTH, int DYNAMIC_B>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	// Q14: INFERRED: 8 bytes lie between m_jac and m_temps. This function never uses them; the name and the type of the member are not known.
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<MXLENGTH> m_linear0;
	hkMxVectorf<MXLENGTH> m_linVelA;
	hkMxVectorf<MXLENGTH> m_angVelA;
	hkMxVectorf<MXLENGTH> m_invInertiaA;
	hkMxVectorf<MXLENGTH> m_linVelB;
	hkMxVectorf<MXLENGTH> m_angVelB;
	hkMxVectorf<MXLENGTH> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;

	enum { IS_DYNAMIC_B = DYNAMIC_B };

	__forceinline VelocitiesForContactPoints(const hknpMxContactJacobianBase<MXLENGTH>* jac, hknpContactSolverTemp* temps) : m_jac(jac), m_temps(temps) {}

	__forceinline void zeroSumImpulses()
	{
		m_sumImpulses.setZero();
		m_sumImpulsesUnclipped.setZero();
	}


	template <int CALC_MAX_DV, int USE_MASK>
	void calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv);
};

namespace hknpContactSolverFunctions
{
	// Velocity change a contact point still needs along the normal.
	template <int MXLENGTH, int DYNAMIC_B>
	__forceinline void calcDv(const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& linVelA, const hkMxVectorf<MXLENGTH>& linVelB, const hkMxVectorf<MXLENGTH>& angVelA, const hkMxVectorf<MXLENGTH>& angVelB,
		hkSimdFloat32Parameter rhs, hkSimdFloat32& dv)
	{
		hkMxVectorf<MXLENGTH> linVel;
		hkMxVectorf<MXLENGTH> relVel;
		if (DYNAMIC_B)
		{
			linVel.setSub(linVelA, linVelB);
			hkMxVectorf<MXLENGTH> relVelB; relVelB.setMul(angVelB, angB);
			relVel.setAddMul(relVelB, angVelA, angA);
		}
		else
		{
			linVel = linVelA;
			relVel.setMul(angVelA, angA);
		}
		relVel.addMul(linear0, linVel);
		hkVector4f dotsF4; relVel.horizontalAdd<3>(dotsF4);
		hkSimdFloat32 dots; dots.m_real = dotsF4.m_quad;
		dv = rhs - dots;
	}


	// Clips the impulse of a contact point against zero and against the largest impulse of the manifold.
	template <int MXLENGTH>
	__forceinline void clipImpulse(const hknpMxContactJacobianBase<MXLENGTH>* __restrict jac, hkSimdFloat32Parameter impulseApplied, hkSimdFloat32& impulse, hkSimdFloat32& sumImpulsesUnclipped)
	{
		hkVector4fComparison noClip; noClip.set((hkVector4ComparisonMask::Mask)((-(int)jac->m_disableNegImpulseClip) & 0xf));
		hkSimdFloat32 minImpulse; minImpulse = -impulseApplied;
		minImpulse.setSelect(noClip, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), minImpulse);
		impulse.setMax(minImpulse, impulse);
		sumImpulsesUnclipped.add(impulse);

		hkVector4f maxImpulseF4; maxImpulseF4.load<MXLENGTH, HK_IO_NATIVE_ALIGNED>(jac->m_maxImpulsePerStep);
		hkSimdFloat32 maxImpulse; maxImpulse = maxImpulseF4.getComponent<0>();
		// Q14: INFERRED: component k is the largest impulse of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			maxImpulse.m_real = maxImpulseF4.m_quad;
		}
		const hkVector4fComparison isClipped = maxImpulse.less(impulse);
		if (isClipped.anyIsSet())
		{
			hkSimdFloat32 fraction; fraction.setFromUint8(jac->m_manifoldData[0].m_fractionOfClippedImpulseToApply);
			// Q14: INFERRED: component k is the clip fraction of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
			if (MXLENGTH > 1)
			{
				hkSimdFloat32 fraction1; fraction1.setFromUint8(jac->m_manifoldData[(MXLENGTH > 1) ? 1 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction2; fraction2.setFromUint8(jac->m_manifoldData[(MXLENGTH > 2) ? 2 : 0].m_fractionOfClippedImpulseToApply);
				hkSimdFloat32 fraction3; fraction3.setFromUint8(jac->m_manifoldData[(MXLENGTH > 3) ? 3 : 0].m_fractionOfClippedImpulseToApply);
				hkVector4f fractions; fractions.set(fraction, fraction1, fraction2, fraction3);
				fraction.m_real = fractions.m_quad;
			}
			impulse.setSelect(isClipped, fraction * hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>() * maxImpulse, impulse);
		}
	}

	// Applies the impulse of a contact point to the velocities of both bodies.
	template <int MXLENGTH>
	__forceinline void applyImpulseAB(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA, const hkMxVectorf<MXLENGTH>& angB,
		const hkMxVectorf<MXLENGTH>& invInertiaA, const hkMxVectorf<MXLENGTH>& invInertiaB,
		hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& linVelB, hkMxVectorf<MXLENGTH>& angVelA, hkMxVectorf<MXLENGTH>& angVelB)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: vector k holds the impulse of manifold k in all components. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			impulses.m_vec.v[0].setBroadcast<0>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 1) ? 1 : 0].setBroadcast<1>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 2) ? 2 : 0].setBroadcast<2>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 3) ? 3 : 0].setBroadcast<3>(impulseF4);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dAngB; dAngB.setMul(impulses, invInertiaB);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		hkMxVectorf<MXLENGTH> dLinB; dLinB.setScalarBroadcast<3>(dAngB);
		dLinA.mul(linear0);
		dLinB.mul(linear0);
		dAngA.mul(angA);
		dAngB.mul(angB);
		linVelA.setAdd(linVelA, dLinA);
		linVelB.setSub(linVelB, dLinB);
		angVelA.setAdd(angVelA, dAngA);
		angVelB.setAdd(angVelB, dAngB);
	}

	// Applies the impulse of a contact point to body A only.
	template <int MXLENGTH>
	__forceinline void applyImpulseA(hkSimdFloat32Parameter impulse, const hkMxVectorf<MXLENGTH>& linear0, const hkMxVectorf<MXLENGTH>& angA,
		const hkMxVectorf<MXLENGTH>& invInertiaA, hkMxVectorf<MXLENGTH>& linVelA, hkMxVectorf<MXLENGTH>& angVelA)
	{
		hkMxVectorf<MXLENGTH> impulses; impulses.setAll(impulse);
		// Q14: INFERRED: vector k holds the impulse of manifold k in all components. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f impulseF4; impulseF4.m_quad = impulse.m_real;
			impulses.m_vec.v[0].setBroadcast<0>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 1) ? 1 : 0].setBroadcast<1>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 2) ? 2 : 0].setBroadcast<2>(impulseF4);
			impulses.m_vec.v[(MXLENGTH > 3) ? 3 : 0].setBroadcast<3>(impulseF4);
		}
		hkMxVectorf<MXLENGTH> dAngA; dAngA.setMul(impulses, invInertiaA);
		hkMxVectorf<MXLENGTH> dLinA; dLinA.setScalarBroadcast<3>(dAngA);
		dLinA.mul(linear0);
		dAngA.mul(angA);
		linVelA.setAdd(linVelA, dLinA);
		angVelA.setAdd(angVelA, dAngA);
	}
}

template <int MXLENGTH, int DYNAMIC_B>
template <int CALC_MAX_DV, int USE_MASK>
__forceinline void VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B>::calculateAndApplyNormalForces(int pointIndex, const hkVector4fComparison* __restrict mask, hkVector4f* __restrict maxDv)
{
	hkMxVectorf<MXLENGTH> angA, angB;
	m_jac->unpackContactPointAngular(pointIndex, angA, angB);
	hkSimdFloat32 rhs; rhs.load<1>(m_jac->m_contactPointData[pointIndex].m_rhs);
	// Q14: INFERRED: component k is the right hand side of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkVector4f rhsF4; rhsF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_rhs);
		rhs.m_real = rhsF4.m_quad;
	}
	hkSimdFloat32 dv;
	hknpContactSolverFunctions::calcDv<MXLENGTH, DYNAMIC_B>(m_linear0, angA, angB, m_linVelA, m_linVelB, m_angVelA, m_angVelB, rhs, dv);
	hkSimdFloat32 impulseApplied; impulseApplied.load<1>(&m_temps->m_impulseApplied[pointIndex]);
	// Q14: INFERRED: component k is the impulse applied so far of manifold k, from its own temps. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkSimdFloat32 impulse1; impulse1.load<1>(&m_temps[1].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse2; impulse2.load<1>(&m_temps[2].m_impulseApplied[pointIndex]);
		hkSimdFloat32 impulse3; impulse3.load<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		hkVector4f impulses; impulses.set(impulseApplied, impulse1, impulse2, impulse3);
		impulseApplied = hkSimdFloat32::convert(impulses.m_quad);
	}
	hkSimdFloat32 activity; activity.setMax(dv, impulseApplied);
	// Q14: INFERRED: manifolds the mask leaves out count as not active. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (USE_MASK && MXLENGTH > 1)
	{
		activity.zeroIfFalse(*mask);
	}
	hkBool32 isActive = activity.isGreaterZero();
	// Q14: INFERRED: the point is solved if it is active in any of the manifolds. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hkVector4f activityF4; activityF4.m_quad = activity.m_real;
		isActive = activityF4.greaterZero().anyIsSet();
	}
	if (isActive)
	{
		if (CALC_MAX_DV)
		{
			hkVector4f dvF4; dvF4.setAll(dv);
			maxDv->setMax(*maxDv, dvF4);
		}
		hkSimdFloat32 effMass; effMass.load<1>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
		// Q14: INFERRED: component k is the effective mass of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f effMassF4; effMassF4.load<MXLENGTH>(m_jac->m_contactPointData[pointIndex].m_effectiveMass);
			effMass.m_real = effMassF4.m_quad;
		}
		hkSimdFloat32 impulse; impulse.setMul(effMass, dv);
		hknpContactSolverFunctions::clipImpulse<MXLENGTH>(m_jac, impulseApplied, impulse, m_sumImpulsesUnclipped);
		m_sumImpulses.add(impulse);
		if (DYNAMIC_B)
		{
			hknpContactSolverFunctions::applyImpulseAB<MXLENGTH>(impulse, m_linear0, angA, angB, m_invInertiaA, m_invInertiaB, m_linVelA, m_linVelB, m_angVelA, m_angVelB);
		}
		else
		{
			hknpContactSolverFunctions::applyImpulseA<MXLENGTH>(impulse, m_linear0, angA, m_invInertiaA, m_linVelA, m_angVelA);
		}
		const hkSimdFloat32 newImpulse = impulse + impulseApplied;
		newImpulse.store<1>(&m_temps->m_impulseApplied[pointIndex]);
		// Q14: INFERRED: component k goes back to the temps of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
		if (MXLENGTH > 1)
		{
			hkVector4f newImpulses; newImpulses.m_quad = newImpulse.m_real;
			newImpulses.getComponent<1>().store<1>(&m_temps[1].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<2>().store<1>(&m_temps[2].m_impulseApplied[pointIndex]);
			newImpulses.getComponent<3>().store<1>(&m_temps[3].m_impulseApplied[pointIndex]);
		}
	}
}

// Calls exec<0> to exec<N - 1> of an operation, one per lane of an Mx element.
template <int N>
struct hkMxLoop
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation)
	{
		hkMxLoop<N - 1>::exec(operation);
		operation.template exec<N - 1>();
	}
};

template <>
struct hkMxLoop<0>
{
	template <typename Operation>
	static __forceinline void exec(Operation& operation) {}
};

template <int MXLENGTH>
struct LoadVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	hkMxVectorf<MXLENGTH>* m_linVel;
	hkMxVectorf<MXLENGTH>* m_angVel;
	hkMxVectorf<MXLENGTH>* m_invInertia;

	__forceinline LoadVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>* linVel, hkMxVectorf<MXLENGTH>* angVel, hkMxVectorf<MXLENGTH>* invInertia)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel), m_invInertia(invInertia) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->getLinearVelocity(m_linVel->m_vec.v[I]);
		m_solverVel[I]->getAngularVelocity(m_angVel->m_vec.v[I]);
		m_solverVel[I]->getInvInertia(m_invInertia->m_vec.v[I]);
	}
};

template <int MXLENGTH>
struct SaveVelocities
{
	hknpSolverVelocity* const* m_solverVel;
	const hkMxVectorf<MXLENGTH>* m_linVel;
	const hkMxVectorf<MXLENGTH>* m_angVel;

	__forceinline SaveVelocities(hknpSolverVelocity* const* solverVel, const hkMxVectorf<MXLENGTH>* linVel, const hkMxVectorf<MXLENGTH>* angVel)
		: m_solverVel(solverVel), m_linVel(linVel), m_angVel(angVel) {}

	template <int I>
	__forceinline void exec()
	{
		m_solverVel[I]->setVelocity(m_linVel->m_vec.v[I], m_angVel->m_vec.v[I]);
	}
};

template <int MXLENGTH>
__forceinline void getVelocities(hknpSolverVelocity* const* solverVel, hkMxVectorf<MXLENGTH>& linVel, hkMxVectorf<MXLENGTH>& angVel, hkMxVectorf<MXLENGTH>& invInertia)
{
	LoadVelocities<MXLENGTH> load(solverVel, &linVel, &angVel, &invInertia);
	hkMxLoop<MXLENGTH>::exec(load);
}

template <int MXLENGTH>
__forceinline void setVelocities(const hkMxVectorf<MXLENGTH>& linVel, const hkMxVectorf<MXLENGTH>& angVel, hknpSolverVelocity* const* solverVel)
{
	SaveVelocities<MXLENGTH> save(solverVel, &linVel, &angVel);
	hkMxLoop<MXLENGTH>::exec(save);
}

// Exports the solved impulses back into the contact caches.
template <int MXLENGTH>
struct ExportRhs
{
	const hknpMxContactJacobianBase<MXLENGTH>* m_jac;
	hknpContactSolverTemp* m_temps;
	hkVector4f m_frictionFactor;
	hkFloat32* m_impulsesOut[MXLENGTH];
	hkHalf* m_frictionOut[MXLENGTH];

	template <int I>
	__forceinline void exec()
	{
		if (m_jac->m_manifoldData[I].m_manifoldCache)
		{
			hkFloat32* __restrict impulsesOut = m_impulsesOut[I];
			hkVector4f factor; factor.setBroadcast<I>(m_frictionFactor);
			hkVector4f impulses; impulses.load<4>(m_temps[I].m_impulseApplied);
			impulses.store<4>(impulsesOut);
			factor.store<1, HK_IO_NATIVE_ALIGNED, HK_ROUND_TRUNCATE>(m_frictionOut[I]);
		}
	}
};

namespace hknpContactSolverFunctions
{
	// Error of the three friction rows (two linear, one angular): the right hand side minus the current velocity along each row.
	template <int I, typename VELOCITIES>
	__forceinline void calcFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, const VELOCITIES& vel, hkVector4f& dv)
	{
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);

		hkVector4f d0; d0.setMul(ang0A, vel.m_angVelA.template getVector<I>());
		hkVector4f d1; d1.setMul(ang1A, vel.m_angVelA.template getVector<I>());
		hkVector4f d2; d2.setMul(ang2A, vel.m_angVelA.template getVector<I>());

		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			d0.addMul(ang0B, vel.m_angVelB.template getVector<I>());
			d1.addMul(ang1B, vel.m_angVelB.template getVector<I>());
			d2.addMul(ang2B, vel.m_angVelB.template getVector<I>());

			hkVector4f linVel; linVel.setSub(vel.m_linVelA.template getVector<I>(), vel.m_linVelB.template getVector<I>());
			d0.addMul(lin0, linVel);
			d1.addMul(lin1, linVel);
		}
		else
		{
			d0.addMul(lin0, vel.m_linVelA.template getVector<I>());
			d1.addMul(lin1, vel.m_linVelA.template getVector<I>());
		}

		// d0, d1, d2 hold the products of one row each: transpose them, then add the columns.
		{
			const hkQuadFloat32 tmp = _mm_unpacklo_ps(d0.m_quad, d1.m_quad);
			const hkQuadFloat32 columnTmp = _mm_shuffle_ps(_mm_unpackhi_ps(d0.m_quad, d1.m_quad), d2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
			d0.m_quad = _mm_movelh_ps(tmp, d2.m_quad);
			d1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(d0.m_quad, tmp), d2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
			d2.m_quad = columnTmp;
		}
		hkVector4f dots; dots.setAdd(d0, d1);
		dots.add(d2);

		hkVector4f rhs; rhs.load<4>(jac->m_frictionRhs);
		hkVector4f deltaRhs; deltaRhs.load<4>(jac->m_deltaFrictionRhs);
		rhs.addMul(solverStep.m_intregratePositionFactor, deltaRhs);
		dv.setSub(rhs, dots);
	}

	// Applies the three friction impulses (two linear, one angular) to the velocities of the bodies.
	// solverStep and temps are parameters of the original function; it does not use them.
	template <int I, typename VELOCITIES>
	__forceinline void applyFrictionImpulse3(const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep, VELOCITIES& vel, const hkVector4f& impulse, hknpContactSolverTemp* temps)
	{
		hkVector4f invInertiaB, dLin0B, dAng0B, linVelB, angVelB, dLin1B, dAng1B, dAng2B;
		hkVector4f lin0, lin1; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0, &lin1);
		hkVector4f ang0A, ang0B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &ang0A, &ang0B);
		hkVector4f invInertiaA; vel.m_invInertiaA.template getVector<I>(invInertiaA);
		hkVector4f dAng0A; dAng0A.setMul(invInertiaA, ang0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_invInertiaB.template getVector<I>(invInertiaB);
			dLin0B.setMul(invInertiaB.getComponent<3>(), lin0);
		}
		hkVector4f dLin0A; dLin0A.setMul(invInertiaA.getComponent<3>(), lin0);
		hkVector4f linVelA; vel.m_linVelA.template getVector<I>(linVelA);
		const hkSimdFloat32 impulse0 = impulse.getComponent<0>();
		linVelA.addMul(impulse0, dLin0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng0B.setMul(invInertiaB, ang0B);
		}
		hkVector4f angVelA; vel.m_angVelA.template getVector<I>(angVelA);
		angVelA.addMul(impulse0, dAng0A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template getVector<I>(linVelB);
			linVelB.subMul(impulse0, dLin0B);
			vel.m_angVelB.template getVector<I>(angVelB);
			angVelB.addMul(impulse0, dAng0B);
		}
		hkVector4f ang1A, ang1B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &ang1A, &ang1B);
		hkVector4f dAng1A; dAng1A.setMul(invInertiaA, ang1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dLin1B.setMul(invInertiaB.getComponent<3>(), lin1);
		}
		hkVector4f dLin1A; dLin1A.setMul(invInertiaA.getComponent<3>(), lin1);
		const hkSimdFloat32 impulse1 = impulse.getComponent<1>();
		linVelA.addMul(impulse1, dLin1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng1B.setMul(invInertiaB, ang1B);
		}
		angVelA.addMul(impulse1, dAng1A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			linVelB.subMul(impulse1, dLin1B);
			angVelB.addMul(impulse1, dAng1B);
		}
		hkVector4f ang2A, ang2B; hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &ang2A, &ang2B);
		hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
		const hkSimdFloat32 impulse2 = impulse.getComponent<2>();
		const hkSimdFloat32 angImpulse = impulse2 * frictionRadius;
		hkVector4f dAng2A; dAng2A.setMul(invInertiaA, ang2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			dAng2B.setMul(invInertiaB, ang2B);
		}
		angVelA.addMul(angImpulse, dAng2A);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			angVelB.addMul(angImpulse, dAng2B);
		}
		vel.m_linVelA.template setVector<I>(linVelA);
		vel.m_angVelA.template setVector<I>(angVelA);
		if (VELOCITIES::IS_DYNAMIC_B)
		{
			vel.m_linVelB.template setVector<I>(linVelB);
			vel.m_angVelB.template setVector<I>(angVelB);
		}
	}

	// Solves the friction of manifold I and applies it. manifoldIndex is a parameter of the original function; it does not use it.
	template <int I, typename VELOCITIES, typename EXPORT_RHS>
	__forceinline void calculateAndApplyFriction(VELOCITIES& vel, const hknpContactFrictionJacobian* __restrict jac, const hknpSolverStep& solverStep,
		hknpContactSolverTemp* __restrict temps, int manifoldIndex, EXPORT_RHS& exportRhs)
	{
		if (!vel.m_jac->m_manifoldData[I].m_enableFriction)
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}
		hkSimdFloat32 maxFriction; maxFriction.load<1>(&jac->m_maxFrictionImpulse);
		if (maxFriction <= hkSimdFloat32::getConstant<HK_QUADREAL_0>())
		{
			exportRhs.m_frictionFactor(I) = 0.0f;
			return;
		}

		hkVector4f dv; calcFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, dv);
		hkVector4f effMass; effMass.load<4>(jac->m_frictionEffMass);
		hkVector4f impulse; impulse.setMul(effMass, dv);

		const hkSimdFloat32 maxFrictionSqr = maxFriction * maxFriction;
		if (impulse.lengthSquared<3>() > maxFrictionSqr)
		{
			hkSimdFloat32 frictionRadius; frictionRadius.load<1>(&jac->m_frictionRadius);
			hkSimdFloat32 angError = dv.getComponent<2>();
			angError.mul(frictionRadius);
			const hkSimdFloat32 angErrorSqr = angError * angError;
			const hkSimdFloat32 linErrorLengthSqr = dv.lengthSquared<2>();
			const hkSimdFloat32 linErrorSqr = linErrorLengthSqr * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
			hkSimdFloat32 errorRatio;
			errorRatio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(linErrorSqr, angErrorSqr);
			hkSimdFloat32 errorRatioMin;
			errorRatioMin.setMin(errorRatio, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkSimdFloat32 linShare;
			linShare.setMax(errorRatioMin, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			const hkSimdFloat32 linImpulseSqr = impulse.lengthSquared<2>();
			hkSimdFloat32 angImpulse = impulse.getComponent<2>();
			const hkSimdFloat32 invLinImpulse = linImpulseSqr.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();
			const hkSimdFloat32 angPart = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - linShare;
			hkSimdFloat32 angShare;
			angShare.setMax(angPart, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());
			hkSimdFloat32 maxLinImpulse = linShare;
			maxLinImpulse.mul(maxFriction);
			hkSimdFloat32 maxAngImpulse = angShare;
			maxAngImpulse.mul(maxFriction);
			const hkSimdFloat32 linScale = maxLinImpulse * invLinImpulse;
			hkSimdFloat32 linFactor;
			linFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), linScale);
			angImpulse.setAbs(angImpulse);
			hkSimdFloat32 angScale;
			angScale.setDiv<HK_ACC_12_BIT, HK_DIV_SET_HIGH>(maxAngImpulse, angImpulse);
			hkSimdFloat32 angFactor;
			angFactor.setMin(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), angScale);
			hkVector4f factors; factors.set(linFactor, linFactor, angFactor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			impulse.mul(factors);

			if (solverStep.isLastIteration())
			{
				hkSimdFloat32 minFactor; minFactor.setMin(linFactor, angFactor);
				hkSimdFloat32 maxFactor; maxFactor.setMax(linFactor, angFactor);
				const hkSimdFloat32 scaledFactor = minFactor * hkSimdFloat32::getConstant<HK_QUADREAL_15>();
				hkSimdFloat32 frictionFactor; frictionFactor.setMin(scaledFactor, maxFactor);
				frictionFactor.store<1>(&exportRhs.m_frictionFactor(I));
			}
			else
			{
				exportRhs.m_frictionFactor(I) = 0.0f;
			}
		}
		else
		{
			exportRhs.m_frictionFactor(I) = 1.0f;
		}

		applyFrictionImpulse3<I, VELOCITIES>(jac, solverStep, vel, impulse, temps);
	}
}

// Calls the enabled modifiers after the contact solve of one manifold.
__forceinline void firePostContactSolve(const hknpSimulationThreadContext& tl, hkUint32 enabledModifiers, const hknpModifier::ContactSolverCallbackInput& input, hknpContactSolverTemp* temps, const hkFloat32& frictionFactor)
{
	const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE];
	int m = 0;
	do
	{
		if (entries.m_entries[m].m_enablingFlags & enabledModifiers)
		{
			entries.m_entries[m].m_modifier->postContactSolve(tl, input, *reinterpret_cast<const hkVector4f*>(temps->m_impulseApplied), frictionFactor);
		}
	} while (++m < entries.m_numModifiers);
}

// Solves the contact points and the friction of one Mx contact jacobian. jacPpu is a parameter of the original function; it does not use it.
template <int MXLENGTH, int DYNAMIC_B>
__forceinline void solveMxContactJacobian(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	SolverVelocityPointers<MXLENGTH>& solverVelPtr, const hknpMxContactJacobianBase<MXLENGTH>* jac, const hknpMxContactJacobianBase<MXLENGTH>* jacPpu,
	hknpContactSolverTemp* __restrict temps)
{
	VelocitiesForContactPoints<MXLENGTH, DYNAMIC_B> cp(jac, temps);
	getVelocities<MXLENGTH>(solverVelPtr.m_solverVelA, cp.m_linVelA, cp.m_angVelA, cp.m_invInertiaA);
	if (DYNAMIC_B)
	{
		getVelocities<MXLENGTH>(solverVelPtr.m_solverVelB, cp.m_linVelB, cp.m_angVelB, cp.m_invInertiaB);
	}

	hkVector4f one; one = hkVector4f::getConstant<HK_QUADREAL_1>();
	// Q14: redundant: the load on the next line overwrites all of mc. The zero only shapes the generated code.
	hkVector4f mc; mc.setZero();
	mc.load<MXLENGTH>(jac->m_massChangerData);
	{
		hkVector4f factor; factor.setAdd(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaA.mul(massFactor);
	}
	if (DYNAMIC_B)
	{
		hkVector4f factor; factor.setSub(one, mc);
		hkMxRealf<MXLENGTH> massFactor; massFactor.setBroadcast(factor);
		cp.m_invInertiaB.mul(massFactor);
	}

	cp.m_linear0.moveLoad(jac->m_linear0);
	cp.zeroSumImpulses();
	hkMath::prefetch128(hkAddByteOffsetConst(temps, 128));

	const int numContactPoints = jac->m_maxNumContactPoints;
	for (int i = 0; i < numContactPoints; i++)
	{
		cp.calculateAndApplyNormalForces<0, 0>(i, 0, 0);
	}

	ExportRhs<MXLENGTH> exporter;
	hknpContactSolverFunctions::calculateAndApplyFriction<0>(cp, &cp.m_jac->m_friction[0], solverStep, temps, 0, exporter);
	// Q14: INFERRED: the friction of manifolds 1 to 3, one friction jacobian each. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
	if (MXLENGTH > 1)
	{
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 1) ? 1 : 0>(cp, &cp.m_jac->m_friction[1], solverStep, temps, 1, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 2) ? 2 : 0>(cp, &cp.m_jac->m_friction[2], solverStep, temps, 2, exporter);
		hknpContactSolverFunctions::calculateAndApplyFriction<(MXLENGTH > 3) ? 3 : 0>(cp, &cp.m_jac->m_friction[3], solverStep, temps, 3, exporter);
	}

	if (cp.m_jac->m_useIncreasedIterations)
	{
		hkVector4fComparison mask; mask.set<hkVector4ComparisonMask::MASK_XYZW>();
		for (int iteration = 0; iteration < 16; iteration++)
		{
			hkVector4f maxDv; maxDv.setZero();
			for (int i = 0; i < numContactPoints; i++)
			{
				cp.calculateAndApplyNormalForces<1, 1>(i, &mask, &maxDv);
			}
			const hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(solverInfo->m_maxApproachSpeedForHighQualitySolver);
			const hkSimdFloat32 largestDv = maxDv.horizontalMax<MXLENGTH>();
			if (largestDv < threshold)
			{
				break;
			}
		}
	}

	setVelocities<MXLENGTH>(cp.m_linVelA, cp.m_angVelA, solverVelPtr.m_solverVelA);
	if (DYNAMIC_B)
	{
		setVelocities<MXLENGTH>(cp.m_linVelB, cp.m_angVelB, solverVelPtr.m_solverVelB);
	}

	if (solverStep.isLastIteration())
	{
		exporter.m_jac = cp.m_jac;
		exporter.m_temps = cp.m_temps;
		hkUint32 enabledModifiers = 0;
		for (int i = 0; i < MXLENGTH; i++)
		{
			hknpManifoldCollisionCache* cache = jac->m_manifoldData[i].m_manifoldCache;
			enabledModifiers |= cp.m_jac->m_manifoldData[i].m_enabledModifiers;
			if (cache)
			{
				exporter.m_impulsesOut[i] = cache->getImpulsesApplied();
				exporter.m_frictionOut[i] = &cache->m_frictionRhsMultiplier;
			}
			else
			{
				exporter.m_impulsesOut[i] = 0;
				exporter.m_frictionOut[i] = 0;
			}
		}

		const int clippedMask = cp.m_sumImpulses.less(cp.m_sumImpulsesUnclipped).getMask();
		if (clippedMask)
		{
			hknpModifier::ContactSolverCallbackInput callbackInput;
			callbackInput.m_jacobian = cp.m_jac;
			callbackInput.m_jacobianPpu = cp.m_jac;
			callbackInput.m_wasClipped = 1;
			for (int i = 0; i < MXLENGTH; i++)
			{
				if (clippedMask & (1 << i))
				{
					callbackInput.m_manifoldIndex = i;
					const hknpContactJacobianTypes::HeaderData& manifold = cp.m_jac->m_manifoldData[i];
					if (manifold.m_manifoldType == 2)
					{
						hknpMotionWeldTOICommand command(manifold.m_bodyIdA, manifold.m_bodyIdB);
						command.m_contactJacobian = callbackInput.m_jacobian;
						command.m_manifoldIndex = hkUint8(callbackInput.m_manifoldIndex);
						command.m_contactSolverType = 1;
						tl.execCommand(command);
					}
					callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
					const hkFlags<hknpModifierManager::FunctionType, hkUint32> modifierFlags = manifold.m_enabledModifiers;
					if (tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED].m_allEnablingFlags & modifierFlags.get())
					{
						__declspec(align(16)) hkFloat32 sumImpulsesUnclippedF4[MXLENGTH];
						__declspec(align(16)) hkFloat32 sumImpulsesF4[MXLENGTH];
						if (MXLENGTH == 1)
						{
							cp.m_sumImpulses.store<1>(sumImpulsesF4);
							cp.m_sumImpulsesUnclipped.store<1>(sumImpulsesUnclippedF4);
						}
						else
						{
							// Q14: INFERRED: element k is the sum of manifold k. The game only instantiates MXLENGTH = 1, where this never runs; this text is not read from the game.
							hkVector4f sumsF4; sumsF4.m_quad = cp.m_sumImpulses.m_real;
							sumsF4.store<MXLENGTH>(sumImpulsesF4);
							sumsF4.m_quad = cp.m_sumImpulsesUnclipped.m_real;
							sumsF4.store<MXLENGTH>(sumImpulsesUnclippedF4);
						}
						const hknpModifierManager::ModifierEntries& entries = tl.m_modifierManager->m_modifiersPerFunction[hknpModifierManager::FUNCTION_POST_CONTACT_IMPULSE_CLIPPED];
						int m = 0;
						do
						{
							if (entries.m_entries[m].m_enablingFlags & modifierFlags.get())
							{
								entries.m_entries[m].m_modifier->postContactImpulseClipped(tl, callbackInput, sumImpulsesUnclippedF4[i], sumImpulsesF4[i]);
							}
						} while (++m < entries.m_numModifiers);
					}
				}
			}
		}

		for (int i = 0; i < MXLENGTH; i++)
		{
			if (tl.m_modifierManager->isEnabled(hknpModifierManager::FUNCTION_POST_CONTACT_SOLVE, enabledModifiers))
			{
				hknpModifier::ContactSolverCallbackInput callbackInput;
				callbackInput.m_jacobian = cp.m_jac;
				callbackInput.m_jacobianPpu = cp.m_jac;
				callbackInput.m_wasClipped = clippedMask != 0;
				callbackInput.m_manifoldIndex = i;
				callbackInput.m_manifoldCache = cp.m_jac->m_manifoldData[i].m_manifoldCache;
				firePostContactSolve(tl, enabledModifiers, callbackInput, cp.m_temps + i, exporter.m_frictionFactor(i));
			}
		}

		hkMxLoop<MXLENGTH>::exec(exporter);
	}
}


namespace hkBlockStreamBase
{
	class Block;

	class Range
	{
	public:
		Block* m_startBlock;
		hkUint16 m_startByteLocation;
		hkUint16 m_startBlockNumElements;
		int m_numElements;
	};

	class LinkedRange : public Range
	{
	public:
		LinkedRange* m_next;
		hkUint64 m_pad;
	};

	class Reader
	{
	public:
		void setToRange(const Range* range);

		template <typename T>
		__forceinline const T* access() const { return reinterpret_cast<const T*>(m_currentByteLocation); }

		template <typename T>
		__forceinline const T* advanceAndAccessNext(int size)
		{
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
				m_currentByteLocation = nextLocation;
				return reinterpret_cast<const T*>(nextLocation);
			}
			return static_cast<const T*>(advanceToNewBlock());
		}

		template <typename T>
		__forceinline const T* advanceAndAccessNext() { return advanceAndAccessNext<T>(T::getSizeOfJacobian()); }

	protected:
		const void* advanceToNewBlock();

		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Modifier : public Reader
	{
	public:
		__forceinline void* access() { return const_cast<char*>(m_currentByteLocation); }

		__forceinline void* advanceAndAccessNext(int size)
		{
			m_currentByteLocation = hkAddByteOffsetConst(m_currentByteLocation, size);
			m_numElementsToReadInThisBlock--;
			if (m_numElementsToReadInThisBlock > 0)
			{
				return const_cast<char*>(m_currentByteLocation);
			}
			return advanceToNewBlock();
		}

	protected:
		void* advanceToNewBlock();

		hkThreadLocalBlockStreamAllocator* m_allocator;
	};
}

class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
	hkUint8 m_solverId;
};

class hknpCsJacAndTempsRange : public hknpCsJacRange
{
public:
	hkBlockStreamBase::Range m_tempsRange;
};

class hknpCsContactJacRange : public hknpCsJacAndTempsRange
{
public:
	hkUint64 m_solveStateInfo[2];
};

class hknpMxContactSolver
{
public:
	template <int MXLENGTH>
	static void _stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange);

	static void stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
		hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* temps);
};

template <int MXLENGTH>
__forceinline void hknpMxContactSolver::_stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* __restrict jacobians, const hkBlockStreamBase::Range* __restrict tempsRange)
{
	hkBlockStreamBase::Reader jacIterator;
	jacIterator.setToRange(jacobians);
	hkBlockStreamBase::Modifier tempsModifier;
	tempsModifier.setToRange(tempsRange);

	const hknpMxContactJacobianBase<MXLENGTH>* jac = jacIterator.access<hknpMxContactJacobianBase<MXLENGTH> >();
	SolverVelocityPointers<MXLENGTH> solverVelPtr;
	solverVelPtr.m_solverVel[0] = solverVelAStream;
	solverVelPtr.m_solverVel[1] = solverVelBStream;

	hknpContactSolverTemp* temps = static_cast<hknpContactSolverTemp*>(tempsModifier.access());
	while (jac)
	{
		if (solverStep.isFirstIteration())
		{
			for (int i = 0; i < MXLENGTH; i++)
			{
				hkVector4f::getConstant<HK_QUADREAL_0>().store<4>(temps[i].m_impulseApplied);
			}
		}
		const hknpMxContactJacobianBase<MXLENGTH>* nextJac = jacIterator.advanceAndAccessNext<hknpMxContactJacobianBase<MXLENGTH> >();
		if (solverStep.isLastIteration() || !(jac->m_executeLastIterationOnly & 1))
		{
			solverVelPtr.m_jac = jac;
			hkMxLoop<MXLENGTH>::exec(solverVelPtr);
			if (solverVelPtr.m_isAnyDynamicB)
			{
				solveMxContactJacobian<MXLENGTH, 1>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
			else
			{
				solveMxContactJacobian<MXLENGTH, 0>(tl, solverInfo, solverStep, solverVelPtr, solverVelPtr.m_jac, solverVelPtr.m_jac, temps);
			}
		}
		jac = nextJac;
		temps = static_cast<hknpContactSolverTemp*>(tempsModifier.advanceAndAccessNext(MXLENGTH * sizeof(hknpContactSolverTemp)));
	}
}

// src: PC_PDB_2019 0x1417a9360
void hknpMxContactSolver::stepJacobianBatch(const hknpSimulationThreadContext& tl, const hknpSolverInfo* __restrict solverInfo, const hknpSolverStep& solverStep,
	hknpSolverVelocity* __restrict solverVelAStream, hknpSolverVelocity* __restrict solverVelBStream, const hknpCsContactJacRange* jacobians, const hkBlockStreamBase::Range* temps)
{
	_stepJacobianBatch<1>(tl, solverInfo, solverStep, solverVelAStream, solverVelBStream, jacobians, temps);
}
