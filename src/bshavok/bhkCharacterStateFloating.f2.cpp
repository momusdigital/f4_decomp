// Functions of bshavok/bhkCharacterStateFloating in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateFloating
#include "f4_common.h"
#include <float.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkStepInfo.h"
#include "types/bhkNPCollisionObject.h"
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}

// @f4 0x141e14af0  bshavok/bhkCharacterStateFloating.cpp:30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateFloating

#define HK_DISABLE_MATH_CONSTRUCTORS
class hknpCharacterMovementUtil {
public:
  struct hknpMovementUtilInput {
    enum DesiredVelocitySpace { SURFACE_SPACE, WORLD_SPACE };
    hknpMovementUtilInput() : m_desiredVelocitySpace(SURFACE_SPACE) {}
    hkVector4f m_forward, m_up, m_surfaceNormal, m_currentVelocity, m_desiredVelocity,
        m_surfaceVelocity;
    float m_gain, m_maxVelocityDelta;
    hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
  };
  static void calculateMovement(const hknpMovementUtilInput &input, hkVector4f &velocityOut);
};

class bhkCharacterController;
class hknpCharacterState : public hkReferencedObject {
public:
  enum hknpCharacterStateType {
    HK_CHARACTER_ON_GROUND,
    HK_CHARACTER_JUMPING,
    HK_CHARACTER_IN_AIR,
    HK_CHARACTER_CLIMBING,
    HK_CHARACTER_FLYING,
    HK_CHARACTER_USER_STATE_0,
    HK_CHARACTER_USER_STATE_1,
    HK_CHARACTER_USER_STATE_2,
    HK_CHARACTER_USER_STATE_3,
    HK_CHARACTER_USER_STATE_4,
    HK_CHARACTER_USER_STATE_5,
    HK_CHARACTER_MAX_STATE_ID
  };
  virtual hknpCharacterStateType getType() const;
  virtual void update();
  virtual void change();
  virtual void enterState();
  virtual void leaveState();
};
class bhkCharacterState : public hknpCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
class hknpCharacterContext {
public:
  char stateData[0x60];
};
struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
};


class bhkCharacterController : public bhkNPCollisionObject {
public:
  virtual float GetKeepDistanceImpl() const;
  virtual void InitPhysicsSystemImpl();
  virtual void GetPositionImpl(hkVector4f &arPos, bool abApplyCenterOffset) const;
  virtual void SetPositionImpl();
  virtual void GetPredictedPositionImpl();
  virtual void ClearPreviousStepCachedDataImpl();
  virtual void GetTransformImpl();
  virtual void SetTransformImpl();
  virtual void GetLinearVelocityImpl();
  virtual void SetLinearVelocityImpl(const hkVector4f &);
  bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }
  void UpdateState();

  char eventSources[0x108];
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter, PushDelta,
      FakeSupportStart, hkUp, hkSupportNorm;
  char bounds[0x80];
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  hknpCharacterState::hknpCharacterStateType eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics, fCenter, fWaterHeight,
      fJumpHeight, fFallStartHeight;
  float fFallTime, fGravity, fPitchAngle, fRollAngle, fPitchMult, fScale, fSwimFloatHeight;
  void GetPosition(NiPoint3 &) const;
  void GetLinearVelocity(NiPoint3 &) const;
  void ApplyVelocityMod();
};

class bhkCharacterStateFloating : public bhkCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
extern hkVector4f bhkCharacterController_UpVecSC;
extern float fHk2BSScaleSC_bhkCharacterStateFloating, fBS2HkScaleSC_bhkCharacterStateFloating;

// src: PC_PDB_2019 0x141e14af0
void bhkCharacterStateFloating::Update(bhkCharacterController &arInput) {
  if (!arInput.TestFlag(15) || !arInput.TestFlag(8)) {
    hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
    muInput.m_gain = 1.0f;
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = bhkCharacterController_UpVecSC;
    muInput.m_surfaceNormal = arInput.TestFlag(8) ? arInput.hkSupportNorm : bhkCharacterController_UpVecSC;
    muInput.m_currentVelocity = arInput.OutVelocity;
    muInput.m_desiredVelocity.set(arInput.Direction.getComponent(1).getReal(),
                                  arInput.Direction.getComponent(0).getReal(),
                                  arInput.Direction.getComponent(2).getReal(), 0.0f);
    muInput.m_maxVelocityDelta = 100000.0f;
    muInput.m_surfaceVelocity = arInput.SurfaceInfo.surfaceVelocity;
    hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
    arInput.ApplyVelocityMod();
    if (arInput.eWantState != hknpCharacterState::HK_CHARACTER_MAX_STATE_ID)
      arInput.UpdateState();
    float waterHeight = fHk2BSScaleSC_bhkCharacterStateFloating * arInput.fWaterHeight;
    if (waterHeight > -FLT_MAX) {
      float heightDelta;
      {
        NiPoint3 controllerPosition;
        arInput.GetPosition(controllerPosition);
        heightDelta = waterHeight + arInput.fSwimFloatHeight - controllerPosition.z;
      }
      if (heightDelta > 0.0f) {
        NiPoint3 actorLinearVelocity;
        arInput.GetLinearVelocity(actorLinearVelocity);
        float rise = (actorLinearVelocity.z < 0.0f ? 0.0f : actorLinearVelocity.z) + heightDelta;
        hkVector4f velocity;
        velocity(0) = actorLinearVelocity.x * fBS2HkScaleSC_bhkCharacterStateFloating;
        velocity(1) = actorLinearVelocity.y * fBS2HkScaleSC_bhkCharacterStateFloating;
        velocity(2) = rise * fBS2HkScaleSC_bhkCharacterStateFloating;
        velocity(3) = 0.0f;
        arInput.SetLinearVelocityImpl(velocity);
      }
    }
  } else {
    arInput.iFlags |= 1u << 7;
    arInput.eWantState = hknpCharacterState::HK_CHARACTER_ON_GROUND;
    arInput.fFallTime = 0.0f;
    arInput.UpdateState();
  }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
