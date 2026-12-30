// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/NiQuaternion.h"

// @f4 0x141255fc0  game/ai/camera/TweenMenuCameraState.cpp:132
namespace ns_TweenMenuCameraState_SetCameraPosition {
// src: PC_PDB_2019 0x141255fc0

class NiMatrix3;

class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& akRotation) const;

    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

class NiMatrix3
{
public:
    float m_pEntry[3][3];
};

class TESCameraState
{
public:
    char m_auBase[0x28];
};

extern float fTweenCamRotAngle_uValue_str;
extern const float DEG_45_TweenMenuCameraState;

class TweenMenuCameraState : public TESCameraState
{
public:
    enum TWEEN_CAMERA_POSITION
    {
        kTween_None = 0,
        kTween_Left = 1,
        kTween_Right = 2,
        kTween_Up = 3,
        kTween_Down = 4,
        kTween_Initial = 5
    };

    void SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition);

    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

void TweenMenuCameraState::SetCameraPosition(TWEEN_CAMERA_POSITION aeNewPosition)
{
    switch (aeNewPosition)
    {
    case kTween_None:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Left:
        TargetAddedRot.x = -fTweenCamRotAngle_uValue_str;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Down:
        TargetAddedRot.x = fTweenCamRotAngle_uValue_str;
        TargetAddedRot.y = 0.0f;
        break;
    case kTween_Right:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = -fTweenCamRotAngle_uValue_str;
        break;
    case kTween_Up:
        TargetAddedRot.x = 0.0f;
        TargetAddedRot.y = fTweenCamRotAngle_uValue_str;
        break;
    case kTween_Initial:
    {
        NiMatrix3 initialRot;
        InitialRotation.ToRotation(initialRot);

        float fValue = initialRot.m_pEntry[2][0];
        float fAngle;
        if (fValue > -1.0f)
        {
            if (fValue < 1.0f)
                fAngle = asinf(fValue);
            else
                fAngle = 1.5707964f;
        }
        else
            fAngle = -1.5707964f;

        float fLimit = DEG_45_TweenMenuCameraState - fAngle;
        if (fAngle < fLimit)
            TargetAddedRot.x = -fLimit;
        else
            { __m128 vcopy = _mm_load_ss(&CurrentAddedRot.x); _mm_store_ss(&TargetAddedRot.x, vcopy); }
        TargetAddedRot.y = 0.0f;
        break;
    }
    }
}
}   // namespace ns_TweenMenuCameraState_SetCameraPosition

// @f4 0x141256120  game/ai/camera/TweenMenuCameraState.cpp:99
namespace ns_TweenMenuCameraState_UpdateInterpolation {
struct NiPoint2 {
  float x, y;
  NiPoint2 operator-(const NiPoint2 &b) const {
    NiPoint2 r = *this;
    r.x -= b.x;
    r.y -= b.y;
    return r;
  }
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
  float SqrLength() const { return x * x + y * y; }
  bool operator==(const NiPoint2 &b) const { return x == b.x && y == b.y; }
};
extern float appTimer_fRealTimeDelta, fTweenCamRotSpeed_uValue_str, fTweenCamRotClosingSpeed_uValue_str, fTweenCamZoomSpeed_uValue_str;

class TESCameraState {
public:
  void *vtbl;
  char stateData[0x20];
};

class TweenMenuCameraState : public TESCameraState {
public:
  NiQuaternion InitialRotation;
  float fInitialFOV;
  NiPoint2 CurrentAddedRot;
  NiPoint2 TargetAddedRot;
  float fCurrentAddedFOV;
  float fTargetAddedFOV;
  bool bEndingState;

protected:
  void UpdateInterpolation();
};

// src: PC_PDB_2019 0x141256120
void TweenMenuCameraState::UpdateInterpolation() {
  if (!(CurrentAddedRot == TargetAddedRot)) {
    NiPoint2 deltaVec = TargetAddedRot - CurrentAddedRot;
    NiPoint2 step = deltaVec * appTimer_fRealTimeDelta;
    float rate = bEndingState ? fTweenCamRotClosingSpeed_uValue_str : fTweenCamRotSpeed_uValue_str;
    step.x *= rate;
    step.y *= rate;
    if (step.SqrLength() > (TargetAddedRot - CurrentAddedRot).SqrLength())
      CurrentAddedRot = TargetAddedRot;
    else
      CurrentAddedRot += step;
  }
  if (fCurrentAddedFOV != fTargetAddedFOV) {
    float fovStep = fTweenCamZoomSpeed_uValue_str * appTimer_fRealTimeDelta;
    if (fabsf(fovStep) > fabsf(fTargetAddedFOV - fCurrentAddedFOV))
      fCurrentAddedFOV = fTargetAddedFOV;
    else if (fTargetAddedFOV < fCurrentAddedFOV)
      fCurrentAddedFOV -= fovStep;
    else
      fCurrentAddedFOV += fovStep;
  }
}
}   // namespace ns_TweenMenuCameraState_UpdateInterpolation
