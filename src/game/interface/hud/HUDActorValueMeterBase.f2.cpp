// Functions of game/interface/hud/HUDActorValueMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>

// @f4 0x140a0da30  game/interface/hud/HUDActorValueMeterBase.cpp:30
class ActorValueInfo;

struct ActorValueOwner;

struct ActorValueVTable
{
    uint64_t slot00;
    float (*getActorValue)(ActorValueOwner* self, ActorValueInfo const& info);
    uint64_t slot10, slot18, slot20, slot28, slot30;
    float (*getAdjustedMaximum)(ActorValueOwner* self, int type, ActorValueInfo const& info);
};

struct ActorValueOwner
{
    ActorValueVTable* vtable;
};

struct GlobalState
{
    uint64_t pad00, pad08, pad10, pad18, pad20, pad28, pad30, pad38, pad40, pad48, pad50;
    ActorValueOwner actorValues;
};

extern "C" {
extern GlobalState* pPlayer_2;
extern float real_42c80000;
extern float real_38d1b717;
}

namespace HUDMenuUtils
{
float CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo);
}

// src: PC_PDB_2019 0x140a0da30
float HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo)
{
    float current = pPlayer_2->actorValues.vtable->getActorValue(
        &pPlayer_2->actorValues, arInfo);
    if (current > 0.0f)
    {
    }
    else
    {
        current = 0.0f;
    }

    ActorValueOwner* owner = &pPlayer_2->actorValues;
    float maximum = owner->vtable->getActorValue(owner, arInfo);
    float adjusted = owner->vtable->getAdjustedMaximum(owner, 2, arInfo);
    float range = maximum - adjusted;

    float result;
    if (range > 0.0f)
    {
        float magnitude = fabsf(range);
        if (magnitude > real_38d1b717)
            result = current / range * real_42c80000;
        else
            result = real_42c80000;
    }
    else
    {
        result = real_42c80000;
    }
    return result;
}
