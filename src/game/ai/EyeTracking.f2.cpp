// Functions of game/ai/EyeTracking in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "BSNonReentrantSpinLock.h"
#include <math.h>
#include "BSFaceGenAnimationData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiObjectNET.h"
#include "NiPoint3.h"
#include "types/BSShaderProperty.h"
#include "types/BSShaderMaterial.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSEffectShaderData.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSRenderPass.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticleSystem.h"
#include "types/NiParticles.h"
#include "types/NiProperty.h"
#include "types/NiRTTI.h"
#include "types/NiShadeProperty.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "NiAVObject.h"

// @f4 0x1409bdf80  game/ai/EyeTracking.cpp:122
namespace ns_GetSinAndReciprocalFromSetting {
extern "C" float sinf_2(float x);
extern "C" float DEG_TO_RAD_EyeTracking;
extern "C" float real_3f800000;

extern "C" void GetSinAndReciprocalFromSetting(void* arSetting, float* apValue, float* apRecip)
{
    float angle = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(arSetting) + 8);
    float s = sinf_2(DEG_TO_RAD_EyeTracking * angle);
    *apValue = s;
    float csc = 0.0f;
    if (s != 0.0f) {
        csc = real_3f800000 / s;
    }
    *apRecip = csc;
}
}   // namespace ns_GetSinAndReciprocalFromSetting

// @f4 0x1409bdfd0  game/ai/EyeTracking.cpp:129
extern "C" float sinf_2(float x);

extern "C" float DEG_TO_RAD_EyeTracking;
extern "C" float fSinEyeUpMaximumAngle;
extern "C" float real_3f800000;
extern "C" float fSinEyeUpMaximumAngleRecip;

extern "C" void UpdateEyeUpMaximumAngleConstants(void* self)
{
    float angle = DEG_TO_RAD_EyeTracking * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 8);
    float s = sinf_2(angle);
    fSinEyeUpMaximumAngle = s;
    if (s != 0.0f) {
        fSinEyeUpMaximumAngleRecip = real_3f800000 / s;
    } else {
        fSinEyeUpMaximumAngleRecip = 0.0f;
    }
}

// @f4 0x1409be030  game/ai/EyeTracking.cpp:134
namespace ns_UpdateEyeDownMaximumAngleConstants {
extern "C" float sinf_2(float x);

extern "C" float DEG_TO_RAD_EyeTracking;
extern "C" float fSinEyeDownMaximumAngle;
extern "C" float real_3f800000;
extern "C" float fSinEyeDownMaximumAngleRecip;

extern "C" void UpdateEyeDownMaximumAngleConstants(void* arSetting)
{
    float angle = DEG_TO_RAD_EyeTracking * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(arSetting) + 8);
    float s = sinf_2(angle);
    fSinEyeDownMaximumAngle = s;
    if (s != 0.0f) {
        fSinEyeDownMaximumAngleRecip = real_3f800000 / s;
    } else {
        fSinEyeDownMaximumAngleRecip = 0.0f;
    }
}
}   // namespace ns_UpdateEyeDownMaximumAngleConstants

// @f4 0x1409be090  game/ai/EyeTracking.cpp:139
namespace ns_UpdateEyeLeftRightMaximumAngleConstants {
extern "C" float sinf_2(float x);

extern "C" float DEG_TO_RAD_EyeTracking;
extern "C" float fSinEyeLeftRightMaximumAngle;
extern "C" float real_3f800000;
extern "C" float fSinEyeLeftRightMaximumAngleRecip;

extern "C" void UpdateEyeLeftRightMaximumAngleConstants(void* arSetting)
{
    float angle = DEG_TO_RAD_EyeTracking * *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(arSetting) + 8);
    float s = sinf_2(angle);
    fSinEyeLeftRightMaximumAngle = s;
    if (s != 0.0f) {
        fSinEyeLeftRightMaximumAngleRecip = real_3f800000 / s;
    } else {
        fSinEyeLeftRightMaximumAngleRecip = 0.0f;
    }
}
}   // namespace ns_UpdateEyeLeftRightMaximumAngleConstants

// @f4 0x1409be130  game/ai/EyeTracking.cpp:154
namespace ns_UpdateMinTimeOnTargetBeforeSaccade {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnTargetBeforeSaccade;
extern float fRandomFromTargetTransitionTimesA[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnTargetBeforeSaccadeConstants(const Setting& arSetting)
{
    const float first = arSetting.uValue.f;
    const float step = (fEyeMaxTimeOnTargetBeforeSaccade.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = fRandomFromTargetTransitionTimesA;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateMinTimeOnTargetBeforeSaccade

// @f4 0x1409be180  game/ai/EyeTracking.cpp:159
namespace ns_UpdateMaxTimeOnTargetBeforeSaccade {
extern SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade;
extern float fRandomFromTargetTransitionTimesA[32];    // times on the target before a saccade, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnTargetBeforeSaccade, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnTargetBeforeSaccadeConstants(const Setting& arSetting)
{
    const float first = fEyeMinTimeOnTargetBeforeSaccade.uValue.f;
    const float step = (arSetting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = fRandomFromTargetTransitionTimesA;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateMaxTimeOnTargetBeforeSaccade

// @f4 0x1409be1d0  game/ai/EyeTracking.cpp:164
namespace ns_UpdateMinTimeOnSaccadeBeforeTransition {
extern SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition;
extern float fRandomFromSaccadeTransitionTimesA[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMinTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMinTimeOnSaccadeBeforeTransitionConstants(const Setting& arSetting)
{
    const float first = arSetting.uValue.f;
    const float step = (fEyeMaxTimeOnSaccadeBeforeTransition.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = fRandomFromSaccadeTransitionTimesA;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateMinTimeOnSaccadeBeforeTransition

// @f4 0x1409be220  game/ai/EyeTracking.cpp:169
namespace ns_UpdateMaxTimeOnSaccadeBeforeTransition {
extern SettingT<GameSettingCollection> fEyeMinTimeOnSaccadeBeforeTransition;
extern float fRandomFromSaccadeTransitionTimesA[32];    // times on a saccade before the transition, from shortest to longest

// src: reasoned name (the handler installed for the setting fEyeMaxTimeOnSaccadeBeforeTransition, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeMaxTimeOnSaccadeBeforeTransitionConstants(const Setting& arSetting)
{
    const float first = fEyeMinTimeOnSaccadeBeforeTransition.uValue.f;
    const float step = (arSetting.uValue.f - first) / 31.0f;
    float value = first;
    float* entry = fRandomFromSaccadeTransitionTimesA;
    for (uint32_t index = 0; index < 32; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateMaxTimeOnSaccadeBeforeTransition

// @f4 0x1409be270  game/ai/EyeTracking.cpp:174
namespace ns_UpdateLeftRightEyeSaccadePositions {
extern float fRandomLeftRightPositionsA[16];    // sideways offsets of a saccade, from smallest to largest

// src: reasoned name (the handler installed for the setting fEyeLeftRightMaximumSaccadeCoordOffset, as UpdateEyeDownMaximumAngleConstants is for its own)
void UpdateEyeLeftRightMaximumSaccadeCoordOffsetConstants(const Setting& arSetting)
{
    const float first = arSetting.uValue.f / 15.0f;
    const float step = (arSetting.uValue.f - first) / 15.0f;
    float value = first;
    float* entry = fRandomLeftRightPositionsA;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateLeftRightEyeSaccadePositions

// @f4 0x1409be2c0  game/ai/EyeTracking.cpp:179
namespace ns_UpdateUpDownEyeSaccadePositions {
extern SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset;
extern SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset;
extern float fRandomUpDownPositionsA[16];    // vertical offsets of a saccade, from lowest to highest

// src: reasoned name (the handler installed for both fEyeUpMaximumSaccadeCoordOffset and fEyeDownMaximumSaccadeCoordOffset)
void UpdateEyeUpDownMaximumSaccadeCoordOffsetConstants(const Setting&)
{
    const float step = (fEyeUpMaximumSaccadeCoordOffset.uValue.f - fEyeDownMaximumSaccadeCoordOffset.uValue.f) / 15.0f;
    float value = fEyeDownMaximumSaccadeCoordOffset.uValue.f;
    float* entry = fRandomUpDownPositionsA;
    for (uint32_t index = 0; index < 16; ++index) {
        *entry++ = value;
        value += step;
    }
}
}   // namespace ns_UpdateUpDownEyeSaccadePositions

// @f4 0x1409becb0  game/ai/EyeTracking.cpp:266
// src: PC_PDB_2019 0x1409becb0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
// src: PDB 1.10.155 (the global)
extern SettingT<GameSettingCollection> fEyeUpDownOffsetAtNeutralTexCoords;

extern unsigned int BSShaderManager_St_uiTextureTransformCurrentBuffer;   // BSShaderManager::St.uiTextureTransformCurrentBuffer (src: PDB 1.10.155)
extern float NiPoint2_ZERO;   // NiPoint2::ZERO.x (src: PDB 1.10.155)
extern float NiPoint2_ZERO_y;   // NiPoint2::ZERO.y (src: PDB 1.10.155)




// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
class BSShaderAccumulator;
class NiLight;
class NiTexture;
class bhkBlendCollisionObject;   // no PDB type record: the class key is not known
class bhkLimitedHingeConstraint;   // no PDB type record: the class key is not known
class bhkNiCollisionObject;   // no PDB type record: the class key is not known
class bhkRigidBody;   // no PDB type record: the class key is not known





// src: PC_PDB_2019 0x1409c0fd0 (method and parameter name)
inline void BSShaderProperty::SetTexCoordOffset(const NiPoint2& aOffset)
{
    if (NiPoint2_ZERO == pMaterial->kTexCoordOffset[0].x &&
        NiPoint2_ZERO_y == pMaterial->kTexCoordOffset[0].y &&
        NiPoint2_ZERO == pMaterial->kTexCoordOffset[1].x &&
        NiPoint2_ZERO_y == pMaterial->kTexCoordOffset[1].y &&
        (aOffset.x != NiPoint2_ZERO || aOffset.y != NiPoint2_ZERO_y))
    {
        iLastRenderPassState = 0x7fffffff;
    }
    pMaterial->kTexCoordOffset[0] = aOffset;
    pMaterial->kTexCoordOffset[1] = aOffset;
}

namespace
{
    void UpdateCurrentToAllowed(BSShaderProperty** apShaderPropertiesA, float* apYCoordsA, NiPoint2* apMaxDistancesA, const NiPoint2* apTargetTexCoordsA, bool* apHitTargetA, unsigned int auiNumToUpdate)
    {
        for (unsigned int uiIndex = 0; uiIndex < auiNumToUpdate; ++uiIndex)
        {
            NiPoint2 val = apShaderPropertiesA[uiIndex]->pMaterial->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer];
            float fDeltaX = apTargetTexCoordsA[uiIndex].x - val.x;  // Q14: float delta x, kept for the bytes (the PDB lists no such local)
            float fDeltaY = fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y - val.y;  // Q14: float delta y, kept for the bytes (the PDB lists no such local)
            float fAbsDeltaX = fabsf(fDeltaX);
            float fAbsDeltaY = fabsf(fDeltaY);  // Q14: float fabs(delta y), kept for the bytes (the PDB lists no such local)
            if (fAbsDeltaX <= apMaxDistancesA[uiIndex].x && fAbsDeltaY <= apMaxDistancesA[uiIndex].y)
            {
                NiPoint2 offsetPoint(apTargetTexCoordsA[uiIndex].x, fEyeUpDownOffsetAtNeutralTexCoords.uValue.f + apTargetTexCoordsA[uiIndex].y);  // Q14: the inside point passed to SetTexCoordOffset, kept for the bytes (the PDB lists no such local)
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(offsetPoint);
                apYCoordsA[uiIndex] = offsetPoint.y;
                apHitTargetA[uiIndex] = true;
            }
            else
            {
                float fScaleX = apMaxDistancesA[uiIndex].x / fAbsDeltaX;
                float fScaleY = apMaxDistancesA[uiIndex].y / fAbsDeltaY;
                float fScale = fScaleX < fScaleY ? fScaleX : fScaleY;  // Q14: float clamp scale, kept for the bytes (the PDB lists no such local)
                NiPoint2 clamped;  // Q14: the clamped point, kept for the bytes (the PDB lists no such local)
                clamped.y = val.y + fScale * fDeltaY;
                clamped.x = val.x + fScale * fDeltaX;
                apShaderPropertiesA[uiIndex]->SetTexCoordOffset(clamped);
                apYCoordsA[uiIndex] = clamped.y;
                apHitTargetA[uiIndex] = false;
            }
        }
    }
}

// @f4 0x1409beee0  game/ai/EyeTracking.cpp:299
namespace ns_GenerateSmallSaccade {
extern uint32_t BSRandom_UnsignedInt();
extern float fRandomLeftRightPositionsA[16];
extern float fRandomUpDownPositionsA[16];
extern float fEyeLeftRightMaximumSaccadeCoordOffset_uValue_str;
extern float fEyeDownMaximumSaccadeCoordOffset_uValue_str;
extern float fEyeUpMaximumSaccadeCoordOffset_uValue_str;


// src: reasoned (computes next eye saccade coordinate using fEyeLeftRightMaximumSaccadeCoordOffset,
// fEyeDownMaximumSaccadeCoordOffset, and fEyeUpMaximumSaccadeCoordOffset)
void ComputeEyeSaccadeCoord(const NiPoint2& currentCoord, NiPoint2& apSaccadeTarget) {
    NiPoint2 result;
    result.x = fRandomLeftRightPositionsA[BSRandom_UnsignedInt() % 16];
    result.y = fRandomUpDownPositionsA[BSRandom_UnsignedInt() % 16];

    if (fabsf(currentCoord.x) > fEyeLeftRightMaximumSaccadeCoordOffset_uValue_str) {
        if (currentCoord.x > 0.0f) {
            result.x = currentCoord.x - result.x;
        } else {
            result.x += currentCoord.x;
        }
    } else {
        if (BSRandom_UnsignedInt() >= 0x7FFFFFFFu) {
            result.x = -result.x;
        }
        result.x += currentCoord.x;
    }

    if (currentCoord.y < fEyeDownMaximumSaccadeCoordOffset_uValue_str) {
        if (result.y > 0.0f) {
            result.y += currentCoord.y;
        } else {
            result.y = currentCoord.y - result.y;
        }
    } else if (currentCoord.y > fEyeUpMaximumSaccadeCoordOffset_uValue_str) {
        if (result.y > 0.0f) {
            result.y = currentCoord.y - result.y;
        } else {
            result.y += currentCoord.y;
        }
    } else {
        result.y += currentCoord.y;
    }

    apSaccadeTarget = result;
}
}   // namespace ns_GenerateSmallSaccade

// @f4 0x1409beff0  game/ai/EyeTracking.cpp:329
namespace ns_UpdateExtentsDiscomfort {
// Eye texture coordinate limits and the timers of the discomfort state.  src: PDB 1.10.155
extern float fEyeLeftRightMaximumTexCoordOffset_uValue_str;   // fEyeLeftRightMaximumTexCoordOffset
extern float fEyeDownMaximumTexCoordOffset_uValue_str;   // fEyeDownMaximumTexCoordOffset
extern float fEyeUpMaximumTexCoordOffset_uValue_str;   // fEyeUpMaximumTexCoordOffset
extern float fEyeUpDownOffsetAtNeutralTexCoords_uValue_str;   // fEyeUpDownOffsetAtNeutralTexCoords
extern float fEyeTrackTimeToDiscomfort_uValue_str;   // fEyeTrackTimeToDiscomfort
extern float fEyeTrackTimeToRestAfterDiscomfort_uValue_str;   // fEyeTrackTimeToRestAfterDiscomfort


namespace
{
// Grows the time-at-extents timer of every tracked eye that reached the target
// extents, sets the discomfort bit once the eye stayed at the left/right/down/up
// limit for the discomfort time, and clears it again after the eye rested in the
// neutral position for the rest time.  src: PDB 1.10.155
void UpdateExtentsDiscomfort(const NiPoint2* apTargetTexCoordsA, const bool* apReachedTargetA, float afTime,
                             unsigned short* apEyeTrackingStateA, float* apTimeAtExtentsA,
                             unsigned int auicurrentNumberTracking)
{
    if (auicurrentNumberTracking == 0)
        return;

    float* pTimeAtExtents = apTimeAtExtentsA;
    const float* pEyeCoordY = &apTargetTexCoordsA->y;
    unsigned __int64 remaining = auicurrentNumberTracking;
    do
    {
        if (*apReachedTargetA)
        {
            if ((*apEyeTrackingStateA & 0x200) == 0)
            {
                if (fabsf(*(pEyeCoordY - 1)) == fEyeLeftRightMaximumTexCoordOffset_uValue_str || *pEyeCoordY == fEyeDownMaximumTexCoordOffset_uValue_str
                    || *pEyeCoordY == fEyeUpMaximumTexCoordOffset_uValue_str)
                {
                    float timeAtExtents = afTime + *pTimeAtExtents;
                    if (timeAtExtents >= fEyeTrackTimeToDiscomfort_uValue_str)
                    {
                        *apEyeTrackingStateA |= 0x200;
                        *pTimeAtExtents = 0.0f;
                    }
                    else
                    {
                        *pTimeAtExtents = timeAtExtents;
                    }
                }
                else
                {
                    *pTimeAtExtents = 0.0f;
                }
            }
            else if (*(pEyeCoordY - 1) == 0.0f && fEyeUpDownOffsetAtNeutralTexCoords_uValue_str == *pEyeCoordY)
            {
                float timeAtExtents = afTime + *pTimeAtExtents;
                if (timeAtExtents >= fEyeTrackTimeToRestAfterDiscomfort_uValue_str)
                {
                    *pTimeAtExtents = 0.0f;
                    *apEyeTrackingStateA &= ~0x200;
                }
                else
                {
                    *pTimeAtExtents = timeAtExtents;
                }
            }
        }
        else
        {
            *pTimeAtExtents = 0.0f;
        }

        ++apReachedTargetA;
        pEyeCoordY += 2;
        ++apEyeTrackingStateA;
        ++pTimeAtExtents;
    } while (--remaining != 0);
}
} // namespace
}   // namespace ns_UpdateExtentsDiscomfort

// @f4 0x1409bf0e0  game/ai/EyeTracking.cpp:381
namespace ns_UpdateState {


class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

// Multiplies a row vector by the matrix.
inline NiPoint3 operator*(const NiPoint3& arPoint, const NiMatrix3& arMatrix) {
    return NiPoint3(arPoint.x * arMatrix.m_pEntry[0][0] + arPoint.y * arMatrix.m_pEntry[1][0] +
                        arPoint.z * arMatrix.m_pEntry[2][0],
                    arPoint.x * arMatrix.m_pEntry[0][1] + arPoint.y * arMatrix.m_pEntry[1][1] +
                        arPoint.z * arMatrix.m_pEntry[2][1],
                    arPoint.x * arMatrix.m_pEntry[0][2] + arPoint.y * arMatrix.m_pEntry[1][2] +
                        arPoint.z * arMatrix.m_pEntry[2][2]);
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The per-face UV data of a head part.
class EyeUVData {
public:
    uint8_t pad00[0xC];
    NiPoint2 kUVA[1];
};

class EyeGeometry {
public:
    uint8_t pad00[0x58];
    EyeUVData* pUVData;
};

class NiAVObject {
public:
    uint8_t pad00[0x70];
    NiTransform m_kWorld;
    uint8_t padB0[0x88];
    EyeGeometry* pGeometry;
};

// The eye controller of one tracked actor.
class EyeTrackingTarget {
public:
    uint8_t pad000[0x2A8];
    int32_t iLockCount;
    float fLockTime;
};

namespace BSRandom {
uint32_t UnsignedInt();
}

void ComputeEyeSaccadeCoord(const NiPoint2& arTarget, NiPoint2& arSaccade);

// The saccade targets in eye space and in world space.
extern NiPoint2 SaccadeTargets[];
extern NiPoint3 WorldSaccadeTargets[];
// The eye and head nodes of the tracked actors.
extern NiAVObject* EyeRotationParents[];
extern NiAVObject* EyesTracking[];
extern EyeTrackingTarget* FaceAnimationDatas[];
// The current UV set.
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
// Random state durations.
extern float fRandomFromSaccadeTransitionTimesA[32];
extern float fRandomFromTargetTransitionTimesA[32];
// NiPoint3::ZERO
extern const NiPoint3 NiPoint3_ZERO;
// Eye-tracking tuning constants.
extern const float fEyeProjectionDistance_uValue_str;
extern const float fEyeForceBlinkMaxTime_uValue_str;
extern const float fEyeForceBlinkMinTexCoordOffset_uValue_str;
extern const float fEyeUpDownOffsetAtNeutralTexCoords_uValue_str;

// src: PC_PDB_2019 0x1409bf0e0
// Steps the eye-saccade state machine of every tracked actor.
void UpdateState(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA, uint16_t* apCurrentStateA,
                   float* apTransitionTimesA, NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                   uint32_t auiNumToUpdate) {
    uint8_t transitionsFromReachedSaccade[4] = {0x80, 0x20, 0x80, 0x80};
    uint16_t pnewStatesA[30];
    memcpy_s(pnewStatesA, sizeof(pnewStatesA), apCurrentStateA, sizeof(pnewStatesA));
    for (uint32_t i = 0; i < auiNumToUpdate; ++i) {
        if (apCurrentStateA[i] & 0x400) {
            continue;
        }
        switch (apCurrentStateA[i] & 0xF0) {
        case 0x10: {
            WorldSaccadeTargets[i] = NiPoint3_ZERO;
            EyeTrackingTarget* pTarget = FaceAnimationDatas[i];
            if (pTarget->iLockCount == 0 && pTarget->fLockTime <= fEyeForceBlinkMaxTime_uValue_str) {
                NiPoint2 uvPos = EyesTracking[i]->pGeometry->pUVData->kUVA[BSShaderManager_St_uiTextureTransformCurrentBuffer];
                if (fabsf(apCurrentTargetsA[i].x - uvPos.x) >= fEyeForceBlinkMinTexCoordOffset_uValue_str ||
                    fabsf(fEyeUpDownOffsetAtNeutralTexCoords_uValue_str + apCurrentTargetsA[i].y - uvPos.y) >= fEyeForceBlinkMinTexCoordOffset_uValue_str) {
                    pTarget->fLockTime = 0.0f;
                }
            }
            if (apHitTargetA[i]) {
                if (!(apTransitionTimesA[i] >= 0.0f)) {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x20;
                    apTransitionTimesA[i] = fRandomFromTargetTransitionTimesA[BSRandom::UnsignedInt() & 0x1F];
                } else {
                    apTransitionTimesA[i] -= afTime;
                }
            }
            break;
        }
        case 0x20:
            if (!(apTransitionTimesA[i] >= afTime)) {
                uint16_t usSub = apCurrentStateA[i] & 0xF;
                if (usSub <= 1) {
                    usSub = 2;
                }
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | usSub | 0x40;
                ComputeEyeSaccadeCoord(apCurrentTargetsA[i], apSaccadeTargetsA[i]);
                NiPoint3 kLocal(fEyeProjectionDistance_uValue_str * SaccadeTargets[i].x, fEyeProjectionDistance_uValue_str, fEyeProjectionDistance_uValue_str * SaccadeTargets[i].y);
                apWorldSaccadeTargetsA[i] =
                    kLocal * EyeRotationParents[i]->m_kWorld.m_Rotate + EyesTracking[i]->m_kWorld.m_Translate;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        case 0x40:
            if (apHitTargetA[i]) {
                apTransitionTimesA[i] = fRandomFromSaccadeTransitionTimesA[BSRandom::UnsignedInt() & 0x1F];
                uint8_t ucSub = apCurrentStateA[i] & 0xF;
                if (ucSub <= 4) {
                    uint32_t uiTransition = BSRandom::UnsignedInt() & (ucSub - 1);
                    pnewStatesA[i] =
                        transitionsFromReachedSaccade[uiTransition] | (ucSub << 1) | (apCurrentStateA[i] & 0xFF00);
                } else {
                    pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x80;
                }
            }
            break;
        case 0x80:
            if (!(apTransitionTimesA[i] >= afTime)) {
                pnewStatesA[i] = (apCurrentStateA[i] & 0xFF00) | 0x10;
                apTransitionTimesA[i] = -1.0f;
            } else {
                apTransitionTimesA[i] -= afTime;
            }
            break;
        }
    }
    memcpy_s(apCurrentStateA, 30, pnewStatesA, 30);
}
}   // namespace ns_UpdateState

// @f4 0x1409c0410  game/ai/EyeTracking.cpp:795
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_EyeTrackingService_UpdateEyeTracking {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float fSinEyeLeftRightMaximumAngle, fSinEyeUpMaximumAngle, fSinEyeDownMaximumAngle;
extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// @f4-second-body 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3* apNormalizedRelativeToEye,
                                    const NiMatrix3** apEyeParentWorldMatrices, unsigned uiNumToCompute,
                                    NiPoint2* apTexCoords) {
    const unsigned count = uiNumToCompute;
    for (unsigned i = 0; i < count; ++i) {
        const NiMatrix3& parent = *apEyeParentWorldMatrices[i];
        const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
        const float upDot = (apNormalizedRelativeToEye[i] * up);
        const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
        float horizontal = -upOffset.z;
        const NiPoint3 right =
            NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
        float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
        if (horizontal >= fSinEyeLeftRightMaximumAngle)
            horizontal = fSinEyeLeftRightMaximumAngle;
        const float horizontalScale = fEyeProjectionMult.Float();
        apTexCoords[i].x = (-fSinEyeLeftRightMaximumAngle > horizontal ? -fSinEyeLeftRightMaximumAngle : horizontal) * horizontalScale;
        if (vertical >= fSinEyeUpMaximumAngle)
            vertical = fSinEyeUpMaximumAngle;
        const float verticalScale = fEyeProjectionMult.Float();
        apTexCoords[i].y = (fSinEyeDownMaximumAngle > vertical ? fSinEyeDownMaximumAngle : vertical) * verticalScale;
    }
}
} // namespace

static inline bool operator==(const NiPoint2& a, const NiPoint2& b) {
    return a.x == b.x && a.y == b.y;
}
static inline bool operator!=(const NiPoint2& a, const NiPoint2& b) {
    return a.x != b.x || a.y != b.y;
}

extern NiPoint2 NiPoint2_ZERO;     // NiPoint2::ZERO
extern unsigned int BSShaderManager_St_uiTextureTransformCurrentBuffer; // which of the two texture offsets is current


class BSShaderProperty : public NiProperty {
  public:
    const NiPoint2& GetTexCoordOffset() const { return pMaterial->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer]; }

    void ApplyEyeOffset(const NiPoint2& arOffset, bool& reachedTarget, bool reached, float& eyeY) {
        BSShaderMaterial* material = pMaterial;
        if (pMaterial->kTexCoordOffset[0] == NiPoint2_ZERO &&
            pMaterial->kTexCoordOffset[1] == NiPoint2_ZERO && arOffset != NiPoint2_ZERO)
            iLastRenderPassState = 0x7fffffff;
        eyeY = arOffset.y;
        reachedTarget = reached;
        material->kTexCoordOffset[0] = arOffset;
        pMaterial->kTexCoordOffset[1] = arOffset;
    }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    void *kRenderPassList, *kDebugRenderPassList, *pFadeNode, *pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSGeometry {
  public:
    unsigned char sceneObject[0x120];
    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];

    BSShaderProperty* GetShaderProperty() const {
        NiProperty* shader = spProperties[1];
        return static_cast<BSShaderProperty*>(shader);
    }
};

extern void GetEyeWorldSpaceTransforms(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                          unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices);
extern void GetNormalizedEyeToTargetInEyeSpace(const NiPointer<NiAVObject>* apTargets, const NiPoint3* apEyeTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices, unsigned int uiNumTargets,
                          NiPoint3* apNormalized);
extern void UpdateState(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA,
                          unsigned short* apCurrentStateA, float* apTransitionTimesA,
                          NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                          unsigned int auiNumToUpdate);

enum { kMaxEyes = 30 };

extern unsigned int uiCurrentNumberTracking; // tracked eye count
extern BSSpinLock EyeTrackingLock_2;
extern NiPointer<BSGeometry> EyesTracking[kMaxEyes]; // eye geometry
extern NiPointer<NiNode> EyeRotationParents[kMaxEyes];     // eye rotation parents
extern NiPointer<NiAVObject> HeadTrackTargets[kMaxEyes]; // targets
extern unsigned short EyeTrackingState[kMaxEyes];        // state
extern float TimeAtExtents[kMaxEyes];                 // time at the limit
extern float TimeToNextStateTransition[kMaxEyes];                 // transition times
extern NiPoint2 SaccadeTargets[kMaxEyes];              // saccade targets
extern NiPoint3 WorldSaccadeTargets[kMaxEyes];              // world saccade targets
extern BSFaceGenAnimationData* FaceAnimationDatas[kMaxEyes];

extern Setting fEyeUpDownOffsetAtNeutralTexCoords;
extern Setting fEyeUpMaximumTexCoordOffset;
extern Setting fEyeDownMaximumTexCoordOffset;
extern Setting fEyeLeftRightMaximumTexCoordOffset;
extern Setting fMaxLeftRightEyeMovementPerSecondTexCoords;
extern Setting fMaxUpDownEyeMovementPerSecondTexCoords;
extern Setting fEyeUpReleaseOnExtents;
extern Setting fEyeDownReleaseOnExtents;
extern Setting fEyeLeftRightReleaseOnExtents;
extern Setting fEyeTrackTimeToDiscomfort;
extern Setting fEyeTrackTimeToRestAfterDiscomfort;

namespace EyeTrackingService {
void UpdateEyeTracking(float afTime);
}

// src: PC_PDB_2019 0x1409c0410
void EyeTrackingService::UpdateEyeTracking(float afTime) {
    if (afTime > 0.0f && uiCurrentNumberTracking > 0) {
        EyeTrackingLock_2.Lock(0);

        NiPoint3 pnormalizedEyeToTargetA[kMaxEyes];
        NiPoint3 peyeWorldTranslationsA[kMaxEyes];
        BSShaderProperty* pshaderPropertiesA[kMaxEyes];
        const NiMatrix3* peyeParentWorldMatricesA[kMaxEyes];
        float pYCoords[kMaxEyes];
        NiPoint2 pmaxAllowedDistancesA[kMaxEyes];
        bool preachedTargetA[kMaxEyes];
        NiPoint2 ptargetTexCoordsA[kMaxEyes];

        for (unsigned int i = 0; i < uiCurrentNumberTracking; ++i)
            pshaderPropertiesA[i] = EyesTracking[i]->GetShaderProperty();

        GetEyeWorldSpaceTransforms(EyesTracking, EyeRotationParents, uiCurrentNumberTracking, peyeWorldTranslationsA,
                      peyeParentWorldMatricesA);
        GetNormalizedEyeToTargetInEyeSpace(HeadTrackTargets, peyeWorldTranslationsA, peyeParentWorldMatricesA, uiCurrentNumberTracking,
                      pnormalizedEyeToTargetA);
        CalculateTargetTexCoordOffsets(pnormalizedEyeToTargetA, peyeParentWorldMatricesA, uiCurrentNumberTracking,
                                       ptargetTexCoordsA);
        unsigned int uiNum = uiCurrentNumberTracking;

        NiPoint2 maxDistance(fMaxLeftRightEyeMovementPerSecondTexCoords.uValue.f * afTime, fMaxUpDownEyeMovementPerSecondTexCoords.uValue.f * afTime);
        for (unsigned int i = 0; i < uiNum; ++i) {
            pmaxAllowedDistancesA[i] = maxDistance;
            unsigned short state = EyeTrackingState[i];
            if (state & 0x300) {
                if ((state & 0x200) || fabsf(ptargetTexCoordsA[i].x) >= fEyeLeftRightReleaseOnExtents.uValue.f ||
                    ptargetTexCoordsA[i].y >= fEyeUpReleaseOnExtents.uValue.f ||
                    ptargetTexCoordsA[i].y <= fEyeDownReleaseOnExtents.uValue.f) {
                    ptargetTexCoordsA[i].x = 0.0f;
                    ptargetTexCoordsA[i].y = fEyeUpDownOffsetAtNeutralTexCoords.uValue.f;
                }
            }
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            NiPoint2 current = pshaderPropertiesA[i]->GetTexCoordOffset();
            float ftargetX = ptargetTexCoordsA[i].x;
            float ftargetY = ptargetTexCoordsA[i].y + fEyeUpDownOffsetAtNeutralTexCoords.uValue.f;
            NiPoint2 delta(ftargetX - current.x, ftargetY - current.y);
            float fabsX = fabsf(delta.x);
            float fabsY = fabsf(delta.y);
            if (fabsX <= pmaxAllowedDistancesA[i].x && fabsY <= pmaxAllowedDistancesA[i].y) {
                NiPoint2 target(ftargetX, ftargetY);
                pshaderPropertiesA[i]->ApplyEyeOffset(target, preachedTargetA[i], true, pYCoords[i]);
            } else {
                float fx = pmaxAllowedDistancesA[i].x / fabsX;
                float fy = pmaxAllowedDistancesA[i].y / fabsY;
                float fmaxNormal = fx < fy ? fx : fy;
                NiPoint2 clamped;
                clamped.y = fmaxNormal * delta.y + current.y;
                clamped.x = fmaxNormal * delta.x + current.x;
                pshaderPropertiesA[i]->ApplyEyeOffset(clamped, preachedTargetA[i], false, pYCoords[i]);
            }
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (FaceAnimationDatas[i])
                FaceAnimationDatas[i]->SetLidsToFollowEyes(pYCoords[i]);
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (preachedTargetA[i]) {
                unsigned short state = EyeTrackingState[i];
                if (!(state & 0x200)) {
                    if (fabsf(ptargetTexCoordsA[i].x) == fEyeLeftRightMaximumTexCoordOffset.uValue.f ||
                        ptargetTexCoordsA[i].y == fEyeDownMaximumTexCoordOffset.uValue.f ||
                        ptargetTexCoordsA[i].y == fEyeUpMaximumTexCoordOffset.uValue.f) {
                        float ftime = afTime + TimeAtExtents[i];
                        if (ftime >= fEyeTrackTimeToDiscomfort.uValue.f) {
                            EyeTrackingState[i] = state | 0x200;
                            TimeAtExtents[i] = 0.0f;
                        } else {
                            TimeAtExtents[i] = ftime;
                        }
                    } else {
                        TimeAtExtents[i] = 0.0f;
                    }
                } else if (ptargetTexCoordsA[i].x == 0.0f &&
                           ptargetTexCoordsA[i].y == fEyeUpDownOffsetAtNeutralTexCoords.uValue.f) {
                    float ftime = afTime + TimeAtExtents[i];
                    if (ftime >= fEyeTrackTimeToRestAfterDiscomfort.uValue.f) {
                        EyeTrackingState[i] = state & 0xfdff;
                        TimeAtExtents[i] = 0.0f;
                    } else {
                        TimeAtExtents[i] = ftime;
                    }
                }
            } else {
                TimeAtExtents[i] = 0.0f;
            }
        }

        UpdateState(afTime, preachedTargetA, ptargetTexCoordsA, EyeTrackingState, TimeToNextStateTransition, SaccadeTargets,
                      WorldSaccadeTargets, uiCurrentNumberTracking);
        EyeTrackingLock_2.Unlock();
    }
}
}   // namespace ns_EyeTrackingService_UpdateEyeTracking
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409c0fd0  bsshader/BSShaderProperty.h:514
namespace ns_BSShaderProperty_SetTexCoordOffset {

struct BSShaderMaterial
{
    uint8_t unknown000[0xc];
    NiPoint2 field00c;
    NiPoint2 field014;
};

struct BSShaderProperty
{
    uint8_t unknown000[0x2c];
    int iLastRenderPassState;
    uint8_t unknown030[0x28];
    BSShaderMaterial* pMaterial;
    void SetTexCoordOffset(const NiPoint2& value);
};

extern float NiPoint2_ZERO;
extern float NiPoint2_ZERO_y;

void BSShaderProperty::SetTexCoordOffset(const NiPoint2& aOffset)
{
    if (NiPoint2_ZERO == pMaterial->field00c.x &&
        NiPoint2_ZERO_y == pMaterial->field00c.y &&
        NiPoint2_ZERO == pMaterial->field014.x &&
        NiPoint2_ZERO_y == pMaterial->field014.y &&
        !(NiPoint2_ZERO == aOffset.x && NiPoint2_ZERO_y == aOffset.y))
    {
        iLastRenderPassState = 0x7fffffff;
    }
    pMaterial->field00c = aOffset;
    pMaterial->field014 = aOffset;
}
}   // namespace ns_BSShaderProperty_SetTexCoordOffset
