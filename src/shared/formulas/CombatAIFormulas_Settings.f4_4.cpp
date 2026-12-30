// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b85c90
// src: PC_PDB_2019 0x1429ff010: fCombatFlankingDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff010 and its atexit
// destructor 0x142b85c90.
SettingT<GameSettingCollection> fCombatFlankingDistanceMin("fCombatFlankingDistanceMin", 64.0f);

// @f4 0x142b85cd0
// src: PC_PDB_2019 0x1429ff080: fCombatFlankingDistractChanceMax. One definition, two functions: its dynamic initializer 0x1429ff080 and its atexit
// destructor 0x142b85cd0.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMax("fCombatFlankingDistractChanceMax", 1.0f);

// @f4 0x142b85d10
// src: PC_PDB_2019 0x1429ff0f0: fCombatFlankingDistractChanceMin. One definition, two functions: its dynamic initializer 0x1429ff0f0 and its atexit
// destructor 0x142b85d10.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMin("fCombatFlankingDistractChanceMin", 0.33f);

// @f4 0x142b85d50
// src: PC_PDB_2019 0x1429ff160: fCombatFlankingDistractDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff160 and its atexit
// destructor 0x142b85d50.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMax("fCombatFlankingDistractDistanceMax", 512.0f);

// @f4 0x142b85d90
// src: PC_PDB_2019 0x1429ff1d0: fCombatFlankingDistractDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff1d0 and its atexit
// destructor 0x142b85d90.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin("fCombatFlankingDistractDistanceMin", 64.0f);

// @f4 0x142b85dd0
// src: PC_PDB_2019 0x1429ff240: fCombatFlankingDistractSwitchDirectionChance. One definition, two functions: its dynamic initializer 0x1429ff240 and its atexit
// destructor 0x142b85dd0.
SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance("fCombatFlankingDistractSwitchDirectionChance", 0.5f);

// @f4 0x142b85e10
// src: PC_PDB_2019 0x1429ff2b0: fCombatFlankingDistractTargetLifeTimeMax. One definition, two functions: its dynamic initializer 0x1429ff2b0 and its atexit
// destructor 0x142b85e10.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMax("fCombatFlankingDistractTargetLifeTimeMax", 20.0f);

// @f4 0x142b85e50
// src: PC_PDB_2019 0x1429ff320: fCombatFlankingDistractTargetLifeTimeMin. One definition, two functions: its dynamic initializer 0x1429ff320 and its atexit
// destructor 0x142b85e50.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMin("fCombatFlankingDistractTargetLifeTimeMin", 4.0f);

// @f4 0x142b85e90
// src: PC_PDB_2019 0x1429ff390: fCombatFlankingDistractUpdateDistance. One definition, two functions: its dynamic initializer 0x1429ff390 and its atexit
// destructor 0x142b85e90.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance("fCombatFlankingDistractUpdateDistance", 256.0f);

// @f4 0x142b85ed0
// src: PC_PDB_2019 0x1429ff400: fCombatFlankingDistractUpdateTime. One definition, two functions: its dynamic initializer 0x1429ff400 and its atexit
// destructor 0x142b85ed0.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime("fCombatFlankingDistractUpdateTime", 0.5f);

// @f4 0x142b85f10
// src: PC_PDB_2019 0x1429ff470: fCombatFlankingDistractUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429ff470 and its atexit
// destructor 0x142b85f10.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax("fCombatFlankingDistractUpdateTimeMax", 5.0f);

// @f4 0x142b85f50
// src: PC_PDB_2019 0x1429ff4e0: fCombatFlankingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429ff4e0 and its atexit
// destructor 0x142b85f50.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax("fCombatFlankingGoalAngleFarMax", 30.0f);

// @f4 0x142b85f90
// src: PC_PDB_2019 0x1429ff550: fCombatFlankingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429ff550 and its atexit
// destructor 0x142b85f90.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance("fCombatFlankingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x142b85fd0
// src: PC_PDB_2019 0x1429ff5c0: fCombatFlankingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429ff5c0 and its atexit
// destructor 0x142b85fd0.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin("fCombatFlankingGoalAngleFarMin", 10.0f);

// @f4 0x142b86010
// src: PC_PDB_2019 0x1429ff630: fCombatFlankingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429ff630 and its atexit
// destructor 0x142b86010.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance("fCombatFlankingGoalAngleFarMinDistance", 384.0f);

// @f4 0x142b86050
// src: PC_PDB_2019 0x1429ff6a0: fCombatFlankingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429ff6a0 and its atexit
// destructor 0x142b86050.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear("fCombatFlankingGoalAngleNear", 180.0f);

// @f4 0x142b86090
// src: PC_PDB_2019 0x1429ff710: fCombatFlankingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff710 and its atexit
// destructor 0x142b86090.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax("fCombatFlankingGoalCheckDistanceMax", 512.0f);

// @f4 0x142b860d0
// src: PC_PDB_2019 0x1429ff780: fCombatFlankingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff780 and its atexit
// destructor 0x142b860d0.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin("fCombatFlankingGoalCheckDistanceMin", 256.0f);

// @f4 0x142b86110
// src: PC_PDB_2019 0x1429ff7f0: fCombatFlankingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429ff7f0 and its atexit
// destructor 0x142b86110.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult("fCombatFlankingGoalCheckDistanceMult", 0.75f);

// @f4 0x142b86150
// src: PC_PDB_2019 0x1429ff860: fCombatFlankingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429ff860 and its atexit
// destructor 0x142b86150.
SettingT<GameSettingCollection> fCombatFlankingLocationGridSize("fCombatFlankingLocationGridSize", 32.0f);

// @f4 0x142b86190
// src: PC_PDB_2019 0x1429ff8d0: fCombatFlankingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429ff8d0 and its atexit
// destructor 0x142b86190.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal("fCombatFlankingMaxTurnAngleGoal", 75.0f);

// @f4 0x142b861d0
// src: PC_PDB_2019 0x1429ff940: fCombatFlankingMaxTurnAngleMax. One definition, two functions: its dynamic initializer 0x1429ff940 and its atexit
// destructor 0x142b861d0.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax("fCombatFlankingMaxTurnAngleMax", 60.0f);

// @f4 0x142b86210
// src: PC_PDB_2019 0x1429ff9b0: fCombatFlankingMaxTurnAngleMin. One definition, two functions: its dynamic initializer 0x1429ff9b0 and its atexit
// destructor 0x142b86210.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin("fCombatFlankingMaxTurnAngleMin", 45.0f);

// @f4 0x142b86250
// src: PC_PDB_2019 0x1429ffa20: fCombatFlankingMaxTurnAngleRange. One definition, two functions: its dynamic initializer 0x1429ffa20 and its atexit
// destructor 0x142b86250.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange("fCombatFlankingMaxTurnAngleRange", 180.0f);

// @f4 0x142b86290
// src: PC_PDB_2019 0x1429ffa90: fCombatFlankingMaxTurnAngleStart. One definition, two functions: its dynamic initializer 0x1429ffa90 and its atexit
// destructor 0x142b86290.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart("fCombatFlankingMaxTurnAngleStart", 15.0f);

// @f4 0x142b862d0
// src: PC_PDB_2019 0x1429ffb00: fCombatFlankingNearDistance. One definition, two functions: its dynamic initializer 0x1429ffb00 and its atexit
// destructor 0x142b862d0.
SettingT<GameSettingCollection> fCombatFlankingNearDistance("fCombatFlankingNearDistance", 384.0f);

// @f4 0x142b86310
// src: PC_PDB_2019 0x1429ffb70: fCombatFlankingRotateAngle. One definition, two functions: its dynamic initializer 0x1429ffb70 and its atexit
// destructor 0x142b86310.
SettingT<GameSettingCollection> fCombatFlankingRotateAngle("fCombatFlankingRotateAngle", 135.0f);

// @f4 0x142b86350
// src: PC_PDB_2019 0x1429ffbe0: fCombatFlankingStalkRange. One definition, two functions: its dynamic initializer 0x1429ffbe0 and its atexit
// destructor 0x142b86350.
SettingT<GameSettingCollection> fCombatFlankingStalkRange("fCombatFlankingStalkRange", 256.0f);

// @f4 0x142b86390
// src: PC_PDB_2019 0x1429ffc50: fCombatFlankingStalkTimeMax. One definition, two functions: its dynamic initializer 0x1429ffc50 and its atexit
// destructor 0x142b86390.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax("fCombatFlankingStalkTimeMax", 10.0f);

// @f4 0x142b863d0
// src: PC_PDB_2019 0x1429ffcc0: fCombatFlankingStalkTimeMin. One definition, two functions: its dynamic initializer 0x1429ffcc0 and its atexit
// destructor 0x142b863d0.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin("fCombatFlankingStalkTimeMin", 0.01f);

// @f4 0x142b86410
// src: PC_PDB_2019 0x1429ffd30: fCombatFlankingStepDistanceGoalMultMax. One definition, two functions: its dynamic initializer 0x1429ffd30 and its atexit
// destructor 0x142b86410.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax("fCombatFlankingStepDistanceGoalMultMax", 0.25f);

// @f4 0x142b86450
// src: PC_PDB_2019 0x1429ffda0: fCombatFlankingStepDistanceGoalMultMin. One definition, two functions: its dynamic initializer 0x1429ffda0 and its atexit
// destructor 0x142b86450.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMin("fCombatFlankingStepDistanceGoalMultMin", 0.1f);

// @f4 0x142b86490
// src: PC_PDB_2019 0x1429ffe10: fCombatFlankingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429ffe10 and its atexit
// destructor 0x142b86490.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax("fCombatFlankingStepDistanceMax", 384.0f);

// @f4 0x142b864d0
// src: PC_PDB_2019 0x1429ffe80: fCombatFlankingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429ffe80 and its atexit
// destructor 0x142b864d0.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin("fCombatFlankingStepDistanceMin", 96.0f);

// @f4 0x142b86510
// src: PC_PDB_2019 0x1429ffef0: fCombatFlankingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429ffef0 and its atexit
// destructor 0x142b86510.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult("fCombatFlankingStepDistanceMult", 0.33f);

// @f4 0x142b86550
// src: PC_PDB_2019 0x1429fff60: fCombatFlankingVarianceMax. One definition, two functions: its dynamic initializer 0x1429fff60 and its atexit
// destructor 0x142b86550.
SettingT<GameSettingCollection> fCombatFlankingVarianceMax("fCombatFlankingVarianceMax", 0.5f);

// @f4 0x142b86590
// src: PC_PDB_2019 0x1429fffd0: fCombatFlankingVarianceMin. One definition, two functions: its dynamic initializer 0x1429fffd0 and its atexit
// destructor 0x142b86590.
SettingT<GameSettingCollection> fCombatFlankingVarianceMin("fCombatFlankingVarianceMin", 0.0f);

// @f4 0x142b865d0
// src: PC_PDB_2019 0x142a00040: fCombatFleeAllyDistanceMax. One definition, two functions: its dynamic initializer 0x142a00040 and its atexit
// destructor 0x142b865d0.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMax("fCombatFleeAllyDistanceMax", 4096.0f);

// @f4 0x142b86610
// src: PC_PDB_2019 0x142a000b0: fCombatFleeAllyDistanceMin. One definition, two functions: its dynamic initializer 0x142a000b0 and its atexit
// destructor 0x142b86610.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMin("fCombatFleeAllyDistanceMin", 1536.0f);

// @f4 0x142b86650
// src: PC_PDB_2019 0x142a00120: fCombatFleeAllyRadius. One definition, two functions: its dynamic initializer 0x142a00120 and its atexit
// destructor 0x142b86650.
SettingT<GameSettingCollection> fCombatFleeAllyRadius("fCombatFleeAllyRadius", 64.0f);

// @f4 0x142b86690
// src: PC_PDB_2019 0x142a00190: fCombatFleeCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a00190 and its atexit
// destructor 0x142b86690.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMax("fCombatFleeCoverDistanceMax", 2048.0f);

// @f4 0x142b866d0
// src: PC_PDB_2019 0x142a00200: fCombatFleeCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a00200 and its atexit
// destructor 0x142b866d0.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin("fCombatFleeCoverDistanceMin", 1024.0f);

// @f4 0x142b86710
// src: PC_PDB_2019 0x142a00270: fCombatFleeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a00270 and its atexit
// destructor 0x142b86710.
SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance("fCombatFleeCoverSearchDistance", 4096.0f);

// @f4 0x142b86750
// src: PC_PDB_2019 0x142a002e0: fCombatFleeCoverSearchRadius. One definition, two functions: its dynamic initializer 0x142a002e0 and its atexit
// destructor 0x142b86750.
SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius("fCombatFleeCoverSearchRadius", 3072.0f);

// @f4 0x142b86790
// src: PC_PDB_2019 0x142a00350: fCombatFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a00350 and its atexit
// destructor 0x142b86790.
SettingT<GameSettingCollection> fCombatFleeDistanceExterior("fCombatFleeDistanceExterior", 4096.0f);

// @f4 0x142b867d0
// src: PC_PDB_2019 0x142a003c0: fCombatFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a003c0 and its atexit
// destructor 0x142b867d0.
SettingT<GameSettingCollection> fCombatFleeDistanceInterior("fCombatFleeDistanceInterior", 2048.0f);

// @f4 0x142b86810
// src: PC_PDB_2019 0x142a00430: fCombatFleeDoorDistanceMax. One definition, two functions: its dynamic initializer 0x142a00430 and its atexit
// destructor 0x142b86810.
SettingT<GameSettingCollection> fCombatFleeDoorDistanceMax("fCombatFleeDoorDistanceMax", 1024.0f);

// @f4 0x142b86850
// src: PC_PDB_2019 0x142a004a0: fCombatFleeDoorTargetCheckDistance. One definition, two functions: its dynamic initializer 0x142a004a0 and its atexit
// destructor 0x142b86850.
SettingT<GameSettingCollection> fCombatFleeDoorTargetCheckDistance("fCombatFleeDoorTargetCheckDistance", 128.0f);

// @f4 0x142b86890
// src: PC_PDB_2019 0x142a00510: fCombatFleeInitialDoorRestrictChance. One definition, two functions: its dynamic initializer 0x142a00510 and its atexit
// destructor 0x142b86890.
SettingT<GameSettingCollection> fCombatFleeInitialDoorRestrictChance("fCombatFleeInitialDoorRestrictChance", 0.75f);

// @f4 0x142b868d0
// src: PC_PDB_2019 0x142a00580: fCombatFleeLastDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a00580 and its atexit
// destructor 0x142b868d0.
SettingT<GameSettingCollection> fCombatFleeLastDoorRestrictTime("fCombatFleeLastDoorRestrictTime", 30.0f);

// @f4 0x142b86910
// src: PC_PDB_2019 0x142a005f0: fCombatFleePanicChance. One definition, two functions: its dynamic initializer 0x142a005f0 and its atexit
// destructor 0x142b86910.
SettingT<GameSettingCollection> fCombatFleePanicChance("fCombatFleePanicChance", 0.5f);

// @f4 0x142b86950
// src: PC_PDB_2019 0x142a00660: fCombatFleeTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a00660 and its atexit
// destructor 0x142b86950.
SettingT<GameSettingCollection> fCombatFleeTargetAvoidRadius("fCombatFleeTargetAvoidRadius", 256.0f);

// @f4 0x142b86990
// src: PC_PDB_2019 0x142a006d0: fCombatFleeTargetGatherRadius. One definition, two functions: its dynamic initializer 0x142a006d0 and its atexit
// destructor 0x142b86990.
SettingT<GameSettingCollection> fCombatFleeTargetGatherRadius("fCombatFleeTargetGatherRadius", 3072.0f);

// @f4 0x142b869d0
// src: PC_PDB_2019 0x142a00740: fCombatFleeUseDoorChance. One definition, two functions: its dynamic initializer 0x142a00740 and its atexit
// destructor 0x142b869d0.
SettingT<GameSettingCollection> fCombatFleeUseDoorChance("fCombatFleeUseDoorChance", 0.33f);

// @f4 0x142b86a10
// src: PC_PDB_2019 0x142a007b0: fCombatFleeUseDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a007b0 and its atexit
// destructor 0x142b86a10.
SettingT<GameSettingCollection> fCombatFleeUseDoorRestrictTime("fCombatFleeUseDoorRestrictTime", 15.0f);

// @f4 0x142b86a50
// src: PC_PDB_2019 0x142a00820: fCombatFlightEffectiveDistance. One definition, two functions: its dynamic initializer 0x142a00820 and its atexit
// destructor 0x142b86a50.
SettingT<GameSettingCollection> fCombatFlightEffectiveDistance("fCombatFlightEffectiveDistance", 512.0f);

// @f4 0x142b86a90
// src: PC_PDB_2019 0x142a00890: fCombatFlightMinimumRange. One definition, two functions: its dynamic initializer 0x142a00890 and its atexit
// destructor 0x142b86a90.
SettingT<GameSettingCollection> fCombatFlightMinimumRange("fCombatFlightMinimumRange", 1536.0f);

// @f4 0x142b86ad0
// src: PC_PDB_2019 0x142a00900: fCombatFlyingAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a00900 and its atexit
// destructor 0x142b86ad0.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax("fCombatFlyingAttackChanceMax", 1.0f);

// @f4 0x142b86b10
// src: PC_PDB_2019 0x142a00970: fCombatFlyingAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a00970 and its atexit
// destructor 0x142b86b10.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin("fCombatFlyingAttackChanceMin", 0.0f);

// @f4 0x142b86b50
// src: PC_PDB_2019 0x142a009e0: fCombatFlyingAttackTargetDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a009e0 and its atexit
// destructor 0x142b86b50.
SettingT<GameSettingCollection> fCombatFlyingAttackTargetDistanceThreshold("fCombatFlyingAttackTargetDistanceThreshold", 256.0f);

// @f4 0x142b86b90
// src: PC_PDB_2019 0x142a00a50: fCombatFollowTargetAccelerationMult. One definition, two functions: its dynamic initializer 0x142a00a50 and its atexit
// destructor 0x142b86b90.
SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult("fCombatFollowTargetAccelerationMult", 5.0f);

// @f4 0x142b86bd0
// src: PC_PDB_2019 0x142a00ac0: fCombatFollowTargetAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00ac0 and its atexit
// destructor 0x142b86bd0.
SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle("fCombatFollowTargetAimConeAngle", 120.0f);

// @f4 0x142b86c10
// src: PC_PDB_2019 0x142a00b30: fCombatFollowTargetAvoidAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00b30 and its atexit
// destructor 0x142b86c10.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle("fCombatFollowTargetAvoidAimConeAngle", 90.0f);

// @f4 0x142b86c50
// src: PC_PDB_2019 0x142a00ba0: fCombatFollowTargetAvoidDistanceMult. One definition, two functions: its dynamic initializer 0x142a00ba0 and its atexit
// destructor 0x142b86c50.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult("fCombatFollowTargetAvoidDistanceMult", 1.0f);

// @f4 0x142b86c90
// src: PC_PDB_2019 0x142a00c10: fCombatFollowTargetCheckNearPathDistance. One definition, two functions: its dynamic initializer 0x142a00c10 and its atexit
// destructor 0x142b86c90.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance("fCombatFollowTargetCheckNearPathDistance", 96.0f);

// @f4 0x142b86cd0
// src: PC_PDB_2019 0x142a00c80: fCombatFollowTargetCheckNearPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a00c80 and its atexit
// destructor 0x142b86cd0.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistanceThreshold("fCombatFollowTargetCheckNearPathDistanceThreshold", 64.0f);

// @f4 0x142b86d10
// src: PC_PDB_2019 0x142a00cf0: fCombatFollowTargetDecelerationMult. One definition, two functions: its dynamic initializer 0x142a00cf0 and its atexit
// destructor 0x142b86d10.
SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult("fCombatFollowTargetDecelerationMult", 5.0f);

// @f4 0x142b86d50
// src: PC_PDB_2019 0x142a00d60: fCombatFollowTargetDesiredGoalAngle. One definition, two functions: its dynamic initializer 0x142a00d60 and its atexit
// destructor 0x142b86d50.
SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle("fCombatFollowTargetDesiredGoalAngle", 135.0f);

// @f4 0x142b86d90
// src: PC_PDB_2019 0x142a00dd0: fCombatFollowTargetLeaderMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00dd0 and its atexit
// destructor 0x142b86d90.
SettingT<GameSettingCollection> fCombatFollowTargetLeaderMatchSpeedTime("fCombatFollowTargetLeaderMatchSpeedTime", 1.0f);

// @f4 0x142b86dd0
// src: PC_PDB_2019 0x142a00e40: fCombatFollowTargetMatchAimDistanceMax. One definition, two functions: its dynamic initializer 0x142a00e40 and its atexit
// destructor 0x142b86dd0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMax("fCombatFollowTargetMatchAimDistanceMax", 1024.0f);

// @f4 0x142b86e10
// src: PC_PDB_2019 0x142a00eb0: fCombatFollowTargetMatchAimDistanceMin. One definition, two functions: its dynamic initializer 0x142a00eb0 and its atexit
// destructor 0x142b86e10.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMin("fCombatFollowTargetMatchAimDistanceMin", 768.0f);

// @f4 0x142b86e50
// src: PC_PDB_2019 0x142a00f20: fCombatFollowTargetMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00f20 and its atexit
// destructor 0x142b86e50.
SettingT<GameSettingCollection> fCombatFollowTargetMatchSpeedTime("fCombatFollowTargetMatchSpeedTime", 0.5f);

// @f4 0x142b86e90
// src: PC_PDB_2019 0x142a00f90: fCombatFollowTargetMatchStanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a00f90 and its atexit
// destructor 0x142b86e90.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMax("fCombatFollowTargetMatchStanceDistanceMax", 256.0f);

// @f4 0x142b86ed0
// src: PC_PDB_2019 0x142a01000: fCombatFollowTargetMatchStanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a01000 and its atexit
// destructor 0x142b86ed0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMin("fCombatFollowTargetMatchStanceDistanceMin", 128.0f);

// @f4 0x142b86f10
// src: PC_PDB_2019 0x142a01070: fCombatFollowTargetMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a01070 and its atexit
// destructor 0x142b86f10.
SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult("fCombatFollowTargetMinDistanceMult", 0.5f);

// @f4 0x142b86f50
// src: PC_PDB_2019 0x142a010e0: fCombatFollowTargetRetryTime. One definition, two functions: its dynamic initializer 0x142a010e0 and its atexit
// destructor 0x142b86f50.
SettingT<GameSettingCollection> fCombatFollowTargetRetryTime("fCombatFollowTargetRetryTime", 3.0f);

// @f4 0x142b86f90
// src: PC_PDB_2019 0x142a01150: fCombatFollowTargetStationaryDistanceOffset. One definition, two functions: its dynamic initializer 0x142a01150 and its atexit
// destructor 0x142b86f90.
SettingT<GameSettingCollection> fCombatFollowTargetStationaryDistanceOffset("fCombatFollowTargetStationaryDistanceOffset", 192.0f);

// @f4 0x142b86fd0
// src: PC_PDB_2019 0x142a011c0: fCombatFollowTargetStationarySpeedThreshold. One definition, two functions: its dynamic initializer 0x142a011c0 and its atexit
// destructor 0x142b86fd0.
SettingT<GameSettingCollection> fCombatFollowTargetStationarySpeedThreshold("fCombatFollowTargetStationarySpeedThreshold", 64.0f);

// @f4 0x142b87010
// src: PC_PDB_2019 0x142a01230: fCombatFollowTargetUpdateTime. One definition, two functions: its dynamic initializer 0x142a01230 and its atexit
// destructor 0x142b87010.
SettingT<GameSettingCollection> fCombatFollowTargetUpdateTime("fCombatFollowTargetUpdateTime", 0.1f);

// @f4 0x142b87050
// src: PC_PDB_2019 0x142a012a0: fCombatGroundAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a012a0 and its atexit
// destructor 0x142b87050.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMax("fCombatGroundAttackChanceMax", 1.0f);

// @f4 0x142b87090
// src: PC_PDB_2019 0x142a01310: fCombatGroundAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a01310 and its atexit
// destructor 0x142b87090.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMin("fCombatGroundAttackChanceMin", 0.0f);

// @f4 0x142b870d0
// src: PC_PDB_2019 0x142a01380: fCombatGroundAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a01380 and its atexit
// destructor 0x142b870d0.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMax("fCombatGroundAttackTimeMax", 15.0f);

// @f4 0x142b87110
// src: PC_PDB_2019 0x142a013f0: fCombatGroundAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a013f0 and its atexit
// destructor 0x142b87110.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMin("fCombatGroundAttackTimeMin", 7.5f);

// @f4 0x142b87150
// src: PC_PDB_2019 0x142a01460: fCombatGroupMemberKilledCommentDistance. One definition, two functions: its dynamic initializer 0x142a01460 and its atexit
// destructor 0x142b87150.
SettingT<GameSettingCollection> fCombatGroupMemberKilledCommentDistance("fCombatGroupMemberKilledCommentDistance", 1024.0f);

// @f4 0x142b87190
// src: PC_PDB_2019 0x142a014d0: fCombatGroupMemberKilledGlanceDistance. One definition, two functions: its dynamic initializer 0x142a014d0 and its atexit
// destructor 0x142b87190.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceDistance("fCombatGroupMemberKilledGlanceDistance", 256.0f);

// @f4 0x142b871d0
// src: PC_PDB_2019 0x142a01540: fCombatGroupMemberKilledGlanceStartTimeMax. One definition, two functions: its dynamic initializer 0x142a01540 and its atexit
// destructor 0x142b871d0.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMax("fCombatGroupMemberKilledGlanceStartTimeMax", 0.33f);

// @f4 0x142b87210
// src: PC_PDB_2019 0x142a015b0: fCombatGroupMemberKilledGlanceStartTimeMin. One definition, two functions: its dynamic initializer 0x142a015b0 and its atexit
// destructor 0x142b87210.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMin("fCombatGroupMemberKilledGlanceStartTimeMin", 0.0f);

// @f4 0x142b87250
// src: PC_PDB_2019 0x142a01620: fCombatGroupMemberKilledGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a01620 and its atexit
// destructor 0x142b87250.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMax("fCombatGroupMemberKilledGlanceTimeMax", 0.67f);

// @f4 0x142b87290
// src: PC_PDB_2019 0x142a01690: fCombatGroupMemberKilledGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a01690 and its atexit
// destructor 0x142b87290.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMin("fCombatGroupMemberKilledGlanceTimeMin", 0.33f);

// @f4 0x142b872d0
// src: PC_PDB_2019 0x142a01700: fCombatGroupOffensiveMultMin. One definition, two functions: its dynamic initializer 0x142a01700 and its atexit
// destructor 0x142b872d0.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin("fCombatGroupOffensiveMultMin", 0.0f);

// @f4 0x142b87310
// src: PC_PDB_2019 0x142a01770: fCombatGroupOffensiveMultMinimumAngle. One definition, two functions: its dynamic initializer 0x142a01770 and its atexit
// destructor 0x142b87310.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMinimumAngle("fCombatGroupOffensiveMultMinimumAngle", 20.0f);

// @f4 0x142b87350
// src: PC_PDB_2019 0x142a017e0: fCombatGroupUpdateInitialTime. One definition, two functions: its dynamic initializer 0x142a017e0 and its atexit
// destructor 0x142b87350.
SettingT<GameSettingCollection> fCombatGroupUpdateInitialTime("fCombatGroupUpdateInitialTime", 0.5f);

// @f4 0x142b87390
// src: PC_PDB_2019 0x142a01850: fCombatGroupUpdateTime. One definition, two functions: its dynamic initializer 0x142a01850 and its atexit
// destructor 0x142b87390.
SettingT<GameSettingCollection> fCombatGroupUpdateTime("fCombatGroupUpdateTime", 1.0f);

// @f4 0x142b873d0
// src: PC_PDB_2019 0x142a018c0: fCombatHideAttackedTimeThreshold. One definition, two functions: its dynamic initializer 0x142a018c0 and its atexit
// destructor 0x142b873d0.
SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold("fCombatHideAttackedTimeThreshold", 1.0f);

// @f4 0x142b87410
// src: PC_PDB_2019 0x142a01930: fCombatHideCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x142a01930 and its atexit
// destructor 0x142b87410.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax("fCombatHideCheckViewConeDistanceMax", 4096.0f);

// @f4 0x142b87450
// src: PC_PDB_2019 0x142a019a0: fCombatHideCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x142a019a0 and its atexit
// destructor 0x142b87450.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin("fCombatHideCheckViewConeDistanceMin", 1024.0f);

// @f4 0x142b87490
// src: PC_PDB_2019 0x142a01a10: fCombatHideFailedTargetDistance. One definition, two functions: its dynamic initializer 0x142a01a10 and its atexit
// destructor 0x142b87490.
SettingT<GameSettingCollection> fCombatHideFailedTargetDistance("fCombatHideFailedTargetDistance", 128.0f);

// @f4 0x142b874d0
// src: PC_PDB_2019 0x142a01a80: fCombatHideFailedTargetLOSDistance. One definition, two functions: its dynamic initializer 0x142a01a80 and its atexit
// destructor 0x142b874d0.
SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance("fCombatHideFailedTargetLOSDistance", 384.0f);

// @f4 0x142b87510
// src: PC_PDB_2019 0x142a01af0: fCombatHidePlayerTeammateDistanceMax. One definition, two functions: its dynamic initializer 0x142a01af0 and its atexit
// destructor 0x142b87510.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax("fCombatHidePlayerTeammateDistanceMax", 384.0f);

// @f4 0x142b87550
// src: PC_PDB_2019 0x142a01b60: fCombatHidePlayerTeammateDistanceMid. One definition, two functions: its dynamic initializer 0x142a01b60 and its atexit
// destructor 0x142b87550.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid("fCombatHidePlayerTeammateDistanceMid", 256.0f);

// @f4 0x142b87590
// src: PC_PDB_2019 0x142a01bd0: fCombatHidePlayerTeammateDistanceMin. One definition, two functions: its dynamic initializer 0x142a01bd0 and its atexit
// destructor 0x142b87590.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin("fCombatHidePlayerTeammateDistanceMin", 192.0f);

// @f4 0x142b875d0
// src: PC_PDB_2019 0x142a01c40: fCombatHideUnreachableLocationDistance. One definition, two functions: its dynamic initializer 0x142a01c40 and its atexit
// destructor 0x142b875d0.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistance("fCombatHideUnreachableLocationDistance", 128.0f);

// @f4 0x142b87610
// src: PC_PDB_2019 0x142a01cb0: fCombatHideUnreachableLocationDistancePlayer. One definition, two functions: its dynamic initializer 0x142a01cb0 and its atexit
// destructor 0x142b87610.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistancePlayer("fCombatHideUnreachableLocationDistancePlayer", 1536.0f);

// @f4 0x142b87650
// src: PC_PDB_2019 0x142a01d20: fCombatHideUnreachableLocationTargetDistanceMult. One definition, two functions: its dynamic initializer 0x142a01d20 and its atexit
// destructor 0x142b87650.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationTargetDistanceMult("fCombatHideUnreachableLocationTargetDistanceMult", 1.0f);

// @f4 0x142b87690
// src: PC_PDB_2019 0x142a01d90: fCombatHoverChanceMax. One definition, two functions: its dynamic initializer 0x142a01d90 and its atexit
// destructor 0x142b87690.
SettingT<GameSettingCollection> fCombatHoverChanceMax("fCombatHoverChanceMax", 1.0f);

// @f4 0x142b876d0
// src: PC_PDB_2019 0x142a01e00: fCombatHoverChanceMin. One definition, two functions: its dynamic initializer 0x142a01e00 and its atexit
// destructor 0x142b876d0.
SettingT<GameSettingCollection> fCombatHoverChanceMin("fCombatHoverChanceMin", 0.0f);

// @f4 0x142b87710
// src: PC_PDB_2019 0x142a01e70: fCombatHoverHeightMax. One definition, two functions: its dynamic initializer 0x142a01e70 and its atexit
// destructor 0x142b87710.
SettingT<GameSettingCollection> fCombatHoverHeightMax("fCombatHoverHeightMax", 1536.0f);

// @f4 0x142b87750
// src: PC_PDB_2019 0x142a01ee0: fCombatHoverHeightMin. One definition, two functions: its dynamic initializer 0x142a01ee0 and its atexit
// destructor 0x142b87750.
SettingT<GameSettingCollection> fCombatHoverHeightMin("fCombatHoverHeightMin", 0.0f);

// @f4 0x142b87790
// src: PC_PDB_2019 0x142a01f50: fCombatHoverLOSLostTimeLimit. One definition, two functions: its dynamic initializer 0x142a01f50 and its atexit
// destructor 0x142b87790.
SettingT<GameSettingCollection> fCombatHoverLOSLostTimeLimit("fCombatHoverLOSLostTimeLimit", 5.0f);

// @f4 0x142b877d0
// src: PC_PDB_2019 0x142a01fc0: fCombatHoverOptimalRangeBufferDistance. One definition, two functions: its dynamic initializer 0x142a01fc0 and its atexit
// destructor 0x142b877d0.
SettingT<GameSettingCollection> fCombatHoverOptimalRangeBufferDistance("fCombatHoverOptimalRangeBufferDistance", 256.0f);

// @f4 0x142b87810
// src: PC_PDB_2019 0x142a02030: fCombatHoverStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a02030 and its atexit
// destructor 0x142b87810.
SettingT<GameSettingCollection> fCombatHoverStrafeDistanceMin("fCombatHoverStrafeDistanceMin", 768.0f);

// @f4 0x142b87850
// src: PC_PDB_2019 0x142a020a0: fCombatHoverStrafeMinHoverTime. One definition, two functions: its dynamic initializer 0x142a020a0 and its atexit
// destructor 0x142b87850.
SettingT<GameSettingCollection> fCombatHoverStrafeMinHoverTime("fCombatHoverStrafeMinHoverTime", 0.0f);

// @f4 0x142b87890
// src: PC_PDB_2019 0x142a02110: fCombatHoverStrafeTimeMax. One definition, two functions: its dynamic initializer 0x142a02110 and its atexit
// destructor 0x142b87890.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax("fCombatHoverStrafeTimeMax", 0.0f);

// @f4 0x142b878d0
// src: PC_PDB_2019 0x142a02180: fCombatHoverStrafeTimeMin. One definition, two functions: its dynamic initializer 0x142a02180 and its atexit
// destructor 0x142b878d0.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin("fCombatHoverStrafeTimeMin", 0.0f);

// @f4 0x142b87910
// src: PC_PDB_2019 0x142a021f0: fCombatHoverTimeMax. One definition, two functions: its dynamic initializer 0x142a021f0 and its atexit
// destructor 0x142b87910.
SettingT<GameSettingCollection> fCombatHoverTimeMax("fCombatHoverTimeMax", 120.0f);

// @f4 0x142b87950
// src: PC_PDB_2019 0x142a02260: fCombatHoverTimeMin. One definition, two functions: its dynamic initializer 0x142a02260 and its atexit
// destructor 0x142b87950.
SettingT<GameSettingCollection> fCombatHoverTimeMin("fCombatHoverTimeMin", 10.0f);

// @f4 0x142b87990
// src: PC_PDB_2019 0x142a022d0: fCombatInitialMovementDelayTime. One definition, two functions: its dynamic initializer 0x142a022d0 and its atexit
// destructor 0x142b87990.
SettingT<GameSettingCollection> fCombatInitialMovementDelayTime("fCombatInitialMovementDelayTime", 0.25f);

// @f4 0x142b879d0
// src: PC_PDB_2019 0x142a02340: fCombatInventoryAttackRangeModifier. One definition, two functions: its dynamic initializer 0x142a02340 and its atexit
// destructor 0x142b879d0.
SettingT<GameSettingCollection> fCombatInventoryAttackRangeModifier("fmodifiedTargetAttackRange", 512.0f);

// @f4 0x142b87a10
// src: PC_PDB_2019 0x142a023b0: fCombatInventoryDesiredRangeScoreMultMax. One definition, two functions: its dynamic initializer 0x142a023b0 and its atexit
// destructor 0x142b87a10.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax("fCombatInventoryDesiredRangeScoreMultMax", 10.0f);

// @f4 0x142b87a50
// src: PC_PDB_2019 0x142a02420: fCombatInventoryDesiredRangeScoreMultMid. One definition, two functions: its dynamic initializer 0x142a02420 and its atexit
// destructor 0x142b87a50.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid("fCombatInventoryDesiredRangeScoreMultMid", 2.0f);

// @f4 0x142b87a90
// src: PC_PDB_2019 0x142a02490: fCombatInventoryDesiredRangeScoreMultMin. One definition, two functions: its dynamic initializer 0x142a02490 and its atexit
// destructor 0x142b87a90.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin("fCombatInventoryDesiredRangeScoreMultMin", 1.5f);

// @f4 0x142b87ad0
// src: PC_PDB_2019 0x142a02500: fCombatInventoryDualWieldScorePenalty. One definition, two functions: its dynamic initializer 0x142a02500 and its atexit
// destructor 0x142b87ad0.
SettingT<GameSettingCollection> fCombatInventoryDualWieldScorePenalty("fCombatInventoryDualWieldScorePenalty", 0.01f);

// @f4 0x142b87b10
// src: PC_PDB_2019 0x142a02570: fCombatInventoryEquipmentMinScoreMult. One definition, two functions: its dynamic initializer 0x142a02570 and its atexit
// destructor 0x142b87b10.
SettingT<GameSettingCollection> fCombatInventoryEquipmentMinScoreMult("fCombatInventoryEquipmentMinScoreMult", 0.1f);

// @f4 0x142b87b50
// src: PC_PDB_2019 0x142a025e0: fCombatInventoryEquippedScoreBonus. One definition, two functions: its dynamic initializer 0x142a025e0 and its atexit
// destructor 0x142b87b50.
SettingT<GameSettingCollection> fCombatInventoryEquippedScoreBonus("fCombatInventoryEquippedScoreBonus", 0.1f);

// @f4 0x142b87b90
// src: PC_PDB_2019 0x142a02650: fCombatInventoryGrenadeEquipRange. One definition, two functions: its dynamic initializer 0x142a02650 and its atexit
// destructor 0x142b87b90.
SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange("fCombatInventoryGrenadeEquipRange", 512.0f);

// @f4 0x142b87bd0
// src: PC_PDB_2019 0x142a026c0: fCombatInventoryMaxRangeEquippedBonus. One definition, two functions: its dynamic initializer 0x142a026c0 and its atexit
// destructor 0x142b87bd0.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeEquippedBonus("fCombatInventoryMaxRangeEquippedBonus", 384.0f);

// @f4 0x142b87c10
// src: PC_PDB_2019 0x142a02730: fCombatInventoryMaxRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02730 and its atexit
// destructor 0x142b87c10.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeScoreMult("fCombatInventoryMaxRangeScoreMult", 0.1f);

// @f4 0x142b87c50
// src: PC_PDB_2019 0x142a027a0: fCombatInventoryMeleeEquipRange. One definition, two functions: its dynamic initializer 0x142a027a0 and its atexit
// destructor 0x142b87c50.
SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange("fCombatInventoryMeleeEquipRange", 256.0f);

// @f4 0x142b87c90
// src: PC_PDB_2019 0x142a02810: fCombatInventoryMinEquipTimeBlock. One definition, two functions: its dynamic initializer 0x142a02810 and its atexit
// destructor 0x142b87c90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeBlock("fCombatInventoryMinEquipTimeBlock", 5.0f);

// @f4 0x142b87cd0
// src: PC_PDB_2019 0x142a02880: fCombatInventoryMinEquipTimeDefault. One definition, two functions: its dynamic initializer 0x142a02880 and its atexit
// destructor 0x142b87cd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeDefault("fCombatInventoryMinEquipTimeDefault", 0.0f);

// @f4 0x142b87d10
// src: PC_PDB_2019 0x142a028f0: fCombatInventoryMinEquipTimeMagic. One definition, two functions: its dynamic initializer 0x142a028f0 and its atexit
// destructor 0x142b87d10.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeMagic("fCombatInventoryMinEquipTimeMagic", 3.0f);

// @f4 0x142b87d50
// src: PC_PDB_2019 0x142a02960: fCombatInventoryMinEquipTimeStaff. One definition, two functions: its dynamic initializer 0x142a02960 and its atexit
// destructor 0x142b87d50.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeStaff("fCombatInventoryMinEquipTimeStaff", 5.0f);

// @f4 0x142b87d90
// src: PC_PDB_2019 0x142a029d0: fCombatInventoryMinEquipTimeTorch. One definition, two functions: its dynamic initializer 0x142a029d0 and its atexit
// destructor 0x142b87d90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeTorch("fCombatInventoryMinEquipTimeTorch", 5.0f);

// @f4 0x142b87dd0
// src: PC_PDB_2019 0x142a02a40: fCombatInventoryMinEquipTimeWeapon. One definition, two functions: its dynamic initializer 0x142a02a40 and its atexit
// destructor 0x142b87dd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeWeapon("fCombatInventoryMinEquipTimeWeapon", 5.0f);

// @f4 0x142b87e10
// src: PC_PDB_2019 0x142a02ab0: fCombatInventoryMinRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02ab0 and its atexit
// destructor 0x142b87e10.
SettingT<GameSettingCollection> fCombatInventoryMinRangeScoreMult("fCombatInventoryMinRangeScoreMult", 0.1f);

// @f4 0x142b87e50
// src: PC_PDB_2019 0x142a02b20: fCombatInventoryMinRangeUnequippedBonus. One definition, two functions: its dynamic initializer 0x142a02b20 and its atexit
// destructor 0x142b87e50.
SettingT<GameSettingCollection> fCombatInventoryMinRangeUnequippedBonus("fCombatInventoryMinRangeUnequippedBonus", 256.0f);

// @f4 0x142b87e90
// src: PC_PDB_2019 0x142a02b90: fCombatInventoryOptimalRangeCollisionOffset. One definition, two functions: its dynamic initializer 0x142a02b90 and its atexit
// destructor 0x142b87e90.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset("fCombatInventoryOptimalRangeCollisionOffset", 1.0f);

// @f4 0x142b87ed0
// src: PC_PDB_2019 0x142a02c00: fCombatInventoryOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a02c00 and its atexit
// destructor 0x142b87ed0.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin("fCombatInventoryOptimalRangeMultMin", 128.0f);

// @f4 0x142b87f10
// src: PC_PDB_2019 0x142a02c70: fCombatInventoryOptimalRangePercent. One definition, two functions: its dynamic initializer 0x142a02c70 and its atexit
// destructor 0x142b87f10.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent("fCombatInventoryOptimalRangePercent", 0.5f);

// @f4 0x142b87f50
// src: PC_PDB_2019 0x142a02ce0: fCombatInventoryOptimalWeaponRangeDamagePercent. One definition, two functions: its dynamic initializer 0x142a02ce0 and its atexit
// destructor 0x142b87f50.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeDamagePercent("fCombatInventoryOptimalWeaponRangeDamagePercent", 0.75f);

// @f4 0x142b87f90
// src: PC_PDB_2019 0x142a02d50: fCombatInventoryOptimalWeaponRangeMax. One definition, two functions: its dynamic initializer 0x142a02d50 and its atexit
// destructor 0x142b87f90.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeMax("fCombatInventoryOptimalWeaponRangeMax", 3072.0f);

// @f4 0x142b87fd0
// src: PC_PDB_2019 0x142a02dc0: fCombatInventoryOptimalWeaponRangeScopeMax. One definition, two functions: its dynamic initializer 0x142a02dc0 and its atexit
// destructor 0x142b87fd0.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeScopeMax("fCombatInventoryOptimalWeaponRangeScopeMax", 4096.0f);

// @f4 0x142b88010
// src: PC_PDB_2019 0x142a02e30: fCombatInventoryRangedScoreMult. One definition, two functions: its dynamic initializer 0x142a02e30 and its atexit
// destructor 0x142b88010.
SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult("fCombatInventoryRangedScoreMult", 2.0f);

// @f4 0x142b88050
// src: PC_PDB_2019 0x142a02ea0: fCombatInventoryResourceCurrentRequiredMult. One definition, two functions: its dynamic initializer 0x142a02ea0 and its atexit
// destructor 0x142b88050.
SettingT<GameSettingCollection> fCombatInventoryResourceCurrentRequiredMult("fCombatInventoryResourceCurrentRequiredMult", 1.0f);

// @f4 0x142b88090
// src: PC_PDB_2019 0x142a02f10: fCombatInventoryResourceDesiredRequiredMult. One definition, two functions: its dynamic initializer 0x142a02f10 and its atexit
// destructor 0x142b88090.
SettingT<GameSettingCollection> fCombatInventoryResourceDesiredRequiredMult("fCombatInventoryResourceDesiredRequiredMult", 2.0f);

// @f4 0x142b880d0
// src: PC_PDB_2019 0x142a02f80: fCombatInventoryResourceRegenTime. One definition, two functions: its dynamic initializer 0x142a02f80 and its atexit
// destructor 0x142b880d0.
SettingT<GameSettingCollection> fCombatInventoryResourceRegenTime("fCombatInventoryResourceRegenTime", 3.0f);

// @f4 0x142b88110
// src: PC_PDB_2019 0x142a02ff0: fCombatInventoryShieldEquipRange. One definition, two functions: its dynamic initializer 0x142a02ff0 and its atexit
// destructor 0x142b88110.
SettingT<GameSettingCollection> fCombatInventoryShieldEquipRange("fCombatInventoryShieldEquipRange", 256.0f);

// @f4 0x142b88150
// src: PC_PDB_2019 0x142a03060: fCombatInventoryThrownEquipRange. One definition, two functions: its dynamic initializer 0x142a03060 and its atexit
// destructor 0x142b88150.
SettingT<GameSettingCollection> fCombatInventoryThrownEquipRange("fCombatInventoryThrownEquipRange", 512.0f);

// @f4 0x142b88190
// src: PC_PDB_2019 0x142a030d0: fCombatInventoryTorchEquipRange. One definition, two functions: its dynamic initializer 0x142a030d0 and its atexit
// destructor 0x142b88190.
SettingT<GameSettingCollection> fCombatInventoryTorchEquipRange("fCombatInventoryTorchEquipRange", 256.0f);

// @f4 0x142b881d0
// src: PC_PDB_2019 0x142a03140: fCombatLandingAvoidActorRadius. One definition, two functions: its dynamic initializer 0x142a03140 and its atexit
// destructor 0x142b881d0.
SettingT<GameSettingCollection> fCombatLandingAvoidActorRadius("fCombatLandingAvoidActorRadius", 64.0f);

// @f4 0x142b88210
// src: PC_PDB_2019 0x142a031b0: fCombatLandingSearchDistance. One definition, two functions: its dynamic initializer 0x142a031b0 and its atexit
// destructor 0x142b88210.
SettingT<GameSettingCollection> fCombatLandingSearchDistance("fCombatLandingSearchDistance", 6000.0f);

// @f4 0x142b88250
// src: PC_PDB_2019 0x142a03220: fCombatLandingZoneDistance. One definition, two functions: its dynamic initializer 0x142a03220 and its atexit
// destructor 0x142b88250.
SettingT<GameSettingCollection> fCombatLandingZoneDistance("fCombatLandingZoneDistance", 6000.0f);

// @f4 0x142b88290
// src: PC_PDB_2019 0x142a03290: fCombatLowCombatUpdateTime. One definition, two functions: its dynamic initializer 0x142a03290 and its atexit
// destructor 0x142b88290.
SettingT<GameSettingCollection> fCombatLowCombatUpdateTime("fCombatLowCombatUpdateTime", 1.0f);

// @f4 0x142b882d0
// src: PC_PDB_2019 0x142a03300: fCombatMagicArmorDistanceMax. One definition, two functions: its dynamic initializer 0x142a03300 and its atexit
// destructor 0x142b882d0.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax("fCombatMagicArmorDistanceMax", 512.0f);

// @f4 0x142b88310
// src: PC_PDB_2019 0x142a03370: fCombatMagicArmorDistanceMin. One definition, two functions: its dynamic initializer 0x142a03370 and its atexit
// destructor 0x142b88310.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMin("fCombatMagicArmorDistanceMin", 256.0f);

// @f4 0x142b88350
// src: PC_PDB_2019 0x142a033e0: fCombatMagicArmorMinCastTime. One definition, two functions: its dynamic initializer 0x142a033e0 and its atexit
// destructor 0x142b88350.
SettingT<GameSettingCollection> fCombatMagicArmorMinCastTime("fCombatMagicArmorMinCastTime", 15.0f);

// @f4 0x142b88390
// src: PC_PDB_2019 0x142a03450: fCombatMagicBoundItemDistance. One definition, two functions: its dynamic initializer 0x142a03450 and its atexit
// destructor 0x142b88390.
SettingT<GameSettingCollection> fCombatMagicBoundItemDistance("fCombatMagicBoundItemDistance", 1024.0f);

// @f4 0x142b883d0
// src: PC_PDB_2019 0x142a034c0: fCombatMagicBuffDuration. One definition, two functions: its dynamic initializer 0x142a034c0 and its atexit
// destructor 0x142b883d0.
SettingT<GameSettingCollection> fCombatMagicBuffDuration("fCombatMagicBuffDuration", 30.0f);

// @f4 0x142b88410
// src: PC_PDB_2019 0x142a03530: fCombatMagicChameleonMinCastTime. One definition, two functions: its dynamic initializer 0x142a03530 and its atexit
// destructor 0x142b88410.
SettingT<GameSettingCollection> fCombatMagicChameleonMinCastTime("fCombatMagicChameleonMinCastTime", 10.0f);

// @f4 0x142b88450
// src: PC_PDB_2019 0x142a035a0: fCombatMagicCloakDistanceMax. One definition, two functions: its dynamic initializer 0x142a035a0 and its atexit
// destructor 0x142b88450.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMax("fCombatMagicCloakDistanceMax", 384.0f);

// @f4 0x142b88490
// src: PC_PDB_2019 0x142a03610: fCombatMagicCloakDistanceMin. One definition, two functions: its dynamic initializer 0x142a03610 and its atexit
// destructor 0x142b88490.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMin("fCombatMagicCloakDistanceMin", 128.0f);

// @f4 0x142b884d0
// src: PC_PDB_2019 0x142a03680: fCombatMagicCloakMinCastTime. One definition, two functions: its dynamic initializer 0x142a03680 and its atexit
// destructor 0x142b884d0.
SettingT<GameSettingCollection> fCombatMagicCloakMinCastTime("fCombatMagicCloakMinCastTime", 5.0f);

// @f4 0x142b88510
// src: PC_PDB_2019 0x142a036f0: fCombatMagicConcentrationAimVariance. One definition, two functions: its dynamic initializer 0x142a036f0 and its atexit
// destructor 0x142b88510.
SettingT<GameSettingCollection> fCombatMagicConcentrationAimVariance("fCombatMagicConcentrationAimVariance", 0.0f);

// @f4 0x142b88550
// src: PC_PDB_2019 0x142a03760: fCombatMagicConcentrationFiringArcMult. One definition, two functions: its dynamic initializer 0x142a03760 and its atexit
// destructor 0x142b88550.
SettingT<GameSettingCollection> fCombatMagicConcentrationFiringArcMult("fCombatMagicConcentrationFiringArcMult", 1.5f);

// @f4 0x142b88590
// src: PC_PDB_2019 0x142a037d0: fCombatMagicConcentrationMinCastTime. One definition, two functions: its dynamic initializer 0x142a037d0 and its atexit
// destructor 0x142b88590.
SettingT<GameSettingCollection> fCombatMagicConcentrationMinCastTime("fCombatMagicConcentrationMinCastTime", 2.0f);

// @f4 0x142b885d0
// src: PC_PDB_2019 0x142a03840: fCombatMagicConcentrationScoreDuration. One definition, two functions: its dynamic initializer 0x142a03840 and its atexit
// destructor 0x142b885d0.
SettingT<GameSettingCollection> fCombatMagicConcentrationScoreDuration("fCombatMagicConcentrationScoreDuration", 3.0f);

// @f4 0x142b88610
// src: PC_PDB_2019 0x142a038b0: fCombatMagicDefaultLongDuration. One definition, two functions: its dynamic initializer 0x142a038b0 and its atexit
// destructor 0x142b88610.
SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration("fCombatMagicDefaultLongDuration", 30.0f);

// @f4 0x142b88650
// src: PC_PDB_2019 0x142a03920: fCombatMagicDefaultMinCastTime. One definition, two functions: its dynamic initializer 0x142a03920 and its atexit
// destructor 0x142b88650.
SettingT<GameSettingCollection> fCombatMagicDefaultMinCastTime("fCombatMagicDefaultMinCastTime", 1.0f);

// @f4 0x142b88690
// src: PC_PDB_2019 0x142a03990: fCombatMagicDefaultShortDuration. One definition, two functions: its dynamic initializer 0x142a03990 and its atexit
// destructor 0x142b88690.
SettingT<GameSettingCollection> fCombatMagicDefaultShortDuration("fCombatMagicDefaultShortDuration", 15.0f);

// @f4 0x142b886d0
// src: PC_PDB_2019 0x142a03a00: fCombatMagicDisarmDistance. One definition, two functions: its dynamic initializer 0x142a03a00 and its atexit
// destructor 0x142b886d0.
SettingT<GameSettingCollection> fCombatMagicDisarmDistance("fCombatMagicDisarmDistance", 256.0f);

// @f4 0x142b88710
// src: PC_PDB_2019 0x142a03a70: fCombatMagicDisarmRestrictTime. One definition, two functions: its dynamic initializer 0x142a03a70 and its atexit
// destructor 0x142b88710.
SettingT<GameSettingCollection> fCombatMagicDisarmRestrictTime("fCombatMagicDisarmRestrictTime", 30.0f);

// @f4 0x142b88750
// src: PC_PDB_2019 0x142a03ae0: fCombatMagicDualCastChance. One definition, two functions: its dynamic initializer 0x142a03ae0 and its atexit
// destructor 0x142b88750.
SettingT<GameSettingCollection> fCombatMagicDualCastChance("fCombatMagicDualCastChance", 0.33f);

// @f4 0x142b88790
// src: PC_PDB_2019 0x142a03b50: fCombatMagicDualCastInterruptTime. One definition, two functions: its dynamic initializer 0x142a03b50 and its atexit
// destructor 0x142b88790.
SettingT<GameSettingCollection> fCombatMagicDualCastInterruptTime("fCombatMagicDualCastInterruptTime", 2.5f);

// @f4 0x142b887d0
// src: PC_PDB_2019 0x142a03bc0: fCombatMagicImmediateAimVariance. One definition, two functions: its dynamic initializer 0x142a03bc0 and its atexit
// destructor 0x142b887d0.
SettingT<GameSettingCollection> fCombatMagicImmediateAimVariance("fCombatMagicImmediateAimVariance", 0.5f);

// @f4 0x142b88810
// src: PC_PDB_2019 0x142a03c30: fCombatMagicInvisibilityDistance. One definition, two functions: its dynamic initializer 0x142a03c30 and its atexit
// destructor 0x142b88810.
SettingT<GameSettingCollection> fCombatMagicInvisibilityDistance("fCombatMagicInvisibilityDistance", 1024.0f);

// @f4 0x142b88850
// src: PC_PDB_2019 0x142a03ca0: fCombatMagicInvisibilityMinCastTime. One definition, two functions: its dynamic initializer 0x142a03ca0 and its atexit
// destructor 0x142b88850.
SettingT<GameSettingCollection> fCombatMagicInvisibilityMinCastTime("fCombatMagicInvisibilityMinCastTime", 15.0f);

// @f4 0x142b88890
// src: PC_PDB_2019 0x142a03d10: fCombatMagicLightMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d10 and its atexit
// destructor 0x142b88890.
SettingT<GameSettingCollection> fCombatMagicLightMinCastTime("fCombatMagicLightMinCastTime", 10.0f);

// @f4 0x142b888d0
// src: PC_PDB_2019 0x142a03d80: fCombatMagicOffensiveMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d80 and its atexit
// destructor 0x142b888d0.
SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);

// @f4 0x142b88910
// src: PC_PDB_2019 0x142a03df0: fCombatMagicParalyzeDistance. One definition, two functions: its dynamic initializer 0x142a03df0 and its atexit
// destructor 0x142b88910.
SettingT<GameSettingCollection> fCombatMagicParalyzeDistance("fCombatMagicParalyzeDistance", 384.0f);

// @f4 0x142b88950
// src: PC_PDB_2019 0x142a03e60: fCombatMagicParalyzeMinCastTime. One definition, two functions: its dynamic initializer 0x142a03e60 and its atexit
// destructor 0x142b88950.
SettingT<GameSettingCollection> fCombatMagicParalyzeMinCastTime("fCombatMagicParalyzeMinCastTime", 2.0f);

// @f4 0x142b88990
// src: PC_PDB_2019 0x142a03ed0: fCombatMagicParalyzeRestrictTime. One definition, two functions: its dynamic initializer 0x142a03ed0 and its atexit
// destructor 0x142b88990.
SettingT<GameSettingCollection> fCombatMagicParalyzeRestrictTime("fCombatMagicParalyzeRestrictTime", 30.0f);

// @f4 0x142b889d0
// src: PC_PDB_2019 0x142a03f40: fCombatMagicProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a03f40 and its atexit
// destructor 0x142b889d0.
SettingT<GameSettingCollection> fCombatMagicProjectileFiringArc("fCombatMagicProjectileFiringArc", 30.0f);

// @f4 0x142b88a10
// src: PC_PDB_2019 0x142a03fb0: fCombatMagicReanimateDistance. One definition, two functions: its dynamic initializer 0x142a03fb0 and its atexit
// destructor 0x142b88a10.
SettingT<GameSettingCollection> fCombatMagicReanimateDistance("fCombatMagicReanimateDistance", 1024.0f);

// @f4 0x142b88a50
// src: PC_PDB_2019 0x142a04020: fCombatMagicReanimateMinCastTime. One definition, two functions: its dynamic initializer 0x142a04020 and its atexit
// destructor 0x142b88a50.
SettingT<GameSettingCollection> fCombatMagicReanimateMinCastTime("fCombatMagicReanimateMinCastTime", 15.0f);

// @f4 0x142b88a90
// src: PC_PDB_2019 0x142a04090: fCombatMagicReanimateRestrictTime. One definition, two functions: its dynamic initializer 0x142a04090 and its atexit
// destructor 0x142b88a90.
SettingT<GameSettingCollection> fCombatMagicReanimateRestrictTime("fCombatMagicReanimateRestrictTime", 30.0f);

// @f4 0x142b88ad0
// src: PC_PDB_2019 0x142a04100: fCombatMagicStaggerDistance. One definition, two functions: its dynamic initializer 0x142a04100 and its atexit
// destructor 0x142b88ad0.
SettingT<GameSettingCollection> fCombatMagicStaggerDistance("fCombatMagicStaggerDistance", 256.0f);

// @f4 0x142b88b10
// src: PC_PDB_2019 0x142a04170: fCombatMagicStaggerRestrictTimeMax. One definition, two functions: its dynamic initializer 0x142a04170 and its atexit
// destructor 0x142b88b10.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMax("fCombatMagicStaggerRestrictTimeMax", 15.0f);

// @f4 0x142b88b50
// src: PC_PDB_2019 0x142a041e0: fCombatMagicStaggerRestrictTimeMin. One definition, two functions: its dynamic initializer 0x142a041e0 and its atexit
// destructor 0x142b88b50.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMin("fCombatMagicStaggerRestrictTimeMin", 7.5f);

// @f4 0x142b88b90
// src: PC_PDB_2019 0x142a04250: fCombatMagicSummonMinCastTime. One definition, two functions: its dynamic initializer 0x142a04250 and its atexit
// destructor 0x142b88b90.
SettingT<GameSettingCollection> fCombatMagicSummonMinCastTime("fCombatMagicSummonMinCastTime", 15.0f);

// @f4 0x142b88bd0
// src: PC_PDB_2019 0x142a042c0: fCombatMagicSummonRestrictTime. One definition, two functions: its dynamic initializer 0x142a042c0 and its atexit
// destructor 0x142b88bd0.
SettingT<GameSettingCollection> fCombatMagicSummonRestrictTime("fCombatMagicSummonRestrictTime", 30.0f);

// @f4 0x142b88c10
// src: PC_PDB_2019 0x142a04330: fCombatMagicTacticalDuration. One definition, two functions: its dynamic initializer 0x142a04330 and its atexit
// destructor 0x142b88c10.
SettingT<GameSettingCollection> fCombatMagicTacticalDuration("fCombatMagicTacticalDuration", 30.0f);

// @f4 0x142b88c50
// src: PC_PDB_2019 0x142a043a0: fCombatMagicTargetEffectMinCastTime. One definition, two functions: its dynamic initializer 0x142a043a0 and its atexit
// destructor 0x142b88c50.
SettingT<GameSettingCollection> fCombatMagicTargetEffectMinCastTime("fCombatMagicTargetEffectMinCastTime", 10.0f);

// @f4 0x142b88c90
// src: PC_PDB_2019 0x142a04410: fCombatMagicUsePotionWaitTime. One definition, two functions: its dynamic initializer 0x142a04410 and its atexit
// destructor 0x142b88c90.
SettingT<GameSettingCollection> fCombatMagicUsePotionWaitTime("fCombatMagicUsePotionWaitTime", 3.0f);

// @f4 0x142b88cd0
// src: PC_PDB_2019 0x142a04480: fCombatMagicWardAttackRangeDistance. One definition, two functions: its dynamic initializer 0x142a04480 and its atexit
// destructor 0x142b88cd0.
SettingT<GameSettingCollection> fCombatMagicWardAttackRangeDistance("fCombatMagicWardAttackRangeDistance", 384.0f);

// @f4 0x142b88d10
// src: PC_PDB_2019 0x142a044f0: fCombatMagicWardAttackReachMult. One definition, two functions: its dynamic initializer 0x142a044f0 and its atexit
// destructor 0x142b88d10.
SettingT<GameSettingCollection> fCombatMagicWardAttackReachMult("fCombatMagicWardAttackReachMult", 1.5f);

// @f4 0x142b88d50
// src: PC_PDB_2019 0x142a04560: fCombatMagicWardCooldownTime. One definition, two functions: its dynamic initializer 0x142a04560 and its atexit
// destructor 0x142b88d50.
SettingT<GameSettingCollection> fCombatMagicWardCooldownTime("fCombatMagicWardCooldownTime", 1.0f);

// @f4 0x142b88d90
// src: PC_PDB_2019 0x142a045d0: fCombatMagicWardMagickaCastLimit. One definition, two functions: its dynamic initializer 0x142a045d0 and its atexit
// destructor 0x142b88d90.
SettingT<GameSettingCollection> fCombatMagicWardMagickaCastLimit("fCombatMagicWardMagickaCastLimit", 0.25f);

// @f4 0x142b88dd0
// src: PC_PDB_2019 0x142a04640: fCombatMagicWardMagickaEquipLimit. One definition, two functions: its dynamic initializer 0x142a04640 and its atexit
// destructor 0x142b88dd0.
SettingT<GameSettingCollection> fCombatMagicWardMagickaEquipLimit("fCombatMagicWardMagickaEquipLimit", 0.5f);

// @f4 0x142b88e10
// src: PC_PDB_2019 0x142a046b0: fCombatMagicWardMinCastTime. One definition, two functions: its dynamic initializer 0x142a046b0 and its atexit
// destructor 0x142b88e10.
SettingT<GameSettingCollection> fCombatMagicWardMinCastTime("fCombatMagicWardMinCastTime", 1.5f);

// @f4 0x142b88e50
// src: PC_PDB_2019 0x142a04720: fCombatMaintainOptimalRangeCheckPathTime. One definition, two functions: its dynamic initializer 0x142a04720 and its atexit
// destructor 0x142b88e50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime("fCombatMaintainOptimalRangeCheckPathTime", 0.5f);

// @f4 0x142b88e90
// src: PC_PDB_2019 0x142a04790: fCombatMaintainOptimalRangeDelayTime. One definition, two functions: its dynamic initializer 0x142a04790 and its atexit
// destructor 0x142b88e90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime("fCombatMaintainOptimalRangeDelayTime", 3.0f);

// @f4 0x142b88ed0
// src: PC_PDB_2019 0x142a04800: fCombatMaintainOptimalRangeDistanceMin. One definition, two functions: its dynamic initializer 0x142a04800 and its atexit
// destructor 0x142b88ed0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin("fCombatMaintainOptimalRangeDistanceMin", 64.0f);

// @f4 0x142b88f10
// src: PC_PDB_2019 0x142a04870: fCombatMaintainOptimalRangeFullSpeedRadius. One definition, two functions: its dynamic initializer 0x142a04870 and its atexit
// destructor 0x142b88f10.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius("fCombatMaintainOptimalRangeFullSpeedRadius", 1536.0f);

// @f4 0x142b88f50
// src: PC_PDB_2019 0x142a048e0: fCombatMaintainOptimalRangeLateralAimAngleMax. One definition, two functions: its dynamic initializer 0x142a048e0 and its atexit
// destructor 0x142b88f50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax("fCombatMaintainOptimalRangeLateralAimAngleMax", 12.0f);

// @f4 0x142b88f90
// src: PC_PDB_2019 0x142a04950: fCombatMaintainOptimalRangeLateralAimAngleMin. One definition, two functions: its dynamic initializer 0x142a04950 and its atexit
// destructor 0x142b88f90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin("fCombatMaintainOptimalRangeLateralAimAngleMin", 4.0f);

// @f4 0x142b88fd0
// src: PC_PDB_2019 0x142a049c0: fCombatMaintainOptimalRangeLateralHeadingAngle. One definition, two functions: its dynamic initializer 0x142a049c0 and its atexit
// destructor 0x142b88fd0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralHeadingAngle("fCombatMaintainOptimalRangeLateralHeadingAngle", 1.0f);

// @f4 0x142b89010
// src: PC_PDB_2019 0x142a04a30: fCombatMaintainOptimalRangeLateralRotateMult. One definition, two functions: its dynamic initializer 0x142a04a30 and its atexit
// destructor 0x142b89010.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult("fCombatMaintainOptimalRangeLateralRotateMult", 2.0f);

// @f4 0x142b89050
// src: PC_PDB_2019 0x142a04aa0: fCombatMaintainOptimalRangeLocationWidthMult. One definition, two functions: its dynamic initializer 0x142a04aa0 and its atexit
// destructor 0x142b89050.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult("fCombatMaintainOptimalRangeLocationWidthMult", 2.0f);

// @f4 0x142b89090
// src: PC_PDB_2019 0x142a04b10: fCombatMaintainOptimalRangeMaxBackwardAngle. One definition, two functions: its dynamic initializer 0x142a04b10 and its atexit
// destructor 0x142b89090.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle("fCombatMaintainOptimalRangeMaxBackwardAngle", 60.0f);

// @f4 0x142b890d0
// src: PC_PDB_2019 0x142a04b80: fCombatMaintainOptimalRangeMaxForwardAngle. One definition, two functions: its dynamic initializer 0x142a04b80 and its atexit
// destructor 0x142b890d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle("fCombatMaintainOptimalRangeMaxForwardAngle", 30.0f);

// @f4 0x142b89110
// src: PC_PDB_2019 0x142a04bf0: fCombatMaintainOptimalRangeMinBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04bf0 and its atexit
// destructor 0x142b89110.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance("fCombatMaintainOptimalRangeMinBackwardDistance", 64.0f);

// @f4 0x142b89150
// src: PC_PDB_2019 0x142a04c60: fCombatMaintainOptimalRangeMinForwardDistance. One definition, two functions: its dynamic initializer 0x142a04c60 and its atexit
// destructor 0x142b89150.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance("fCombatMaintainOptimalRangeMinForwardDistance", 512.0f);

// @f4 0x142b89190
// src: PC_PDB_2019 0x142a04cd0: fCombatMaintainOptimalRangeOffsetAngle. One definition, two functions: its dynamic initializer 0x142a04cd0 and its atexit
// destructor 0x142b89190.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle("fCombatMaintainOptimalRangeOffsetAngle", 8.0f);

// @f4 0x142b891d0
// src: PC_PDB_2019 0x142a04d40: fCombatMaintainOptimalRangeOffsetMaxRotateMult. One definition, two functions: its dynamic initializer 0x142a04d40 and its atexit
// destructor 0x142b891d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult("fCombatMaintainOptimalRangeOffsetMaxRotateMult", 0.5f);

// @f4 0x142b89210
// src: PC_PDB_2019 0x142a04db0: fCombatMaintainOptimalRangeRepathBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04db0 and its atexit
// destructor 0x142b89210.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathBackwardDistance("fCombatMaintainOptimalRangeRepathBackwardDistance", 256.0f);

// @f4 0x142b89250
// src: PC_PDB_2019 0x142a04e20: fCombatMaintainOptimalRangeRepathForwardDistance. One definition, two functions: its dynamic initializer 0x142a04e20 and its atexit
// destructor 0x142b89250.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance("fCombatMaintainOptimalRangeRepathForwardDistance", 128.0f);

// @f4 0x142b89290
// src: PC_PDB_2019 0x142a04e90: fCombatMaintainOptimalRangeRepathMinDistance. One definition, two functions: its dynamic initializer 0x142a04e90 and its atexit
// destructor 0x142b89290.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance("fCombatMaintainOptimalRangeRepathMinDistance", 192.0f);

// @f4 0x142b892d0
// src: PC_PDB_2019 0x142a04f00: fCombatMaintainOptimalRangeRepathTime. One definition, two functions: its dynamic initializer 0x142a04f00 and its atexit
// destructor 0x142b892d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime("fCombatMaintainOptimalRangeRepathTime", 2.5f);

// @f4 0x142b89310
// src: PC_PDB_2019 0x142a04f70: fCombatMaintainOptimalRangeStopMultBackward. One definition, two functions: its dynamic initializer 0x142a04f70 and its atexit
// destructor 0x142b89310.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward("fCombatMaintainOptimalRangeStopMultBackward", 0.25f);

// @f4 0x142b89350
// src: PC_PDB_2019 0x142a04fe0: fCombatMaintainOptimalRangeStopMultForward. One definition, two functions: its dynamic initializer 0x142a04fe0 and its atexit
// destructor 0x142b89350.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward("fCombatMaintainOptimalRangeStopMultForward", 0.75f);

// @f4 0x142b89390
// src: PC_PDB_2019 0x142a05050: fCombatMaintainOptimalRangeSwitchDirectionAimAngle. One definition, two functions: its dynamic initializer 0x142a05050 and its atexit
// destructor 0x142b89390.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle("fCombatMaintainOptimalRangeSwitchDirectionAimAngle", 1.0f);

// @f4 0x142b893d0
// src: PC_PDB_2019 0x142a050c0: fCombatMaintainOptimalRangeSwitchDirectionAngle. One definition, two functions: its dynamic initializer 0x142a050c0 and its atexit
// destructor 0x142b893d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle("fCombatMaintainOptimalRangeSwitchDirectionAngle", 2.0f);

// @f4 0x142b89410
// src: PC_PDB_2019 0x142a05130: fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle. One definition, two functions: its dynamic initializer 0x142a05130 and its atexit
// destructor 0x142b89410.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle("fCombatMaintainOptimalRangeSwitchDirectionThresholdAngle", 1.0f);

// @f4 0x142b89450
// src: PC_PDB_2019 0x142a051a0: fCombatMaximumOptimalRange. One definition, two functions: its dynamic initializer 0x142a051a0 and its atexit
// destructor 0x142b89450.
SettingT<GameSettingCollection> fCombatMaximumOptimalRange("fCombatMaximumOptimalRange", 4096.0f);

// @f4 0x142b89490
// src: PC_PDB_2019 0x142a05210: fCombatMaximumOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05210 and its atexit
// destructor 0x142b89490.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax("fCombatMaximumOptimalRangeMultMax", 1.33f);

// @f4 0x142b894d0
// src: PC_PDB_2019 0x142a05280: fCombatMaximumOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05280 and its atexit
// destructor 0x142b894d0.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMid("fCombatMaximumOptimalRangeMultMid", 1.0f);

// @f4 0x142b89510
// src: PC_PDB_2019 0x142a052f0: fCombatMaximumOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a052f0 and its atexit
// destructor 0x142b89510.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMin("fCombatMaximumOptimalRangeMultMin", 0.67f);

// @f4 0x142b89550
// src: PC_PDB_2019 0x142a05360: fCombatMaximumProjectileRange. One definition, two functions: its dynamic initializer 0x142a05360 and its atexit
// destructor 0x142b89550.
SettingT<GameSettingCollection> fCombatMaximumProjectileRange("fCombatMaximumProjectileRange", 6400.0f);

// @f4 0x142b89590
// src: PC_PDB_2019 0x142a053d0: fCombatMaximumRange. One definition, two functions: its dynamic initializer 0x142a053d0 and its atexit
// destructor 0x142b89590.
SettingT<GameSettingCollection> fCombatMaximumRange("fCombatMaximumRange", 6400.0f);

// @f4 0x142b895d0
// src: PC_PDB_2019 0x142a05440: fCombatMeleeIdleQuickTime. One definition, two functions: its dynamic initializer 0x142a05440 and its atexit
// destructor 0x142b895d0.
SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime("fCombatMeleeIdleQuickTime", 0.05f);

// @f4 0x142b89610
// src: PC_PDB_2019 0x142a054b0: fCombatMeleeIdleTime. One definition, two functions: its dynamic initializer 0x142a054b0 and its atexit
// destructor 0x142b89610.
SettingT<GameSettingCollection> fCombatMeleeIdleTime("fCombatMeleeIdleTime", 0.25f);

// @f4 0x142b89650
// src: PC_PDB_2019 0x142a05520: fCombatMeleeTrackTargetDistanceMax. One definition, two functions: its dynamic initializer 0x142a05520 and its atexit
// destructor 0x142b89650.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMax("fCombatMeleeTrackTargetDistanceMax", 512.0f);

// @f4 0x142b89690
// src: PC_PDB_2019 0x142a05590: fCombatMeleeTrackTargetDistanceMin. One definition, two functions: its dynamic initializer 0x142a05590 and its atexit
// destructor 0x142b89690.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMin("fCombatMeleeTrackTargetDistanceMin", 128.0f);

// @f4 0x142b896d0
// src: PC_PDB_2019 0x142a05600: fCombatOffensiveBashChanceMax. One definition, two functions: its dynamic initializer 0x142a05600 and its atexit
// destructor 0x142b896d0.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMax("fCombatOffensiveBashChanceMax", 0.05f);

// @f4 0x142b89710
// src: PC_PDB_2019 0x142a05670: fCombatOffensiveBashChanceMin. One definition, two functions: its dynamic initializer 0x142a05670 and its atexit
// destructor 0x142b89710.
SettingT<GameSettingCollection> fCombatOffensiveBashChanceMin("fCombatOffensiveBashChanceMin", 0.0f);

// @f4 0x142b89750
// src: PC_PDB_2019 0x142a056e0: fCombatOptimalActiveMaxRangeMax. One definition, two functions: its dynamic initializer 0x142a056e0 and its atexit
// destructor 0x142b89750.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeMax("fCombatOptimalActiveMaxRangeMax", 3072.0f);

// @f4 0x142b89790
// src: PC_PDB_2019 0x142a05750: fCombatOptimalActiveMaxRangeOffset. One definition, two functions: its dynamic initializer 0x142a05750 and its atexit
// destructor 0x142b89790.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeOffset("fCombatOptimalActiveMaxRangeOffset", 0.0f);

// @f4 0x142b897d0
// src: PC_PDB_2019 0x142a057c0: fCombatOptimalActiveMinRangeMult. One definition, two functions: its dynamic initializer 0x142a057c0 and its atexit
// destructor 0x142b897d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeMult("fCombatOptimalActiveMinRangeMult", 0.33f);

// @f4 0x142b89810
// src: PC_PDB_2019 0x142a05830: fCombatOptimalActiveMinRangeOffset. One definition, two functions: its dynamic initializer 0x142a05830 and its atexit
// destructor 0x142b89810.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeOffset("fCombatOptimalActiveMinRangeOffset", 1024.0f);

// @f4 0x142b89850
// src: PC_PDB_2019 0x142a058a0: fCombatOptimalActiveMinimumRangeMax. One definition, two functions: its dynamic initializer 0x142a058a0 and its atexit
// destructor 0x142b89850.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMax("fCombatOptimalActiveMinimumRangeMax", 64.0f);

// @f4 0x142b89890
// src: PC_PDB_2019 0x142a05910: fCombatOptimalActiveMinimumRangeMid. One definition, two functions: its dynamic initializer 0x142a05910 and its atexit
// destructor 0x142b89890.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMid("fCombatOptimalActiveMinimumRangeMid", 128.0f);

// @f4 0x142b898d0
// src: PC_PDB_2019 0x142a05980: fCombatOptimalActiveMinimumRangeMin. One definition, two functions: its dynamic initializer 0x142a05980 and its atexit
// destructor 0x142b898d0.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMin("fCombatOptimalActiveMinimumRangeMin", 384.0f);

// @f4 0x142b89910
// src: PC_PDB_2019 0x142a059f0: fCombatOptimalActiveRangeActorOffset. One definition, two functions: its dynamic initializer 0x142a059f0 and its atexit
// destructor 0x142b89910.
SettingT<GameSettingCollection> fCombatOptimalActiveRangeActorOffset("fCombatOptimalActiveRangeActorOffset", 128.0f);

// @f4 0x142b89950
// src: PC_PDB_2019 0x142a05a60: fCombatOptimalMaxRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05a60 and its atexit
// destructor 0x142b89950.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin("fCombatOptimalMaxRangeOffsetMin", 128.0f);

// @f4 0x142b89990
// src: PC_PDB_2019 0x142a05ad0: fCombatOptimalMaxRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05ad0 and its atexit
// destructor 0x142b89990.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax("fCombatOptimalMaxRangeOffsetMultMax", 0.25f);

// @f4 0x142b899d0
// src: PC_PDB_2019 0x142a05b40: fCombatOptimalMaxRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05b40 and its atexit
// destructor 0x142b899d0.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid("fCombatOptimalMaxRangeOffsetMultMid", 0.1f);

// @f4 0x142b89a10
// src: PC_PDB_2019 0x142a05bb0: fCombatOptimalMaxRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05bb0 and its atexit
// destructor 0x142b89a10.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin("fCombatOptimalMaxRangeOffsetMultMin", 0.1f);

// @f4 0x142b89a50
// src: PC_PDB_2019 0x142a05c20: fCombatOptimalMinRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05c20 and its atexit
// destructor 0x142b89a50.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin("fCombatOptimalMinRangeOffsetMin", 128.0f);

// @f4 0x142b89a90
// src: PC_PDB_2019 0x142a05c90: fCombatOptimalMinRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05c90 and its atexit
// destructor 0x142b89a90.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax("fCombatOptimalMinRangeOffsetMultMax", 0.1f);

// @f4 0x142b89ad0
// src: PC_PDB_2019 0x142a05d00: fCombatOptimalMinRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05d00 and its atexit
// destructor 0x142b89ad0.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid("fCombatOptimalMinRangeOffsetMultMid", 0.1f);

// @f4 0x142b89b10
// src: PC_PDB_2019 0x142a05d70: fCombatOptimalMinRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05d70 and its atexit
// destructor 0x142b89b10.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin("fCombatOptimalMinRangeOffsetMultMin", 0.33f);

// @f4 0x142b89b50
// src: PC_PDB_2019 0x142a05de0: fCombatOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05de0 and its atexit
// destructor 0x142b89b50.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMax("fCombatOptimalRangeMultMax", 1.5f);

// @f4 0x142b89b90
// src: PC_PDB_2019 0x142a05e50: fCombatOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05e50 and its atexit
// destructor 0x142b89b90.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMid("fCombatOptimalRangeMultMid", 1.0f);

// @f4 0x142b89bd0
// src: PC_PDB_2019 0x142a05ec0: fCombatOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a05ec0 and its atexit
// destructor 0x142b89bd0.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMin("fCombatOptimalRangeMultMin", 0.1f);

// @f4 0x142b89c10
// src: PC_PDB_2019 0x142a05f30: fCombatOptimalRangeTargetVisibilityMultMax. One definition, two functions: its dynamic initializer 0x142a05f30 and its atexit
// destructor 0x142b89c10.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax("fCombatOptimalRangeTargetVisibilityMultMax", 1.0f);

// @f4 0x142b89c50
// src: PC_PDB_2019 0x142a05fa0: fCombatOptimalRangeTargetVisibilityMultMin. One definition, two functions: its dynamic initializer 0x142a05fa0 and its atexit
// destructor 0x142b89c50.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin("fCombatOptimalRangeTargetVisibilityMultMin", 0.33f);

// @f4 0x142b89c90
// src: PC_PDB_2019 0x142a06010: fCombatOptimalRangeTargetVisibilityThresholdMax. One definition, two functions: its dynamic initializer 0x142a06010 and its atexit
// destructor 0x142b89c90.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMax("fCombatOptimalRangeTargetVisibilityThresholdMax", 0.5f);

// @f4 0x142b89cd0
// src: PC_PDB_2019 0x142a06080: fCombatOptimalRangeTargetVisibilityThresholdMin. One definition, two functions: its dynamic initializer 0x142a06080 and its atexit
// destructor 0x142b89cd0.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMin("fCombatOptimalRangeTargetVisibilityThresholdMin", 0.0f);

// @f4 0x142b89d10
// src: PC_PDB_2019 0x142a060f0: fCombatOrbitDistance. One definition, two functions: its dynamic initializer 0x142a060f0 and its atexit
// destructor 0x142b89d10.
SettingT<GameSettingCollection> fCombatOrbitDistance("fCombatOrbitDistance", 6000.0f);

// @f4 0x142b89d50
// src: PC_PDB_2019 0x142a06160: fCombatOrbitTimeMax. One definition, two functions: its dynamic initializer 0x142a06160 and its atexit
// destructor 0x142b89d50.
SettingT<GameSettingCollection> fCombatOrbitTimeMax("fCombatOrbitTimeMax", 12.0f);

// @f4 0x142b89d90
// src: PC_PDB_2019 0x142a061d0: fCombatOrbitTimeMin. One definition, two functions: its dynamic initializer 0x142a061d0 and its atexit
// destructor 0x142b89d90.
SettingT<GameSettingCollection> fCombatOrbitTimeMin("fCombatOrbitTimeMin", 3.0f);

// @f4 0x142b89dd0
// src: PC_PDB_2019 0x142a06240: fCombatParalyzeTacticalDuration. One definition, two functions: its dynamic initializer 0x142a06240 and its atexit
// destructor 0x142b89dd0.
SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration("fCombatParalyzeTacticalDuration", 10.0f);

// @f4 0x142b89e10
// src: PC_PDB_2019 0x142a062b0: fCombatParryChanceMax. One definition, two functions: its dynamic initializer 0x142a062b0 and its atexit
// destructor 0x142b89e10.
SettingT<GameSettingCollection> fCombatParryChanceMax("fCombatParryChanceMax", 1.0f);

// @f4 0x142b89e50
// src: PC_PDB_2019 0x142a06320: fCombatParryChanceMin. One definition, two functions: its dynamic initializer 0x142a06320 and its atexit
// destructor 0x142b89e50.
SettingT<GameSettingCollection> fCombatParryChanceMin("fCombatParryChanceMin", 0.0f);

// @f4 0x142b89e90
// src: PC_PDB_2019 0x142a06390: fCombatPathingAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06390 and its atexit
// destructor 0x142b89e90.
SettingT<GameSettingCollection> fCombatPathingAccelerationMult("fCombatPathingAccelerationMult", 2.0f);

// @f4 0x142b89ed0
// src: PC_PDB_2019 0x142a06400: fCombatPathingAddNodeMaxCost. One definition, two functions: its dynamic initializer 0x142a06400 and its atexit
// destructor 0x142b89ed0.
SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost("fCombatPathingAddNodeMaxCost", 1073741800.0f);

// @f4 0x142b89f10
// src: PC_PDB_2019 0x142a06470: fCombatPathingCurvedPathSmoothingMult. One definition, two functions: its dynamic initializer 0x142a06470 and its atexit
// destructor 0x142b89f10.
SettingT<GameSettingCollection> fCombatPathingCurvedPathSmoothingMult("fCombatPathingCurvedPathSmoothingMult", 0.1f);

// @f4 0x142b89f50
// src: PC_PDB_2019 0x142a064e0: fCombatPathingDecelerationMult. One definition, two functions: its dynamic initializer 0x142a064e0 and its atexit
// destructor 0x142b89f50.
SettingT<GameSettingCollection> fCombatPathingDecelerationMult("fCombatPathingDecelerationMult", 2.0f);

// @f4 0x142b89f90
// src: PC_PDB_2019 0x142a06550: fCombatPathingDefaultTargetHeight. One definition, two functions: its dynamic initializer 0x142a06550 and its atexit
// destructor 0x142b89f90.
SettingT<GameSettingCollection> fCombatPathingDefaultTargetHeight("fCombatPathingDefaultTargetHeight", 32.0f);

// @f4 0x142b89fd0
// src: PC_PDB_2019 0x142a065c0: fCombatPathingFindValidNavmeshLocationBuffer. One definition, two functions: its dynamic initializer 0x142a065c0 and its atexit
// destructor 0x142b89fd0.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationBuffer("fCombatPathingFindValidNavmeshLocationBuffer", 16.0f);

// @f4 0x142b8a010
// src: PC_PDB_2019 0x142a06630: fCombatPathingFindValidNavmeshLocationOffset. One definition, two functions: its dynamic initializer 0x142a06630 and its atexit
// destructor 0x142b8a010.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationOffset("fCombatPathingFindValidNavmeshLocationOffset", 0.01f);

// @f4 0x142b8a050
// src: PC_PDB_2019 0x142a066a0: fCombatPathingFloatHeightOffset. One definition, two functions: its dynamic initializer 0x142a066a0 and its atexit
// destructor 0x142b8a050.
SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset("fCombatPathingFloatHeightOffset", 64.0f);

// @f4 0x142b8a090
// src: PC_PDB_2019 0x142a06710: fCombatPathingGetPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a06710 and its atexit
// destructor 0x142b8a090.
SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold("fCombatPathingGetPathDistanceThreshold", 128.0f);

// @f4 0x142b8a0d0
// src: PC_PDB_2019 0x142a06780: fCombatPathingGoalRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a06780 and its atexit
// destructor 0x142b8a0d0.
SettingT<GameSettingCollection> fCombatPathingGoalRayCastPathDistance("fCombatPathingGoalRayCastPathDistance", 512.0f);

// @f4 0x142b8a110
// src: PC_PDB_2019 0x142a067f0: fCombatPathingHeightOffsetMult. One definition, two functions: its dynamic initializer 0x142a067f0 and its atexit
// destructor 0x142b8a110.
SettingT<GameSettingCollection> fCombatPathingHeightOffsetMult("fCombatPathingHeightOffsetMult", 3.0f);

// @f4 0x142b8a150
// src: PC_PDB_2019 0x142a06860: fCombatPathingIncompletePathMinDistance. One definition, two functions: its dynamic initializer 0x142a06860 and its atexit
// destructor 0x142b8a150.
SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance("fCombatPathingIncompletePathMinDistance", 64.0f);

// @f4 0x142b8a190
// src: PC_PDB_2019 0x142a068d0: fCombatPathingInitialHeadingSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a068d0 and its atexit
// destructor 0x142b8a190.
SettingT<GameSettingCollection> fCombatPathingInitialHeadingSpeedThreshold("fCombatPathingInitialHeadingSpeedThreshold", 96.0f);

// @f4 0x142b8a1d0
// src: PC_PDB_2019 0x142a06940: fCombatPathingLocationCenterOffsetMult. One definition, two functions: its dynamic initializer 0x142a06940 and its atexit
// destructor 0x142b8a1d0.
SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult("fCombatPathingLocationCenterOffsetMult", 0.02f);

// @f4 0x142b8a210
// src: PC_PDB_2019 0x142a069b0: fCombatPathingNormalizedRotationSpeed. One definition, two functions: its dynamic initializer 0x142a069b0 and its atexit
// destructor 0x142b8a210.
SettingT<GameSettingCollection> fCombatPathingNormalizedRotationSpeed("fCombatPathingNormalizedRotationSpeed", 2.25f);

// @f4 0x142b8a250
// src: PC_PDB_2019 0x142a06a20: fCombatPathingObstacleAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a06a20 and its atexit
// destructor 0x142b8a250.
SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost("fCombatPathingObstacleAvoidNodeCost", 1.0f);

// @f4 0x142b8a290
// src: PC_PDB_2019 0x142a06a90: fCombatPathingPreferredAreaCostMult. One definition, two functions: its dynamic initializer 0x142a06a90 and its atexit
// destructor 0x142b8a290.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult("fCombatPathingPreferredAreaCostMult", 0.5f);

// @f4 0x142b8a2d0
// src: PC_PDB_2019 0x142a06b00: fCombatPathingPreferredAreaExitCost. One definition, two functions: its dynamic initializer 0x142a06b00 and its atexit
// destructor 0x142b8a2d0.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaExitCost("fCombatPathingPreferredAreaExitCost", 256.0f);

// @f4 0x142b8a310
// src: PC_PDB_2019 0x142a06b70: fCombatPathingRefLocationUpdateDistance. One definition, two functions: its dynamic initializer 0x142a06b70 and its atexit
// destructor 0x142b8a310.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance("fCombatPathingRefLocationUpdateDistance", 32.0f);

// @f4 0x142b8a350
// src: PC_PDB_2019 0x142a06be0: fCombatPathingRefLocationUpdateTimeDistanceMax. One definition, two functions: its dynamic initializer 0x142a06be0 and its atexit
// destructor 0x142b8a350.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMax("fCombatPathingRefLocationUpdateTimeDistanceMax", 4096.0f);

// @f4 0x142b8a390
// src: PC_PDB_2019 0x142a06c50: fCombatPathingRefLocationUpdateTimeDistanceMin. One definition, two functions: its dynamic initializer 0x142a06c50 and its atexit
// destructor 0x142b8a390.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeDistanceMin("fCombatPathingRefLocationUpdateTimeDistanceMin", 1024.0f);

// @f4 0x142b8a3d0
// src: PC_PDB_2019 0x142a06cc0: fCombatPathingRefLocationUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a06cc0 and its atexit
// destructor 0x142b8a3d0.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMax("fCombatPathingRefLocationUpdateTimeMax", 2.5f);

// @f4 0x142b8a410
// src: PC_PDB_2019 0x142a06d30: fCombatPathingRefLocationUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a06d30 and its atexit
// destructor 0x142b8a410.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMin("fCombatPathingRefLocationUpdateTimeMin", 0.25f);

// @f4 0x142b8a450
// src: PC_PDB_2019 0x142a06da0: fCombatPathingRetryWaitTime. One definition, two functions: its dynamic initializer 0x142a06da0 and its atexit
// destructor 0x142b8a450.
SettingT<GameSettingCollection> fCombatPathingRetryWaitTime("fCombatPathingRetryWaitTime", 0.25f);

// @f4 0x142b8a490
// src: PC_PDB_2019 0x142a06e10: fCombatPathingRotationAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06e10 and its atexit
// destructor 0x142b8a490.
SettingT<GameSettingCollection> fCombatPathingRotationAccelerationMult("fCombatPathingRotationAccelerationMult", 2.0f);

// @f4 0x142b8a4d0
// src: PC_PDB_2019 0x142a06e80: fCombatPathingSpeedValueFastRun. One definition, two functions: its dynamic initializer 0x142a06e80 and its atexit
// destructor 0x142b8a4d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastRun("fCombatPathingSpeedValueFastRun", 2.25f);

// @f4 0x142b8a510
// src: PC_PDB_2019 0x142a06ef0: fCombatPathingSpeedValueFastWalk. One definition, two functions: its dynamic initializer 0x142a06ef0 and its atexit
// destructor 0x142b8a510.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastWalk("fCombatPathingSpeedValueFastWalk", 1.167f);

// @f4 0x142b8a550
// src: PC_PDB_2019 0x142a06f60: fCombatPathingSpeedValueJog. One definition, two functions: its dynamic initializer 0x142a06f60 and its atexit
// destructor 0x142b8a550.
SettingT<GameSettingCollection> fCombatPathingSpeedValueJog("fCombatPathingSpeedValueJog", 1.33f);

// @f4 0x142b8a590
// src: PC_PDB_2019 0x142a06fd0: fCombatPathingSpeedValueNone. One definition, two functions: its dynamic initializer 0x142a06fd0 and its atexit
// destructor 0x142b8a590.
SettingT<GameSettingCollection> fCombatPathingSpeedValueNone("fCombatPathingSpeedValueNone", 0.0f);

// @f4 0x142b8a5d0
// src: PC_PDB_2019 0x142a07040: fCombatPathingSpeedValueRun. One definition, two functions: its dynamic initializer 0x142a07040 and its atexit
// destructor 0x142b8a5d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueRun("fCombatPathingSpeedValueRun", 2.0f);

// @f4 0x142b8a610
// src: PC_PDB_2019 0x142a070b0: fCombatPathingSpeedValueSlowRun. One definition, two functions: its dynamic initializer 0x142a070b0 and its atexit
// destructor 0x142b8a610.
SettingT<GameSettingCollection> fCombatPathingSpeedValueSlowRun("fCombatPathingSpeedValueSlowRun", 1.66f);

// @f4 0x142b8a650
// src: PC_PDB_2019 0x142a07120: fCombatPathingSpeedValueWalk. One definition, two functions: its dynamic initializer 0x142a07120 and its atexit
// destructor 0x142b8a650.
SettingT<GameSettingCollection> fCombatPathingSpeedValueWalk("fCombatPathingSpeedValueWalk", 1.0f);

// @f4 0x142b8a690
// src: PC_PDB_2019 0x142a07190: fCombatPathingStartRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07190 and its atexit
// destructor 0x142b8a690.
SettingT<GameSettingCollection> fCombatPathingStartRayCastPathDistance("fCombatPathingStartRayCastPathDistance", 512.0f);

// @f4 0x142b8a6d0
// src: PC_PDB_2019 0x142a07200: fCombatPathingStopDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07200 and its atexit
// destructor 0x142b8a6d0.
SettingT<GameSettingCollection> fCombatPathingStopDecelerationMult("fCombatPathingStopDecelerationMult", 4.0f);

// @f4 0x142b8a710
// src: PC_PDB_2019 0x142a07270: fCombatPathingStopImmediateDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07270 and its atexit
// destructor 0x142b8a710.
SettingT<GameSettingCollection> fCombatPathingStopImmediateDecelerationMult("fCombatPathingStopImmediateDecelerationMult", 100000.0f);

// @f4 0x142b8a750
// src: PC_PDB_2019 0x142a072e0: fCombatPathingStraightPathCheckDistance. One definition, two functions: its dynamic initializer 0x142a072e0 and its atexit
// destructor 0x142b8a750.
SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance("fCombatPathingStraightPathCheckDistance", 384.0f);

// @f4 0x142b8a790
// src: PC_PDB_2019 0x142a07350: fCombatPathingStraightPathIntervalDistance. One definition, two functions: its dynamic initializer 0x142a07350 and its atexit
// destructor 0x142b8a790.
SettingT<GameSettingCollection> fCombatPathingStraightPathIntervalDistance("fCombatPathingStraightPathIntervalDistance", 32.0f);

// @f4 0x142b8a7d0
// src: PC_PDB_2019 0x142a073c0: fCombatPathingStraightPathRadiusMin. One definition, two functions: its dynamic initializer 0x142a073c0 and its atexit
// destructor 0x142b8a7d0.
SettingT<GameSettingCollection> fCombatPathingStraightPathRadiusMin("fCombatPathingStraightPathRadiusMin", 8.0f);

// @f4 0x142b8a810
// src: PC_PDB_2019 0x142a07430: fCombatPathingStraightPathSideEndOffsetMult. One definition, two functions: its dynamic initializer 0x142a07430 and its atexit
// destructor 0x142b8a810.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideEndOffsetMult("fCombatPathingStraightPathSideEndOffsetMult", 1.0f);

// @f4 0x142b8a850
// src: PC_PDB_2019 0x142a074a0: fCombatPathingStraightPathSideStartOffsetMult. One definition, two functions: its dynamic initializer 0x142a074a0 and its atexit
// destructor 0x142b8a850.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideStartOffsetMult("fCombatPathingStraightPathSideStartOffsetMult", 1.0f);

// @f4 0x142b8a890
// src: PC_PDB_2019 0x142a07510: fCombatPathingStraightRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07510 and its atexit
// destructor 0x142b8a890.
SettingT<GameSettingCollection> fCombatPathingStraightRayCastPathDistance("fCombatPathingStraightRayCastPathDistance", 1024.0f);

// @f4 0x142b8a8d0
// src: PC_PDB_2019 0x142a07580: fCombatPathingTeleportNodeHeightOffset. One definition, two functions: its dynamic initializer 0x142a07580 and its atexit
// destructor 0x142b8a8d0.
SettingT<GameSettingCollection> fCombatPathingTeleportNodeHeightOffset("fCombatPathingTeleportNodeHeightOffset", -1024.0f);

// @f4 0x142b8a910
// src: PC_PDB_2019 0x142a075f0: fCombatPathingTunnelControllerUpdateTime. One definition, two functions: its dynamic initializer 0x142a075f0 and its atexit
// destructor 0x142b8a910.
SettingT<GameSettingCollection> fCombatPathingTunnelControllerUpdateTime("fCombatPathingTunnelControllerUpdateTime", 0.1f);

// @f4 0x142b8a950
// src: PC_PDB_2019 0x142a07660: fCombatPathingTunnelExitSearchCost. One definition, two functions: its dynamic initializer 0x142a07660 and its atexit
// destructor 0x142b8a950.
SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost("fCombatPathingTunnelExitSearchCost", 0.0f);

// @f4 0x142b8a990
// src: PC_PDB_2019 0x142a076d0: fCombatPathingTunnelHavokSearchDistance. One definition, two functions: its dynamic initializer 0x142a076d0 and its atexit
// destructor 0x142b8a990.
SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance("fCombatPathingTunnelHavokSearchDistance", 2048.0f);

// @f4 0x142b8a9d0
// src: PC_PDB_2019 0x142a07740: fCombatPathingTunnelMaximumTime. One definition, two functions: its dynamic initializer 0x142a07740 and its atexit
// destructor 0x142b8a9d0.
SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime("fCombatPathingTunnelMaximumTime", 7.5f);

// @f4 0x142b8aa10
// src: PC_PDB_2019 0x142a077b0: fCombatPathingTunnelRestrictTime. One definition, two functions: its dynamic initializer 0x142a077b0 and its atexit
// destructor 0x142b8aa10.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictTime("fCombatPathingTunnelRestrictTime", 5.0f);

// @f4 0x142b8aa50
// src: PC_PDB_2019 0x142a07820: fCombatPathingTunnelRestrictedSearchCost. One definition, two functions: its dynamic initializer 0x142a07820 and its atexit
// destructor 0x142b8aa50.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost("fCombatPathingTunnelRestrictedSearchCost", 1536.0f);

// @f4 0x142b8aa90
// src: PC_PDB_2019 0x142a07890: fCombatPathingTunnelSearchCostDistanceMax. One definition, two functions: its dynamic initializer 0x142a07890 and its atexit
// destructor 0x142b8aa90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax("fCombatPathingTunnelSearchCostDistanceMax", 768.0f);

// @f4 0x142b8aad0
// src: PC_PDB_2019 0x142a07900: fCombatPathingTunnelSearchCostDistanceMin. One definition, two functions: its dynamic initializer 0x142a07900 and its atexit
// destructor 0x142b8aad0.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin("fCombatPathingTunnelSearchCostDistanceMin", 256.0f);

// @f4 0x142b8ab10
// src: PC_PDB_2019 0x142a07970: fCombatPathingTunnelSearchCostMax. One definition, two functions: its dynamic initializer 0x142a07970 and its atexit
// destructor 0x142b8ab10.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax("fCombatPathingTunnelSearchCostMax", 1024.0f);

// @f4 0x142b8ab50
// src: PC_PDB_2019 0x142a079e0: fCombatPathingTunnelSearchCostMin. One definition, two functions: its dynamic initializer 0x142a079e0 and its atexit
// destructor 0x142b8ab50.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin("fCombatPathingTunnelSearchCostMin", 384.0f);

// @f4 0x142b8ab90
// src: PC_PDB_2019 0x142a07a50: fCombatPathingTunnelSearchCurvedPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a07a50 and its atexit
// destructor 0x142b8ab90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin("fCombatPathingTunnelSearchCurvedPathDistanceMin", 512.0f);

// @f4 0x142b8abd0
// src: PC_PDB_2019 0x142a07ac0: fCombatPathingTunnelSpeed. One definition, two functions: its dynamic initializer 0x142a07ac0 and its atexit
// destructor 0x142b8abd0.
SettingT<GameSettingCollection> fCombatPathingTunnelSpeed("fCombatPathingTunnelSpeed", 768.0f);

// @f4 0x142b8ac10
// src: PC_PDB_2019 0x142a07b30: fCombatPathingTunnelTimeMax. One definition, two functions: its dynamic initializer 0x142a07b30 and its atexit
// destructor 0x142b8ac10.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax("fCombatPathingTunnelTimeMax", 2.0f);

// @f4 0x142b8ac50
// src: PC_PDB_2019 0x142a07ba0: fCombatPathingTunnelTimeMin. One definition, two functions: its dynamic initializer 0x142a07ba0 and its atexit
// destructor 0x142b8ac50.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin("fCombatPathingTunnelTimeMin", 0.5f);

// @f4 0x142b8ac90
// src: PC_PDB_2019 0x142a07c10: fCombatPathingUpdatePathCostMult. One definition, two functions: its dynamic initializer 0x142a07c10 and its atexit
// destructor 0x142b8ac90.
SettingT<GameSettingCollection> fCombatPathingUpdatePathCostMult("fCombatPathingUpdatePathCostMult", 0.67f);

// @f4 0x142b8acd0
// src: PC_PDB_2019 0x142a07c80: fCombatPerchAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a07c80 and its atexit
// destructor 0x142b8acd0.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMax("fCombatPerchAttackChanceMax", 1.0f);

// @f4 0x142b8ad10
// src: PC_PDB_2019 0x142a07cf0: fCombatPerchAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a07cf0 and its atexit
// destructor 0x142b8ad10.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMin("fCombatPerchAttackChanceMin", 0.0f);

// @f4 0x142b8ad50
// src: PC_PDB_2019 0x142a07d60: fCombatPerchAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a07d60 and its atexit
// destructor 0x142b8ad50.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMax("fCombatPerchAttackTimeMax", 15.0f);

// @f4 0x142b8ad90
// src: PC_PDB_2019 0x142a07dd0: fCombatPerchAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a07dd0 and its atexit
// destructor 0x142b8ad90.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMin("fCombatPerchAttackTimeMin", 7.5f);

// @f4 0x142b8add0
// src: PC_PDB_2019 0x142a07e40: fCombatPerchMaxTargetAngle. One definition, two functions: its dynamic initializer 0x142a07e40 and its atexit
// destructor 0x142b8add0.
SettingT<GameSettingCollection> fCombatPerchMaxTargetAngle("fCombatPerchMaxTargetAngle", 75.0f);

// @f4 0x142b8ae10
// src: PC_PDB_2019 0x142a07eb0: fCombatPositionAngleBuffer. One definition, two functions: its dynamic initializer 0x142a07eb0 and its atexit
// destructor 0x142b8ae10.
SettingT<GameSettingCollection> fCombatPositionAngleBuffer("fCombatPositionAngleBuffer", 0.25f);

// @f4 0x142b8ae50
// src: PC_PDB_2019 0x142a07f20: fCombatPositionLOFMinimumRange. One definition, two functions: its dynamic initializer 0x142a07f20 and its atexit
// destructor 0x142b8ae50.
SettingT<GameSettingCollection> fCombatPositionLOFMinimumRange("fCombatPositionLOFMinimumRange", 384.0f);

// @f4 0x142b8ae90
// src: PC_PDB_2019 0x142a07f90: fCombatPositionRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a07f90 and its atexit
// destructor 0x142b8ae90.
SettingT<GameSettingCollection> fCombatPositionRadiusBuffer("fCombatPositionRadiusBuffer", 8.0f);

// @f4 0x142b8aed0
// src: PC_PDB_2019 0x142a08000: fCombatProjectileGrenadeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08000 and its atexit
// destructor 0x142b8aed0.
SettingT<GameSettingCollection> fCombatProjectileGrenadeMaxRangeMult("fCombatProjectileGrenadeMaxRangeMult", 1.0f);

// @f4 0x142b8af10
// src: PC_PDB_2019 0x142a08070: fCombatProjectileMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08070 and its atexit
// destructor 0x142b8af10.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeMult("fCombatProjectileMaxRangeMult", 0.9f);

// @f4 0x142b8af50
// src: PC_PDB_2019 0x142a080e0: fCombatQuestActorOffNavmeshTimeThreshold. One definition, two functions: its dynamic initializer 0x142a080e0 and its atexit
// destructor 0x142b8af50.
SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold("fCombatQuestActorOffNavmeshTimeThreshold", 10.0f);

// @f4 0x142b8af90
// src: PC_PDB_2019 0x142a08150: fCombatRangeSize. One definition, two functions: its dynamic initializer 0x142a08150 and its atexit
// destructor 0x142b8af90.
SettingT<GameSettingCollection> fCombatRangeSize("fCombatRangeSize", 256.0f);

// @f4 0x142b8afd0
// src: PC_PDB_2019 0x142a081c0: fCombatRangedBowAimVariance. One definition, two functions: its dynamic initializer 0x142a081c0 and its atexit
// destructor 0x142b8afd0.
SettingT<GameSettingCollection> fCombatRangedBowAimVariance("fCombatRangedBowAimVariance", 0.9f);

// @f4 0x142b8b010
// src: PC_PDB_2019 0x142a08230: fCombatRangedBowAttackChanceLastAttackBonus. One definition, two functions: its dynamic initializer 0x142a08230 and its atexit
// destructor 0x142b8b010.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonus("fCombatRangedBowAttackChanceLastAttackBonus", 0.5f);

// @f4 0x142b8b050
// src: PC_PDB_2019 0x142a082a0: fCombatRangedBowAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x142a082a0 and its atexit
// destructor 0x142b8b050.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonusTime("fCombatRangedBowAttackChanceLastAttackBonusTime", 10.0f);

// @f4 0x142b8b090
// src: PC_PDB_2019 0x142a08310: fCombatRangedBowAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a08310 and its atexit
// destructor 0x142b8b090.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMax("fCombatRangedBowAttackChanceMax", 1.0f);

// @f4 0x142b8b0d0
// src: PC_PDB_2019 0x142a08380: fCombatRangedBowAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a08380 and its atexit
// destructor 0x142b8b0d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMin("fCombatRangedBowAttackChanceMin", 0.05f);

// @f4 0x142b8b110
// src: PC_PDB_2019 0x142a083f0: fCombatRangedBowAttackHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x142a083f0 and its atexit
// destructor 0x142b8b110.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeAbsoluteMin("fCombatRangedBowAttackHoldTimeAbsoluteMin", 0.1f);

// @f4 0x142b8b150
// src: PC_PDB_2019 0x142a08460: fCombatRangedBowAttackHoldTimeMax. One definition, two functions: its dynamic initializer 0x142a08460 and its atexit
// destructor 0x142b8b150.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMax("fCombatRangedBowAttackHoldTimeMax", 1.5f);

// @f4 0x142b8b190
// src: PC_PDB_2019 0x142a084d0: fCombatRangedBowAttackHoldTimeMin. One definition, two functions: its dynamic initializer 0x142a084d0 and its atexit
// destructor 0x142b8b190.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMin("fCombatRangedBowAttackHoldTimeMin", 0.25f);

// @f4 0x142b8b1d0
// src: PC_PDB_2019 0x142a08540: fCombatRangedBowAttackHoldTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a08540 and its atexit
// destructor 0x142b8b1d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMinDistance("fCombatRangedBowAttackHoldTimeMinDistance", 256.0f);

// @f4 0x142b8b210
// src: PC_PDB_2019 0x142a085b0: fCombatRangedBowAttackMaximumHoldTime. One definition, two functions: its dynamic initializer 0x142a085b0 and its atexit
// destructor 0x142b8b210.
SettingT<GameSettingCollection> fCombatRangedBowAttackMaximumHoldTime("fCombatRangedBowAttackMaximumHoldTime", 10.0f);

// @f4 0x142b8b250
// src: PC_PDB_2019 0x142a08620: fCombatRangedBowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08620 and its atexit
// destructor 0x142b8b250.
SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc("fCombatRangedBowProjectileFiringArc", 30.0f);

// @f4 0x142b8b290
// src: PC_PDB_2019 0x142a08690: fCombatRangedDistance. One definition, two functions: its dynamic initializer 0x142a08690 and its atexit
// destructor 0x142b8b290.
SettingT<GameSettingCollection> fCombatRangedDistance("fCombatRangedDistance", 1024.0f);

// @f4 0x142b8b2d0
// src: PC_PDB_2019 0x142a08700: fCombatRangedGrenadeExplosionRadiusPower. One definition, two functions: its dynamic initializer 0x142a08700 and its atexit
// destructor 0x142b8b2d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeExplosionRadiusPower("fCombatRangedGrenadeExplosionRadiusPower", 0.25f);

// @f4 0x142b8b310
// src: PC_PDB_2019 0x142a08770: fCombatRangedGrenadeFlushTargetDelay. One definition, two functions: its dynamic initializer 0x142a08770 and its atexit
// destructor 0x142b8b310.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetDelay("fCombatRangedGrenadeFlushTargetDelay", 15.0f);

// @f4 0x142b8b350
// src: PC_PDB_2019 0x142a087e0: fCombatRangedGrenadeFlushTargetGroupDelay. One definition, two functions: its dynamic initializer 0x142a087e0 and its atexit
// destructor 0x142b8b350.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetGroupDelay("fCombatRangedGrenadeFlushTargetGroupDelay", 5.0f);

// @f4 0x142b8b390
// src: PC_PDB_2019 0x142a08850: fCombatRangedGrenadeFlushTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a08850 and its atexit
// destructor 0x142b8b390.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetLastSeenTime("fCombatRangedGrenadeFlushTargetLastSeenTime", 5.0f);

// @f4 0x142b8b3d0
// src: PC_PDB_2019 0x142a088c0: fCombatRangedGrenadeProjectileDelay. One definition, two functions: its dynamic initializer 0x142a088c0 and its atexit
// destructor 0x142b8b3d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileDelay("fCombatRangedGrenadeProjectileDelay", 0.5f);

// @f4 0x142b8b410
// src: PC_PDB_2019 0x142a08930: fCombatRangedGrenadeProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08930 and its atexit
// destructor 0x142b8b410.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc("fCombatRangedGrenadeProjectileFiringArc", 30.0f);

// @f4 0x142b8b450
// src: PC_PDB_2019 0x142a089a0: fCombatRangedGrenadeSuppressChance. One definition, two functions: its dynamic initializer 0x142a089a0 and its atexit
// destructor 0x142b8b450.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance("fCombatRangedGrenadeSuppressChance", 0.75f);

// @f4 0x142b8b490
// src: PC_PDB_2019 0x142a08a10: fCombatRangedGrenadeSuppressChanceSelf. One definition, two functions: its dynamic initializer 0x142a08a10 and its atexit
// destructor 0x142b8b490.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf("fCombatRangedGrenadeSuppressChanceSelf", 0.5f);

// @f4 0x142b8b4d0
// src: PC_PDB_2019 0x142a08a80: fCombatRangedGrenadeSuppressScoreMult. One definition, two functions: its dynamic initializer 0x142a08a80 and its atexit
// destructor 0x142b8b4d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult("fCombatRangedGrenadeSuppressScoreMult", 0.25f);

// @f4 0x142b8b510
// src: PC_PDB_2019 0x142a08af0: fCombatRangedGrenadeThrowAtGroupMinExplosionRadius. One definition, two functions: its dynamic initializer 0x142a08af0 and its atexit
// destructor 0x142b8b510.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowAtGroupMinExplosionRadius("fCombatRangedGrenadeThrowAtGroupMinExplosionRadius", 192.0f);

// @f4 0x142b8b550
// src: PC_PDB_2019 0x142a08b60: fCombatRangedGrenadeThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a08b60 and its atexit
// destructor 0x142b8b550.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax("fCombatRangedGrenadeThrowChanceMax", 0.05f);

// @f4 0x142b8b590
// src: PC_PDB_2019 0x142a08bd0: fCombatRangedGrenadeThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a08bd0 and its atexit
// destructor 0x142b8b590.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin("fCombatRangedGrenadeThrowChanceMin", 0.0f);

// @f4 0x142b8b5d0
// src: PC_PDB_2019 0x142a08c40: fCombatRangedGrenadeThrowChanceMultCover. One definition, two functions: its dynamic initializer 0x142a08c40 and its atexit
// destructor 0x142b8b5d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover("fCombatRangedGrenadeThrowChanceMultCover", 0.5f);

// @f4 0x142b8b610
// src: PC_PDB_2019 0x142a08cb0: fCombatRangedGrenadeThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a08cb0 and its atexit
// destructor 0x142b8b610.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial("fCombatRangedGrenadeThrowChanceMultInitial", 2.0f);

// @f4 0x142b8b650
// src: PC_PDB_2019 0x142a08d20: fCombatRangedGrenadeThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a08d20 and its atexit
// destructor 0x142b8b650.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited("fCombatRangedGrenadeThrowChanceMultLimited", 0.25f);

// @f4 0x142b8b690
// src: PC_PDB_2019 0x142a08d90: fCombatRangedGrenadeThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a08d90 and its atexit
// destructor 0x142b8b690.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax("fCombatRangedGrenadeThrowChanceMultMax", 10.0f);

// @f4 0x142b8b6d0
// src: PC_PDB_2019 0x142a08e00: fCombatRangedGrenadeThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a08e00 and its atexit
// destructor 0x142b8b6d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin("fCombatRangedGrenadeThrowChanceMultMin", 1.0f);

// @f4 0x142b8b710
// src: PC_PDB_2019 0x142a08e70: fCombatRangedGrenadeThrowChanceMultSuppressing. One definition, two functions: its dynamic initializer 0x142a08e70 and its atexit
// destructor 0x142b8b710.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing("fCombatRangedGrenadeThrowChanceMultSuppressing", 10.0f);

// @f4 0x142b8b750
// src: PC_PDB_2019 0x142a08ee0: fCombatRangedGrenadeThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a08ee0 and its atexit
// destructor 0x142b8b750.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax("fCombatRangedGrenadeThrowChanceMultTimeMax", 30.0f);

// @f4 0x142b8b790
// src: PC_PDB_2019 0x142a08f50: fCombatRangedGrenadeThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a08f50 and its atexit
// destructor 0x142b8b790.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMin("fCombatRangedGrenadeThrowChanceMultTimeMin", 7.5f);

// @f4 0x142b8b7d0
// src: PC_PDB_2019 0x142a08fc0: fCombatRangedGrenadeThrowDelay. One definition, two functions: its dynamic initializer 0x142a08fc0 and its atexit
// destructor 0x142b8b7d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay("fCombatRangedGrenadeThrowDelay", 7.5f);

// @f4 0x142b8b810
// src: PC_PDB_2019 0x142a09030: fCombatRangedGrenadeThrowGroupDelay. One definition, two functions: its dynamic initializer 0x142a09030 and its atexit
// destructor 0x142b8b810.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowGroupDelay("fCombatRangedGrenadeThrowGroupDelay", 5.0f);

// @f4 0x142b8b850
// src: PC_PDB_2019 0x142a090a0: fCombatRangedGrenadeThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a090a0 and its atexit
// destructor 0x142b8b850.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange("fCombatRangedGrenadeThrowMinimumRange", 512.0f);

// @f4 0x142b8b890
// src: PC_PDB_2019 0x142a09110: fCombatRangedGrenadeThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a09110 and its atexit
// destructor 0x142b8b890.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowUnreachableDelay("fCombatRangedGrenadeThrowUnreachableDelay", 2.5f);

// @f4 0x142b8b8d0
// src: PC_PDB_2019 0x142a09180: fCombatRangedGunAccuracyExplosionRadiusMult. One definition, two functions: its dynamic initializer 0x142a09180 and its atexit
// destructor 0x142b8b8d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyExplosionRadiusMult("fCombatRangedGunAccuracyExplosionRadiusMult", 0.5f);

// @f4 0x142b8b910
// src: PC_PDB_2019 0x142a091f0: fCombatRangedGunAccuracyMinAccuracy. One definition, two functions: its dynamic initializer 0x142a091f0 and its atexit
// destructor 0x142b8b910.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinAccuracy("fCombatRangedGunAccuracyMinAccuracy", 0.4f);

// @f4 0x142b8b950
// src: PC_PDB_2019 0x142a09260: fCombatRangedGunAccuracyMinFireConeSize. One definition, two functions: its dynamic initializer 0x142a09260 and its atexit
// destructor 0x142b8b950.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinFireConeSize("fCombatRangedGunAccuracyMinFireConeSize", 0.1f);

// @f4 0x142b8b990
// src: PC_PDB_2019 0x142a092d0: fCombatRangedGunAccuracyMinRange. One definition, two functions: its dynamic initializer 0x142a092d0 and its atexit
// destructor 0x142b8b990.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinRange("fCombatRangedGunAccuracyMinRange", 512.0f);

// @f4 0x142b8b9d0
// src: PC_PDB_2019 0x142a09340: fCombatRangedGunAccuracyMultipleProjectileMult. One definition, two functions: its dynamic initializer 0x142a09340 and its atexit
// destructor 0x142b8b9d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMultipleProjectileMult("fCombatRangedGunAccuracyMultipleProjectileMult", 1.33f);

// @f4 0x142b8ba10
// src: PC_PDB_2019 0x142a093b0: fCombatRangedGunAccuracyRoFCapacityThreshold. One definition, two functions: its dynamic initializer 0x142a093b0 and its atexit
// destructor 0x142b8ba10.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFCapacityThreshold("fCombatRangedGunAccuracyRoFCapacityThreshold", 100.0f);

// @f4 0x142b8ba50
// src: PC_PDB_2019 0x142a09420: fCombatRangedGunAccuracyRoFMult. One definition, two functions: its dynamic initializer 0x142a09420 and its atexit
// destructor 0x142b8ba50.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFMult("fCombatRangedGunAccuracyRoFMult", 3.0f);

// @f4 0x142b8ba90
// src: PC_PDB_2019 0x142a09490: fCombatRangedGunAccuracyRoFThreshold. One definition, two functions: its dynamic initializer 0x142a09490 and its atexit
// destructor 0x142b8ba90.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFThreshold("fCombatRangedGunAccuracyRoFThreshold", 20.0f);

// @f4 0x142b8bad0
// src: PC_PDB_2019 0x142a09500: fCombatRangedGunAccuracyTargetDefaultSize. One definition, two functions: its dynamic initializer 0x142a09500 and its atexit
// destructor 0x142b8bad0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyTargetDefaultSize("fCombatRangedGunAccuracyTargetDefaultSize", 32.0f);

// @f4 0x142b8bb10
// src: PC_PDB_2019 0x142a09570: fCombatRangedGunAimVariance. One definition, two functions: its dynamic initializer 0x142a09570 and its atexit
// destructor 0x142b8bb10.
SettingT<GameSettingCollection> fCombatRangedGunAimVariance("fCombatRangedGunAimVariance", 0.9f);

// @f4 0x142b8bb50
// src: PC_PDB_2019 0x142a095e0: fCombatRangedGunAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a095e0 and its atexit
// destructor 0x142b8bb50.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMax("fCombatRangedGunAttackChanceMax", 1.0f);

// @f4 0x142b8bb90
// src: PC_PDB_2019 0x142a09650: fCombatRangedGunAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a09650 and its atexit
// destructor 0x142b8bb90.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMin("fCombatRangedGunAttackChanceMin", 0.1f);

// @f4 0x142b8bbd0
// src: PC_PDB_2019 0x142a096c0: fCombatRangedGunAutomaticRecoilMax. One definition, two functions: its dynamic initializer 0x142a096c0 and its atexit
// destructor 0x142b8bbd0.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax("fCombatRangedGunAutomaticRecoilMax", 6.0f);

// @f4 0x142b8bc10
// src: PC_PDB_2019 0x142a09730: fCombatRangedGunAutomaticRecoilMid. One definition, two functions: its dynamic initializer 0x142a09730 and its atexit
// destructor 0x142b8bc10.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid("fCombatRangedGunAutomaticRecoilMid", 3.0f);

// @f4 0x142b8bc50
// src: PC_PDB_2019 0x142a097a0: fCombatRangedGunAutomaticRecoilMin. One definition, two functions: its dynamic initializer 0x142a097a0 and its atexit
// destructor 0x142b8bc50.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin("fCombatRangedGunAutomaticRecoilMin", 0.0f);

// @f4 0x142b8bc90
// src: PC_PDB_2019 0x142a09810: fCombatRangedGunBlindFireFiringArc. One definition, two functions: its dynamic initializer 0x142a09810 and its atexit
// destructor 0x142b8bc90.
SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc("fCombatRangedGunBlindFireFiringArc", 150.0f);

// @f4 0x142b8bcd0
// src: PC_PDB_2019 0x142a09880: fCombatRangedGunBurstFireCrippledMultipleMultMax. One definition, two functions: its dynamic initializer 0x142a09880 and its atexit
// destructor 0x142b8bcd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax("fCombatRangedGunBurstFireCrippledMultipleMultMax", -0.67f);

// @f4 0x142b8bd10
// src: PC_PDB_2019 0x142a098f0: fCombatRangedGunBurstFireCrippledMultipleMultMin. One definition, two functions: its dynamic initializer 0x142a098f0 and its atexit
// destructor 0x142b8bd10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin("fCombatRangedGunBurstFireCrippledMultipleMultMin", -0.25f);

// @f4 0x142b8bd50
// src: PC_PDB_2019 0x142a09960: fCombatRangedGunBurstFireCrippledSingleMultMax. One definition, two functions: its dynamic initializer 0x142a09960 and its atexit
// destructor 0x142b8bd50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax("fCombatRangedGunBurstFireCrippledSingleMultMax", -0.33f);

// @f4 0x142b8bd90
// src: PC_PDB_2019 0x142a099d0: fCombatRangedGunBurstFireCrippledSingleMultMin. One definition, two functions: its dynamic initializer 0x142a099d0 and its atexit
// destructor 0x142b8bd90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin("fCombatRangedGunBurstFireCrippledSingleMultMin", -0.16f);

// @f4 0x142b8bdd0
// src: PC_PDB_2019 0x142a09a40: fCombatRangedGunBurstFireTimeContinuous. One definition, two functions: its dynamic initializer 0x142a09a40 and its atexit
// destructor 0x142b8bdd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous("fCombatRangedGunBurstFireTimeContinuous", 1000.0f);

// @f4 0x142b8be10
// src: PC_PDB_2019 0x142a09ab0: fCombatRangedGunBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a09ab0 and its atexit
// destructor 0x142b8be10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult("fCombatRangedGunBurstFireTimeDistanceMult", 0.2f);

// @f4 0x142b8be50
// src: PC_PDB_2019 0x142a09b20: fCombatRangedGunBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a09b20 and its atexit
// destructor 0x142b8be50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax("fCombatRangedGunBurstFireTimeMax", 10.0f);

// @f4 0x142b8be90
// src: PC_PDB_2019 0x142a09b90: fCombatRangedGunBurstFireTimeMaxDistance. One definition, two functions: its dynamic initializer 0x142a09b90 and its atexit
// destructor 0x142b8be90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance("fCombatRangedGunBurstFireTimeMaxDistance", 1536.0f);

// @f4 0x142b8bed0
// src: PC_PDB_2019 0x142a09c00: fCombatRangedGunBurstFireTimeMaxDistanceMult. One definition, two functions: its dynamic initializer 0x142a09c00 and its atexit
// destructor 0x142b8bed0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult("fCombatRangedGunBurstFireTimeMaxDistanceMult", 1.5f);

// @f4 0x142b8bf10
// src: PC_PDB_2019 0x142a09c70: fCombatRangedGunBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a09c70 and its atexit
// destructor 0x142b8bf10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid("fCombatRangedGunBurstFireTimeMid", 1.0f);

// @f4 0x142b8bf50
// src: PC_PDB_2019 0x142a09ce0: fCombatRangedGunBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a09ce0 and its atexit
// destructor 0x142b8bf50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin("fCombatRangedGunBurstFireTimeMin", 0.67f);

// @f4 0x142b8bf90
// src: PC_PDB_2019 0x142a09d50: fCombatRangedGunBurstFireTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a09d50 and its atexit
// destructor 0x142b8bf90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance("fCombatRangedGunBurstFireTimeMinDistance", 384.0f);

// @f4 0x142b8bfd0
// src: PC_PDB_2019 0x142a09dc0: fCombatRangedGunBurstFireTimeMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a09dc0 and its atexit
// destructor 0x142b8bfd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult("fCombatRangedGunBurstFireTimeMinDistanceMult", 0.5f);

// @f4 0x142b8c010
// src: PC_PDB_2019 0x142a09e30: fCombatRangedGunBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a09e30 and its atexit
// destructor 0x142b8c010.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult("fCombatRangedGunBurstFireTimeVarianceMult", 0.15f);

// @f4 0x142b8c050
// src: PC_PDB_2019 0x142a09ea0: fCombatRangedGunChargeCooldownTimeMult. One definition, two functions: its dynamic initializer 0x142a09ea0 and its atexit
// destructor 0x142b8c050.
SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult("fCombatRangedGunChargeCooldownTimeMult", 1.0f);
