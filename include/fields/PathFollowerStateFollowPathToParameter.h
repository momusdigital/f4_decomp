#pragma once
// The members of PathFollowerStateFollowPathToParameter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct PathFollowerStateFollowPathToParameter
{
    char pad00[0x10];
    float GoalPosition_x;   // 0x10
    float GoalPosition_y;   // 0x14
    float GoalPosition_z;   // 0x18
    char pad1c[0x4];
    void *pEndReachedFunctor;   // 0x20
    void *spAnimationAtEndParameter_pPtr;   // 0x28
    float fNextNodeSpeed;   // 0x30
    float fNextNodeParameter;   // 0x34
    bool bActorVectorToPathContributing;   // 0x38
    bool bPassedParameterIsGoal;   // 0x39
    bool bNextNodeSpeedNormalized;   // 0x3a
    char pad3b[0x5];
};
}
