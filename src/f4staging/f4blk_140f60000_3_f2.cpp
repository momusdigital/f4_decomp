// src/f4staging/f4blk_140f60000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "BSFixedString.h"

// @f4 0x140f63440
namespace f4m_140f63440 {
extern float DAT_145b5b6d0;
extern const float DAT_142c48d60;

class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int aiCurve, float afT);
};

namespace MovementUtils
{
    float QuadraticSmoothing(float afLast, float afSpeed, float afTarget, float afTargetSpeed, float afDeltaTime,
                             float afMaxAccel, float afMaxSpeed, float afScale, float afThreshold);
}

namespace
{
// src: PC_PDB_2019 0x140f63440
float RotationSpeedQuadraticSmoother(float afLastVal, float afCurrentVal, float& arfZeroOutValStart,
                                    float& arfZeroOutTime, float aMaxSpeedC, float aMaxAccelC,
                                    float aBlendOutTimeC)
{
    const float fDeltaTime = DAT_145b5b6d0;
    const float fEpsilon = FLT_EPSILON;
    const float fSpeed = fDeltaTime > fEpsilon ? (afCurrentVal - afLastVal) / fDeltaTime : 0.0f;

    if (!(fabsf(afCurrentVal) >= 1.0f))
    {
        if (fabsf(afLastVal) >= 1.0f)
        {
            if (fEpsilon >= arfZeroOutTime)
                arfZeroOutValStart = afLastVal;
            arfZeroOutTime += fDeltaTime;

            float fT;
            if (aBlendOutTimeC > 0.0f)
            {
                fT = arfZeroOutTime / aBlendOutTimeC;
                if (fT > 1.0f)
                    fT = 1.0f;
                else if (!(fT >= 0.0f))
                    fT = 0.0f;
            }
            else
            {
                fT = 0.0f;
            }
            // Q14: use the game's unit constant so it reloads after the curve call.
            return (DAT_142c48d60 - hkbBlendCurveUtils::evaluateBlendCurve(0, fT)) * arfZeroOutValStart;
        }
        return afCurrentVal;
    }
    arfZeroOutTime = 0.0f;
    return MovementUtils::QuadraticSmoothing(afLastVal, fSpeed, afCurrentVal, 0.0f, fDeltaTime, aMaxAccelC,
                                             aMaxSpeedC, 1.0f, aMaxSpeedC * 0.01f);
}
}
}   // namespace f4m_140f63440

// @f4 0x140f639f0
namespace f4m_140f639f0 {
// src: PC_PDB_2019 0x140f639f0
class Actor
{
public:
    float GetDirection();  // src: PC_PDB_2019 0x140db8860
};

namespace MovementUtils
{
    float QuadraticSmoothing(float, float, float, float, float, float, float, float, float);  // src: PC_PDB_2019 0x1424ebff0
}

extern "C" float FUN_142936d50(float, float);  // fmodf

extern const float DAT_142c48d60;      // 1.0
extern const float DAT_142c4b18c;      // minimum timer step
extern const float DAT_142c4b194;      // 0.001
extern const float DAT_142c4b198;      // 0.01
extern const float DAT_142c4b1a0;      // 0.5
extern const float DAT_142c4b1f0;      // -1.0
extern const float DAT_142c5442c;      // 0.1
extern float DAT_14379b568;            // TWOPI
extern float DAT_14379b658;            // max speed setting
extern float DAT_14379b670;            // acceleration setting
extern float DAT_145b5b6d0;            // frame delta time

template <class T, class U>
class PlayerDirectionSmoothedChannel
{
protected:
    float LastDirection;
    void operator()(BSFixedString const&, bool, Actor const&, float&);
};

// src: PC_PDB_2019 0x140f639f0
// Wraps an actor's facing direction into one turn, then smooths the change
// in facing angle into the animation variable.
void PlayerDirectionSmoothedChannel<Actor, float>::operator()(
    BSFixedString const&, bool, Actor const& arActorC, float& arfVariableToSet)
{
    float direction = const_cast<Actor&>(arActorC).GetDirection();
    float twoPi = DAT_14379b568;
    float wrapped = direction;
    if (twoPi >= 0.0f)
    {
        if (direction > twoPi)
            wrapped = FUN_142936d50(direction, twoPi);
        else if (direction < 0.0f)
            wrapped = FUN_142936d50(direction, twoPi) + twoPi;
    }

    float lastDirection = LastDirection;
    float normalized = wrapped / twoPi;
    float one = DAT_142c48d60;
    if (fabsf(normalized - lastDirection) > DAT_142c4b1a0)
    {
        if (lastDirection < normalized)
            normalized += DAT_142c4b1f0;
        else
            normalized += one;
    }

    float fDelta = DAT_145b5b6d0;
    float velocity;
    if (fDelta > DAT_142c4b18c)
        velocity = (normalized - lastDirection) / fDelta;
    else
        velocity = 0.0f;

    float smoothed = MovementUtils::QuadraticSmoothing(
        lastDirection, velocity, normalized, 0.0f, fDelta,
        DAT_142c5442c, DAT_14379b670, DAT_142c4b194,
        DAT_142c4b198 * DAT_14379b658);

    arfVariableToSet = smoothed;
    if (smoothed > one)
        arfVariableToSet = FUN_142936d50(smoothed, one);
    else if (smoothed < 0.0f)
        arfVariableToSet = FUN_142936d50(smoothed, one) + one;
    LastDirection = arfVariableToSet;
}
}   // namespace f4m_140f639f0

// @f4 0x140f63bb0
namespace f4m_140f63bb0 {
class IAnimationGraphManagerHolder {
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11();
    virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15();
    virtual void Unk16();
    virtual bool GetGraphVariableCacheBool(uint32_t auiIndex, bool& abValue) const;
};

class Actor {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    IAnimationGraphManagerHolder AnimGraphHolder;   // 48
    uint8_t unk50[0x134 - 0x50];
    uint32_t uiStateFlags;                          // 134
    uint32_t GetSitSleepState() const { return (uiStateFlags >> 14) & 0xf; }
};

class PlayerControls {
public:
    uint8_t unk00[0x4c];
    float fLookSpeed;   // 4c
};

extern float DAT_14379b6b8;
extern float DAT_145b5b6d0;
extern float DAT_14379b6e8;
extern float DAT_14379b688;
extern float DAT_14379b700;
extern PlayerControls* DAT_1459da218;

template <class T, class V>
class PlayerControllerXSumChannel {
public:
    void operator()(const BSFixedString&, bool arActorC, const T& arfVariableToSet, V& abacceptInput);
    V XSum;
};

// src: PC_PDB_2019 0x140f63bb0
template <>
void PlayerControllerXSumChannel<Actor, float>::operator()(const BSFixedString&, bool arActorC, const Actor& arfVariableToSet, float& abacceptInput) {
    bool bValue = false;
    arfVariableToSet.AnimGraphHolder.GetGraphVariableCacheBool(0xf, bValue);
    if (bValue) {
        float fDelta = DAT_145b5b6d0 * DAT_14379b6b8;
        if (arfVariableToSet.GetSitSleepState() == 6 || arfVariableToSet.GetSitSleepState() == 8)
            fDelta *= DAT_14379b6e8;
        XSum += fDelta * DAT_1459da218->fLookSpeed;
        float fMax = DAT_14379b688;
        float fMin = -fMax;
        if (XSum > fMax)
            XSum = fMax;
        else if (XSum < fMin)
            XSum = fMin;
    } else {
        XSum = 0.0f;
    }
    abacceptInput = DAT_14379b700 + XSum;
}
}   // namespace f4m_140f63bb0

// @f4 0x140f63ca0
namespace f4m_140f63ca0 {
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual bool GetGraphVariableBool(uint32_t id, bool& value);
};

struct Actor {
    IAnimationGraphManagerHolder* GetGraphHolder()
    {
        return reinterpret_cast<IAnimationGraphManagerHolder*>(reinterpret_cast<uint8_t*>(this) + 0x48);
    }
    uint32_t GetState() const { return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x134) >> 14) & 0xF; }
};

struct FrameTimer {
    float GetDelta() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(this) + 0x50); }
};

extern float DAT_14379b6d0;
extern float DAT_145b5b6d0;
extern float DAT_143795fe0;
extern float DAT_14379b6e8;
extern float DAT_14379b6a0;
extern float DAT_14379b718;
extern FrameTimer* DAT_1459da218;

// Drains the value over the frame while the graph flag is set (faster in states 6 and 8), clamps it to
// +/- the limit, clears it otherwise, and writes the offset value to result.
void FUN_140f63ca0(float* value, void*, void*, Actor* actor, float* result)
{
    bool active = false;
    actor->GetGraphHolder()->GetGraphVariableBool(0xF, active);
    if (active) {
        float rate = DAT_145b5b6d0 * DAT_14379b6d0 * DAT_143795fe0;
        if (actor->GetState() == 6 || actor->GetState() == 8)
            rate *= DAT_14379b6e8;
        *value -= rate * DAT_1459da218->GetDelta();
        float maximum = DAT_14379b6a0;
        float minimum = -maximum;
        if (*value > maximum)
            *value = maximum;
        else if (*value < minimum)
            *value = minimum;
    } else {
        *value = 0.0f;
    }
    *result = DAT_14379b718 + *value;
}
}   // namespace f4m_140f63ca0

// @f4 0x140f63f00
namespace f4m_140f63f00 {
// src: PDB 1.10.155
struct ActorMovementDeltaSmoothedChannel
{
    void** vftable;
    float LastMovementDelta;
    float ZeroOutMovementDeltaStart;
    float ZeroOutTime;
    const float DampenMaxSpeedC;
    const float DampenMaxAccelC;
    const float DampenBlendOutTimeC;
};

// src: PDB 1.10.155
struct PlayerControllerXSmoothedChannel : ActorMovementDeltaSmoothedChannel
{
    float GetCurrentMovementDelta(const struct Actor* actor);
};

// src: PDB 1.10.155
struct AnimationGraphManagerHolderVtable
{
    char pad[0x88];
    void (__fastcall *GetGraphVariable)(const void* holder, unsigned int variable, bool* value);
};

// src: PDB 1.10.155
struct AnimationGraphManagerHolder
{
    AnimationGraphManagerHolderVtable* vtable;
};

// src: PDB 1.10.155
struct Actor
{
    char pad[0x48];
    AnimationGraphManagerHolder animationGraphManagerHolder;
};

// src: PDB 1.10.155
struct PlayerControlsView
{
    char pad[0x4c];
    float LookInputX;
};

extern PlayerControlsView* DAT_1459da218;

// FUN_140f63f00 // src: PDB 1.10.155 PlayerControllerXSmoothedChannel<Actor,float>::GetCurrentMovementDelta
float PlayerControllerXSmoothedChannel::GetCurrentMovementDelta(const Actor* actor)
{
    bool acceptInput = false;
    actor->animationGraphManagerHolder.vtable->GetGraphVariable(
        &actor->animationGraphManagerHolder, 15u, &acceptInput);
    if (acceptInput)
    {
        float delta = DAT_1459da218->LookInputX * 180.0f;
        if (fabsf(delta) <= 1.0f)
            return 0.0f;

        delta += LastMovementDelta;
        if (delta > 180.0f)
            return 180.0f;
        if (delta < -180.0f)
            return -180.0f;
        return delta;
    }
    return 0.0f;
}
}   // namespace f4m_140f63f00
