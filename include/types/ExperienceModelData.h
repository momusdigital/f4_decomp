// ExperienceModelData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/XPChangeData.h"

struct ExperienceModelData
{
public:
    XPChangeData ChangeData;   // 0x0
    float FinalExperiencePoints;   // 0x10
    float CurrentLevelThreshhold;   // 0x14
    float NextLevelThresshold;   // 0x18
    float PointsInThisLevel;   // 0x1c
    float InitialLevelProgress;   // 0x20
    float FinalLevelProgress;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float ConvertProgressToExperience(float) const;
};   // 0x28
