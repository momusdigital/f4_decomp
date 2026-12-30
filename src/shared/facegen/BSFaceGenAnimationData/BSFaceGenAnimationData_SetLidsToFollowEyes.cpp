#include "f4_common.h"
#include "BSFaceGenAnimationData.h"

extern float fLidsFollowingEyesScale_uValue_str;   // the scale of the lids' movement: a game setting's value (its name is not in the symbol map)

// Has the eyelids follow the eyes by the given amount; a change asks for an update.
// src: PC_PDB_2019 (the name, as the caller's copy declares it, and the parameter name afEyeUpDown, which the private copy
// removed from the f4blk_0_f2 unit carried - reported by RedWatchWanderer on #6, replacing the invented afValue);
// the body was matched from the code
void BSFaceGenAnimationData::SetLidsToFollowEyes(float afEyeUpDown)
{
    if (!(afEyeUpDown == fLidsFollowingEyes)) {
        const float fScale = fLidsFollowingEyesScale_uValue_str;
        bMustUpdate = true;
        fLidsFollowingEyes = fScale * afEyeUpDown;
    }
}
