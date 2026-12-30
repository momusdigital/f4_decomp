// Functions of game/interface/hud/XPChangeData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "shared/XPChangeData.h"

// @f4 0x140ae5770  game/interface/hud/XPChangeData.cpp:27

XPChangeData* XPChangeData_ctor(XPChangeData* self, uint32_t aPlayerLevel, float aIntialExperiencePoints, float aExperiencePointsAdded, bool aSyncedXP)
{
    self->PlayerLevel = aPlayerLevel;
    self->InitialExperiencePoints = aIntialExperiencePoints;
    self->ExperiencePointsAdded = aExperiencePointsAdded;
    self->SyncedXP = aSyncedXP;
    return self;
}
