// Functions of game/ai/animation/ActorAnimationChannels in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <float.h>
#include "BSFixedString.h"

// @f4 0x140f63f00  game/ai/animation/ActorAnimationChannels.cpp:760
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

extern PlayerControlsView* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// PlayerControllerXSmoothedChannel_Actor_float_GetCurrentMovementDelta // src: PDB 1.10.155 PlayerControllerXSmoothedChannel<Actor,float>::GetCurrentMovementDelta
float PlayerControllerXSmoothedChannel::GetCurrentMovementDelta(const Actor* actor)
{
    bool acceptInput = false;
    actor->animationGraphManagerHolder.vtable->GetGraphVariable(
        &actor->animationGraphManagerHolder, 15u, &acceptInput);
    if (acceptInput)
    {
        float delta = BSTSingletonSDMBase_pinstanceS_PlayerControls->LookInputX * 180.0f;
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
