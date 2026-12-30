// Functions of game/ai/animation/FootIKUtils in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_FootIKUtils
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
extern "C" {
extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_FootIKUtils[16 * 4];     // this unit's float comparison mask table
}

// @f4 0x140fa1df0  bshavok/bhkCharacterController.inl:151
#pragma push_macro("HK_MASKTOCMP_F")


#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_FootIKUtils

class bhkCharacterController
{
public:
	virtual void unk00();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void unk03();
	virtual void unk04();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void SetSceneGraphObject();
	virtual void UpdateWorldData();
	virtual void Initialize();
	virtual void Convert();
	virtual void LockMotionImpl();
	virtual void CreateInstance();
	virtual void AddToWorld();
	virtual void RemoveFromWorld();
	virtual void SetCollisionFilterInfo();
	virtual void GetKeepDistanceImpl();
	virtual void InitPhysicsSystemImpl();
	virtual void GetPositionImpl();
	virtual void SetPositionImpl();
	virtual void GetPredictedPositionImpl(hkVector4f& arPos, bool bWantActualVelocity) const;   // +0x1a8 (slot 53)
	virtual void ClearPreviousStepCachedDataImpl();
	virtual void GetTransformImpl();
	virtual void SetTransformImpl();
	virtual void GetLinearVelocityImpl();
	virtual void GetLinearVelocity(hkVector4f& arLinVel) const;   // +0x1c8 (slot 57)

	void GetPredictedPosition(NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x140fa1df0
void bhkCharacterController::GetPredictedPosition(NiPoint3& arPos) const
{
	hkVector4f hkp;
	GetPredictedPositionImpl(hkp, true);
	// 69.99125f is the Havok-to-game unit scale the executable keeps as the const float fHk2BSScaleSC (fHk2BSScaleSC_FootIKUtils)
	hkFloat32 vx = (hkFloat32)hkp.getComponent(0);
	arPos.x = vx * 69.99125f;
	hkFloat32 vy = (hkFloat32)hkp.getComponent(1);
	arPos.y = vy * 69.99125f;
	hkFloat32 vz = (hkFloat32)hkp.getComponent(2);
	arPos.z = vz * 69.99125f;
}
#pragma pop_macro("HK_MASKTOCMP_F")
