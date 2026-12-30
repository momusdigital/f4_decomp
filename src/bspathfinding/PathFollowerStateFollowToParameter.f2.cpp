// Functions of bspathfinding/PathFollowerStateFollowToParameter in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>
#include "NiPoint3A.h"
#include "IMovementState.h"

// @f4 0x1425682e0  bspathfinding/PathFollowerStateFollowToParameter.cpp:296
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class __declspec(align(16)) PathVector : public NiPoint3A {
public:
  PathVector() {}
  PathVector &operator=(const PathVector &v) {
    _mm_store_ps(&x, _mm_load_ps(&v.x));
    return *this;
  }
};

struct MovementParameters {
  virtual ~MovementParameters();
  virtual float speed() const;
  long refCount;
};
struct ParameterRef {
  MovementParameters *value;
  ParameterRef(const ParameterRef &rhs) : value(rhs.value) {
    if (value)
      _InterlockedIncrement(&value->refCount);
  }
  void reset() {
    if (value) {
      MovementParameters *old = value;
      value = 0;
      if (!_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  ParameterRef &operator=(const ParameterRef &p) {
    MovementParameters *old = value;
    if (p.value != old) {
      if (p.value)
        _InterlockedIncrement(&p.value->refCount);
      value = p.value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};

// These calls pass the state in the first argument and dispatch speed through slot seven.
extern bool IMovementState_IsCharacterStateGroundBased(const IMovementState *self);
extern bool IMovementState_CanMoveVertical(const IMovementState *self);
extern float IMovementState_DenormalizeSpeed(const IMovementState *self, float afSpeed);
extern float IMovementState_GetMovementHeading(const IMovementState *self);
struct MovementStateMethods {
  void *beforeMaxSpeed[7];
  float (*GetMaxSpeed)(const IMovementState *);
};

struct BSPathingRequest {
  char requestData[0x83];
  unsigned char Goal_Location_uiClientData;
  char movementOptions[0xc];
  float Goal_fNormalizedSpeedAtGoal;
  char pathOptions[0x100 - 0x94];
  ParameterRef spDefaultParameters;
};

struct PathIdleData {
  char idleData[0x154];
  float fEndParameter;
};

struct IMovementSelectIdle {
  virtual void vf0();
  virtual void SelectIdle();
  virtual void RetrieveIdleData();
  virtual void PlayIdle();
  virtual void StopIdle();
  virtual void FlushIdle();
  virtual void IsWaitingForIdle();
  virtual void IsPlayingPathingInterruptibleIdle();
  virtual void ProjectToEnd(float afSpeed, float afDistance, const float *apParameter, float &arResult);
};
struct IMovementControllerRegisterInterface {
  virtual void vf0();
  virtual void RegisterInterface();
  virtual void vf2();
  virtual IMovementSelectIdle *Query(const void *apType);
};

struct PathPoints {
  char allocator[0x10];
  unsigned size;
};
struct BSPathingSolution {
  char pathState[0x90];
  PathPoints CurrentPathingNodes;
};

struct PathFollowerStateUpdateData {
  PathVector position;
  PathVector rotation;
  BSPathingRequest *request;
  BSPathingSolution *path;
  IMovementState *pState;
  IMovementControllerRegisterInterface *pContext;
  PathVector *pActorPosition;
  char pathProgress[4];
  float fDistance;
  float fDeltaTime;
};

struct MovementVector {
  PathVector EulerAngles;
  float speed;
};
struct WeightedMotion {
  float weight;
  MovementVector motion;
};
struct WeightedParameters {
  float weight;
  ParameterRef parameters;
  WeightedParameters(const ParameterRef &p, float w) : weight(w), parameters(p) {}
};
class MovementPlannerAgentReturnDataSmallDelta {
public:
  WeightedMotion movement;
  float targetWeight;
  NiPoint3 target;
  WeightedParameters motionParameters;
  char timing[0x10];
  float distance, stopDistance, distanceToParameter, nextNodeSpeed;
  bool steer, specialMode;
  unsigned char parameterTarget;
};
struct MovementTweenerAgentOutputData {
  NiPoint3 offset;
};

class ICheckEndReachedFunctor {
public:
  virtual ~ICheckEndReachedFunctor();
  virtual bool IsEndReached() const;
};

class IPathFollowerState {
public:
  enum PATH_FOLLOWER_STATE_RESULT { PFSR_CONTINUE = 0, PFSR_FINISHED = 1 };
  virtual ~IPathFollowerState();
};

namespace IPathFollowerStateUtils {
float GetDistanceToParameter(const PathFollowerStateUpdateData &arDataC, float afNextNodeParameter);
}

extern const float real_3f800000;
extern const float real_40490fdb;
extern const float real_c0490fdb;
extern const float real_40c90fdb;
extern const float MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC;
extern const float real_3d088889;
extern const float real_3dcccccd;
extern const float real_3d072b02;
extern const float real_7f7fffff;
extern const bool bPathFollowerTweenBackToPathCenter_uValue_str;
extern const __m128 DirectX_g_XMInfinity;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
extern const char IMovementSelectIdle_TypeString[];

class PathFollowerStateFollowPathToParameter : public IPathFollowerState {
public:
  virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData &arData,
                                            MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                            MovementTweenerAgentOutputData &arReturnTweenerData);

private:
  static bool ComputeCurrentMovementDirection(const PathFollowerStateUpdateData &arData,
                                              bool &arbActorVectorToPathContributing,
                                              NiPoint3A &arRetDirection);

  __declspec(align(16)) NiPoint3A GoalPosition;
  const ICheckEndReachedFunctor *pEndReachedFunctor;
  // Only the stored pointer is read. The state keeps ownership throughout the update.
  PathIdleData *spAnimationAtEndParameter;
  float fNextNodeSpeed;
  float fNextNodeParameter;
  bool bActorVectorToPathContributing;
  bool bPassedParameterIsGoal;
  bool bNextNodeSpeedNormalized;
};

static __forceinline __m128 length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, t);
  t = _mm_shuffle_ps(t, t, 0x55);
  sq = _mm_add_ss(sq, t);
  __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
  return _mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
}

// src: PC_PDB_2019 0x1425682e0
IPathFollowerState::PATH_FOLLOWER_STATE_RESULT
PathFollowerStateFollowPathToParameter::Update(const PathFollowerStateUpdateData &arData,
                                               MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData,
                                               MovementTweenerAgentOutputData &arReturnTweenerData) {
  PATH_FOLLOWER_STATE_RESULT status;
  if (pEndReachedFunctor && pEndReachedFunctor->IsEndReached())
    status = PFSR_FINISHED;
  else if (arData.path->CurrentPathingNodes.size > 0) {
    PathVector movementDirection;
    if (ComputeCurrentMovementDirection(arData, bActorVectorToPathContributing, movementDirection)) {
      float fsyncSpeedSpeedC = arData.request->spDefaultParameters.value->speed();
      MovementVector desired;
      desired.speed = fsyncSpeedSpeedC;
      desired.EulerAngles.x = -atan2f(movementDirection.z, sqrtf(movementDirection.x * movementDirection.x +
                                                            movementDirection.y * movementDirection.y));
      desired.EulerAngles.y = 0;
      desired.EulerAngles.z = atan2f(movementDirection.x, movementDirection.y);
      WeightedMotion command;
      command.weight = real_3f800000;
      command.motion = desired;
      arReturnPlannerData.movement = command;
      WeightedParameters weighted(arData.request->spDefaultParameters, 1.f);
      arReturnPlannerData.motionParameters.weight = weighted.weight;
      arReturnPlannerData.motionParameters.parameters = weighted.parameters;
      weighted.parameters.reset();
      if (IMovementState_IsCharacterStateGroundBased(arData.pState)) {
        NiPoint3 target = NiPoint3_INFINITY_POINT3;
        arReturnPlannerData.targetWeight = .5f;
        arReturnPlannerData.target = target;
      } else {
        arReturnPlannerData.targetWeight = .5f;
        arReturnPlannerData.target = NiPoint3(0.f, 0.f, arReturnPlannerData.movement.motion.EulerAngles.z);
      }
      arReturnPlannerData.steer = true;
      PathVector vectorToGoal;
      _mm_store_ps(&vectorToGoal.x, GoalPosition - *arData.pActorPosition);
      if (!IMovementState_CanMoveVertical(arData.pState))
        vectorToGoal.z = 0;
      float distance;
      if (bPassedParameterIsGoal)
        distance = _mm_cvtss_f32(length3(vectorToGoal));
      else
        distance = arData.fDistance;
      arReturnPlannerData.distance = distance;
      arReturnPlannerData.stopDistance = IMovementState_DenormalizeSpeed(arData.pState, arData.request->Goal_fNormalizedSpeedAtGoal);
      arReturnPlannerData.specialMode = (arData.request->Goal_Location_uiClientData & 3) == 1;
      int parameterTarget = !bPassedParameterIsGoal || spAnimationAtEndParameter;
      arReturnPlannerData.parameterTarget = static_cast<unsigned char>(parameterTarget);
      if (arReturnPlannerData.parameterTarget) {
        arReturnPlannerData.distanceToParameter =
            IPathFollowerStateUtils::GetDistanceToParameter(arData, fNextNodeParameter);
        arReturnPlannerData.nextNodeSpeed =
            bNextNodeSpeedNormalized ? IMovementState_DenormalizeSpeed(arData.pState, fNextNodeSpeed) : fNextNodeSpeed;
      }
      float heading = IMovementState_GetMovementHeading(arData.pState);
      float angleDelta;
      if (movementDirection.x == 0 && movementDirection.y == 0)
        angleDelta = real_40490fdb;
      else {
        angleDelta = movementDirection.GetZAngleFromVector() - heading;
        if (angleDelta > real_40490fdb)
          angleDelta = fmodf(angleDelta - real_c0490fdb, real_40c90fdb) - real_40490fdb;
        else if (angleDelta < real_c0490fdb)
          angleDelta = fmodf(angleDelta - real_c0490fdb, real_40c90fdb) + real_40490fdb;
      }
      if (!bActorVectorToPathContributing && fabsf(angleDelta) < MaxAngleDifferenceBetweenMomentumAndPathTangentToTweenOutSC && bPathFollowerTweenBackToPathCenter_uValue_str) {
        PathVector actorToPathVector;
        _mm_store_ps(&actorToPathVector.x, *arData.pActorPosition - arData.position);
        actorToPathVector.z = 0;
        __m128 v = actorToPathVector;
        __m128 sq = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
        sq = _mm_add_ss(sq, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        sq = _mm_add_ss(sq, yz);
        __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
        v = _mm_div_ps(v, length);
        __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());

        float threshold = real_3d088889 / arData.fDeltaTime * real_3dcccccd;
        v = _mm_and_ps(v, nonzero);
        v = _mm_and_ps(v, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
        length = _mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity));
        float magnitude = _mm_cvtss_f32(length);
        if (magnitude > threshold) {
          float limit = (*reinterpret_cast<const MovementStateMethods *const *>(arData.pState))
                            ->GetMaxSpeed(arData.pState) *
                        real_3d072b02 * arData.fDeltaTime;
          if (!(magnitude < limit))
            magnitude = limit;
          v = _mm_mul_ps(v, _mm_set1_ps(magnitude));
          float vY = _mm_cvtss_f32(_mm_shuffle_ps(v, v, 0x55));
          float vX = _mm_cvtss_f32(v);
          v = _mm_shuffle_ps(v, v, 0xaa);
          arReturnTweenerData.offset.x = vX;
          arReturnTweenerData.offset.z = _mm_cvtss_f32(v);
          arReturnTweenerData.offset.y = vY;
        }
      }
      status = PFSR_CONTINUE;
      if (spAnimationAtEndParameter && arData.pContext) {
        IMovementSelectIdle *query = arData.pContext->Query(IMovementSelectIdle_TypeString);
        if (query) {
          float speed = IMovementState_DenormalizeSpeed(arData.pState, fsyncSpeedSpeedC);
          union {
            float result;
            unsigned bits;
          } projection;
          // Start with the largest finite float in case the query leaves the result untouched.
          projection.bits = 0x7f7fffff;
          query->ProjectToEnd(speed, arReturnPlannerData.distanceToParameter,
                              &spAnimationAtEndParameter->fEndParameter, projection.result);
          if (projection.result < real_7f7fffff) {
            __m128 delta =
                _mm_mul_ps(_mm_set1_ps((projection.result - speed) * arData.fDeltaTime), movementDirection);
            float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0x55));
            arReturnTweenerData.offset.x += _mm_cvtss_f32(delta);
            delta = _mm_shuffle_ps(delta, delta, 0xaa);
            arReturnTweenerData.offset.z += _mm_cvtss_f32(delta);
            arReturnTweenerData.offset.y += deltaY;
          }
        }
      }
    } else
      status = PFSR_FINISHED;
  } else
    status = PFSR_CONTINUE;
  return status;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
