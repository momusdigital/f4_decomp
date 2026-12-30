#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// src: Havok 2014.1.0 SDK, hkaFootPlacementIkSolver.h (class layouts also from the 1.10.155 PDB)
class hkaSkeleton;

// src: Havok 2014.1.0 SDK, hkaRaycastInterface.h
class hkaRaycastInterface
{
public:
	virtual ~hkaRaycastInterface() {}
	virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, hkUint32 collisionFilterInfo, float& hitFractionOut, hkVector4f& normalWSOut);
	virtual hkBool castRay(const hkVector4f& fromWS, const hkVector4f& toWS, float& hitFractionOut, hkVector4f& normalWSOut);
};

class hkaPose
{
public:
	enum PropagateOrNot
	{
		DONT_PROPAGATE = 0,
		PROPAGATE = 1,
	};

	const hkQsTransformf& getBoneModelSpace(int boneIndex) const;

	hkQsTransformf& accessBoneModelSpace(int boneIndex, PropagateOrNot propagateOrNot);

private:
	const hkQsTransformf& calculateBoneModelSpace(int boneIndex) const;
	enum
	{
		F_BONE_LOCAL_DIRTY = 0x1,
		F_BONE_MODEL_DIRTY = 0x2,
		F_BONE_INTERNAL_FLAG1 = 0x4,
		F_BONE_INTERNAL_FLAG2 = 0x8,
		F_BONE_INTERNAL_FLAG3 = 0x10,
	};

	int isFlagOn(int boneIndex, unsigned int flagToCheck) const;

	const hkaSkeleton* m_skeleton;
	mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
	mutable hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
	mutable hkArray<hkUint32, hkContainerHeapAllocator> m_boneFlags;
	mutable hkBool m_modelInSync;
	mutable hkBool m_localInSync;
	hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;
};

// src: Havok 2014.1.0 SDK, hkaPose.inl
inline const hkQsTransformf& hkaPose::getBoneModelSpace(int boneIndex) const
{
	if (!isFlagOn(boneIndex, F_BONE_MODEL_DIRTY))
		return m_modelPose[boneIndex];
	else
		return calculateBoneModelSpace(boneIndex);
}

// src: Havok 2014.1.0 SDK, hkaPose.inl
inline int hkaPose::isFlagOn(int boneIndex, unsigned int flagToCheck) const
{
	return m_boneFlags[boneIndex] & flagToCheck;
}

// src: Havok 2014.1.0 SDK, hkaTwoJointsIkSolver.h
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
		float m_cosineMaxHingeAngle;
		float m_cosineMinHingeAngle;
		float m_maxKneeAngleDifference;
		float m_firstJointIkGain;
		float m_secondJointIkGain;
		float m_endJointIkGain;
		hkVector4f m_endTargetMS;
		hkQuaternionf m_endTargetRotationMS;
		hkVector4f m_endBoneOffsetLS;
		hkQuaternionf m_endBoneRotationOffsetLS;
		hkBool m_enforceEndPosition;
		hkBool m_enforceEndRotation;

		Setup() :
			m_firstJointIdx(-1),
			m_secondJointIdx(-1),
			m_endBoneIdx(-1),
			m_firstJointTwistIdx(-1),
			m_secondJointTwistIdx(-1),
			m_hingeAxisLS(hkVector4f::getZero()),
			m_cosineMaxHingeAngle(-1),
			m_cosineMinHingeAngle(1),
			m_maxKneeAngleDifference(0.0f),
			m_firstJointIkGain(1),
			m_secondJointIkGain(1),
			m_endJointIkGain(1),
			m_endTargetMS(hkVector4f::getZero()),
			m_endTargetRotationMS(hkQuaternionf::getIdentity()),
			m_endBoneOffsetLS(hkVector4f::getZero()),
			m_endBoneRotationOffsetLS(hkQuaternionf::getIdentity()),
			m_enforceEndPosition(true),
			m_enforceEndRotation(false)
		{
		}
	};

	static hkBool solve(const Setup& setup, hkaPose& poseInOut);
};

// src: Havok 2014.1.0 SDK, hkaFootPlacementIkSolver.h
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
	struct Setup
	{
		const hkaSkeleton* m_skeleton;
		hkInt16 m_hipIndex;
		hkInt16 m_kneeIndex;
		hkInt16 m_ankleIndex;
		hkVector4f m_kneeAxisLS;
		hkVector4f m_footEndLS;
		hkVector4f m_worldUpDirectionWS;
		hkVector4f m_modelUpDirectionMS;
		float m_originalGroundHeightMS;
		float m_footPlantedAnkleHeightMS;
		float m_footRaisedAnkleHeightMS;
		float m_maxAnkleHeightMS;
		float m_minAnkleHeightMS;
		float m_cosineMaxKneeAngle;
		float m_cosineMinKneeAngle;
		float m_raycastDistanceUp;
		float m_raycastDistanceDown;
		bool m_useFootLocking;
	};

	struct Input
	{
		hkQsTransformf m_originalAnkleTransformMS;
		hkQsTransformf m_worldFromModel;
		bool m_footPlacementOn;
		hkaRaycastInterface* m_raycastInterface;
		float m_onOffGain;
		float m_groundAscendingGain;
		float m_groundDescendingGain;
		float m_footPlantedGain;
		float m_footRaisedGain;
		float m_footLockingGain;
		float m_maxKneeAngleDifference;
		hkUint32 m_collisionFilterInfo;
		bool m_useCollisionFilterInfo;
		hkBool m_keepSourceFootEndAboveGround;
	};

	struct Output
	{
		hkVector4f m_groundNormal;
		float m_verticalError;
		hkVector4f m_targetProjectedPositionWS;
		bool m_hitSomething;
	};

	hkaFootPlacementIkSolver(const Setup& setup);
	void doFootPlacement(const Input& input, Output& output, hkaPose& poseInOut);

	Setup m_setup;

private:
	bool castFoot(const Input& input, const hkVector4f& footWS, const hkVector4f& footEndWS, hkVector4f& projectedFootWSOut, hkVector4f& groundNormalWSOut) const;
	void calcBlendedGroundHeight(const hkSimdFloat32& actualGroundHeightWS, const hkSimdFloat32& desiredFootHeightMS, const Input& input, hkSimdFloat32& blendedGroundHeightWS);
	void setFootNotPlanted(const hkVector4f& worldUpMS, const hkSimdFloat32& desiredFootHeightMS, const hkQsTransformf& footCurrentMS, const hkVector4f& footCurrentPosWS, Output& output, bool& footPlacementOn, hkSimdFloat32& blendedGroundHeightWS, hkSimdFloat32& actualGroundHeightWS, hkVector4f& groundNormalWS, hkVector4f& footTargetPosMS);

	float m_currentWeight;
	float m_previousGroundHeightWS;
	hkVector4f m_previousGroundNormalWS;
	float m_previousVerticalDisplacement;
	hkBool m_isFootLocked;
	hkVector4f m_lockedFootPositionInWS;
	float m_footLockUnlockFactor;
	hkBool m_firstTime;
	hkVector4f m_footUnlockingOffset;
};

// Q14: simplified stand-in for the same-unit callee, defined ahead of the caller
bool hkaFootPlacementIkSolver::castFoot(const Input& input, const hkVector4f& footWS, const hkVector4f& footEndWS, hkVector4f& projectedFootWSOut, hkVector4f& groundNormalWSOut) const
{
	hkVector4f fromWS;
	fromWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceUp));
	hkVector4f toWS;
	toWS.setSubMul(footEndWS, m_setup.m_worldUpDirectionWS, hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceDown));
	float hitFraction;
	hkVector4f normalWS;
	hkBool hit = input.m_useCollisionFilterInfo
		? input.m_raycastInterface->castRay(fromWS, toWS, input.m_collisionFilterInfo, hitFraction, normalWS)
		: input.m_raycastInterface->castRay(fromWS, toWS, hitFraction, normalWS);
	if (!hit)
		return false;
	projectedFootWSOut.setInterpolate(fromWS, toWS, hkSimdFloat32::fromFloat(hitFraction));
	groundNormalWSOut = normalWS;
	return true;
}

// @f4-second-body 0x141720130
void hkaFootPlacementIkSolver::setFootNotPlanted(const hkVector4f& worldUpMS, const hkSimdFloat32& desiredFootHeightMS, const hkQsTransformf& footCurrentMS, const hkVector4f& footCurrentPosWS, Output& output, bool& footPlacementOn, hkSimdFloat32& blendedGroundHeightWS, hkSimdFloat32& actualGroundHeightWS, hkVector4f& groundNormalWS, hkVector4f& footTargetPosMS)
{
	output.m_hitSomething = false;
	output.m_verticalError = 0.0f;
	groundNormalWS = m_previousGroundNormalWS;
	const hkSimdFloat32 previousVerticalDisplacement = hkSimdFloat32::fromFloat(m_previousVerticalDisplacement);
	footTargetPosMS.setAddMul(footCurrentMS.m_translation, worldUpMS, previousVerticalDisplacement);
	actualGroundHeightWS = m_setup.m_worldUpDirectionWS.dot<3>(footCurrentPosWS) + previousVerticalDisplacement - desiredFootHeightMS;
	blendedGroundHeightWS = actualGroundHeightWS;
	footPlacementOn = false;
	m_isFootLocked = false;
}

// Q14: simplified stand-in for the same-unit callee, defined ahead of the caller
void hkaFootPlacementIkSolver::calcBlendedGroundHeight(const hkSimdFloat32& actualGroundHeightWS, const hkSimdFloat32& desiredFootHeightMS, const Input& input, hkSimdFloat32& blendedGroundHeightWS)
{
	if (m_currentWeight == 0.0f)
	{
		blendedGroundHeightWS = actualGroundHeightWS;
		return;
	}
	const hkSimdFloat32 plantedHeight = hkSimdFloat32::fromFloat(m_setup.m_footPlantedAnkleHeightMS);
	const hkSimdFloat32 raisedHeight = hkSimdFloat32::fromFloat(m_setup.m_footRaisedAnkleHeightMS);
	hkSimdFloat32 plantedFactor;
	plantedFactor.setClampedZeroOne(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - (desiredFootHeightMS - plantedHeight) / (raisedHeight - plantedHeight));
	const hkSimdFloat32 raisedGain = hkSimdFloat32::fromFloat(input.m_footRaisedGain);
	const hkSimdFloat32 footGain = (hkSimdFloat32::fromFloat(input.m_footPlantedGain) - raisedGain) * plantedFactor + raisedGain;
	const hkSimdFloat32 previousHeight = hkSimdFloat32::fromFloat(m_previousGroundHeightWS);
	const hkSimdFloat32 groundGain = actualGroundHeightWS < previousHeight ? hkSimdFloat32::fromFloat(input.m_groundDescendingGain) : hkSimdFloat32::fromFloat(input.m_groundAscendingGain);
	blendedGroundHeightWS = footGain * groundGain * (actualGroundHeightWS - previousHeight) + previousHeight;
}

// src: PC_PDB_2019 0x14171ed10
void hkaFootPlacementIkSolver::doFootPlacement(const Input& input, Output& output, hkaPose& poseInOut)
{
	bool footPlacementOn;
	hkQsTransformf modelFromWorld;
	hkVector4f groundNormalWS;
	hkVector4f worldUpMS;
	hkSimdFloat32 desiredFootHeightMS;
	hkVector4f footCurrentPosWS;
	hkQsTransformf footCurrentMS;
	hkVector4f footTargetPosMS;
	hkSimdFloat32 actualGroundHeightWS;
	hkSimdFloat32 blendedGroundHeightWS;
	// Q14: one foot-end point shared by the height check and the ray cast, declared with the frame locals
	hkVector4f footEndCurrentPosWS;

	modelFromWorld.setInverse(input.m_worldFromModel);

	worldUpMS._setRotatedDir(modelFromWorld.m_rotation, m_setup.m_worldUpDirectionWS);

	output.m_hitSomething = true;

	footCurrentMS = poseInOut.getBoneModelSpace(m_setup.m_ankleIndex);

	footCurrentPosWS._setTransformedPos(input.m_worldFromModel, footCurrentMS.m_translation);

	const hkSimdFloat32 originalGroundHeightMS = hkSimdFloat32::fromFloat(m_setup.m_originalGroundHeightMS);

	desiredFootHeightMS = input.m_originalAnkleTransformMS.m_translation.dot<3>(m_setup.m_modelUpDirectionMS);

	if (input.m_keepSourceFootEndAboveGround)
	{
		footEndCurrentPosWS._setTransformedPos(footCurrentMS, m_setup.m_footEndLS);
		hkSimdFloat32 footEndHeight = footEndCurrentPosWS.dot<3>(worldUpMS);
		if (footEndHeight < originalGroundHeightMS)
			desiredFootHeightMS.sub(footEndHeight - originalGroundHeightMS);
	}

	output.m_targetProjectedPositionWS = footCurrentPosWS;

	footPlacementOn = input.m_footPlacementOn;

	if (!footPlacementOn)
	{
		setFootNotPlanted(worldUpMS, desiredFootHeightMS, footCurrentMS, footCurrentPosWS, output, footPlacementOn, blendedGroundHeightWS, actualGroundHeightWS, groundNormalWS, footTargetPosMS);
	}
	else
	{
		hkVector4f projectedFootPosWS;
		footEndCurrentPosWS._setTransformedPos(footCurrentMS, m_setup.m_footEndLS);
		footEndCurrentPosWS._setTransformedPos(input.m_worldFromModel, footEndCurrentPosWS);
		bool footHitGround = castFoot(input, footCurrentPosWS, footEndCurrentPosWS, projectedFootPosWS, groundNormalWS);
		// Q14: copy construction (block copy) rather than assignment
		hkVector4f errorProjectedFootPosWS = projectedFootPosWS;
		if (!footHitGround)
		{
			setFootNotPlanted(worldUpMS, desiredFootHeightMS, footCurrentMS, footCurrentPosWS, output, footPlacementOn, blendedGroundHeightWS, actualGroundHeightWS, groundNormalWS, footTargetPosMS);
			calcBlendedGroundHeight(actualGroundHeightWS, desiredFootHeightMS, input, blendedGroundHeightWS);
		}
		else
		{
			if (m_setup.m_useFootLocking)
			{
				if (m_firstTime)
				{
					m_lockedFootPositionInWS = footCurrentPosWS;
					m_firstTime = false;
				}
				bool wasFootLocked = m_isFootLocked;
				if (desiredFootHeightMS < hkSimdFloat32::fromFloat(m_setup.m_footPlantedAnkleHeightMS))
				{
					m_isFootLocked = true;
					if (!wasFootLocked)
					{
						m_lockedFootPositionInWS = footCurrentPosWS;
						m_footLockUnlockFactor = 1.0f;
					}
					else
					{
						castFoot(input, m_lockedFootPositionInWS, m_lockedFootPositionInWS, errorProjectedFootPosWS, groundNormalWS);
						m_lockedFootPositionInWS = errorProjectedFootPosWS;
					}
				}
				else
				{
					m_isFootLocked = false;
					if (wasFootLocked)
						m_footLockUnlockFactor = 1.0f;
				}
			}
			output.m_hitSomething = true;

			actualGroundHeightWS = m_setup.m_worldUpDirectionWS.dot<3>(projectedFootPosWS);

			// Q14: both heights named before the error sum; target output written after the foot target projection
			const hkSimdFloat32 errorProjectedHeightWS = m_setup.m_worldUpDirectionWS.dot<3>(errorProjectedFootPosWS);
			const hkSimdFloat32 currentHeightWS = m_setup.m_worldUpDirectionWS.dot<3>(footCurrentPosWS);
			output.m_verticalError = (errorProjectedHeightWS + (desiredFootHeightMS - originalGroundHeightMS) - currentHeightWS).getReal();
			hkVector4f& tgt = output.m_targetProjectedPositionWS;
			tgt = errorProjectedFootPosWS;
			footTargetPosMS.setAddMul(projectedFootPosWS, m_setup.m_worldUpDirectionWS, -actualGroundHeightWS);

			groundNormalWS.zeroComponent<3>();
			calcBlendedGroundHeight(actualGroundHeightWS, desiredFootHeightMS, input, blendedGroundHeightWS);

			if (m_setup.m_useFootLocking)
			{
				hkVector4f footLockOffset;
				footLockOffset.setSub(m_lockedFootPositionInWS, footTargetPosMS);
				hkSimdFloat32 lockDot = m_setup.m_worldUpDirectionWS.dot<3>(footLockOffset);
				footLockOffset.subMul(m_setup.m_worldUpDirectionWS, lockDot);
				m_footLockUnlockFactor = (1.0f - input.m_footLockingGain) * m_footLockUnlockFactor;
				if (m_isFootLocked)
				{
					footTargetPosMS.addMul(footLockOffset, hkSimdFloat32::getConstant<HK_QUADREAL_1>() - hkSimdFloat32::fromFloat(m_footLockUnlockFactor));
					blendedGroundHeightWS = m_setup.m_worldUpDirectionWS.dot<3>(m_lockedFootPositionInWS);
				}
				else
				{
					footTargetPosMS.addMul(footLockOffset, hkSimdFloat32::fromFloat(m_footLockUnlockFactor));
				}
			}

			footTargetPosMS.addMul(m_setup.m_worldUpDirectionWS, blendedGroundHeightWS);
			footTargetPosMS._setTransformedPos(modelFromWorld, footTargetPosMS);
			footTargetPosMS.addMul(worldUpMS, desiredFootHeightMS - originalGroundHeightMS);

			// Q14: both ankle limits read before the height test
			const hkSimdFloat32 maxAnkleHeightMS = hkSimdFloat32::fromFloat(m_setup.m_maxAnkleHeightMS);
			const hkSimdFloat32 minAnkleHeightMS = hkSimdFloat32::fromFloat(m_setup.m_minAnkleHeightMS);
			const hkSimdFloat32 footTargetHeight = footTargetPosMS.dot<3>(m_setup.m_modelUpDirectionMS);
			if (footTargetHeight > maxAnkleHeightMS)
				footTargetPosMS.addMul(m_setup.m_modelUpDirectionMS, maxAnkleHeightMS - footTargetHeight);
			if (footTargetHeight < minAnkleHeightMS)
			{
				setFootNotPlanted(worldUpMS, desiredFootHeightMS, footCurrentMS, footCurrentPosWS, output, footPlacementOn, blendedGroundHeightWS, actualGroundHeightWS, groundNormalWS, footTargetPosMS);
			}
			{
				hkVector4f verticalDisplacement;
				verticalDisplacement.setSub(footTargetPosMS, footCurrentMS.m_translation);
				m_previousVerticalDisplacement = verticalDisplacement.dot<3>(m_setup.m_modelUpDirectionMS).getReal();
			}
		}
	}

	float targetWeight = footPlacementOn ? 1.0f : 0.0f;
	m_currentWeight = m_currentWeight + (targetWeight - m_currentWeight) * input.m_onOffGain;
	if (m_currentWeight < 0.01f)
		m_currentWeight = 0.0f;

	if (m_currentWeight > 0.0f)
	{
		hkaTwoJointsIkSolver::Setup ikSetup;
		ikSetup.m_firstJointIdx = m_setup.m_hipIndex;
		ikSetup.m_secondJointIdx = m_setup.m_kneeIndex;
		ikSetup.m_endBoneIdx = m_setup.m_ankleIndex;
		ikSetup.m_hingeAxisLS = m_setup.m_kneeAxisLS;
		ikSetup.m_endTargetMS = footTargetPosMS;
		ikSetup.m_cosineMinHingeAngle = m_setup.m_cosineMinKneeAngle;
		ikSetup.m_cosineMaxHingeAngle = m_setup.m_cosineMaxKneeAngle;
		ikSetup.m_maxKneeAngleDifference = input.m_maxKneeAngleDifference;
		ikSetup.m_firstJointIkGain = m_currentWeight;
		ikSetup.m_secondJointIkGain = m_currentWeight;
		ikSetup.m_endJointIkGain = m_currentWeight;
		hkaTwoJointsIkSolver::solve(ikSetup, poseInOut);

		hkQuaternionf extraRotation;
		{
			hkVector4f groundNormalMS;
			groundNormalMS._setRotatedDir(modelFromWorld.m_rotation, groundNormalWS);
			groundNormalMS.normalize<3>();
			hkQuaternionUtil::_computeShortestRotation(m_setup.m_modelUpDirectionMS, groundNormalMS, extraRotation);
		}

		{
			hkQuaternionf footRotation;
			footRotation.setMul(extraRotation, input.m_originalAnkleTransformMS.m_rotation);
			footRotation.m_vec.setInterpolate(input.m_originalAnkleTransformMS.m_rotation.m_vec, footRotation.m_vec, hkSimdFloat32::fromFloat(m_currentWeight));
			footRotation.normalize();
			poseInOut.accessBoneModelSpace(m_setup.m_ankleIndex, hkaPose::PROPAGATE).m_rotation = footRotation;
		}
	}
	else
	{
		output.m_verticalError = 0.0f;
	}

	m_previousGroundNormalWS = groundNormalWS;
	m_previousGroundHeightWS = blendedGroundHeightWS.getReal();
	output.m_groundNormal = groundNormalWS;
}
