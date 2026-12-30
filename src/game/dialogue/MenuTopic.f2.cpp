// Functions of game/dialogue/MenuTopic in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/MenuTopicManager.h"

// @f4 0x140ca3090  game/dialogue/MenuTopic.cpp:657
extern "C" {
    extern float real_c0000000;
}


extern "C" bool MenuTopicManager_StopRotation(MenuTopicManager* self)
{
    if (self->fReLookTimer == real_c0000000)
    {
        return true;
    }
    self->fReLookTimer = -1.0f;
    return false;
}
