// Functions of Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141720020  Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver.cpp:463
class hkaSkeleton;
class hkaRaycastInterface;

// src: PDB 1.10.155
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
		hkBool m_useFootLocking;
	};

	struct Input
	{
		hkQsTransformf m_originalAnkleTransformMS;
		hkQsTransformf m_worldFromModel;
		hkBool m_footPlacementOn;
		hkaRaycastInterface* m_raycastInterface;
		float m_onOffGain;
		float m_groundAscendingGain;
		float m_groundDescendingGain;
		float m_footPlantedGain;
		float m_footRaisedGain;
		float m_footLockingGain;
		float m_maxKneeAngleDifference;
		hkUint32 m_collisionFilterInfo;
		hkBool m_useCollisionFilterInfo;
		hkBool m_keepSourceFootEndAboveGround;
	};

	Setup m_setup;
	float m_currentWeight;
	float m_previousGroundHeightWS;
	hkVector4f m_previousGroundNormalWS;
	float m_previousVerticalDisplacement;
	hkBool m_isFootLocked;
	hkVector4f m_lockedFootPositionInWS;
	float m_footLockUnlockFactor;
	hkBool m_firstTime;
	hkVector4f m_footUnlockingOffset;

private:
	// src: PC_PDB_2019 0x141720020
	void calcBlendedGroundHeight(const hkSimdFloat32& actualGroundHeightWS, const hkSimdFloat32& desiredFootHeightMS,
		const Input& input, hkSimdFloat32& blendedGroundHeightWS);
};

// src: PC_PDB_2019 0x141720020
void hkaFootPlacementIkSolver::calcBlendedGroundHeight(const hkSimdFloat32& actualGroundHeightWS, const hkSimdFloat32& desiredFootHeightMS,
	const Input& input, hkSimdFloat32& blendedGroundHeightWS)
{
	if (0.0f == m_currentWeight)
	{
		blendedGroundHeightWS = actualGroundHeightWS;
		return;
	}

	hkSimdFloat32 footPlantedAnkleHeightMS = hkSimdFloat32::fromFloat(m_setup.m_footPlantedAnkleHeightMS);
	hkSimdFloat32 footRaisedAnkleHeightMS = hkSimdFloat32::fromFloat(m_setup.m_footRaisedAnkleHeightMS);
	hkSimdFloat32 plantedGain = hkSimdFloat32::fromFloat(input.m_footPlantedGain);
	__m128 prevGround = _mm_load1_ps(&m_previousGroundHeightWS);
	hkSimdFloat32 raisedGain = hkSimdFloat32::fromFloat(input.m_footRaisedGain);
	hkSimdFloat32 gainRange;
	gainRange.setSub(plantedGain, raisedGain);
	hkSimdFloat32 ankleHeightRange = footRaisedAnkleHeightMS - footPlantedAnkleHeightMS;
	hkSimdFloat32 footHeightRatio = (desiredFootHeightMS - footPlantedAnkleHeightMS) / ankleHeightRange;
	hkSimdFloat32 oneMinusRatio = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - footHeightRatio;
	__m128 actualDelta = _mm_sub_ps(actualGroundHeightWS.m_real, prevGround);
	__m128 descendingMask = _mm_cmplt_ps(actualGroundHeightWS.m_real, prevGround);

	hkSimdFloat32 raiseFactorFloat;
	raiseFactorFloat.setClampedZeroOne(oneMinusRatio);
	hkSimdFloat32 footHeightGain;
	footHeightGain.setAddMul(raisedGain, raiseFactorFloat, gainRange);

	__m128 ascendingGain = _mm_load1_ps(&input.m_groundAscendingGain);
	__m128 descendingGain = _mm_load1_ps(&input.m_groundDescendingGain);
	__m128 groundGain = _mm_or_ps(_mm_andnot_ps(descendingMask, ascendingGain), _mm_and_ps(descendingGain, descendingMask));

	blendedGroundHeightWS.m_real = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(footHeightGain.m_real, groundGain), actualDelta), prevGround);
}
