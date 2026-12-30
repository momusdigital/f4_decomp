// Functions of bshavok/bhkBipedOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "enums/SHAPE_TYPES.h"

// @f4 0x141dd5da0  bshavok/bhkBipedOrientationController.cpp:27
// SetSizeImpl: bhkBipedOrientationController, virtual slot 1 (src: RTTI).
// Stand-in types: only the fields this function uses are named.

extern "C" void bhkCharacterController_SetShapeType(void* object, int32_t state);

struct StatePrefix {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
};

struct OrientationState {
    StatePrefix prefix;
    int32_t unk350;
    int32_t unk354;
    int32_t unk358;
    int32_t unk35c;
    int32_t unk360;
    int32_t unk364;
    int32_t unk368;
    int32_t unk36c;
    float minValue;
    float scale;
    float cachedValue;
    int32_t unk37c;
    int32_t unk380;
};

class bhkBipedOrientationController {
public:
    void SetSizeImpl(OrientationState* state, float value);
};

void bhkBipedOrientationController::SetSizeImpl(OrientationState* arCharCon, float afSize)
{
    float limit = arCharCon->scale * 0.5f;
    if (afSize >= limit)
        afSize = limit;
    if (!(afSize > 0.0f))
        afSize = arCharCon->minValue;
    if (afSize != arCharCon->cachedValue) {
        if (arCharCon->unk358 == 2) {
            arCharCon->unk358 = arCharCon->unk354;
            bhkCharacterController_SetShapeType(arCharCon, ST_CAPSULE);
        }
        arCharCon->cachedValue = afSize;
        arCharCon->unk380 = 2;
    }
}

// @f4 0x141dd5f50  bshavok/bhkBipedOrientationController.cpp:79
struct RotationMatrix
{
    __m128 columns[4];
};

struct bhkCharacterController
{
    typedef void (*GetRotation)(bhkCharacterController*, RotationMatrix*);

    GetRotation* dispatch;
    uint8_t inheritedState[0x1d8];
    __m128 direction;
    uint8_t motionState[0x110];
    uint32_t iFlags;
    uint8_t angularState[0x30];
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
};

extern float bhkCharacterController_fMaxSlopeDefaultS;
extern const __m128 hkVector4fComparison_maskToComparison_4_bhkBipedOrientationController;
extern const __m128 hkVector4fComparison_maskToComparison_8_bhkBipedOrientationController;

void hkVector4f_setRotatedInverseDir_hkMatrix3f(__m128* result, const RotationMatrix* rotation, const __m128* direction);

inline float ProjectAxis(__m128 direction, __m128 axisMask)
{
    __m128 masked = _mm_and_ps(axisMask, direction);
    __m128 halves = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    return _mm_cvtss_f32(_mm_or_ps(_mm_shuffle_ps(halves, halves, 0xb1), halves));
}

inline float ClampAngle(float angle, float limit)
{
    const float lowerLimit = -limit;
    if (angle > limit)
        angle = limit;
    else if (!(angle >= lowerLimit))
        angle = lowerLimit;
    return angle;
}

void bhkBipedOrientationController_CalculatePitchAndRollImpl(bhkBipedOrientationController* cameraController, bhkCharacterController* arCharCon)
{
    RotationMatrix transf;
    arCharCon->dispatch[0x1b8 / sizeof(bhkCharacterController::GetRotation)](arCharCon, &transf);
    __m128 rotDir;
    hkVector4f_setRotatedInverseDir_hkMatrix3f(&rotDir, &transf, &arCharCon->direction);

    const uint32_t flags = arCharCon->iFlags;
    const bool holdAngles = static_cast<uint8_t>(flags >> 17) & 1;
    const float maximumDegrees = bhkCharacterController_fMaxSlopeDefaultS;
    const __m128 aimDirection = _mm_load_ps(rotDir.m128_f32);
    const float limit = maximumDegrees * 0.0174532924f;

    if (static_cast<uint8_t>(flags >> 26) & 1)
    {
        float target = ClampAngle(ProjectAxis(aimDirection, hkVector4fComparison_maskToComparison_4_bhkBipedOrientationController) * -1.0f, limit);
        float difference = target - arCharCon->fRollAngle;
        if (difference != 0.0f)
            arCharCon->fRollAngle = difference * arCharCon->fPitchMult + arCharCon->fRollAngle;
    }
    else if (!holdAngles && arCharCon->fRollAngle != 0.0f)
    {
        arCharCon->fRollAngle -= arCharCon->fRollAngle * arCharCon->fPitchMult;
    }

    if (static_cast<uint8_t>(flags >> 25) & 1)
    {
        float target = ClampAngle(ProjectAxis(aimDirection, hkVector4fComparison_maskToComparison_8_bhkBipedOrientationController), limit);
        float difference = target - arCharCon->fPitchAngle;
        if (difference != 0.0f)
            arCharCon->fPitchAngle = difference * arCharCon->fPitchMult + arCharCon->fPitchAngle;
    }
    else if (!holdAngles && arCharCon->fPitchAngle != 0.0f)
    {
        arCharCon->fPitchAngle -= arCharCon->fPitchAngle * arCharCon->fPitchMult;
    }
}
