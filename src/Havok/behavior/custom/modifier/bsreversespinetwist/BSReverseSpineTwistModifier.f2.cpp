// Functions of Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "hkbContext.h"
#include "types/BSSpringState.h"

// @f4 0x141f740e0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:148


float BSSpringState_Update(BSSpringState* spring, float timestep, float maxZRotation, float maxTurnDelta);

struct BSReverseSpineTwistModifier {
    void** vtable;
    uint8_t pad_08[0xac];
    float m_RunSpeed;
    float m_WalkSpeed;
    float m_MaxZRotationRun;
    float m_MaxZRotationWalk;
    float m_MaxTurnDeltaRun;
    float m_MaxTurnDeltaWalk;
    float m_IN_Speed;
    BSSpringState m_SpringZ;
};

static inline float Clamp(float val, float minVal, float maxVal)
{
    return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&val), _mm_load_ss(&minVal)), _mm_load_ss(&maxVal)));
}

void BSReverseSpineTwistModifier_update(BSReverseSpineTwistModifier* self, const hkbContext& __formal, float timestep)
{
    float runSpeed = self->m_RunSpeed;
    float walkSpeed = self->m_WalkSpeed;
    float speedRange = runSpeed - walkSpeed;
    if (speedRange > 0.0f) {
        float clampedSpeed = Clamp(self->m_IN_Speed, walkSpeed, runSpeed);
        float t = (clampedSpeed - walkSpeed) / speedRange;
        float maxTurnDelta = self->m_MaxTurnDeltaWalk - fabsf(self->m_MaxTurnDeltaRun - self->m_MaxTurnDeltaWalk) * t;
        float maxZRotation = self->m_MaxZRotationWalk - fabsf(self->m_MaxZRotationRun - self->m_MaxZRotationWalk) * t;
        BSSpringState_Update(&self->m_SpringZ, timestep, maxZRotation, maxTurnDelta);
    }
}
