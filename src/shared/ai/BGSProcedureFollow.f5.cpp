// Functions of shared/ai/BGSProcedureFollow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a5b250  shared/ai/BGSProcedureFollow.cpp:75
// src: PC_PDB_2019 0x142a5b250: fDefaultTimeAheadToCalculateGoalS. One definition, two functions: its dynamic initializer 0x142a5b250 and its atexit
// destructor 0x142bba380.
SettingT<INISettingCollection> fDefaultTimeAheadToCalculateGoalS("fDefaultTimeAheadToCalculateGoal:Pathfinding", 2.0f);

// @f4 0x142a5b2c0  shared/ai/BGSProcedureFollow.cpp:74
// src: PC_PDB_2019 0x142a5b2c0: fDistanceToStopMultiplierToBuildNewPathS. One definition, two functions: its dynamic initializer 0x142a5b2c0 and its atexit
// destructor 0x142bba3c0.
SettingT<INISettingCollection> fDistanceToStopMultiplierToBuildNewPathS("fDistanceToStopMultiplierToBuildNewPath:Pathfinding", 1.2f);

// @f4 0x142a5b330  shared/ai/BGSProcedureFollow.cpp:82
// src: PC_PDB_2019 0x142a5b330: fFollowingCompanionFailsAtDistanceRatio. One definition, two functions: its dynamic initializer 0x142a5b330 and its atexit
// destructor 0x142bba400.
SettingT<INISettingCollection> fFollowingCompanionFailsAtDistanceRatio("fFollowingCompanionFailsAtDistanceRatio", 2.0f);

// @f4 0x142a5b3a0  shared/ai/BGSProcedureFollow.cpp:83
// src: PC_PDB_2019 0x142a5b3a0: fFollowingCompanionPreferredWarpDistance. One definition, two functions: its dynamic initializer 0x142a5b3a0 and its atexit
// destructor 0x142bba440.
SettingT<INISettingCollection> fFollowingCompanionPreferredWarpDistance("fFollowingCompanionPreferredWarpDistance", 400.0f);

// @f4 0x142a5b450  shared/ai/BGSProcedureFollow.cpp:72
// src: PC_PDB_2019 0x142a5b450: fMaxSpeedPercentageReachedToMakeNewPathS. One definition, two functions: its dynamic initializer 0x142a5b450 and its atexit
// destructor 0x142bba480.
SettingT<INISettingCollection> fMaxSpeedPercentageReachedToMakeNewPathS("fMaxSpeedPercentageReachedToMakeNewPath:Pathfinding", 0.1f);

// @f4 0x142a5b4c0  shared/ai/BGSProcedureFollow.cpp:77
// src: PC_PDB_2019 0x142a5b4c0: fMaxTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b4c0 and its atexit
// destructor 0x142bba4c0.
SettingT<INISettingCollection> fMaxTimeToStartMovingS("fMaxTimeToStartMoving:Pathfinding", 1.0f);

// @f4 0x142a5b530  shared/ai/BGSProcedureFollow.cpp:76
// src: PC_PDB_2019 0x142a5b530: fMinTimeToStartMovingS. One definition, two functions: its dynamic initializer 0x142a5b530 and its atexit
// destructor 0x142bba500.
SettingT<INISettingCollection> fMinTimeToStartMovingS("fMinTimeToStartMoving:Pathfinding", 0.25f);

// @f4 0x142a5b5a0  shared/ai/BGSProcedureFollow.cpp:73
// src: PC_PDB_2019 0x142a5b5a0: fPathDistanceOnNewPathToCheckSpeedS. One definition, two functions: its dynamic initializer 0x142a5b5a0 and its atexit
// destructor 0x142bba540.
SettingT<INISettingCollection> fPathDistanceOnNewPathToCheckSpeedS("fDistanceToCheck:Pathfinding", 100.0f);

// @f4 0x142a5b610  shared/ai/BGSProcedureFollow.cpp:79
// src: PC_PDB_2019 0x142a5b610: fPercentageOfRadiusToStartPathingIntoRequestS. One definition, two functions: its dynamic initializer 0x142a5b610 and its atexit
// destructor 0x142bba580.
SettingT<INISettingCollection> fPercentageOfRadiusToStartPathingIntoRequestS("fPercentageOfRadiusToStartPathingIntoRequest:Pathfinding", 0.8f);

// @f4 0x142a5b680  shared/ai/BGSProcedureFollow.cpp:78
// src: PC_PDB_2019 0x142a5b680: fPrecentageMinRadiusToGetFollowersToS. One definition, two functions: its dynamic initializer 0x142a5b680 and its atexit
// destructor 0x142bba5c0.
SettingT<INISettingCollection> fPrecentageMinRadiusToGetFollowersToS("fPrecentageMinRadiusToGetFollowersTo:Pathfinding", 0.9f);
