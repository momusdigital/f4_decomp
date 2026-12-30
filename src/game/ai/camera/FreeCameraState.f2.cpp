// Functions of game/ai/camera/FreeCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/BSTPointDefaultOps.h"
#include "shared/BSTPoint2.h"
#include "types/InputEvent.h"

// @f4 0x1412456d0  game/ai/camera/FreeCameraState.cpp:232
namespace ns_FreeCameraState_HandleEvent_ButtonEvent {
class BSFixedString {
public:
  const char *pString;
  bool operator==(const BSFixedString &arRHS) const { return pString == arRHS.pString; }
};
namespace UserEvents {
const BSFixedString &QRun();
}
extern const BSFixedString strCameraZUp, strCameraZDown, strWorldZUp, strWorldZDown, strLockToZPlane;

class ButtonEvent {
public:
  virtual ~ButtonEvent();
  virtual void InputEventVirtual1();
  virtual const BSFixedString &QUserEvent() const;
  char pad08[0x24 - 0x08];
  mutable int eHandled;
  char pad28[0x30 - 0x28];
  unsigned idCode;
  char pad34[4];
  float value;
  float heldDownSecs;
  bool QReleased() const { return value == 0.0f && heldDownSecs >= 0.0f; }
};

struct InputManagerState {
  char pad[0x1aa];
  bool bFreeCameraGamepad;
};
extern InputManagerState *BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class TESCameraState {
public:
  virtual ~TESCameraState();
  char pad08[0x28 - 0x08];
};
class FreeCameraState : public TESCameraState {
public:
  NiPoint3 Translation;
  BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
  BSTPoint2<float, BSTPointDefaultOps<float> > UpDown;
  BSTPoint2<float, BSTPointDefaultOps<float> > LeftThumbstick;
  BSTPoint2<float, BSTPointDefaultOps<float> > RightThumbstick;
  short iWorldZDirection;
  bool bRunInput;
  bool bLockToZPlane;
  virtual void HandleEvent(const ButtonEvent *apEvent);
};

// src: PC_PDB_2019 0x1412456d0
void FreeCameraState::HandleEvent(const ButtonEvent *apEvent) {
  if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->bFreeCameraGamepad) {
    switch (apEvent->idCode) {
    case 9:
      UpDown.y = -apEvent->value;
      break;
    case 10:
      UpDown.x = apEvent->value;
      break;
    }
  } else {
    const BSFixedString &userEvent = apEvent->QUserEvent();
    if (userEvent == strCameraZDown)
      UpDown.y = -apEvent->value;
    else if (userEvent == strCameraZUp)
      UpDown.x = apEvent->value;
    else if (userEvent == UserEvents::QRun())
      bRunInput = !apEvent->QReleased();
    else if (userEvent == strWorldZUp)
      iWorldZDirection = !apEvent->QReleased();
    else if (userEvent == strWorldZDown)
      iWorldZDirection = apEvent->QReleased() ? 0 : -1;
    else if (userEvent == strLockToZPlane && apEvent->QReleased())
      bLockToZPlane = !bLockToZPlane;
  }
  apEvent->eHandled = InputEvent::HR_HANDLED_STOP;
}
}   // namespace ns_FreeCameraState_HandleEvent_ButtonEvent

// @f4 0x141245bb0  game/ai/camera/FreeCameraState.cpp:122
namespace ns_FreeCameraState_UpdateMovement {
struct CameraVector2 {
    float x, y;
    void scale(float factor) {
        x *= factor;
        y *= factor;
    }
    CameraVector2() {}
    CameraVector2(float a, float b) : x(a), y(b) {}
};
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator*=(float factor) {
        x *= factor;
        y *= factor;
        z *= factor;
        return *this;
    }
    NiPoint3 &operator+=(const NiPoint3 &delta) {
        x += delta.x;
        y += delta.y;
        z += delta.z;
        return *this;
    }
};
struct CameraControls {
    unsigned char controlState[0x44];
    CameraVector2 left, right;
};
struct CameraInput {
    unsigned char inputState[0x1aa];
    bool usingController;
};
extern CameraInput *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern CameraControls *BSTSingletonSDMBase_pinstanceS_PlayerControls;
struct CameraSetting {
    void *dispatch;
    union {
        float number;
        unsigned word;
    } value;
    const char *name;
};
extern CameraSetting fFreeCameraTranslationSpeed_G, fFreeCameraRunSpeed_G, fFreeCameraRotationSpeed_G;
extern float appTimer_fRealTimeDelta, TWOPI_FreeCameraState;
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMNegateX, DirectX_g_XMNegateY;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundZ(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        matrix.x = _mm_unpacklo_ps(c, s);
        matrix.y = _mm_mul_ps(_mm_shuffle_ps(matrix.x, matrix.x, 0xe1), DirectX_g_XMNegateX);
        matrix.z = _mm_setr_ps(0, 0, 1, 0);
        matrix.w = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        matrix.x = DirectX_g_XMIdentityR0;
        matrix.y = _mm_shuffle_ps(c, s, 0xc3);
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(matrix.y, matrix.y, 0xd8), DirectX_g_XMNegateY);
        matrix.w = _mm_set_ps(1, 0, 0, 0);
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const {
        return _mm_mul_ps(lanes, v.lanes);
    }
    PackedRow &operator+=(PackedRow v) {
        lanes = _mm_add_ps(lanes, v.lanes);
        return *this;
    }
    template <int N> PackedRow splat() const {
        return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
    }
};

struct CameraMatrix {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        x = basis.x;
        y = basis.y;
        z = basis.z;
    }
    NiPoint3 operator*(const NiPoint3 &v) const {
        NiPoint3 result = {
            x.lanes.m128_f32[0] * v.x + y.lanes.m128_f32[0] * v.y + z.lanes.m128_f32[0] * v.z,
            x.lanes.m128_f32[1] * v.x + y.lanes.m128_f32[1] * v.y + z.lanes.m128_f32[1] * v.z,
            x.lanes.m128_f32[2] * v.x + y.lanes.m128_f32[2] * v.y + z.lanes.m128_f32[2] * v.z};
        return result;
    }
    CameraMatrix operator*(const CameraMatrix &other) const {
        CameraMatrix result;
        result.x = other.transform(x);
        result.y = other.transform(y);
        result.z = other.transform(z);
        return result;
    }
    PackedRow transform(PackedRow v) const {
        PackedRow a = x * v.splat<0>();
        PackedRow b = y * v.splat<1>();
        PackedRow c = z * v.splat<2>();
        PackedRow sum = a;
        sum += b;
        sum += c;
        return sum;
    }
};
extern const CameraMatrix NiMatrix3_IDENTITY;

struct FreeCameraState {
    unsigned char state[0x28];
    NiPoint3 translation;
    CameraVector2 rotation, upDown, leftThumbstick, rightThumbstick;
    short worldZDirection;
    bool runInput, lockToZPlane;
    void UpdateMovement();
};
static inline void wrapAngle(float &angle, float period) {
    if (period >= 0.0f) {
        if (angle > period)
            angle = fmodf(angle, period);
        else if (angle < 0.0f)
            angle = fmodf(angle, period) + period;
    }
}

// src: FreeCameraState layout and call from its update method
void FreeCameraState::UpdateMovement() {
    float speed = fFreeCameraTranslationSpeed_G.value.number;
    if (runInput)
        speed *= fFreeCameraRunSpeed_G.value.number;
    NiPoint3 movement;
    movement.z = upDown.x + upDown.y;
    CameraVector2 rotationVec;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->usingController) {
        movement.x = leftThumbstick.x;
        movement.y = leftThumbstick.y;
        rotationVec = CameraVector2(rightThumbstick.x, rightThumbstick.y);
    } else {
        movement.x = BSTSingletonSDMBase_pinstanceS_PlayerControls->left.x;
        movement.y = BSTSingletonSDMBase_pinstanceS_PlayerControls->left.y;
        rotationVec = BSTSingletonSDMBase_pinstanceS_PlayerControls->right;
    }
    float period = TWOPI_FreeCameraState;
    float sensitivity = appTimer_fRealTimeDelta * fFreeCameraRotationSpeed_G.value.number;
    rotationVec.scale(sensitivity);
    rotation.y += rotationVec.x;
    rotation.x -= rotationVec.y;
    wrapAngle(rotation.x, period);
    wrapAngle(rotation.y, period);

    movement *= speed;
    CameraMatrix yaw, pitch = NiMatrix3_IDENTITY;
    CameraMatrix headingRot = pitch;
    yaw.set(RotationMatrix::aroundZ(-rotation.y));
    if (!lockToZPlane) {
        headingRot.set(RotationMatrix::aroundX(-rotation.x));
        pitch = headingRot;
    }
    CameraMatrix view = pitch * yaw;
    NiPoint3 delta = view * movement;
    if (worldZDirection) {
        delta.z = worldZDirection * fFreeCameraTranslationSpeed_G.value.number;
        if (runInput)
            delta.z *= fFreeCameraRunSpeed_G.value.number;
    }
    translation += delta;
}
}   // namespace ns_FreeCameraState_UpdateMovement
