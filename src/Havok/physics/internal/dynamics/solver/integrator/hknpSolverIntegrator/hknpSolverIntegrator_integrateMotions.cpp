#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"
#include "hknpCollisionTypes.h"
#include "types/hkBlockStreamAllocator.h"
#include "types/hkBlockStreamCommandWriter.h"
#include "types/hknpConstraint.h"

// offsets of the members that are gathered for four motions at once
enum MotionPropertiesOffset
{
	PROPERTIES_MAX_LINEAR_SPEED = offsetof(hknpMotionProperties, m_maxLinearSpeed),
	PROPERTIES_MAX_ANGULAR_SPEED = offsetof(hknpMotionProperties, m_maxAngularSpeed),
	PROPERTIES_LINEAR_DAMPING = offsetof(hknpMotionProperties, m_linearDamping),
	PROPERTIES_ANGULAR_DAMPING = offsetof(hknpMotionProperties, m_angularDamping),
	PROPERTIES_STABILIZATION_SPEED_THRESHOLD = offsetof(hknpMotionProperties, m_solverStabilizationSpeedThreshold),
	PROPERTIES_STABILIZATION_SPEED_REDUCTION = offsetof(hknpMotionProperties, m_solverStabilizationSpeedReduction)
};
enum MotionOffset
{
	MOTION_CENTER_OF_MASS = offsetof(hknpMotion, m_centerOfMassAndMassFactor),
	MOTION_ORIENTATION = offsetof(hknpMotion, m_orientation),
	MOTION_LINEAR_VELOCITY = offsetof(hknpMotion, m_linearVelocity)
};

class hknpSolverVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hkHalf m_invInertiaTensor[3];
	hkHalf m_invMassIntertia;
	__forceinline const hkFloat32* angularVelocity() const { return m_angularVelocity; }
};
class hknpSolverSumVelocity
{
public:
	hkFloat32 m_linearVelocity[3];
	hkFloat32 m_angularVelocity[3];
	hknpMotionId m_originalMotionId;
	hknpMotionPropertiesId m_motionPropertiesId;
	hkHalf m_angularSpeedLimit;
	__forceinline const hkHalf& getAngularSpeedLimit() const { return m_angularSpeedLimit; }
	__forceinline const hkFloat32* angularVelocity() const { return m_angularVelocity; }
};
struct hknpDeactivationState
{
	hkUint32 m_referencePosition;
	hkUint32 m_referenceOrientation;
	hkInt16 m_accumVelocityDiff;
	hkUint8 m_frameCounter;
	hkUint8 m_numDeactivationChecks;
	hkUint8 m_velocityScaleSquared[2];
	// Q14: the PDB gives this struct a size of 0x10; the two bytes after the scale squares are not named there
	hkUint8 unknown00e[2];
	int checkMotionForDeactivation(hknpMotion& motion, const hknpMotionProperties* props, const hkVector4f& com);
};
class hknpSpaceSplitter;
class hkIntSpaceUtil;
class hknpCsAbstractJacGrid;
class hknpSimulationContext;
class hknpSolverData;
struct hknpIdxRange;
class hknpSolverStepInfo
{
public:
	hkPadSpu<hkBlockStreamAllocator*> m_tempAllocator;
	hkPadSpu<hkBlockStreamAllocator*> m_heapAllocator;
	hknpSimulationContext* m_simulationContext;
	hknpSolverData* m_solverData;
	hkPadSpu<hkBool> m_updateBodiesOnLastSubIntegrationStep;
	hkPadSpu<const hknpSolverInfo*> m_solverInfo;
	hkPadSpu<const hknpSpaceSplitter*> m_spaceSplitter;
	hkPadSpu<const hkIntSpaceUtil*> m_intSpaceUtil;
	hkPadSpu<hknpIdxRange*> m_motionGridEntriesStart;
	hkPadSpu<hknpBody*> m_bodies;
	hkPadSpu<hknpMotion*> m_motions;
	hkPadSpu<const hknpBodyQuality*> m_qualities;
	hkPadSpu<hknpSolverVelocity*> m_solverVelocities;
	hkPadSpu<const hknpConstraint*> m_constraints;
	hkPadSpu<hknpCsAbstractJacGrid*> m_jacGrids[3];
	hkPadSpu<hknpSolverSumVelocity*> m_solverSumVelocities;
	hkPadSpu<hknpDeactivationState*> m_deactivationStates;
	hkPadSpu<const hknpMotionProperties*> m_motionProperties;
	hkPadSpu<hkUint32> m_numMotionProperties;
	hkPadSpu<const hknpBodyId*> m_dynamicBodyIds;
	hkPadSpu<hkUint32> m_numDynamicBodyIds;
	hkPadSpu<hkUint32*> m_numBodyChunksUpdated;
	hkUint32 m_numBodyChunksUpdatedVar;
};
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};
struct hknpSpaceSplitterData
{
	struct Int64Vector4
	{
		hkInt64 m_values[4];
		// Q14: forced inline: the listing adds the four products in place; a plain inline member compiles to a call
		__forceinline void addMul(const hkIntVector& v, int scale)
		{
			const int x = v.getComponent<0>();
			const int y = v.getComponent<1>();
			const int z = v.getComponent<2>();
			const int w = v.getComponent<3>();
			m_values[0] += x * scale;
			m_values[1] += y * scale;
			m_values[2] += z * scale;
			m_values[3] += w * scale;
		}
	};
	Int64Vector4 m_cellCenter[16];
};
class hknpDynamicSpaceSplitter;
class hknpGridSpaceSplitter;
class hkCommand;

// src: PDB 1.10.155 (class, members, the sizes)
class hkCommand
{
public:
	enum PrimaryType { TYPE_PHYSICS_INTERNAL = 2, TYPE_PHYSICS_EVENTS = 3 };
	hkCommand(PrimaryType primaryType, unsigned short secondaryType, int size)
	{
		m_sizePaddedTo16 = (unsigned short)HK_NEXT_MULTIPLE_OF(16, size);
		m_filterBits = 0;
		m_primaryType = primaryType;
		m_secondaryType = secondaryType;
	}
	unsigned short m_sizePaddedTo16;
	unsigned char m_filterBits;
	hkEnum<PrimaryType, unsigned char> m_primaryType;
	unsigned short m_secondaryType;
};
struct hknpEventType { enum Enum { LINEAR_INTEGRATION_CLIPPED = 13 }; };
struct hknpEvent : public hkCommand
{
	hknpEvent(hknpEventType::Enum eventType, int size) : hkCommand(TYPE_PHYSICS_EVENTS, (unsigned short)eventType, size) {}
};
struct hknpUnaryBodyEvent : public hknpEvent
{
	hknpUnaryBodyEvent(hknpEventType::Enum eventType, int size, hknpBodyId bodyId) : hknpEvent(eventType, size), m_bodyId(bodyId) {}
	hknpBodyId m_bodyId;
};
// src: PDB 1.10.155 (base, members, the size)
struct hknpLinearIntegrationClippedEvent : public hknpUnaryBodyEvent
{
	hknpLinearIntegrationClippedEvent(hknpBodyId bodyId, const hkVector4f& stolenVelocity)
		: hknpUnaryBodyEvent(hknpEventType::LINEAR_INTEGRATION_CLIPPED, 0x20, bodyId), m_stolenVelocity(stolenVelocity) {}
	hkVector4f m_stolenVelocity;
};
class hknpInternalCommand : public hkCommand
{
public:
	hknpInternalCommand(hknpBodyId bodyId, unsigned short secondaryType, int size)
		: hkCommand(TYPE_PHYSICS_INTERNAL, secondaryType, size) { m_bodyId = bodyId; }
	hknpBodyId m_bodyId;
};
struct hknpCellIndexModifiedCommand : public hknpInternalCommand
{
	hknpCellIndexModifiedCommand(hknpBodyId bodyId, unsigned char oldCellIndex, unsigned char newCellIndex)
		: hknpInternalCommand(bodyId, 0, 0x10), m_oldCellIndex(oldCellIndex), m_newCellIndex(newCellIndex) {}
	unsigned char m_oldCellIndex;
	unsigned char m_newCellIndex;
};
// src: PDB 1.10.155 (base, members at their offsets, the size)
class hknpSpaceSplitter : public hkBaseObject
{
public:
	enum SpaceSplitterType { TYPE_SINGLE = 0, TYPE_DYNAMIC = 1, TYPE_GRID = 2 };
	virtual void onShiftWorld(const hkVector4f&) = 0;
	// Q14: the PDB places m_type at 0x18; the bytes after the vtable pointer are not named there
	unsigned char unknown008[0x10];
	hkPadSpu<unsigned int> m_type;
	hkPadSpu<int> m_numGridCells;
	hkPadSpu<int> m_numLinks;
	int getCellIdx(const hkVector4f& pos) const;
};
// src: PDB 1.10.155 (base, members, the size, the method used)
class hknpDynamicSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(const hkVector4f&, int*) const;
	int m_totalPopulation;
	int m_populationCount[16];
	hkVector4f m_clusterCenters[16];
};
// src: PDB 1.10.155 (base, members, the size, the method used)
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
	void getCellIdxImpl(const hkVector4f&, int*) const;
	hkVector4f m_origin;
	hkSimdFloat32 m_shiftAxis0;
	hkSimdFloat32 m_shiftAxis1;
	hkVector4f m_axis0;
	hkVector4f m_axis1;
	hkPadSpu<int> m_numSplits;
	hkPadSpu<int> m_splitMask;
};
__forceinline int hknpSpaceSplitter::getCellIdx(const hkVector4f& pos) const
{
	int cellIdx = 0;
	if (m_type.val() == TYPE_SINGLE)
	{
		cellIdx = 0;
	}
	else if (m_type.val() == TYPE_DYNAMIC)
	{
		static_cast<const hknpDynamicSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
	}
	else if (m_type.val() == TYPE_GRID)
	{
		static_cast<const hknpGridSpaceSplitter*>(this)->getCellIdxImpl(pos, &cellIdx);
	}
	return cellIdx;
}
// src: PDB 1.10.155 (members, the size)
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
	void transformPositionIntoIntSpace(const hkVector4f& pos, hkVector4f& out) const
	{
		hkVector4f offsetPos;
		offsetPos.setAdd(pos, m_bitOffsetLow);
		out.setMul(offsetPos, m_bitScale);
	}
};

template <int NumGatheredMotions> struct GatherMotionIdsAndProperties
{
	int m_motionIds[NumGatheredMotions];
	hknpMotion* __restrict m_motions[NumGatheredMotions];
	const hknpMotionProperties* __restrict m_motionProperties[NumGatheredMotions];
	const int* m_motionIdsIn;
	hknpMotion* m_allMotions;
	const hknpMotionProperties* m_allMotionProperties;
	template <int GatherIndex> void step()
	{
		const int motionId = m_motionIdsIn[GatherIndex];
		hknpMotion* motion = &m_allMotions[motionId];
		m_motionProperties[GatherIndex] = &m_allMotionProperties[motion->m_motionPropertiesId.value()];
		m_motionIds[GatherIndex] = motionId;
		m_motions[GatherIndex] = motion;
	}
};


// Q14: the name is not known; the game keeps the recursion copies (steps 0 to 3 and the empty end) for each of the loaders below
template <int START, int END, int STEP = 1>
struct hkMxUnroller
{
	template <typename ACTION> static __forceinline void step(ACTION& action)
	{
		action.template step<START>();
		hkMxUnroller<START + STEP, END, STEP>::step(action);
	}
};
template <int END, int STEP>
struct hkMxUnroller<END, END, STEP>
{
	template <typename ACTION> static __forceinline void step(ACTION& action) {}
};

// Q14: the name is not known; the game keeps the constructor and the four steps for both velocity classes
template <typename VELOCITY>
struct LoadAngularVelocities
{
	const VELOCITY* m_velocities;
	hkMxVector<4>* m_angVelOut;
	__forceinline LoadAngularVelocities(const VELOCITY* velocities, hkMxVector<4>* angVelOut) : m_velocities(velocities), m_angVelOut(angVelOut) {}
	template <int I> __forceinline void step()
	{
		hkVector4f& angVel = m_angVelOut->m_vec.v[I];
		angVel.load<4, HK_IO_BYTE_ALIGNED>(m_velocities[I].angularVelocity());
		angVel.zeroComponent<3>();
	}
};
template <int N, typename VELOCITY>
__forceinline void getAngularVelocities(const VELOCITY* velocities, hkMxVector<N>& angVelOut)
{
	LoadAngularVelocities<VELOCITY> loader(velocities, &angVelOut);
	hkMxUnroller<0, N>::step(loader);
}
template <int N, typename VELOCITY>
__forceinline void getLinearVelocities(const VELOCITY* velocities, hkMxVector<N>& linVelOut)
{
	linVelOut.gather<sizeof(VELOCITY)>((const hkVector4f*)velocities);
}
// Q14: INFERRED, NOT READ FROM THE GAME: for four lanes, the only width used here, this function does nothing; its text and its three call places were chosen because the bytes match with them.
// The game keeps setVector<I> for every lane of the widths 2, 8 and 16 in this unit (26 functions), so code with a case per lane width stands somewhere in it; where, and under which name, is not known.
template <int N>
__forceinline void setVectorLanes(hkMxVector<N>& v)
{
	if (N == 2)
	{
		const hkVector4f* lanes = v.m_vec.v;
		((hkMxVector<2>&)v).setVector<0>(lanes[0]);
		((hkMxVector<2>&)v).setVector<1>(lanes[1]);
	}
	else if (N == 8)
	{
		const hkVector4f* lanes = v.m_vec.v;
		((hkMxVector<8>&)v).setVector<0>(lanes[0]);
		((hkMxVector<8>&)v).setVector<1>(lanes[1]);
		((hkMxVector<8>&)v).setVector<2>(lanes[2]);
		((hkMxVector<8>&)v).setVector<3>(lanes[3]);
		((hkMxVector<8>&)v).setVector<4>(lanes[4]);
		((hkMxVector<8>&)v).setVector<5>(lanes[5]);
		((hkMxVector<8>&)v).setVector<6>(lanes[6]);
		((hkMxVector<8>&)v).setVector<7>(lanes[7]);
	}
	else if (N == 16)
	{
		const hkVector4f* lanes = v.m_vec.v;
		((hkMxVector<16>&)v).setVector<0>(lanes[0]);
		((hkMxVector<16>&)v).setVector<1>(lanes[1]);
		((hkMxVector<16>&)v).setVector<2>(lanes[2]);
		((hkMxVector<16>&)v).setVector<3>(lanes[3]);
		((hkMxVector<16>&)v).setVector<4>(lanes[4]);
		((hkMxVector<16>&)v).setVector<5>(lanes[5]);
		((hkMxVector<16>&)v).setVector<6>(lanes[6]);
		((hkMxVector<16>&)v).setVector<7>(lanes[7]);
		((hkMxVector<16>&)v).setVector<8>(lanes[8]);
		((hkMxVector<16>&)v).setVector<9>(lanes[9]);
		((hkMxVector<16>&)v).setVector<10>(lanes[10]);
		((hkMxVector<16>&)v).setVector<11>(lanes[11]);
		((hkMxVector<16>&)v).setVector<12>(lanes[12]);
		((hkMxVector<16>&)v).setVector<13>(lanes[13]);
		((hkMxVector<16>&)v).setVector<14>(lanes[14]);
		((hkMxVector<16>&)v).setVector<15>(lanes[15]);
	}
}
template <int N>
__forceinline void calcAngularVelocityLimits(const hknpSolverSumVelocity* __restrict sumVels, hkMxVector<N>& angVelUpperLimit, hkMxVector<N>& angVelLowerLimit)
{
	hkSimdFloat32 limit0;
	limit0.setFromHalf(sumVels[0].getAngularSpeedLimit());
	hkVector4f limits0;
	limits0.setAll(limit0);
	angVelUpperLimit.template setVector<0>(limits0);
	hkSimdFloat32 limit1;
	limit1.setFromHalf(sumVels[1].getAngularSpeedLimit());
	hkVector4f limits1;
	limits1.setAll(limit1);
	angVelUpperLimit.template setVector<1>(limits1);
	hkSimdFloat32 limit2;
	limit2.setFromHalf(sumVels[2].getAngularSpeedLimit());
	hkVector4f limits2;
	limits2.setAll(limit2);
	angVelUpperLimit.template setVector<2>(limits2);
	hkSimdFloat32 limit3;
	limit3.setFromHalf(sumVels[3].getAngularSpeedLimit());
	hkVector4f limits3;
	limits3.setAll(limit3);
	angVelUpperLimit.template setVector<3>(limits3);
	angVelLowerLimit.setNeg<4>(angVelUpperLimit);
}
// Q14: per-motion loader of the linear velocity limits; the name is not known, the layout is read from the stack frame (pointers, step factor, outputs)
struct LoadLinearVelocityLimits
{
	const hknpSolverSumVelocity* m_sumVels;
	const hknpMotion** m_motions;
	hkSimdFloat32 m_invDeltaTime;
	hkMxVector<4> m_maxDeltaVel;
	hkMxVector<4> m_linearVelocityCage;
	template <int I> __forceinline void step()
	{
		hkSimdFloat32 maxDelta;
		maxDelta.setFromFloat(m_motions[I]->m_maxLinearAccelerationDistancePerStep);
		hkVector4f maxDeltaVel;
		maxDeltaVel.setAll(maxDelta * m_invDeltaTime);
		m_maxDeltaVel.template setVector<I>(maxDeltaVel);
		hkVector4f linearVelocityCage;
		linearVelocityCage.load<3>(m_motions[I]->m_linearVelocityCage);
		linearVelocityCage.zeroComponent<3>();
		m_linearVelocityCage.template setVector<I>(linearVelocityCage);
	}
};

template <int N>
__forceinline void calcLinearVelocityLimits_forEntireFrame(const hknpSolverVelocity* __restrict solverVels, const hknpSolverSumVelocity* __restrict sumVels, const hknpMotion* motions[N], const hknpMotionProperties* __restrict motionProperties, const hkSimdFloat32& invDeltaTime, hkMxVector<N>& linVelUpperLimit, hkMxVector<N>& linVelLowerLimit)
{
	hkMxVector<N> oldVelocity;
	oldVelocity.gatherWithOffset<MOTION_LINEAR_VELOCITY>((const void**)motions);
	LoadLinearVelocityLimits limits;
	limits.m_sumVels = sumVels;
	limits.m_motions = motions;
	limits.m_invDeltaTime = invDeltaTime;
	hkMxUnroller<0, N>::step(limits);
	const hkMxVector<N>& maxDeltaVel = limits.m_maxDeltaVel;
	hkMxVector<N> zero;
	zero.setZero();
	linVelLowerLimit.setMin(oldVelocity, zero);
	linVelUpperLimit.setMax(oldVelocity, zero);
	linVelLowerLimit.setMin(linVelLowerLimit, limits.m_linearVelocityCage);
	linVelUpperLimit.setMax(linVelUpperLimit, limits.m_linearVelocityCage);
	linVelLowerLimit.sub(maxDeltaVel);
	linVelUpperLimit.add(maxDeltaVel);
}

class hknpInternalMotionUtil
{
public:
	template <int N>
	static __forceinline void _integrateMotionTransform(hkMxVector<N>& linVel, hkMxVector<N>& angVel, const hkSimdFloat32& deltaTime, hkMxVector<N>& massCenterOut, hknpMotion* __restrict* motions)
	{
		hkSimdFloat32 halfDeltaTime;
		halfDeltaTime.setMul(deltaTime, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		hkMxSingle<N> halfDt;
		halfDt.setSimdReal(halfDeltaTime);
		hkMxQuaternion<N> dq;
		dq.setMul(angVel, halfDt);
		hkMxSingle<N> one;
		one.setConstant<HK_QUADREAL_1>();
		dq.setW(one);
		hkMxQuaternion<N> orientation;
		orientation.gatherWithOffset<MOTION_ORIENTATION>((const void**)motions);
		orientation.setMulQ(orientation, dq);
		orientation.normalize<4, HK_ACC_FULL, HK_SQRT_IGNORE>();
		massCenterOut.gatherWithOffset<MOTION_CENTER_OF_MASS>((const void**)motions);
		hkMxSingle<N> dt;
		dt.setSimdReal(deltaTime);
		massCenterOut.addMul(linVel, dt);
		orientation.scatterWithOffset<MOTION_ORIENTATION>((void**)motions);
		massCenterOut.scatterWithOffset<MOTION_CENTER_OF_MASS>((void**)motions);
	}
};

// Q14: hknpSimulationThreadContext::execCommand in the game (alone at 0x1416d4960); a free function here because the shared header defines the class without it
static __forceinline void execCommand(const hknpSimulationThreadContext& tl, const hkCommand& command)
{
	tl.m_commandWriter->exec(command);
}

class hknpSolverIntegrator
{
public:
	template <int N>
	static __forceinline void _stabilize(const hknpSolverInfo& solverInfo, const hknpMotionProperties* __restrict motionProperties[N], hkMxVector<N>& linVel);
	template <int N>
	static __forceinline void _fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* __restrict motionProperties[N], hkMxVector<N>& linVel, hkMxVector<N>& angVel);
	template <int N>
	static __forceinline void _integrateMotions(const hknpSolverStep& solverStep, hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, hknpMotion* __restrict motions, hknpDeactivationState* __restrict deactivationState, const int* __restrict motionIdsIn, const hknpMotionProperties* __restrict motionProperties, hknpSolverStepInfo* __restrict solverStepInfo, const hknpSimulationThreadContext& tl, hknpSpaceSplitterData* __restrict spaceSplitterData, hkUint32* const deactivate4Bits);
	static void integrateMotions(const hknpSolverStep& solverStep, hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, hknpMotion* __restrict motions, hknpDeactivationState* __restrict deactivationState, const int* motionIds, const hknpMotionProperties* motionProperties, hknpSolverStepInfo* solverStepInfo, const hknpSimulationThreadContext& tl, hknpSpaceSplitterData* spaceSplitterData, hkUint32* const deactivate4Bits);
};

template <int N>
__forceinline void hknpSolverIntegrator::_stabilize(const hknpSolverInfo& solverInfo, const hknpMotionProperties* __restrict motionProperties[N], hkMxVector<N>& linVel)
{
	hkMxReal<N> velLenSqrd;
	velLenSqrd.setDot<3>(linVel, linVel);
	hkMxReal<N> invVelLen;
	invVelLen.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(velLenSqrd);
	hkMxReal<N> velLen;
	velLen.setMul(invVelLen, velLenSqrd);
	hkMxReal<N> linFactor;
	linFactor.gatherWithOffset<PROPERTIES_STABILIZATION_SPEED_REDUCTION>((const void**)motionProperties);
	hkMxReal<N> subStepDt;
	subStepDt.setBroadcast(solverInfo.m_subStepDeltaTime);
	linFactor.mul(subStepDt);
	hkMxReal<N> reducedFactor;
	reducedFactor.setMin(linFactor, velLen);
	reducedFactor.mul(invVelLen);
	hkMxReal<N> one;
	one.setConstant<HK_QUADREAL_1>();
	reducedFactor.setSub(one, reducedFactor);
	hkMxReal<N> velocityThreshold;
	velocityThreshold.gatherWithOffset<PROPERTIES_STABILIZATION_SPEED_THRESHOLD>((const void**)motionProperties);
	hkMxMask<N> mask;
	velLen.greater(velocityThreshold, mask);
	hkMxVector<N> dampedLinVel;
	dampedLinVel.setMul(reducedFactor, linVel);
	linVel.setSelect(mask, linVel, dampedLinVel);
}

template <int N>
__forceinline void hknpSolverIntegrator::_fixupNansAndClipVelocities(const hknpSolverInfo& solverInfo, const hknpMotionProperties* __restrict motionProperties[N], hkMxVector<N>& linVel, hkMxVector<N>& angVel)
{
	hkMxMask<N> linNanMask;
	linVel.notEqual(linVel, linNanMask);
	hkMxMask<N> angNanMask;
	angVel.notEqual(angVel, angNanMask);
	hkMxVector<N> zero;
	zero.setZero();
	linVel.setSelect(linNanMask, zero, linVel);
	angVel.setSelect(angNanMask, zero, angVel);
	hkMxReal<N> maxLinSpeed;
	maxLinSpeed.gatherWithOffset<PROPERTIES_MAX_LINEAR_SPEED>((const void**)motionProperties);
	hkMxReal<N> maxAngSpeed;
	maxAngSpeed.gatherWithOffset<PROPERTIES_MAX_ANGULAR_SPEED>((const void**)motionProperties);
	hkMxReal<N> linSpeedSqrd;
	linSpeedSqrd.setDot<3>(linVel, linVel);
	hkMxReal<N> linFactor;
	linFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(linSpeedSqrd);
	hkMxReal<N> angSpeedSqrd;
	angSpeedSqrd.setDot<3>(angVel, angVel);
	hkMxReal<N> angFactor;
	angFactor.setSqrtInverse<HK_ACC_MID, HK_SQRT_SET_ZERO>(angSpeedSqrd);
	linFactor.setMul(linFactor, maxLinSpeed);
	angFactor.setMul(angFactor, maxAngSpeed);
	hkMxReal<N> one;
	one.setConstant<HK_QUADREAL_1>();
	linFactor.setMin(linFactor, one);
	angFactor.setMin(angFactor, one);
	linVel.mul(linFactor);
	angVel.mul(angFactor);
}

// @f4-second-body 0x14199d3e0
template <>
__forceinline void hknpSolverIntegrator::_integrateMotions<4>(const hknpSolverStep& solverStep, hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, hknpMotion* __restrict motions, hknpDeactivationState* __restrict deactivationState, const int* __restrict motionIdsIn, const hknpMotionProperties* __restrict motionProperties, hknpSolverStepInfo* __restrict solverStepInfo, const hknpSimulationThreadContext& tl, hknpSpaceSplitterData* __restrict spaceSplitterData, hkUint32* const deactivate4Bits)
{
	GatherMotionIdsAndProperties<4> s;
	s.m_motionIdsIn = motionIdsIn;
	s.m_allMotions = motions;
	s.m_allMotionProperties = motionProperties;
	hkMxUnroller<0, 4>::step(s);
	const hknpSolverInfo& solverInfo = *solverStepInfo->m_solverInfo;
	(void)solverStep;
	hkMxSingle<4> solverIntegrateVelocityFactor;
	solverIntegrateVelocityFactor.setVector(solverInfo.m_integrateVelocityFactor);
	hkMxVector<4> sumAngVel;
	hkMxVector<4> angVel;
	getAngularVelocities<4>(solverVels, angVel);
	getAngularVelocities<4>(sumVels, sumAngVel);
	angVel.sub(sumAngVel);
	hkMath::forcePrefetch<128>(&sumVels[16]);
	{
		// Q14: SHAPED: the f-suffixed type of these four locals is chosen because the bytes match with it, not read from the game
		hkMxRealf<4> damping;
		damping.gatherWithOffset<PROPERTIES_ANGULAR_DAMPING>((const void**)s.m_motionProperties);
		hkMxRealf<4> dt;
		dt.setBroadcast(solverInfo.m_deltaTime);
		damping.mul(dt);
		hkMxRealf<4> one;
		one.setConstant<HK_QUADREAL_1>();
		hkMxRealf<4> dampingFactor;
		dampingFactor.setSub(one, damping);
		angVel.mul(dampingFactor);
	}
	hkMxSingle<4> sumVelFactorVec;
	{
		hkSimdFloat32 invNumSteps;
		invNumSteps.setFromFloat(solverInfo.m_invNumSteps);
		hkVector4f invIntegrateVelocityScaled;
		invIntegrateVelocityScaled.setMul(invNumSteps, solverInfo.m_invIntegrateVelocityFactor);
		sumVelFactorVec.setVector(invIntegrateVelocityScaled);
	}
	hkMxVector<4> sumLinVel;
	hkMxVector<4> linVel;
	getLinearVelocities<4>(sumVels, sumLinVel);
	getLinearVelocities<4>(solverVels, linVel);
	linVel.zeroComponent<3>();
	linVel.sub(sumLinVel);
	{
		// Q14: SHAPED: the f-suffixed type of these four locals is chosen because the bytes match with it, not read from the game
		hkMxRealf<4> damping;
		damping.gatherWithOffset<PROPERTIES_LINEAR_DAMPING>((const void**)s.m_motionProperties);
		hkMxRealf<4> dt;
		dt.setBroadcast(solverInfo.m_deltaTime);
		damping.mul(dt);
		hkMxRealf<4> one;
		one.setConstant<HK_QUADREAL_1>();
		hkMxRealf<4> dampingFactor;
		dampingFactor.setSub(one, damping);
		linVel.mul(dampingFactor);
	}

	_stabilize<4>(solverInfo, s.m_motionProperties, linVel);
	setVectorLanes<4>(linVel);
	setVectorLanes<4>(angVel);
	_fixupNansAndClipVelocities<4>(solverInfo, s.m_motionProperties, linVel, angVel);
	setVectorLanes<4>(linVel);
	// previous-step linear velocity from clipped linear velocity
	sumLinVel.addMul(linVel, solverIntegrateVelocityFactor);
	sumLinVel.mul(sumVelFactorVec);

	// angular velocity limits and clipping
	hkMxVector<4> angVelUpperLimit;
	hkMxVector<4> angVelLowerLimit;
	calcAngularVelocityLimits<4>(sumVels, angVelUpperLimit, angVelLowerLimit);
	// Q14: SHAPED: the f-suffixed type of angVelClipped, absAngVel, absClipped and clipRatios is chosen because the bytes match with it, not read from the game
	hkMxVectorf<4> angVelClipped;
	angVelClipped.setMin(angVel, angVelUpperLimit);
	angVelClipped.setMax(angVelClipped, angVelLowerLimit);
	hkMxVectorf<4> absAngVel;
	absAngVel.setAbs(angVel);
	hkMxVectorf<4> absClipped;
	absClipped.setAbs(angVelClipped);
	hkMxVectorf<4> clipRatios;
	{
		hkMxSingle<4> sEps;
		sEps.setConstant<HK_QUADREAL_EPS>();
		absAngVel.setMax(absAngVel, sEps);
		absClipped.setMax(absClipped, sEps);
		clipRatios.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(absClipped, absAngVel);
	}
	hkVector4f clipRatioMin;
	clipRatios.horizontalMin<3>(clipRatioMin);
	// previous-step angular velocity from clipped angular velocity
	sumAngVel.addMul(angVelClipped, solverIntegrateVelocityFactor);
	sumAngVel.mul(sumVelFactorVec);
	sumAngVel.scatter<sizeof(hknpMotion)>(&motions->m_previousStepAngularVelocity, s.m_motionIds);
	angVelClipped.scatter<sizeof(hknpMotion)>(&motions->m_angularVelocity, s.m_motionIds);
	hkMath::prefetch128(&deactivationState[motionIdsIn[0]]);
	hkMath::prefetch128(&deactivationState[motionIdsIn[1]]);
	hkMath::prefetch128(&deactivationState[motionIdsIn[2]]);
	hkMath::prefetch128(&deactivationState[motionIdsIn[3]]);
	// linear velocity limits for the entire frame
	hkMxVector<4> linVelUpperLimit;
	hkMxVector<4> linVelLowerLimit;
	calcLinearVelocityLimits_forEntireFrame<4>(solverVels, sumVels, (const hknpMotion**)s.m_motions, motionProperties, solverInfo.m_invDeltaTime, linVelUpperLimit, linVelLowerLimit);
	hkMxVector<4> linVelClipped;
	{
		hkMxReal<4> clipRatio;
		clipRatio.setBroadcast(clipRatioMin);
		linVelClipped.setMul(clipRatio, sumLinVel);
	}
	linVelClipped.setMin(linVelClipped, linVelUpperLimit);
	linVelClipped.setMax(linVelClipped, linVelLowerLimit);
	hkVector4f stolenVelocities[4];
	{
		hkMxVector<4> clippedSumVel;
		clippedSumVel.setSub(linVelClipped, sumLinVel);
		clippedSumVel.store<sizeof(hkVector4f), 4, HK_IO_SIMD_ALIGNED>((hkFloat32*)stolenVelocities);
		sumLinVel = linVelClipped;
	}
	hkVector4f linearVelocitiesFromLastFrame[4];
	linVel.scatter<sizeof(hknpMotion)>(&motions->m_linearVelocity, s.m_motionIds);
	hkMxVector<4> massCenter;
	hknpInternalMotionUtil::_integrateMotionTransform<4>(sumLinVel, sumAngVel, solverInfo.m_deltaTime, massCenter, s.m_motions);
	s.m_motions[0]->m_previousStepLinearVelocity.store<4>((hkFloat32*)&linearVelocitiesFromLastFrame[0]);
	s.m_motions[1]->m_previousStepLinearVelocity.store<4>((hkFloat32*)&linearVelocitiesFromLastFrame[1]);
	s.m_motions[2]->m_previousStepLinearVelocity.store<4>((hkFloat32*)&linearVelocitiesFromLastFrame[2]);
	s.m_motions[3]->m_previousStepLinearVelocity.store<4>((hkFloat32*)&linearVelocitiesFromLastFrame[3]);
	sumLinVel.scatter<sizeof(hknpMotion)>(&motions->m_previousStepLinearVelocity, s.m_motionIds);

	hkSimdFloat32 stolenVelocityEps;
	stolenVelocityEps.setFromFloat(1e-6);
	for (int motionIndex = 0; motionIndex < 4; ++motionIndex)
	{
		hknpMotion* motion = s.m_motions[motionIndex];
		const hkVector4f com = motion->m_centerOfMassAndMassFactor;
		const int cellIndex = solverStepInfo->m_spaceSplitter->getCellIdx(com);
		const int motionId = s.m_motionIds[motionIndex];
		if (motionId != 0)
		{
			deactivate4Bits[motionIndex] = deactivationState[motionId].checkMotionForDeactivation(*motion, motionProperties, linearVelocitiesFromLastFrame[motionIndex]);
		}
		else
		{
			deactivate4Bits[motionIndex] = 0;
		}
		if (spaceSplitterData != 0 && motionId != 0)
		{
			hkVector4f intSpaceCenter;
			solverStepInfo->m_intSpaceUtil->transformPositionIntoIntSpace(com, intSpaceCenter);
			intSpaceCenter.setW(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkIntVector intCell;
			intCell.setConvertF32toS32(intSpaceCenter);
			spaceSplitterData->m_cellCenter[cellIndex].addMul(intCell, motion->m_spaceSplitterWeight);
		}
		if (motion->m_cellIndex != cellIndex && motion->m_cellIndex != 0xff)
		{
			hknpCellIndexModifiedCommand cellChangedCommand(motion->m_firstAttachedBodyId, motion->m_cellIndex, (unsigned char)cellIndex);
			execCommand(tl, cellChangedCommand);
		}
		const hkVector4f stolenVelocity = stolenVelocities[motionIndex];
		if (!stolenVelocity.allEqualZero<3>(stolenVelocityEps))
		{
			hknpLinearIntegrationClippedEvent clippedEvent(motion->m_firstAttachedBodyId, stolenVelocities[motionIndex]);
			execCommand(tl, clippedEvent);
		}
		motion->m_integrationFactor.setOne();
		motion->m_linearVelocityCage[2].setZero();
		motion->m_linearVelocityCage[1].setZero();
		motion->m_linearVelocityCage[0].setZero();
	}
}

// src: PC_PDB_2019 0x141999b70
void hknpSolverIntegrator::integrateMotions(const hknpSolverStep& solverStep, hknpSolverVelocity* __restrict solverVels, hknpSolverSumVelocity* __restrict sumVels, hknpMotion* __restrict motions, hknpDeactivationState* __restrict deactivationState, const int* motionIds, const hknpMotionProperties* motionProperties, hknpSolverStepInfo* solverStepInfo, const hknpSimulationThreadContext& tl, hknpSpaceSplitterData* spaceSplitterData, hkUint32* const deactivate4Bits)
{
	_integrateMotions<4>(solverStep, solverVels, sumVels, motions, deactivationState, motionIds, motionProperties, solverStepInfo, tl, spaceSplitterData, deactivate4Bits);
}
