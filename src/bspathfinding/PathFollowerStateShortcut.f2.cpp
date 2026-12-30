// Functions of bspathfinding/PathFollowerStateShortcut in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include <math.h>

// @f4 0x142569550  bspathfinding/PathFollowerStateShortcut.cpp:252
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}

  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 &operator*=(float a) {
    x *= a;
    y *= a;
    z *= a;
    return *this;
  }
  float length() const { return sqrtf(x * x + y * y + z * z); }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  NiPoint3A() {}
  NiPoint3A(float a, float b, float c) : NiPoint3(a, b, c) {}
  NiPoint3A operator+(const NiPoint3A &p) const {
    NiPoint3A sum;
    _mm_store_ps(&sum.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    return sum;
  }
  NiPoint3A &operator=(const NiPoint3A &p) {
    _mm_store_ps(&x, _mm_load_ps(&p.x));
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
struct BSPathingRequest {
  char requestData[0x83];
  unsigned char Goal_Location_uiClientData;
  char pathOptions[0x7c];
  ParameterRef spDefaultParameters;
};
struct PathKnot {
  NiPoint3 position;
  char pathData[60];
};
struct BSPathingSolution {
  char pathState[0x90];
  PathKnot *CurrentPathingNodes_pBuffer;
};
struct PathFollowerStateUpdateData {
  NiPoint3A position, rotation;
  BSPathingRequest *request;
  BSPathingSolution *spPath;
};
struct MovementVector {
  NiPoint3A EulerAngles;
  float speed;
};
struct WeightedMotion {
  float weight;
  MovementVector motion;
};
struct WeightedParameters {
  float weight;
  ParameterRef parameters;
  WeightedParameters(const ParameterRef &p, float w)
      : weight(w), parameters(p) {}
};
struct MovementPlannerAgentReturnDataSmallDelta {
  WeightedMotion Translation;
  float Angle_fWeight;
  NiPoint3 Angle_Value;
  WeightedParameters spParameters;
  char timing[0x10];
  float distance, stopDistance;
  char movementState[8];
  bool steer, specialMode;
};
extern const float real_3f800000;
extern float fMaxArrivalDistanceSC;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;
struct PathFollowerStateShortcut {
  virtual ~PathFollowerStateShortcut();
  char followerState[0x10];
  float time;
  unsigned first, selected;
  bool shortcut;
  virtual int Update(const PathFollowerStateUpdateData &, MovementPlannerAgentReturnDataSmallDelta &);
};
extern bool PathFollowerStateShortcut_UpdateCanShortcut(PathFollowerStateShortcut *, const PathFollowerStateUpdateData &);
// src: RTTI identifies PathFollowerStateShortcut.
int PathFollowerStateShortcut::Update(const PathFollowerStateUpdateData &arData,
                                             MovementPlannerAgentReturnDataSmallDelta &arReturnPlannerData) {
  enum StateUpdate { Continue, Handled };
  StateUpdate handled = Continue;
  PathFollowerStateShortcut_UpdateCanShortcut(this, arData);
  const NiPoint3A origin = arData.position + NiPoint3A(0, 0, 128);
  const PathKnot *knot = arData.spPath->CurrentPathingNodes_pBuffer + selected;
  if (knot) {
    NiPoint3 direction = (knot->position + NiPoint3(0, 0, 128)) - origin;
    float distance = direction.length();
    if (distance > 0.f) {
      direction *= 1.f / distance;
      float speed = arData.request->spDefaultParameters.value->speed();
      if (shortcut) {
        if (distance <= fMaxArrivalDistanceSC) {
          handled = Handled;
          shortcut = false;
        }
        arReturnPlannerData.distance = distance;
        arReturnPlannerData.stopDistance = 0;
        const bool specialMode = (arData.request->Goal_Location_uiClientData & 3) == 1;
        arReturnPlannerData.steer = true;
        arReturnPlannerData.specialMode = specialMode;
      } else {
        speed = 0;
        handled = Handled;
        arReturnPlannerData.steer = false;
      }
      MovementVector desired;
      desired.speed = speed;
      desired.EulerAngles.x = -atan2f(direction.z, sqrtf(direction.x * direction.x +
                                                    direction.y * direction.y));
      desired.EulerAngles.y = 0;
      desired.EulerAngles.z = atan2f(direction.x, direction.y);
      WeightedMotion command;
      command.weight = real_3f800000;
      command.motion = desired;
      arReturnPlannerData.Translation = command;
    }
  }
  WeightedParameters weighted(arData.request->spDefaultParameters, 1.f);
  arReturnPlannerData.spParameters.weight = weighted.weight;
  arReturnPlannerData.spParameters.parameters = weighted.parameters;
  weighted.parameters.reset();
  NiPoint3 target = NiPoint3_INFINITY_POINT3;
  arReturnPlannerData.Angle_fWeight = .5f;
  arReturnPlannerData.Angle_Value = target;
  return handled;
}
