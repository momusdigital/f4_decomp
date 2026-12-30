// Functions of bshavok/bhkCharacterStateSwimming in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateSwimming
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C" {
extern __declspec(align(16)) const int HK_MASKTOCMP_F[64];
}

// @f4 0x141e161a0  bshavok/bhkCharacterStateSwimming.cpp:34
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateSwimming

#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkWorld {
public:
  const hkVector4f &GetGravity() const;
};

class hknpCharacterMovementUtil {
public:
  struct hknpMovementUtilInput {
    enum DesiredVelocitySpace { SURFACE_SPACE, WORLD_SPACE };
    hknpMovementUtilInput() : m_desiredVelocitySpace(SURFACE_SPACE) {}
    hkVector4f m_forward, m_up, m_surfaceNormal, m_currentVelocity,
        m_desiredVelocity, m_surfaceVelocity;
    float m_gain, m_maxVelocityDelta;
    hkEnum<DesiredVelocitySpace, unsigned char> m_desiredVelocitySpace;
  };
  static void calculateMovement(const hknpMovementUtilInput &input,
                                hkVector4f &velocityOut);
};

class bhkCharacterController;
class hknpCharacterContext;
struct hknpCharacterInput;
struct hknpCharacterOutput;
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
  virtual void update(hknpCharacterContext &, const hknpCharacterInput &,
                      hknpCharacterOutput &) const;
  virtual void change(hknpCharacterContext &, const hknpCharacterInput &,
                      hknpCharacterOutput &) const;
  virtual void leaveState(hknpCharacterContext &, hknpCharacterStateType,
                          const hknpCharacterInput &, hknpCharacterOutput &);
  virtual void enterState(hknpCharacterContext &, hknpCharacterStateType,
                          const hknpCharacterInput &, hknpCharacterOutput &);
};
class bhkCharacterState : public hknpCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
class hknpCharacterContext {
public:
  unsigned char stateData[0x60];
};
struct hknpCharacterSurfaceInfo {
  bool isSurfaceDynamic;
  unsigned char supportedState;
  float surfaceDistanceExcess;
  hkVector4f surfaceNormal;
  hkVector4f surfaceVelocity;
};
struct hkStepInfo {
  float startTime, endTime, deltaTime, invDeltaTime;
};

class bhkCharacterController {
  struct VirtualMethods {
    void *beforeGetPosition[0x33];
    void (*GetPositionImpl)(const bhkCharacterController *, hkVector4f &, bool);
    void *beforeGetWorld[12];
    bhkWorld *(*GetWorldImpl)(const bhkCharacterController *);
  };
  const VirtualMethods *methods;
  unsigned char collisionObject[0x28];

public:
  void GetPosition(hkVector4f &arPos, bool abApplyCenterOffset) const {
    methods->GetPositionImpl(this, arPos, abApplyCenterOffset);
  }
  bhkWorld *GetWorld() const { return methods->GetWorldImpl(this); }
  bool TestFlag(unsigned int aiBit) const { return (iFlags >> aiBit) & 1; }
  void UpdateState();
  void ApplyVelocityMod();

  char eventSources[0x108];
  hkVector4f ForwardVec;
  hkStepInfo StepInfo;
  hkVector4f OutVelocity, InitialVelocity, VelocityMod, Direction, RotCenter,
      PushDelta, FakeSupportStart, hkUp, hkSupportNorm;
  char bounds[0x80];
  hknpCharacterSurfaceInfo SurfaceInfo;
  hknpCharacterContext Context;
  unsigned iFlags;
  hknpCharacterState::hknpCharacterStateType eWantState;
  float fVelocityTime, fRotMod, fRotModTime, fCalculatePitchTimer, fAcrobatics,
      fCenter, fWaterHeight, fJumpHeight, fFallStartHeight;
  float fFallTime, fGravity, fPitchAngle, fRollAngle, fPitchMult, fScale,
      fSwimFloatHeight, fActorHeight;
};

class bhkCharacterStateSwimming : public bhkCharacterState {
public:
  virtual void Update(bhkCharacterController &arInput);
};
extern hkVector4f bhkCharacterController_UpVecSC;
extern float fBS2HkScaleSC_bhkCharacterStateSwimming;

// src: PC_PDB_2019 0x141e161a0
void bhkCharacterStateSwimming::Update(bhkCharacterController &arInput) {
  hknpCharacterMovementUtil::hknpMovementUtilInput muInput;
  muInput.m_gain = 1.0f;
  muInput.m_forward = arInput.ForwardVec;
  muInput.m_up = bhkCharacterController_UpVecSC;
  muInput.m_currentVelocity = arInput.OutVelocity;
  muInput.m_desiredVelocity.set(arInput.Direction.getComponent(1).getReal(),
                                arInput.Direction.getComponent(0).getReal(),
                                arInput.Direction.getComponent(2).getReal(),
                                0.0f);
  muInput.m_maxVelocityDelta = 100.0f;
  muInput.m_surfaceVelocity = arInput.SurfaceInfo.surfaceVelocity;
  if (arInput.TestFlag(8))
    muInput.m_surfaceNormal = arInput.hkSupportNorm;
  else
    muInput.m_surfaceNormal = bhkCharacterController_UpVecSC;
  hknpCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
  hkVector4f hkpos;
  arInput.GetPosition(hkpos, false);
  float height = hkpos.getComponent(2).getReal() - arInput.RotCenter(2);
  if (arInput.fSwimFloatHeight >= 0.5f)
    height += arInput.fActorHeight * 0.5f * arInput.fSwimFloatHeight;
  hkVector4f gravity = arInput.GetWorld()->GetGravity();

  if (arInput.fSwimFloatHeight < 0.5f) {
    if (height > arInput.fWaterHeight - 5.0f)
      arInput.iFlags |= 1u << 10;
    if (arInput.eWantState == hknpCharacterState::HK_CHARACTER_JUMPING &&
        arInput.TestFlag(10)) {
      arInput.UpdateState();
    } else if (height < arInput.fWaterHeight - fBS2HkScaleSC_bhkCharacterStateSwimming * 10.0f) {
      gravity.mul(hkSimdFloat32::fromFloat(arInput.fGravity));
      hkVector4f step;
      step.setAll(-arInput.StepInfo.deltaTime);
      gravity.mul(step);
      arInput.OutVelocity.add(gravity);
    }
  } else if (!arInput.TestFlag(23)) {
    arInput.iFlags |= 1u << 10;
    if (arInput.eWantState == hknpCharacterState::HK_CHARACTER_JUMPING) {
      arInput.UpdateState();
    } else {
      if (arInput.OutVelocity.getComponent(2).getReal() > 0.0f)
        arInput.OutVelocity(2) = 0.0f;
      hkVector4f factor;
      factor.setAll(arInput.fGravity);
      gravity.mul(factor);
      hkVector4f step;
      step.setAll(arInput.StepInfo.deltaTime);
      gravity.mul(step);
      arInput.OutVelocity.add(gravity);
    }
  } else if (arInput.TestFlag(31) &&
             arInput.OutVelocity.getComponent(2).getReal() < 0.0f) {
    arInput.OutVelocity(2) = 0.0f;
  } else if (arInput.fGravity != 1.0f && !(arInput.iFlags & 0x300)) {
    hkVector4f factor;
    factor.setAll(arInput.fGravity);
    gravity.mul(factor);
    hkVector4f step;
    step.setAll(arInput.StepInfo.deltaTime);
    gravity.mul(step);
    arInput.OutVelocity.add(gravity);
  } else if (arInput.eWantState == hknpCharacterState::HK_CHARACTER_JUMPING &&
             height - arInput.fWaterHeight >= 0.1f) {
    arInput.iFlags |= 1u << 10;
    arInput.UpdateState();
  }
  arInput.ApplyVelocityMod();
  if (arInput.eWantState == hknpCharacterState::HK_CHARACTER_ON_GROUND ||
      arInput.eWantState == hknpCharacterState::HK_CHARACTER_IN_AIR)
    arInput.UpdateState();
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
