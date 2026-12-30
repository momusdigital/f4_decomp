#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"


class hknpSolverVelocity;
class hknpCsUint8Reader;

struct hknpStreamContactJacobian
{
	hkUint8 m_type;
	hkUint8 m_flags;
	hkUint8 m_numPoints;
	hkUint8 m_frictionType;
	hkUint8 m_modTypes;
	hkUint8 m_manifoldType;
	hkUint8 m_clipImpulseFraction;
	hkUint8 m_padding0;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkUint32 m_solverVelIdA;
	hkUint32 m_solverVelIdB;
	hkReal m_clipMaxImpulse;
	hkUint32 m_padding1;
	hkVector4 m_normal;
	hkPackedUnitVector<3> m_contactPlaneNormal;
	hkUint16 m_padding2;
	hknpManifoldCollisionCache* m_manifoldCache;
};

namespace StreamContactSolver
{
	struct JacAngular
	{
		hkVector4 m_angular[2];
	};

	struct PairVelocities
	{
		hkVector4 m_angular[2];
		hkVector4 m_linear[2];
	};

	struct VelocityAccumulator : public PairVelocities
	{
		hkVector4 m_invMassA;
		hkVector4 m_invMassB;
		hknpSolverVelocity* m_velA;
		hknpSolverVelocity* m_velB;
		hkSimdReal m_iterSumImpulses;
	};

	struct ImpulseClipper
	{
		hkSimdReal maxImpulseThreshold;
		hkSimdReal maxImpulseToAppply;
		hkReal sumUnclipped;
		hkReal sumClipped;
		hkUint32 wasClipped;
		bool hasModifier;
		bool enableSticky;
	};

	struct SolveStateHdr
	{
		hkReal frictionFraction;
		hkReal firstNormalImpulse;
	};

	struct ConvergeState;
	struct Stats;

	inline const hkSimdReal getEffMass(const JacAngular* angularJacobian)
	{
		return angularJacobian->m_angular[0].getComponent<3>();
	}

	template <int SINGLE>
	inline const hkSimdReal calcNormalVelDiff(const PairVelocities& vel, const hkVector4& normal, const JacAngular* angularJacobian)
	{
		hkVector4 lin;
		if (SINGLE)
		{
			lin.setMul(vel.m_linear[0], normal);
		}
		else
		{
			hkVector4 linDiff;
			linDiff.setSub(vel.m_linear[0], vel.m_linear[1]);
			lin.setMul(linDiff, normal);
		}
		hkVector4 ang;
		ang.setMul(angularJacobian->m_angular[0], vel.m_angular[0]);
		if (!SINGLE)
		{
			ang.addMul(angularJacobian->m_angular[1], vel.m_angular[1]);
		}
		ang.add(lin);
		return angularJacobian->m_angular[1].getComponent<3>() - ang.horizontalAdd<3>();
	}

	inline void clipBelow(const ImpulseClipper& clipper, const hkReal* impulsePtr, hkSimdReal& impulse)
	{
		hkSimdReal accImpulse;
		accImpulse.load<1>(impulsePtr);
		hkSimdReal minImpulse;
		minImpulse.setZero();
		if (clipper.enableSticky)
		{
			minImpulse = minImpulse - accImpulse;
		}
		impulse.setMax(minImpulse, impulse);
	}

	template <int Clip>
	inline void clipAndStoreImpulse(ImpulseClipper& clipper, hkReal* savedImpulse, hkSimdReal& impulse)
	{
		hkSimdReal previous;
		previous.load<1>(savedImpulse);
		if (Clip)
		{
			// Q14: update impulse in place from an unclipped copy so previous.add(impulse) adds into xmm5 in place
			const hkSimdReal unclipped = impulse;
			clipper.wasClipped |= unclipped.isGreater(clipper.maxImpulseThreshold);
			impulse.setSelect(unclipped.greater(clipper.maxImpulseThreshold), clipper.maxImpulseToAppply, unclipped);
			hkSimdReal sums[2];
			sums[0].load<1>(&clipper.sumUnclipped);
			sums[1].load<1>(&clipper.sumClipped);
			sums[0].add(unclipped);
			sums[1].add(impulse);
			sums[0].store<1>(&clipper.sumUnclipped);
			sums[1].store<1>(&clipper.sumClipped);
		}
		previous.add(impulse);
		previous.store<1>(savedImpulse);
	}

	template <int SINGLE>
	inline void applyImpulse(VelocityAccumulator& accum, const hkVector4& normal, const JacAngular* angularJacobian, const hkSimdReal& impulse)
	{
		hkVector4 impA;
		impA.setMul(accum.m_invMassA, impulse);
		if (SINGLE)
		{
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			// Q14: stage the angular velocity update through a local hkVector4 so m_iterSumImpulses.add(impulse) folds [r8+0x70] into addps xmm2, [r8+0x70]
			hkVector4 updatedAngular;
			updatedAngular.setAddMul(accum.m_angular[0], impA, angularJacobian->m_angular[0]);
			accum.m_angular[0] = updatedAngular;
		}
		else
		{
			hkVector4 impB;
			impB.setMul(accum.m_invMassB, impulse);
			accum.m_linear[0].addMul(impA.getComponent<3>(), normal);
			accum.m_linear[1].subMul(impB.getComponent<3>(), normal);
			accum.m_angular[0].addMul(impA, angularJacobian->m_angular[0]);
			accum.m_angular[1].addMul(impB, angularJacobian->m_angular[1]);
		}
		accum.m_iterSumImpulses.add(impulse);
	}

	template <int SINGLE, int B, int CLIP, int CONVERGE>
	inline void solveNormal(const hknpStreamContactJacobian* header, const JacAngular* angularJacobian, int pointIndex, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats)
	{
		const hkSimdReal dv = calcNormalVelDiff<SINGLE>(accum, header->m_normal, angularJacobian);
		hkSimdReal checkdv;
		checkdv.load<1>(&state->firstNormalImpulse + pointIndex);
		checkdv.setMax(checkdv, dv);
		if (checkdv.isLessEqualZero())
		{
			return;
		}
		hkSimdReal impulse;
		impulse.setMul(getEffMass(angularJacobian), dv);
		clipBelow(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		clipAndStoreImpulse<CLIP>(clipper, &state->firstNormalImpulse + pointIndex, impulse);
		applyImpulse<SINGLE>(accum, header->m_normal, angularJacobian, impulse);
	}

	template <int A, int SINGLE, int C, int D, int CLIP, int CONVERGE>
	void solveContactNormals(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, VelocityAccumulator& accum, ImpulseClipper& clipper, SolveStateHdr* state, ConvergeState& converge, Stats& stats);
}

// src: PC_PDB_2019 0x1416cc8f0
template <>
void StreamContactSolver::solveContactNormals<1,1,0,1,1,0>(hknpCsUint8Reader& reader, const hknpStreamContactJacobian* jh, StreamContactSolver::VelocityAccumulator& accum, StreamContactSolver::ImpulseClipper& clipper, StreamContactSolver::SolveStateHdr* state, StreamContactSolver::ConvergeState& converge, StreamContactSolver::Stats& stats)
{
	const JacAngular* angularJacobian = reinterpret_cast<const JacAngular*>(jh + 1);
	for (int pointIndex = 0; pointIndex < jh->m_numPoints; pointIndex++)
	{
		solveNormal<1, 1, 1, 0>(jh, angularJacobian, pointIndex, accum, clipper, state, converge, stats);
		angularJacobian++;
	}
}
