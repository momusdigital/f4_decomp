// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "shared/hkbEventProperty.h"

// @f4 0x14200a250  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:1071
namespace ns_BSLookAtModifierUtils_GetBoneAngleOffsetFwd {
class hkVector4f
{
public:
	float getComponent2() const { return m_quad.m128_f32[2]; }

	__m128 m_quad;
};



struct BSLookAtModifierBoneData
{
	void GetFwdAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetUpAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
	void GetSideAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arAxisMS) const;
};

class BSLookAtModifierUtils
{
public:
	static float GetFwdPlaneAngleToTarget_hkVector4f(const hkVector4f& arFwd, const hkVector4f& arUp, const hkVector4f& arSide, const hkVector4f& arAxis);
	static void GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
	                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
	                                  float& arAngleOffsetFwd);
};

// src: PC_PDB_2019 0x14200a250
void BSLookAtModifierUtils::GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
                                                  const BSLookAtModifierBoneData& arParentBoneC, const hkQsTransformf& arParentBoneMSC,
                                                  float& arAngleOffsetFwd)
{
	hkVector4f upAxisMS;
	hkVector4f fwdAxisMS;
	hkVector4f parentUpAxisMS;
	hkVector4f parentSideAxisMS;
	hkVector4f parentFwdAxisMS;
	arParentBoneC.GetFwdAxisMS(arParentBoneMSC, parentFwdAxisMS);
	arParentBoneC.GetUpAxisMS(arParentBoneMSC, parentUpAxisMS);
	arParentBoneC.GetSideAxisMS(arParentBoneMSC, parentSideAxisMS);
	arBoneC.GetFwdAxisMS(arBoneMSC, fwdAxisMS);
	arBoneC.GetUpAxisMS(arBoneMSC, upAxisMS);
	arAngleOffsetFwd = GetFwdPlaneAngleToTarget_hkVector4f(parentFwdAxisMS, parentUpAxisMS, parentSideAxisMS, fwdAxisMS);
	if (upAxisMS.getComponent2() < 0.0f)
		arAngleOffsetFwd = -arAngleOffsetFwd;
}
}   // namespace ns_BSLookAtModifierUtils_GetBoneAngleOffsetFwd

// @f4 0x14200a320  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:1099
namespace ns_BSLookAtModifierUtils_GetBoneAngleOffsetVert {
struct Node;

struct hkVector4f {
    uint64_t unk00;
    float value;
    uint32_t unk0c;
};

void BSLookAtModifierBoneData_GetFwdAxisMS(Node* obj, Node* other, hkVector4f* out);
void BSLookAtModifierBoneData_GetUpAxisMS(Node* obj, Node* other, hkVector4f* out);
float GetVerticalPlaneAngleToTarget_hkVector4f(hkVector4f* a, hkVector4f* b);

void BSLookAtModifierUtils_GetBoneAngleOffsetVert(Node* arBoneC, Node* arBoneMSC, Node* arParentBoneC, Node* arParentBoneMSC, float* arAngleOffsetVert)
{
    hkVector4f fwdAxisMS;
    hkVector4f parentUpAxisMS;
    hkVector4f upAxisMS;
    hkVector4f parentFwdAxisMS;

    BSLookAtModifierBoneData_GetFwdAxisMS(arParentBoneC, arParentBoneMSC, &parentFwdAxisMS);
    BSLookAtModifierBoneData_GetUpAxisMS(arParentBoneC, arParentBoneMSC, &parentUpAxisMS);
    BSLookAtModifierBoneData_GetFwdAxisMS(arBoneC, arBoneMSC, &fwdAxisMS);
    BSLookAtModifierBoneData_GetUpAxisMS(arBoneC, arBoneMSC, &upAxisMS);

    float result = GetVerticalPlaneAngleToTarget_hkVector4f(&parentUpAxisMS, &fwdAxisMS);
    *arAngleOffsetVert = result;
    if (upAxisMS.value < 0.0f)
        *arAngleOffsetVert = -result;
}
}   // namespace ns_BSLookAtModifierUtils_GetBoneAngleOffsetVert

// @f4 0x14200a3e0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:860
namespace ns_BSLookAtModifierUtils_ApplyLookToBone {
extern const unsigned int hkColor_YELLOW;
extern const unsigned int hkColor_BLACK;

struct BSLookAtModifierBoneData
{
	void GetFwdAxisMS(const hkQsTransformf& boneMS, hkVector4f& fwdMS) const;
	void GetUpAxisMS(const hkQsTransformf& boneMS, hkVector4f& upMS) const;
	void GetSideAxisMS(const hkQsTransformf& boneMS, hkVector4f& sideMS) const;

	short m_index;                     // 0x00
	hkVector4f m_fwdAxisLS;            // 0x10
	hkVector4f m_upAxisLS;             // 0x20
	hkBool m_specifyAxesByColor;       // 0x30
	signed char m_forwardAxisColor;    // 0x31
	signed char m_upAxisColor;         // 0x32
	float m_limitAngleDegrees;         // 0x34
	float m_limitAngleDegreesLeft;     // 0x38
	float m_limitAngleDegreesRight;    // 0x3c
	float m_limitAngleDegreesUp;       // 0x40
	float m_limitAngleDegreesDown;     // 0x44
	float m_onGain;                    // 0x48
	float m_offGain;                   // 0x4c
	float m_onLeadIn;                  // 0x50
	float m_offLeadIn;                 // 0x54
	hkBool m_rotateAboutAxes;          // 0x58
	hkBool m_enabled;                  // 0x59
	hkBool m_drawDebugInfo;            // 0x5a
	hkVector4f m_axisFwdLS;            // 0x60
	hkVector4f m_axisUpLS;             // 0x70
	hkVector4f m_axisSideLS;           // 0x80
	hkVector4f m_currentFwdAxisLS;     // 0x90
	hkQuaternionf m_currentRotMS;      // 0xa0
	float m_currentGain;               // 0xb0
	hkQsTransformf m_defaultRefTransformMS;  // 0xc0
	hkQsTransformf m_defaultRefTransformLS;  // 0xf0
	float m_defaultOffsetFwd;          // 0x120
	float m_defaultOffsetVert;         // 0x124
	hkQsTransformf m_customRefTransformMS;   // 0x130
	hkQsTransformf m_customRefTransformLS;   // 0x160
	float m_customOffsetFwd;           // 0x190
	float m_customOffsetVert;          // 0x194
	hkQsTransformf m_currentRefTransformMS;  // 0x1a0
	hkQsTransformf m_currentRefTransformLS;  // 0x1d0
	float m_currentOffsetFwd;          // 0x200
	float m_currentOffsetVert;         // 0x204
};

// stand-in for the behaviour modifier base: its fields are not read here
class hkbModifier
{
public:
	void* m_vtable;                    // 0x00
	uint64_t unk08;
	uint64_t m_variableBindingSet_m_pntr;
	uint64_t m_cachedBindables_m_data;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t m_userData;
	uint64_t m_name_m_stringAndFlag;
	uint64_t unk40;
	uint64_t m_nodeInfo;
	uint64_t unk50;
};

class BSLookAtModifier : public hkbModifier
{
public:
	hkBool m_additive;                       // 0x58
	hkBool m_clampAdditive;                  // 0x59
	signed char m_target;                    // 0x5a
	hkBool m_HeadTrackingOn1;                // 0x5b
	hkBool m_HeadTrackingOn2;                // 0x5c
	signed char m_characterType;             // 0x5d
	BSLookAtModifierBoneData m_rootBone;     // 0x60
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;     // 0x270
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;  // 0x280
	hkBool m_useIndividualLimitAngles;       // 0x290
	float m_limitAngleThresholdDegrees;      // 0x294
	hkBool m_continueLookOutsideOfLimit;     // 0x298
	float m_onGain;                          // 0x29c
	float m_offGain;                         // 0x2a0
	float m_onLeadIn;                        // 0x2a4
	float m_offLeadIn;                       // 0x2a8
	hkBool m_useBoneGains;                   // 0x2ac
	float m_refPoseBlendGain;                // 0x2b0
	int m_restoreDefaultRefPosEventId;       // 0x2b4
	hkVector4f m_targetLocation;             // 0x2c0
	hkBool m_targetOutsideLimits;            // 0x2d0
	hkbEventProperty m_targetOutOfLimitEvent;  // 0x2d8
	int m_snapToTargetEventId;               // 0x2e8
	hkBool m_lookActive;                     // 0x2ec
	hkBool m_modificationActive;             // 0x2ed
	float m_lookAtCameraX;                   // 0x2f0
	float m_lookAtCameraY;                   // 0x2f4
	float m_lookAtCameraZ;                   // 0x2f8
	hkBool m_drawDebugInfo;                  // 0x2fc
	hkBool m_prevLookAtTarget;               // 0x2fd
	hkBool m_targetOutsideLimitsPrev;        // 0x2fe
	hkBool m_buseCustomRefPose;              // 0x2ff
	float m_refPoseGain;                     // 0x300
	hkBool m_snapToTarget;                   // 0x304
	float m_timeStep;                        // 0x308
	hkBool m_curLookAtTarget;                // 0x30c
	hkVector4f m_curTargetLocation;          // 0x310
	hkBool m_ballBonesValid;                 // 0x320
};

class hkaPose
{
public:
	enum PropagateOrNot
	{
		DONT_PROPAGATE = 0,
		PROPAGATE = 1
	};

	hkQsTransformf& accessBoneModelSpace(int boneIndex, PropagateOrNot propagateOrNot);
};

namespace BSCustomUtils
{
	float CalcTimeDeltaAdjustedGain(float gain, float timeStep);
	void DrawDebugTripod(const hkQsTransformf& transform, float size);
	void DrawDebugVector(const hkVector4f& vector, const hkVector4f& origin, float length, int color);
	void Slerp(const hkQuaternionf& from, const hkQuaternionf& to, float t, hkQuaternionf& result);
}

class BSLookAtModifierUtils
{
public:
	struct TargetAngles
	{
		float ForwardPlane;
		float VerticalPlane;
	};

protected:
	static void ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC, BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt, const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle);
	static void DrawDebugBoneAxis(const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS, const hkVector4f& axis, int color);
	static void DrawDebugBoneLimitCone(const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS, const hkVector4f& boneFwdMS, const hkVector4f& cross, float angle);
};

namespace
{
	void DrawDebugBoneLimitsCone(const BSLookAtModifierBoneData& bone, const hkQsTransformf& characterWorldFromModel, const hkQsTransformf& boneMS);
	// @f4-second-body 0x14200c6b0
	void ValidateBoneTargetRotationAngle(float limitAngle, float& angle)
	{
		angle = hkMath::clamp(angle, hkMath::min2(limitAngle, 0.0f), hkMath::max2(limitAngle, 0.0f));
	}

	// @f4-second-body 0x14200b560
	float GetFwdPlaneAngleToTarget(const hkVector4f& fwdMS, const hkVector4f& upMS, const hkVector4f& sideMS, const hkVector4f& vecToTargetMS)
	{
		hkVector4f inPlane;
		inPlane.setSubMul(vecToTargetMS, upMS, vecToTargetMS.dot3(upMS));
		inPlane.normalize3();
		float angle = hkMath::acos(fwdMS.dot3(inPlane).getReal());
		if (sideMS.dot3(inPlane).getReal() > 0.0f)
			angle = -angle;
		return angle;
	}

	// @f4-second-body 0x14200b750
	float GetVerticalPlaneAngleToTarget(const hkVector4f& upMS, const hkVector4f& vecToTargetMS)
	{
		return 1.57079637f - hkMath::acos(upMS.dot3(vecToTargetMS).getReal());
	}

	// @f4-second-body 0x14200c710
	void GetBoneTargetRotation(const BSLookAtModifierBoneData& bone, const hkQsTransformf& boneMS, BSLookAtModifierUtils::TargetAngles& boneTargetAngles, const hkVector4f& vecToTargetMS, hkQuaternionf& targetRotMS)
	{
		hkVector4f fwdMS;
		hkVector4f upMS;
		hkVector4f sideMS;
		bone.GetFwdAxisMS(boneMS, fwdMS);
		bone.GetUpAxisMS(boneMS, upMS);
		bone.GetSideAxisMS(boneMS, sideMS);
		float fwdAngle = GetFwdPlaneAngleToTarget(fwdMS, upMS, sideMS, vecToTargetMS);
		ValidateBoneTargetRotationAngle(boneTargetAngles.ForwardPlane, fwdAngle);
		boneTargetAngles.ForwardPlane = fwdAngle;
		hkVector4f axis = bone.m_rotateAboutAxes ? upMS : hkVector4f(0.0f, 0.0f, upMS(2) < 0.0f ? -1.0f : 1.0f);
		targetRotMS.setAxisAngle(axis, fwdAngle);
		fwdMS.setRotatedDir(targetRotMS, fwdMS);
		fwdMS.normalize3();
		sideMS.setRotatedDir(targetRotMS, sideMS);
		sideMS.normalize3();
		if (!bone.m_rotateAboutAxes)
		{
			upMS.setRotatedDir(targetRotMS, upMS);
			upMS.normalize3();
		}
		float verticalAngle = GetVerticalPlaneAngleToTarget(upMS, vecToTargetMS);
		ValidateBoneTargetRotationAngle(boneTargetAngles.VerticalPlane, verticalAngle);
		boneTargetAngles.VerticalPlane = verticalAngle;
		hkQuaternionf verticalRot;
		verticalRot.setAxisAngle(sideMS, verticalAngle);
		targetRotMS.setMul(verticalRot, targetRotMS);
	}
}

// Q14: cross operands passed by value; chosen for the bytes (the two register copies come out in the original order only through by-value operands)
static inline void CrossOf(hkVector4f a, hkVector4f b, hkVector4f& out)
{
	out.setCross(a, b);
}

// src: PC_PDB_2019 0x14200a3e0
void BSLookAtModifierUtils::ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC, BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt, const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle)
{
	arBoneAtTargetAngle = false;
	if (arBone.m_index == -1)
		return;
	if (arBone.m_drawDebugInfo)
	{
		if (arLookAtModifier.m_useIndividualLimitAngles)
			BSCustomUtils::DrawDebugTripod(arBoneMS, 15.0f);
		else
			DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_axisFwdLS, 0xff000000);
	}

	hkVector4f boneFwdMS;
	arBone.GetFwdAxisMS(arBoneMS, boneFwdMS);
	hkQuaternionf rotationToApply;
	hkQuaternionf targetRotMS;
	hkVector4f boneTargetFwdMS;
	boneTargetFwdMS = boneFwdMS;
	targetRotMS = hkQuaternionf::getIdentity();

	if (arBone.m_enabled)
	{
		if (wantLookAt)
		{
			hkVector4f vecToTargetMS;
			vecToTargetMS.setSub(targetLocationMS, arBoneMS.m_translation);
			vecToTargetMS.normalize3();
			if (arLookAtModifier.m_useIndividualLimitAngles)
			{
				if (arBone.m_drawDebugInfo)
					DrawDebugBoneLimitsCone(arBone, arCharacterWorldFromModelC, arBoneMS);
				GetBoneTargetRotation(arBone, arBoneMS, arBoneTargetAngles, vecToTargetMS, targetRotMS);
			}
			else
			{
				hkVector4f cross;
				CrossOf(boneFwdMS, vecToTargetMS, cross);
				cross.normalize3();
				if (arBone.m_drawDebugInfo)
					DrawDebugBoneLimitCone(arCharacterWorldFromModelC, arBoneMS, boneFwdMS, cross, arBone.m_limitAngleDegrees * 0.017453292f);
				if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
				{
					hkQuaternionf q;
					float angle = hkMath::acos(boneFwdMS.dot3(vecToTargetMS).getReal());
					angle = hkMath::clamp(angle, 0.0f, arBoneTargetAngles.ForwardPlane);
					q.setAxisAngle(cross, angle);
					hkVector4f targetFwdMS; // Q14: rotated into its own local, then copied, so the target direction stays in a register
					targetFwdMS.setRotatedDir(q, boneFwdMS);
					targetFwdMS.normalize3();
					boneTargetFwdMS = targetFwdMS;
				}
			}
		}
	}

	float adjustedGain;
	if (wantLookAt)
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedGain = arBone.m_onGain;
		else
			adjustedGain = arLookAtModifier.m_onGain;
	}
	else
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedGain = arBone.m_offGain;
		else
			adjustedGain = arLookAtModifier.m_offGain;
	}
	adjustedGain = BSCustomUtils::CalcTimeDeltaAdjustedGain(adjustedGain, arLookAtModifier.m_timeStep);
	float adjustedLeadIn;
	if (wantLookAt)
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedLeadIn = arBone.m_onLeadIn;
		else
			adjustedLeadIn = arLookAtModifier.m_onLeadIn;
	}
	else
	{
		if (arLookAtModifier.m_useBoneGains)
			adjustedLeadIn = arBone.m_offLeadIn;
		else
			adjustedLeadIn = arLookAtModifier.m_offLeadIn;
	}
	adjustedLeadIn = BSCustomUtils::CalcTimeDeltaAdjustedGain(adjustedLeadIn, arLookAtModifier.m_timeStep);
	adjustedGain = arBone.m_currentGain + (adjustedGain - arBone.m_currentGain) * adjustedLeadIn;
	arBone.m_currentGain = adjustedGain;
	if (arLookAtModifier.m_snapToTarget)
		adjustedGain = 1.0f;

	hkBool haveRotationToApply = false; // Q14: whether a rotation was computed to apply (no such local in the debug info)
	if (arLookAtModifier.m_useIndividualLimitAngles)
	{
		BSCustomUtils::Slerp(arBone.m_currentRotMS, targetRotMS, adjustedGain, arBone.m_currentRotMS);
		hkVector4f currentFwdMS;
		currentFwdMS.setRotatedDir(arBone.m_currentRotMS, boneFwdMS);
		hkVector4f targetFwdMS;
		targetFwdMS.setRotatedDir(targetRotMS, boneFwdMS);
		float angle = hkMath::acos(currentFwdMS.dot3(targetFwdMS).getReal());
		arBoneAtTargetAngle = angle < 0.004363323f;
		if (arBone.m_drawDebugInfo)
			BSCustomUtils::DrawDebugVector(currentFwdMS, arBoneMS.m_translation, 10.0f, arBoneAtTargetAngle ? hkColor_YELLOW : hkColor_BLACK);
		haveRotationToApply = true; // Q14: flag set before the rotation is stored
		rotationToApply = arBone.m_currentRotMS;
	}
	else
	{
		hkVector4f currentFwdMS;
		currentFwdMS.setRotatedDir(arBoneMS.m_rotation, arBone.m_currentFwdAxisLS);
		currentFwdMS.normalize3();
		currentFwdMS.setInterpolate(currentFwdMS, boneTargetFwdMS, adjustedGain);
		currentFwdMS.normalize3();
		hkQuaternionf boneMSInv;
		boneMSInv.setInverse(arBoneMS.m_rotation);
		arBone.m_currentFwdAxisLS.setRotatedDir(boneMSInv, currentFwdMS);
		arBone.m_currentFwdAxisLS.normalize3();
		float angle = hkMath::acos(currentFwdMS.dot3(boneFwdMS).getReal());
		arBoneAtTargetAngle = angle < 0.004363323f;
		if (arBone.m_drawDebugInfo)
			DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_currentFwdAxisLS, arBoneAtTargetAngle ? 0xff49b84b : 0xffb84949);
		if (!arBoneAtTargetAngle)
		{
			hkVector4f cross;
			cross.setCross(boneFwdMS, currentFwdMS);
			cross.normalize3();
			if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
			{
				haveRotationToApply = true; // Q14: flag set before the rotation is built
				rotationToApply.setAxisAngle(cross, angle);
			}
		}
	}

	if (arBoneAtTargetAngle)
		arBone.m_currentGain = 0.0f;
	if (haveRotationToApply)
	{
		if (arLookAtModifier.m_additive)
			arBoneMS.m_rotation.setMul(rotationToApply, arBoneMS.m_rotation);
		hkQsTransformf& boneTransformMS = arPose.accessBoneModelSpace(arBone.m_index, hkaPose::PROPAGATE);
		boneTransformMS.m_rotation.setMul(rotationToApply, boneTransformMS.m_rotation);
	}
}
}   // namespace ns_BSLookAtModifierUtils_ApplyLookToBone

// @f4 0x14200b910  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:112
namespace ns_GetBoneLimitsFwd {
class hkaPose;
extern const hkQsTransformf &hkaPose_calculateBoneModelSpace(const hkaPose *, int);
class hkaPose {
  char skeletonAndLocalPose[24];
  hkQsTransformf *modelPose;
  int modelSize, modelCapacity;
  unsigned *boneFlags;

public:
  const hkQsTransformf &getBoneModelSpace(int bone) const {
    if (!(boneFlags[bone] & 2))
      return modelPose[bone];
    return hkaPose_calculateBoneModelSpace(this, bone);
  }
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axes[54];
  float limitUp, limitDown;
  char trackingData[448];
  float angleOffset;
};
class BSLookAtModifier {
public:
  char modifierState[89];
  bool adjustLimits;
};
extern void BSLookAtModifierBoneData_GetUpAxisMS(const BSLookAtModifierBoneData *,
                          const hkQsTransformf &, hkVector4f &);
extern const BSLookAtModifierBoneData &
GetBoneParent(const BSLookAtModifier &, const BSLookAtModifierBoneData &);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetFwd(const BSLookAtModifierBoneData &,
                          const hkQsTransformf &,
                          const BSLookAtModifierBoneData &,
                          const hkQsTransformf &, float &);

void GetBoneLimitsFwd(const BSLookAtModifier &arModifierC, const hkaPose &arPoseC,
                   int aiBoneCountC, const BSLookAtModifierBoneData &arBoneC,
                   float &upper, float &aFwdPlaneLimitNeg) {
  hkVector4f boneUpAxisMS;
  BSLookAtModifierBoneData_GetUpAxisMS(&arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex), boneUpAxisMS);
  float upAngle = arBoneC.limitUp * 0.01745329252f;
  float downAngle = arBoneC.limitDown * 0.01745329252f;
  bool inverted = boneUpAxisMS(2) < 0;
  upper = inverted ? downAngle : upAngle;
  aFwdPlaneLimitNeg = inverted ? upAngle : downAngle;
  if (arModifierC.adjustLimits) {
    if (arBoneC.angleOffset > 0)
      upper = hkMath::max2(upper - hkMath::fabs(arBoneC.angleOffset), 0.0f);
    else if (arBoneC.angleOffset < 0)
      aFwdPlaneLimitNeg = hkMath::max2(aFwdPlaneLimitNeg - hkMath::fabs(arBoneC.angleOffset), 0.0f);
    float offset = 0;
    const BSLookAtModifierBoneData &parent = GetBoneParent(arModifierC, arBoneC);
    if (parent.boneIndex >= 0 && parent.boneIndex < aiBoneCountC) {
      BSLookAtModifierUtils_GetBoneAngleOffsetFwd(arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex), parent,
                    arPoseC.getBoneModelSpace(parent.boneIndex), offset);
      if (offset > 0)
        upper = hkMath::max2(upper - hkMath::fabs(offset), 0.0f);
      else if (offset < 0)
        aFwdPlaneLimitNeg = hkMath::max2(aFwdPlaneLimitNeg - hkMath::fabs(offset), 0.0f);
    }
  }
}
}   // namespace ns_GetBoneLimitsFwd

// @f4 0x14200bb90  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:154
namespace ns_GetBoneLimitsVert {
class hkaPose {
public:
  char localPose[0x18];
  hkQsTransformf *modelPose;
  char count[8];
  unsigned *flags;
  const hkQsTransformf &getBoneModelSpace(int index) const;
};
struct BSLookAtModifierBoneData {
  short boneIndex;
  char axisData[0x3e];
  float limitUp, limitDown;
  char boneData[0x200 - 0x48];
  float angleHorz, angleVert;
};
class BSLookAtModifier {
public:
  char modifierData[0x59];
  bool useBoneGains;
};
extern class hkQsTransformf const &hkaPose_calculateBoneModelSpace(hkaPose const *self,
                                                 int theBoneIdx);
extern void BSLookAtModifierBoneData_GetUpAxisMS(BSLookAtModifierBoneData const *self,
                          class hkQsTransformf const &arBoneMS,
                          class hkVector4f &arOut);
extern struct BSLookAtModifierBoneData const &
GetBoneParent(class BSLookAtModifier const &arModifierC,
              struct BSLookAtModifierBoneData const &arBoneC);
extern void BSLookAtModifierUtils_GetBoneAngleOffsetVert(struct BSLookAtModifierBoneData const &arBoneC,
                          class hkQsTransformf const &arBoneMSC,
                          struct BSLookAtModifierBoneData const &arParentBoneC,
                          class hkQsTransformf const &arParentBoneMSC,
                          float &arAngleOffsetVert);

inline const hkQsTransformf &hkaPose::getBoneModelSpace(int i) const {
  if (!(flags[i] & 2))
    return modelPose[i];
  return hkaPose_calculateBoneModelSpace(this, i);
}
inline float reduceAngle(float limit, float offset) {
  __m128i bits = _mm_castps_si128(_mm_load_ss(&offset));
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
  float zero = 0;
  float difference = limit - _mm_cvtss_f32(magnitude);
  return _mm_cvtss_f32(
      _mm_max_ss(_mm_load_ss(&difference), _mm_load_ss(&zero)));
}
// src: PC_PDB_2019 0x14200bb90
void GetBoneLimitsVert(const BSLookAtModifier &arModifierC,
                       const hkaPose &arPoseC, int aiBoneCountC,
                       const BSLookAtModifierBoneData &arBoneC,
                       float &aVertPlaneLimitPos, float &aVertPlaneLimitNeg) {
  hkVector4f boneUpAxisMS;
  BSLookAtModifierBoneData_GetUpAxisMS(&arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex), boneUpAxisMS);
  float hi = arBoneC.limitUp * 0.017453292f,
        lo = arBoneC.limitDown * 0.017453292f;
  bool inverted = boneUpAxisMS.m_quad.m128_f32[2] < 0;
  aVertPlaneLimitPos = inverted ? lo : hi;
  aVertPlaneLimitNeg = inverted ? hi : lo;
  if (arModifierC.useBoneGains) {
    if (arBoneC.angleVert > 0)
      aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, arBoneC.angleVert);
    else if (arBoneC.angleHorz < 0)
      aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, arBoneC.angleVert);
    float angleOffsetVert = 0;
    const BSLookAtModifierBoneData &parent =
        GetBoneParent(arModifierC, arBoneC);
    if (parent.boneIndex >= 0 && parent.boneIndex < aiBoneCountC) {
      BSLookAtModifierUtils_GetBoneAngleOffsetVert(arBoneC, arPoseC.getBoneModelSpace(arBoneC.boneIndex),
                    parent, arPoseC.getBoneModelSpace(parent.boneIndex),
                    angleOffsetVert);
      if (angleOffsetVert > 0)
        aVertPlaneLimitPos = reduceAngle(aVertPlaneLimitPos, angleOffsetVert);
      else if (angleOffsetVert < 0)
        aVertPlaneLimitNeg = reduceAngle(aVertPlaneLimitNeg, angleOffsetVert);
    }
  }
}
}   // namespace ns_GetBoneLimitsVert

// @f4 0x14200c1e0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:275
namespace ns_GetTargetInLimits {
class hkbNodeInfo;

// hkbBindable members are not known; neutral scalars keep hkbNode's fields at their real offsets.
class hkbBindable : public hkReferencedObject
{
public:
	uint64_t uiUnknown10;   // meaning unknown
	uint64_t uiUnknown18;   // meaning unknown
	uint64_t uiUnknown20;   // meaning unknown
	uint64_t uiUnknown28;   // meaning unknown
};

class hkbNode : public hkbBindable
{
public:
	hkUlong m_userData;          // +0x30
	hkStringPtr m_name;          // +0x38
	hkUint16 m_id;               // +0x40
	hkInt8 m_cloneState;         // +0x42 (hkEnum<CloneState, signed char>)
	hkUint8 m_type;              // +0x43 (hkEnum<hkbNodeType, unsigned char>)
	hkbNodeInfo* m_nodeInfo;     // +0x48
};

class hkbModifier : public hkbNode
{
public:
	hkBool m_enable;        // +0x50
};

// Member names and offsets from the class reflection data in the game.
struct BSLookAtModifierBoneData
{
	hkInt16 m_index;                         // +0x000
	hkVector4f m_fwdAxisLS;                  // +0x010
	hkVector4f m_upAxisLS;                   // +0x020
	hkBool m_specifyAxesByColor;             // +0x030
	hkInt8 m_forwardAxisColor;               // +0x031 (enum stored as int8)
	hkInt8 m_upAxisColor;                    // +0x032 (enum stored as int8)
	float m_limitAngleDegrees;               // +0x034
	float m_limitAngleDegreesLeft;           // +0x038
	float m_limitAngleDegreesRight;          // +0x03C
	float m_limitAngleDegreesUp;             // +0x040
	float m_limitAngleDegreesDown;           // +0x044
	float m_onGain;                          // +0x048
	float m_offGain;                         // +0x04C
	float m_onLeadIn;                        // +0x050
	float m_offLeadIn;                       // +0x054
	hkBool m_rotateAboutAxes;                // +0x058
	hkBool m_enabled;                        // +0x059
	hkBool m_drawDebugInfo;                  // +0x05A
	hkVector4f m_axisFwdLS;                  // +0x060
	hkVector4f m_axisUpLS;                   // +0x070
	hkVector4f m_axisSideLS;                 // +0x080
	hkVector4f m_currentFwdAxisLS;           // +0x090
	hkQuaternionf m_currentRotMS;            // +0x0A0
	float m_currentGain;                     // +0x0B0
	hkQsTransformf m_defaultRefTransformMS;  // +0x0C0
	hkQsTransformf m_defaultRefTransformLS;  // +0x0F0
	float m_defaultOffsetFwd;                // +0x120
	float m_defaultOffsetVert;               // +0x124
	hkQsTransformf m_customRefTransformMS;   // +0x130
	hkQsTransformf m_customRefTransformLS;   // +0x160
	float m_customOffsetFwd;                 // +0x190
	float m_customOffsetVert;                // +0x194
	hkQsTransformf m_currentRefTransformMS;  // +0x1A0
	hkQsTransformf m_currentRefTransformLS;  // +0x1D0
	float m_currentOffsetFwd;                // +0x200
	float m_currentOffsetVert;               // +0x204
};

// Fields after m_limitAngleThresholdDegrees are left out: this function does not use them.
class BSLookAtModifier : public hkbModifier
{
public:
	hkBool m_additive;                                                   // +0x058
	hkBool m_clampAdditive;                                              // +0x059
	hkInt8 m_target;                                                     // +0x05A (hkEnum<TARGET, signed char>)
	hkBool m_HeadTrackingOn1;                                            // +0x05B
	hkBool m_HeadTrackingOn2;                                            // +0x05C
	hkInt8 m_characterType;                                              // +0x05D (hkEnum<CHARACTER_TYPE, signed char>)
	BSLookAtModifierBoneData m_rootBone;                                 // +0x060
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;    // +0x270
	hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones; // +0x280
	hkBool m_useIndividualLimitAngles;                                   // +0x290
	float m_limitAngleThresholdDegrees;                                  // +0x294
};

namespace BSLookAtModifierUtils
{
	struct TargetAngles
	{
		float ForwardPlane;
		float VerticalPlane;
	};

	struct LimitAngles
	{
		float Total;
		float FwdNeg;
		float FwdPos;
		float VertNeg;
		float VertPos;
	};
}

namespace
{
// src: PC_PDB_2019 0x14200c1e0
void GetTargetInLimits(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC, hkBool& arbTargetInLimits, hkBool& arbTargetOutsideLimitsAndThreshold)
{
	if (arModifierC.m_useIndividualLimitAngles)
	{
		float fForward = arTargetAnglesTotalC.ForwardPlane;
		float fVertical = arTargetAnglesTotalC.VerticalPlane;

		arbTargetInLimits = fForward > 0.0f ? fForward <= arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) <= arLimitAnglesTotalC.FwdNeg;
		arbTargetInLimits = arbTargetInLimits && (fVertical > 0.0f ? fVertical <= arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) <= arLimitAnglesTotalC.VertNeg);

		float fThreshold = arModifierC.m_limitAngleThresholdDegrees * 0.017453292f;

		arbTargetOutsideLimitsAndThreshold = fForward > 0.0f ? fForward > fThreshold + arLimitAnglesTotalC.FwdPos : hkMath::fabs(fForward) > fThreshold + arLimitAnglesTotalC.FwdNeg;
		arbTargetOutsideLimitsAndThreshold = arbTargetOutsideLimitsAndThreshold || (fVertical > 0.0f ? fVertical > fThreshold + arLimitAnglesTotalC.VertPos : hkMath::fabs(fVertical) > fThreshold + arLimitAnglesTotalC.VertNeg);
	}
	else
	{
		arbTargetInLimits = arTargetAnglesTotalC.ForwardPlane <= arLimitAnglesTotalC.Total;
		arbTargetOutsideLimitsAndThreshold = arTargetAnglesTotalC.ForwardPlane > arModifierC.m_limitAngleThresholdDegrees * 0.017453292f + arLimitAnglesTotalC.Total;
	}
}
}
}   // namespace ns_GetTargetInLimits

// @f4 0x14200c340  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:309
namespace ns_GetBoneTargetAngles {
class hkaPose;
struct BSLookAtModifierBoneData {
  char m_axes[0x34];
  float m_limitAngleDegrees;
  char m_gains[0x21];
  bool m_enabled;
  char m_transforms[0x1b6];
};
class BSLookAtModifier {
public:
  char m_modifierState[0x270];
  hkArray<BSLookAtModifierBoneData> m_bones;
  hkArray<BSLookAtModifierBoneData> m_eyeBones;
  bool m_useIndividualLimitAngles;
};
namespace BSLookAtModifierUtils {
struct TargetAngles {
  float ForwardPlane, VerticalPlane;
};
struct LimitAngles {
  float Total, FwdNeg, FwdPos, VertNeg, VertPos;
};
} // namespace BSLookAtModifierUtils
using namespace BSLookAtModifierUtils;
extern void GetBoneLimitsFwd(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);
extern void GetBoneLimitsVert(const BSLookAtModifier &, const hkaPose &, int,
                          const BSLookAtModifierBoneData &, float &, float &);

// src: PC_PDB_2019 0x14200c340
void GetBoneTargetAngles(const BSLookAtModifier &arModifierC,
                         const hkaPose &arPoseC, int aiBoneCountC,
                         TargetAngles arTargetAnglesTotalC,
                         const LimitAngles &arLimitAnglesTotalC,
                         TargetAngles *arTargetAnglesA, int aiBoneStartIndex) {
  for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i) {
    const BSLookAtModifierBoneData &bone = arModifierC.m_bones[i];
    if (!bone.m_enabled)
      continue;
    if (arModifierC.m_useIndividualLimitAngles) {
      float forward = arTargetAnglesTotalC.ForwardPlane;
      float vertical = arTargetAnglesTotalC.VerticalPlane;
      float limit = forward > 0.0f ? arLimitAnglesTotalC.FwdPos
                                   : arLimitAnglesTotalC.FwdNeg;
      if (limit != 0.0f) {
        float fwdPlaneLimitPos, fwdPlaneLimitNeg;
        GetBoneLimitsFwd(arModifierC, arPoseC, aiBoneCountC, bone,
                      fwdPlaneLimitPos, fwdPlaneLimitNeg);
        float scale =
            (forward > 0.0f ? fwdPlaneLimitPos : fwdPlaneLimitNeg) / limit;
        arTargetAnglesA[i].ForwardPlane =
            hkMath::clamp(forward * scale, -fwdPlaneLimitNeg, fwdPlaneLimitPos);
      }
      limit = vertical > 0.0f ? arLimitAnglesTotalC.VertPos
                              : arLimitAnglesTotalC.VertNeg;
      if (limit != 0.0f) {
        float vertPlaneLimitPos, vertPlaneLimitNeg;
        GetBoneLimitsVert(arModifierC, arPoseC, aiBoneCountC, bone,
                      vertPlaneLimitPos, vertPlaneLimitNeg);
        float scale =
            (vertical > 0.0f ? vertPlaneLimitPos : vertPlaneLimitNeg) / limit;
        arTargetAnglesA[i].VerticalPlane = hkMath::clamp(
            vertical * scale, -vertPlaneLimitNeg, vertPlaneLimitPos);
      }
    } else if (arLimitAnglesTotalC.Total != 0.0f) {
      float limit = bone.m_limitAngleDegrees * 0.01745329252f;
      arTargetAnglesA[i].ForwardPlane =
          hkMath::clamp((limit / arLimitAnglesTotalC.Total) *
                            arTargetAnglesTotalC.ForwardPlane,
                        0.0f, limit);
    }
  }
}
}   // namespace ns_GetBoneTargetAngles

// @f4 0x14200c710  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:395
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_GetBoneTargetRotation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
struct BSLookAtModifierBoneData {
public:
  char m_axes[56];
  float m_limitLeft, m_limitRight, m_limitUp, m_limitDown;
  char otherLimits[16];
  hkBool m_rotateAboutAxes;
  void GetFwdAxisMS(const hkQsTransformf &, hkVector4f &) const;
  void GetUpAxisMS(const hkQsTransformf &, hkVector4f &) const;
  void GetSideAxisMS(const hkQsTransformf &, hkVector4f &) const;
};
extern float GetFwdPlaneAngleToTarget_hkVector4f(class hkVector4f const &arBoneFwdMSC,
                           class hkVector4f const &arBoneUpMSC,
                           class hkVector4f const &arBoneSideMSC,
                           class hkVector4f const &arVecToTargetMSC);
extern void ValidateBoneTargetRotationAngle(float aTargetAngle, float &arActualAngle);
extern float GetVerticalPlaneAngleToTarget_hkVector4f(class hkVector4f const &arBoneUpMSC,
                           class hkVector4f const &arVecToTargetMSC);
namespace BSLookAtModifierUtils {
struct TargetAngles {
  float ForwardPlane, VerticalPlane;
};
} // namespace BSLookAtModifierUtils
namespace {
// src: PC_PDB_2019 0x14200c710
void GetBoneTargetRotation(
    const BSLookAtModifierBoneData &arBoneC, const hkQsTransformf &arBoneMSC,
    BSLookAtModifierUtils::TargetAngles &arBoneTargetAngles,
    const hkVector4f &arVecToTargetMSC, hkQuaternionf &arTargetRotMS) {
  hkVector4f boneFwdMS, boneUpMS, boneSideMS;
  arBoneC.GetFwdAxisMS(arBoneMSC, boneFwdMS);
  arBoneC.GetUpAxisMS(arBoneMSC, boneUpMS);
  arBoneC.GetSideAxisMS(arBoneMSC, boneSideMS);
  float angleFwdPlane =
      GetFwdPlaneAngleToTarget_hkVector4f(boneFwdMS, boneUpMS, boneSideMS, arVecToTargetMSC);
  ValidateBoneTargetRotationAngle(arBoneTargetAngles.ForwardPlane, angleFwdPlane);
  arBoneTargetAngles.ForwardPlane = angleFwdPlane;
  hkVector4f upMSC = arBoneC.m_rotateAboutAxes
                         ? boneUpMS
                         : hkVector4f(0, 0, boneUpMS(2) < 0 ? -1.0f : 1.0f);
  arTargetRotMS.setAxisAngle(upMSC, angleFwdPlane);
  boneFwdMS.setRotatedDir(arTargetRotMS, boneFwdMS);
  boneFwdMS.normalize<3>();
  boneSideMS.setRotatedDir(arTargetRotMS, boneSideMS);
  boneSideMS.normalize<3>();
  if (!arBoneC.m_rotateAboutAxes) {
    boneUpMS.setRotatedDir(arTargetRotMS, boneUpMS);
    boneUpMS.normalize<3>();
  }
  {
    float angleVertPlane = GetVerticalPlaneAngleToTarget_hkVector4f(boneUpMS, arVecToTargetMSC);
    ValidateBoneTargetRotationAngle(arBoneTargetAngles.VerticalPlane, angleVertPlane);
    arBoneTargetAngles.VerticalPlane = angleVertPlane;
  }
  hkQuaternionf q;
  q.setAxisAngle(boneSideMS, arBoneTargetAngles.VerticalPlane);
  arTargetRotMS.setMul(q, arTargetRotMS);
}

} // namespace
}   // namespace ns_GetBoneTargetRotation
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14200c9f0  Havok/behavior/custom/modifier/bslookat/BSLookAtModifierUtils.cpp:453
namespace ns_DrawDebugBoneLimitsCone {
class hkDebugDisplay
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, unsigned int color, int id, int tag);
};

struct BSLookAtModifierBoneData
{
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    signed char m_forwardAxisColor;
    signed char m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;

    void GetFwdAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetUpAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
    void GetSideAxisMS(const hkQsTransformf& arBoneTransMSC, hkVector4f& arAxisMS) const;
};

extern hkDebugDisplay* hkSingleton_hkDebugDisplay_s_instance;
extern int hkDebugDisplayProcess_m_tag;

namespace
{
// src: PC_PDB_2019 0x14200c9f0
void DrawDebugBoneLimitsCone(BSLookAtModifierBoneData const& arBoneDataC, hkQsTransformf const& arCharacterWorldFromModelC, hkQsTransformf const& arBoneTransMSC)
{
    hkVector4f bonePosWS;
    bonePosWS._setRotatedDir(arCharacterWorldFromModelC.m_rotation, arBoneTransMSC.m_translation);
    bonePosWS.add(arCharacterWorldFromModelC.m_translation);

    hkVector4f boneFwdAxisMS;
    hkVector4f boneUpAxisMS;
    hkVector4f boneSideAxisMS;
    arBoneDataC.GetFwdAxisMS(arBoneTransMSC, boneFwdAxisMS);
    arBoneDataC.GetUpAxisMS(arBoneTransMSC, boneUpAxisMS);
    arBoneDataC.GetSideAxisMS(arBoneTransMSC, boneSideAxisMS);

    hkVector4f boneFwdAxisWS;
    hkVector4f boneUpAxisWS;
    hkVector4f boneSideAxisWS;
    boneFwdAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneFwdAxisMS);
    boneUpAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneUpAxisMS);
    boneSideAxisWS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, boneSideAxisMS);

    const bool flip = boneUpAxisMS(2) < 0.0f;
    hkQuaternionf q;

    hkVector4f limitAxisLeftMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesLeft : arBoneDataC.m_limitAngleDegreesLeft) * 0.017453292f);
    limitAxisLeftMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisLeftMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisLeftMS);
    hkVector4f limitAxisEndPosLeftWS;
    limitAxisEndPosLeftWS.setAddMul(bonePosWS, limitAxisLeftMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisRightMS;
    q.setAxisAngle(boneUpAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesRight : -arBoneDataC.m_limitAngleDegreesRight) * 0.017453292f);
    limitAxisRightMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisRightMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisRightMS);
    hkVector4f limitAxisEndPosRightWS;
    limitAxisEndPosRightWS.setAddMul(bonePosWS, limitAxisRightMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisUpMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? -arBoneDataC.m_limitAngleDegreesUp : arBoneDataC.m_limitAngleDegreesUp) * 0.017453292f);
    limitAxisUpMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisUpMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisUpMS);
    hkVector4f limitAxisEndPosUpWS;
    limitAxisEndPosUpWS.setAddMul(bonePosWS, limitAxisUpMS, hkSimdFloat32(50.0f));

    hkVector4f limitAxisDownMS;
    q.setAxisAngle(boneSideAxisWS, (flip ? arBoneDataC.m_limitAngleDegreesDown : -arBoneDataC.m_limitAngleDegreesDown) * 0.017453292f);
    limitAxisDownMS.setRotatedDir(q, boneFwdAxisWS);
    limitAxisDownMS.setRotatedDir(arCharacterWorldFromModelC.m_rotation, limitAxisDownMS);
    hkVector4f limitAxisEndPosDownWS;
    limitAxisEndPosDownWS.setAddMul(bonePosWS, limitAxisDownMS, hkSimdFloat32(50.0f));

    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(bonePosWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPosLeftWS, limitAxisEndPosUpWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPosUpWS, limitAxisEndPosRightWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPosRightWS, limitAxisEndPosDownWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
    hkSingleton_hkDebugDisplay_s_instance->displayLine(limitAxisEndPosDownWS, limitAxisEndPosLeftWS, 0xff7f7f7f, 0, hkDebugDisplayProcess_m_tag);
}
}
}   // namespace ns_DrawDebugBoneLimitsCone
