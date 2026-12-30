// Functions of bsdevices/BSGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <math.h>
#include "types/BSGamepadDevice.h"
#include "types/ThumbstickDirectionHandler.h"

// @f4 0x141b2e020  bsdevices/BSGamepadDevice.cpp:184
namespace ns_ThumbstickDirectionHandler_HandleThumbstickEvent {
// src: PC_PDB_2019 0x141b2e020

enum DIRECTION_VAL {
    DIRECTION_NONE = 0,
    DIRECTION_UP = 1,
    DIRECTION_RIGHT = 2,
    DIRECTION_DOWN = 3,
    DIRECTION_LEFT = 4
};

struct NiPoint2 {
    float x;
    float y;

    void Unitize() {
        float fInvLen = 1.0f / sqrtf(x * x + y * y);
        x *= fInvLen;
        y *= fInvLen;
    }
};

struct ThumbstickDirectionHandler {
    void HandleThumbstickEvent(float afPollDelta, float afX, float afY, DIRECTION_VAL& arPrevDir, DIRECTION_VAL& arCurrDir);

protected:
    bool ShouldSendRepeatEvent(float afHeldTime);

public:
    float fRepeatTimer;
    float fLongRepeatRate;
    float fShortRepeatRate;
    DIRECTION_VAL eLastPressedDir;
    unsigned int uiNumRepeats;
    float fHeldTime;
    bool bRepeat;
    bool bDebounce;
};

extern SettingT<INISettingCollection> fDirectionalDeadzone;
extern NiPoint2 BSTPoint2_float_BSTPointDefaultOps_float_ZERO;

void ThumbstickDirectionHandler::HandleThumbstickEvent(float afPollDelta, float afX, float afY, DIRECTION_VAL& arPrevDir, DIRECTION_VAL& arCurrDir) {
    NiPoint2 pt = { afX, afY };
    if (!bDebounce) {
        if (fabsf(pt.x) < fDirectionalDeadzone.uValue.f) {
            pt.x = 0.0f;
        }
        if (fabsf(pt.y) < fDirectionalDeadzone.uValue.f) {
            pt.y = 0.0f;
        }

        DIRECTION_VAL eDir;
        if (pt.x == BSTPoint2_float_BSTPointDefaultOps_float_ZERO.x && pt.y == BSTPoint2_float_BSTPointDefaultOps_float_ZERO.y) {
            fRepeatTimer = fLongRepeatRate;
            eDir = DIRECTION_NONE;
            uiNumRepeats = 0;
            fHeldTime = 0.0f;
        } else {
            pt.Unitize();
            // Partition unit circle at +/-45 degrees (sqrt(2)/2) into cardinal directions.
            if (fabsf(pt.x) < 0.70710677f) {
                eDir = (pt.y < 0.0f) ? DIRECTION_DOWN : DIRECTION_UP;
            } else {
                eDir = (pt.x < 0.0f) ? DIRECTION_LEFT : DIRECTION_RIGHT;
            }
        }

        arPrevDir = eLastPressedDir;
        arCurrDir = eDir;
        eLastPressedDir = eDir;
        if (eDir != DIRECTION_NONE) {
            fHeldTime += afPollDelta;
            if (ShouldSendRepeatEvent(fHeldTime)) {
                arPrevDir = DIRECTION_NONE;
            }
        }
    } else if (pt.x == BSTPoint2_float_BSTPointDefaultOps_float_ZERO.x && pt.y == BSTPoint2_float_BSTPointDefaultOps_float_ZERO.y) {
        fRepeatTimer = fLongRepeatRate;
        eLastPressedDir = DIRECTION_NONE;
        uiNumRepeats = 0;
        bDebounce = false;
        fHeldTime = 0.0f;
    }
}
}   // namespace ns_ThumbstickDirectionHandler_HandleThumbstickEvent

// @f4 0x141b2e160  bsdevices/BSGamepadDevice.cpp:245
extern uint32_t uRepeatsUntilShort_uValue_str;
extern float real_3f800000;


bool ThumbstickDirectionHandler::ShouldSendRepeatEvent(float threshold)
{
    float current = fRepeatTimer;
    if (threshold > current)
    {
        float factor;
        if (uRepeatsUntilShort_uValue_str > 0)
        {
            ++uiNumRepeats;
            float ratio = (float)uiNumRepeats / (float)uRepeatsUntilShort_uValue_str;
            factor = ratio < real_3f800000 ? ratio : real_3f800000;
        }
        else
        {
            factor = real_3f800000;
        }
        fRepeatTimer = (fShortRepeatRate - fLongRepeatRate) * factor + fLongRepeatRate + current;
        return true;
    }
    return false;
}

// @f4 0x141b2e400  bsdevices/BSGamepadDevice.cpp:103
namespace ns_BSGamepadDevice_ProcessThumbstickValue {
// src: PC_PDB_2019 0x141b2e400

extern const float real_3f800000;

// Limits a value to [low, high].
inline float Clamp(float value, float low, float high)
{
    if (value > low) {
        if (value >= high)
            return high;
    } else {
        value = low;
    }
    return value;
}

class BSInputDevice {
public:
    virtual void Initialize(); virtual void Poll(); virtual void Shutdown(); virtual void IsConnected();
    virtual void V04(); virtual void ClearInputState(); virtual void SetVibration(); virtual void SetDirectionRepeatRates();
    virtual void RestoreDirectionRepeatRates(); virtual void SetDeviceLight(); virtual void ResetDeviceLight(); virtual void IsRemoteController();
    // Converts raw stick values into the -1..1 range.
    virtual void NormalizeThumbstick(int aiXHardware, int aiYHardware, float& arfX, float& arfY);

    uint8_t unk08[0x70 - 0x08];
};

class BSGamepadDevice : public BSInputDevice {
protected:
    void ProcessThumbstickValue(int aiXHardware, int aiYHardware, float afMinDeadzone, float afMaxDeadzone,
                                float& arfXOut, float& arfYOut);

    uint8_t LTDirectionHandler[0x8c - 0x70];
    uint8_t RTDirectionHandler[0xa8 - 0x8c];
    int iForceGamepadID;
    bool bConnected;
    bool bListeningForInput;
};

// Reads the stick from the hardware and applies the dead zones.
void BSGamepadDevice::ProcessThumbstickValue(int aiXHardware, int aiYHardware, float afMinDeadzone,
                                             float afMaxDeadzone, float& arfXOut, float& arfYOut)
{
    float fxNorm = 0.0f;
    float fyNorm = 0.0f;
    NormalizeThumbstick(aiXHardware, aiYHardware, fxNorm, fyNorm);
    float fLength = sqrtf(fxNorm * fxNorm + fyNorm * fyNorm);
    float fScale = 0.0f;
    if (fLength > 0.0f) {
        float fRatio = (fLength - afMinDeadzone) / (afMaxDeadzone - afMinDeadzone);
        fScale = Clamp(fRatio, 0.0f, real_3f800000) / fLength;
    }
    arfXOut = fScale * fxNorm;
    arfYOut = fScale * fyNorm;
}
}   // namespace ns_BSGamepadDevice_ProcessThumbstickValue

// @f4 0x141b2e4d0  bsdevices/BSGamepadDevice.cpp:117
template<class T> inline T Min(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Max(const T& a, const T& b) { return a > b ? a : b; }


// src: PC_PDB_2019 0x141b2e4d0
void BSGamepadDevice::ProcessThumbstickValueNormalized(float afXNormalized, float afYNormalized,
    float afMinDeadzone, float afMaxDeadzone, float& arfXOut, float& arfYOut)
{
    float scale = 0.0f;
    const float magnitude = sqrtf(afXNormalized * afXNormalized + afYNormalized * afYNormalized);
    if (magnitude > 0.0f)
    {
        const float t = (magnitude - afMinDeadzone) / (afMaxDeadzone - afMinDeadzone);
        scale = Min(Max(t, 0.0f), 1.0f) / magnitude;
    }
    arfXOut = scale * afXNormalized;
    arfYOut = scale * afYNormalized;
}

// @f4 0x141b2e560  bsdevices/BSGamepadDevice.cpp:132
extern "C" float real_437f0000;

float BSGamepadDevice_NormalizeTriggerValue(uint64_t self,int aiValue,float afDeadZoneThreshold)
{
  afDeadZoneThreshold = afDeadZoneThreshold * real_437f0000;
  if (((float)aiValue >= afDeadZoneThreshold) && (afDeadZoneThreshold != real_437f0000)) {
    return ((float)aiValue - afDeadZoneThreshold) / (real_437f0000 - afDeadZoneThreshold);
  }
  return 0.0;
}
