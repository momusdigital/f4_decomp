// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140ae5790  game/interface/hud/XPChangeData.cpp:32
struct TargetStruct
{
    uint32_t unk00;
    float unk04;
    float unk08;
    uint8_t unk0c;
};

extern "C" bool XPChangeData_operator_eq(TargetStruct* self, TargetStruct* arRHS)
{
    if (self->unk00 == arRHS->unk00)
    {
        if (self->unk04 == arRHS->unk04)
        {
            if (self->unk08 == arRHS->unk08)
            {
                if (self->unk0c == arRHS->unk0c)
                {
                    return true;
                }
            }
        }
    }

    return false;
}
