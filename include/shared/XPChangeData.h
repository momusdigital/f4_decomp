#pragma once
#include "f4_common.h"

// An experience change shown by the HUD.  src: PC_PDB_2019 XPChangeData
struct XPChangeData {
    uint32_t PlayerLevel;
    float InitialExperiencePoints;
    float ExperiencePointsAdded;
    bool SyncedXP;
};
