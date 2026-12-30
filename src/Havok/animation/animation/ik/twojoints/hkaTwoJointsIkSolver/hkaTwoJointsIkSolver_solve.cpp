#define HK_DISABLE_ALL_MATH_CONSTRUCTORS 1
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#include "hkPlanarPrelude.h"

class hkMonitorStream
{
public:
	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;
		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};

	struct TimerBeginListCommand : public TimerCommand
	{
		const char* m_nameOfFirstSplit;
	};

	static hkMonitorStream& __cdecl getInstance()
	{
		extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
		return *hkMonitorStream__m_instance.getData();
	}

	__forceinline char* __cdecl getEnd() { return m_end.val(); }
	__forceinline char* __cdecl getCapacityMinus16() { return m_capacityMinus16.val(); }
	__forceinline hkBool __cdecl memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void __cdecl setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

#define HK_TIMER_BEGIN_LIST(NAME, FIRSTSPLIT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTSPLIT; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "St" NAME; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

#define HK_TIMER_END_LIST() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = "lt"; h->setTime(); mStream.setEnd(reinterpret_cast<char*>(h + 1)); } }

class hkaBone
{
public:
	hkStringPtr m_name;
	hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr m_name;
	hkArray<hkInt16> m_parentIndices;
	hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
	enum PropagateOrNot
	{
		DONT_PROPAGATE = 0,
		PROPAGATE = 1
	};

	__forceinline const hkaSkeleton* getSkeleton() const { return m_skeleton; }
	__forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const;
	__forceinline const hkQsTransformf& getBoneLocalSpace(int boneIdx) const;
	hkQsTransformf& accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot = DONT_PROPAGATE);
	__forceinline void setBoneModelSpace(int boneIdx, const hkQsTransformf& boneModel, PropagateOrNot propagateOrNot);
	// Q14: alternate branch order of setBoneModelSpace for commutative shufps tie-break
	__forceinline void setBoneModelSpaceNoFlip(int boneIdx, const hkQsTransformf& boneModel, PropagateOrNot propagateOrNot) { if (!propagateOrNot) makeFirstChildrenModelSpace(boneIdx); else makeAllChildrenLocalSpace(boneIdx); m_modelPose[boneIdx] = boneModel; m_boneFlags[boneIdx] = F_BONE_LOCAL_DIRTY; m_localInSync = false; }

private:
	typedef hkUint32 hkaPoseFlag;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransformf> m_localPose;
	mutable hkArray<hkQsTransformf> m_modelPose;
	mutable hkArray<hkaPoseFlag> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;
	hkArray<hkReal> m_floatSlotValues;

	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4,
		F_BONE_INTERNAL_FLAG2 = 0x8,
		F_BONE_INTERNAL_FLAG3 = 0x10
	};

	__forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const;
	__forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
	__forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const;
	__forceinline int isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const;
	__forceinline void setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag enumToCheck) const;
	__forceinline void clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag enumToCheck) const;
	__forceinline void makeAllChildrenLocalSpace(int boneIdx) const;
	__forceinline void makeFirstChildrenModelSpace(int boneIdx) const;
	const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;
};

int hkaPose::isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const { return m_boneFlags[boneIdx] & enumToCheck; }
void hkaPose::setFlag(int boneIdx, hkaPoseFlag enumToCheck) const { m_boneFlags[boneIdx] |= enumToCheck; }
void hkaPose::clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const { m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck); }
int hkaPose::isFlagOnExplicit(hkaPoseFlag flag, hkaPoseFlag enumToCheck) const { return flag & enumToCheck; }
void hkaPose::setFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag enumToCheck) const { flag |= enumToCheck; }
void hkaPose::clearFlagExplicit(hkaPoseFlag& flag, hkaPoseFlag enumToCheck) const { flag &= static_cast<hkaPoseFlag>(~enumToCheck); }

const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIdx) const
{
	if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
	{
		return m_modelPose[boneIdx];
	}
	else
	{
		return calculateBoneModelSpace(boneIdx);
	}
}

const hkQsTransformf& hkaPose::getBoneLocalSpace(int boneIdx) const
{
	if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY))
	{
		return m_localPose[boneIdx];
	}
	else
	{
		const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
		const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
		if (parentIdx != -1)
		{
			const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
			m_localPose[boneIdx].setMulInverseMul(modelFromParent, modelFromBone);
		}
		else
		{
			m_localPose[boneIdx] = modelFromBone;
		}
		clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
		return m_localPose[boneIdx];
	}
}

void hkaPose::makeAllChildrenLocalSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
	{
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			const hkInt16 parentId = m_skeleton->m_parentIndices[i];
			if (parentId != -1 && isFlagOn(parentId, F_BONE_INTERNAL_FLAG1))
			{
				getBoneLocalSpace(i);
				setFlag(i, F_BONE_INTERNAL_FLAG1);
				m_modelInSync = false;
			}
		}
	}
	{
		for (int i = boneIdx + 1; i < numBones; ++i)
		{
			hkaPoseFlag f = m_boneFlags[i];
			if (isFlagOnExplicit(f, F_BONE_INTERNAL_FLAG1))
			{
				setFlagExplicit(f, F_BONE_MODEL_DIRTY);
				clearFlagExplicit(f, F_BONE_INTERNAL_FLAG1);
				m_boneFlags[i] = f;
			}
		}
	}
}

void hkaPose::makeFirstChildrenModelSpace(int boneIdx) const
{
	const int numBones = m_skeleton->m_bones.getSize();
	for (int i = boneIdx + 1; i < numBones; ++i)
	{
		const hkInt16 parentId = m_skeleton->m_parentIndices[i];
		if (parentId == boneIdx)
		{
			getBoneModelSpace(i);
			m_boneFlags[i] = F_BONE_LOCAL_DIRTY;
			m_localInSync = false;
		}
	}
}

void hkaPose::setBoneModelSpace(int boneIdx, const hkQsTransformf& boneModel, PropagateOrNot propagateOrNot)
{
	// Q14: branch order chosen for exact VC++ 2012 register/shuffle tie-breaking
	if (propagateOrNot == PROPAGATE)
	{
		makeAllChildrenLocalSpace(boneIdx);
	}
	else
	{
		makeFirstChildrenModelSpace(boneIdx);
	}
	m_modelPose[boneIdx] = boneModel;
	m_boneFlags[boneIdx] = F_BONE_LOCAL_DIRTY;
	m_localInSync = false;
}

class hkaTwoJointsIkSolver : public hkReferencedObject
{
public:
	struct Setup
	{
		hkInt16 m_firstJointIdx;
		hkInt16 m_secondJointIdx;
		hkInt16 m_endBoneIdx;
		hkInt16 m_firstJointTwistIdx;
		hkInt16 m_secondJointTwistIdx;
		hkVector4f m_hingeAxisLS;
		hkReal m_cosineMaxHingeAngle;
		hkReal m_cosineMinHingeAngle;
		hkReal m_maxHingeAngleDifference;
		hkReal m_firstJointIkGain;
		hkReal m_secondJointIkGain;
		hkReal m_endJointIkGain;
		hkVector4f m_endTargetMS;
		hkQuaternionf m_endTargetRotationMS;
		hkVector4f m_endBoneOffsetLS;
		hkQuaternionf m_endBoneRotationOffsetLS;
		hkBool m_enforceEndPosition;
		hkBool m_enforceEndRotation;
	};

	static hkBool __cdecl solve(const Setup& setup, hkaPose& poseInOut);
};

inline void projectNormal(const hkVector4f& normal, const hkVector4f& vector, hkVector4f& inPlaneOut, hkVector4f& outOfPlaneOut)
{
	outOfPlaneOut.setMul(vector.dot<3>(normal), normal);
	inPlaneOut.setSub(vector, outOfPlaneOut);
}

// src: PC_PDB_2019 0x1418be770
hkBool hkaTwoJointsIkSolver::solve(const Setup& setup, hkaPose& poseInOut)
{
	HK_TIMER_BEGIN_LIST("TWOJOINTSOLVER", "INIT");

	if (!setup.m_enforceEndPosition && !setup.m_enforceEndRotation)
	{
		return true;
	}

	hkQsTransformf firstTwistOffset; firstTwistOffset.setIdentity();
	hkQsTransformf secondTwistOffset; secondTwistOffset.setIdentity();
	hkVector4f targetMS;

	if (setup.m_firstJointTwistIdx >= 0)
	{
		firstTwistOffset.setMulInverseMul(
			poseInOut.getBoneModelSpace(setup.m_firstJointIdx),
			poseInOut.getBoneModelSpace(setup.m_firstJointTwistIdx));
	}

	if (setup.m_secondJointTwistIdx >= 0)
	{
		secondTwistOffset.setMulInverseMul(
			poseInOut.getBoneModelSpace(setup.m_secondJointIdx),
			poseInOut.getBoneModelSpace(setup.m_secondJointTwistIdx));
	}

	if (setup.m_enforceEndPosition)
	{
		HK_TIMER_SPLIT_LIST("FIXLENGTH");

		const hkQsTransformf& modelFromFirst = poseInOut.getBoneModelSpace(setup.m_firstJointIdx);
		const hkQsTransformf& modelFromSecond = poseInOut.getBoneModelSpace(setup.m_secondJointIdx);
		const hkQsTransformf& modelFromEnd = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);

		{
			hkVector4f endPositionMS;
			if (!setup.m_enforceEndRotation)
			{
				targetMS = setup.m_endTargetMS;
				endPositionMS._setTransformedPos(modelFromEnd, setup.m_endBoneOffsetLS);
			}
			else
			{
				hkVector4f offsetLS;
				offsetLS._setRotatedInverseDir(setup.m_endBoneRotationOffsetLS, setup.m_endBoneOffsetLS);
				hkVector4f offsetMS;
				offsetMS._setRotatedDir(setup.m_endTargetRotationMS, offsetLS);
				targetMS.setSub(setup.m_endTargetMS, offsetMS);
				endPositionMS = modelFromEnd.getTranslation();
			}

			hkVector4f v1; v1.setSub(modelFromSecond.getTranslation(), modelFromFirst.getTranslation());
			hkVector4f v2; v2.setSub(endPositionMS, modelFromSecond.getTranslation());
			hkVector4f v3; v3.setSub(targetMS, modelFromFirst.getTranslation());

			hkQuaternionf rotation = poseInOut.getBoneModelSpace(setup.m_secondJointIdx).getRotation();
			rotation.normalize();

			hkVector4f hingeAxisMS;
			hingeAxisMS._setRotatedDir(rotation, setup.m_hingeAxisLS);

			hkVector4f v1_ip, v1_oop;
			projectNormal(hingeAxisMS, v1, v1_ip, v1_oop);

			hkVector4f v2_ip, v2_oop;
			projectNormal(hingeAxisMS, v2, v2_ip, v2_oop);

			hkVector4f v_extra;
			v_extra.setSub(v1_oop, v2_oop);
			const hkSimdFloat32 extra_sqr = v_extra.lengthSquared<3>();

			const hkSimdFloat32 d_sqr = v3.lengthSquared<3>();
			const hkSimdFloat32 dip_sqr = d_sqr - extra_sqr;

			const hkSimdFloat32 l1ip_sqr = v1_ip.lengthSquared<3>();
			const hkSimdFloat32 l2ip_sqr = v2_ip.lengthSquared<3>();
			const hkSimdFloat32 l1ip = l1ip_sqr.sqrt();
			const hkSimdFloat32 l2ip = l2ip_sqr.sqrt();

			hkSimdFloat32 cosAlpha;
			cosAlpha.setMin(
				hkSimdFloat32::fromFloat(setup.m_cosineMinHingeAngle),
				(dip_sqr - l1ip_sqr - l2ip_sqr) / (-(hkSimdFloat32::getConstant<HK_QUADREAL_2>() * l1ip * l2ip)));
			cosAlpha.setMax(hkSimdFloat32::fromFloat(setup.m_cosineMaxHingeAngle), cosAlpha);
			const hkSimdFloat32 desiredAngle = hkSimdFloat32::fromFloat(hkMath::acos(cosAlpha.getReal()));

			v1_ip.normalize<3>();
			v1_ip.setNeg<3>(v1_ip);
			v2_ip.normalize<3>();

			const hkSimdFloat32 currentAngle = hkSimdFloat32::fromFloat(hkMath::acos(v1_ip.dot<3>(v2_ip).getReal()));
			hkSimdFloat32 angleDiff = desiredAngle - currentAngle;
			{
				hkQsTransformf& secondJointMS = poseInOut.accessBoneModelSpace(setup.m_secondJointIdx, hkaPose::PROPAGATE);
				hkQuaternionf currentRot = secondJointMS.getRotation();
				currentRot.normalize();
				hkVector4f axis;
				axis._setRotatedDir(currentRot, setup.m_hingeAxisLS);
				axis.normalize<3>();

				const hkReal degToRad = 3.14159265358979323846f / 180.0f;
				if (setup.m_maxHingeAngleDifference > 0.0f && hkMath::fabs(angleDiff.getReal()) > setup.m_maxHingeAngleDifference * degToRad)
				{
					angleDiff.setFromFloat(setup.m_maxHingeAngleDifference * (angleDiff.getReal() > 0.0f ? 1.0f : -1.0f) * degToRad);
				}

				hkQuaternionf extra;
				extra.setAxisAngle(axis, angleDiff.getReal() * setup.m_secondJointIkGain);
				secondJointMS.m_rotation.setMul(extra, currentRot);
				secondJointMS.m_rotation.normalize();
			}
		}

		{
			HK_TIMER_SPLIT_LIST("FIXDIRECTION");

			const hkQsTransformf& firstMS = poseInOut.getBoneModelSpace(setup.m_firstJointIdx);
			const hkVector4f& firstPos = firstMS.getTranslation();

			hkVector4f endPos;
			if (setup.m_enforceEndRotation)
			{
				const hkQsTransformf& modelFromEnd2 = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
				endPos = modelFromEnd2.getTranslation();
			}
			else
			{
				const hkQsTransformf& modelFromEnd2 = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
				const hkVector4f& endBoneOffsetLS = setup.m_endBoneOffsetLS;
				endPos._setTransformedPos(modelFromEnd2, endBoneOffsetLS);
			}

			hkVector4f iToE_n;
			iToE_n.setSub(endPos, firstPos);
			iToE_n.normalize<3>();

			hkVector4f iToT_n;
			const hkVector4f& target = targetMS;
			iToT_n.setSub(target, firstPos);
			iToT_n.normalize<3>();

			hkQuaternionf extra;
			hkQuaternionUtil::_computeShortestRotationDamped(
				iToE_n, iToT_n, hkSimdFloat32::fromFloat(setup.m_firstJointIkGain), extra);

			{
				hkQsTransformf& firstJointOut = poseInOut.accessBoneModelSpace(setup.m_firstJointIdx, hkaPose::PROPAGATE);
				hkQuaternionf currentRot = firstJointOut.getRotation();
				firstJointOut.m_rotation.setMul(extra, currentRot);
				firstJointOut.m_rotation.normalize();
			}
		}
	}

	if (setup.m_enforceEndRotation)
	{
		hkQuaternionf modelFromEndRotationDesired;
		modelFromEndRotationDesired.setMulInverse(setup.m_endTargetRotationMS, setup.m_endBoneRotationOffsetLS);

		const hkQsTransformf& modelFromEndCurrent = poseInOut.getBoneModelSpace(setup.m_endBoneIdx);
		hkQsTransformf modelFromEnd = modelFromEndCurrent;
		modelFromEnd.m_rotation.setSlerp(
			modelFromEndCurrent.getRotation(),
			modelFromEndRotationDesired,
			hkSimdFloat32::fromFloat(setup.m_endJointIkGain));
		poseInOut.setBoneModelSpace(setup.m_endBoneIdx, modelFromEnd, hkaPose::PROPAGATE);
	}

	if (setup.m_firstJointTwistIdx >= 0)
	{
		hkQsTransformf xform;
		xform.setMul(poseInOut.getBoneModelSpace(setup.m_firstJointIdx), firstTwistOffset);
		poseInOut.setBoneModelSpace(setup.m_firstJointTwistIdx, xform, hkaPose::PROPAGATE);
	}

	if (setup.m_secondJointTwistIdx >= 0)
	{
		hkQsTransformf xform;
		xform.setMul(poseInOut.getBoneModelSpace(setup.m_secondJointIdx), secondTwistOffset);
		// Q14: alternate inline branch order matches the commutative shufps tie-break in twist2
		poseInOut.setBoneModelSpaceNoFlip(setup.m_secondJointTwistIdx, xform, hkaPose::PROPAGATE);
	}

	HK_TIMER_END_LIST();

	return true;
}
