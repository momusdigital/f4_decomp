// Functions of shared/tesforms/gameplay/BGSCameraShot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "types/PlayerCamera.h"

// @f4 0x1404a51e0  shared/tesforms/gameplay/BGSCameraShot.cpp:874
namespace ns_BGSCameraShot_GetTargetPos {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float normalize() {
    float len = sqrtf(x * x + y * y + z * z);
    if (len > 1.0e-6f) {
      float inv = 1.0f / len;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
      len = 0;
    }
    return len;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct Rotation {
  float matrix[3][4];
  void NiMatrix3_ToEulerAnglesZXY(float &, float &, float &) const;
};
struct SceneNode {
  char nodeFields[0xa0];
  NiPoint3 position;
};
struct AlternateView {
  char viewFields[0x70];
  Rotation rotation;
};
struct View {
  char viewFields[0x30];
  Rotation rotation;
  char viewState[0x128 - 0x60];
  AlternateView **views;
  unsigned short capacity, count;
};
struct ShotState {
  char stateFields[0x44];
  NiPoint3 fallback;
  char offsets[0x98 - 0x50];
  float angles[3];
  char tracking[0xd0 - 0xa4];
  SceneNode *origin;
  void *trackingData;
  SceneNode *target;
  char positioning[0xf8 - 0xe8];
  View *view;
  char viewSettings[0x128 - 0x100];
  unsigned char mode;
};
extern ShotState *BGSCameraShot_rContext;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float DEG_TO_RAD_BGSCameraShot;
struct BGSCameraShot {
  char settings[0x84];
  float targetPercentBetweenActors;
  float nearTargetDistance, locationSpring, targetSpring;
  NiPoint3 GetTargetPos() const;
};
NiPoint3 BGSCameraShot::GetTargetPos() const {
  NiPoint3 position = NiPoint3_ZERO;
  ShotState *state = BGSCameraShot_rContext;
  if (state->target) {
    if (targetPercentBetweenActors > 0) {
      position = state->origin->position;
      NiPoint3 direction = state->target->position - position;
      float length = direction.normalize();
      position += direction * length * targetPercentBetweenActors * 0.01f;
    } else if (targetSpring > 0)
      position = state->fallback;
    else
      position = state->target->position;
  }
  float fangleX = 0, fangleY = 0, fangleZ = 0;
  if (state->mode == 1 && state->view) {
    View *v = state->view;
    AlternateView *c = v->count > 0 ? v->views[0] : 0;
    if (c)
      c->rotation.NiMatrix3_ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
    else
      v->rotation.NiMatrix3_ToEulerAnglesZXY(fangleZ, fangleX, fangleY);
  }
  float offsetRadians[3];
  for (int i = 0; i < 3; ++i)
    offsetRadians[i] = BGSCameraShot_rContext->angles[i];
  for (int i = 0; i < 3; ++i)
    offsetRadians[i] = offsetRadians[i] * DEG_TO_RAD_BGSCameraShot;
  BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetSpecialCameraRotation(offsetRadians[0] + fangleX,
                               offsetRadians[1] + fangleY, offsetRadians[2] + fangleZ);
  return position;
}
}   // namespace ns_BGSCameraShot_GetTargetPos

// @f4 0x1404a68a0  bsmain/bsspring.h:30
namespace ns_BSSpring_SpringState_float_Simulate {
extern "C" float expf(float);

namespace BSSpring {
template<class T>
class SpringState {
    T Position, Velocity;
    float fSpringConstant;
public:
    void Simulate(float afTimeDeltaSec, const T& arTarget);
};
}

template<>
// src: PC_PDB_2019 0x1404a68a0
void BSSpring::SpringState<float>::Simulate(float afTimeDeltaSec, const float& arTarget)
{
    const float delta = Position - arTarget;
    const float omega = sqrtf(fSpringConstant);
    const float decay = expf(-(omega * afTimeDeltaSec));
    const float offset = (delta + (Velocity + omega * delta) * afTimeDeltaSec) * decay;
    Velocity = (Velocity - (Velocity * omega + fSpringConstant * delta) * afTimeDeltaSec) * decay;
    Position = arTarget + offset;
}
}   // namespace ns_BSSpring_SpringState_float_Simulate

// @f4 0x1404a6960  bsmain/bsspring.h:30
namespace ns_BSSpring_SpringState_NiPoint3_Simulate {
extern "C" float expf(float);

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& rhs) const {
        return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        NiPoint3 p = *this;
        p.x -= rhs.x;
        p.y -= rhs.y;
        p.z -= rhs.z;
        return p;
    }
    NiPoint3 operator*(float scale) const {
        NiPoint3 p = *this;
        p.x *= scale;
        p.y *= scale;
        p.z *= scale;
        return p;
    }
};
namespace BSSpring {
template<class T> class SpringState {
public:
    T Position, Velocity;
    float fSpringConstant;
    void Simulate(float afTimeDeltaSec, const T& arTarget);
};

template<>
// src: PC_PDB_2019 0x1404a6960
void SpringState<NiPoint3>::Simulate(float afTimeDeltaSec, const NiPoint3& arTarget) {
    const float omega = sqrtf(fSpringConstant);
    const NiPoint3 delta(Position.x - arTarget.x, Position.y - arTarget.y, Position.z - arTarget.z);
    const float decay = expf(-(omega * afTimeDeltaSec));
    const NiPoint3 offset = (delta + (Velocity + delta * omega) * afTimeDeltaSec) * decay;
    Velocity = (Velocity - (Velocity * omega + delta * fSpringConstant) * afTimeDeltaSec) * decay;
    Position = arTarget + offset;
}
}
}   // namespace ns_BSSpring_SpringState_NiPoint3_Simulate
