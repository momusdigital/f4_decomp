// Functions of bspathfinding/MovementTweenerAgentFixedDelta in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/IMovementTweenerAgent.h"
#include "shared/IMovementSetCorrectionData.h"
#include "shared/IMovementQueryTweenerState.h"
#include "IMovementState.h"
#include "types/MovementAgent.h"

// @f4 0x1424f8a40  bspathfinding/MovementTweenerAgentFixedDelta.cpp:263
struct Bounds
{
    uint8_t unknown000[8];
    float unknown008;
    uint8_t unknown00c[0x4c];
    float unknown058;
    float unknown05c;
    float unknown060;
    float unknown064;
};

bool MovementTweenerAgentFixedDelta_GetTweenerActive(Bounds* bounds)
{
    float lower = bounds->unknown060;
    float upper = bounds->unknown058;
    if (upper >= lower)
        upper = lower;

    float value = bounds->unknown008;
    if (value >= upper)
    {
        float lowZ = bounds->unknown064;
        float highZ = bounds->unknown05c;
        if (highZ <= lowZ)
            highZ = lowZ;

        if (value < highZ)
            return true;
    }
    return false;
}

// @f4 0x1424f8ab0  bspathfinding/MovementTweenerAgentFixedDelta.cpp:295
struct NiPoint3
{
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    NiPoint3 operator-(const NiPoint3& rhs) const {
        return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
    float LengthSquared() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 NiPoint3_ZERO;
extern float fSmallAngleSpeedS_MovementTweenerAgentFixedDelta;

struct MovementTweenerAgent : MovementAgent, IMovementTweenerAgent, IMovementSetCorrectionData, IMovementQueryTweenerState {
    float elapsed;
};
struct MovementTweenerAgentFixedDelta : MovementTweenerAgent {
    NiPoint3 positionCorrection, position, velocity;
    NiPoint3 rotationCorrection, rotation, angularVelocity;
    float positionStart, positionEnd, rotationStart, rotationEnd, sampleTime;
};

// src: RTTI and the movement correction interface caller
void SetFixedDeltaCorrection(MovementTweenerAgentFixedDelta& agent,
                             const NiPoint3& arTranslation, const NiPoint3& arRotation,
                             const NiPoint3& arStartVelocity, const NiPoint3& arEndVelocity,
                             const NiPoint3& arStartRotSpeed, const NiPoint3& arEndRotSpeed,
                             float afStartTime, float afEndTime, float afStartRotateTime,
                             float afEndRotateTime, float afClipTime)
{
    float positionDuration = afEndTime - afStartTime;
    if (positionDuration > 0.0f) {
        agent.positionStart = afStartTime;
        agent.positionEnd = afEndTime;
        agent.sampleTime = afClipTime;
        agent.elapsed = 0.0f;
        float inverse = 1.0f / positionDuration;
        agent.positionCorrection = (arTranslation - arEndVelocity * (afClipTime - afEndTime)) * inverse;
        agent.position = arStartVelocity;
        agent.velocity = arEndVelocity;
        if (arEndVelocity.LengthSquared() < 0.1f * 0.1f)
            agent.velocity = NiPoint3_ZERO;
    } else {
        agent.positionCorrection = NiPoint3_ZERO;
        agent.position = NiPoint3_ZERO;
        agent.velocity = NiPoint3_ZERO;
        agent.positionStart = agent.positionEnd = 0.0f;
        agent.elapsed = 0.0f;
        agent.sampleTime = 0.0f;
    }
    float rotationDuration = afEndRotateTime - afStartRotateTime;
    if (rotationDuration > 0.0f) {
        agent.rotationStart = afStartRotateTime;
        agent.rotationEnd = afEndRotateTime;
        agent.sampleTime = afClipTime;
        float inverse = 1.0f / rotationDuration;
        agent.rotationCorrection = (arRotation - arEndRotSpeed * (afClipTime - afEndRotateTime)) * inverse;
        agent.rotation = arStartRotSpeed;
        agent.angularVelocity = arEndRotSpeed;
        if (agent.angularVelocity.LengthSquared() < fSmallAngleSpeedS_MovementTweenerAgentFixedDelta * fSmallAngleSpeedS_MovementTweenerAgentFixedDelta)
            agent.angularVelocity = NiPoint3_ZERO;
    } else {
        agent.rotationCorrection = NiPoint3_ZERO;
        agent.rotation = NiPoint3_ZERO;
        agent.angularVelocity = NiPoint3_ZERO;
        agent.rotationStart = agent.rotationEnd = 0.0f;
    }
}
