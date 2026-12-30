// Functions of game/interface/menus/StatsMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x140bc4b60  game/interface/menus/StatsMenuUtils.cpp:72
namespace ns_nsStatsMenuUtils_ActorValueDamaged {
// nsStatsMenuUtils_ActorValueDamaged: asks the manager at pPlayer_2 (its interface at +0x58) for a float about the given object
// and reports whether that value is zero (within 0.0001).
// src: reasoned (name unknown)

struct Subject;

struct Actor {
    virtual void  Unk00();
    virtual float GetFormComponentType(Subject* a_subject);  // 08
};

struct Manager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Actor source;  // 58
};

extern Manager* pPlayer_2;
bool nsStatsMenuUtils_ActorValueDamaged(Subject* arActorValue)
{
    return fabsf(pPlayer_2->source.GetFormComponentType(arActorValue)) <= 0.0001f;
}
}   // namespace ns_nsStatsMenuUtils_ActorValueDamaged

// @f4 0x140bc4c00  game/interface/menus/StatsMenuUtils.cpp:85
namespace ns_nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal {
struct Source {
    uint8_t unknown000[0x1d0];
    uint64_t unknown1d0;
};

struct Actor {
    virtual void unknown000();
    virtual float GetFormComponentType(uint64_t value);
};

struct Object {
    uint8_t unknown000[0x58];
    Actor unknown058;
};

extern Object* pPlayer_2;
extern float fLethalRads_uValue_str;
extern float real_3f800000;

Source* BSTSingletonImplicit_ActorValue_QInstance();

float nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal()
{
    Object* object = pPlayer_2;
    float divisor = fLethalRads_uValue_str;
    Source* source = BSTSingletonImplicit_ActorValue_QInstance();
    float value = object->unknown058.GetFormComponentType(source->unknown1d0);
    float maxValue = real_3f800000;
    float quotient = value / divisor;
    if (quotient > maxValue)
        quotient = maxValue;
    else if (quotient < 0.0f)
        quotient = 0.0f;
    return quotient;
}
}   // namespace ns_nsStatsMenuUtils_CalculateRadiationDamagePercentOfLethal
