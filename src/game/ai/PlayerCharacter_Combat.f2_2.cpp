// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x140f014f0  game/ai/PlayerCharacter_Combat.cpp:1695
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; }
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    NiPoint3A operator-(const NiPoint3A& p) const {
        return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&p.x));
    }
    float dot(const NiPoint3& p) const { return x*p.x + y*p.y + z*p.z; }
};
struct NiMatrix3 {
    NiPoint3A rows[3];
    NiPoint3 rotate(const NiPoint3& v) const {
        NiPoint3 r = {
            v.x*rows[0].x + v.y*rows[1].x + v.z*rows[2].x,
            v.x*rows[0].y + v.y*rows[1].y + v.z*rows[2].y,
            v.x*rows[0].z + v.y*rows[1].z + v.z*rows[2].z
        };
        return r;
    }
};
struct Actor { char referenceData[0xd0]; NiPoint3A position; };
struct ActorTargetFinder {
    char state[0x10];
    NiPoint3 origin;
    NiPoint3 previous;
    NiPoint3 direction;
    char directionState[0x14];
    bool bIsValid;
};
extern float fMagnetismFalloffBorderMinRange_uValue_str, fMagnetismFalloffBorderMaxRange_uValue_str, fMagnetismMinActorWidth_uValue_str, fMagnetismFalloffBorderMaxMult_uValue_str, fMagnetismFalloffBorderMinMult_uValue_str;
extern float Actor_GetWidth(Actor*);
extern void NiMatrix3_FromEulerAnglesZXY(NiMatrix3*, float, float, float);

static float clamp(float const& value, float const& low, float const& high) {
    if (value > high) return high;
    if (value < low) return low;
    return value;
}

void PlayerMagnetismUtil_ActorTargetFinder_CalculateMagnetism(const ActorTargetFinder& test, float& arfFalloffMult, const NiPoint3& arRotationDelta, Actor* apActor, float afMagnetismFalloffBorder) {
    arfFalloffMult = 1.0f;
    if (apActor && test.bIsValid) {
        NiPoint3A delta = apActor->position - NiPoint3A(test.origin);
        float distance = sqrtf(delta.dot(delta));
        if (distance > fMagnetismFalloffBorderMaxRange_uValue_str) distance = fMagnetismFalloffBorderMaxRange_uValue_str;
        else if (distance < fMagnetismFalloffBorderMinRange_uValue_str) distance = fMagnetismFalloffBorderMinRange_uValue_str;
        float fraction = (distance - fMagnetismFalloffBorderMinRange_uValue_str) / (fMagnetismFalloffBorderMaxRange_uValue_str - fMagnetismFalloffBorderMinRange_uValue_str);
        float scale = fraction * (fMagnetismFalloffBorderMaxMult_uValue_str - fMagnetismFalloffBorderMinMult_uValue_str) + fMagnetismFalloffBorderMinMult_uValue_str;
        float minimumRadius = fMagnetismMinActorWidth_uValue_str;
        float radius = Actor_GetWidth(apActor);
        float limit = ((minimumRadius > radius ? minimumRadius : radius) * 0.5f + afMagnetismFalloffBorder) * scale;
        if (limit > 0.0f) {
            NiMatrix3 deltaRot;
            NiMatrix3_FromEulerAnglesZXY(&deltaRot, arRotationDelta.z, arRotationDelta.x, 0.0f);
            float projection = delta.dot(deltaRot.rotate(test.direction));
            projection = clamp(projection, -limit, limit);
            arfFalloffMult = 1.0f - powf(fabsf(projection) / limit, 0.7f);
        }
    }
}
