// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b7f890
// src: PC_PDB_2019 0x1429f4110: fCombatChargingSideswipeRechargeTime. One definition, two functions: its dynamic initializer 0x1429f4110 and its atexit
// destructor 0x142b7f890.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeTime("fCombatChargingSideswipeRechargeTime", 1.5f);

// @f4 0x142b7f8d0
// src: PC_PDB_2019 0x1429f4180: fCombatChargingSideswipeRelentTime. One definition, two functions: its dynamic initializer 0x1429f4180 and its atexit
// destructor 0x142b7f8d0.
SettingT<GameSettingCollection> fCombatChargingSideswipeRelentTime("fCombatChargingSideswipeRelentTime", 2.0f);

// @f4 0x142b7f910
// src: PC_PDB_2019 0x1429f41f0: fCombatChargingSprintAlwaysRange. One definition, two functions: its dynamic initializer 0x1429f41f0 and its atexit
// destructor 0x142b7f910.
SettingT<GameSettingCollection> fCombatChargingSprintAlwaysRange("fCombatChargingSprintAlwaysRange", 1200.0f);

// @f4 0x142b7f950
// src: PC_PDB_2019 0x1429f4260: fCombatChargingSprintAwayDistance. One definition, two functions: its dynamic initializer 0x1429f4260 and its atexit
// destructor 0x142b7f950.
SettingT<GameSettingCollection> fCombatChargingSprintAwayDistance("fCombatChargingSprintAwayDistance", 300.0f);

// @f4 0x142b7f990
// src: PC_PDB_2019 0x1429f42d0: fCombatChargingSprintGoalRadiusMult. One definition, two functions: its dynamic initializer 0x1429f42d0 and its atexit
// destructor 0x142b7f990.
SettingT<GameSettingCollection> fCombatChargingSprintGoalRadiusMult("fCombatChargingSprintGoalRadiusMult", 2.0f);

// @f4 0x142b7f9d0
// src: PC_PDB_2019 0x1429f4340: fCombatChargingSprintSometimesRange. One definition, two functions: its dynamic initializer 0x1429f4340 and its atexit
// destructor 0x142b7f9d0.
SettingT<GameSettingCollection> fCombatChargingSprintSometimesRange("fCombatChargingSprintSometimesRange", 900.0f);

// @f4 0x142b7fa10
// src: PC_PDB_2019 0x1429f43b0: fCombatChargingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429f43b0 and its atexit
// destructor 0x142b7fa10.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMax("fCombatChargingStepDistanceMax", 384.0f);

// @f4 0x142b7fa50
// src: PC_PDB_2019 0x1429f4420: fCombatChargingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4420 and its atexit
// destructor 0x142b7fa50.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMin("fCombatChargingStepDistanceMin", 96.0f);

// @f4 0x142b7fa90
// src: PC_PDB_2019 0x1429f4490: fCombatChargingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4490 and its atexit
// destructor 0x142b7fa90.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMult("fCombatChargingStepDistanceMult", 0.33f);

// @f4 0x142b7fad0
// src: PC_PDB_2019 0x1429f4500: fCombatChargingTargetMovedRepathScale. One definition, two functions: its dynamic initializer 0x1429f4500 and its atexit
// destructor 0x142b7fad0.
SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale("fCombatChargingTargetMovedRepathScale", 1.0f);

// @f4 0x142b7fb10
// src: PC_PDB_2019 0x1429f4570: fCombatChargingWithdrawMinDistance. One definition, two functions: its dynamic initializer 0x1429f4570 and its atexit
// destructor 0x142b7fb10.
SettingT<GameSettingCollection> fCombatChargingWithdrawMinDistance("fCombatChargingWithdrawMinDistance", 128.0f);

// @f4 0x142b7fb50
// src: PC_PDB_2019 0x1429f45e0: fCombatChargingWithdrawTurnCostMult. One definition, two functions: its dynamic initializer 0x1429f45e0 and its atexit
// destructor 0x142b7fb50.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnCostMult("fCombatChargingWithdrawTurnCostMult", 4.0f);

// @f4 0x142b7fb90
// src: PC_PDB_2019 0x1429f4650: fCombatChargingWithdrawTurnTolerance. One definition, two functions: its dynamic initializer 0x1429f4650 and its atexit
// destructor 0x142b7fb90.
SettingT<GameSettingCollection> fCombatChargingWithdrawTurnTolerance("fCombatChargingWithdrawTurnTolerance", 30.0f);

// @f4 0x142b7fbd0
// src: PC_PDB_2019 0x1429f46c0: fCombatCheckRangedTargetInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f46c0 and its atexit
// destructor 0x142b7fbd0.
SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime("fCombatCheckRangedTargetInitialUpdateTime", 0.25f);

// @f4 0x142b7fc10
// src: PC_PDB_2019 0x1429f4730: fCombatCheckRangedTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x1429f4730 and its atexit
// destructor 0x142b7fc10.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLastSeenTime("fCombatCheckRangedTargetLastSeenTime", 3.0f);

// @f4 0x142b7fc50
// src: PC_PDB_2019 0x1429f47a0: fCombatCheckRangedTargetLostLOSDistance. One definition, two functions: its dynamic initializer 0x1429f47a0 and its atexit
// destructor 0x142b7fc50.
SettingT<GameSettingCollection> fCombatCheckRangedTargetLostLOSDistance("fCombatCheckRangedTargetLostLOSDistance", 512.0f);

// @f4 0x142b7fc90
// src: PC_PDB_2019 0x1429f4810: fCombatCheckRangedTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429f4810 and its atexit
// destructor 0x142b7fc90.
SettingT<GameSettingCollection> fCombatCheckRangedTargetUpdateTime("fCombatCheckRangedTargetUpdateTime", 0.25f);

// @f4 0x142b7fcd0
// src: PC_PDB_2019 0x1429f4880: fCombatCircleAngleMax. One definition, two functions: its dynamic initializer 0x1429f4880 and its atexit
// destructor 0x142b7fcd0.
SettingT<GameSettingCollection> fCombatCircleAngleMax("fCombatCircleAngleMax", 90.0f);

// @f4 0x142b7fd10
// src: PC_PDB_2019 0x1429f48f0: fCombatCircleAngleMin. One definition, two functions: its dynamic initializer 0x1429f48f0 and its atexit
// destructor 0x142b7fd10.
SettingT<GameSettingCollection> fCombatCircleAngleMin("fCombatCircleAngleMin", 30.0f);

// @f4 0x142b7fd50
// src: PC_PDB_2019 0x1429f4960: fCombatCircleAnglePlayerMult. One definition, two functions: its dynamic initializer 0x1429f4960 and its atexit
// destructor 0x142b7fd50.
SettingT<GameSettingCollection> fCombatCircleAnglePlayerMult("fCombatCircleAnglePlayerMult", 0.75f);

// @f4 0x142b7fd90
// src: PC_PDB_2019 0x1429f49d0: fCombatCircleChanceMax. One definition, two functions: its dynamic initializer 0x1429f49d0 and its atexit
// destructor 0x142b7fd90.
SettingT<GameSettingCollection> fCombatCircleChanceMax("fCombatCircleChanceMax", 0.75f);

// @f4 0x142b7fdd0
// src: PC_PDB_2019 0x1429f4a40: fCombatCircleChanceMin. One definition, two functions: its dynamic initializer 0x1429f4a40 and its atexit
// destructor 0x142b7fdd0.
SettingT<GameSettingCollection> fCombatCircleChanceMin("fCombatCircleChanceMin", 0.0f);

// @f4 0x142b7fe10
// src: PC_PDB_2019 0x1429f4ab0: fCombatCircleDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4ab0 and its atexit
// destructor 0x142b7fe10.
SettingT<GameSettingCollection> fCombatCircleDistanceMax("fCombatCircleDistanceMax", 1024.0f);

// @f4 0x142b7fe50
// src: PC_PDB_2019 0x1429f4b20: fCombatCircleDistantChanceMax. One definition, two functions: its dynamic initializer 0x1429f4b20 and its atexit
// destructor 0x142b7fe50.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMax("fCombatCircleDistantChanceMax", 0.75f);

// @f4 0x142b7fe90
// src: PC_PDB_2019 0x1429f4b90: fCombatCircleDistantChanceMin. One definition, two functions: its dynamic initializer 0x1429f4b90 and its atexit
// destructor 0x142b7fe90.
SettingT<GameSettingCollection> fCombatCircleDistantChanceMin("fCombatCircleDistantChanceMin", 0.25f);

// @f4 0x142b7fed0
// src: PC_PDB_2019 0x1429f4c00: fCombatCircleMinDistance. One definition, two functions: its dynamic initializer 0x1429f4c00 and its atexit
// destructor 0x142b7fed0.
SettingT<GameSettingCollection> fCombatCircleMinDistance("fCombatCircleMinDistance", 64.0f);

// @f4 0x142b7ff10
// src: PC_PDB_2019 0x1429f4c70: fCombatCircleMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429f4c70 and its atexit
// destructor 0x142b7ff10.
SettingT<GameSettingCollection> fCombatCircleMinDistanceMult("fCombatCircleMinDistanceMult", 0.5f);

// @f4 0x142b7ff50
// src: PC_PDB_2019 0x1429f4ce0: fCombatCircleMinDistanceWidthMult. One definition, two functions: its dynamic initializer 0x1429f4ce0 and its atexit
// destructor 0x142b7ff50.
SettingT<GameSettingCollection> fCombatCircleMinDistanceWidthMult("fCombatCircleMinDistanceWidthMult", 1.0f);

// @f4 0x142b7ff90
// src: PC_PDB_2019 0x1429f4d50: fCombatCircleMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429f4d50 and its atexit
// destructor 0x142b7ff90.
SettingT<GameSettingCollection> fCombatCircleMinMovementDistance("fCombatCircleMinMovementDistance", 64.0f);

// @f4 0x142b7ffd0
// src: PC_PDB_2019 0x1429f4dc0: fCombatCircleViewConeAngle. One definition, two functions: its dynamic initializer 0x1429f4dc0 and its atexit
// destructor 0x142b7ffd0.
SettingT<GameSettingCollection> fCombatCircleViewConeAngle("fCombatCircleViewConeAngle", 150.0f);

// @f4 0x142b80010
// src: PC_PDB_2019 0x1429f4e30: fCombatCloseRangeTrackTargetDistance. One definition, two functions: its dynamic initializer 0x1429f4e30 and its atexit
// destructor 0x142b80010.
SettingT<GameSettingCollection> fCombatCloseRangeTrackTargetDistance("fCombatCloseRangeTrackTargetDistance", 768.0f);

// @f4 0x142b80050
// src: PC_PDB_2019 0x1429f4ea0: fCombatClusterBoundingBoxOffset. One definition, two functions: its dynamic initializer 0x1429f4ea0 and its atexit
// destructor 0x142b80050.
SettingT<GameSettingCollection> fCombatClusterBoundingBoxOffset("fCombatClusterBoundingBoxOffset", 96.0f);

// @f4 0x142b80090
// src: PC_PDB_2019 0x1429f4f10: fCombatClusterChooseDirectionThreshold. One definition, two functions: its dynamic initializer 0x1429f4f10 and its atexit
// destructor 0x142b80090.
SettingT<GameSettingCollection> fCombatClusterChooseDirectionThreshold("fCombatClusterChooseDirectionThreshold", 0.5f);

// @f4 0x142b800d0
// src: PC_PDB_2019 0x1429f4f80: fCombatClusterDistanceMax. One definition, two functions: its dynamic initializer 0x1429f4f80 and its atexit
// destructor 0x142b800d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMax("fCombatClusterDistanceMax", 768.0f);

// @f4 0x142b80110
// src: PC_PDB_2019 0x1429f4ff0: fCombatClusterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4ff0 and its atexit
// destructor 0x142b80110.
SettingT<GameSettingCollection> fCombatClusterDistanceMin("fCombatClusterDistanceMin", 384.0f);

// @f4 0x142b80150
// src: PC_PDB_2019 0x1429f5060: fCombatClusterDistanceMultDefault. One definition, two functions: its dynamic initializer 0x1429f5060 and its atexit
// destructor 0x142b80150.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault("fCombatClusterDistanceMultDefault", 1.0f);

// @f4 0x142b80190
// src: PC_PDB_2019 0x1429f50d0: fCombatClusterDistanceMultDoubleCluster. One definition, two functions: its dynamic initializer 0x1429f50d0 and its atexit
// destructor 0x142b80190.
SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster("fCombatClusterDistanceMultDoubleCluster", 1.33f);

// @f4 0x142b801d0
// src: PC_PDB_2019 0x1429f5140: fCombatClusterDistanceMultSharedCluster. One definition, two functions: its dynamic initializer 0x1429f5140 and its atexit
// destructor 0x142b801d0.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster("fCombatClusterDistanceMultSharedCluster", 0.5f);

// @f4 0x142b80210
// src: PC_PDB_2019 0x1429f51b0: fCombatClusterDistanceMultSingleCluster. One definition, two functions: its dynamic initializer 0x1429f51b0 and its atexit
// destructor 0x142b80210.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster("fCombatClusterDistanceMultSingleCluster", 0.75f);

// @f4 0x142b80250
// src: PC_PDB_2019 0x1429f5220: fCombatClusterHeadingLookAtTargetWeight. One definition, two functions: its dynamic initializer 0x1429f5220 and its atexit
// destructor 0x142b80250.
SettingT<GameSettingCollection> fCombatClusterHeadingLookAtTargetWeight("fCombatClusterHeadingLookAtTargetWeight", 4.0f);

// @f4 0x142b80290
// src: PC_PDB_2019 0x1429f5290: fCombatClusterPreferredAreaOffset. One definition, two functions: its dynamic initializer 0x1429f5290 and its atexit
// destructor 0x142b80290.
SettingT<GameSettingCollection> fCombatClusterPreferredAreaOffset("fCombatClusterPreferredAreaOffset", 64.0f);

// @f4 0x142b802d0
// src: PC_PDB_2019 0x1429f5300: fCombatContinousDamageTime. One definition, two functions: its dynamic initializer 0x1429f5300 and its atexit
// destructor 0x142b802d0.
SettingT<GameSettingCollection> fCombatContinousDamageTime("fCombatContinousDamageTime", 1.0f);

// @f4 0x142b80310
// src: PC_PDB_2019 0x1429f5370: fCombatContinuousAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5370 and its atexit
// destructor 0x142b80310.
SettingT<GameSettingCollection> fCombatContinuousAttackInitialUpdateTime("fCombatContinuousAttackInitialUpdateTime", 2.0f);

// @f4 0x142b80350
// src: PC_PDB_2019 0x1429f53e0: fCombatContinuousAttackTime. One definition, two functions: its dynamic initializer 0x1429f53e0 and its atexit
// destructor 0x142b80350.
SettingT<GameSettingCollection> fCombatContinuousAttackTime("fCombatContinuousAttackTime", 1.5f);

// @f4 0x142b80390
// src: PC_PDB_2019 0x1429f5450: fCombatContinuousAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5450 and its atexit
// destructor 0x142b80390.
SettingT<GameSettingCollection> fCombatContinuousAttackUpdateTime("fCombatContinuousAttackUpdateTime", 1.0f);

// @f4 0x142b803d0
// src: PC_PDB_2019 0x1429f54c0: fCombatCoverActiveRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f54c0 and its atexit
// destructor 0x142b803d0.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMax("fCombatCoverActiveRangeMultMax", 1.0f);

// @f4 0x142b80410
// src: PC_PDB_2019 0x1429f5530: fCombatCoverActiveRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5530 and its atexit
// destructor 0x142b80410.
SettingT<GameSettingCollection> fCombatCoverActiveRangeMultMin("fCombatCoverActiveRangeMultMin", 0.75f);

// @f4 0x142b80450
// src: PC_PDB_2019 0x1429f55a0: fCombatCoverActiveRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f55a0 and its atexit
// destructor 0x142b80450.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMax("fCombatCoverActiveRangeOffsetMax", 2048.0f);

// @f4 0x142b80490
// src: PC_PDB_2019 0x1429f5610: fCombatCoverActiveRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f5610 and its atexit
// destructor 0x142b80490.
SettingT<GameSettingCollection> fCombatCoverActiveRangeOffsetMin("fCombatCoverActiveRangeOffsetMin", 0.0f);

// @f4 0x142b804d0
// src: PC_PDB_2019 0x1429f5680: fCombatCoverAdvanceChanceMax. One definition, two functions: its dynamic initializer 0x1429f5680 and its atexit
// destructor 0x142b804d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax("fCombatCoverAdvanceChanceMax", 0.75f);

// @f4 0x142b80510
// src: PC_PDB_2019 0x1429f56f0: fCombatCoverAdvanceChanceMid. One definition, two functions: its dynamic initializer 0x1429f56f0 and its atexit
// destructor 0x142b80510.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMid("fCombatCoverAdvanceChanceMid", 0.5f);

// @f4 0x142b80550
// src: PC_PDB_2019 0x1429f5760: fCombatCoverAdvanceChanceMin. One definition, two functions: its dynamic initializer 0x1429f5760 and its atexit
// destructor 0x142b80550.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMin("fCombatCoverAdvanceChanceMin", 0.1f);

// @f4 0x142b80590
// src: PC_PDB_2019 0x1429f57d0: fCombatCoverAdvanceInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f57d0 and its atexit
// destructor 0x142b80590.
SettingT<GameSettingCollection> fCombatCoverAdvanceInvalidAttackFailedBonus("fCombatCoverAdvanceInvalidAttackFailedBonus", 1.0f);

// @f4 0x142b805d0
// src: PC_PDB_2019 0x1429f5840: fCombatCoverAdvanceMinAdvanceDistanceMax. One definition, two functions: its dynamic initializer 0x1429f5840 and its atexit
// destructor 0x142b805d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMax("fCombatCoverAdvanceMinAdvanceDistanceMax", 256.0f);

// @f4 0x142b80610
// src: PC_PDB_2019 0x1429f58b0: fCombatCoverAdvanceMinAdvanceDistanceMin. One definition, two functions: its dynamic initializer 0x1429f58b0 and its atexit
// destructor 0x142b80610.
SettingT<GameSettingCollection> fCombatCoverAdvanceMinAdvanceDistanceMin("fCombatCoverAdvanceMinAdvanceDistanceMin", 128.0f);

// @f4 0x142b80650
// src: PC_PDB_2019 0x1429f5920: fCombatCoverAdvanceOptimalRangeChanceMax. One definition, two functions: its dynamic initializer 0x1429f5920 and its atexit
// destructor 0x142b80650.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMax("fCombatCoverAdvanceOptimalRangeChanceMax", 2.0f);

// @f4 0x142b80690
// src: PC_PDB_2019 0x1429f5990: fCombatCoverAdvanceOptimalRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429f5990 and its atexit
// destructor 0x142b80690.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin("fCombatCoverAdvanceOptimalRangeChanceMin", 1.0f);

// @f4 0x142b806d0
// src: PC_PDB_2019 0x1429f5a00: fCombatCoverAdvanceOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f5a00 and its atexit
// destructor 0x142b806d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult("fCombatCoverAdvanceOptimalRangeMult", 0.75f);

// @f4 0x142b80710
// src: PC_PDB_2019 0x1429f5a70: fCombatCoverAdvanceOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f5a70 and its atexit
// destructor 0x142b80710.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMax("fCombatCoverAdvanceOptimalRangeMultMax", 2.0f);

// @f4 0x142b80750
// src: PC_PDB_2019 0x1429f5ae0: fCombatCoverAdvanceOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f5ae0 and its atexit
// destructor 0x142b80750.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMultMin("fCombatCoverAdvanceOptimalRangeMultMin", 1.0f);

// @f4 0x142b80790
// src: PC_PDB_2019 0x1429f5b50: fCombatCoverAdvanceSearchCenterOffset. One definition, two functions: its dynamic initializer 0x1429f5b50 and its atexit
// destructor 0x142b80790.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchCenterOffset("fCombatCoverAdvanceSearchCenterOffset", 512.0f);

// @f4 0x142b807d0
// src: PC_PDB_2019 0x1429f5bc0: fCombatCoverAdvanceSearchDistanceOffset. One definition, two functions: its dynamic initializer 0x1429f5bc0 and its atexit
// destructor 0x142b807d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchDistanceOffset("fCombatCoverAdvanceSearchDistanceOffset", 1024.0f);

// @f4 0x142b80810
// src: PC_PDB_2019 0x1429f5c30: fCombatCoverAdvanceSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429f5c30 and its atexit
// destructor 0x142b80810.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset("fCombatCoverAdvanceSearchRadiusOffset", 256.0f);

// @f4 0x142b80850
// src: PC_PDB_2019 0x1429f5ca0: fCombatCoverAdvanceTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f5ca0 and its atexit
// destructor 0x142b80850.
SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle("fCombatCoverAdvanceTargetAimAngle", 30.0f);

// @f4 0x142b80890
// src: PC_PDB_2019 0x1429f5d10: fCombatCoverAdvanceThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f5d10 and its atexit
// destructor 0x142b80890.
SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus("fCombatCoverAdvanceThreatenedBonus", 0.33f);

// @f4 0x142b808d0
// src: PC_PDB_2019 0x1429f5d80: fCombatCoverAimHeadingAngle. One definition, two functions: its dynamic initializer 0x1429f5d80 and its atexit
// destructor 0x142b808d0.
SettingT<GameSettingCollection> fCombatCoverAimHeadingAngle("fCombatCoverAimHeadingAngle", 65.0f);

// @f4 0x142b80910
// src: PC_PDB_2019 0x1429f5df0: fCombatCoverAttackCheckAttackTime. One definition, two functions: its dynamic initializer 0x1429f5df0 and its atexit
// destructor 0x142b80910.
SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime("fCombatCoverAttackCheckAttackTime", 0.25f);

// @f4 0x142b80950
// src: PC_PDB_2019 0x1429f5e60: fCombatCoverAttackFailedMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f5e60 and its atexit
// destructor 0x142b80950.
SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime("fCombatCoverAttackFailedMaxWaitTime", 2.5f);

// @f4 0x142b80990
// src: PC_PDB_2019 0x1429f5ed0: fCombatCoverAttackLocationInvalidAngleOffset. One definition, two functions: its dynamic initializer 0x1429f5ed0 and its atexit
// destructor 0x142b80990.
SettingT<GameSettingCollection> fCombatCoverAttackLocationInvalidAngleOffset("fCombatCoverAttackLocationInvalidAngleOffset", 10.0f);

// @f4 0x142b809d0
// src: PC_PDB_2019 0x1429f5f40: fCombatCoverAttackLocationThreatenedAimAngle. One definition, two functions: its dynamic initializer 0x1429f5f40 and its atexit
// destructor 0x142b809d0.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedAimAngle("fCombatCoverAttackLocationThreatenedAimAngle", 2.0f);

// @f4 0x142b80a10
// src: PC_PDB_2019 0x1429f5fb0: fCombatCoverAttackLocationThreatenedLastAttackTime. One definition, two functions: its dynamic initializer 0x1429f5fb0 and its atexit
// destructor 0x142b80a10.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedLastAttackTime("fCombatCoverAttackLocationThreatenedLastAttackTime", 5.0f);

// @f4 0x142b80a50
// src: PC_PDB_2019 0x1429f6020: fCombatCoverAttackMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6020 and its atexit
// destructor 0x142b80a50.
SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime("fCombatCoverAttackMaxWaitTime", 4.0f);

// @f4 0x142b80a90
// src: PC_PDB_2019 0x1429f6090: fCombatCoverAttackOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f6090 and its atexit
// destructor 0x142b80a90.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetDistance("fCombatCoverAttackOffsetDistance", 16.0f);

// @f4 0x142b80ad0
// src: PC_PDB_2019 0x1429f6100: fCombatCoverAttackOffsetInnerAngle. One definition, two functions: its dynamic initializer 0x1429f6100 and its atexit
// destructor 0x142b80ad0.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetInnerAngle("fCombatCoverAttackOffsetInnerAngle", 30.0f);

// @f4 0x142b80b10
// src: PC_PDB_2019 0x1429f6170: fCombatCoverAttackOffsetOuterAngle. One definition, two functions: its dynamic initializer 0x1429f6170 and its atexit
// destructor 0x142b80b10.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetOuterAngle("fCombatCoverAttackOffsetOuterAngle", 45.0f);

// @f4 0x142b80b50
// src: PC_PDB_2019 0x1429f61e0: fCombatCoverAttackStopAttackedTime. One definition, two functions: its dynamic initializer 0x1429f61e0 and its atexit
// destructor 0x142b80b50.
SettingT<GameSettingCollection> fCombatCoverAttackStopAttackedTime("fCombatCoverAttackStopAttackedTime", 0.5f);

// @f4 0x142b80b90
// src: PC_PDB_2019 0x1429f6250: fCombatCoverAttackStopBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6250 and its atexit
// destructor 0x142b80b90.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax("fCombatCoverAttackStopBlindFireChanceMax", 0.75f);

// @f4 0x142b80bd0
// src: PC_PDB_2019 0x1429f62c0: fCombatCoverAttackStopBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f62c0 and its atexit
// destructor 0x142b80bd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin("fCombatCoverAttackStopBlindFireChanceMin", 0.25f);

// @f4 0x142b80c10
// src: PC_PDB_2019 0x1429f6330: fCombatCoverAttackStopBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6330 and its atexit
// destructor 0x142b80c10.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax("fCombatCoverAttackStopBlindFireTimeMax", 5.0f);

// @f4 0x142b80c50
// src: PC_PDB_2019 0x1429f63a0: fCombatCoverAttackStopBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f63a0 and its atexit
// destructor 0x142b80c50.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin("fCombatCoverAttackStopBlindFireTimeMin", 2.5f);

// @f4 0x142b80c90
// src: PC_PDB_2019 0x1429f6410: fCombatCoverAttackStopChanceMax. One definition, two functions: its dynamic initializer 0x1429f6410 and its atexit
// destructor 0x142b80c90.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax("fCombatCoverAttackStopChanceMax", 0.75f);

// @f4 0x142b80cd0
// src: PC_PDB_2019 0x1429f6480: fCombatCoverAttackStopChanceMin. One definition, two functions: its dynamic initializer 0x1429f6480 and its atexit
// destructor 0x142b80cd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin("fCombatCoverAttackStopChanceMin", 0.25f);

// @f4 0x142b80d10
// src: PC_PDB_2019 0x1429f64f0: fCombatCoverAttackStopHealthPercentageMax. One definition, two functions: its dynamic initializer 0x1429f64f0 and its atexit
// destructor 0x142b80d10.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax("fCombatCoverAttackStopHealthPercentageMax", 0.25f);

// @f4 0x142b80d50
// src: PC_PDB_2019 0x1429f6560: fCombatCoverAttackStopHealthPercentageMin. One definition, two functions: its dynamic initializer 0x1429f6560 and its atexit
// destructor 0x142b80d50.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin("fCombatCoverAttackStopHealthPercentageMin", 0.05f);

// @f4 0x142b80d90
// src: PC_PDB_2019 0x1429f65d0: fCombatCoverAttackStopTargetMinDistance. One definition, two functions: its dynamic initializer 0x1429f65d0 and its atexit
// destructor 0x142b80d90.
SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance("fCombatCoverAttackStopTargetMinDistance", 384.0f);

// @f4 0x142b80dd0
// src: PC_PDB_2019 0x1429f6640: fCombatCoverAttackStopWaitTimePercent. One definition, two functions: its dynamic initializer 0x1429f6640 and its atexit
// destructor 0x142b80dd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent("fCombatCoverAttackStopWaitTimePercent", 0.5f);

// @f4 0x142b80e10
// src: PC_PDB_2019 0x1429f66b0: fCombatCoverAttackTimeMax. One definition, two functions: its dynamic initializer 0x1429f66b0 and its atexit
// destructor 0x142b80e10.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMax("fCombatCoverAttackTimeMax", 8.0f);

// @f4 0x142b80e50
// src: PC_PDB_2019 0x1429f6720: fCombatCoverAttackTimeMid. One definition, two functions: its dynamic initializer 0x1429f6720 and its atexit
// destructor 0x142b80e50.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMid("fCombatCoverAttackTimeMid", 4.0f);

// @f4 0x142b80e90
// src: PC_PDB_2019 0x1429f6790: fCombatCoverAttackTimeMin. One definition, two functions: its dynamic initializer 0x1429f6790 and its atexit
// destructor 0x142b80e90.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMin("fCombatCoverAttackTimeMin", 2.0f);

// @f4 0x142b80ed0
// src: PC_PDB_2019 0x1429f6800: fCombatCoverAttackTimeVariance. One definition, two functions: its dynamic initializer 0x1429f6800 and its atexit
// destructor 0x142b80ed0.
SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance("fCombatCoverAttackTimeVariance", 0.33f);

// @f4 0x142b80f10
// src: PC_PDB_2019 0x1429f6870: fCombatCoverAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6870 and its atexit
// destructor 0x142b80f10.
SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime("fCombatCoverAttackUpdateTime", 0.25f);

// @f4 0x142b80f50
// src: PC_PDB_2019 0x1429f68e0: fCombatCoverAttackedFromCoverRecently. One definition, two functions: its dynamic initializer 0x1429f68e0 and its atexit
// destructor 0x142b80f50.
SettingT<GameSettingCollection> fCombatCoverAttackedFromCoverRecently("fCombatCoverAttackedFromCoverRecently", 0.5f);

// @f4 0x142b80f90
// src: PC_PDB_2019 0x1429f6950: fCombatCoverAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429f6950 and its atexit
// destructor 0x142b80f90.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius("fCombatCoverAvoidTargetRadius", 512.0f);

// @f4 0x142b80fd0
// src: PC_PDB_2019 0x1429f69c0: fCombatCoverAvoidTargetUnknownRadius. One definition, two functions: its dynamic initializer 0x1429f69c0 and its atexit
// destructor 0x142b80fd0.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius("fCombatCoverAvoidTargetUnknownRadius", 128.0f);

// @f4 0x142b81010
// src: PC_PDB_2019 0x1429f6a30: fCombatCoverBlindFireChanceBonusLastAttackedTime. One definition, two functions: its dynamic initializer 0x1429f6a30 and its atexit
// destructor 0x142b81010.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime("fCombatCoverBlindFireChanceBonusLastAttackedTime", 5.0f);

// @f4 0x142b81050
// src: PC_PDB_2019 0x1429f6aa0: fCombatCoverBlindFireChanceBonusMult. One definition, two functions: its dynamic initializer 0x1429f6aa0 and its atexit
// destructor 0x142b81050.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult("fCombatCoverBlindFireChanceBonus", 3.0f);

// @f4 0x142b81090
// src: PC_PDB_2019 0x1429f6b10: fCombatCoverBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6b10 and its atexit
// destructor 0x142b81090.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax("fCombatCoverBlindFireChanceMax", 0.33f);

// @f4 0x142b810d0
// src: PC_PDB_2019 0x1429f6b80: fCombatCoverBlindFireChanceMid. One definition, two functions: its dynamic initializer 0x1429f6b80 and its atexit
// destructor 0x142b810d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid("fCombatCoverBlindFireChanceMid", 0.2f);

// @f4 0x142b81110
// src: PC_PDB_2019 0x1429f6bf0: fCombatCoverBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f6bf0 and its atexit
// destructor 0x142b81110.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMin("fCombatCoverBlindFireChanceMin", 0.05f);

// @f4 0x142b81150
// src: PC_PDB_2019 0x1429f6c60: fCombatCoverBlindFireMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6c60 and its atexit
// destructor 0x142b81150.
SettingT<GameSettingCollection> fCombatCoverBlindFireMaxWaitTime("fCombatCoverBlindFireMaxWaitTime", 2.0f);

// @f4 0x142b81190
// src: PC_PDB_2019 0x1429f6cd0: fCombatCoverBlindFireMinRateOfFire. One definition, two functions: its dynamic initializer 0x1429f6cd0 and its atexit
// destructor 0x142b81190.
SettingT<GameSettingCollection> fCombatCoverBlindFireMinRateOfFire("fCombatCoverBlindFireMinRateOfFire", 1.0f);

// @f4 0x142b811d0
// src: PC_PDB_2019 0x1429f6d40: fCombatCoverBlindFireSuppressUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6d40 and its atexit
// destructor 0x142b811d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireSuppressUpdateTime("fCombatCoverBlindFireSuppressUpdateTime", 0.25f);

// @f4 0x142b81210
// src: PC_PDB_2019 0x1429f6db0: fCombatCoverBlindFireThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f6db0 and its atexit
// destructor 0x142b81210.
SettingT<GameSettingCollection> fCombatCoverBlindFireThreatenedBonus("fCombatCoverBlindFireThreatenedBonus", 0.5f);

// @f4 0x142b81250
// src: PC_PDB_2019 0x1429f6e20: fCombatCoverBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6e20 and its atexit
// destructor 0x142b81250.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax("fCombatCoverBlindFireTimeMax", 4.0f);

// @f4 0x142b81290
// src: PC_PDB_2019 0x1429f6e90: fCombatCoverBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f6e90 and its atexit
// destructor 0x142b81290.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMin("fCombatCoverBlindFireTimeMin", 2.0f);

// @f4 0x142b812d0
// src: PC_PDB_2019 0x1429f6f00: fCombatCoverChangeCoverChance. One definition, two functions: its dynamic initializer 0x1429f6f00 and its atexit
// destructor 0x142b812d0.
SettingT<GameSettingCollection> fCombatCoverChangeCoverChance("fCombatCoverChangeCoverChance", 0.01f);

// @f4 0x142b81310
// src: PC_PDB_2019 0x1429f6f70: fCombatCoverChangeCoverDistance. One definition, two functions: its dynamic initializer 0x1429f6f70 and its atexit
// destructor 0x142b81310.
SettingT<GameSettingCollection> fCombatCoverChangeCoverDistance("fCombatCoverChangeCoverDistance", 1024.0f);

// @f4 0x142b81350
// src: PC_PDB_2019 0x1429f6fe0: fCombatCoverChangeCoverInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f6fe0 and its atexit
// destructor 0x142b81350.
SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus("fCombatCoverChangeCoverInvalidAttackFailedBonus", 1.0f);

// @f4 0x142b81390
// src: PC_PDB_2019 0x1429f7050: fCombatCoverChangeDirectionAngle. One definition, two functions: its dynamic initializer 0x1429f7050 and its atexit
// destructor 0x142b81390.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle("fCombatCoverChangeDirectionAngle", 10.0f);

// @f4 0x142b813d0
// src: PC_PDB_2019 0x1429f70c0: fCombatCoverChangeDirectionWaitTime. One definition, two functions: its dynamic initializer 0x1429f70c0 and its atexit
// destructor 0x142b813d0.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionWaitTime("fCombatCoverChangeDirectionWaitTime", 1.0f);

// @f4 0x142b81410
// src: PC_PDB_2019 0x1429f7130: fCombatCoverChangePositionChance. One definition, two functions: its dynamic initializer 0x1429f7130 and its atexit
// destructor 0x142b81410.
SettingT<GameSettingCollection> fCombatCoverChangePositionChance("fCombatCoverChangePositionChance", 0.25f);

// @f4 0x142b81450
// src: PC_PDB_2019 0x1429f71a0: fCombatCoverChangePositionEnterDistance. One definition, two functions: its dynamic initializer 0x1429f71a0 and its atexit
// destructor 0x142b81450.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterDistance("fCombatCoverChangePositionEnterDistance", 16.0f);

// @f4 0x142b81490
// src: PC_PDB_2019 0x1429f7210: fCombatCoverChangePositionEnterTime. One definition, two functions: its dynamic initializer 0x1429f7210 and its atexit
// destructor 0x142b81490.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterTime("fCombatCoverChangePositionEnterTime", 0.33f);

// @f4 0x142b814d0
// src: PC_PDB_2019 0x1429f7280: fCombatCoverChangePositionInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f7280 and its atexit
// destructor 0x142b814d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus("fCombatCoverChangePositionInvalidAttackFailedBonus", 1.0f);

// @f4 0x142b81510
// src: PC_PDB_2019 0x1429f72f0: fCombatCoverChangePositionNarrowEnterDistance. One definition, two functions: its dynamic initializer 0x1429f72f0 and its atexit
// destructor 0x142b81510.
SettingT<GameSettingCollection> fCombatCoverChangePositionNarrowEnterDistance("fCombatCoverChangePositionNarrowEnterDistance", 64.0f);

// @f4 0x142b81550
// src: PC_PDB_2019 0x1429f7360: fCombatCoverChangePositionRadius. One definition, two functions: its dynamic initializer 0x1429f7360 and its atexit
// destructor 0x142b81550.
SettingT<GameSettingCollection> fCombatCoverChangePositionRadius("fCombatCoverChangePositionRadius", 512.0f);

// @f4 0x142b81590
// src: PC_PDB_2019 0x1429f73d0: fCombatCoverChangePositionSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429f73d0 and its atexit
// destructor 0x142b81590.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMin("fCombatCoverChangePositionSearchDistanceMin", 128.0f);

// @f4 0x142b815d0
// src: PC_PDB_2019 0x1429f7440: fCombatCoverChangePositionSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429f7440 and its atexit
// destructor 0x142b815d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMult("fCombatCoverChangePositionSearchDistanceMult", 1.5f);

// @f4 0x142b81610
// src: PC_PDB_2019 0x1429f74b0: fCombatCoverChangePositionThreatDirectionBonus. One definition, two functions: its dynamic initializer 0x1429f74b0 and its atexit
// destructor 0x142b81610.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus("fCombatCoverChangePositionThreatDirectionBonus", 1.0f);

// @f4 0x142b81650
// src: PC_PDB_2019 0x1429f7520: fCombatCoverChangePositionThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f7520 and its atexit
// destructor 0x142b81650.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus("fCombatCoverChangePositionThreatenedBonus", 0.5f);

// @f4 0x142b81690
// src: PC_PDB_2019 0x1429f7590: fCombatCoverChangePositionTurnSpeed. One definition, two functions: its dynamic initializer 0x1429f7590 and its atexit
// destructor 0x142b81690.
SettingT<GameSettingCollection> fCombatCoverChangePositionTurnSpeed("fCombatCoverChangePositionTurnSpeed", 180.0f);

// @f4 0x142b816d0
// src: PC_PDB_2019 0x1429f7600: fCombatCoverChangePositionWaitTime. One definition, two functions: its dynamic initializer 0x1429f7600 and its atexit
// destructor 0x142b816d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionWaitTime("fCombatCoverChangePositionWaitTime", 0.25f);

// @f4 0x142b81710
// src: PC_PDB_2019 0x1429f7670: fCombatCoverChangeStanceChance. One definition, two functions: its dynamic initializer 0x1429f7670 and its atexit
// destructor 0x142b81710.
SettingT<GameSettingCollection> fCombatCoverChangeStanceChance("fCombatCoverChangeStanceChance", 0.33f);

// @f4 0x142b81750
// src: PC_PDB_2019 0x1429f76e0: fCombatCoverChangeStanceThreatenedInvalidBonus. One definition, two functions: its dynamic initializer 0x1429f76e0 and its atexit
// destructor 0x142b81750.
SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus("fCombatCoverChangeStanceThreatenedInvalidBonus", 0.5f);

// @f4 0x142b81790
// src: PC_PDB_2019 0x1429f7750: fCombatCoverCheckCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7750 and its atexit
// destructor 0x142b81790.
SettingT<GameSettingCollection> fCombatCoverCheckCoverAngleOffset("fCombatCoverCheckCoverAngleOffset", -10.0f);

// @f4 0x142b817d0
// src: PC_PDB_2019 0x1429f77c0: fCombatCoverCheckCoverEdgeVertexThreshold. One definition, two functions: its dynamic initializer 0x1429f77c0 and its atexit
// destructor 0x142b817d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold("fCombatCoverCheckCoverEdgeVertexThreshold", 4.0f);

// @f4 0x142b81810
// src: PC_PDB_2019 0x1429f7830: fCombatCoverCheckCoverHeightMin. One definition, two functions: its dynamic initializer 0x1429f7830 and its atexit
// destructor 0x142b81810.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin("fCombatCoverCheckCoverHeightMin", 64.0f);

// @f4 0x142b81850
// src: PC_PDB_2019 0x1429f78a0: fCombatCoverCheckCoverHeightOffset. One definition, two functions: its dynamic initializer 0x1429f78a0 and its atexit
// destructor 0x142b81850.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset("fCombatCoverCheckCoverHeightOffset", 32.0f);

// @f4 0x142b81890
// src: PC_PDB_2019 0x1429f7910: fCombatCoverCheckCoverLocationInitialTime. One definition, two functions: its dynamic initializer 0x1429f7910 and its atexit
// destructor 0x142b81890.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime("fCombatCoverCheckCoverLocationInitialTime", 0.5f);

// @f4 0x142b818d0
// src: PC_PDB_2019 0x1429f7980: fCombatCoverCheckCoverLocationUpdateTime. One definition, two functions: its dynamic initializer 0x1429f7980 and its atexit
// destructor 0x142b818d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime("fCombatCoverCheckCoverLocationUpdateTime", 0.25f);

// @f4 0x142b81910
// src: PC_PDB_2019 0x1429f79f0: fCombatCoverCheckCoverMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f79f0 and its atexit
// destructor 0x142b81910.
SettingT<GameSettingCollection> fCombatCoverCheckCoverMaxRangeBuffer("fCombatCoverCheckCoverMaxRangeBuffer", 384.0f);

// @f4 0x142b81950
// src: PC_PDB_2019 0x1429f7a60: fCombatCoverCheckCoverPartialNarrowCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7a60 and its atexit
// destructor 0x142b81950.
SettingT<GameSettingCollection> fCombatCoverCheckCoverPartialNarrowCoverAngleOffset("fCombatCoverCheckCoverPartialNarrowCoverAngleOffset", -5.0f);

// @f4 0x142b81990
// src: PC_PDB_2019 0x1429f7ad0: fCombatCoverCheckExtendEdgeDistance. One definition, two functions: its dynamic initializer 0x1429f7ad0 and its atexit
// destructor 0x142b81990.
SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance("fCombatCoverCheckExtendEdgeDistance", 64.0f);

// @f4 0x142b819d0
// src: PC_PDB_2019 0x1429f7b40: fCombatCoverCheckGroundHeightOffset. One definition, two functions: its dynamic initializer 0x1429f7b40 and its atexit
// destructor 0x142b819d0.
SettingT<GameSettingCollection> fCombatCoverCheckGroundHeightOffset("fCombatCoverCheckGroundHeightOffset", 32.0f);

// @f4 0x142b81a10
// src: PC_PDB_2019 0x1429f7bb0: fCombatCoverCheckTargetAngle. One definition, two functions: its dynamic initializer 0x1429f7bb0 and its atexit
// destructor 0x142b81a10.
SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle("fCombatCoverCheckTargetAngle", 60.0f);

// @f4 0x142b81a50
// src: PC_PDB_2019 0x1429f7c20: fCombatCoverCheckTargetDistance. One definition, two functions: its dynamic initializer 0x1429f7c20 and its atexit
// destructor 0x142b81a50.
SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance("fCombatCoverCheckTargetDistance", 384.0f);

// @f4 0x142b81a90
// src: PC_PDB_2019 0x1429f7c90: fCombatCoverCrouchEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7c90 and its atexit
// destructor 0x142b81a90.
SettingT<GameSettingCollection> fCombatCoverCrouchEdgeOffsetDistance("fCombatCoverCrouchEdgeOffsetDistance", 24.0f);

// @f4 0x142b81ad0
// src: PC_PDB_2019 0x1429f7d00: fCombatCoverEdgeAimHeadingInnerAngleMax. One definition, two functions: its dynamic initializer 0x1429f7d00 and its atexit
// destructor 0x142b81ad0.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMax("fCombatCoverEdgeAimHeadingInnerAngleMax", 30.0f);

// @f4 0x142b81b10
// src: PC_PDB_2019 0x1429f7d70: fCombatCoverEdgeAimHeadingInnerAngleMid. One definition, two functions: its dynamic initializer 0x1429f7d70 and its atexit
// destructor 0x142b81b10.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMid("fCombatCoverEdgeAimHeadingInnerAngleMid", 10.0f);

// @f4 0x142b81b50
// src: PC_PDB_2019 0x1429f7de0: fCombatCoverEdgeAimHeadingInnerAngleMin. One definition, two functions: its dynamic initializer 0x1429f7de0 and its atexit
// destructor 0x142b81b50.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMin("fCombatCoverEdgeAimHeadingInnerAngleMin", -30.0f);

// @f4 0x142b81b90
// src: PC_PDB_2019 0x1429f7e50: fCombatCoverEdgeAimHeadingOuterAngle. One definition, two functions: its dynamic initializer 0x1429f7e50 and its atexit
// destructor 0x142b81b90.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingOuterAngle("fCombatCoverEdgeAimHeadingOuterAngle", 60.0f);

// @f4 0x142b81bd0
// src: PC_PDB_2019 0x1429f7ec0: fCombatCoverEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7ec0 and its atexit
// destructor 0x142b81bd0.
SettingT<GameSettingCollection> fCombatCoverEdgeOffsetDistance("fCombatCoverEdgeOffsetDistance", 12.0f);

// @f4 0x142b81c10
// src: PC_PDB_2019 0x1429f7f30: fCombatCoverEnterDistance. One definition, two functions: its dynamic initializer 0x1429f7f30 and its atexit
// destructor 0x142b81c10.
SettingT<GameSettingCollection> fCombatCoverEnterDistance("fCombatCoverEnterDistance", 96.0f);

// @f4 0x142b81c50
// src: PC_PDB_2019 0x1429f7fa0: fCombatCoverEnterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f7fa0 and its atexit
// destructor 0x142b81c50.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceMin("fCombatCoverEnterDistanceMin", 32.0f);

// @f4 0x142b81c90
// src: PC_PDB_2019 0x1429f8010: fCombatCoverEnterDistanceSpeedMultMax. One definition, two functions: its dynamic initializer 0x1429f8010 and its atexit
// destructor 0x142b81c90.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMax("fCombatCoverEnterDistanceSpeedMultMax", 1.0f);

// @f4 0x142b81cd0
// src: PC_PDB_2019 0x1429f8080: fCombatCoverEnterDistanceSpeedMultMin. One definition, two functions: its dynamic initializer 0x1429f8080 and its atexit
// destructor 0x142b81cd0.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMin("fCombatCoverEnterDistanceSpeedMultMin", 0.33f);

// @f4 0x142b81d10
// src: PC_PDB_2019 0x1429f80f0: fCombatCoverEnterSprintDistanceMax. One definition, two functions: its dynamic initializer 0x1429f80f0 and its atexit
// destructor 0x142b81d10.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMax("fCombatCoverEnterSprintDistanceMax", 768.0f);

// @f4 0x142b81d50
// src: PC_PDB_2019 0x1429f8160: fCombatCoverEnterSprintDistanceMin. One definition, two functions: its dynamic initializer 0x1429f8160 and its atexit
// destructor 0x142b81d50.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMin("fCombatCoverEnterSprintDistanceMin", 384.0f);

// @f4 0x142b81d90
// src: PC_PDB_2019 0x1429f81d0: fCombatCoverEnterTweenTime. One definition, two functions: its dynamic initializer 0x1429f81d0 and its atexit
// destructor 0x142b81d90.
SettingT<GameSettingCollection> fCombatCoverEnterTweenTime("fCombatCoverEnterTweenTime", 0.1f);

// @f4 0x142b81dd0
// src: PC_PDB_2019 0x1429f8240: fCombatCoverEnteredCoverRecentlyTime. One definition, two functions: its dynamic initializer 0x1429f8240 and its atexit
// destructor 0x142b81dd0.
SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime("fCombatCoverEnteredCoverRecentlyTime", 1.0f);

// @f4 0x142b81e10
// src: PC_PDB_2019 0x1429f82b0: fCombatCoverFindCoverWalkAngle. One definition, two functions: its dynamic initializer 0x1429f82b0 and its atexit
// destructor 0x142b81e10.
SettingT<GameSettingCollection> fCombatCoverFindCoverWalkAngle("fCombatCoverFindCoverWalkAngle", 135.0f);

// @f4 0x142b81e50
// src: PC_PDB_2019 0x1429f8320: fCombatCoverFlankChanceMax. One definition, two functions: its dynamic initializer 0x1429f8320 and its atexit
// destructor 0x142b81e50.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMax("fCombatCoverFlankChanceMax", 0.33f);

// @f4 0x142b81e90
// src: PC_PDB_2019 0x1429f8390: fCombatCoverFlankChanceMid. One definition, two functions: its dynamic initializer 0x1429f8390 and its atexit
// destructor 0x142b81e90.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMid("fCombatCoverFlankChanceMid", 0.2f);

// @f4 0x142b81ed0
// src: PC_PDB_2019 0x1429f8400: fCombatCoverFlankChanceMin. One definition, two functions: its dynamic initializer 0x1429f8400 and its atexit
// destructor 0x142b81ed0.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMin("fCombatCoverFlankChanceMin", 0.05f);

// @f4 0x142b81f10
// src: PC_PDB_2019 0x1429f8470: fCombatCoverFlankInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f8470 and its atexit
// destructor 0x142b81f10.
SettingT<GameSettingCollection> fCombatCoverFlankInvalidAttackFailedBonus("fCombatCoverFlankInvalidAttackFailedBonus", 1.0f);

// @f4 0x142b81f50
// src: PC_PDB_2019 0x1429f84e0: fCombatCoverFlankRestrictionTime. One definition, two functions: its dynamic initializer 0x1429f84e0 and its atexit
// destructor 0x142b81f50.
SettingT<GameSettingCollection> fCombatCoverFlankRestrictionTime("fCombatCoverFlankRestrictionTime", 15.0f);

// @f4 0x142b81f90
// src: PC_PDB_2019 0x1429f8550: fCombatCoverFlankSearchDistance. One definition, two functions: its dynamic initializer 0x1429f8550 and its atexit
// destructor 0x142b81f90.
SettingT<GameSettingCollection> fCombatCoverFlankSearchDistance("fCombatCoverFlankSearchDistance", 8192.0f);

// @f4 0x142b81fd0
// src: PC_PDB_2019 0x1429f85c0: fCombatCoverFlankSearchRadius. One definition, two functions: its dynamic initializer 0x1429f85c0 and its atexit
// destructor 0x142b81fd0.
SettingT<GameSettingCollection> fCombatCoverFlankSearchRadius("fCombatCoverFlankSearchRadius", 6144.0f);

// @f4 0x142b82010
// src: PC_PDB_2019 0x1429f8630: fCombatCoverFlankTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f8630 and its atexit
// destructor 0x142b82010.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimAngle("fCombatCoverFlankTargetAimAngle", 30.0f);

// @f4 0x142b82050
// src: PC_PDB_2019 0x1429f86a0: fCombatCoverFlankTargetAimCone. One definition, two functions: its dynamic initializer 0x1429f86a0 and its atexit
// destructor 0x142b82050.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimCone("fCombatCoverFlankTargetAimCone", 30.0f);

// @f4 0x142b82090
// src: PC_PDB_2019 0x1429f8710: fCombatCoverFlankTargetAimConeOffset. One definition, two functions: its dynamic initializer 0x1429f8710 and its atexit
// destructor 0x142b82090.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimConeOffset("fCombatCoverFlankTargetAimConeOffset", 10.0f);

// @f4 0x142b820d0
// src: PC_PDB_2019 0x1429f8780: fCombatCoverFlankTargetAimDelta. One definition, two functions: its dynamic initializer 0x1429f8780 and its atexit
// destructor 0x142b820d0.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimDelta("fCombatCoverFlankTargetAimDelta", 3.0f);

// @f4 0x142b82110
// src: PC_PDB_2019 0x1429f87f0: fCombatCoverFlankThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f87f0 and its atexit
// destructor 0x142b82110.
SettingT<GameSettingCollection> fCombatCoverFlankThreatenedBonus("fCombatCoverFlankThreatenedBonus", 0.33f);

// @f4 0x142b82150
// src: PC_PDB_2019 0x1429f8860: fCombatCoverGoalHeuristicCoverRankMult. One definition, two functions: its dynamic initializer 0x1429f8860 and its atexit
// destructor 0x142b82150.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicCoverRankMult("fCombatCoverGoalHeuristicCoverRankMult", 32.0f);

// @f4 0x142b82190
// src: PC_PDB_2019 0x1429f88d0: fCombatCoverGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429f88d0 and its atexit
// destructor 0x142b82190.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult("fCombatCoverGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x142b821d0
// src: PC_PDB_2019 0x1429f8940: fCombatCoverGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429f8940 and its atexit
// destructor 0x142b821d0.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty("fCombatCoverGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x142b82210
// src: PC_PDB_2019 0x1429f89b0: fCombatCoverLastVisibleLocationDistance. One definition, two functions: its dynamic initializer 0x1429f89b0 and its atexit
// destructor 0x142b82210.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationDistance("fCombatCoverLastVisibleLocationDistance", 128.0f);

// @f4 0x142b82250
// src: PC_PDB_2019 0x1429f8a20: fCombatCoverLastVisibleLocationTime. One definition, two functions: its dynamic initializer 0x1429f8a20 and its atexit
// destructor 0x142b82250.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationTime("fCombatCoverLastVisibleLocationTime", 7.5f);

// @f4 0x142b82290
// src: PC_PDB_2019 0x1429f8a90: fCombatCoverLedgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f8a90 and its atexit
// destructor 0x142b82290.
SettingT<GameSettingCollection> fCombatCoverLedgeOffsetDistance("fCombatCoverLedgeOffsetDistance", 128.0f);

// @f4 0x142b822d0
// src: PC_PDB_2019 0x1429f8b00: fCombatCoverLedgePartialCheckHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b00 and its atexit
// destructor 0x142b822d0.
SettingT<GameSettingCollection> fCombatCoverLedgePartialCheckHeightMult("fCombatCoverLedgePartialCheckHeightMult", 0.8f);

// @f4 0x142b82310
// src: PC_PDB_2019 0x1429f8b70: fCombatCoverLedgePartialHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b70 and its atexit
// destructor 0x142b82310.
SettingT<GameSettingCollection> fCombatCoverLedgePartialHeightMult("fCombatCoverLedgePartialHeightMult", 0.5f);

// @f4 0x142b82350
// src: PC_PDB_2019 0x1429f8be0: fCombatCoverLocationUpdateActorRadiusMult. One definition, two functions: its dynamic initializer 0x1429f8be0 and its atexit
// destructor 0x142b82350.
SettingT<GameSettingCollection> fCombatCoverLocationUpdateActorRadiusMult("fCombatCoverLocationUpdateActorRadiusMult", 4.0f);

// @f4 0x142b82390
// src: PC_PDB_2019 0x1429f8c50: fCombatCoverLowNarrowCoverHeightMult. One definition, two functions: its dynamic initializer 0x1429f8c50 and its atexit
// destructor 0x142b82390.
SettingT<GameSettingCollection> fCombatCoverLowNarrowCoverHeightMult("fCombatCoverLowNarrowCoverHeightMult", 0.875f);

// @f4 0x142b823d0
// src: PC_PDB_2019 0x1429f8cc0: fCombatCoverMantleCollisionQueryDistance. One definition, two functions: its dynamic initializer 0x1429f8cc0 and its atexit
// destructor 0x142b823d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance("fCombatMantleCollisionQueryDistance", 64.0f);

// @f4 0x142b82410
// src: PC_PDB_2019 0x1429f8d30: fCombatCoverMantleCollisionQueryForwardOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8d30 and its atexit
// destructor 0x142b82410.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCover("fCombatMantleCollisionQueryForwardOffsetCover", 36.0f);

// @f4 0x142b82450
// src: PC_PDB_2019 0x1429f8da0: fCombatCoverMantleCollisionQueryForwardOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8da0 and its atexit
// destructor 0x142b82450.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCrouch("fCombatMantleCollisionQueryForwardOffsetCrouch", 53.0f);

// @f4 0x142b82490
// src: PC_PDB_2019 0x1429f8e10: fCombatCoverMantleCollisionQueryHeight. One definition, two functions: its dynamic initializer 0x1429f8e10 and its atexit
// destructor 0x142b82490.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight("fCombatMantleCollisionQueryHeight", 96.0f);

// @f4 0x142b824d0
// src: PC_PDB_2019 0x1429f8e80: fCombatCoverMantleCollisionQueryHeightThreshold. One definition, two functions: its dynamic initializer 0x1429f8e80 and its atexit
// destructor 0x142b824d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeightThreshold("fCombatMantleCollisionQueryHeightThreshold", 2.0f);

// @f4 0x142b82510
// src: PC_PDB_2019 0x1429f8ef0: fCombatCoverMantleCollisionQueryHorizontalOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8ef0 and its atexit
// destructor 0x142b82510.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCover("fCombatMantleCollisionQueryHorizontalOffsetCover", 15.0f);

// @f4 0x142b82550
// src: PC_PDB_2019 0x1429f8f60: fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8f60 and its atexit
// destructor 0x142b82550.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch("fCombatMantleCollisionQueryHorizontalOffsetCrouch", -6.0f);

// @f4 0x142b82590
// src: PC_PDB_2019 0x1429f8fd0: fCombatCoverMantleCollisionQueryResultOffset. One definition, two functions: its dynamic initializer 0x1429f8fd0 and its atexit
// destructor 0x142b82590.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset("fCombatMantleCollisionQueryResultOffset", 5.0f);

// @f4 0x142b825d0
// src: PC_PDB_2019 0x1429f9040: fCombatCoverMantleCollisionQueryTestOffset. One definition, two functions: its dynamic initializer 0x1429f9040 and its atexit
// destructor 0x142b825d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryTestOffset("fCombatMantleCollisionQueryTestOffset", 4.0f);

// @f4 0x142b82610
// src: PC_PDB_2019 0x1429f90b0: fCombatCoverMantleHeightDeltaAbove. One definition, two functions: its dynamic initializer 0x1429f90b0 and its atexit
// destructor 0x142b82610.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaAbove("fCombatCoverMantleHeightDeltaAbove", 64.0f);

// @f4 0x142b82650
// src: PC_PDB_2019 0x1429f9120: fCombatCoverMantleHeightDeltaBelow. One definition, two functions: its dynamic initializer 0x1429f9120 and its atexit
// destructor 0x142b82650.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaBelow("fCombatCoverMantleHeightDeltaBelow", 32.0f);

// @f4 0x142b82690
// src: PC_PDB_2019 0x1429f9190: fCombatCoverMidPointMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f9190 and its atexit
// destructor 0x142b82690.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer("fCombatCoverMidPointMaxRangeBuffer", 256.0f);

// @f4 0x142b826d0
// src: PC_PDB_2019 0x1429f9200: fCombatCoverMidPointMaxThreatAngle. One definition, two functions: its dynamic initializer 0x1429f9200 and its atexit
// destructor 0x142b826d0.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxThreatAngle("fCombatCoverMidPointMaxThreatAngle", 75.0f);

// @f4 0x142b82710
// src: PC_PDB_2019 0x1429f9270: fCombatCoverMinHeightMult. One definition, two functions: its dynamic initializer 0x1429f9270 and its atexit
// destructor 0x142b82710.
SettingT<GameSettingCollection> fCombatCoverMinHeightMult("fCombatCoverMinHeightMult", 0.5f);

// @f4 0x142b82750
// src: PC_PDB_2019 0x1429f92e0: fCombatCoverMinimumActiveRange. One definition, two functions: its dynamic initializer 0x1429f92e0 and its atexit
// destructor 0x142b82750.
SettingT<GameSettingCollection> fCombatCoverMinimumActiveRange("fCombatCoverMinimumActiveRange", 192.0f);

// @f4 0x142b82790
// src: PC_PDB_2019 0x1429f9350: fCombatCoverMinimumRange. One definition, two functions: its dynamic initializer 0x1429f9350 and its atexit
// destructor 0x142b82790.
SettingT<GameSettingCollection> fCombatCoverMinimumRange("fCombatCoverMinimumRange", 512.0f);

// @f4 0x142b827d0
// src: PC_PDB_2019 0x1429f93c0: fCombatCoverMinimumRangeSize. One definition, two functions: its dynamic initializer 0x1429f93c0 and its atexit
// destructor 0x142b827d0.
SettingT<GameSettingCollection> fCombatCoverMinimumRangeSize("fCombatCoverMinimumRangeSize", 128.0f);

// @f4 0x142b82810
// src: PC_PDB_2019 0x1429f9430: fCombatCoverObstacleMovedTime. One definition, two functions: its dynamic initializer 0x1429f9430 and its atexit
// destructor 0x142b82810.
SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime("fCombatCoverObstacleMovedTime", 1.0f);

// @f4 0x142b82850
// src: PC_PDB_2019 0x1429f94a0: fCombatCoverPairedRushChanceMax. One definition, two functions: its dynamic initializer 0x1429f94a0 and its atexit
// destructor 0x142b82850.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax("fCombatCoverPairedRushChanceMax", 1.0f);

// @f4 0x142b82890
// src: PC_PDB_2019 0x1429f9510: fCombatCoverPairedRushChanceMid. One definition, two functions: its dynamic initializer 0x1429f9510 and its atexit
// destructor 0x142b82890.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid("fCombatCoverPairedRushChanceMid", 0.75f);

// @f4 0x142b828d0
// src: PC_PDB_2019 0x1429f9580: fCombatCoverPairedRushChanceMin. One definition, two functions: its dynamic initializer 0x1429f9580 and its atexit
// destructor 0x142b828d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin("fCombatCoverPairedRushChanceMin", 0.25f);

// @f4 0x142b82910
// src: PC_PDB_2019 0x1429f95f0: fCombatCoverPairedRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f95f0 and its atexit
// destructor 0x142b82910.
SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime("fCombatCoverPairedRushCoverSearchDelayTime", 10.0f);

// @f4 0x142b82950
// src: PC_PDB_2019 0x1429f9660: fCombatCoverPairedRushDestinationRadius. One definition, two functions: its dynamic initializer 0x1429f9660 and its atexit
// destructor 0x142b82950.
SettingT<GameSettingCollection> fCombatCoverPairedRushDestinationRadius("fCombatCoverPairedRushDestinationRadius", 128.0f);

// @f4 0x142b82990
// src: PC_PDB_2019 0x1429f96d0: fCombatCoverPairedRushFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429f96d0 and its atexit
// destructor 0x142b82990.
SettingT<GameSettingCollection> fCombatCoverPairedRushFindPartnerDistance("fCombatCoverPairedRushFindPartnerDistance", 768.0f);

// @f4 0x142b829d0
// src: PC_PDB_2019 0x1429f9740: fCombatCoverPairedRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9740 and its atexit
// destructor 0x142b829d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime("fCombatCoverPairedRushInitialUpdateTime", 2.0f);

// @f4 0x142b82a10
// src: PC_PDB_2019 0x1429f97b0: fCombatCoverPairedRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f97b0 and its atexit
// destructor 0x142b82a10.
SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime("fCombatCoverPairedRushUpdateTime", 1.0f);

// @f4 0x142b82a50
// src: PC_PDB_2019 0x1429f9820: fCombatCoverPairedRushVisibilityMax. One definition, two functions: its dynamic initializer 0x1429f9820 and its atexit
// destructor 0x142b82a50.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax("fCombatCoverPairedRushVisibilityMax", 0.5f);

// @f4 0x142b82a90
// src: PC_PDB_2019 0x1429f9890: fCombatCoverPairedRushVisibilityMin. One definition, two functions: its dynamic initializer 0x1429f9890 and its atexit
// destructor 0x142b82a90.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin("fCombatCoverPairedRushVisibilityMin", 0.1f);

// @f4 0x142b82ad0
// src: PC_PDB_2019 0x1429f9900: fCombatCoverPairedRushVisibilityMultMax. One definition, two functions: its dynamic initializer 0x1429f9900 and its atexit
// destructor 0x142b82ad0.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax("fCombatCoverPairedRushVisibilityMultMax", 1.0f);

// @f4 0x142b82b10
// src: PC_PDB_2019 0x1429f9970: fCombatCoverPairedRushVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429f9970 and its atexit
// destructor 0x142b82b10.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin("fCombatCoverPairedRushVisibilityMultMin", 0.0f);

// @f4 0x142b82b50
// src: PC_PDB_2019 0x1429f99e0: fCombatCoverRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f99e0 and its atexit
// destructor 0x142b82b50.
SettingT<GameSettingCollection> fCombatCoverRangeMultMax("fCombatCoverRangeMultMax", 1.25f);

// @f4 0x142b82b90
// src: PC_PDB_2019 0x1429f9a50: fCombatCoverRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f9a50 and its atexit
// destructor 0x142b82b90.
SettingT<GameSettingCollection> fCombatCoverRangeMultMin("fCombatCoverRangeMultMin", 1.0f);

// @f4 0x142b82bd0
// src: PC_PDB_2019 0x1429f9ac0: fCombatCoverRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f9ac0 and its atexit
// destructor 0x142b82bd0.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax("fCombatCoverRangeOffsetMax", 512.0f);

// @f4 0x142b82c10
// src: PC_PDB_2019 0x1429f9b30: fCombatCoverRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f9b30 and its atexit
// destructor 0x142b82c10.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin("fCombatCoverRangeOffsetMin", 0.0f);

// @f4 0x142b82c50
// src: PC_PDB_2019 0x1429f9ba0: fCombatCoverRangeOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429f9ba0 and its atexit
// destructor 0x142b82c50.
SettingT<GameSettingCollection> fCombatCoverRangeOptimalRangeOffset("fCombatCoverRangeOptimalRangeOffset", 256.0f);

// @f4 0x142b82c90
// src: PC_PDB_2019 0x1429f9c10: fCombatCoverRangeTargetDistanceMax. One definition, two functions: its dynamic initializer 0x1429f9c10 and its atexit
// destructor 0x142b82c90.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMax("fCombatCoverRangeTargetDistanceMax", 2048.0f);

// @f4 0x142b82cd0
// src: PC_PDB_2019 0x1429f9c80: fCombatCoverRangeTargetDistanceMin. One definition, two functions: its dynamic initializer 0x1429f9c80 and its atexit
// destructor 0x142b82cd0.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMin("fCombatCoverRangeTargetDistanceMin", 1024.0f);

// @f4 0x142b82d10
// src: PC_PDB_2019 0x1429f9cf0: fCombatCoverReservationRadius. One definition, two functions: its dynamic initializer 0x1429f9cf0 and its atexit
// destructor 0x142b82d10.
SettingT<GameSettingCollection> fCombatCoverReservationRadius("fCombatCoverReservationRadius", 24.0f);

// @f4 0x142b82d50
// src: PC_PDB_2019 0x1429f9d60: fCombatCoverRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f9d60 and its atexit
// destructor 0x142b82d50.
SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime("fCombatCoverRushCoverSearchDelayTime", 10.0f);

// @f4 0x142b82d90
// src: PC_PDB_2019 0x1429f9dd0: fCombatCoverRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9dd0 and its atexit
// destructor 0x142b82d90.
SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime("fCombatCoverRushInitialUpdateTime", 1.0f);

// @f4 0x142b82dd0
// src: PC_PDB_2019 0x1429f9e40: fCombatCoverRushMinAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429f9e40 and its atexit
// destructor 0x142b82dd0.
SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance("fCombatCoverRushMinAdvanceDistance", 256.0f);

// @f4 0x142b82e10
// src: PC_PDB_2019 0x1429f9eb0: fCombatCoverRushOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f9eb0 and its atexit
// destructor 0x142b82e10.
SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult("fCombatCoverRushOptimalRangeMult", 1.25f);

// @f4 0x142b82e50
// src: PC_PDB_2019 0x1429f9f20: fCombatCoverRushSearchDistance. One definition, two functions: its dynamic initializer 0x1429f9f20 and its atexit
// destructor 0x142b82e50.
SettingT<GameSettingCollection> fCombatCoverRushSearchDistance("fCombatCoverRushSearchDistance", 1024.0f);

// @f4 0x142b82e90
// src: PC_PDB_2019 0x1429f9f90: fCombatCoverRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9f90 and its atexit
// destructor 0x142b82e90.
SettingT<GameSettingCollection> fCombatCoverRushUpdateTime("fCombatCoverRushUpdateTime", 0.25f);

// @f4 0x142b82ed0
// src: PC_PDB_2019 0x1429fa000: fCombatCoverSearchCheckAngleOffset. One definition, two functions: its dynamic initializer 0x1429fa000 and its atexit
// destructor 0x142b82ed0.
SettingT<GameSettingCollection> fCombatCoverSearchCheckAngleOffset("fCombatCoverSearchCheckAngleOffset", 5.0f);

// @f4 0x142b82f10
// src: PC_PDB_2019 0x1429fa070: fCombatCoverSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa070 and its atexit
// destructor 0x142b82f10.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax("fCombatCoverSearchDistanceMax", 4096.0f);

// @f4 0x142b82f50
// src: PC_PDB_2019 0x1429fa0e0: fCombatCoverSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa0e0 and its atexit
// destructor 0x142b82f50.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin("fCombatCoverSearchDistanceMin", 128.0f);

// @f4 0x142b82f90
// src: PC_PDB_2019 0x1429fa150: fCombatCoverSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429fa150 and its atexit
// destructor 0x142b82f90.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMult("fCombatCoverSearchDistanceMult", 1.5f);

// @f4 0x142b82fd0
// src: PC_PDB_2019 0x1429fa1c0: fCombatCoverSearchFailedDelayMax. One definition, two functions: its dynamic initializer 0x1429fa1c0 and its atexit
// destructor 0x142b82fd0.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax("fCombatCoverSearchFailedDelayMax", 2.5f);

// @f4 0x142b83010
// src: PC_PDB_2019 0x1429fa230: fCombatCoverSearchFailedDelayMin. One definition, two functions: its dynamic initializer 0x1429fa230 and its atexit
// destructor 0x142b83010.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMin("fCombatCoverSearchFailedDelayMin", 1.0f);

// @f4 0x142b83050
// src: PC_PDB_2019 0x1429fa2a0: fCombatCoverSearchTargetNearDelay. One definition, two functions: its dynamic initializer 0x1429fa2a0 and its atexit
// destructor 0x142b83050.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelay("fCombatCoverSearchTargetNearDelay", 10.0f);

// @f4 0x142b83090
// src: PC_PDB_2019 0x1429fa310: fCombatCoverSearchTargetNearDelayChance. One definition, two functions: its dynamic initializer 0x1429fa310 and its atexit
// destructor 0x142b83090.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayChance("fCombatCoverSearchTargetNearDelayChance", 0.5f);

// @f4 0x142b830d0
// src: PC_PDB_2019 0x1429fa380: fCombatCoverSearchTargetNearDelayDistance. One definition, two functions: its dynamic initializer 0x1429fa380 and its atexit
// destructor 0x142b830d0.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelayDistance("fCombatCoverSearchTargetNearDelayDistance", 384.0f);

// @f4 0x142b83110
// src: PC_PDB_2019 0x1429fa3f0: fCombatCoverSecondaryThreatLastSeenTime. One definition, two functions: its dynamic initializer 0x1429fa3f0 and its atexit
// destructor 0x142b83110.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatLastSeenTime("fCombatCoverSecondaryThreatLastSeenTime", 5.0f);

// @f4 0x142b83150
// src: PC_PDB_2019 0x1429fa460: fCombatCoverSecondaryThreatMinDistance. One definition, two functions: its dynamic initializer 0x1429fa460 and its atexit
// destructor 0x142b83150.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatMinDistance("fCombatCoverSecondaryThreatMinDistance", 512.0f);

// @f4 0x142b83190
// src: PC_PDB_2019 0x1429fa4d0: fCombatCoverShuffleDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa4d0 and its atexit
// destructor 0x142b83190.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMax("fCombatCoverShuffleDistanceMax", 16.0f);

// @f4 0x142b831d0
// src: PC_PDB_2019 0x1429fa540: fCombatCoverShuffleDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa540 and its atexit
// destructor 0x142b831d0.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMin("fCombatCoverShuffleDistanceMin", 2.0f);

// @f4 0x142b83210
// src: PC_PDB_2019 0x1429fa5b0: fCombatCoverSuppressiveFireAttackTime. One definition, two functions: its dynamic initializer 0x1429fa5b0 and its atexit
// destructor 0x142b83210.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireAttackTime("fCombatCoverSuppressiveFireAttackTime", 1.0f);

// @f4 0x142b83250
// src: PC_PDB_2019 0x1429fa620: fCombatCoverSuppressiveFireMinTravelDistance. One definition, two functions: its dynamic initializer 0x1429fa620 and its atexit
// destructor 0x142b83250.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireMinTravelDistance("fCombatCoverSuppressiveFireMinTravelDistance", 192.0f);

// @f4 0x142b83290
// src: PC_PDB_2019 0x1429fa690: fCombatCoverSuppressiveFireSuppressingScoreMult. One definition, two functions: its dynamic initializer 0x1429fa690 and its atexit
// destructor 0x142b83290.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressingScoreMult("fCombatCoverSuppressiveFireSuppressingScoreMult", 0.25f);

// @f4 0x142b832d0
// src: PC_PDB_2019 0x1429fa700: fCombatCoverSuppressiveFireSuppressorAngle. One definition, two functions: its dynamic initializer 0x1429fa700 and its atexit
// destructor 0x142b832d0.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorAngle("fCombatCoverSuppressiveFireSuppressorAngle", 30.0f);

// @f4 0x142b83310
// src: PC_PDB_2019 0x1429fa770: fCombatCoverSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fa770 and its atexit
// destructor 0x142b83310.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorDistance("fCombatCoverSuppressiveFireSuppressorDistance", 2560.0f);

// @f4 0x142b83350
// src: PC_PDB_2019 0x1429fa7e0: fCombatCoverSuppressiveFireSuppressorWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fa7e0 and its atexit
// destructor 0x142b83350.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMax("fCombatCoverSuppressiveFireSuppressorWaitTimeMax", 1.0f);

// @f4 0x142b83390
// src: PC_PDB_2019 0x1429fa850: fCombatCoverSuppressiveFireSuppressorWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fa850 and its atexit
// destructor 0x142b83390.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMin("fCombatCoverSuppressiveFireSuppressorWaitTimeMin", 0.5f);

// @f4 0x142b833d0
// src: PC_PDB_2019 0x1429fa8c0: fCombatCoverTypeSortDistance. One definition, two functions: its dynamic initializer 0x1429fa8c0 and its atexit
// destructor 0x142b833d0.
SettingT<GameSettingCollection> fCombatCoverTypeSortDistance("fCombatCoverTypeSortDistance", 32.0f);

// @f4 0x142b83410
// src: PC_PDB_2019 0x1429fa930: fCombatCoverUpdateTime. One definition, two functions: its dynamic initializer 0x1429fa930 and its atexit
// destructor 0x142b83410.
SettingT<GameSettingCollection> fCombatCoverUpdateTime("fCombatCoverUpdateTime", 0.5f);

// @f4 0x142b83450
// src: PC_PDB_2019 0x1429fa9a0: fCombatCoverWaitCheckLOSTime. One definition, two functions: its dynamic initializer 0x1429fa9a0 and its atexit
// destructor 0x142b83450.
SettingT<GameSettingCollection> fCombatCoverWaitCheckLOSTime("fCombatCoverWaitCheckLOSTime", 2.0f);

// @f4 0x142b83490
// src: PC_PDB_2019 0x1429faa10: fCombatCoverWaitLookOffsetDistance. One definition, two functions: its dynamic initializer 0x1429faa10 and its atexit
// destructor 0x142b83490.
SettingT<GameSettingCollection> fCombatCoverWaitLookOffsetDistance("fCombatCoverWaitLookOffsetDistance", 32.0f);

// @f4 0x142b834d0
// src: PC_PDB_2019 0x1429faa80: fCombatCoverWaitReloadClipPercentage. One definition, two functions: its dynamic initializer 0x1429faa80 and its atexit
// destructor 0x142b834d0.
SettingT<GameSettingCollection> fCombatCoverWaitReloadClipPercentage("fCombatCoverWaitReloadClipPercentage", 0.75f);

// @f4 0x142b83510
// src: PC_PDB_2019 0x1429faaf0: fCombatCoverWaitReloadTimeThreshold. One definition, two functions: its dynamic initializer 0x1429faaf0 and its atexit
// destructor 0x142b83510.
SettingT<GameSettingCollection> fCombatCoverWaitReloadTimeThreshold("fCombatCoverWaitReloadTimeThreshold", 2.5f);

// @f4 0x142b83550
// src: PC_PDB_2019 0x1429fab60: fCombatCoverWaitRetryTime. One definition, two functions: its dynamic initializer 0x1429fab60 and its atexit
// destructor 0x142b83550.
SettingT<GameSettingCollection> fCombatCoverWaitRetryTime("fCombatCoverWaitRetryTime", 0.25f);

// @f4 0x142b83590
// src: PC_PDB_2019 0x1429fabd0: fCombatCoverWaitTimeAttackFailed. One definition, two functions: its dynamic initializer 0x1429fabd0 and its atexit
// destructor 0x142b83590.
SettingT<GameSettingCollection> fCombatCoverWaitTimeAttackFailed("fCombatCoverWaitTimeAttackFailed", 2.0f);

// @f4 0x142b835d0
// src: PC_PDB_2019 0x1429fac40: fCombatCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fac40 and its atexit
// destructor 0x142b835d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMax("fCombatCoverWaitTimeMax", 6.0f);

// @f4 0x142b83610
// src: PC_PDB_2019 0x1429facb0: fCombatCoverWaitTimeMid. One definition, two functions: its dynamic initializer 0x1429facb0 and its atexit
// destructor 0x142b83610.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMid("fCombatCoverWaitTimeMid", 3.5f);

// @f4 0x142b83650
// src: PC_PDB_2019 0x1429fad20: fCombatCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fad20 and its atexit
// destructor 0x142b83650.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMin("fCombatCoverWaitTimeMin", 2.5f);

// @f4 0x142b83690
// src: PC_PDB_2019 0x1429fad90: fCombatCoverWaitTimeShort. One definition, two functions: its dynamic initializer 0x1429fad90 and its atexit
// destructor 0x142b83690.
SettingT<GameSettingCollection> fCombatCoverWaitTimeShort("fCombatCoverWaitTimeShort", 0.5f);

// @f4 0x142b836d0
// src: PC_PDB_2019 0x1429fae00: fCombatCoverWaitTimeVariance. One definition, two functions: its dynamic initializer 0x1429fae00 and its atexit
// destructor 0x142b836d0.
SettingT<GameSettingCollection> fCombatCoverWaitTimeVariance("fCombatCoverWaitTimeVariance", 0.5f);

// @f4 0x142b83710
// src: PC_PDB_2019 0x1429fae70: fCombatCoveredPathAdvanceCheckDistance. One definition, two functions: its dynamic initializer 0x1429fae70 and its atexit
// destructor 0x142b83710.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceCheckDistance("fCombatCoveredPathAdvanceCheckDistance", 128.0f);

// @f4 0x142b83750
// src: PC_PDB_2019 0x1429faee0: fCombatCoveredPathAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429faee0 and its atexit
// destructor 0x142b83750.
SettingT<GameSettingCollection> fCombatCoveredPathAdvanceDistance("fCombatCoveredPathAdvanceDistance", 256.0f);

// @f4 0x142b83790
// src: PC_PDB_2019 0x1429faf50: fCombatCoveredPathAdvancePathCheckDistance. One definition, two functions: its dynamic initializer 0x1429faf50 and its atexit
// destructor 0x142b83790.
SettingT<GameSettingCollection> fCombatCoveredPathAdvancePathCheckDistance("fCombatCoveredPathAdvancePathCheckDistance", 32.0f);

// @f4 0x142b837d0
// src: PC_PDB_2019 0x1429fafc0: fCombatCoveredPathAimDistance. One definition, two functions: its dynamic initializer 0x1429fafc0 and its atexit
// destructor 0x142b837d0.
SettingT<GameSettingCollection> fCombatCoveredPathAimDistance("fCombatCoveredPathAimDistance", 384.0f);

// @f4 0x142b83810
// src: PC_PDB_2019 0x1429fb030: fCombatCoveredPathBacktrackAngle. One definition, two functions: its dynamic initializer 0x1429fb030 and its atexit
// destructor 0x142b83810.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackAngle("fCombatCoveredPathBacktrackAngle", 120.0f);

// @f4 0x142b83850
// src: PC_PDB_2019 0x1429fb0a0: fCombatCoveredPathBacktrackDistance. One definition, two functions: its dynamic initializer 0x1429fb0a0 and its atexit
// destructor 0x142b83850.
SettingT<GameSettingCollection> fCombatCoveredPathBacktrackDistance("fCombatCoveredPathBacktrackDistance", 64.0f);

// @f4 0x142b83890
// src: PC_PDB_2019 0x1429fb110: fCombatCoveredPathCheckCoverLocationMinRange. One definition, two functions: its dynamic initializer 0x1429fb110 and its atexit
// destructor 0x142b83890.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationMinRange("fCombatCoveredPathCheckCoverLocationMinRange", 384.0f);

// @f4 0x142b838d0
// src: PC_PDB_2019 0x1429fb180: fCombatCoveredPathCheckCoverLocationTime. One definition, two functions: its dynamic initializer 0x1429fb180 and its atexit
// destructor 0x142b838d0.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationTime("fCombatCoveredPathCheckCoverLocationTime", 0.25f);

// @f4 0x142b83910
// src: PC_PDB_2019 0x1429fb1f0: fCombatCoveredPathCoverSearchRadius. One definition, two functions: its dynamic initializer 0x1429fb1f0 and its atexit
// destructor 0x142b83910.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius("fCombatCoveredPathCoverSearchRadius", 512.0f);

// @f4 0x142b83950
// src: PC_PDB_2019 0x1429fb260: fCombatCoveredPathCoverSearchRadiusEnd. One definition, two functions: its dynamic initializer 0x1429fb260 and its atexit
// destructor 0x142b83950.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd("fCombatCoveredPathCoverSearchRadiusEnd", 128.0f);

// @f4 0x142b83990
// src: PC_PDB_2019 0x1429fb2d0: fCombatCoveredPathCoverSearchRadiusStartMax. One definition, two functions: its dynamic initializer 0x1429fb2d0 and its atexit
// destructor 0x142b83990.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax("fCombatCoveredPathCoverSearchRadiusStartMax", 128.0f);

// @f4 0x142b839d0
// src: PC_PDB_2019 0x1429fb340: fCombatCoveredPathCoverSearchRadiusStartMin. One definition, two functions: its dynamic initializer 0x1429fb340 and its atexit
// destructor 0x142b839d0.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin("fCombatCoveredPathCoverSearchRadiusStartMin", 32.0f);

// @f4 0x142b83a10
// src: PC_PDB_2019 0x1429fb3b0: fCombatCoveredPathCoverSearchRadiusTaperDistance. One definition, two functions: its dynamic initializer 0x1429fb3b0 and its atexit
// destructor 0x142b83a10.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance("fCombatCoveredPathCoverSearchRadiusTaperDistance", 768.0f);

// @f4 0x142b83a50
// src: PC_PDB_2019 0x1429fb420: fCombatCoveredPathInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb420 and its atexit
// destructor 0x142b83a50.
SettingT<GameSettingCollection> fCombatCoveredPathInitialAdvanceDistance("fCombatCoveredPathInitialAdvanceDistance", 192.0f);

// @f4 0x142b83a90
// src: PC_PDB_2019 0x1429fb490: fCombatCoveredPathInvestigateAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb490 and its atexit
// destructor 0x142b83a90.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateAdvanceDistance("fCombatCoveredPathInvestigateAdvanceDistance", 512.0f);

// @f4 0x142b83ad0
// src: PC_PDB_2019 0x1429fb500: fCombatCoveredPathInvestigateInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb500 and its atexit
// destructor 0x142b83ad0.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateInitialAdvanceDistance("fCombatCoveredPathInvestigateInitialAdvanceDistance", 384.0f);

// @f4 0x142b83b10
// src: PC_PDB_2019 0x1429fb570: fCombatCoveredPathInvestigateStopDistance. One definition, two functions: its dynamic initializer 0x1429fb570 and its atexit
// destructor 0x142b83b10.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateStopDistance("fCombatCoveredPathInvestigateStopDistance", 64.0f);

// @f4 0x142b83b50
// src: PC_PDB_2019 0x1429fb5e0: fCombatCoveredPathMinRange. One definition, two functions: its dynamic initializer 0x1429fb5e0 and its atexit
// destructor 0x142b83b50.
SettingT<GameSettingCollection> fCombatCoveredPathMinRange("fCombatCoveredPathMinRange", 1024.0f);

// @f4 0x142b83b90
// src: PC_PDB_2019 0x1429fb650: fCombatCoveredPathPathSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429fb650 and its atexit
// destructor 0x142b83b90.
SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset("fCombatCoveredPathPathSearchRadiusOffset", 128.0f);

// @f4 0x142b83bd0
// src: PC_PDB_2019 0x1429fb6c0: fCombatCoveredPathPeekTime. One definition, two functions: its dynamic initializer 0x1429fb6c0 and its atexit
// destructor 0x142b83bd0.
SettingT<GameSettingCollection> fCombatCoveredPathPeekTime("fCombatCoveredPathPeekTime", 2.0f);

// @f4 0x142b83c10
// src: PC_PDB_2019 0x1429fb730: fCombatCoveredPathPeekWaitTime. One definition, two functions: its dynamic initializer 0x1429fb730 and its atexit
// destructor 0x142b83c10.
SettingT<GameSettingCollection> fCombatCoveredPathPeekWaitTime("fCombatCoveredPathPeekWaitTime", 0.0f);

// @f4 0x142b83c50
// src: PC_PDB_2019 0x1429fb7a0: fCombatCoveredPathSearchEndDistance. One definition, two functions: its dynamic initializer 0x1429fb7a0 and its atexit
// destructor 0x142b83c50.
SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance("fCombatCoveredPathSearchEndDistance", 64.0f);

// @f4 0x142b83c90
// src: PC_PDB_2019 0x1429fb810: fCombatCoveredPathSearchMinDistance. One definition, two functions: its dynamic initializer 0x1429fb810 and its atexit
// destructor 0x142b83c90.
SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance("fCombatCoveredPathSearchMinDistance", 32.0f);

// @f4 0x142b83cd0
// src: PC_PDB_2019 0x1429fb880: fCombatCoveredPathSearchStartDistance. One definition, two functions: its dynamic initializer 0x1429fb880 and its atexit
// destructor 0x142b83cd0.
SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance("fCombatCoveredPathSearchStartDistance", 128.0f);

// @f4 0x142b83d10
// src: PC_PDB_2019 0x1429fb8f0: fCombatCoveredPathStopDistance. One definition, two functions: its dynamic initializer 0x1429fb8f0 and its atexit
// destructor 0x142b83d10.
SettingT<GameSettingCollection> fCombatCoveredPathStopDistance("fCombatCoveredPathStopDistance", 256.0f);

// @f4 0x142b83d50
// src: PC_PDB_2019 0x1429fb960: fCombatCoveredPathStopUnknownDistance. One definition, two functions: its dynamic initializer 0x1429fb960 and its atexit
// destructor 0x142b83d50.
SettingT<GameSettingCollection> fCombatCoveredPathStopUnknownDistance("fCombatCoveredPathStopUnknownDistance", 128.0f);

// @f4 0x142b83d90
// src: PC_PDB_2019 0x1429fb9d0: fCombatCoveredPathSuppressiveFireScoreThreatDistance. One definition, two functions: its dynamic initializer 0x1429fb9d0 and its atexit
// destructor 0x142b83d90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance("fCombatCoveredPathSuppressiveFireScoreThreatDistance", 8192.0f);

// @f4 0x142b83dd0
// src: PC_PDB_2019 0x1429fba40: fCombatCoveredPathSuppressiveFireSuppressorAimAngle. One definition, two functions: its dynamic initializer 0x1429fba40 and its atexit
// destructor 0x142b83dd0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorAimAngle("fCombatCoveredPathSuppressiveFireSuppressorAimAngle", 30.0f);

// @f4 0x142b83e10
// src: PC_PDB_2019 0x1429fbab0: fCombatCoveredPathSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fbab0 and its atexit
// destructor 0x142b83e10.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance("fCombatCoveredPathSuppressiveFireSuppressorDistance", 1024.0f);

// @f4 0x142b83e50
// src: PC_PDB_2019 0x1429fbb20: fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle. One definition, two functions: its dynamic initializer 0x1429fbb20 and its atexit
// destructor 0x142b83e50.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle("fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle", 45.0f);

// @f4 0x142b83e90
// src: PC_PDB_2019 0x1429fbb90: fCombatCoveredPathSuppressiveFireSuppressorTimeLimit. One definition, two functions: its dynamic initializer 0x1429fbb90 and its atexit
// destructor 0x142b83e90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit("fCombatCoveredPathSuppressiveFireSuppressorTimeLimit", 5.0f);

// @f4 0x142b83ed0
// src: PC_PDB_2019 0x1429fbc00: fCombatCoveredPathSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x1429fbc00 and its atexit
// destructor 0x142b83ed0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance("fCombatCoveredPathSuppressiveFireThreatDistance", 1024.0f);

// @f4 0x142b83f10
// src: PC_PDB_2019 0x1429fbc70: fCombatCoveredPathThreatLocationAngleThreshold. One definition, two functions: its dynamic initializer 0x1429fbc70 and its atexit
// destructor 0x142b83f10.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold("fCombatCoveredPathThreatLocationAngleThreshold", 30.0f);

// @f4 0x142b83f50
// src: PC_PDB_2019 0x1429fbce0: fCombatCoveredPathThreatLocationOffsetMax. One definition, two functions: its dynamic initializer 0x1429fbce0 and its atexit
// destructor 0x142b83f50.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax("fCombatCoveredPathThreatLocationOffsetMax", 1024.0f);

// @f4 0x142b83f90
// src: PC_PDB_2019 0x1429fbd50: fCombatCoveredPathThreatLocationOffsetMin. One definition, two functions: its dynamic initializer 0x1429fbd50 and its atexit
// destructor 0x142b83f90.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin("fCombatCoveredPathThreatLocationOffsetMin", 64.0f);

// @f4 0x142b83fd0
// src: PC_PDB_2019 0x1429fbdc0: fCombatCoveredPathUpdatePathDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbdc0 and its atexit
// destructor 0x142b83fd0.
SettingT<GameSettingCollection> fCombatCoveredPathUpdatePathDistanceThreshold("fCombatCoveredPathUpdatePathDistanceThreshold", 1536.0f);

// @f4 0x142b84010
// src: PC_PDB_2019 0x1429fbe30: fCombatCoveredPathUpdateStartDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbe30 and its atexit
// destructor 0x142b84010.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateStartDistanceThreshold("fCombatCoveredPathUpdateStartDistanceThreshold", 32.0f);

// @f4 0x142b84050
// src: PC_PDB_2019 0x1429fbea0: fCombatCoveredPathUpdateTime. One definition, two functions: its dynamic initializer 0x1429fbea0 and its atexit
// destructor 0x142b84050.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateTime("fCombatCoveredPathUpdateTime", 0.25f);

// @f4 0x142b84090
// src: PC_PDB_2019 0x1429fbf10: fCombatCoveredPathWaitTime. One definition, two functions: its dynamic initializer 0x1429fbf10 and its atexit
// destructor 0x142b84090.
SettingT<GameSettingCollection> fCombatCoveredPathWaitTime("fCombatCoveredPathWaitTime", 1.0f);

// @f4 0x142b840d0
// src: PC_PDB_2019 0x1429fbf80: fCombatCrouchChanceMax. One definition, two functions: its dynamic initializer 0x1429fbf80 and its atexit
// destructor 0x142b840d0.
SettingT<GameSettingCollection> fCombatCrouchChanceMax("fCombatCrouchChanceMax", 1.0f);

// @f4 0x142b84110
// src: PC_PDB_2019 0x1429fbff0: fCombatCrouchChanceMin. One definition, two functions: its dynamic initializer 0x1429fbff0 and its atexit
// destructor 0x142b84110.
SettingT<GameSettingCollection> fCombatCrouchChanceMin("fCombatCrouchChanceMin", 0.0f);

// @f4 0x142b84150
// src: PC_PDB_2019 0x1429fc060: fCombatCrouchDelayTime. One definition, two functions: its dynamic initializer 0x1429fc060 and its atexit
// destructor 0x142b84150.
SettingT<GameSettingCollection> fCombatCrouchDelayTime("fCombatCrouchDelayTime", 5.0f);

// @f4 0x142b84190
// src: PC_PDB_2019 0x1429fc0d0: fCombatCrouchMinTargetDistance. One definition, two functions: its dynamic initializer 0x1429fc0d0 and its atexit
// destructor 0x142b84190.
SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance("fCombatCrouchMinTargetDistance", 256.0f);

// @f4 0x142b841d0
// src: PC_PDB_2019 0x1429fc140: fCombatCrouchSneakBonus. One definition, two functions: its dynamic initializer 0x1429fc140 and its atexit
// destructor 0x142b841d0.
SettingT<GameSettingCollection> fCombatCrouchSneakBonus("fCombatCrouchSneakBonus", 2.0f);

// @f4 0x142b84210
// src: PC_PDB_2019 0x1429fc1b0: fCombatCrouchTimeMax. One definition, two functions: its dynamic initializer 0x1429fc1b0 and its atexit
// destructor 0x142b84210.
SettingT<GameSettingCollection> fCombatCrouchTimeMax("fCombatCrouchTimeMax", 6.0f);

// @f4 0x142b84250
// src: PC_PDB_2019 0x1429fc220: fCombatCrouchTimeMin. One definition, two functions: its dynamic initializer 0x1429fc220 and its atexit
// destructor 0x142b84250.
SettingT<GameSettingCollection> fCombatCrouchTimeMin("fCombatCrouchTimeMin", 3.0f);

// @f4 0x142b84290
// src: PC_PDB_2019 0x1429fc290: fCombatDetectionAttackDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc290 and its atexit
// destructor 0x142b84290.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold("fCombatDetectionAttackDuplicateDistanceThreshold", 192.0f);

// @f4 0x142b842d0
// src: PC_PDB_2019 0x1429fc300: fCombatDetectionAttackDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc300 and its atexit
// destructor 0x142b842d0.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold("fCombatDetectionAttackDuplicateTimeThreshold", 1.0f);

// @f4 0x142b84310
// src: PC_PDB_2019 0x1429fc370: fCombatDetectionAttackLocationConfirmedOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc370 and its atexit
// destructor 0x142b84310.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMax("fCombatDetectionAttackLocationConfirmedOffsetMax", 64.0f);

// @f4 0x142b84350
// src: PC_PDB_2019 0x1429fc3e0: fCombatDetectionAttackLocationConfirmedOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc3e0 and its atexit
// destructor 0x142b84350.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMin("fCombatDetectionAttackLocationConfirmedOffsetMin", 16.0f);

// @f4 0x142b84390
// src: PC_PDB_2019 0x1429fc450: fCombatDetectionAttackLocationSoundOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc450 and its atexit
// destructor 0x142b84390.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMax("fCombatDetectionAttackLocationSoundOffsetMax", 192.0f);

// @f4 0x142b843d0
// src: PC_PDB_2019 0x1429fc4c0: fCombatDetectionAttackLocationSoundOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc4c0 and its atexit
// destructor 0x142b843d0.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMin("fCombatDetectionAttackLocationSoundOffsetMin", 96.0f);

// @f4 0x142b84410
// src: PC_PDB_2019 0x1429fc530: fCombatDetectionAttackLocationVisualOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc530 and its atexit
// destructor 0x142b84410.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMax("fCombatDetectionAttackLocationVisualOffsetMax", 128.0f);

// @f4 0x142b84450
// src: PC_PDB_2019 0x1429fc5a0: fCombatDetectionAttackLocationVisualOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc5a0 and its atexit
// destructor 0x142b84450.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMin("fCombatDetectionAttackLocationVisualOffsetMin", 64.0f);

// @f4 0x142b84490
// src: PC_PDB_2019 0x1429fc610: fCombatDetectionConfirmedAttackTime. One definition, two functions: its dynamic initializer 0x1429fc610 and its atexit
// destructor 0x142b84490.
SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime("fCombatDetectionConfirmedAttackTime", 3.0f);

// @f4 0x142b844d0
// src: PC_PDB_2019 0x1429fc680: fCombatDetectionEventDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc680 and its atexit
// destructor 0x142b844d0.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold("fCombatDetectionEventDuplicateDistanceThreshold", 64.0f);

// @f4 0x142b84510
// src: PC_PDB_2019 0x1429fc6f0: fCombatDetectionEventDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc6f0 and its atexit
// destructor 0x142b84510.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold("fCombatDetectionEventDuplicateTimeThreshold", 3.0f);

// @f4 0x142b84550
// src: PC_PDB_2019 0x1429fc760: fCombatDetectionFleeingLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fc760 and its atexit
// destructor 0x142b84550.
SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime("fCombatDetectionFleeingLostRemoveTime", 30.0f);

// @f4 0x142b84590
// src: PC_PDB_2019 0x1429fc7d0: fCombatDetectionKnownDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fc7d0 and its atexit
// destructor 0x142b84590.
SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit("fCombatDetectionKnownDistanceLimit", 768.0f);

// @f4 0x142b845d0
// src: PC_PDB_2019 0x1429fc840: fCombatDetectionKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fc840 and its atexit
// destructor 0x142b845d0.
SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit("fCombatDetectionKnownTimeLimit", 10.0f);

// @f4 0x142b84610
// src: PC_PDB_2019 0x1429fc8b0: fCombatDetectionLostCheckKnownDistance. One definition, two functions: its dynamic initializer 0x1429fc8b0 and its atexit
// destructor 0x142b84610.
SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance("fCombatDetectionLostCheckKnownDistance", 256.0f);

// @f4 0x142b84650
// src: PC_PDB_2019 0x1429fc920: fCombatDetectionLostRemoveDistance. One definition, two functions: its dynamic initializer 0x1429fc920 and its atexit
// destructor 0x142b84650.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance("fCombatDetectionLostRemoveDistance", 4096.0f);

// @f4 0x142b84690
// src: PC_PDB_2019 0x1429fc990: fCombatDetectionLostRemoveDistanceTime. One definition, two functions: its dynamic initializer 0x1429fc990 and its atexit
// destructor 0x142b84690.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime("fCombatDetectionLostRemoveDistanceTime", 60.0f);

// @f4 0x142b846d0
// src: PC_PDB_2019 0x1429fca00: fCombatDetectionLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fca00 and its atexit
// destructor 0x142b846d0.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime("fCombatDetectionLostRemoveTime", 30.0f);

// @f4 0x142b84710
// src: PC_PDB_2019 0x1429fca70: fCombatDetectionLostTimeLimit. One definition, two functions: its dynamic initializer 0x1429fca70 and its atexit
// destructor 0x142b84710.
SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit("fCombatDetectionLostTimeLimit", 10.0f);

// @f4 0x142b84750
// src: PC_PDB_2019 0x1429fcae0: fCombatDetectionLowDetectionDistance. One definition, two functions: its dynamic initializer 0x1429fcae0 and its atexit
// destructor 0x142b84750.
SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance("fCombatDetectionLowDetectionDistance", 4096.0f);

// @f4 0x142b84790
// src: PC_PDB_2019 0x1429fcb50: fCombatDetectionLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcb50 and its atexit
// destructor 0x142b84790.
SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance("fCombatDetectionLowPriorityDistance", 2048.0f);

// @f4 0x142b847d0
// src: PC_PDB_2019 0x1429fcbc0: fCombatDetectionRangeMax. One definition, two functions: its dynamic initializer 0x1429fcbc0 and its atexit
// destructor 0x142b847d0.
SettingT<GameSettingCollection> fCombatDetectionRangeMax("fCombatDetectionRangeMax", 8192.0f);

// @f4 0x142b84810
// src: PC_PDB_2019 0x1429fcc30: fCombatDetectionRangeOffset. One definition, two functions: its dynamic initializer 0x1429fcc30 and its atexit
// destructor 0x142b84810.
SettingT<GameSettingCollection> fCombatDetectionRangeOffset("fCombatDetectionRangeOffset", 96.0f);

// @f4 0x142b84850
// src: PC_PDB_2019 0x1429fcca0: fCombatDetectionSuspectedAttackTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcca0 and its atexit
// destructor 0x142b84850.
SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit("fCombatDetectionSuspectedAttackTimeLimit", 15.0f);

// @f4 0x142b84890
// src: PC_PDB_2019 0x1429fcd10: fCombatDetectionSuspectedDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fcd10 and its atexit
// destructor 0x142b84890.
SettingT<GameSettingCollection> fCombatDetectionSuspectedDistanceLimit("fCombatDetectionSuspectedDistanceLimit", 192.0f);

// @f4 0x142b848d0
// src: PC_PDB_2019 0x1429fcd80: fCombatDetectionSuspectedKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcd80 and its atexit
// destructor 0x142b848d0.
SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit("fCombatDetectionSuspectedKnownTimeLimit", 5.0f);

// @f4 0x142b84910
// src: PC_PDB_2019 0x1429fcdf0: fCombatDetectionVeryLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcdf0 and its atexit
// destructor 0x142b84910.
SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance("fCombatDetectionVeryLowPriorityDistance", 4096.0f);

// @f4 0x142b84950
// src: PC_PDB_2019 0x1429fce60: fCombatDiveBombChanceMax. One definition, two functions: its dynamic initializer 0x1429fce60 and its atexit
// destructor 0x142b84950.
SettingT<GameSettingCollection> fCombatDiveBombChanceMax("fCombatDiveBombChanceMax", 1.0f);

// @f4 0x142b84990
// src: PC_PDB_2019 0x1429fced0: fCombatDiveBombChanceMin. One definition, two functions: its dynamic initializer 0x1429fced0 and its atexit
// destructor 0x142b84990.
SettingT<GameSettingCollection> fCombatDiveBombChanceMin("fCombatDiveBombChanceMin", 0.0f);

// @f4 0x142b849d0
// src: PC_PDB_2019 0x1429fcf40: fCombatDiveBombOffsetPercent. One definition, two functions: its dynamic initializer 0x1429fcf40 and its atexit
// destructor 0x142b849d0.
SettingT<GameSettingCollection> fCombatDiveBombOffsetPercent("fCombatDiveBombOffsetPercent", 0.1f);

// @f4 0x142b84a10
// src: PC_PDB_2019 0x1429fcfb0: fCombatDiveBombSlowDownDistance. One definition, two functions: its dynamic initializer 0x1429fcfb0 and its atexit
// destructor 0x142b84a10.
SettingT<GameSettingCollection> fCombatDiveBombSlowDownDistance("fCombatDiveBombSlowDownDistance", 4096.0f);

// @f4 0x142b84a50
// src: PC_PDB_2019 0x1429fd020: fCombatDodgeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd020 and its atexit
// destructor 0x142b84a50.
SettingT<GameSettingCollection> fCombatDodgeAccelerationMult("fCombatDodgeAccelerationMult", 10.0f);

// @f4 0x142b84a90
// src: PC_PDB_2019 0x1429fd090: fCombatDodgeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd090 and its atexit
// destructor 0x142b84a90.
SettingT<GameSettingCollection> fCombatDodgeAcceptableThreatScoreMult("fCombatDodgeAcceptableThreatScoreMult", 0.5f);

// @f4 0x142b84ad0
// src: PC_PDB_2019 0x1429fd100: fCombatDodgeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd100 and its atexit
// destructor 0x142b84ad0.
SettingT<GameSettingCollection> fCombatDodgeAnimationDistanceOffset("fCombatDodgeAnimationDistanceOffset", -16.0f);

// @f4 0x142b84b10
// src: PC_PDB_2019 0x1429fd170: fCombatDodgeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd170 and its atexit
// destructor 0x142b84b10.
SettingT<GameSettingCollection> fCombatDodgeAnticipateThreatTime("fCombatDodgeAnticipateThreatTime", 2.0f);

// @f4 0x142b84b50
// src: PC_PDB_2019 0x1429fd1e0: fCombatDodgeBufferDistance. One definition, two functions: its dynamic initializer 0x1429fd1e0 and its atexit
// destructor 0x142b84b50.
SettingT<GameSettingCollection> fCombatDodgeBufferDistance("fCombatDodgeBufferDistance", 64.0f);

// @f4 0x142b84b90
// src: PC_PDB_2019 0x1429fd250: fCombatDodgeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd250 and its atexit
// destructor 0x142b84b90.
SettingT<GameSettingCollection> fCombatDodgeChanceMax("fCombatDodgeChanceMax", 1.0f);

// @f4 0x142b84bd0
// src: PC_PDB_2019 0x1429fd2c0: fCombatDodgeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd2c0 and its atexit
// destructor 0x142b84bd0.
SettingT<GameSettingCollection> fCombatDodgeChanceMin("fCombatDodgeChanceMin", 0.0f);

// @f4 0x142b84c10
// src: PC_PDB_2019 0x1429fd330: fCombatDodgeCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429fd330 and its atexit
// destructor 0x142b84c10.
SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime("fCombatDodgeCheckThreatTime", 0.1f);

// @f4 0x142b84c50
// src: PC_PDB_2019 0x1429fd3a0: fCombatDodgeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd3a0 and its atexit
// destructor 0x142b84c50.
SettingT<GameSettingCollection> fCombatDodgeDecelerationMult("fCombatDodgeDecelerationMult", 10.0f);

// @f4 0x142b84c90
// src: PC_PDB_2019 0x1429fd410: fCombatDodgeGlanceTime. One definition, two functions: its dynamic initializer 0x1429fd410 and its atexit
// destructor 0x142b84c90.
SettingT<GameSettingCollection> fCombatDodgeGlanceTime("fCombatDodgeGlanceTime", 0.5f);

// @f4 0x142b84cd0
// src: PC_PDB_2019 0x1429fd480: fCombatDodgeMovingReactionTime. One definition, two functions: its dynamic initializer 0x1429fd480 and its atexit
// destructor 0x142b84cd0.
SettingT<GameSettingCollection> fCombatDodgeMovingReactionTime("fCombatDodgeMovingReactionTime", 0.25f);

// @f4 0x142b84d10
// src: PC_PDB_2019 0x1429fd4f0: fCombatDodgeReactionTime. One definition, two functions: its dynamic initializer 0x1429fd4f0 and its atexit
// destructor 0x142b84d10.
SettingT<GameSettingCollection> fCombatDodgeReactionTime("fCombatDodgeReactionTime", 0.15f);

// @f4 0x142b84d50
// src: PC_PDB_2019 0x1429fd560: fCombatDodgeWaitTime. One definition, two functions: its dynamic initializer 0x1429fd560 and its atexit
// destructor 0x142b84d50.
SettingT<GameSettingCollection> fCombatDodgeWaitTime("fCombatDodgeWaitTime", 1.0f);

// @f4 0x142b84d90
// src: PC_PDB_2019 0x1429fd5d0: fCombatEffectiveDistanceAnticipateTime. One definition, two functions: its dynamic initializer 0x1429fd5d0 and its atexit
// destructor 0x142b84d90.
SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime("fCombatEffectiveDistanceAnticipateTime", 1.0f);

// @f4 0x142b84dd0
// src: PC_PDB_2019 0x1429fd640: fCombatEvadeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd640 and its atexit
// destructor 0x142b84dd0.
SettingT<GameSettingCollection> fCombatEvadeAccelerationMult("fCombatEvadeAccelerationMult", 10.0f);

// @f4 0x142b84e10
// src: PC_PDB_2019 0x1429fd6b0: fCombatEvadeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd6b0 and its atexit
// destructor 0x142b84e10.
SettingT<GameSettingCollection> fCombatEvadeAcceptableThreatScoreMult("fCombatEvadeAcceptableThreatScoreMult", 0.75f);

// @f4 0x142b84e50
// src: PC_PDB_2019 0x1429fd720: fCombatEvadeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd720 and its atexit
// destructor 0x142b84e50.
SettingT<GameSettingCollection> fCombatEvadeAnimationDistanceOffset("fCombatEvadeAnimationDistanceOffset", -16.0f);

// @f4 0x142b84e90
// src: PC_PDB_2019 0x1429fd790: fCombatEvadeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd790 and its atexit
// destructor 0x142b84e90.
SettingT<GameSettingCollection> fCombatEvadeAnticipateThreatTime("fCombatEvadeAnticipateThreatTime", 1.0f);

// @f4 0x142b84ed0
// src: PC_PDB_2019 0x1429fd800: fCombatEvadeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd800 and its atexit
// destructor 0x142b84ed0.
SettingT<GameSettingCollection> fCombatEvadeChanceMax("fCombatEvadeChanceMax", 1.0f);

// @f4 0x142b84f10
// src: PC_PDB_2019 0x1429fd870: fCombatEvadeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd870 and its atexit
// destructor 0x142b84f10.
SettingT<GameSettingCollection> fCombatEvadeChanceMin("fCombatEvadeChanceMin", 0.0f);

// @f4 0x142b84f50
// src: PC_PDB_2019 0x1429fd8e0: fCombatEvadeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd8e0 and its atexit
// destructor 0x142b84f50.
SettingT<GameSettingCollection> fCombatEvadeDecelerationMult("fCombatEvadeDecelerationMult", 10.0f);

// @f4 0x142b84f90
// src: PC_PDB_2019 0x1429fd950: fCombatEvadeDistance. One definition, two functions: its dynamic initializer 0x1429fd950 and its atexit
// destructor 0x142b84f90.
SettingT<GameSettingCollection> fCombatEvadeDistance("fCombatEvadeDistance", 256.0f);

// @f4 0x142b84fd0
// src: PC_PDB_2019 0x1429fd9c0: fCombatEvadeMinDistanceMult. One definition, two functions: its dynamic initializer 0x1429fd9c0 and its atexit
// destructor 0x142b84fd0.
SettingT<GameSettingCollection> fCombatEvadeMinDistanceMult("fCombatEvadeMinDistanceMult", 0.5f);

// @f4 0x142b85010
// src: PC_PDB_2019 0x1429fda30: fCombatEvadeMinPathDistance. One definition, two functions: its dynamic initializer 0x1429fda30 and its atexit
// destructor 0x142b85010.
SettingT<GameSettingCollection> fCombatEvadeMinPathDistance("fCombatEvadeMinPathDistance", 256.0f);

// @f4 0x142b85050
// src: PC_PDB_2019 0x1429fdaa0: fCombatEvadeReactionTime. One definition, two functions: its dynamic initializer 0x1429fdaa0 and its atexit
// destructor 0x142b85050.
SettingT<GameSettingCollection> fCombatEvadeReactionTime("fCombatEvadeReactionTime", 0.25f);

// @f4 0x142b85090
// src: PC_PDB_2019 0x1429fdb10: fCombatEvadeRestartPathDistance. One definition, two functions: its dynamic initializer 0x1429fdb10 and its atexit
// destructor 0x142b85090.
SettingT<GameSettingCollection> fCombatEvadeRestartPathDistance("fCombatEvadeRestartPathDistance", 64.0f);

// @f4 0x142b850d0
// src: PC_PDB_2019 0x1429fdb80: fCombatEvadeThreatAngle. One definition, two functions: its dynamic initializer 0x1429fdb80 and its atexit
// destructor 0x142b850d0.
SettingT<GameSettingCollection> fCombatEvadeThreatAngle("fCombatEvadeThreatAngle", 20.0f);

// @f4 0x142b85110
// src: PC_PDB_2019 0x1429fdbf0: fCombatFallbackChanceMax. One definition, two functions: its dynamic initializer 0x1429fdbf0 and its atexit
// destructor 0x142b85110.
SettingT<GameSettingCollection> fCombatFallbackChanceMax("fCombatFallbackChanceMax", 0.5f);

// @f4 0x142b85150
// src: PC_PDB_2019 0x1429fdc60: fCombatFallbackChanceMin. One definition, two functions: its dynamic initializer 0x1429fdc60 and its atexit
// destructor 0x142b85150.
SettingT<GameSettingCollection> fCombatFallbackChanceMin("fCombatFallbackChanceMin", 0.0f);

// @f4 0x142b85190
// src: PC_PDB_2019 0x1429fdcd0: fCombatFallbackDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdcd0 and its atexit
// destructor 0x142b85190.
SettingT<GameSettingCollection> fCombatFallbackDistanceMax("fCombatFallbackDistanceMax", 256.0f);

// @f4 0x142b851d0
// src: PC_PDB_2019 0x1429fdd40: fCombatFallbackDistanceMin. One definition, two functions: its dynamic initializer 0x1429fdd40 and its atexit
// destructor 0x142b851d0.
SettingT<GameSettingCollection> fCombatFallbackDistanceMin("fCombatFallbackDistanceMin", 96.0f);

// @f4 0x142b85210
// src: PC_PDB_2019 0x1429fddb0: fCombatFallbackMaxAngle. One definition, two functions: its dynamic initializer 0x1429fddb0 and its atexit
// destructor 0x142b85210.
SettingT<GameSettingCollection> fCombatFallbackMaxAngle("fCombatFallbackMaxAngle", 20.0f);

// @f4 0x142b85250
// src: PC_PDB_2019 0x1429fde20: fCombatFallbackMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429fde20 and its atexit
// destructor 0x142b85250.
SettingT<GameSettingCollection> fCombatFallbackMinMovementDistance("fCombatFallbackMinMovementDistance", 64.0f);

// @f4 0x142b85290
// src: PC_PDB_2019 0x1429fde90: fCombatFallbackWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fde90 and its atexit
// destructor 0x142b85290.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax("fCombatFallbackWaitTimeMax", 1.5f);

// @f4 0x142b852d0
// src: PC_PDB_2019 0x1429fdf00: fCombatFallbackWaitTimeMin. One definition, two functions: its dynamic initializer 0x1429fdf00 and its atexit
// destructor 0x142b852d0.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMin("fCombatFallbackWaitTimeMin", 0.75f);

// @f4 0x142b85310
// src: PC_PDB_2019 0x1429fdf70: fCombatFindAllyAttackLocationAllyRadius. One definition, two functions: its dynamic initializer 0x1429fdf70 and its atexit
// destructor 0x142b85310.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationAllyRadius("fCombatFindAllyAttackLocationAllyRadius", 64.0f);

// @f4 0x142b85350
// src: PC_PDB_2019 0x1429fdfe0: fCombatFindAllyAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdfe0 and its atexit
// destructor 0x142b85350.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMax("fCombatFindAllyAttackLocationDistanceMax", 4096.0f);

// @f4 0x142b85390
// src: PC_PDB_2019 0x1429fe050: fCombatFindAllyAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe050 and its atexit
// destructor 0x142b85390.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMin("fCombatFindAllyAttackLocationDistanceMin", 256.0f);

// @f4 0x142b853d0
// src: PC_PDB_2019 0x1429fe0c0: fCombatFindAttackLocationAvoidTargetCost. One definition, two functions: its dynamic initializer 0x1429fe0c0 and its atexit
// destructor 0x142b853d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost("fCombatFindAttackLocationAvoidTargetCost", 2.0f);

// @f4 0x142b85410
// src: PC_PDB_2019 0x1429fe130: fCombatFindAttackLocationAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429fe130 and its atexit
// destructor 0x142b85410.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius("fCombatFindAttackLocationAvoidTargetRadius", 256.0f);

// @f4 0x142b85450
// src: PC_PDB_2019 0x1429fe1a0: fCombatFindAttackLocationCheckLOSInitialTime. One definition, two functions: its dynamic initializer 0x1429fe1a0 and its atexit
// destructor 0x142b85450.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime("fCombatFindAttackLocationCheckLOSInitialTime", 1.0f);

// @f4 0x142b85490
// src: PC_PDB_2019 0x1429fe210: fCombatFindAttackLocationCheckLOSUpdateTime. One definition, two functions: its dynamic initializer 0x1429fe210 and its atexit
// destructor 0x142b85490.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSUpdateTime("fCombatFindAttackLocationCheckLOSUpdateTime", 0.25f);

// @f4 0x142b854d0
// src: PC_PDB_2019 0x1429fe280: fCombatFindAttackLocationFailedDelayTime. One definition, two functions: its dynamic initializer 0x1429fe280 and its atexit
// destructor 0x142b854d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationFailedDelayTime("fCombatFindAttackLocationFailedDelayTime", 5.0f);

// @f4 0x142b85510
// src: PC_PDB_2019 0x1429fe2f0: fCombatFindAttackLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429fe2f0 and its atexit
// destructor 0x142b85510.
SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance("fCombatFindAttackLocationFindPartnerDistance", 768.0f);

// @f4 0x142b85550
// src: PC_PDB_2019 0x1429fe360: fCombatFindAttackLocationGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429fe360 and its atexit
// destructor 0x142b85550.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult("fCombatFindAttackLocationGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x142b85590
// src: PC_PDB_2019 0x1429fe3d0: fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429fe3d0 and its atexit
// destructor 0x142b85590.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty("fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x142b855d0
// src: PC_PDB_2019 0x1429fe440: fCombatFindAttackLocationKeyAngle. One definition, two functions: its dynamic initializer 0x1429fe440 and its atexit
// destructor 0x142b855d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationKeyAngle("fCombatFindAttackLocationKeyAngle", 5.0f);

// @f4 0x142b85610
// src: PC_PDB_2019 0x1429fe4b0: fCombatFindAttackLocationLedgeHeight. One definition, two functions: its dynamic initializer 0x1429fe4b0 and its atexit
// destructor 0x142b85610.
SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight("fCombatFindAttackLocationLedgeHeight", 128.0f);

// @f4 0x142b85650
// src: PC_PDB_2019 0x1429fe520: fCombatFindAttackLocationMinimumDistance. One definition, two functions: its dynamic initializer 0x1429fe520 and its atexit
// destructor 0x142b85650.
SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance("fCombatFindAttackLocationMinimumDistance", 16.0f);

// @f4 0x142b85690
// src: PC_PDB_2019 0x1429fe590: fCombatFindAttackLocationNearTargetDistance. One definition, two functions: its dynamic initializer 0x1429fe590 and its atexit
// destructor 0x142b85690.
SettingT<GameSettingCollection> fCombatFindAttackLocationNearTargetDistance("fCombatFindAttackLocationNearTargetDistance", 512.0f);

// @f4 0x142b856d0
// src: PC_PDB_2019 0x1429fe600: fCombatFindAttackLocationSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe600 and its atexit
// destructor 0x142b856d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax("fCombatFindAttackLocationSearchDistanceMax", 4096.0f);

// @f4 0x142b85710
// src: PC_PDB_2019 0x1429fe670: fCombatFindAttackLocationSearchDistanceMid. One definition, two functions: its dynamic initializer 0x1429fe670 and its atexit
// destructor 0x142b85710.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid("fCombatFindAttackLocationSearchDistanceMid", 2048.0f);

// @f4 0x142b85750
// src: PC_PDB_2019 0x1429fe6e0: fCombatFindAttackLocationSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe6e0 and its atexit
// destructor 0x142b85750.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin("fCombatFindAttackLocationSearchDistanceMin", 1024.0f);

// @f4 0x142b85790
// src: PC_PDB_2019 0x1429fe750: fCombatFindLateralAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe750 and its atexit
// destructor 0x142b85790.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax("fCombatFindLateralAttackLocationDistanceMax", 512.0f);

// @f4 0x142b857d0
// src: PC_PDB_2019 0x1429fe7c0: fCombatFindLateralAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe7c0 and its atexit
// destructor 0x142b857d0.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMin("fCombatFindLateralAttackLocationDistanceMin", 64.0f);

// @f4 0x142b85810
// src: PC_PDB_2019 0x1429fe830: fCombatFindPartnerPathingScoreMult. One definition, two functions: its dynamic initializer 0x1429fe830 and its atexit
// destructor 0x142b85810.
SettingT<GameSettingCollection> fCombatFindPartnerPathingScoreMult("fCombatFindPartnerPathingScoreMult", 0.25f);

// @f4 0x142b85850
// src: PC_PDB_2019 0x1429fe8a0: fCombatFindPartnerUsingCoverScoreMult. One definition, two functions: its dynamic initializer 0x1429fe8a0 and its atexit
// destructor 0x142b85850.
SettingT<GameSettingCollection> fCombatFindPartnerUsingCoverScoreMult("fCombatFindPartnerUsingCoverScoreMult", 0.1f);

// @f4 0x142b85890
// src: PC_PDB_2019 0x1429fe910: fCombatFindValidLocationMinDistance. One definition, two functions: its dynamic initializer 0x1429fe910 and its atexit
// destructor 0x142b85890.
SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance("fCombatFindValidLocationMinDistance", 128.0f);

// @f4 0x142b858d0
// src: PC_PDB_2019 0x1429fe980: fCombatFlankingAngleOffset. One definition, two functions: its dynamic initializer 0x1429fe980 and its atexit
// destructor 0x142b858d0.
SettingT<GameSettingCollection> fCombatFlankingAngleOffset("fCombatFlankingAngleOffset", 22.5f);

// @f4 0x142b85910
// src: PC_PDB_2019 0x1429fe9f0: fCombatFlankingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fe9f0 and its atexit
// destructor 0x142b85910.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetCostMult("fCombatFlankingAngleOffsetCostMult", 10.0f);

// @f4 0x142b85950
// src: PC_PDB_2019 0x1429fea60: fCombatFlankingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429fea60 and its atexit
// destructor 0x142b85950.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax("fCombatFlankingAngleOffsetMax", 30.0f);

// @f4 0x142b85990
// src: PC_PDB_2019 0x1429fead0: fCombatFlankingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429fead0 and its atexit
// destructor 0x142b85990.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult("fCombatFlankingDirectionDistanceMult", 0.2f);

// @f4 0x142b859d0
// src: PC_PDB_2019 0x1429feb40: fCombatFlankingDirectionDistancePercentMult. One definition, two functions: its dynamic initializer 0x1429feb40 and its atexit
// destructor 0x142b859d0.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult("fCombatFlankingDirectionDistancePercentMult", 1.0f);

// @f4 0x142b85a10
// src: PC_PDB_2019 0x1429febb0: fCombatFlankingDirectionDistancePercentRange. One definition, two functions: its dynamic initializer 0x1429febb0 and its atexit
// destructor 0x142b85a10.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange("fCombatFlankingDirectionDistancePercentRange", 0.5f);

// @f4 0x142b85a50
// src: PC_PDB_2019 0x1429fec20: fCombatFlankingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429fec20 and its atexit
// destructor 0x142b85a50.
SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset("fCombatFlankingDirectionGoalAngleOffset", 15.0f);

// @f4 0x142b85a90
// src: PC_PDB_2019 0x1429fec90: fCombatFlankingDirectionMult. One definition, two functions: its dynamic initializer 0x1429fec90 and its atexit
// destructor 0x142b85a90.
SettingT<GameSettingCollection> fCombatFlankingDirectionMult("fCombatFlankingDirectionMult", 10.0f);

// @f4 0x142b85ad0
// src: PC_PDB_2019 0x1429fed00: fCombatFlankingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fed00 and its atexit
// destructor 0x142b85ad0.
SettingT<GameSettingCollection> fCombatFlankingDirectionOffsetCostMult("fCombatFlankingDirectionOffsetCostMult", 5.0f);

// @f4 0x142b85b10
// src: PC_PDB_2019 0x1429fed70: fCombatFlankingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429fed70 and its atexit
// destructor 0x142b85b10.
SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset("fCombatFlankingDirectionRotateAngleOffset", 15.0f);

// @f4 0x142b85b50
// src: PC_PDB_2019 0x1429fede0: fCombatFlankingDirectionStartAngleCost. One definition, two functions: its dynamic initializer 0x1429fede0 and its atexit
// destructor 0x142b85b50.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleCost("fCombatFlankingDirectionStartAngleCost", 256.0f);

// @f4 0x142b85b90
// src: PC_PDB_2019 0x1429fee50: fCombatFlankingDirectionStartAngleMax. One definition, two functions: its dynamic initializer 0x1429fee50 and its atexit
// destructor 0x142b85b90.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMax("fCombatFlankingDirectionStartAngleMax", 30.0f);

// @f4 0x142b85bd0
// src: PC_PDB_2019 0x1429feec0: fCombatFlankingDirectionStartAngleMin. One definition, two functions: its dynamic initializer 0x1429feec0 and its atexit
// destructor 0x142b85bd0.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMin("fCombatFlankingDirectionStartAngleMin", 15.0f);

// @f4 0x142b85c10
// src: PC_PDB_2019 0x1429fef30: fCombatFlankingDisableAttackTime. One definition, two functions: its dynamic initializer 0x1429fef30 and its atexit
// destructor 0x142b85c10.
SettingT<GameSettingCollection> fCombatFlankingDisableAttackTime("fCombatFlankingDisableAttackTime", 1.0f);

// @f4 0x142b85c50
// src: PC_PDB_2019 0x1429fefa0: fCombatFlankingDistanceMax. One definition, two functions: its dynamic initializer 0x1429fefa0 and its atexit
// destructor 0x142b85c50.
SettingT<GameSettingCollection> fCombatFlankingDistanceMax("fCombatFlankingDistanceMax", 1024.0f);
