// Functions of game/ai/AIProcess_MiddleHigh in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh[16*4]; }

// @f4 0x140e8da20  bshavok/bhkCharacterController.inl:139
#pragma push_macro("HK_MASKTOCMP_F")


#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_AIProcess_MiddleHigh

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
	virtual void GetPredictedPositionImpl();
	virtual void ClearPreviousStepCachedDataImpl();
	virtual void GetTransformImpl();
	virtual void SetTransformImpl();
	virtual void GetLinearVelocity(hkVector4f& arLinVel) const;
	void GetLinearVelocity(NiPoint3& arLinVel) const;
};


// bhkCharacterController_GetLinearVelocity: 158 bytes.
// Real name (PC_PDB_2019): bhkCharacterController::GetLinearVelocity
// Declaration: void bhkCharacterController::GetLinearVelocity(NiPoint3& arLinVel) const
// Decorated: ?GetLinearVelocity@bhkCharacterController@@QEBAXAEAVNiPoint3@@@Z
// Locals: hkp
// Original source file: Game/AI/AIProcess_MiddleHigh.cpp
// Tag it: // src: PC_PDB_2019 0x140e8da20
void bhkCharacterController::GetLinearVelocity(NiPoint3& arLinVel) const
{
	hkVector4f hkp;
	GetLinearVelocity(hkp);
	hkFloat32 vx = (hkFloat32)hkp.getComponent(0);
	arLinVel.x = vx * 69.99125f;
	hkFloat32 vy = (hkFloat32)hkp.getComponent(1);
	arLinVel.y = vy * 69.99125f;
	hkFloat32 vz = (hkFloat32)hkp.getComponent(2);
	arLinVel.z = vz * 69.99125f;
}
#pragma pop_macro("HK_MASKTOCMP_F")
