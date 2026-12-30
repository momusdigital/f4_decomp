// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager[16*4]; }

// @f4 0x14081a1c0  bshavok/bhkCharacterController.inl:147
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSSynchronizedAnimationManager


// Havok measures in metres, the engine in units of 1/69.99125 m. The unit keeps this factor as a writable float
// (fHk2BSScaleSC_BGSSynchronizedAnimationManager, next to gravity and the frame time) that each call reads once for all three components; written as a
// constant it compiles to that same single load.
// Q14: the factor is applied through a small inlined helper: the vector then stays in one register for the three
// components and the factor's load follows the vector's load, as in the original.
static inline float HavokToGameUnits(float f)
{
    return f * 69.99125f;
}

class bhkCharacterController
{
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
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
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const = 0;   // slot 51: pure here, the two controller classes override it

    void GetPosition(NiPoint3& arPos) const;
};

// src: PC_PDB_2019 0x14081a1c0
void bhkCharacterController::GetPosition(NiPoint3& arPos) const
{
    hkVector4f hkp;
    GetPositionImpl(hkp, true);
    arPos.x = HavokToGameUnits(hkp.getComponent(0).getReal());
    arPos.y = HavokToGameUnits(hkp.getComponent(1).getReal());
    arPos.z = HavokToGameUnits(hkp.getComponent(2).getReal());
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
