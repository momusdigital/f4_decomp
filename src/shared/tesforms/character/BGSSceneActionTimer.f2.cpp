// Functions of shared/tesforms/character/BGSSceneActionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14059d200  shared/tesforms/character/BGSSceneActionTimer.cpp:201
float CombatFormulas_GetRandomBetween(float, float);

float BGSSceneActionTimer_StartAction(uint64_t self)
{
    const float value61 = *reinterpret_cast<const float*>(self + 0x20);
    const float value111 = *reinterpret_cast<const float*>(self + 0x24);
    *reinterpret_cast<uint8_t*>(self + 0x14) = (*reinterpret_cast<const uint8_t*>(self + 0x14) | 1);
    *reinterpret_cast<float*>(self + 0x30) = value61;
    if (value61 == value111) {
        return value111;
    } else {
        const float callResult331 = CombatFormulas_GetRandomBetween(value111, value61);
        *reinterpret_cast<float*>(self + 0x30) = callResult331;
        return callResult331;
    }
}

// @f4 0x14059d380  shared/tesforms/character/BGSSceneActionTimer.cpp:228
extern "C" float appTimer_fDelta;

struct BGSSceneActionTimer_UpdateAction_Object
{
    void* vtable;
    uint8_t unk08[0x20];
    float unk28;
    uint8_t unk2c[0x4];
    float unk30;
};

typedef void (*VFn_98)(void* self);

extern "C" void BGSSceneActionTimer_UpdateAction(BGSSceneActionTimer_UpdateAction_Object* self)
{
    float val = appTimer_fDelta + self->unk28;
    if (val < self->unk30)
    {
        self->unk28 = val;
        return;
    }
    self->unk28 = val;
    VFn_98* vtable = *(VFn_98**)self;
    vtable[0x98 / 8](self);
}

// @f4 0x14059d5e0  shared/tesforms/character/BGSSceneActionTimer.cpp:326
namespace ns_BGSSceneActionTimer_ComputeSeconds {
// An interpolator keeping its current and target values.  src: reasoned name
struct BGSSceneActionTimer {
    uint8_t pad00[0x20];
    float   fSeconds;   // +0x20
    float   fMinSeconds;    // +0x24
    uint8_t pad28[8];
    float   fCurrentSeconds;    // +0x30
    void ComputeSeconds();
};

// src: reasoned name
extern "C" float CombatFormulas_GetRandomBetween(float target, float current);

// Seeds the output from the current value and recomputes it when the target
// differs.  src: reasoned name
void BGSSceneActionTimer::ComputeSeconds()
{
    float current = fSeconds;
    float target = fMinSeconds;
    fCurrentSeconds = current;
    if (current != target)
        fCurrentSeconds = CombatFormulas_GetRandomBetween(target, current);
}
}   // namespace ns_BGSSceneActionTimer_ComputeSeconds
