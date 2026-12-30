// Functions of game/interface/hud/HUDPlayerHealthMeter in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a81740  game/interface/hud/HUDPlayerHealthMeter.cpp:31
// src: reasoned name. The object the getter returns: its part at +0xd8.
struct LevelSource {
    char unk00[0xd8];
    void* part;  // D8
};

LevelSource* BSTSingletonImplicit_ActorValue_QInstance();      // returns the source object
float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* part);   // reads the level from the part

// src: reasoned name. Whether the source's level is below full.
bool HUDMenuUtils_ShouldShowHealthBar()
{
    return HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_ActorValue_QInstance()->part) < 100.0f;
}
