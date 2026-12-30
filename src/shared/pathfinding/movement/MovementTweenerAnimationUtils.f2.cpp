// Functions of shared/pathfinding/movement/MovementTweenerAnimationUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "BSScrapArray.h"
#include <math.h>
#include "shared/NiQuaternion.h"

// @f4 0x140285c90  shared/pathfinding/movement/MovementTweenerAnimationUtils.cpp:38
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

template<class T> class BSScrapArray;
namespace AnimationSystemUtils {
    struct UtilsClipData;
}
extern bool AnimationSystemUtils_SumAnimationDataToTime(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData,
                          float afTime, NiPoint3 &arTranslate, NiQuaternion &arRotation);
extern void NiQuaternion_ToRotation(const NiQuaternion *self, NiMatrix3 &rot);

static inline void WrapAngle(float &angle) {
    const float pi = 3.14159265358979323846f;
    const float lower = -pi;
    const float period = 2.0f * pi;
    if (angle > pi)
        angle = fmodf(angle - lower, period) - pi;
    else if (angle < lower)
        angle = fmodf(angle - lower, period) + pi;
}

// src: PC_PDB_2019 0x140285c90
bool GetAnimationAverageRotationSpeed(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData,
                                      const NiPoint3 &arFullRotation, float afDuration,
                                      NiPoint3 &arOutAverageRotationSpeed) {
    float interval = afDuration * 0.5f;
    NiPoint3 ignorePoint3;
    NiQuaternion qmidRot;
    if (interval > 0.0f && AnimationSystemUtils_SumAnimationDataToTime(arClipData, interval, ignorePoint3, qmidRot)) {
        NiMatrix3 midRot;
        NiQuaternion_ToRotation(&qmidRot, midRot);
        NiPoint3 midRotEuler;
        midRot.ToEulerAnglesZXY(midRotEuler.z, midRotEuler.x, midRotEuler.y);

        NiPoint3 first = midRotEuler;
        WrapAngle(first.x);
        WrapAngle(first.y);
        WrapAngle(first.z);
        first *= 1.0f / interval;

        NiPoint3 second = arFullRotation;
        second -= midRotEuler;
        WrapAngle(second.x);
        WrapAngle(second.y);
        WrapAngle(second.z);
        second *= 1.0f / interval;

        // Q14: Sum X before averaging the components.
        second.x += first.x;
        arOutAverageRotationSpeed = NiPoint3(
            second.x * 0.5f,
            (first.y + second.y) * 0.5f,
            (first.z + second.z) * 0.5f);
        return true;
    }
    return false;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
