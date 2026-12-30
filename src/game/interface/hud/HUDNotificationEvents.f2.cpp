// Functions of game/interface/hud/HUDNotificationEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a64350  game/interface/hud/HUDNotificationEvents.cpp:39
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    uint8_t unk08;
    uint8_t unk09;
};

extern "C" bool ExperienceMeterDisplayData_operator_eq(TargetStruct* self, TargetStruct* arRHS)
{
    if (self->unk00 == arRHS->unk00)
    {
        if (self->unk04 == arRHS->unk04)
        {
            if (self->unk08 == arRHS->unk08)
            {
                if (self->unk09 != 0)
                {
                    return true;
                }
            }
        }
    }

    return false;
}

// @f4 0x140a64420  game/interface/hud/HUDNotificationEvents.cpp:68
extern "C" bool XPChangeData_operator_eq(void* self, void* other);

struct Cls {
    uint8_t unk00[0x10];
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
};

extern "C" bool ExperienceModelData_operator_eq(Cls* self, Cls* arRHS)
{
    if (XPChangeData_operator_eq(self, arRHS) &&
        self->f10 == arRHS->f10 &&
        self->f14 == arRHS->f14 &&
        self->f18 == arRHS->f18 &&
        self->f1c == arRHS->f1c &&
        self->f20 == arRHS->f20 &&
        self->f24 == arRHS->f24) {
        return true;
    }
    return false;
}
