// src: PC_PDB_2019 0x1416cbe50 (types, fields and inline sites)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h)
// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50, hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// Q14: Inline the stream, size and solver helpers into the contact specialization.
// Our names include byteOffset, the mode labels, applied and vector intermediates.
// The shared template also covers the paired normal solvers and clipping modes.

extern const int StreamContactSolver_sizeoOfJacFriction_frictionDataSize[];

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStreamBaseIterators.h:21-87, hkBlockStreamBaseIterators.inl:30-50); PC_PDB_2019 0x1416d1880 (public advanceAndAccessNext)
namespace hkBlockStreamBase
{
	struct Block;

	class Reader
	{
	protected:
		const void* advanceToNewBlock();

	public:
		__forceinline const void* advanceAndAccessNext(int thisElemSize)
		{
			m_numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			if (m_numElementsToReadInThisBlock > 0)
			{
				const char* nextLocation = hkAddByteOffsetConst(m_currentByteLocation, thisElemSize);
				m_currentByteLocation = nextLocation;
				return nextLocation;
			}
			else
			{
				const void* data = advanceToNewBlock();
				return data;
			}
		}

		const hkBlockStreamBase::Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};
}

// src: Havok 2014.1.0 SDK (Common/Base/Container/BlockStream/hkBlockStream.h:103-127, hkBlockStream.inl:133-138)
template <typename T>
class hkBlockStream
{
public:
	class Reader : public hkBlockStreamBase::Reader
	{
	public:
		template <typename T2>
		__forceinline const T2* advanceAndAccessNext(int thisElemSize)
		{
			return (const T2*)hkBlockStreamBase::Reader::advanceAndAccessNext(thisElemSize);
		}
	};
};

// src: PC_PDB_2019
class hknpCsUint8Reader : public hkBlockStream<unsigned char>::Reader
{
};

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

	struct JacModInertiaFactor
	{
		hkHalf m_inertiaFactorA[4];
		hkHalf m_inertiaFactorB[4];
	};

	struct JacModMfoldData
	{
		unsigned int m_shapeKeyA;
		unsigned int m_shapeKeyB;
		unsigned int m_pad[2];
	};
};

// src: PC_PDB_2019
class __declspec(align(16)) hknpSolverVelocity
{
private:
	float m_linearVelocity[3];
	float m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;

	__forceinline const hkVector4f* vector1() const { return (const hkVector4f*)this + 1; }

public:
	__forceinline const hkVector4f* linearVelocity() const { return (const hkVector4f*)this; }
	__forceinline hkVector4f* linearVelocity() { return (hkVector4f*)this; }

	__forceinline void getAngularVelocity(hkVector4f& angVelOut) const
	{
		angVelOut.load<4, HK_IO_NATIVE_ALIGNED>(m_angularVelocity);
		angVelOut.zeroComponent<3>();
	}

	__forceinline void getInvInertias(hkVector4f& invInertiasOut) const
	{
		hkHalf8Util::unpackSecond(*vector1(), invInertiasOut);
	}

	__forceinline void setVelocity(const hkVector4f& linVel, const hkVector4f& angVel)
	{
		hkVector4f angPerm;
		angPerm.setPermutation<hkVectorPermutation::YZXX>(angVel);
		linearVelocity()->setXYZ_W(linVel, angPerm);
		angPerm.store<2>(&m_angularVelocity[1]);
	}
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getEffMassSr, getRhsSr renames)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline const hkSimdFloat32 getRhsSr() const { return m_angular[1].getComponent<3>(); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h); PC_PDB_2019 (getRhsSr, getUserValueSr renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const { return m_linear0.getComponent<3>(); }
	__forceinline hkSimdFloat32 getUserValueSr() const { return m_angular[1].getComponent<3>(); }
};

// src: PC_PDB_2019 0x1416ca400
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

	enum JacHeaderFlags
	{
		JH_NO_FLAGS = 0x0,
		JH_IS_LINK_FLIPPED = 0x1,
		JH_CONVERGE = 0x2,
		JH_ENABLE_STICKY = 0x4,
		JH_SURFACE_VELOCITY_DIRTY = 0x8
	};

	struct JacAngular
	{
		hkVector4f m_angular[2];

		__forceinline hkSimdFloat32 getEffMass() const { return m_angular[0].getW(); }
		__forceinline hkSimdFloat32 getRhs() const { return m_angular[1].getW(); }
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

		template <bool ONE_BODY>
		__forceinline void read(const hknpStreamContactJacobian* header, hknpSolverVelocity** sv)
		{
			const int flipped = header->m_flags & JH_IS_LINK_FLIPPED;
			m_velA = &sv[flipped][header->m_solverVelIdA];
			m_velA->getAngularVelocity(m_angVelA);
			m_linVelA = *m_velA->linearVelocity();
			m_velA->getInvInertias(m_invMassA);
			if (!ONE_BODY)
			{
				m_velB = &sv[1 - flipped][header->m_solverVelIdB];
				m_velB->getAngularVelocity(m_angVelB);
				m_linVelB = *m_velB->linearVelocity();
				m_velB->getInvInertias(m_invMassB);
			}
			m_iterSumImpulses.setZero();
		}

		template <bool ONE_BODY>
		__forceinline void write(hknpSolverVelocity* velA, hknpSolverVelocity* velB)
		{
			velA->setVelocity(m_linVelA, m_angVelA);
			if (!ONE_BODY)
			{
				velB->setVelocity(m_linVelB, m_angVelB);
			}
		}

		template <bool ONE_BODY>
		__forceinline void write()
		{
			write<ONE_BODY>(m_velA, m_velB);
		}
	};

	struct SolveStateHdr
	{
		float frictionFraction;
		float firstNormalImpulse;

		__forceinline float* normalImpulse(int idx) { return &firstNormalImpulse + idx; }
	};

	struct ConvergeState
	{
		hkSimdFloat32 maxDv;

		__forceinline void reset() { maxDv.setZero(); }
		__forceinline void update(const hkSimdFloat32& dv) { maxDv.setMax(maxDv, dv); }
	};

	struct ImpulseClipper
	{
		hkSimdFloat32 maxImpulseThreshold;
		hkSimdFloat32 maxImpulseToAppply;
		float sumUnclipped;
		float sumClipped;
		unsigned int wasClipped;
		bool hasModifier;
		bool enableSticky;

		template <bool CLIP>
		__forceinline void init(const hknpStreamContactJacobian* header)
		{
			if (CLIP)
			{
				hasModifier = (header->m_modTypes & MODIFIER_FUNC_CLIPPED) != 0;
				sumClipped = 0.0f;
				wasClipped = 0;
				sumUnclipped = 0.0f;
				maxImpulseThreshold.load<1, HK_IO_NATIVE_ALIGNED>(&header->m_clipMaxImpulse);
				hkSimdFloat32 fraction;
				fraction.setFromUint8(header->m_clipImpulseFraction);
				fraction.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>());
				maxImpulseToAppply.setMul(fraction, maxImpulseThreshold);
			}
			enableSticky = (header->m_flags & JH_ENABLE_STICKY) != 0;
		}

		__forceinline void clipBelow(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse) const
		{
			hkSimdFloat32 minImp;
			if (enableSticky)
			{
				minImp = -impulseApplied;
			}
			else
			{
				minImp.setZero();
			}
			impulse.setMax(minImp, impulse);
		}

		__forceinline void clipAbove(hkSimdFloat32& impulse)
		{
			wasClipped |= impulse.isGreater(maxImpulseThreshold);
			hkSimdFloat32 suc; suc.load<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			hkSimdFloat32 sc; sc.load<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
			suc.add(impulse);
			impulse.setSelect(impulse.greater(maxImpulseThreshold), maxImpulseToAppply, impulse);
			sc.add(impulse);
			suc.store<1, HK_IO_NATIVE_ALIGNED>(&sumUnclipped);
			sc.store<1, HK_IO_NATIVE_ALIGNED>(&sumClipped);
		}

		template <bool CLIP>
		__forceinline void clip(const hkSimdFloat32& impulseApplied, hkSimdFloat32& impulse)
		{
			clipBelow(impulseApplied, impulse);
			if (CLIP)
			{
				clipAbove(impulse);
			}
		}
	};

	struct Stats
	{
		int iter;
		unsigned int id;
		unsigned int solveJacCallCount;
		unsigned int manifoldCount;
		unsigned int contactPointCount;
		unsigned int contactPairPointCount;
		unsigned int solveSingleNoEarlyOutCount;
		unsigned int contiguousManifoldCount;
		unsigned int staticManifoldCount;
		unsigned int staticContactPointCount;
	};

	template <typename T>
	__forceinline T* byteOffset(const void* base, int offset)
	{
		return (T*)((char*)base + offset);
	}

	__forceinline int sizeoOfJacFriction(int frictionType)
	{
		return StreamContactSolver_sizeoOfJacFriction_frictionDataSize[frictionType];
	}

	__forceinline int sizeoOfUpToJacAng(int pointIdx)
	{
		return (int)sizeof(hknpStreamContactJacobian) + pointIdx * (int)sizeof(JacAngular);
	}

	__forceinline int sizeoOfUpToFriction(int numPoints)
	{
		return sizeoOfUpToJacAng(numPoints);
	}

	__forceinline int sizeoOfUpToFriction(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToFriction(jh->m_numPoints);
	}

	__forceinline int sizeoOfJacModData(unsigned char modTypes)
	{
		if (!modTypes)
		{
			return 0;
		}
		return (int)(sizeof(hknpStreamContactSolverTypes::JacModHdr)
			+ ((modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0)
			+ ((modTypes & MODIFIER_MASSCHANGER) ? sizeof(hknpStreamContactSolverTypes::JacModInertiaFactor) : 0)
			+ ((modTypes & MODIFIER_MFOLD_DATA) ? sizeof(hknpStreamContactSolverTypes::JacModMfoldData) : 0));
	}

	__forceinline int sizeoOfUpToModHdr(int numPoints, unsigned char frictionType)
	{
		return sizeoOfUpToFriction(numPoints) + sizeoOfJacFriction(frictionType);
	}

	__forceinline int sizeoOfUpToModHdr(const hknpStreamContactJacobian* jh)
	{
		return sizeoOfUpToModHdr(jh->m_numPoints, jh->m_frictionType);
	}

	__forceinline int sizeOf(const hknpStreamContactJacobian* jh)
	{
		// Q14: Sum the point, friction and modifier sizes in the header overload.
		return sizeoOfUpToFriction(jh) + sizeoOfJacFriction(jh->m_frictionType) + sizeoOfJacModData(jh->m_modTypes);
	}

	__forceinline int sizeoOfUpToSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return hdr->m_modTypes ? (int)sizeof(hknpStreamContactSolverTypes::JacModHdr) : 0;
	}

	__forceinline int sizeoOfUpToInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return sizeoOfUpToSurfaceVel(hdr) + (int)((hdr->m_modTypes & MODIFIER_SURFACEVEL) ? sizeof(hknpStreamContactSolverTypes::JacModSurfaceVel) : 0);
	}

	__forceinline hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jh)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModHdr>(jh, sizeoOfUpToModHdr(jh));
	}

	__forceinline hknpStreamContactSolverTypes::JacModSurfaceVel* getJacModSurfaceVel(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return (hknpStreamContactSolverTypes::JacModSurfaceVel*)((char*)hdr + sizeoOfUpToSurfaceVel(hdr));
	}

	__forceinline hknpStreamContactSolverTypes::JacModInertiaFactor* getJacModInertiaFactor(const hknpStreamContactSolverTypes::JacModHdr* hdr)
	{
		return byteOffset<hknpStreamContactSolverTypes::JacModInertiaFactor>(hdr, sizeoOfUpToInertiaFactor(hdr));
	}

	template <bool ONE_BODY>
	__forceinline void modify(const hknpStreamContactJacobian* header, VelocityAccumulator* accum)
	{
		if (header->m_modTypes & MODIFIER_MASSCHANGER)
		{
			const hknpStreamContactSolverTypes::JacModHdr* jmh = getJacModHdr(header);
			const hknpStreamContactSolverTypes::JacModInertiaFactor* jmif = getJacModInertiaFactor(jmh);
			hkVector4f inertiaFactorA;
			inertiaFactorA.load<4>(jmif->m_inertiaFactorA);
			accum->m_invMassA.mul(inertiaFactorA);
			if (!ONE_BODY)
			{
				inertiaFactorA.load<4>(jmif->m_inertiaFactorB);
				accum->m_invMassB.mul(inertiaFactorA);
			}
		}
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hkVector4f& normal,
		const JacAngular* aj,
		const hkVector4f& linVelA,
		const hkVector4f& angVelA,
		const hkVector4f& linVelB,
		const hkVector4f& angVelB)
	{
		hkVector4f c;
		if (ONE_BODY)
		{
			c = linVelA;
		}
		else
		{
			c.setSub(linVelA, linVelB);
		}
		c.mul(normal);
		hkVector4f a; a.setMul(aj->m_angular[0], angVelA);
		if (!ONE_BODY)
		{
			// Q14: Accumulate the second angular product directly in the normal projection.
			a.addMul(aj->m_angular[1], angVelB);
		}
		a.add(c);
		return a.horizontalAdd<3>();
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcNormalVelDiff(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		VelocityAccumulator& accum)
	{
		// Q14: Subtract the projection directly from the target velocity.
		return aj->getRhs() - calcNormalVelDiff<ONE_BODY>(header->m_normal, aj, accum.m_linVelA, accum.m_angVelA, accum.m_linVelB, accum.m_angVelB);
	}

	template <bool CLIP>
	__forceinline void clipAndStoreImpulse(ImpulseClipper& clipper, hkSimdFloat32& impulse, float* impulseAppliedPtr)
	{
		hkSimdFloat32 prevImpulse;
		prevImpulse.load<1, HK_IO_NATIVE_ALIGNED>(impulseAppliedPtr);
		clipper.clip<CLIP>(prevImpulse, impulse);
		hkSimdFloat32 impulseApplied = prevImpulse + impulse;
		impulseApplied.store<1>(impulseAppliedPtr);
	}

	template <bool ONE_BODY>
	__forceinline void applyImpulseBroadscast(
		const hkSimdFloat32& impulse,
		const hkVector4f& normal,
		const hkVector4f& angularA,
		const hkVector4f& angularB,
		VelocityAccumulator& accum)
	{
		hkVector4f impA; impA.setMul(impulse, accum.m_invMassA);
		hkVector4f impB;
		if (!ONE_BODY)
		{
			impB.setMul(impulse, accum.m_invMassB);
		}
		hkVector4f linA; linA.setBroadcast<3>(impA);
		accum.m_linVelA.addMul(normal, linA);
		if (!ONE_BODY)
		{
			hkVector4f linB; linB.setBroadcast<3>(impB);
			accum.m_linVelB.subMul(normal, linB);
		}
		accum.m_angVelA.addMul(angularA, impA);
		if (!ONE_BODY)
		{
			accum.m_angVelB.addMul(angularB, impB);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv = calcNormalVelDiff<ONE_BODY>(header, aj, accum);
		if (CONVERGE)
		{
			converge.update(dv);
		}
		if (!D)
		{
			hkSimdFloat32 impulse = dv * aj->getEffMass();
			clipAndStoreImpulse<CLIP>(clipper, impulse, state->normalImpulse(pi));
			applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
			return;
		}
		// Q14: Use one impulse slot for the early check and the update.
		float* applied = state->normalImpulse(pi);
		hkSimdFloat32 checkdv; checkdv.load<1, HK_IO_NATIVE_ALIGNED>(applied);
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse = dv * aj->getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse, applied);
		applyImpulseBroadscast<ONE_BODY>(impulse, header->m_normal, aj->m_angular[0], aj->m_angular[1], accum);
	}

	template <bool ONE_BODY, bool A, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj = (const JacAngular*)(header + 1);
		// Q14: Keep a read-only header alias and advance the angular row in the call.
		const hknpStreamContactJacobian* const h = header;
		for (int pi = 0; pi < h->m_numPoints; ++pi)
		{
			solveNormal<ONE_BODY, D, CLIP, CONVERGE>(h, aj++, pi, accum, clipper, state, converge, stats);
		}
	}


	// src: PC_PDB_2019 0x1416cf310, 0x1416cefb0, 0x1416cfb80
	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 calcPairDependency(
		const hkVector4f& angA0,
		const hkVector4f& angA1,
		const hkVector4f& invMassA,
		const hkVector4f& angB0,
		const hkVector4f& angB1,
		const hkVector4f& invMassB)
	{
		hkVector4f va; va.setMul(angA0, angA1);
		va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
		hkSimdFloat32 dep = va.dot<4>(invMassA);
		if (!ONE_BODY)
		{
			va.setMul(angB0, angB1);
			va.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			dep.add(va.dot<4>(invMassB));
		}
		return dep;
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormal(
		const hknpStreamContactJacobian* header,
		const JacAngular* aj0,
		int pi,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)stats;
		hkSimdFloat32 dv0 = calcNormalVelDiff<ONE_BODY>(header, &aj0[0], accum);
		if (CONVERGE) { converge.update(dv0); }
		hkSimdFloat32 dv1 = calcNormalVelDiff<ONE_BODY>(header, &aj0[1], accum);
		if (CONVERGE) { converge.update(dv1); }
		hkSimdFloat32 impulse0 = dv0 * aj0[0].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse0, state->normalImpulse(pi));
		applyImpulseBroadscast<ONE_BODY>(impulse0, header->m_normal, aj0[0].m_angular[0], aj0[0].m_angular[1], accum);
		dv1.subMul(calcPairDependency<ONE_BODY>(aj0[0].m_angular[0], aj0[1].m_angular[0], accum.m_invMassA, aj0[0].m_angular[1], aj0[1].m_angular[1], accum.m_invMassB), impulse0);
		hkSimdFloat32 checkdv1; checkdv1.load<1, HK_IO_NATIVE_ALIGNED>(state->normalImpulse(pi + 1));
		checkdv1.setMax(checkdv1, dv1);
		if (checkdv1.isLessEqualZero()) { return; }
		hkSimdFloat32 impulse1 = dv1 * aj0[1].getEffMass();
		clipAndStoreImpulse<CLIP>(clipper, impulse1, state->normalImpulse(pi + 1));
		applyImpulseBroadscast<ONE_BODY>(impulse1, header->m_normal, aj0[1].m_angular[0], aj0[1].m_angular[1], accum);
	}

	template <bool ONE_BODY, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solvePairNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		(void)reader;
		const JacAngular* aj0 = (const JacAngular*)(header + 1);
		for (int pi = 0; pi < header->m_numPoints; pi += 2, aj0 += 2)
		{
			solvePairNormal<ONE_BODY, D, CLIP, CONVERGE>(header, aj0, pi, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP, bool CONVERGE>
	__forceinline void solveContactNormals(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		if (USE_PAIR)
		{
			solvePairNormals<ONE_BODY, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
		else
		{
			solveNormals<ONE_BODY, A, D, CLIP, CONVERGE>(reader, header, accum, clipper, state, converge, stats);
		}
	}

	template <bool A, bool ONE_BODY, bool USE_PAIR, bool D, bool CLIP>
	__forceinline void solveContactNormalsConverge(
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		VelocityAccumulator& accum,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		ConvergeState& converge,
		Stats& stats)
	{
		converge.reset();
		int z = 0;
		do
		{
			solveContactNormals<A, ONE_BODY, USE_PAIR, D, CLIP, true>(reader, header, accum, clipper, state, converge, stats);
			++z;
		} while (z < 16 && converge.maxDv >= hkSimdFloat32::getConstant<HK_QUADREAL_1>());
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
		// Q14: Index the angular rows directly in both impulse helpers.
		hkVector4f linfA; linfA.setMul(linear, invMassA.getComponent<3>());
		hkVector4f linfB;
		if (!ONE_BODY) { linfB.setMul(linear, invMassB.getComponent<3>()); }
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
		if (!ONE_BODY) { angfB.setMul(angular[1], invMassB); }
		angVelA.addMul(angfA, impulse);
		if (!ONE_BODY) { angVelB.addMul(angfB, impulse); }
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getLinProjVel(
		const hkp1Lin2AngJacobian& jac,
		const hkVector4f& velAminusB,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		hkVector4f c; c.setMul(velAminusB, jac.m_linear0);
		// Q14: Accumulate the second angular product directly in the friction projection.
		if (!ONE_BODY) { a.addMul(angVelB, jac.m_angular[1]); }
		a.add(c);
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
		return vel;
	}

	template <bool ONE_BODY>
	__forceinline hkSimdFloat32 getAngProjVel(
		const hkp2AngJacobian& jac,
		const hkVector4f& angVelA,
		const hkVector4f& angVelB,
		const hkSimdFloat32& rhs)
	{
		hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
		if (!ONE_BODY)
		{
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			a.add(b);
		}
		hkSimdFloat32 vel = rhs - a.horizontalAdd<3>();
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
		// Q14: Form the two-body velocity difference with setSub.
		hkVector4f velAminusB;
		if (ONE_BODY) { velAminusB = accum.m_linVelA; }
		else { velAminusB.setSub(accum.m_linVelA, accum.m_linVelB); }
		if (jh->m_modTypes & MODIFIER_SURFACEVEL)
		{
			const hknpStreamContactSolverTypes::JacModSurfaceVel* sv = getJacModSurfaceVel(getJacModHdr(jh));
			// Q14: Read each surface component directly at its projection.
			hkSimdFloat32 rhs0; rhs0.setAddMul(jf->m_jacDir0.getRhsSr(), sv->m_deltaRhs.getComponent<0>(), step.m_intregratePositionFactor);
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs0);
			hkSimdFloat32 rhs1; rhs1.setAddMul(jf->m_jacDir1.getRhsSr(), sv->m_deltaRhs.getComponent<1>(), step.m_intregratePositionFactor);
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, rhs1);
			hkSimdFloat32 rhsa; rhsa.setAddMul(jf->m_jacAng.getRhsSr(), sv->m_deltaRhs.getComponent<2>(), step.m_intregratePositionFactor);
			dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, rhsa);
		}
		else
		{
			dv0 = getLinProjVel<ONE_BODY>(jf->m_jacDir0, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir0.getRhsSr());
			dv1 = getLinProjVel<ONE_BODY>(jf->m_jacDir1, velAminusB, accum.m_angVelA, accum.m_angVelB, jf->m_jacDir1.getRhsSr());
			dva = getAngProjVel<ONE_BODY>(jf->m_jacAng, accum.m_angVelA, accum.m_angVelB, jf->m_jacAng.getRhsSr());
		}
	}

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

		// Q14: Initialize the angular impulse with the product operator.
		hkSimdFloat32 angularImp = jf->m_jacAng.getEffMassSr() * dva;

		// Q14: Broadcast the off-diagonal coefficient with setFromFloat.
		hkSimdFloat32 invJac01; invJac01.setFromFloat(jf->m_invJac01);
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
			relLinFrictionImportance.setMin(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			relLinFrictionImportance.setMax(relLinFrictionImportance, hkSimdFloat32::getConstant<HK_QUADREAL_INV_15>());

			hkSimdFloat32 invLen = sumSqrLinFrictionImpulses.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_IGNORE>();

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

	template <bool ONE_BODY>
	__forceinline void solve3dFriction(
		const hknpSolverStep& step,
		const hknpStreamContactJacobian* jh,
		const Jac3dFriction* jf,
		VelocityAccumulator& accum,
		SolveStateHdr* state)
	{
		hkSimdFloat32 maxImpulse;
		if (jh->m_frictionType == JH_FRICTION_3D_ITER)
		{
			// Q14: Broadcast the iterative coefficient with setFromFloat.
			hkSimdFloat32 iterFrict; iterFrict.setFromFloat(jf->m_iterativeFriction);
			maxImpulse.setMul(iterFrict, accum.m_iterSumImpulses);
		}
		else
		{
			maxImpulse.load<1>(&jf->m_maxImpulse);
		}
		solve3dFrictionOrig<ONE_BODY>(step, jh, jf, maxImpulse, accum, state);
	}

	template <int A, int ONE_BODY, int C, int D, int CLIP>
	void solveContact(
		const hknpSolverStep& step,
		hknpCsUint8Reader& reader,
		const hknpStreamContactJacobian* header,
		hknpSolverVelocity** const sv,
		ImpulseClipper& clipper,
		SolveStateHdr* state,
		Stats& stats)
	{
		clipper.init<(CLIP != 0)>(header);
		VelocityAccumulator accum;
		accum.read<(ONE_BODY != 0)>(header, sv);
		modify<(ONE_BODY != 0)>(header, &accum);
		ConvergeState converge;
		solveContactNormals<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0), false>(reader, header, accum, clipper, state, converge, stats);
		if (header->m_frictionType != JH_NO_FRICTION)
		{
			const Jac3dFriction* friction = byteOffset<const Jac3dFriction>(header, sizeoOfUpToFriction(header));
			solve3dFriction<(ONE_BODY != 0)>(step, header, friction, accum, state);
		}
		if (header->m_flags & JH_CONVERGE)
		{
			solveContactNormalsConverge<(A != 0), (ONE_BODY != 0), (C != 0), (D != 0), (CLIP != 0)>(reader, header, accum, clipper, state, converge, stats);
		}
		accum.write<(ONE_BODY != 0)>();
		reader.advanceAndAccessNext<hknpStreamContactJacobian>(sizeOf(header));
	}
	// src: PC_PDB_2019 0x1416cbe50
	template void solveContact<1, 0, 0, 1, 0>(const hknpSolverStep&, hknpCsUint8Reader&, const hknpStreamContactJacobian*, hknpSolverVelocity** const, ImpulseClipper&, SolveStateHdr*, Stats&);
}
