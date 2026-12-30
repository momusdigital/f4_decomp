// Functions of bspathfinding/MovementHandlerAgentAngleGain in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include "NiPoint4.h"
#include "shared/NiQuaternion.h"

// @f4 0x142547090  bspathfinding/MovementHandlerAgentAngleGain.cpp:114
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_MovementHandlerAgentAngleGain_UpdateSmallDelta {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    float w;
};




namespace Movement
{
    struct MaxSpeeds
    {
        enum { DIRECTION_FORWARD = 2 };   // name is a guess
        enum { SPEED_RUN = 2 };           // name is a guess (ModifyRunTranslationSpeeds scales column 2)

        MaxSpeeds()
        {
            for (int i = 0; i < 7; ++i)
                for (int j = 0; j < 4; ++j)
                    fSpeeds[i][j] = 0.0f;
        }

        float fSpeeds[7][4];   // name is a guess
    };
}

namespace MovementUtils
{
    void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arRotation);
    float CalcTimeDeltaAdjustedGain(float afGain, float afTimeDelta);
    void WrapEulerAngleVector(NiPoint3A& arAngles);
    void InterpolateVector(const NiPoint3& arFrom, const NiPoint3& arTo, float afGain, NiPoint3& arResult);
}

namespace
{
    void Interpolate(const NiQuaternion& arFrom, const NiQuaternion& arTo, float afGain, NiQuaternion& arResult);
    void WrapAngles(float& arfFrom, float& arfTo);
}

class IMovementState
{
public:
    virtual ~IMovementState();

    float GetMovementSpeed() const { return DoGetMovementSpeed(); }   // 0x140023570
    float GetMinSpeed() const;
    bool IsHovering() const { return DoIsHovering(); }                // 0x1406e6da0

    virtual unsigned int DoGetNumericID() const;
    virtual void UnknownVirtual10() const;
    virtual void DoGetLocation(NiPoint3& arLocation) const;
    virtual void DoGetEulerAngles(NiPoint3& arAngles) const;
    virtual float DoGetMovementSpeed() const;
    virtual void UnknownVirtual30() const;
    virtual void UnknownVirtual38() const;
    virtual void DoGetRotationSpeed(NiPoint3& arSpeed) const;   // name is a guess (slot before DoGetMovementRotation)
    virtual void DoGetMovementRotation(NiPoint3& arRotation) const;
    virtual bool DoGetCurrentMaxSpeeds(Movement::MaxSpeeds& arSpeeds) const;
    virtual float DoGetMovementRadius() const;
    virtual float DoGetMovementWidth() const;
    virtual float DoGetMovementLength() const;
    virtual float DoGetMovementHeight() const;
    virtual void UnknownVirtual78() const;
    virtual float DoGetLookingHeight() const;
    virtual float DoGetPathingRadius() const;
    virtual void UnknownVirtual90() const;
    virtual void UnknownVirtual98() const;
    virtual float DoGetFlightAngleGain() const;
    virtual void UnknownVirtualA8() const;
    virtual void UnknownVirtualB0() const;
    virtual void UnknownVirtualB8() const;
    virtual bool DoCanRotate() const;
    virtual void UnknownVirtualC8() const;
    virtual void DoGetFaceTargetSource(NiPoint3& arSource, NiPoint3& arTarget) const;
    virtual void UnknownVirtualD8() const;
    virtual bool DoShouldDecelerateToStop(float afSpeed, float& arfDistance) const;
    virtual void DoGetMaxAngles(NiPoint3& arAngles) const;
    virtual void UnknownVirtualF0() const;
    virtual void UnknownVirtualF8() const;
    virtual bool DoIsHovering() const;   // name from IMovementState::IsHovering
};

struct MovementHandlerUpdateDataSmallDelta
{
    unsigned char pad_0000[0xa0];
    NiPoint3 TargetAngles;     // 0xa0 (name is a guess)
    unsigned char pad_00ac[0x18];
    float fTimeDelta;          // 0xc4
};

struct MovementHandlerOutputDataSmallDelta
{
    NiPoint3A Angle;           // 0x00
    NiPoint3A RotationSpeed;   // 0x10
};

struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;       // 0x00
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;  // 0x08
};

class MovementAgent
{
public:
    virtual ~MovementAgent();

    unsigned int uiUnknown08;          // meaning unknown
    IMovementState* pMovementState;    // 0x10
};

struct IMovementHandlerAgent
{
    virtual ~IMovementHandlerAgent();
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData) = 0;
};

class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent {};

struct MovementHandlerAgentAngleGain : public MovementHandlerAgent
{
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO
extern float fAngleGainSpeedMinScaleC_uValue_str;   // 0.75: lowest speed scale of the gain (name unknown)
extern float fAngleGainRotationSpeedScaleC_uValue_str;   // 0.5: gain scale for the rotation speed (name unknown)

// src: PC_PDB_2019 0x142547090
void MovementHandlerAgentAngleGain::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    using namespace DirectX;

    if (arUpdateData.rUpdateData.fTimeDelta != 0.0f)
    {
        NiPoint3A anglesCurrent;
        pMovementState->DoGetEulerAngles(anglesCurrent);
        NiMatrix3 rotCurrent;
        MovementUtils::ComputeRotationFromEulerAngles(anglesCurrent.z, anglesCurrent.x, anglesCurrent.y, rotCurrent);
        NiQuaternion quatCurrent;
        quatCurrent.FromRotation(rotCurrent);

        const NiPoint3& targetAngles = arUpdateData.rUpdateData.TargetAngles;
        NiMatrix3 rotTarget;
        MovementUtils::ComputeRotationFromEulerAngles(targetAngles.z, targetAngles.x, targetAngles.y, rotTarget);
        NiQuaternion quatTarget;
        quatTarget.FromRotation(rotTarget);

        Movement::MaxSpeeds maxSpeeds;
        pMovementState->DoGetCurrentMaxSpeeds(maxSpeeds);
        float fMaxSpeed = maxSpeeds.fSpeeds[Movement::MaxSpeeds::DIRECTION_FORWARD][Movement::MaxSpeeds::SPEED_RUN];
        float fGain = pMovementState->DoGetFlightAngleGain();
        fGain = MovementUtils::CalcTimeDeltaAdjustedGain(fGain, arUpdateData.rUpdateData.fTimeDelta);
        float fSpeedScale = pMovementState->GetMovementSpeed();
        fSpeedScale = fMaxSpeed > 0.0f ? fSpeedScale / fMaxSpeed : fAngleGainSpeedMinScaleC_uValue_str;
        if (fSpeedScale > 1.0f)
            fSpeedScale = 1.0f;
        else if (fSpeedScale < fAngleGainSpeedMinScaleC_uValue_str)
            fSpeedScale = fAngleGainSpeedMinScaleC_uValue_str;
        fGain *= fSpeedScale;

        NiMatrix3 rotResult;
        {
            NiQuaternion quatResult;
            Interpolate(quatCurrent, quatTarget, fGain, quatResult);
            quatResult.ToRotation(rotResult);
        }
        NiPoint3A anglesResult;
        rotResult.ToEulerAnglesZXY(anglesResult.z, anglesResult.x, anglesResult.y);
        MovementUtils::WrapEulerAngleVector(anglesResult);
        MovementUtils::WrapEulerAngleVector(anglesCurrent);

        bool bTooSlow = pMovementState->GetMovementSpeed() < pMovementState->GetMinSpeed();
        if (pMovementState->IsHovering() || bTooSlow)
        {
            WrapAngles(anglesCurrent.x, anglesResult.x);
            WrapAngles(anglesCurrent.y, anglesResult.y);
            WrapAngles(anglesCurrent.z, anglesResult.z);
            XMVECTOR angleDelta = XMVectorSubtract(_mm_load_ps(&anglesResult.x), _mm_load_ps(&anglesCurrent.x));
            NiPoint3 targetRotationSpeed;
            targetRotationSpeed.x = XMVectorGetX(angleDelta);
            targetRotationSpeed.y = XMVectorGetY(angleDelta);
            targetRotationSpeed.z = XMVectorGetZ(angleDelta);
            targetRotationSpeed *= 1.0f / arUpdateData.rUpdateData.fTimeDelta;
            NiPoint3 rotationSpeed;
            pMovementState->DoGetRotationSpeed(rotationSpeed);
            MovementUtils::InterpolateVector(rotationSpeed, targetRotationSpeed, fAngleGainRotationSpeedScaleC_uValue_str * fGain, arUpdateData.rOutputDataSoFar.RotationSpeed);
        }
        else
        {
            _mm_store_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x, XMVectorSubtract(_mm_load_ps(&anglesResult.x), _mm_load_ps(&anglesCurrent.x)));
            MovementUtils::WrapEulerAngleVector(arUpdateData.rOutputDataSoFar.RotationSpeed);
            _mm_store_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x, XMVectorMultiply(XMVectorReciprocal(XMVectorReplicate(arUpdateData.rUpdateData.fTimeDelta)), _mm_load_ps(&arUpdateData.rOutputDataSoFar.RotationSpeed.x)));
        }
    }
    else
    {
        static_cast<NiPoint3&>(arUpdateData.rOutputDataSoFar.RotationSpeed) = NiPoint3_ZERO;
    }
}
}   // namespace ns_MovementHandlerAgentAngleGain_UpdateSmallDelta
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1425473c0  bspathfinding/MovementHandlerAgentAngleGain.cpp:29
namespace ns_Interpolate {
class NiQuaternion
{
public:
    NiQuaternion(float w, float x, float y, float z);
    NiQuaternion operator+(const NiQuaternion& rhs) const;
    float w, x, y, z;
};

static __forceinline NiQuaternion operator*(float s, const NiQuaternion& q)
{
    return NiQuaternion(s * q.w, s * q.x, s * q.y, s * q.z);
}

static __forceinline float Dot(const NiQuaternion& a, const NiQuaternion& b)
{
    return a.w * b.w + a.x * b.x + a.y * b.y + a.z * b.z;
}

namespace {

// src: PC_PDB_2019 0x1425473c0
void Interpolate(const NiQuaternion& arQuat0, const NiQuaternion& arQuat1, float afTime, NiQuaternion& arResult)
{
    const float one = 1.0f;
    if (afTime > one)
        afTime = one;
    else if (afTime < 0.0f)
        afTime = 0.0f;

    float sign = one;
    const float dot = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&arQuat1.w), _mm_set_ss(arQuat0.w)))
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.x)) * arQuat0.x
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.y)) * arQuat0.y
        + _mm_cvtss_f32(_mm_load_ss(&arQuat1.z)) * arQuat0.z;
    if (dot < 0.0f)
        sign = -1.0f;
    const float right = sign * afTime;
    const float left = one - afTime;
    arResult = (left * arQuat0) + (right * arQuat1);
    const float inverseLength = one / sqrtf(Dot(arResult, arResult));
    arResult.w *= inverseLength;
    arResult.x *= inverseLength;
    arResult.y *= inverseLength;
    arResult.z *= inverseLength;
}
}
}   // namespace ns_Interpolate

// @f4 0x142547560  bspathfinding/MovementHandlerAgentAngleGain.cpp:53
namespace ns_WrapAngles {
extern const float DEG_90_MovementHandlerAgentAngleGain;
extern const float DEG_360_MovementHandlerAgentAngleGain;
extern const float DEG_180_MovementHandlerAgentAngleGain;
extern "C" float fmodf(float, float);

namespace {

float WrapAngle(float angle, float range)
{
    if (range < 0.0f)
        return angle;
    if (angle > range)
        return fmodf(angle, range);
    if (angle < 0.0f)
        return fmodf(angle, range) + range;
    return angle;
}

// src: PC_PDB_2019 0x142547560
void WrapAngles(float& arfAngle1, float& arfAngle2)
{
    float a1 = arfAngle1;
    if (fabsf(a1) <= DEG_90_MovementHandlerAgentAngleGain && fabsf(arfAngle2) <= DEG_90_MovementHandlerAgentAngleGain)
        return;

    float a2 = arfAngle2;
    a1 = WrapAngle(a1, DEG_360_MovementHandlerAgentAngleGain);
    a2 = WrapAngle(a2, DEG_360_MovementHandlerAgentAngleGain);

    if (fabsf(a2 - a1) < DEG_180_MovementHandlerAgentAngleGain) {
        arfAngle1 = a1;
        arfAngle2 = a2;
    }
}

} // namespace
}   // namespace ns_WrapAngles
