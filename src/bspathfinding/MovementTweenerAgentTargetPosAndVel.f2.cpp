// Functions of bspathfinding/MovementTweenerAgentTargetPosAndVel in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "IMovementState.h"
#include "shared/IMovementSetCorrectionData.h"
#include "shared/IMovementQueryTweenerState.h"
#include "types/BSPathingFaceTarget.h"
#include "types/MovementAgent.h"

// @f4 0x14254f960  bspathfinding/MovementTweenerAgentTargetPosAndVel.cpp:180
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMOne;

inline __m128 Divide(__m128 aValue, float afScale) {
    return _mm_mul_ps(_mm_div_ps(DirectX_g_XMOne, _mm_set_ps1(afScale)), aValue);
}
inline NiPoint3 ToPoint(__m128 aValue) {
    return NiPoint3(aValue.m128_f32[0], aValue.m128_f32[1], aValue.m128_f32[2]);
}
template <class T> inline T Clamp(T aValue, T aMin, T aMax) {
    return aValue > aMax ? aMax : (aValue < aMin ? aMin : aValue);
}
template <class T> inline T Max(const T &aLeft, const T &aRight) {
    return aLeft > aRight ? aLeft : aRight;
}

extern bool bContinueTweeningAfterTweenerEndS_uValue_str;
extern float fMaxTweeningRotSpeedSC;
extern const float real_43fa0000;  // Translation speed limit of 500.
extern char IMovementQueryState_TypeString[];

// The state interface passes a point output to virtual slots three and four.
struct MovementStateQueries {
    virtual ~MovementStateQueries();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void GetLocation(NiPoint3 &arLocation) const;
    virtual void GetEulerAngles(NiPoint3 &arAngles) const;
};
class IMovementQueryState {
  public:
    virtual void unresolved_vfunc_0();
    virtual const BSPathingFaceTarget *GetFaceTarget() const;
    virtual bool IsFaceTargetDone() const;
};
class IMovementControllerRegisterInterface {
  public:
    virtual void unresolved_vfunc_0();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual IMovementQueryState *QueryInterface(const void *apID) const;
};
struct MovementHandlerOutputDataSmallDelta {
    NiPoint3 translation, rotation, velocity, angularVelocity;
    float fDeltaTime;
};
struct MovementTweenerAgentOutputData {
    NiPoint3 translation, rotation;
};
struct IMovementTweenerAgent {
    virtual void Update(const MovementHandlerOutputDataSmallDelta &,
                        MovementTweenerAgentOutputData &) = 0;
};
struct MovementTweenerAgent : MovementAgent, IMovementTweenerAgent {};
class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState {
  public:
    struct StateData {
        NiPoint3 Location;
        NiPoint3 EulerAngles;
        float fTime;
    };
    StateData State;
    NiPoint3 GoalLocation;
    NiPoint3 EndVelocity;
    NiPoint3 GoalRotation;
    NiPoint3 EndRotSpeed;
    unsigned MyID;
    float fStartTime;
    float fEndTime;
    float fStartTimeRotate;
    float fEndTimeRotate;
    float fClipTime;
    bool UpdateToFaceTarget;
    IMovementControllerRegisterInterface *pRegisterInterface;

    virtual void Update(const MovementHandlerOutputDataSmallDelta &arUpdateData,
                        MovementTweenerAgentOutputData &arRetData);

  private:
    void GetCorrectionLocations(NiPoint3A &arOutDeltaToGoal, NiPoint3A &arOutDeltaRotToGoal);
};
namespace MovementUtils {
void WrapEulerAngleVector(NiPoint3A &arAngleVector);
}

// The vector operands occupy aligned 16-byte records.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3 &point) : NiPoint3A(point) {}
    using NiPoint3A::operator=;
};
// src: PC_PDB_2019 0x14254f960
void MovementTweenerAgentTargetPosAndVel::Update(
    const MovementHandlerOutputDataSmallDelta &arUpdateData,
    MovementTweenerAgentOutputData &arRetData) {
    NiPoint3 worldOutVel(NiPoint3::ZERO);
    NiPoint3 worldOutRotVel(NiPoint3::ZERO);
    NiPoint3 currentLocation;
    reinterpret_cast<const MovementStateQueries *>(pMovementState)->GetLocation(currentLocation);
    NiPoint3 currentEuler;
    reinterpret_cast<const MovementStateQueries *>(pMovementState)->GetEulerAngles(currentEuler);
    if (UpdateToFaceTarget && pRegisterInterface) {
        IMovementQueryState *faceTargetInterface =
            pRegisterInterface->QueryInterface(IMovementQueryState_TypeString);
        if (faceTargetInterface && !faceTargetInterface->IsFaceTargetDone()) {
            const BSPathingFaceTarget *faceTarget = faceTargetInterface->GetFaceTarget();
            faceTarget->ComputeTargetAngle(*pMovementState, GoalRotation);
        }
    }

    const float &fDeltaTime = arUpdateData.fDeltaTime;
    AlignedPoint deltaToGoal(NiPoint3::ZERO);
    AlignedPoint deltaRotToGoal(NiPoint3::ZERO);
    GetCorrectionLocations(deltaToGoal, deltaRotToGoal);

    bool clipTranslation = fClipTime > 0.0f && fClipTime >= State.fTime;
    bool translationFinished = true;
    float translationDuration = fEndTime - fStartTime;
    if (translationDuration > 0.0f) {
        translationFinished = false;
        const __m128 currentTime = _mm_set_ss(State.fTime);
        if (_mm_cvtss_f32(currentTime) >= fStartTime) {
            float inverseDuration = 1.0f / translationDuration;
            // Translation also measures elapsed time from the rotation start.
            const float elapsed =
                _mm_cvtss_f32(_mm_sub_ss(currentTime, _mm_load_ss(&fStartTimeRotate)));
            if ((elapsed - fDeltaTime) * inverseDuration > 1.0f) {
                translationFinished = true;
            } else {
                __m128 delta = deltaToGoal - AlignedPoint(EndVelocity * (fClipTime - fEndTime));
                if (elapsed * inverseDuration >= 1.0f)
                    worldOutVel = ToPoint(Divide(delta, fDeltaTime));
                else {
                    float remaining = fEndTime - _mm_cvtss_f32(currentTime);
                    worldOutVel = ToPoint(Divide(delta, Max(remaining, fDeltaTime)));
                }
            }
        }
    }
    if (translationFinished && clipTranslation && bContinueTweeningAfterTweenerEndS_uValue_str) {
        const float remaining = fClipTime - State.fTime;
        const __m128 delta = deltaToGoal - AlignedPoint(EndVelocity * remaining);
        worldOutVel = ToPoint(Divide(delta, fDeltaTime));
    }

    bool clipRotation = fClipTime > 0.0f && fClipTime >= State.fTime;
    bool rotationFinished = true;
    const __m128 rotationStart = _mm_set_ss(fStartTimeRotate);
    float rotationDuration = fEndTimeRotate - _mm_cvtss_f32(rotationStart);
    if (rotationDuration > 0.0f) {
        rotationFinished = false;
        const __m128 currentTime = _mm_load_ss(&State.fTime);
        if (_mm_comige_ss(currentTime, rotationStart)) {
            float inverseDuration = 1.0f / rotationDuration;
            const float elapsed = _mm_cvtss_f32(_mm_sub_ss(currentTime, rotationStart));
            if ((elapsed - fDeltaTime) * inverseDuration > 1.0f) {
                rotationFinished = true;
            } else {
                deltaRotToGoal =
                    deltaRotToGoal - AlignedPoint(EndRotSpeed * (fClipTime - fEndTimeRotate));
                MovementUtils::WrapEulerAngleVector(deltaRotToGoal);
                float progress = (State.fTime - fStartTimeRotate - fDeltaTime) * inverseDuration;
                if (progress >= 1.0f)
                    worldOutRotVel = ToPoint(Divide(deltaRotToGoal, fDeltaTime));
                else
                    // The remaining rotation step uses the translation end time.
                    worldOutRotVel =
                        ToPoint(Divide(deltaRotToGoal, Max(fEndTime - State.fTime, fDeltaTime)));
            }
        }
    }
    if (rotationFinished && clipRotation && bContinueTweeningAfterTweenerEndS_uValue_str) {
        float remainingTime = fClipTime - State.fTime;
        deltaRotToGoal = deltaRotToGoal - AlignedPoint(EndRotSpeed * remainingTime);
        MovementUtils::WrapEulerAngleVector(deltaRotToGoal);
        worldOutRotVel = ToPoint(Divide(deltaRotToGoal, Max(remainingTime, fDeltaTime)));
    }

    State.fTime += fDeltaTime;
    State.Location = currentLocation;
    State.EulerAngles = currentEuler;

    float speed = worldOutVel.UnitizeGetLength();
    speed = Clamp(speed, 0.0f, real_43fa0000);
    worldOutVel *= speed;
    worldOutRotVel.x = Clamp(worldOutRotVel.x, -fMaxTweeningRotSpeedSC, fMaxTweeningRotSpeedSC);
    worldOutRotVel.y = Clamp(worldOutRotVel.y, -fMaxTweeningRotSpeedSC, fMaxTweeningRotSpeedSC);
    worldOutRotVel.z = Clamp(worldOutRotVel.z, -fMaxTweeningRotSpeedSC, fMaxTweeningRotSpeedSC);
    arRetData.translation = worldOutVel * fDeltaTime;
    arRetData.rotation = worldOutRotVel * fDeltaTime;
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
