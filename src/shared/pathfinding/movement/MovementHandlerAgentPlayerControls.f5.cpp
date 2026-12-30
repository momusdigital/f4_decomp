// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSReadWriteLock.h"
#include "IMovementState.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "shared/MovementMessage.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/IMovementHandlerAgent.h"
#include "BSFixedString.h"
#include "shared/IMovementControllerRegisterInterface.h"
#include "types/IMovementQueryDesiredDeltas.h"
#include "types/MovementAgent.h"
#include "types/MovementHandlerAgent.h"
#include "types/IMovementSetPlayerControls.h"

// @f4 0x140283b00  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:272
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_MovementHandlerAgentPlayerControls_UpdateSmallDelta {
#define NIPOINT3A_SPECIAL_MEMBERS

// Packed vector fields and locals require sixteen-byte alignment.
typedef __declspec(align(16)) NiPoint3A AlignedPoint;

namespace Movement {
struct MaxSpeeds {
  float Speeds[28];
  MaxSpeeds() {
    for (int i = 0; i < 28; ++i)
      Speeds[i] = 0.0f;
  }
};
}

struct MovementData {
  AlignedPoint MovementRotation;
  AlignedPoint RotationSpeed;
  float fMovementSpeed;
  MovementData(const MovementData &data) {
    MovementRotation = data.MovementRotation;
    RotationSpeed = data.RotationSpeed;
    fMovementSpeed = data.fMovementSpeed;
  }
  MovementData() : MovementRotation(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO), fMovementSpeed(0.0f) {}
};
struct PlayerControlsMovementData : MovementData {
  AlignedPoint TargetAngle_WS;
  PlayerControlsMovementData(const PlayerControlsMovementData &data) : MovementData(data) {
    TargetAngle_WS = data.TargetAngle_WS;
  }
  PlayerControlsMovementData() : TargetAngle_WS(NiPoint3::ZERO) {}
};
class MovementVector {
public:
  AlignedPoint EulerAngles;
  float fSpeed;
  MovementVector() : EulerAngles(NiPoint3::ZERO), fSpeed(0.0f) {}
  MovementVector(float afZAngle, float afSpeed) : fSpeed(afSpeed) {
    EulerAngles.x = 0.0f;
    EulerAngles.y = 0.0f;
    EulerAngles.z = afZAngle;
  }
};

struct MovementHandlerUpdateDataSmallDelta {
  char state[0xc4];
  float fTimeDelta;
};
struct MovementHandlerAgentUpdateDataSmallDelta {
  const MovementHandlerUpdateDataSmallDelta *pContext;
  MovementData *pOutput;
};

class MovementMessageFreezeDirection : public MovementMessage {
public:
  MovementMessageFreezeDirection(unsigned int aeDirection, float afAngle);
  virtual ~MovementMessageFreezeDirection();
  unsigned int eFreeze;
  float fDirection;
};

// The controller supplies these interfaces. Slot names describe their uses here.
class IMovementPlayerControlsFilter {
public:
  virtual ~IMovementPlayerControlsFilter();
  virtual void FilterInput(const PlayerControlsMovementData &arPrevious, PlayerControlsMovementData &arInput,
                           float afDeltaTime);
  virtual bool AllowLargeDelta();
  virtual bool IsRunning();
  virtual bool LimitRotation();
  virtual bool GetDampening(float &arAcceleration, float &arDeceleration);
  virtual bool DelayStart();
  virtual void FilterOutput(const PlayerControlsMovementData &arPrevious, MovementData &arOutput);
  virtual bool IsAtFullSpeed();
  virtual float GetRotationAccelerationScale();
};
class IMovementPlayerControls {
public:
  virtual ~IMovementPlayerControls();
  virtual void GetInput(unsigned int auiId, PlayerControlsMovementData &arInput);
};
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void PostWarpToMessage();
  virtual void PostMessageA();
  virtual void SendMessage(const MovementMessageFreezeDirection &arMessage);
};
class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void RegisterInterface();
  virtual void Unk_02();
  virtual void *Query(const void *apId);
};
extern const char IMovementPlayerControlsFilter_TypeString[];   // player controls filter interface id
extern const char IMovementPlayerControls_TypeString[];   // player controls interface id
extern const char IMovementMessageInterface_TypeString[];   // message interface id
template <class T> static __forceinline T *GetInterface(IMovementControllerRegisterInterface *apRegister, const void *apId) {
  return apRegister ? static_cast<T *>(apRegister->Query(apId)) : 0;
}

// These calls pass the state as the first argument to slots with unspecified signatures.
struct IMovementStateVirtuals {
  void *destructor;
  unsigned int (*GetId)(const IMovementState *);                        // 0x08
  void *slots2[2];
  void (*GetOrientation)(const IMovementState *, NiPoint3 &);           // 0x20
  float (*GetSpeed)(const IMovementState *);                            // 0x28
  void *slots6[2];
  void (*GetRotationSpeed)(const IMovementState *, NiPoint3 &);         // 0x40
  void (*GetRotation)(const IMovementState *, NiPoint3 &);              // 0x48
  void (*GetMaxSpeeds)(const IMovementState *, Movement::MaxSpeeds &);  // 0x50
  void *slots11[20];
  bool (*IsSprinting)(const IMovementState *);                          // 0xf8
};
static __forceinline const IMovementStateVirtuals *Virtuals(const IMovementState *apState) {
  return *reinterpret_cast<const IMovementStateVirtuals *const *>(apState);
}

// GetMaxRotationSpeed takes an explicit state pointer in the direct call.
extern void IMovementState_GetMaxRotationSpeed(const IMovementState *self, const Movement::MaxSpeeds &arMaxSpeeds,
                          NiPoint3 &arMaxRotationSpeed);
namespace MovementUtils {
extern void ComputeDirectionFromEulerAngles(const NiPoint3 &aAngles, NiPoint3 &arOutDirection);
extern float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
extern float ComputeCurrentSpeedForDirection(const NiPoint3 &arSpeedVector, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
extern float LimitAngularVelocityComponent(float afRequestedAngularVelocityC, float afFrameDeltaTimeC, float afMaxAccelerationC,
                           float afAngularDistanceC);
extern void DampenMovementVector(const MovementVector &arCurrentVel, const MovementVector &arTargetVel, float afAcceleration,
                          float afDeceleration, float afTimeDelta, MovementVector &arOutVel);
}

extern float fDefaultAngleThresholdSC_uValue_str, DEG_TO_RAD_MovementHandlerAgentPlayerControls, fDefaultWalkSpeedPercentageThresholdSC_uValue_str, ThirdPersonAngularAccelerationMultSC_uValue_str, fLockedWalkAccelerationMultSC_uValue_str, fSmallAngleSpeedS_MovementHandlerAgentPlayerControls;
// Both the walk threshold and the deceleration factor are read from memory at each use.
extern const float real_3fc00000, real_40a00000;

struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
};

extern const float real_40490fdb;
static __forceinline float NormalizeAngle(float afAngle) {
  const float pi = real_40490fdb;
  if (afAngle > pi)
    afAngle = fmodf(afAngle - -3.14159274f, 6.28318548f) - pi;
  else if (afAngle < -3.14159274f)
    afAngle = fmodf(afAngle - -3.14159274f, 6.28318548f) + pi;
  return afAngle;
}

namespace MovementLargeDelta {
struct IdleSelectionData {
  unsigned eFromSpeed, eFromDirection, eToSpeed, eToDirection;
};
}
struct MovementAgent {
  virtual ~MovementAgent();
  unsigned refCount;
  IMovementState *pState;
};
struct IMovementHandlerAgent {
  virtual ~IMovementHandlerAgent();
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);
};
struct MovementHandlerAgent : MovementAgent, IMovementHandlerAgent {};
struct IMovementSetPlayerControls {
  enum PLAYER_CONTROLLED_INPUT { kAll, kRotation, kDirection };
  virtual ~IMovementSetPlayerControls();
};

class MovementHandlerAgentPlayerControls : public MovementHandlerAgent,
                                           public IMovementSetPlayerControls,
                                           public IMovementQueryDesiredDeltas,
                                           public IMovementTweenerAgent {
public:
  virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData);

private:
  bool CheckIdleState();
  bool PlayLargeDelta(bool abPlayingIdleC, const PlayerControlsMovementData &arPreviousFrameMovementData,
                      const PlayerControlsMovementData &arInputData, float afInputTargetAngleC, bool abMovementChangeC);

  MovementLargeDelta::IdleSelectionData LastSelectedEnum;   // 0x38
  float LastSelectedIdleToDirection;                        // 0x48
  float CurrentFrameToDirection;                            // 0x4c
  float NewIdleSelectionDelay;                              // 0x50
  float DisableLargeDeltaTimer;                             // 0x54
  IMovementControllerRegisterInterface *pRegisterInterface; // 0x58
  BSReadWriteLock Lock;                                     // 0x60
  PLAYER_CONTROLLED_INPUT eInputType;                       // 0x68
  float DelayRunToWalkTime;                                 // 0x6c
  bool DampenOutput;                                        // 0x70
  float DampenAccelerationMultiplier;                       // 0x74
  float StartMovementDelayTime;                             // 0x78
  float DampenTimeReducedTime;                              // 0x7c
  float LastFrozenTime;                                     // 0x80
  float TimeUntilRun;                                       // 0x84
  float TimeSinceRun;                                       // 0x88
  bool WaitingForAnimation;                                 // 0x8c
  bool LargeDeltaAnimFailed;                                // 0x8d
};

// src: PC_PDB_2019 0x140283b00
void MovementHandlerAgentPlayerControls::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &arUpdateData) {
  BSAutoReadLock lock(Lock);
  Movement::MaxSpeeds maxSpeeds;
  Virtuals(pState)->GetMaxSpeeds(pState, maxSpeeds);
  AlignedPoint currentMaxRotationSpeed;
  IMovementState_GetMaxRotationSpeed(pState, maxSpeeds, currentMaxRotationSpeed);
  PlayerControlsMovementData previousFrameData;
  float angleThreshold = DEG_TO_RAD_MovementHandlerAgentPlayerControls * fDefaultAngleThresholdSC_uValue_str;
  float speedThreshold = maxSpeeds.Speeds[9] * fDefaultWalkSpeedPercentageThresholdSC_uValue_str;
  Virtuals(pState)->GetRotation(pState, previousFrameData.MovementRotation);
  previousFrameData.fMovementSpeed = Virtuals(pState)->GetSpeed(pState);
  Virtuals(pState)->GetRotationSpeed(pState, previousFrameData.RotationSpeed);
  AlignedPoint lastFrameOrientation_WS;
  Virtuals(pState)->GetOrientation(pState, lastFrameOrientation_WS);
  bool playingIdle = CheckIdleState();
  PlayerControlsMovementData inputData(previousFrameData);
  inputData.fMovementSpeed = 0.0f;
  _mm_store_ps(&inputData.TargetAngle_WS.x, lastFrameOrientation_WS);

  IMovementPlayerControlsFilter *pFilter =
      GetInterface<IMovementPlayerControlsFilter>(pRegisterInterface, IMovementPlayerControlsFilter_TypeString);
  IMovementPlayerControls *pControls = GetInterface<IMovementPlayerControls>(pRegisterInterface, IMovementPlayerControls_TypeString);
  if (pControls) {
    PlayerControlsMovementData normalizedInput;
    unsigned int id = Virtuals(pState)->GetId(pState);
    pControls->GetInput(id, normalizedInput);
    if (normalizedInput.fMovementSpeed > 0.0f && previousFrameData.fMovementSpeed == 0.0f && !playingIdle &&
        pFilter && pFilter->DelayStart()) {
      if (StartMovementDelayTime > 0.0f) {
        StartMovementDelayTime -= arUpdateData.pContext->fTimeDelta;
        if (normalizedInput.fMovementSpeed < real_3fc00000) {
          normalizedInput.fMovementSpeed = 0.0f;
          normalizedInput.TargetAngle_WS = lastFrameOrientation_WS;
        } else {
          StartMovementDelayTime = 0.0f;
        }
      }
    } else {
      StartMovementDelayTime = 0.2f;
    }
    inputData.RotationSpeed = _mm_mul_ps(normalizedInput.RotationSpeed, currentMaxRotationSpeed);
    AlignedPoint speedVec;
    MovementUtils::ComputeDirectionFromEulerAngles(normalizedInput.MovementRotation, speedVec);
    float speed = MovementUtils::DenormalizeSpeed(normalizedInput.fMovementSpeed, maxSpeeds, false);
    if (pFilter && pFilter->AllowLargeDelta() && !pFilter->IsRunning()) {
      float walkSpeed = MovementUtils::DenormalizeSpeed(real_3fc00000, maxSpeeds, false);
      if (normalizedInput.fMovementSpeed == 0.0f && DelayRunToWalkTime > 0.0f)
        DelayRunToWalkTime *= 0.5f;
      if (normalizedInput.fMovementSpeed < real_3fc00000 && previousFrameData.fMovementSpeed > walkSpeed) {
        if (DelayRunToWalkTime > 0.0f) {
          speed = previousFrameData.fMovementSpeed;
          DelayRunToWalkTime -= arUpdateData.pContext->fTimeDelta;
          normalizedInput.TargetAngle_WS = lastFrameOrientation_WS;
        } else {
          DelayRunToWalkTime = 0.0f;
        }
      } else {
        DelayRunToWalkTime = 0.15f;
      }
    }
    speedVec = _mm_mul_ps(speedVec, _mm_set1_ps(speed));
    if (speed > 0.0f && Virtuals(pState)->IsSprinting(pState))
      inputData.fMovementSpeed = maxSpeeds.Speeds[11];
    else
      inputData.fMovementSpeed = MovementUtils::ComputeCurrentSpeedForDirection(speedVec, maxSpeeds);
    if (normalizedInput.fMovementSpeed == 0.0f) {
      inputData.MovementRotation = previousFrameData.MovementRotation;
    } else {
      inputData.MovementRotation = normalizedInput.MovementRotation;
    }
    inputData.TargetAngle_WS = normalizedInput.TargetAngle_WS;
  }
  if (pFilter)
    pFilter->FilterInput(previousFrameData, inputData, arUpdateData.pContext->fTimeDelta);

  const float targetDirection = inputData.TargetAngle_WS.z;
  const float pi = 3.14159274f;
  DampenOutput = true;
  float angleDelta = targetDirection - lastFrameOrientation_WS.z;
  CurrentFrameToDirection = targetDirection;
  if (angleDelta > pi)
    angleDelta = fmodf(angleDelta - -3.14159274f, 6.28318548f) - pi;
  else if (angleDelta < -3.14159274f)
    angleDelta = fmodf(angleDelta - -3.14159274f, 6.28318548f) + pi;
  bool played = false;
  if (pFilter && pFilter->AllowLargeDelta() && eInputType == kAll && !LargeDeltaAnimFailed) {
    bool movementChange = fabsf(angleDelta) > angleThreshold ||
                          (inputData.fMovementSpeed > speedThreshold && previousFrameData.fMovementSpeed < speedThreshold);
    played = PlayLargeDelta(playingIdle, previousFrameData, inputData, angleDelta, movementChange);
    NewIdleSelectionDelay -= arUpdateData.pContext->fTimeDelta;
    DisableLargeDeltaTimer -= arUpdateData.pContext->fTimeDelta;
    if (!played && pFilter->IsRunning()) {
      float turn = fabsf(NormalizeAngle(previousFrameData.MovementRotation.z - inputData.MovementRotation.z));
      IMovementMessageInterface *pMessages;
      if (!playingIdle && !WaitingForAnimation &&
          (pMessages = GetInterface<IMovementMessageInterface>(pRegisterInterface, IMovementMessageInterface_TypeString)) != 0 &&
          LastFrozenTime <= 0.0f && turn > 0.707f) {
        pMessages->SendMessage(MovementMessageFreezeDirection(0, previousFrameData.MovementRotation.z));
        pMessages->SendMessage(MovementMessageFreezeDirection(1, inputData.MovementRotation.z));
        DampenOutput = false;
        DampenTimeReducedTime = 0.05f;
        LastFrozenTime = 0.3f;
      }
    }
  } else {
    LargeDeltaAnimFailed = false;
  }
  LastFrozenTime -= arUpdateData.pContext->fTimeDelta;

  MovementData dampenedOutput(inputData);
  if (pFilter && pFilter->LimitRotation()) {
    if (fabsf(inputData.RotationSpeed.z) > fSmallAngleSpeedS_MovementHandlerAgentPlayerControls) {
      float lastAngle = lastFrameOrientation_WS.z;
      float rotationAcceleration = ThirdPersonAngularAccelerationMultSC_uValue_str;
      float angularDistance = lastAngle + angleDelta - lastAngle;
      dampenedOutput.RotationSpeed.z =
          MovementUtils::LimitAngularVelocityComponent(inputData.RotationSpeed.z, arUpdateData.pContext->fTimeDelta,
                        pFilter->GetRotationAccelerationScale() * currentMaxRotationSpeed.z * rotationAcceleration,
                        angularDistance);
    } else {
      dampenedOutput.RotationSpeed.z = 0.0f;
    }
  } else {
    dampenedOutput.RotationSpeed.z = inputData.RotationSpeed.z;
  }

  float acceleration = 0.0f;
  float deceleration = 0.0f;
  if (DampenOutput && pFilter && pFilter->GetDampening(acceleration, deceleration) && acceleration > 0.0f &&
      deceleration > 0.0f && DampenAccelerationMultiplier > 0.0f && !WaitingForAnimation && !played) {
    MovementVector currentVector(previousFrameData.MovementRotation.z, previousFrameData.fMovementSpeed);
    MovementVector desiredVector(dampenedOutput.MovementRotation.z, dampenedOutput.fMovementSpeed);
    acceleration *= DampenAccelerationMultiplier;
    deceleration *= DampenAccelerationMultiplier;
    if (DampenTimeReducedTime > 0.0f) {
      const float reduced = DampenTimeReducedTime - arUpdateData.pContext->fTimeDelta;
      deceleration *= real_40a00000;
      DampenTimeReducedTime = reduced;
    }
    if (pFilter->IsAtFullSpeed() && dampenedOutput.fMovementSpeed >= maxSpeeds.Speeds[9] &&
        previousFrameData.fMovementSpeed >= maxSpeeds.Speeds[9])
      acceleration *= fLockedWalkAccelerationMultSC_uValue_str;
    MovementVector outVec;
    MovementUtils::DampenMovementVector(currentVector, desiredVector, acceleration, deceleration, arUpdateData.pContext->fTimeDelta, outVec);
    dampenedOutput.MovementRotation = outVec.EulerAngles;
    dampenedOutput.fMovementSpeed = outVec.fSpeed;
  }
  if (pFilter)
    pFilter->FilterOutput(previousFrameData, dampenedOutput);

  if (!WaitingForAnimation && !played) {
    arUpdateData.pOutput->MovementRotation = NiPoint3::ZERO;
    arUpdateData.pOutput->RotationSpeed = NiPoint3::ZERO;
    arUpdateData.pOutput->fMovementSpeed = 0.0f;
    switch (eInputType) {
    case kAll:
      arUpdateData.pOutput->fMovementSpeed = dampenedOutput.fMovementSpeed >= real_40a00000 ? dampenedOutput.fMovementSpeed : 0.0f;
      // Full input also updates both rotation components.
    case kRotation:
      arUpdateData.pOutput->MovementRotation.z = dampenedOutput.MovementRotation.z;
      arUpdateData.pOutput->RotationSpeed.z = dampenedOutput.RotationSpeed.z;
      // Rotation includes direction.
    case kDirection:
      MovementData &output = *arUpdateData.pOutput;
      output.MovementRotation.x = dampenedOutput.MovementRotation.x;
      output.RotationSpeed.x = dampenedOutput.RotationSpeed.x;
      break;
    }
  } else {
    _mm_store_ps(&arUpdateData.pOutput->MovementRotation.x, previousFrameData.MovementRotation);
    _mm_store_ps(&arUpdateData.pOutput->RotationSpeed.x, previousFrameData.RotationSpeed);
    arUpdateData.pOutput->fMovementSpeed = previousFrameData.fMovementSpeed;
  }
}
}   // namespace ns_MovementHandlerAgentPlayerControls_UpdateSmallDelta
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x140284dc0  shared/pathfinding/movement/MovementHandlerAgentPlayerControls.cpp:231
namespace ns_MovementHandlerAgentPlayerControls_Update {
extern "C" float fmodf(float, float);

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct MovementData {
    NiPoint3A uiUnknown00; // meaning unknown
    NiPoint3A uiUnknown10; // meaning unknown
    float uiUnknown20; // meaning unknown
};

struct MovementHandlerOutputDataSmallDelta : MovementData {
    float fTimeDelta;
};

struct MovementTweenerAgentOutputData {
    NiPoint3 DeltaVector;
    NiPoint3 DeltaRotation;
};




struct IMovementTweenerAgent {
    virtual ~IMovementTweenerAgent();
    virtual const BSFixedString& GetAgentType() const = 0;
    virtual void Update(const MovementHandlerOutputDataSmallDelta&, MovementTweenerAgentOutputData&) = 0;
};

namespace MovementLargeDelta {
    struct IdleSelectionData {
        unsigned int uiUnknown00; // meaning unknown
        unsigned int uiUnknown04; // meaning unknown
        unsigned int uiUnknown08; // meaning unknown
        unsigned int uiUnknown0C; // meaning unknown
    };
}

class MovementHandlerAgentPlayerControls : public MovementHandlerAgent, public IMovementSetPlayerControls,
                                          public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta& arUpdateData, MovementTweenerAgentOutputData& arRetData);
    bool CheckIdleState();

    MovementLargeDelta::IdleSelectionData LastSelectedEnum;
    float LastSelectedIdleToDirection;
    float CurrentFrameToDirection;
    float NewIdleSelectionDelay;
    float DisableLargeDeltaTimer;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float DEG_TO_RAD_MovementHandlerAgentPlayerControls; // DEG_TO_RAD
extern SettingT<INISettingCollection> ThirdPersonTransitionExtraAngularSpeed; // fThirdPersonTransitionExtraAngularSpeed

// src: PC_PDB_2019 0x140284dc0
void MovementHandlerAgentPlayerControls::Update(const MovementHandlerOutputDataSmallDelta& arUpdateData,
                                               MovementTweenerAgentOutputData& arRetData) {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    arRetData.DeltaVector = NiPoint3_ZERO;
    if (CheckIdleState()) {
        const float maxTurn = ThirdPersonTransitionExtraAngularSpeed.uValue.f * DEG_TO_RAD_MovementHandlerAgentPlayerControls * arUpdateData.fTimeDelta;
        const float pi = 3.14159265358979323846f;
        const float minAngle = -pi;
        float delta = CurrentFrameToDirection - LastSelectedIdleToDirection;
        if (delta > pi)
            delta = fmodf(delta - minAngle, 2.0f * pi) - pi;
        else if (delta < minAngle)
            delta = fmodf(delta - minAngle, 2.0f * pi) + pi;

        const float minTurn = -maxTurn;
        if (delta > maxTurn)
            delta = maxTurn;
        else if (delta < minTurn)
            delta = minTurn;

        LastSelectedIdleToDirection += delta;
        arRetData.DeltaRotation.x = 0.0f;
        arRetData.DeltaRotation.y = 0.0f;
        arRetData.DeltaRotation.z = delta;
    } else {
        arRetData.DeltaRotation = NiPoint3_ZERO;
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Update
