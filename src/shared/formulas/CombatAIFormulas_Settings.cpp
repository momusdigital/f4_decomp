// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ec2c0  shared/formulas/CombatAIFormulas_Settings.cpp:604
// src: PC_PDB_2019 0x1429ec2c0: bCombatChargingAimPowerAttacks. One definition, two functions: its dynamic initializer 0x1429ec2c0 and its atexit
// destructor 0x142b7b050.
SettingT<GameSettingCollection> bCombatChargingAimPowerAttacks("bCombatChargingAimPowerAttacks", true);

// @f4 0x1429ec320  shared/formulas/CombatAIFormulas_Settings.cpp:301
// src: PC_PDB_2019 0x1429ec320: bCombatFurnitureShouldReload. One definition, two functions: its dynamic initializer 0x1429ec320 and its atexit
// destructor 0x142b7b090.
SettingT<GameSettingCollection> bCombatFurnitureShouldReload("bCombatFurnitureShouldReload", false);

// @f4 0x1429ec380  shared/formulas/CombatAIFormulas_Settings.cpp:1634
// src: PC_PDB_2019 0x1429ec380: fCombatAcquireArmorFindBatteryDistance. One definition, two functions: its dynamic initializer 0x1429ec380 and its atexit
// destructor 0x142b7b0d0.
SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance("fCombatAcquireArmorFindBatteryDistance", 384.0f);

// @f4 0x1429ec3f0  shared/formulas/CombatAIFormulas_Settings.cpp:1637
// src: PC_PDB_2019 0x1429ec3f0: fCombatAcquireItemPickupAnimationDelay. One definition, two functions: its dynamic initializer 0x1429ec3f0 and its atexit
// destructor 0x142b7b110.
SettingT<GameSettingCollection> fCombatAcquireItemPickupAnimationDelay("fCombatAcquireItemPickupAnimationDelay", 0.0f);

// @f4 0x1429eca10  shared/formulas/CombatAIFormulas_Settings.cpp:1614
// src: PC_PDB_2019 0x1429eca10: fCombatAcquireObjectOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429eca10 and its atexit
// destructor 0x142b7b490.
SettingT<GameSettingCollection> fCombatAcquireObjectOptimalRangeOffset("fCombatAcquireObjectOptimalRangeOffset", 384.0f);

// @f4 0x1429f3380  shared/formulas/CombatAIFormulas_Settings.cpp:648
// src: PC_PDB_2019 0x1429f3380: fCombatChargingFlipThrowPopUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3380 and its atexit
// destructor 0x142b7f0d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpSpeed("fCombatChargingfFlipThrowPopUpSpeed", 400.0f);

// @f4 0x1429f33f0  shared/formulas/CombatAIFormulas_Settings.cpp:647
// src: PC_PDB_2019 0x1429f33f0: fCombatChargingFlipThrowPopUpTime. One definition, two functions: its dynamic initializer 0x1429f33f0 and its atexit
// destructor 0x142b7f110.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpTime("fCombatChargingfFlipThrowPopUpTime", 0.1f);

// @f4 0x1429f3620  shared/formulas/CombatAIFormulas_Settings.cpp:644
// src: PC_PDB_2019 0x1429f3620: fCombatChargingFlipThrowRecheckPathTime. One definition, two functions: its dynamic initializer 0x1429f3620 and its atexit
// destructor 0x142b7f250.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRecheckPathTime("fCombatChargingFlipThrowRecheckPathTime", 1.0f);

// @f4 0x1429f3770  shared/formulas/CombatAIFormulas_Settings.cpp:624
// src: PC_PDB_2019 0x1429f3770: fCombatChargingGoCloseIfNotHittingTime. One definition, two functions: its dynamic initializer 0x1429f3770 and its atexit
// destructor 0x142b7f310.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime("fCombatChargingGoCloseIfNotHittingTime", 6.0f);

// @f4 0x1429f37e0  shared/formulas/CombatAIFormulas_Settings.cpp:588
// src: PC_PDB_2019 0x1429f37e0: fCombatChargingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429f37e0 and its atexit
// destructor 0x142b7f350.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMax("fCombatChargingGoalAngleFarMax", 30.0f);

// @f4 0x1429f3850  shared/formulas/CombatAIFormulas_Settings.cpp:590
// src: PC_PDB_2019 0x1429f3850: fCombatChargingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429f3850 and its atexit
// destructor 0x142b7f390.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMaxDistance("fCombatChargingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x1429f38c0  shared/formulas/CombatAIFormulas_Settings.cpp:587
// src: PC_PDB_2019 0x1429f38c0: fCombatChargingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429f38c0 and its atexit
// destructor 0x142b7f3d0.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMin("fCombatChargingGoalAngleFarMin", 10.0f);

// @f4 0x1429f3af0  shared/formulas/CombatAIFormulas_Settings.cpp:596
// src: PC_PDB_2019 0x1429f3af0: fCombatChargingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429f3af0 and its atexit
// destructor 0x142b7f510.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult("fCombatChargingGoalCheckDistanceMult", 0.75f);

// @f4 0x1429f3bd0  shared/formulas/CombatAIFormulas_Settings.cpp:578
// src: PC_PDB_2019 0x1429f3bd0: fCombatChargingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429f3bd0 and its atexit
// destructor 0x142b7f590.
SettingT<GameSettingCollection> fCombatChargingLocationGridSize("fCombatChargingLocationGridSize", 32.0f);

// @f4 0x1429f3d90  shared/formulas/CombatAIFormulas_Settings.cpp:650
// src: PC_PDB_2019 0x1429f3d90: fCombatChargingProblematicTargetIgnoreSeconds. One definition, two functions: its dynamic initializer 0x1429f3d90 and its atexit
// destructor 0x142b7f690.
SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds("fCombatChargingProblematicTargetIgnoreSeconds", 5.0f);

// @f4 0x1429f4030  shared/formulas/CombatAIFormulas_Settings.cpp:612
// src: PC_PDB_2019 0x1429f4030: fCombatChargingSideswipePosAngleSpread. One definition, two functions: its dynamic initializer 0x1429f4030 and its atexit
// destructor 0x142b7f810.
SettingT<GameSettingCollection> fCombatChargingSideswipePosAngleSpread("fCombatChargingSideswipePosAngleSpread", 15.0f);

// @f4 0x1429f40a0  shared/formulas/CombatAIFormulas_Settings.cpp:614
// src: PC_PDB_2019 0x1429f40a0: fCombatChargingSideswipeRechargeRadius. One definition, two functions: its dynamic initializer 0x1429f40a0 and its atexit
// destructor 0x142b7f850.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeRadius("fCombatChargingSideswipeRechargeRadius", 280.0f);

// @f4 0x1429f4110  shared/formulas/CombatAIFormulas_Settings.cpp:613
// src: PC_PDB_2019 0x1429f4110: fCombatChargingSideswipeRechargeTime. One definition, two functions: its dynamic initializer 0x1429f4110 and its atexit
// destructor 0x142b7f890.
SettingT<GameSettingCollection> fCombatChargingSideswipeRechargeTime("fCombatChargingSideswipeRechargeTime", 1.5f);

// @f4 0x1429f4180  shared/formulas/CombatAIFormulas_Settings.cpp:623
// src: PC_PDB_2019 0x1429f4180: fCombatChargingSideswipeRelentTime. One definition, two functions: its dynamic initializer 0x1429f4180 and its atexit
// destructor 0x142b7f8d0.
SettingT<GameSettingCollection> fCombatChargingSideswipeRelentTime("fCombatChargingSideswipeRelentTime", 2.0f);

// @f4 0x1429f41f0  shared/formulas/CombatAIFormulas_Settings.cpp:617
// src: PC_PDB_2019 0x1429f41f0: fCombatChargingSprintAlwaysRange. One definition, two functions: its dynamic initializer 0x1429f41f0 and its atexit
// destructor 0x142b7f910.
SettingT<GameSettingCollection> fCombatChargingSprintAlwaysRange("fCombatChargingSprintAlwaysRange", 1200.0f);

// @f4 0x1429f42d0  shared/formulas/CombatAIFormulas_Settings.cpp:619
// src: PC_PDB_2019 0x1429f42d0: fCombatChargingSprintGoalRadiusMult. One definition, two functions: its dynamic initializer 0x1429f42d0 and its atexit
// destructor 0x142b7f990.
SettingT<GameSettingCollection> fCombatChargingSprintGoalRadiusMult("fCombatChargingSprintGoalRadiusMult", 2.0f);

// @f4 0x1429f43b0  shared/formulas/CombatAIFormulas_Settings.cpp:595
// src: PC_PDB_2019 0x1429f43b0: fCombatChargingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429f43b0 and its atexit
// destructor 0x142b7fa10.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMax("fCombatChargingStepDistanceMax", 384.0f);

// @f4 0x1429f4420  shared/formulas/CombatAIFormulas_Settings.cpp:594
// src: PC_PDB_2019 0x1429f4420: fCombatChargingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429f4420 and its atexit
// destructor 0x142b7fa50.
SettingT<GameSettingCollection> fCombatChargingStepDistanceMin("fCombatChargingStepDistanceMin", 96.0f);

// @f4 0x1429f4500  shared/formulas/CombatAIFormulas_Settings.cpp:653
// src: PC_PDB_2019 0x1429f4500: fCombatChargingTargetMovedRepathScale. One definition, two functions: its dynamic initializer 0x1429f4500 and its atexit
// destructor 0x142b7fad0.
SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale("fCombatChargingTargetMovedRepathScale", 1.0f);

// @f4 0x1429f46c0  shared/formulas/CombatAIFormulas_Settings.cpp:451
// src: PC_PDB_2019 0x1429f46c0: fCombatCheckRangedTargetInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f46c0 and its atexit
// destructor 0x142b7fbd0.
SettingT<GameSettingCollection> fCombatCheckRangedTargetInitialUpdateTime("fCombatCheckRangedTargetInitialUpdateTime", 0.25f);

// @f4 0x1429f4810  shared/formulas/CombatAIFormulas_Settings.cpp:452
// src: PC_PDB_2019 0x1429f4810: fCombatCheckRangedTargetUpdateTime. One definition, two functions: its dynamic initializer 0x1429f4810 and its atexit
// destructor 0x142b7fc90.
SettingT<GameSettingCollection> fCombatCheckRangedTargetUpdateTime("fCombatCheckRangedTargetUpdateTime", 0.25f);

// @f4 0x1429f48f0  shared/formulas/CombatAIFormulas_Settings.cpp:381
// src: PC_PDB_2019 0x1429f48f0: fCombatCircleAngleMin. One definition, two functions: its dynamic initializer 0x1429f48f0 and its atexit
// destructor 0x142b7fd10.
SettingT<GameSettingCollection> fCombatCircleAngleMin("fCombatCircleAngleMin", 30.0f);

// @f4 0x1429f4960  shared/formulas/CombatAIFormulas_Settings.cpp:383
// src: PC_PDB_2019 0x1429f4960: fCombatCircleAnglePlayerMult. One definition, two functions: its dynamic initializer 0x1429f4960 and its atexit
// destructor 0x142b7fd50.
SettingT<GameSettingCollection> fCombatCircleAnglePlayerMult("fCombatCircleAnglePlayerMult", 0.75f);

// @f4 0x1429f4f10  shared/formulas/CombatAIFormulas_Settings.cpp:103
// src: PC_PDB_2019 0x1429f4f10: fCombatClusterChooseDirectionThreshold. One definition, two functions: its dynamic initializer 0x1429f4f10 and its atexit
// destructor 0x142b80090.
SettingT<GameSettingCollection> fCombatClusterChooseDirectionThreshold("fCombatClusterChooseDirectionThreshold", 0.5f);

// @f4 0x1429f51b0  shared/formulas/CombatAIFormulas_Settings.cpp:99
// src: PC_PDB_2019 0x1429f51b0: fCombatClusterDistanceMultSingleCluster. One definition, two functions: its dynamic initializer 0x1429f51b0 and its atexit
// destructor 0x142b80210.
SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster("fCombatClusterDistanceMultSingleCluster", 0.75f);

// @f4 0x1429f5370  shared/formulas/CombatAIFormulas_Settings.cpp:142
// src: PC_PDB_2019 0x1429f5370: fCombatContinuousAttackInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f5370 and its atexit
// destructor 0x142b80310.
SettingT<GameSettingCollection> fCombatContinuousAttackInitialUpdateTime("fCombatContinuousAttackInitialUpdateTime", 2.0f);

// @f4 0x1429f53e0  shared/formulas/CombatAIFormulas_Settings.cpp:141
// src: PC_PDB_2019 0x1429f53e0: fCombatContinuousAttackTime. One definition, two functions: its dynamic initializer 0x1429f53e0 and its atexit
// destructor 0x142b80350.
SettingT<GameSettingCollection> fCombatContinuousAttackTime("fCombatContinuousAttackTime", 1.5f);

// @f4 0x1429f5680  shared/formulas/CombatAIFormulas_Settings.cpp:838
// src: PC_PDB_2019 0x1429f5680: fCombatCoverAdvanceChanceMax. One definition, two functions: its dynamic initializer 0x1429f5680 and its atexit
// destructor 0x142b804d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceChanceMax("fCombatCoverAdvanceChanceMax", 0.75f);

// @f4 0x1429f5990  shared/formulas/CombatAIFormulas_Settings.cpp:841
// src: PC_PDB_2019 0x1429f5990: fCombatCoverAdvanceOptimalRangeChanceMin. One definition, two functions: its dynamic initializer 0x1429f5990 and its atexit
// destructor 0x142b80690.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeChanceMin("fCombatCoverAdvanceOptimalRangeChanceMin", 1.0f);

// @f4 0x1429f5a00  shared/formulas/CombatAIFormulas_Settings.cpp:845
// src: PC_PDB_2019 0x1429f5a00: fCombatCoverAdvanceOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f5a00 and its atexit
// destructor 0x142b806d0.
SettingT<GameSettingCollection> fCombatCoverAdvanceOptimalRangeMult("fCombatCoverAdvanceOptimalRangeMult", 0.75f);

// @f4 0x1429f5c30  shared/formulas/CombatAIFormulas_Settings.cpp:848
// src: PC_PDB_2019 0x1429f5c30: fCombatCoverAdvanceSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429f5c30 and its atexit
// destructor 0x142b80810.
SettingT<GameSettingCollection> fCombatCoverAdvanceSearchRadiusOffset("fCombatCoverAdvanceSearchRadiusOffset", 256.0f);

// @f4 0x1429f5ca0  shared/formulas/CombatAIFormulas_Settings.cpp:851
// src: PC_PDB_2019 0x1429f5ca0: fCombatCoverAdvanceTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f5ca0 and its atexit
// destructor 0x142b80850.
SettingT<GameSettingCollection> fCombatCoverAdvanceTargetAimAngle("fCombatCoverAdvanceTargetAimAngle", 30.0f);

// @f4 0x1429f5d10  shared/formulas/CombatAIFormulas_Settings.cpp:844
// src: PC_PDB_2019 0x1429f5d10: fCombatCoverAdvanceThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f5d10 and its atexit
// destructor 0x142b80890.
SettingT<GameSettingCollection> fCombatCoverAdvanceThreatenedBonus("fCombatCoverAdvanceThreatenedBonus", 0.33f);

// @f4 0x1429f5d80  shared/formulas/CombatAIFormulas_Settings.cpp:721
// src: PC_PDB_2019 0x1429f5d80: fCombatCoverAimHeadingAngle. One definition, two functions: its dynamic initializer 0x1429f5d80 and its atexit
// destructor 0x142b808d0.
SettingT<GameSettingCollection> fCombatCoverAimHeadingAngle("fCombatCoverAimHeadingAngle", 65.0f);

// @f4 0x1429f5df0  shared/formulas/CombatAIFormulas_Settings.cpp:783
// src: PC_PDB_2019 0x1429f5df0: fCombatCoverAttackCheckAttackTime. One definition, two functions: its dynamic initializer 0x1429f5df0 and its atexit
// destructor 0x142b80910.
SettingT<GameSettingCollection> fCombatCoverAttackCheckAttackTime("fCombatCoverAttackCheckAttackTime", 0.25f);

// @f4 0x1429f5e60  shared/formulas/CombatAIFormulas_Settings.cpp:781
// src: PC_PDB_2019 0x1429f5e60: fCombatCoverAttackFailedMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f5e60 and its atexit
// destructor 0x142b80950.
SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime("fCombatCoverAttackFailedMaxWaitTime", 2.5f);

// @f4 0x1429f5ed0  shared/formulas/CombatAIFormulas_Settings.cpp:886
// src: PC_PDB_2019 0x1429f5ed0: fCombatCoverAttackLocationInvalidAngleOffset. One definition, two functions: its dynamic initializer 0x1429f5ed0 and its atexit
// destructor 0x142b80990.
SettingT<GameSettingCollection> fCombatCoverAttackLocationInvalidAngleOffset("fCombatCoverAttackLocationInvalidAngleOffset", 10.0f);

// @f4 0x1429f5f40  shared/formulas/CombatAIFormulas_Settings.cpp:888
// src: PC_PDB_2019 0x1429f5f40: fCombatCoverAttackLocationThreatenedAimAngle. One definition, two functions: its dynamic initializer 0x1429f5f40 and its atexit
// destructor 0x142b809d0.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedAimAngle("fCombatCoverAttackLocationThreatenedAimAngle", 2.0f);

// @f4 0x1429f5fb0  shared/formulas/CombatAIFormulas_Settings.cpp:887
// src: PC_PDB_2019 0x1429f5fb0: fCombatCoverAttackLocationThreatenedLastAttackTime. One definition, two functions: its dynamic initializer 0x1429f5fb0 and its atexit
// destructor 0x142b80a10.
SettingT<GameSettingCollection> fCombatCoverAttackLocationThreatenedLastAttackTime("fCombatCoverAttackLocationThreatenedLastAttackTime", 5.0f);

// @f4 0x1429f6020  shared/formulas/CombatAIFormulas_Settings.cpp:780
// src: PC_PDB_2019 0x1429f6020: fCombatCoverAttackMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6020 and its atexit
// destructor 0x142b80a50.
SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime("fCombatCoverAttackMaxWaitTime", 4.0f);

// @f4 0x1429f6090  shared/formulas/CombatAIFormulas_Settings.cpp:696
// src: PC_PDB_2019 0x1429f6090: fCombatCoverAttackOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f6090 and its atexit
// destructor 0x142b80a90.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetDistance("fCombatCoverAttackOffsetDistance", 16.0f);

// @f4 0x1429f6100  shared/formulas/CombatAIFormulas_Settings.cpp:698
// src: PC_PDB_2019 0x1429f6100: fCombatCoverAttackOffsetInnerAngle. One definition, two functions: its dynamic initializer 0x1429f6100 and its atexit
// destructor 0x142b80ad0.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetInnerAngle("fCombatCoverAttackOffsetInnerAngle", 30.0f);

// @f4 0x1429f6170  shared/formulas/CombatAIFormulas_Settings.cpp:697
// src: PC_PDB_2019 0x1429f6170: fCombatCoverAttackOffsetOuterAngle. One definition, two functions: its dynamic initializer 0x1429f6170 and its atexit
// destructor 0x142b80b10.
SettingT<GameSettingCollection> fCombatCoverAttackOffsetOuterAngle("fCombatCoverAttackOffsetOuterAngle", 45.0f);

// @f4 0x1429f6250  shared/formulas/CombatAIFormulas_Settings.cpp:792
// src: PC_PDB_2019 0x1429f6250: fCombatCoverAttackStopBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6250 and its atexit
// destructor 0x142b80b90.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMax("fCombatCoverAttackStopBlindFireChanceMax", 0.75f);

// @f4 0x1429f62c0  shared/formulas/CombatAIFormulas_Settings.cpp:791
// src: PC_PDB_2019 0x1429f62c0: fCombatCoverAttackStopBlindFireChanceMin. One definition, two functions: its dynamic initializer 0x1429f62c0 and its atexit
// destructor 0x142b80bd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireChanceMin("fCombatCoverAttackStopBlindFireChanceMin", 0.25f);

// @f4 0x1429f6330  shared/formulas/CombatAIFormulas_Settings.cpp:794
// src: PC_PDB_2019 0x1429f6330: fCombatCoverAttackStopBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6330 and its atexit
// destructor 0x142b80c10.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMax("fCombatCoverAttackStopBlindFireTimeMax", 5.0f);

// @f4 0x1429f63a0  shared/formulas/CombatAIFormulas_Settings.cpp:793
// src: PC_PDB_2019 0x1429f63a0: fCombatCoverAttackStopBlindFireTimeMin. One definition, two functions: its dynamic initializer 0x1429f63a0 and its atexit
// destructor 0x142b80c50.
SettingT<GameSettingCollection> fCombatCoverAttackStopBlindFireTimeMin("fCombatCoverAttackStopBlindFireTimeMin", 2.5f);

// @f4 0x1429f6410  shared/formulas/CombatAIFormulas_Settings.cpp:790
// src: PC_PDB_2019 0x1429f6410: fCombatCoverAttackStopChanceMax. One definition, two functions: its dynamic initializer 0x1429f6410 and its atexit
// destructor 0x142b80c90.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMax("fCombatCoverAttackStopChanceMax", 0.75f);

// @f4 0x1429f6480  shared/formulas/CombatAIFormulas_Settings.cpp:789
// src: PC_PDB_2019 0x1429f6480: fCombatCoverAttackStopChanceMin. One definition, two functions: its dynamic initializer 0x1429f6480 and its atexit
// destructor 0x142b80cd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopChanceMin("fCombatCoverAttackStopChanceMin", 0.25f);

// @f4 0x1429f64f0  shared/formulas/CombatAIFormulas_Settings.cpp:788
// src: PC_PDB_2019 0x1429f64f0: fCombatCoverAttackStopHealthPercentageMax. One definition, two functions: its dynamic initializer 0x1429f64f0 and its atexit
// destructor 0x142b80d10.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMax("fCombatCoverAttackStopHealthPercentageMax", 0.25f);

// @f4 0x1429f6560  shared/formulas/CombatAIFormulas_Settings.cpp:787
// src: PC_PDB_2019 0x1429f6560: fCombatCoverAttackStopHealthPercentageMin. One definition, two functions: its dynamic initializer 0x1429f6560 and its atexit
// destructor 0x142b80d50.
SettingT<GameSettingCollection> fCombatCoverAttackStopHealthPercentageMin("fCombatCoverAttackStopHealthPercentageMin", 0.05f);

// @f4 0x1429f65d0  shared/formulas/CombatAIFormulas_Settings.cpp:784
// src: PC_PDB_2019 0x1429f65d0: fCombatCoverAttackStopTargetMinDistance. One definition, two functions: its dynamic initializer 0x1429f65d0 and its atexit
// destructor 0x142b80d90.
SettingT<GameSettingCollection> fCombatCoverAttackStopTargetMinDistance("fCombatCoverAttackStopTargetMinDistance", 384.0f);

// @f4 0x1429f6640  shared/formulas/CombatAIFormulas_Settings.cpp:786
// src: PC_PDB_2019 0x1429f6640: fCombatCoverAttackStopWaitTimePercent. One definition, two functions: its dynamic initializer 0x1429f6640 and its atexit
// destructor 0x142b80dd0.
SettingT<GameSettingCollection> fCombatCoverAttackStopWaitTimePercent("fCombatCoverAttackStopWaitTimePercent", 0.5f);

// @f4 0x1429f66b0  shared/formulas/CombatAIFormulas_Settings.cpp:778
// src: PC_PDB_2019 0x1429f66b0: fCombatCoverAttackTimeMax. One definition, two functions: its dynamic initializer 0x1429f66b0 and its atexit
// destructor 0x142b80e10.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMax("fCombatCoverAttackTimeMax", 8.0f);

// @f4 0x1429f6720  shared/formulas/CombatAIFormulas_Settings.cpp:777
// src: PC_PDB_2019 0x1429f6720: fCombatCoverAttackTimeMid. One definition, two functions: its dynamic initializer 0x1429f6720 and its atexit
// destructor 0x142b80e50.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMid("fCombatCoverAttackTimeMid", 4.0f);

// @f4 0x1429f6790  shared/formulas/CombatAIFormulas_Settings.cpp:776
// src: PC_PDB_2019 0x1429f6790: fCombatCoverAttackTimeMin. One definition, two functions: its dynamic initializer 0x1429f6790 and its atexit
// destructor 0x142b80e90.
SettingT<GameSettingCollection> fCombatCoverAttackTimeMin("fCombatCoverAttackTimeMin", 2.0f);

// @f4 0x1429f6800  shared/formulas/CombatAIFormulas_Settings.cpp:779
// src: PC_PDB_2019 0x1429f6800: fCombatCoverAttackTimeVariance. One definition, two functions: its dynamic initializer 0x1429f6800 and its atexit
// destructor 0x142b80ed0.
SettingT<GameSettingCollection> fCombatCoverAttackTimeVariance("fCombatCoverAttackTimeVariance", 0.33f);

// @f4 0x1429f6870  shared/formulas/CombatAIFormulas_Settings.cpp:782
// src: PC_PDB_2019 0x1429f6870: fCombatCoverAttackUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6870 and its atexit
// destructor 0x142b80f10.
SettingT<GameSettingCollection> fCombatCoverAttackUpdateTime("fCombatCoverAttackUpdateTime", 0.25f);

// @f4 0x1429f68e0  shared/formulas/CombatAIFormulas_Settings.cpp:795
// src: PC_PDB_2019 0x1429f68e0: fCombatCoverAttackedFromCoverRecently. One definition, two functions: its dynamic initializer 0x1429f68e0 and its atexit
// destructor 0x142b80f50.
SettingT<GameSettingCollection> fCombatCoverAttackedFromCoverRecently("fCombatCoverAttackedFromCoverRecently", 0.5f);

// @f4 0x1429f6950  shared/formulas/CombatAIFormulas_Settings.cpp:813
// src: PC_PDB_2019 0x1429f6950: fCombatCoverAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429f6950 and its atexit
// destructor 0x142b80f90.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetRadius("fCombatCoverAvoidTargetRadius", 512.0f);

// @f4 0x1429f69c0  shared/formulas/CombatAIFormulas_Settings.cpp:814
// src: PC_PDB_2019 0x1429f69c0: fCombatCoverAvoidTargetUnknownRadius. One definition, two functions: its dynamic initializer 0x1429f69c0 and its atexit
// destructor 0x142b80fd0.
SettingT<GameSettingCollection> fCombatCoverAvoidTargetUnknownRadius("fCombatCoverAvoidTargetUnknownRadius", 128.0f);

// @f4 0x1429f6a30  shared/formulas/CombatAIFormulas_Settings.cpp:799
// src: PC_PDB_2019 0x1429f6a30: fCombatCoverBlindFireChanceBonusLastAttackedTime. One definition, two functions: its dynamic initializer 0x1429f6a30 and its atexit
// destructor 0x142b81010.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusLastAttackedTime("fCombatCoverBlindFireChanceBonusLastAttackedTime", 5.0f);

// @f4 0x1429f6aa0  shared/formulas/CombatAIFormulas_Settings.cpp:800
// src: PC_PDB_2019 0x1429f6aa0: fCombatCoverBlindFireChanceBonusMult. One definition, two functions: its dynamic initializer 0x1429f6aa0 and its atexit
// destructor 0x142b81050.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceBonusMult("fCombatCoverBlindFireChanceBonus", 3.0f);

// @f4 0x1429f6b10  shared/formulas/CombatAIFormulas_Settings.cpp:798
// src: PC_PDB_2019 0x1429f6b10: fCombatCoverBlindFireChanceMax. One definition, two functions: its dynamic initializer 0x1429f6b10 and its atexit
// destructor 0x142b81090.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMax("fCombatCoverBlindFireChanceMax", 0.33f);

// @f4 0x1429f6b80  shared/formulas/CombatAIFormulas_Settings.cpp:797
// src: PC_PDB_2019 0x1429f6b80: fCombatCoverBlindFireChanceMid. One definition, two functions: its dynamic initializer 0x1429f6b80 and its atexit
// destructor 0x142b810d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireChanceMid("fCombatCoverBlindFireChanceMid", 0.2f);

// @f4 0x1429f6c60  shared/formulas/CombatAIFormulas_Settings.cpp:806
// src: PC_PDB_2019 0x1429f6c60: fCombatCoverBlindFireMaxWaitTime. One definition, two functions: its dynamic initializer 0x1429f6c60 and its atexit
// destructor 0x142b81150.
SettingT<GameSettingCollection> fCombatCoverBlindFireMaxWaitTime("fCombatCoverBlindFireMaxWaitTime", 2.0f);

// @f4 0x1429f6d40  shared/formulas/CombatAIFormulas_Settings.cpp:807
// src: PC_PDB_2019 0x1429f6d40: fCombatCoverBlindFireSuppressUpdateTime. One definition, two functions: its dynamic initializer 0x1429f6d40 and its atexit
// destructor 0x142b811d0.
SettingT<GameSettingCollection> fCombatCoverBlindFireSuppressUpdateTime("fCombatCoverBlindFireSuppressUpdateTime", 0.25f);

// @f4 0x1429f6e20  shared/formulas/CombatAIFormulas_Settings.cpp:805
// src: PC_PDB_2019 0x1429f6e20: fCombatCoverBlindFireTimeMax. One definition, two functions: its dynamic initializer 0x1429f6e20 and its atexit
// destructor 0x142b81250.
SettingT<GameSettingCollection> fCombatCoverBlindFireTimeMax("fCombatCoverBlindFireTimeMax", 4.0f);

// @f4 0x1429f6f00  shared/formulas/CombatAIFormulas_Settings.cpp:871
// src: PC_PDB_2019 0x1429f6f00: fCombatCoverChangeCoverChance. One definition, two functions: its dynamic initializer 0x1429f6f00 and its atexit
// destructor 0x142b812d0.
SettingT<GameSettingCollection> fCombatCoverChangeCoverChance("fCombatCoverChangeCoverChance", 0.01f);

// @f4 0x1429f6f70  shared/formulas/CombatAIFormulas_Settings.cpp:873
// src: PC_PDB_2019 0x1429f6f70: fCombatCoverChangeCoverDistance. One definition, two functions: its dynamic initializer 0x1429f6f70 and its atexit
// destructor 0x142b81310.
SettingT<GameSettingCollection> fCombatCoverChangeCoverDistance("fCombatCoverChangeCoverDistance", 1024.0f);

// @f4 0x1429f6fe0  shared/formulas/CombatAIFormulas_Settings.cpp:872
// src: PC_PDB_2019 0x1429f6fe0: fCombatCoverChangeCoverInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f6fe0 and its atexit
// destructor 0x142b81350.
SettingT<GameSettingCollection> fCombatCoverChangeCoverInvalidAttackFailedBonus("fCombatCoverChangeCoverInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f7050  shared/formulas/CombatAIFormulas_Settings.cpp:822
// src: PC_PDB_2019 0x1429f7050: fCombatCoverChangeDirectionAngle. One definition, two functions: its dynamic initializer 0x1429f7050 and its atexit
// destructor 0x142b81390.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionAngle("fCombatCoverChangeDirectionAngle", 10.0f);

// @f4 0x1429f70c0  shared/formulas/CombatAIFormulas_Settings.cpp:823
// src: PC_PDB_2019 0x1429f70c0: fCombatCoverChangeDirectionWaitTime. One definition, two functions: its dynamic initializer 0x1429f70c0 and its atexit
// destructor 0x142b813d0.
SettingT<GameSettingCollection> fCombatCoverChangeDirectionWaitTime("fCombatCoverChangeDirectionWaitTime", 1.0f);

// @f4 0x1429f7130  shared/formulas/CombatAIFormulas_Settings.cpp:824
// src: PC_PDB_2019 0x1429f7130: fCombatCoverChangePositionChance. One definition, two functions: its dynamic initializer 0x1429f7130 and its atexit
// destructor 0x142b81410.
SettingT<GameSettingCollection> fCombatCoverChangePositionChance("fCombatCoverChangePositionChance", 0.25f);

// @f4 0x1429f71a0  shared/formulas/CombatAIFormulas_Settings.cpp:832
// src: PC_PDB_2019 0x1429f71a0: fCombatCoverChangePositionEnterDistance. One definition, two functions: its dynamic initializer 0x1429f71a0 and its atexit
// destructor 0x142b81450.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterDistance("fCombatCoverChangePositionEnterDistance", 16.0f);

// @f4 0x1429f7210  shared/formulas/CombatAIFormulas_Settings.cpp:835
// src: PC_PDB_2019 0x1429f7210: fCombatCoverChangePositionEnterTime. One definition, two functions: its dynamic initializer 0x1429f7210 and its atexit
// destructor 0x142b81490.
SettingT<GameSettingCollection> fCombatCoverChangePositionEnterTime("fCombatCoverChangePositionEnterTime", 0.33f);

// @f4 0x1429f7280  shared/formulas/CombatAIFormulas_Settings.cpp:825
// src: PC_PDB_2019 0x1429f7280: fCombatCoverChangePositionInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f7280 and its atexit
// destructor 0x142b814d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionInvalidAttackFailedBonus("fCombatCoverChangePositionInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f72f0  shared/formulas/CombatAIFormulas_Settings.cpp:833
// src: PC_PDB_2019 0x1429f72f0: fCombatCoverChangePositionNarrowEnterDistance. One definition, two functions: its dynamic initializer 0x1429f72f0 and its atexit
// destructor 0x142b81510.
SettingT<GameSettingCollection> fCombatCoverChangePositionNarrowEnterDistance("fCombatCoverChangePositionNarrowEnterDistance", 64.0f);

// @f4 0x1429f7360  shared/formulas/CombatAIFormulas_Settings.cpp:828
// src: PC_PDB_2019 0x1429f7360: fCombatCoverChangePositionRadius. One definition, two functions: its dynamic initializer 0x1429f7360 and its atexit
// destructor 0x142b81550.
SettingT<GameSettingCollection> fCombatCoverChangePositionRadius("fCombatCoverChangePositionRadius", 512.0f);

// @f4 0x1429f73d0  shared/formulas/CombatAIFormulas_Settings.cpp:830
// src: PC_PDB_2019 0x1429f73d0: fCombatCoverChangePositionSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429f73d0 and its atexit
// destructor 0x142b81590.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMin("fCombatCoverChangePositionSearchDistanceMin", 128.0f);

// @f4 0x1429f7440  shared/formulas/CombatAIFormulas_Settings.cpp:829
// src: PC_PDB_2019 0x1429f7440: fCombatCoverChangePositionSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429f7440 and its atexit
// destructor 0x142b815d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionSearchDistanceMult("fCombatCoverChangePositionSearchDistanceMult", 1.5f);

// @f4 0x1429f74b0  shared/formulas/CombatAIFormulas_Settings.cpp:827
// src: PC_PDB_2019 0x1429f74b0: fCombatCoverChangePositionThreatDirectionBonus. One definition, two functions: its dynamic initializer 0x1429f74b0 and its atexit
// destructor 0x142b81610.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatDirectionBonus("fCombatCoverChangePositionThreatDirectionBonus", 1.0f);

// @f4 0x1429f7520  shared/formulas/CombatAIFormulas_Settings.cpp:826
// src: PC_PDB_2019 0x1429f7520: fCombatCoverChangePositionThreatenedBonus. One definition, two functions: its dynamic initializer 0x1429f7520 and its atexit
// destructor 0x142b81650.
SettingT<GameSettingCollection> fCombatCoverChangePositionThreatenedBonus("fCombatCoverChangePositionThreatenedBonus", 0.5f);

// @f4 0x1429f7590  shared/formulas/CombatAIFormulas_Settings.cpp:834
// src: PC_PDB_2019 0x1429f7590: fCombatCoverChangePositionTurnSpeed. One definition, two functions: its dynamic initializer 0x1429f7590 and its atexit
// destructor 0x142b81690.
SettingT<GameSettingCollection> fCombatCoverChangePositionTurnSpeed("fCombatCoverChangePositionTurnSpeed", 180.0f);

// @f4 0x1429f7600  shared/formulas/CombatAIFormulas_Settings.cpp:831
// src: PC_PDB_2019 0x1429f7600: fCombatCoverChangePositionWaitTime. One definition, two functions: its dynamic initializer 0x1429f7600 and its atexit
// destructor 0x142b816d0.
SettingT<GameSettingCollection> fCombatCoverChangePositionWaitTime("fCombatCoverChangePositionWaitTime", 0.25f);

// @f4 0x1429f7670  shared/formulas/CombatAIFormulas_Settings.cpp:817
// src: PC_PDB_2019 0x1429f7670: fCombatCoverChangeStanceChance. One definition, two functions: its dynamic initializer 0x1429f7670 and its atexit
// destructor 0x142b81710.
SettingT<GameSettingCollection> fCombatCoverChangeStanceChance("fCombatCoverChangeStanceChance", 0.33f);

// @f4 0x1429f76e0  shared/formulas/CombatAIFormulas_Settings.cpp:821
// src: PC_PDB_2019 0x1429f76e0: fCombatCoverChangeStanceThreatenedInvalidBonus. One definition, two functions: its dynamic initializer 0x1429f76e0 and its atexit
// destructor 0x142b81750.
SettingT<GameSettingCollection> fCombatCoverChangeStanceThreatenedInvalidBonus("fCombatCoverChangeStanceThreatenedInvalidBonus", 0.5f);

// @f4 0x1429f7750  shared/formulas/CombatAIFormulas_Settings.cpp:701
// src: PC_PDB_2019 0x1429f7750: fCombatCoverCheckCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7750 and its atexit
// destructor 0x142b81790.
SettingT<GameSettingCollection> fCombatCoverCheckCoverAngleOffset("fCombatCoverCheckCoverAngleOffset", -10.0f);

// @f4 0x1429f77c0  shared/formulas/CombatAIFormulas_Settings.cpp:725
// src: PC_PDB_2019 0x1429f77c0: fCombatCoverCheckCoverEdgeVertexThreshold. One definition, two functions: its dynamic initializer 0x1429f77c0 and its atexit
// destructor 0x142b817d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverEdgeVertexThreshold("fCombatCoverCheckCoverEdgeVertexThreshold", 4.0f);

// @f4 0x1429f7830  shared/formulas/CombatAIFormulas_Settings.cpp:700
// src: PC_PDB_2019 0x1429f7830: fCombatCoverCheckCoverHeightMin. One definition, two functions: its dynamic initializer 0x1429f7830 and its atexit
// destructor 0x142b81810.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightMin("fCombatCoverCheckCoverHeightMin", 64.0f);

// @f4 0x1429f78a0  shared/formulas/CombatAIFormulas_Settings.cpp:699
// src: PC_PDB_2019 0x1429f78a0: fCombatCoverCheckCoverHeightOffset. One definition, two functions: its dynamic initializer 0x1429f78a0 and its atexit
// destructor 0x142b81850.
SettingT<GameSettingCollection> fCombatCoverCheckCoverHeightOffset("fCombatCoverCheckCoverHeightOffset", 32.0f);

// @f4 0x1429f7910  shared/formulas/CombatAIFormulas_Settings.cpp:755
// src: PC_PDB_2019 0x1429f7910: fCombatCoverCheckCoverLocationInitialTime. One definition, two functions: its dynamic initializer 0x1429f7910 and its atexit
// destructor 0x142b81890.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationInitialTime("fCombatCoverCheckCoverLocationInitialTime", 0.5f);

// @f4 0x1429f7980  shared/formulas/CombatAIFormulas_Settings.cpp:756
// src: PC_PDB_2019 0x1429f7980: fCombatCoverCheckCoverLocationUpdateTime. One definition, two functions: its dynamic initializer 0x1429f7980 and its atexit
// destructor 0x142b818d0.
SettingT<GameSettingCollection> fCombatCoverCheckCoverLocationUpdateTime("fCombatCoverCheckCoverLocationUpdateTime", 0.25f);

// @f4 0x1429f79f0  shared/formulas/CombatAIFormulas_Settings.cpp:705
// src: PC_PDB_2019 0x1429f79f0: fCombatCoverCheckCoverMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f79f0 and its atexit
// destructor 0x142b81910.
SettingT<GameSettingCollection> fCombatCoverCheckCoverMaxRangeBuffer("fCombatCoverCheckCoverMaxRangeBuffer", 384.0f);

// @f4 0x1429f7a60  shared/formulas/CombatAIFormulas_Settings.cpp:702
// src: PC_PDB_2019 0x1429f7a60: fCombatCoverCheckCoverPartialNarrowCoverAngleOffset. One definition, two functions: its dynamic initializer 0x1429f7a60 and its atexit
// destructor 0x142b81950.
SettingT<GameSettingCollection> fCombatCoverCheckCoverPartialNarrowCoverAngleOffset("fCombatCoverCheckCoverPartialNarrowCoverAngleOffset", -5.0f);

// @f4 0x1429f7ad0  shared/formulas/CombatAIFormulas_Settings.cpp:703
// src: PC_PDB_2019 0x1429f7ad0: fCombatCoverCheckExtendEdgeDistance. One definition, two functions: its dynamic initializer 0x1429f7ad0 and its atexit
// destructor 0x142b81990.
SettingT<GameSettingCollection> fCombatCoverCheckExtendEdgeDistance("fCombatCoverCheckExtendEdgeDistance", 64.0f);

// @f4 0x1429f7b40  shared/formulas/CombatAIFormulas_Settings.cpp:704
// src: PC_PDB_2019 0x1429f7b40: fCombatCoverCheckGroundHeightOffset. One definition, two functions: its dynamic initializer 0x1429f7b40 and its atexit
// destructor 0x142b819d0.
SettingT<GameSettingCollection> fCombatCoverCheckGroundHeightOffset("fCombatCoverCheckGroundHeightOffset", 32.0f);

// @f4 0x1429f7bb0  shared/formulas/CombatAIFormulas_Settings.cpp:816
// src: PC_PDB_2019 0x1429f7bb0: fCombatCoverCheckTargetAngle. One definition, two functions: its dynamic initializer 0x1429f7bb0 and its atexit
// destructor 0x142b81a10.
SettingT<GameSettingCollection> fCombatCoverCheckTargetAngle("fCombatCoverCheckTargetAngle", 60.0f);

// @f4 0x1429f7c20  shared/formulas/CombatAIFormulas_Settings.cpp:815
// src: PC_PDB_2019 0x1429f7c20: fCombatCoverCheckTargetDistance. One definition, two functions: its dynamic initializer 0x1429f7c20 and its atexit
// destructor 0x142b81a50.
SettingT<GameSettingCollection> fCombatCoverCheckTargetDistance("fCombatCoverCheckTargetDistance", 384.0f);

// @f4 0x1429f7c90  shared/formulas/CombatAIFormulas_Settings.cpp:692
// src: PC_PDB_2019 0x1429f7c90: fCombatCoverCrouchEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7c90 and its atexit
// destructor 0x142b81a90.
SettingT<GameSettingCollection> fCombatCoverCrouchEdgeOffsetDistance("fCombatCoverCrouchEdgeOffsetDistance", 24.0f);

// @f4 0x1429f7d00  shared/formulas/CombatAIFormulas_Settings.cpp:719
// src: PC_PDB_2019 0x1429f7d00: fCombatCoverEdgeAimHeadingInnerAngleMax. One definition, two functions: its dynamic initializer 0x1429f7d00 and its atexit
// destructor 0x142b81ad0.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMax("fCombatCoverEdgeAimHeadingInnerAngleMax", 30.0f);

// @f4 0x1429f7de0  shared/formulas/CombatAIFormulas_Settings.cpp:717
// src: PC_PDB_2019 0x1429f7de0: fCombatCoverEdgeAimHeadingInnerAngleMin. One definition, two functions: its dynamic initializer 0x1429f7de0 and its atexit
// destructor 0x142b81b50.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingInnerAngleMin("fCombatCoverEdgeAimHeadingInnerAngleMin", -30.0f);

// @f4 0x1429f7e50  shared/formulas/CombatAIFormulas_Settings.cpp:720
// src: PC_PDB_2019 0x1429f7e50: fCombatCoverEdgeAimHeadingOuterAngle. One definition, two functions: its dynamic initializer 0x1429f7e50 and its atexit
// destructor 0x142b81b90.
SettingT<GameSettingCollection> fCombatCoverEdgeAimHeadingOuterAngle("fCombatCoverEdgeAimHeadingOuterAngle", 60.0f);

// @f4 0x1429f7ec0  shared/formulas/CombatAIFormulas_Settings.cpp:691
// src: PC_PDB_2019 0x1429f7ec0: fCombatCoverEdgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f7ec0 and its atexit
// destructor 0x142b81bd0.
SettingT<GameSettingCollection> fCombatCoverEdgeOffsetDistance("fCombatCoverEdgeOffsetDistance", 12.0f);

// @f4 0x1429f7f30  shared/formulas/CombatAIFormulas_Settings.cpp:757
// src: PC_PDB_2019 0x1429f7f30: fCombatCoverEnterDistance. One definition, two functions: its dynamic initializer 0x1429f7f30 and its atexit
// destructor 0x142b81c10.
SettingT<GameSettingCollection> fCombatCoverEnterDistance("fCombatCoverEnterDistance", 96.0f);

// @f4 0x1429f7fa0  shared/formulas/CombatAIFormulas_Settings.cpp:760
// src: PC_PDB_2019 0x1429f7fa0: fCombatCoverEnterDistanceMin. One definition, two functions: its dynamic initializer 0x1429f7fa0 and its atexit
// destructor 0x142b81c50.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceMin("fCombatCoverEnterDistanceMin", 32.0f);

// @f4 0x1429f8010  shared/formulas/CombatAIFormulas_Settings.cpp:759
// src: PC_PDB_2019 0x1429f8010: fCombatCoverEnterDistanceSpeedMultMax. One definition, two functions: its dynamic initializer 0x1429f8010 and its atexit
// destructor 0x142b81c90.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMax("fCombatCoverEnterDistanceSpeedMultMax", 1.0f);

// @f4 0x1429f8080  shared/formulas/CombatAIFormulas_Settings.cpp:758
// src: PC_PDB_2019 0x1429f8080: fCombatCoverEnterDistanceSpeedMultMin. One definition, two functions: its dynamic initializer 0x1429f8080 and its atexit
// destructor 0x142b81cd0.
SettingT<GameSettingCollection> fCombatCoverEnterDistanceSpeedMultMin("fCombatCoverEnterDistanceSpeedMultMin", 0.33f);

// @f4 0x1429f80f0  shared/formulas/CombatAIFormulas_Settings.cpp:763
// src: PC_PDB_2019 0x1429f80f0: fCombatCoverEnterSprintDistanceMax. One definition, two functions: its dynamic initializer 0x1429f80f0 and its atexit
// destructor 0x142b81d10.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMax("fCombatCoverEnterSprintDistanceMax", 768.0f);

// @f4 0x1429f8160  shared/formulas/CombatAIFormulas_Settings.cpp:762
// src: PC_PDB_2019 0x1429f8160: fCombatCoverEnterSprintDistanceMin. One definition, two functions: its dynamic initializer 0x1429f8160 and its atexit
// destructor 0x142b81d50.
SettingT<GameSettingCollection> fCombatCoverEnterSprintDistanceMin("fCombatCoverEnterSprintDistanceMin", 384.0f);

// @f4 0x1429f81d0  shared/formulas/CombatAIFormulas_Settings.cpp:761
// src: PC_PDB_2019 0x1429f81d0: fCombatCoverEnterTweenTime. One definition, two functions: its dynamic initializer 0x1429f81d0 and its atexit
// destructor 0x142b81d90.
SettingT<GameSettingCollection> fCombatCoverEnterTweenTime("fCombatCoverEnterTweenTime", 0.1f);

// @f4 0x1429f8240  shared/formulas/CombatAIFormulas_Settings.cpp:764
// src: PC_PDB_2019 0x1429f8240: fCombatCoverEnteredCoverRecentlyTime. One definition, two functions: its dynamic initializer 0x1429f8240 and its atexit
// destructor 0x142b81dd0.
SettingT<GameSettingCollection> fCombatCoverEnteredCoverRecentlyTime("fCombatCoverEnteredCoverRecentlyTime", 1.0f);

// @f4 0x1429f82b0  shared/formulas/CombatAIFormulas_Settings.cpp:748
// src: PC_PDB_2019 0x1429f82b0: fCombatCoverFindCoverWalkAngle. One definition, two functions: its dynamic initializer 0x1429f82b0 and its atexit
// destructor 0x142b81e10.
SettingT<GameSettingCollection> fCombatCoverFindCoverWalkAngle("fCombatCoverFindCoverWalkAngle", 135.0f);

// @f4 0x1429f8320  shared/formulas/CombatAIFormulas_Settings.cpp:860
// src: PC_PDB_2019 0x1429f8320: fCombatCoverFlankChanceMax. One definition, two functions: its dynamic initializer 0x1429f8320 and its atexit
// destructor 0x142b81e50.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMax("fCombatCoverFlankChanceMax", 0.33f);

// @f4 0x1429f8390  shared/formulas/CombatAIFormulas_Settings.cpp:859
// src: PC_PDB_2019 0x1429f8390: fCombatCoverFlankChanceMid. One definition, two functions: its dynamic initializer 0x1429f8390 and its atexit
// destructor 0x142b81e90.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMid("fCombatCoverFlankChanceMid", 0.2f);

// @f4 0x1429f8400  shared/formulas/CombatAIFormulas_Settings.cpp:858
// src: PC_PDB_2019 0x1429f8400: fCombatCoverFlankChanceMin. One definition, two functions: its dynamic initializer 0x1429f8400 and its atexit
// destructor 0x142b81ed0.
SettingT<GameSettingCollection> fCombatCoverFlankChanceMin("fCombatCoverFlankChanceMin", 0.05f);

// @f4 0x1429f8470  shared/formulas/CombatAIFormulas_Settings.cpp:861
// src: PC_PDB_2019 0x1429f8470: fCombatCoverFlankInvalidAttackFailedBonus. One definition, two functions: its dynamic initializer 0x1429f8470 and its atexit
// destructor 0x142b81f10.
SettingT<GameSettingCollection> fCombatCoverFlankInvalidAttackFailedBonus("fCombatCoverFlankInvalidAttackFailedBonus", 1.0f);

// @f4 0x1429f8550  shared/formulas/CombatAIFormulas_Settings.cpp:870
// src: PC_PDB_2019 0x1429f8550: fCombatCoverFlankSearchDistance. One definition, two functions: its dynamic initializer 0x1429f8550 and its atexit
// destructor 0x142b81f90.
SettingT<GameSettingCollection> fCombatCoverFlankSearchDistance("fCombatCoverFlankSearchDistance", 8192.0f);

// @f4 0x1429f85c0  shared/formulas/CombatAIFormulas_Settings.cpp:869
// src: PC_PDB_2019 0x1429f85c0: fCombatCoverFlankSearchRadius. One definition, two functions: its dynamic initializer 0x1429f85c0 and its atexit
// destructor 0x142b81fd0.
SettingT<GameSettingCollection> fCombatCoverFlankSearchRadius("fCombatCoverFlankSearchRadius", 6144.0f);

// @f4 0x1429f8630  shared/formulas/CombatAIFormulas_Settings.cpp:863
// src: PC_PDB_2019 0x1429f8630: fCombatCoverFlankTargetAimAngle. One definition, two functions: its dynamic initializer 0x1429f8630 and its atexit
// destructor 0x142b82010.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimAngle("fCombatCoverFlankTargetAimAngle", 30.0f);

// @f4 0x1429f86a0  shared/formulas/CombatAIFormulas_Settings.cpp:864
// src: PC_PDB_2019 0x1429f86a0: fCombatCoverFlankTargetAimCone. One definition, two functions: its dynamic initializer 0x1429f86a0 and its atexit
// destructor 0x142b82050.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimCone("fCombatCoverFlankTargetAimCone", 30.0f);

// @f4 0x1429f8710  shared/formulas/CombatAIFormulas_Settings.cpp:865
// src: PC_PDB_2019 0x1429f8710: fCombatCoverFlankTargetAimConeOffset. One definition, two functions: its dynamic initializer 0x1429f8710 and its atexit
// destructor 0x142b82090.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimConeOffset("fCombatCoverFlankTargetAimConeOffset", 10.0f);

// @f4 0x1429f8780  shared/formulas/CombatAIFormulas_Settings.cpp:866
// src: PC_PDB_2019 0x1429f8780: fCombatCoverFlankTargetAimDelta. One definition, two functions: its dynamic initializer 0x1429f8780 and its atexit
// destructor 0x142b820d0.
SettingT<GameSettingCollection> fCombatCoverFlankTargetAimDelta("fCombatCoverFlankTargetAimDelta", 3.0f);

// @f4 0x1429f88d0  shared/formulas/CombatAIFormulas_Settings.cpp:722
// src: PC_PDB_2019 0x1429f88d0: fCombatCoverGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429f88d0 and its atexit
// destructor 0x142b82190.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangeMult("fCombatCoverGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x1429f8940  shared/formulas/CombatAIFormulas_Settings.cpp:723
// src: PC_PDB_2019 0x1429f8940: fCombatCoverGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429f8940 and its atexit
// destructor 0x142b821d0.
SettingT<GameSettingCollection> fCombatCoverGoalHeuristicOutsideRangePenalty("fCombatCoverGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x1429f89b0  shared/formulas/CombatAIFormulas_Settings.cpp:713
// src: PC_PDB_2019 0x1429f89b0: fCombatCoverLastVisibleLocationDistance. One definition, two functions: its dynamic initializer 0x1429f89b0 and its atexit
// destructor 0x142b82210.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationDistance("fCombatCoverLastVisibleLocationDistance", 128.0f);

// @f4 0x1429f8a20  shared/formulas/CombatAIFormulas_Settings.cpp:712
// src: PC_PDB_2019 0x1429f8a20: fCombatCoverLastVisibleLocationTime. One definition, two functions: its dynamic initializer 0x1429f8a20 and its atexit
// destructor 0x142b82250.
SettingT<GameSettingCollection> fCombatCoverLastVisibleLocationTime("fCombatCoverLastVisibleLocationTime", 7.5f);

// @f4 0x1429f8a90  shared/formulas/CombatAIFormulas_Settings.cpp:693
// src: PC_PDB_2019 0x1429f8a90: fCombatCoverLedgeOffsetDistance. One definition, two functions: its dynamic initializer 0x1429f8a90 and its atexit
// destructor 0x142b82290.
SettingT<GameSettingCollection> fCombatCoverLedgeOffsetDistance("fCombatCoverLedgeOffsetDistance", 128.0f);

// @f4 0x1429f8b00  shared/formulas/CombatAIFormulas_Settings.cpp:695
// src: PC_PDB_2019 0x1429f8b00: fCombatCoverLedgePartialCheckHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b00 and its atexit
// destructor 0x142b822d0.
SettingT<GameSettingCollection> fCombatCoverLedgePartialCheckHeightMult("fCombatCoverLedgePartialCheckHeightMult", 0.8f);

// @f4 0x1429f8b70  shared/formulas/CombatAIFormulas_Settings.cpp:694
// src: PC_PDB_2019 0x1429f8b70: fCombatCoverLedgePartialHeightMult. One definition, two functions: its dynamic initializer 0x1429f8b70 and its atexit
// destructor 0x142b82310.
SettingT<GameSettingCollection> fCombatCoverLedgePartialHeightMult("fCombatCoverLedgePartialHeightMult", 0.5f);

// @f4 0x1429f8be0  shared/formulas/CombatAIFormulas_Settings.cpp:726
// src: PC_PDB_2019 0x1429f8be0: fCombatCoverLocationUpdateActorRadiusMult. One definition, two functions: its dynamic initializer 0x1429f8be0 and its atexit
// destructor 0x142b82350.
SettingT<GameSettingCollection> fCombatCoverLocationUpdateActorRadiusMult("fCombatCoverLocationUpdateActorRadiusMult", 4.0f);

// @f4 0x1429f8c50  shared/formulas/CombatAIFormulas_Settings.cpp:715
// src: PC_PDB_2019 0x1429f8c50: fCombatCoverLowNarrowCoverHeightMult. One definition, two functions: its dynamic initializer 0x1429f8c50 and its atexit
// destructor 0x142b82390.
SettingT<GameSettingCollection> fCombatCoverLowNarrowCoverHeightMult("fCombatCoverLowNarrowCoverHeightMult", 0.875f);

// @f4 0x1429f8cc0  shared/formulas/CombatAIFormulas_Settings.cpp:735
// src: PC_PDB_2019 0x1429f8cc0: fCombatCoverMantleCollisionQueryDistance. One definition, two functions: its dynamic initializer 0x1429f8cc0 and its atexit
// destructor 0x142b823d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryDistance("fCombatMantleCollisionQueryDistance", 64.0f);

// @f4 0x1429f8d30  shared/formulas/CombatAIFormulas_Settings.cpp:730
// src: PC_PDB_2019 0x1429f8d30: fCombatCoverMantleCollisionQueryForwardOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8d30 and its atexit
// destructor 0x142b82410.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCover("fCombatMantleCollisionQueryForwardOffsetCover", 36.0f);

// @f4 0x1429f8da0  shared/formulas/CombatAIFormulas_Settings.cpp:731
// src: PC_PDB_2019 0x1429f8da0: fCombatCoverMantleCollisionQueryForwardOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8da0 and its atexit
// destructor 0x142b82450.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryForwardOffsetCrouch("fCombatMantleCollisionQueryForwardOffsetCrouch", 53.0f);

// @f4 0x1429f8e10  shared/formulas/CombatAIFormulas_Settings.cpp:734
// src: PC_PDB_2019 0x1429f8e10: fCombatCoverMantleCollisionQueryHeight. One definition, two functions: its dynamic initializer 0x1429f8e10 and its atexit
// destructor 0x142b82490.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeight("fCombatMantleCollisionQueryHeight", 96.0f);

// @f4 0x1429f8e80  shared/formulas/CombatAIFormulas_Settings.cpp:738
// src: PC_PDB_2019 0x1429f8e80: fCombatCoverMantleCollisionQueryHeightThreshold. One definition, two functions: its dynamic initializer 0x1429f8e80 and its atexit
// destructor 0x142b824d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHeightThreshold("fCombatMantleCollisionQueryHeightThreshold", 2.0f);

// @f4 0x1429f8ef0  shared/formulas/CombatAIFormulas_Settings.cpp:732
// src: PC_PDB_2019 0x1429f8ef0: fCombatCoverMantleCollisionQueryHorizontalOffsetCover. One definition, two functions: its dynamic initializer 0x1429f8ef0 and its atexit
// destructor 0x142b82510.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCover("fCombatMantleCollisionQueryHorizontalOffsetCover", 15.0f);

// @f4 0x1429f8f60  shared/formulas/CombatAIFormulas_Settings.cpp:733
// src: PC_PDB_2019 0x1429f8f60: fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch. One definition, two functions: its dynamic initializer 0x1429f8f60 and its atexit
// destructor 0x142b82550.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryHorizontalOffsetCrouch("fCombatMantleCollisionQueryHorizontalOffsetCrouch", -6.0f);

// @f4 0x1429f8fd0  shared/formulas/CombatAIFormulas_Settings.cpp:737
// src: PC_PDB_2019 0x1429f8fd0: fCombatCoverMantleCollisionQueryResultOffset. One definition, two functions: its dynamic initializer 0x1429f8fd0 and its atexit
// destructor 0x142b82590.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryResultOffset("fCombatMantleCollisionQueryResultOffset", 5.0f);

// @f4 0x1429f9040  shared/formulas/CombatAIFormulas_Settings.cpp:736
// src: PC_PDB_2019 0x1429f9040: fCombatCoverMantleCollisionQueryTestOffset. One definition, two functions: its dynamic initializer 0x1429f9040 and its atexit
// destructor 0x142b825d0.
SettingT<GameSettingCollection> fCombatCoverMantleCollisionQueryTestOffset("fCombatMantleCollisionQueryTestOffset", 4.0f);

// @f4 0x1429f9120  shared/formulas/CombatAIFormulas_Settings.cpp:728
// src: PC_PDB_2019 0x1429f9120: fCombatCoverMantleHeightDeltaBelow. One definition, two functions: its dynamic initializer 0x1429f9120 and its atexit
// destructor 0x142b82650.
SettingT<GameSettingCollection> fCombatCoverMantleHeightDeltaBelow("fCombatCoverMantleHeightDeltaBelow", 32.0f);

// @f4 0x1429f9190  shared/formulas/CombatAIFormulas_Settings.cpp:706
// src: PC_PDB_2019 0x1429f9190: fCombatCoverMidPointMaxRangeBuffer. One definition, two functions: its dynamic initializer 0x1429f9190 and its atexit
// destructor 0x142b82690.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxRangeBuffer("fCombatCoverMidPointMaxRangeBuffer", 256.0f);

// @f4 0x1429f9200  shared/formulas/CombatAIFormulas_Settings.cpp:707
// src: PC_PDB_2019 0x1429f9200: fCombatCoverMidPointMaxThreatAngle. One definition, two functions: its dynamic initializer 0x1429f9200 and its atexit
// destructor 0x142b826d0.
SettingT<GameSettingCollection> fCombatCoverMidPointMaxThreatAngle("fCombatCoverMidPointMaxThreatAngle", 75.0f);

// @f4 0x1429f9270  shared/formulas/CombatAIFormulas_Settings.cpp:714
// src: PC_PDB_2019 0x1429f9270: fCombatCoverMinHeightMult. One definition, two functions: its dynamic initializer 0x1429f9270 and its atexit
// destructor 0x142b82710.
SettingT<GameSettingCollection> fCombatCoverMinHeightMult("fCombatCoverMinHeightMult", 0.5f);

// @f4 0x1429f92e0  shared/formulas/CombatAIFormulas_Settings.cpp:750
// src: PC_PDB_2019 0x1429f92e0: fCombatCoverMinimumActiveRange. One definition, two functions: its dynamic initializer 0x1429f92e0 and its atexit
// destructor 0x142b82750.
SettingT<GameSettingCollection> fCombatCoverMinimumActiveRange("fCombatCoverMinimumActiveRange", 192.0f);

// @f4 0x1429f9350  shared/formulas/CombatAIFormulas_Settings.cpp:749
// src: PC_PDB_2019 0x1429f9350: fCombatCoverMinimumRange. One definition, two functions: its dynamic initializer 0x1429f9350 and its atexit
// destructor 0x142b82790.
SettingT<GameSettingCollection> fCombatCoverMinimumRange("fCombatCoverMinimumRange", 512.0f);

// @f4 0x1429f9430  shared/formulas/CombatAIFormulas_Settings.cpp:708
// src: PC_PDB_2019 0x1429f9430: fCombatCoverObstacleMovedTime. One definition, two functions: its dynamic initializer 0x1429f9430 and its atexit
// destructor 0x142b82810.
SettingT<GameSettingCollection> fCombatCoverObstacleMovedTime("fCombatCoverObstacleMovedTime", 1.0f);

// @f4 0x1429f94a0  shared/formulas/CombatAIFormulas_Settings.cpp:876
// src: PC_PDB_2019 0x1429f94a0: fCombatCoverPairedRushChanceMax. One definition, two functions: its dynamic initializer 0x1429f94a0 and its atexit
// destructor 0x142b82850.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMax("fCombatCoverPairedRushChanceMax", 1.0f);

// @f4 0x1429f9510  shared/formulas/CombatAIFormulas_Settings.cpp:875
// src: PC_PDB_2019 0x1429f9510: fCombatCoverPairedRushChanceMid. One definition, two functions: its dynamic initializer 0x1429f9510 and its atexit
// destructor 0x142b82890.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMid("fCombatCoverPairedRushChanceMid", 0.75f);

// @f4 0x1429f9580  shared/formulas/CombatAIFormulas_Settings.cpp:874
// src: PC_PDB_2019 0x1429f9580: fCombatCoverPairedRushChanceMin. One definition, two functions: its dynamic initializer 0x1429f9580 and its atexit
// destructor 0x142b828d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushChanceMin("fCombatCoverPairedRushChanceMin", 0.25f);

// @f4 0x1429f95f0  shared/formulas/CombatAIFormulas_Settings.cpp:882
// src: PC_PDB_2019 0x1429f95f0: fCombatCoverPairedRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f95f0 and its atexit
// destructor 0x142b82910.
SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime("fCombatCoverPairedRushCoverSearchDelayTime", 10.0f);

// @f4 0x1429f96d0  shared/formulas/CombatAIFormulas_Settings.cpp:881
// src: PC_PDB_2019 0x1429f96d0: fCombatCoverPairedRushFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429f96d0 and its atexit
// destructor 0x142b82990.
SettingT<GameSettingCollection> fCombatCoverPairedRushFindPartnerDistance("fCombatCoverPairedRushFindPartnerDistance", 768.0f);

// @f4 0x1429f9740  shared/formulas/CombatAIFormulas_Settings.cpp:883
// src: PC_PDB_2019 0x1429f9740: fCombatCoverPairedRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9740 and its atexit
// destructor 0x142b829d0.
SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime("fCombatCoverPairedRushInitialUpdateTime", 2.0f);

// @f4 0x1429f97b0  shared/formulas/CombatAIFormulas_Settings.cpp:884
// src: PC_PDB_2019 0x1429f97b0: fCombatCoverPairedRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f97b0 and its atexit
// destructor 0x142b82a10.
SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime("fCombatCoverPairedRushUpdateTime", 1.0f);

// @f4 0x1429f9820  shared/formulas/CombatAIFormulas_Settings.cpp:878
// src: PC_PDB_2019 0x1429f9820: fCombatCoverPairedRushVisibilityMax. One definition, two functions: its dynamic initializer 0x1429f9820 and its atexit
// destructor 0x142b82a50.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMax("fCombatCoverPairedRushVisibilityMax", 0.5f);

// @f4 0x1429f9890  shared/formulas/CombatAIFormulas_Settings.cpp:877
// src: PC_PDB_2019 0x1429f9890: fCombatCoverPairedRushVisibilityMin. One definition, two functions: its dynamic initializer 0x1429f9890 and its atexit
// destructor 0x142b82a90.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMin("fCombatCoverPairedRushVisibilityMin", 0.1f);

// @f4 0x1429f9900  shared/formulas/CombatAIFormulas_Settings.cpp:880
// src: PC_PDB_2019 0x1429f9900: fCombatCoverPairedRushVisibilityMultMax. One definition, two functions: its dynamic initializer 0x1429f9900 and its atexit
// destructor 0x142b82ad0.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMax("fCombatCoverPairedRushVisibilityMultMax", 1.0f);

// @f4 0x1429f9970  shared/formulas/CombatAIFormulas_Settings.cpp:879
// src: PC_PDB_2019 0x1429f9970: fCombatCoverPairedRushVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429f9970 and its atexit
// destructor 0x142b82b10.
SettingT<GameSettingCollection> fCombatCoverPairedRushVisibilityMultMin("fCombatCoverPairedRushVisibilityMultMin", 0.0f);

// @f4 0x1429f99e0  shared/formulas/CombatAIFormulas_Settings.cpp:741
// src: PC_PDB_2019 0x1429f99e0: fCombatCoverRangeMultMax. One definition, two functions: its dynamic initializer 0x1429f99e0 and its atexit
// destructor 0x142b82b50.
SettingT<GameSettingCollection> fCombatCoverRangeMultMax("fCombatCoverRangeMultMax", 1.25f);

// @f4 0x1429f9a50  shared/formulas/CombatAIFormulas_Settings.cpp:740
// src: PC_PDB_2019 0x1429f9a50: fCombatCoverRangeMultMin. One definition, two functions: its dynamic initializer 0x1429f9a50 and its atexit
// destructor 0x142b82b90.
SettingT<GameSettingCollection> fCombatCoverRangeMultMin("fCombatCoverRangeMultMin", 1.0f);

// @f4 0x1429f9ac0  shared/formulas/CombatAIFormulas_Settings.cpp:743
// src: PC_PDB_2019 0x1429f9ac0: fCombatCoverRangeOffsetMax. One definition, two functions: its dynamic initializer 0x1429f9ac0 and its atexit
// destructor 0x142b82bd0.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMax("fCombatCoverRangeOffsetMax", 512.0f);

// @f4 0x1429f9b30  shared/formulas/CombatAIFormulas_Settings.cpp:742
// src: PC_PDB_2019 0x1429f9b30: fCombatCoverRangeOffsetMin. One definition, two functions: its dynamic initializer 0x1429f9b30 and its atexit
// destructor 0x142b82c10.
SettingT<GameSettingCollection> fCombatCoverRangeOffsetMin("fCombatCoverRangeOffsetMin", 0.0f);

// @f4 0x1429f9ba0  shared/formulas/CombatAIFormulas_Settings.cpp:818
// src: PC_PDB_2019 0x1429f9ba0: fCombatCoverRangeOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x1429f9ba0 and its atexit
// destructor 0x142b82c50.
SettingT<GameSettingCollection> fCombatCoverRangeOptimalRangeOffset("fCombatCoverRangeOptimalRangeOffset", 256.0f);

// @f4 0x1429f9c10  shared/formulas/CombatAIFormulas_Settings.cpp:820
// src: PC_PDB_2019 0x1429f9c10: fCombatCoverRangeTargetDistanceMax. One definition, two functions: its dynamic initializer 0x1429f9c10 and its atexit
// destructor 0x142b82c90.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMax("fCombatCoverRangeTargetDistanceMax", 2048.0f);

// @f4 0x1429f9c80  shared/formulas/CombatAIFormulas_Settings.cpp:819
// src: PC_PDB_2019 0x1429f9c80: fCombatCoverRangeTargetDistanceMin. One definition, two functions: its dynamic initializer 0x1429f9c80 and its atexit
// destructor 0x142b82cd0.
SettingT<GameSettingCollection> fCombatCoverRangeTargetDistanceMin("fCombatCoverRangeTargetDistanceMin", 1024.0f);

// @f4 0x1429f9cf0  shared/formulas/CombatAIFormulas_Settings.cpp:690
// src: PC_PDB_2019 0x1429f9cf0: fCombatCoverReservationRadius. One definition, two functions: its dynamic initializer 0x1429f9cf0 and its atexit
// destructor 0x142b82d10.
SettingT<GameSettingCollection> fCombatCoverReservationRadius("fCombatCoverReservationRadius", 24.0f);

// @f4 0x1429f9d60  shared/formulas/CombatAIFormulas_Settings.cpp:857
// src: PC_PDB_2019 0x1429f9d60: fCombatCoverRushCoverSearchDelayTime. One definition, two functions: its dynamic initializer 0x1429f9d60 and its atexit
// destructor 0x142b82d50.
SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime("fCombatCoverRushCoverSearchDelayTime", 10.0f);

// @f4 0x1429f9dd0  shared/formulas/CombatAIFormulas_Settings.cpp:855
// src: PC_PDB_2019 0x1429f9dd0: fCombatCoverRushInitialUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9dd0 and its atexit
// destructor 0x142b82d90.
SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime("fCombatCoverRushInitialUpdateTime", 1.0f);

// @f4 0x1429f9e40  shared/formulas/CombatAIFormulas_Settings.cpp:853
// src: PC_PDB_2019 0x1429f9e40: fCombatCoverRushMinAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429f9e40 and its atexit
// destructor 0x142b82dd0.
SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance("fCombatCoverRushMinAdvanceDistance", 256.0f);

// @f4 0x1429f9eb0  shared/formulas/CombatAIFormulas_Settings.cpp:852
// src: PC_PDB_2019 0x1429f9eb0: fCombatCoverRushOptimalRangeMult. One definition, two functions: its dynamic initializer 0x1429f9eb0 and its atexit
// destructor 0x142b82e10.
SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult("fCombatCoverRushOptimalRangeMult", 1.25f);

// @f4 0x1429f9f20  shared/formulas/CombatAIFormulas_Settings.cpp:854
// src: PC_PDB_2019 0x1429f9f20: fCombatCoverRushSearchDistance. One definition, two functions: its dynamic initializer 0x1429f9f20 and its atexit
// destructor 0x142b82e50.
SettingT<GameSettingCollection> fCombatCoverRushSearchDistance("fCombatCoverRushSearchDistance", 1024.0f);

// @f4 0x1429f9f90  shared/formulas/CombatAIFormulas_Settings.cpp:856
// src: PC_PDB_2019 0x1429f9f90: fCombatCoverRushUpdateTime. One definition, two functions: its dynamic initializer 0x1429f9f90 and its atexit
// destructor 0x142b82e90.
SettingT<GameSettingCollection> fCombatCoverRushUpdateTime("fCombatCoverRushUpdateTime", 0.25f);

// @f4 0x1429fa000  shared/formulas/CombatAIFormulas_Settings.cpp:711
// src: PC_PDB_2019 0x1429fa000: fCombatCoverSearchCheckAngleOffset. One definition, two functions: its dynamic initializer 0x1429fa000 and its atexit
// destructor 0x142b82ed0.
SettingT<GameSettingCollection> fCombatCoverSearchCheckAngleOffset("fCombatCoverSearchCheckAngleOffset", 5.0f);

// @f4 0x1429fa070  shared/formulas/CombatAIFormulas_Settings.cpp:753
// src: PC_PDB_2019 0x1429fa070: fCombatCoverSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fa070 and its atexit
// destructor 0x142b82f10.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMax("fCombatCoverSearchDistanceMax", 4096.0f);

// @f4 0x1429fa0e0  shared/formulas/CombatAIFormulas_Settings.cpp:752
// src: PC_PDB_2019 0x1429fa0e0: fCombatCoverSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa0e0 and its atexit
// destructor 0x142b82f50.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMin("fCombatCoverSearchDistanceMin", 128.0f);

// @f4 0x1429fa150  shared/formulas/CombatAIFormulas_Settings.cpp:754
// src: PC_PDB_2019 0x1429fa150: fCombatCoverSearchDistanceMult. One definition, two functions: its dynamic initializer 0x1429fa150 and its atexit
// destructor 0x142b82f90.
SettingT<GameSettingCollection> fCombatCoverSearchDistanceMult("fCombatCoverSearchDistanceMult", 1.5f);

// @f4 0x1429fa1c0  shared/formulas/CombatAIFormulas_Settings.cpp:809
// src: PC_PDB_2019 0x1429fa1c0: fCombatCoverSearchFailedDelayMax. One definition, two functions: its dynamic initializer 0x1429fa1c0 and its atexit
// destructor 0x142b82fd0.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMax("fCombatCoverSearchFailedDelayMax", 2.5f);

// @f4 0x1429fa230  shared/formulas/CombatAIFormulas_Settings.cpp:808
// src: PC_PDB_2019 0x1429fa230: fCombatCoverSearchFailedDelayMin. One definition, two functions: its dynamic initializer 0x1429fa230 and its atexit
// destructor 0x142b83010.
SettingT<GameSettingCollection> fCombatCoverSearchFailedDelayMin("fCombatCoverSearchFailedDelayMin", 1.0f);

// @f4 0x1429fa2a0  shared/formulas/CombatAIFormulas_Settings.cpp:812
// src: PC_PDB_2019 0x1429fa2a0: fCombatCoverSearchTargetNearDelay. One definition, two functions: its dynamic initializer 0x1429fa2a0 and its atexit
// destructor 0x142b83050.
SettingT<GameSettingCollection> fCombatCoverSearchTargetNearDelay("fCombatCoverSearchTargetNearDelay", 10.0f);

// @f4 0x1429fa3f0  shared/formulas/CombatAIFormulas_Settings.cpp:710
// src: PC_PDB_2019 0x1429fa3f0: fCombatCoverSecondaryThreatLastSeenTime. One definition, two functions: its dynamic initializer 0x1429fa3f0 and its atexit
// destructor 0x142b83110.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatLastSeenTime("fCombatCoverSecondaryThreatLastSeenTime", 5.0f);

// @f4 0x1429fa460  shared/formulas/CombatAIFormulas_Settings.cpp:709
// src: PC_PDB_2019 0x1429fa460: fCombatCoverSecondaryThreatMinDistance. One definition, two functions: its dynamic initializer 0x1429fa460 and its atexit
// destructor 0x142b83150.
SettingT<GameSettingCollection> fCombatCoverSecondaryThreatMinDistance("fCombatCoverSecondaryThreatMinDistance", 512.0f);

// @f4 0x1429fa540  shared/formulas/CombatAIFormulas_Settings.cpp:896
// src: PC_PDB_2019 0x1429fa540: fCombatCoverShuffleDistanceMin. One definition, two functions: its dynamic initializer 0x1429fa540 and its atexit
// destructor 0x142b831d0.
SettingT<GameSettingCollection> fCombatCoverShuffleDistanceMin("fCombatCoverShuffleDistanceMin", 2.0f);

// @f4 0x1429fa7e0  shared/formulas/CombatAIFormulas_Settings.cpp:895
// src: PC_PDB_2019 0x1429fa7e0: fCombatCoverSuppressiveFireSuppressorWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fa7e0 and its atexit
// destructor 0x142b83350.
SettingT<GameSettingCollection> fCombatCoverSuppressiveFireSuppressorWaitTimeMax("fCombatCoverSuppressiveFireSuppressorWaitTimeMax", 1.0f);

// @f4 0x1429fabd0  shared/formulas/CombatAIFormulas_Settings.cpp:770
// src: PC_PDB_2019 0x1429fabd0: fCombatCoverWaitTimeAttackFailed. One definition, two functions: its dynamic initializer 0x1429fabd0 and its atexit
// destructor 0x142b83590.
SettingT<GameSettingCollection> fCombatCoverWaitTimeAttackFailed("fCombatCoverWaitTimeAttackFailed", 2.0f);

// @f4 0x1429facb0  shared/formulas/CombatAIFormulas_Settings.cpp:766
// src: PC_PDB_2019 0x1429facb0: fCombatCoverWaitTimeMid. One definition, two functions: its dynamic initializer 0x1429facb0 and its atexit
// destructor 0x142b83610.
SettingT<GameSettingCollection> fCombatCoverWaitTimeMid("fCombatCoverWaitTimeMid", 3.5f);

// @f4 0x1429fad90  shared/formulas/CombatAIFormulas_Settings.cpp:771
// src: PC_PDB_2019 0x1429fad90: fCombatCoverWaitTimeShort. One definition, two functions: its dynamic initializer 0x1429fad90 and its atexit
// destructor 0x142b83690.
SettingT<GameSettingCollection> fCombatCoverWaitTimeShort("fCombatCoverWaitTimeShort", 0.5f);

// @f4 0x1429fb110  shared/formulas/CombatAIFormulas_Settings.cpp:942
// src: PC_PDB_2019 0x1429fb110: fCombatCoveredPathCheckCoverLocationMinRange. One definition, two functions: its dynamic initializer 0x1429fb110 and its atexit
// destructor 0x142b83890.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationMinRange("fCombatCoveredPathCheckCoverLocationMinRange", 384.0f);

// @f4 0x1429fb180  shared/formulas/CombatAIFormulas_Settings.cpp:941
// src: PC_PDB_2019 0x1429fb180: fCombatCoveredPathCheckCoverLocationTime. One definition, two functions: its dynamic initializer 0x1429fb180 and its atexit
// destructor 0x142b838d0.
SettingT<GameSettingCollection> fCombatCoveredPathCheckCoverLocationTime("fCombatCoveredPathCheckCoverLocationTime", 0.25f);

// @f4 0x1429fb1f0  shared/formulas/CombatAIFormulas_Settings.cpp:904
// src: PC_PDB_2019 0x1429fb1f0: fCombatCoveredPathCoverSearchRadius. One definition, two functions: its dynamic initializer 0x1429fb1f0 and its atexit
// destructor 0x142b83910.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadius("fCombatCoveredPathCoverSearchRadius", 512.0f);

// @f4 0x1429fb260  shared/formulas/CombatAIFormulas_Settings.cpp:907
// src: PC_PDB_2019 0x1429fb260: fCombatCoveredPathCoverSearchRadiusEnd. One definition, two functions: its dynamic initializer 0x1429fb260 and its atexit
// destructor 0x142b83950.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusEnd("fCombatCoveredPathCoverSearchRadiusEnd", 128.0f);

// @f4 0x1429fb2d0  shared/formulas/CombatAIFormulas_Settings.cpp:906
// src: PC_PDB_2019 0x1429fb2d0: fCombatCoveredPathCoverSearchRadiusStartMax. One definition, two functions: its dynamic initializer 0x1429fb2d0 and its atexit
// destructor 0x142b83990.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMax("fCombatCoveredPathCoverSearchRadiusStartMax", 128.0f);

// @f4 0x1429fb340  shared/formulas/CombatAIFormulas_Settings.cpp:905
// src: PC_PDB_2019 0x1429fb340: fCombatCoveredPathCoverSearchRadiusStartMin. One definition, two functions: its dynamic initializer 0x1429fb340 and its atexit
// destructor 0x142b839d0.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusStartMin("fCombatCoveredPathCoverSearchRadiusStartMin", 32.0f);

// @f4 0x1429fb3b0  shared/formulas/CombatAIFormulas_Settings.cpp:908
// src: PC_PDB_2019 0x1429fb3b0: fCombatCoveredPathCoverSearchRadiusTaperDistance. One definition, two functions: its dynamic initializer 0x1429fb3b0 and its atexit
// destructor 0x142b83a10.
SettingT<GameSettingCollection> fCombatCoveredPathCoverSearchRadiusTaperDistance("fCombatCoveredPathCoverSearchRadiusTaperDistance", 768.0f);

// @f4 0x1429fb420  shared/formulas/CombatAIFormulas_Settings.cpp:910
// src: PC_PDB_2019 0x1429fb420: fCombatCoveredPathInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb420 and its atexit
// destructor 0x142b83a50.
SettingT<GameSettingCollection> fCombatCoveredPathInitialAdvanceDistance("fCombatCoveredPathInitialAdvanceDistance", 192.0f);

// @f4 0x1429fb490  shared/formulas/CombatAIFormulas_Settings.cpp:924
// src: PC_PDB_2019 0x1429fb490: fCombatCoveredPathInvestigateAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb490 and its atexit
// destructor 0x142b83a90.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateAdvanceDistance("fCombatCoveredPathInvestigateAdvanceDistance", 512.0f);

// @f4 0x1429fb500  shared/formulas/CombatAIFormulas_Settings.cpp:923
// src: PC_PDB_2019 0x1429fb500: fCombatCoveredPathInvestigateInitialAdvanceDistance. One definition, two functions: its dynamic initializer 0x1429fb500 and its atexit
// destructor 0x142b83ad0.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateInitialAdvanceDistance("fCombatCoveredPathInvestigateInitialAdvanceDistance", 384.0f);

// @f4 0x1429fb570  shared/formulas/CombatAIFormulas_Settings.cpp:925
// src: PC_PDB_2019 0x1429fb570: fCombatCoveredPathInvestigateStopDistance. One definition, two functions: its dynamic initializer 0x1429fb570 and its atexit
// destructor 0x142b83b10.
SettingT<GameSettingCollection> fCombatCoveredPathInvestigateStopDistance("fCombatCoveredPathInvestigateStopDistance", 64.0f);

// @f4 0x1429fb5e0  shared/formulas/CombatAIFormulas_Settings.cpp:917
// src: PC_PDB_2019 0x1429fb5e0: fCombatCoveredPathMinRange. One definition, two functions: its dynamic initializer 0x1429fb5e0 and its atexit
// destructor 0x142b83b50.
SettingT<GameSettingCollection> fCombatCoveredPathMinRange("fCombatCoveredPathMinRange", 1024.0f);

// @f4 0x1429fb650  shared/formulas/CombatAIFormulas_Settings.cpp:909
// src: PC_PDB_2019 0x1429fb650: fCombatCoveredPathPathSearchRadiusOffset. One definition, two functions: its dynamic initializer 0x1429fb650 and its atexit
// destructor 0x142b83b90.
SettingT<GameSettingCollection> fCombatCoveredPathPathSearchRadiusOffset("fCombatCoveredPathPathSearchRadiusOffset", 128.0f);

// @f4 0x1429fb6c0  shared/formulas/CombatAIFormulas_Settings.cpp:939
// src: PC_PDB_2019 0x1429fb6c0: fCombatCoveredPathPeekTime. One definition, two functions: its dynamic initializer 0x1429fb6c0 and its atexit
// destructor 0x142b83bd0.
SettingT<GameSettingCollection> fCombatCoveredPathPeekTime("fCombatCoveredPathPeekTime", 2.0f);

// @f4 0x1429fb730  shared/formulas/CombatAIFormulas_Settings.cpp:938
// src: PC_PDB_2019 0x1429fb730: fCombatCoveredPathPeekWaitTime. One definition, two functions: its dynamic initializer 0x1429fb730 and its atexit
// destructor 0x142b83c10.
SettingT<GameSettingCollection> fCombatCoveredPathPeekWaitTime("fCombatCoveredPathPeekWaitTime", 0.0f);

// @f4 0x1429fb7a0  shared/formulas/CombatAIFormulas_Settings.cpp:915
// src: PC_PDB_2019 0x1429fb7a0: fCombatCoveredPathSearchEndDistance. One definition, two functions: its dynamic initializer 0x1429fb7a0 and its atexit
// destructor 0x142b83c50.
SettingT<GameSettingCollection> fCombatCoveredPathSearchEndDistance("fCombatCoveredPathSearchEndDistance", 64.0f);

// @f4 0x1429fb810  shared/formulas/CombatAIFormulas_Settings.cpp:916
// src: PC_PDB_2019 0x1429fb810: fCombatCoveredPathSearchMinDistance. One definition, two functions: its dynamic initializer 0x1429fb810 and its atexit
// destructor 0x142b83c90.
SettingT<GameSettingCollection> fCombatCoveredPathSearchMinDistance("fCombatCoveredPathSearchMinDistance", 32.0f);

// @f4 0x1429fb880  shared/formulas/CombatAIFormulas_Settings.cpp:914
// src: PC_PDB_2019 0x1429fb880: fCombatCoveredPathSearchStartDistance. One definition, two functions: its dynamic initializer 0x1429fb880 and its atexit
// destructor 0x142b83cd0.
SettingT<GameSettingCollection> fCombatCoveredPathSearchStartDistance("fCombatCoveredPathSearchStartDistance", 128.0f);

// @f4 0x1429fb8f0  shared/formulas/CombatAIFormulas_Settings.cpp:912
// src: PC_PDB_2019 0x1429fb8f0: fCombatCoveredPathStopDistance. One definition, two functions: its dynamic initializer 0x1429fb8f0 and its atexit
// destructor 0x142b83d10.
SettingT<GameSettingCollection> fCombatCoveredPathStopDistance("fCombatCoveredPathStopDistance", 256.0f);

// @f4 0x1429fb960  shared/formulas/CombatAIFormulas_Settings.cpp:913
// src: PC_PDB_2019 0x1429fb960: fCombatCoveredPathStopUnknownDistance. One definition, two functions: its dynamic initializer 0x1429fb960 and its atexit
// destructor 0x142b83d50.
SettingT<GameSettingCollection> fCombatCoveredPathStopUnknownDistance("fCombatCoveredPathStopUnknownDistance", 128.0f);

// @f4 0x1429fb9d0  shared/formulas/CombatAIFormulas_Settings.cpp:935
// src: PC_PDB_2019 0x1429fb9d0: fCombatCoveredPathSuppressiveFireScoreThreatDistance. One definition, two functions: its dynamic initializer 0x1429fb9d0 and its atexit
// destructor 0x142b83d90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireScoreThreatDistance("fCombatCoveredPathSuppressiveFireScoreThreatDistance", 8192.0f);

// @f4 0x1429fba40  shared/formulas/CombatAIFormulas_Settings.cpp:934
// src: PC_PDB_2019 0x1429fba40: fCombatCoveredPathSuppressiveFireSuppressorAimAngle. One definition, two functions: its dynamic initializer 0x1429fba40 and its atexit
// destructor 0x142b83dd0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorAimAngle("fCombatCoveredPathSuppressiveFireSuppressorAimAngle", 30.0f);

// @f4 0x1429fbab0  shared/formulas/CombatAIFormulas_Settings.cpp:931
// src: PC_PDB_2019 0x1429fbab0: fCombatCoveredPathSuppressiveFireSuppressorDistance. One definition, two functions: its dynamic initializer 0x1429fbab0 and its atexit
// destructor 0x142b83e10.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorDistance("fCombatCoveredPathSuppressiveFireSuppressorDistance", 1024.0f);

// @f4 0x1429fbb20  shared/formulas/CombatAIFormulas_Settings.cpp:933
// src: PC_PDB_2019 0x1429fbb20: fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle. One definition, two functions: its dynamic initializer 0x1429fbb20 and its atexit
// destructor 0x142b83e50.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle("fCombatCoveredPathSuppressiveFireSuppressorHeadingAngle", 45.0f);

// @f4 0x1429fbb90  shared/formulas/CombatAIFormulas_Settings.cpp:932
// src: PC_PDB_2019 0x1429fbb90: fCombatCoveredPathSuppressiveFireSuppressorTimeLimit. One definition, two functions: its dynamic initializer 0x1429fbb90 and its atexit
// destructor 0x142b83e90.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireSuppressorTimeLimit("fCombatCoveredPathSuppressiveFireSuppressorTimeLimit", 5.0f);

// @f4 0x1429fbc00  shared/formulas/CombatAIFormulas_Settings.cpp:930
// src: PC_PDB_2019 0x1429fbc00: fCombatCoveredPathSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x1429fbc00 and its atexit
// destructor 0x142b83ed0.
SettingT<GameSettingCollection> fCombatCoveredPathSuppressiveFireThreatDistance("fCombatCoveredPathSuppressiveFireThreatDistance", 1024.0f);

// @f4 0x1429fbc70  shared/formulas/CombatAIFormulas_Settings.cpp:920
// src: PC_PDB_2019 0x1429fbc70: fCombatCoveredPathThreatLocationAngleThreshold. One definition, two functions: its dynamic initializer 0x1429fbc70 and its atexit
// destructor 0x142b83f10.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationAngleThreshold("fCombatCoveredPathThreatLocationAngleThreshold", 30.0f);

// @f4 0x1429fbce0  shared/formulas/CombatAIFormulas_Settings.cpp:919
// src: PC_PDB_2019 0x1429fbce0: fCombatCoveredPathThreatLocationOffsetMax. One definition, two functions: its dynamic initializer 0x1429fbce0 and its atexit
// destructor 0x142b83f50.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMax("fCombatCoveredPathThreatLocationOffsetMax", 1024.0f);

// @f4 0x1429fbd50  shared/formulas/CombatAIFormulas_Settings.cpp:918
// src: PC_PDB_2019 0x1429fbd50: fCombatCoveredPathThreatLocationOffsetMin. One definition, two functions: its dynamic initializer 0x1429fbd50 and its atexit
// destructor 0x142b83f90.
SettingT<GameSettingCollection> fCombatCoveredPathThreatLocationOffsetMin("fCombatCoveredPathThreatLocationOffsetMin", 64.0f);

// @f4 0x1429fbdc0  shared/formulas/CombatAIFormulas_Settings.cpp:928
// src: PC_PDB_2019 0x1429fbdc0: fCombatCoveredPathUpdatePathDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbdc0 and its atexit
// destructor 0x142b83fd0.
SettingT<GameSettingCollection> fCombatCoveredPathUpdatePathDistanceThreshold("fCombatCoveredPathUpdatePathDistanceThreshold", 1536.0f);

// @f4 0x1429fbe30  shared/formulas/CombatAIFormulas_Settings.cpp:929
// src: PC_PDB_2019 0x1429fbe30: fCombatCoveredPathUpdateStartDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fbe30 and its atexit
// destructor 0x142b84010.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateStartDistanceThreshold("fCombatCoveredPathUpdateStartDistanceThreshold", 32.0f);

// @f4 0x1429fbea0  shared/formulas/CombatAIFormulas_Settings.cpp:940
// src: PC_PDB_2019 0x1429fbea0: fCombatCoveredPathUpdateTime. One definition, two functions: its dynamic initializer 0x1429fbea0 and its atexit
// destructor 0x142b84050.
SettingT<GameSettingCollection> fCombatCoveredPathUpdateTime("fCombatCoveredPathUpdateTime", 0.25f);

// @f4 0x1429fbf10  shared/formulas/CombatAIFormulas_Settings.cpp:937
// src: PC_PDB_2019 0x1429fbf10: fCombatCoveredPathWaitTime. One definition, two functions: its dynamic initializer 0x1429fbf10 and its atexit
// destructor 0x142b84090.
SettingT<GameSettingCollection> fCombatCoveredPathWaitTime("fCombatCoveredPathWaitTime", 1.0f);

// @f4 0x1429fbf80  shared/formulas/CombatAIFormulas_Settings.cpp:445
// src: PC_PDB_2019 0x1429fbf80: fCombatCrouchChanceMax. One definition, two functions: its dynamic initializer 0x1429fbf80 and its atexit
// destructor 0x142b840d0.
SettingT<GameSettingCollection> fCombatCrouchChanceMax("fCombatCrouchChanceMax", 1.0f);

// @f4 0x1429fbff0  shared/formulas/CombatAIFormulas_Settings.cpp:444
// src: PC_PDB_2019 0x1429fbff0: fCombatCrouchChanceMin. One definition, two functions: its dynamic initializer 0x1429fbff0 and its atexit
// destructor 0x142b84110.
SettingT<GameSettingCollection> fCombatCrouchChanceMin("fCombatCrouchChanceMin", 0.0f);

// @f4 0x1429fc060  shared/formulas/CombatAIFormulas_Settings.cpp:450
// src: PC_PDB_2019 0x1429fc060: fCombatCrouchDelayTime. One definition, two functions: its dynamic initializer 0x1429fc060 and its atexit
// destructor 0x142b84150.
SettingT<GameSettingCollection> fCombatCrouchDelayTime("fCombatCrouchDelayTime", 5.0f);

// @f4 0x1429fc0d0  shared/formulas/CombatAIFormulas_Settings.cpp:449
// src: PC_PDB_2019 0x1429fc0d0: fCombatCrouchMinTargetDistance. One definition, two functions: its dynamic initializer 0x1429fc0d0 and its atexit
// destructor 0x142b84190.
SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance("fCombatCrouchMinTargetDistance", 256.0f);

// @f4 0x1429fc140  shared/formulas/CombatAIFormulas_Settings.cpp:446
// src: PC_PDB_2019 0x1429fc140: fCombatCrouchSneakBonus. One definition, two functions: its dynamic initializer 0x1429fc140 and its atexit
// destructor 0x142b841d0.
SettingT<GameSettingCollection> fCombatCrouchSneakBonus("fCombatCrouchSneakBonus", 2.0f);

// @f4 0x1429fc1b0  shared/formulas/CombatAIFormulas_Settings.cpp:448
// src: PC_PDB_2019 0x1429fc1b0: fCombatCrouchTimeMax. One definition, two functions: its dynamic initializer 0x1429fc1b0 and its atexit
// destructor 0x142b84210.
SettingT<GameSettingCollection> fCombatCrouchTimeMax("fCombatCrouchTimeMax", 6.0f);

// @f4 0x1429fc290  shared/formulas/CombatAIFormulas_Settings.cpp:1391
// src: PC_PDB_2019 0x1429fc290: fCombatDetectionAttackDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc290 and its atexit
// destructor 0x142b84290.
SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold("fCombatDetectionAttackDuplicateDistanceThreshold", 192.0f);

// @f4 0x1429fc370  shared/formulas/CombatAIFormulas_Settings.cpp:1393
// src: PC_PDB_2019 0x1429fc370: fCombatDetectionAttackLocationConfirmedOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc370 and its atexit
// destructor 0x142b84310.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMax("fCombatDetectionAttackLocationConfirmedOffsetMax", 64.0f);

// @f4 0x1429fc3e0  shared/formulas/CombatAIFormulas_Settings.cpp:1392
// src: PC_PDB_2019 0x1429fc3e0: fCombatDetectionAttackLocationConfirmedOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc3e0 and its atexit
// destructor 0x142b84350.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationConfirmedOffsetMin("fCombatDetectionAttackLocationConfirmedOffsetMin", 16.0f);

// @f4 0x1429fc450  shared/formulas/CombatAIFormulas_Settings.cpp:1397
// src: PC_PDB_2019 0x1429fc450: fCombatDetectionAttackLocationSoundOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc450 and its atexit
// destructor 0x142b84390.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMax("fCombatDetectionAttackLocationSoundOffsetMax", 192.0f);

// @f4 0x1429fc4c0  shared/formulas/CombatAIFormulas_Settings.cpp:1396
// src: PC_PDB_2019 0x1429fc4c0: fCombatDetectionAttackLocationSoundOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc4c0 and its atexit
// destructor 0x142b843d0.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationSoundOffsetMin("fCombatDetectionAttackLocationSoundOffsetMin", 96.0f);

// @f4 0x1429fc530  shared/formulas/CombatAIFormulas_Settings.cpp:1395
// src: PC_PDB_2019 0x1429fc530: fCombatDetectionAttackLocationVisualOffsetMax. One definition, two functions: its dynamic initializer 0x1429fc530 and its atexit
// destructor 0x142b84410.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMax("fCombatDetectionAttackLocationVisualOffsetMax", 128.0f);

// @f4 0x1429fc5a0  shared/formulas/CombatAIFormulas_Settings.cpp:1394
// src: PC_PDB_2019 0x1429fc5a0: fCombatDetectionAttackLocationVisualOffsetMin. One definition, two functions: its dynamic initializer 0x1429fc5a0 and its atexit
// destructor 0x142b84450.
SettingT<GameSettingCollection> fCombatDetectionAttackLocationVisualOffsetMin("fCombatDetectionAttackLocationVisualOffsetMin", 64.0f);

// @f4 0x1429fc610  shared/formulas/CombatAIFormulas_Settings.cpp:1386
// src: PC_PDB_2019 0x1429fc610: fCombatDetectionConfirmedAttackTime. One definition, two functions: its dynamic initializer 0x1429fc610 and its atexit
// destructor 0x142b84490.
SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime("fCombatDetectionConfirmedAttackTime", 3.0f);

// @f4 0x1429fc680  shared/formulas/CombatAIFormulas_Settings.cpp:1399
// src: PC_PDB_2019 0x1429fc680: fCombatDetectionEventDuplicateDistanceThreshold. One definition, two functions: its dynamic initializer 0x1429fc680 and its atexit
// destructor 0x142b844d0.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold("fCombatDetectionEventDuplicateDistanceThreshold", 64.0f);

// @f4 0x1429fc6f0  shared/formulas/CombatAIFormulas_Settings.cpp:1398
// src: PC_PDB_2019 0x1429fc6f0: fCombatDetectionEventDuplicateTimeThreshold. One definition, two functions: its dynamic initializer 0x1429fc6f0 and its atexit
// destructor 0x142b84510.
SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold("fCombatDetectionEventDuplicateTimeThreshold", 3.0f);

// @f4 0x1429fc760  shared/formulas/CombatAIFormulas_Settings.cpp:1379
// src: PC_PDB_2019 0x1429fc760: fCombatDetectionFleeingLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fc760 and its atexit
// destructor 0x142b84550.
SettingT<GameSettingCollection> fCombatDetectionFleeingLostRemoveTime("fCombatDetectionFleeingLostRemoveTime", 30.0f);

// @f4 0x1429fc7d0  shared/formulas/CombatAIFormulas_Settings.cpp:1376
// src: PC_PDB_2019 0x1429fc7d0: fCombatDetectionKnownDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fc7d0 and its atexit
// destructor 0x142b84590.
SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit("fCombatDetectionKnownDistanceLimit", 768.0f);

// @f4 0x1429fc840  shared/formulas/CombatAIFormulas_Settings.cpp:1375
// src: PC_PDB_2019 0x1429fc840: fCombatDetectionKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fc840 and its atexit
// destructor 0x142b845d0.
SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit("fCombatDetectionKnownTimeLimit", 10.0f);

// @f4 0x1429fc8b0  shared/formulas/CombatAIFormulas_Settings.cpp:1378
// src: PC_PDB_2019 0x1429fc8b0: fCombatDetectionLostCheckKnownDistance. One definition, two functions: its dynamic initializer 0x1429fc8b0 and its atexit
// destructor 0x142b84610.
SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance("fCombatDetectionLostCheckKnownDistance", 256.0f);

// @f4 0x1429fc920  shared/formulas/CombatAIFormulas_Settings.cpp:1382
// src: PC_PDB_2019 0x1429fc920: fCombatDetectionLostRemoveDistance. One definition, two functions: its dynamic initializer 0x1429fc920 and its atexit
// destructor 0x142b84650.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistance("fCombatDetectionLostRemoveDistance", 4096.0f);

// @f4 0x1429fc990  shared/formulas/CombatAIFormulas_Settings.cpp:1381
// src: PC_PDB_2019 0x1429fc990: fCombatDetectionLostRemoveDistanceTime. One definition, two functions: its dynamic initializer 0x1429fc990 and its atexit
// destructor 0x142b84690.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveDistanceTime("fCombatDetectionLostRemoveDistanceTime", 60.0f);

// @f4 0x1429fca00  shared/formulas/CombatAIFormulas_Settings.cpp:1380
// src: PC_PDB_2019 0x1429fca00: fCombatDetectionLostRemoveTime. One definition, two functions: its dynamic initializer 0x1429fca00 and its atexit
// destructor 0x142b846d0.
SettingT<GameSettingCollection> fCombatDetectionLostRemoveTime("fCombatDetectionLostRemoveTime", 30.0f);

// @f4 0x1429fca70  shared/formulas/CombatAIFormulas_Settings.cpp:1377
// src: PC_PDB_2019 0x1429fca70: fCombatDetectionLostTimeLimit. One definition, two functions: its dynamic initializer 0x1429fca70 and its atexit
// destructor 0x142b84710.
SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit("fCombatDetectionLostTimeLimit", 10.0f);

// @f4 0x1429fcae0  shared/formulas/CombatAIFormulas_Settings.cpp:1387
// src: PC_PDB_2019 0x1429fcae0: fCombatDetectionLowDetectionDistance. One definition, two functions: its dynamic initializer 0x1429fcae0 and its atexit
// destructor 0x142b84750.
SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance("fCombatDetectionLowDetectionDistance", 4096.0f);

// @f4 0x1429fcb50  shared/formulas/CombatAIFormulas_Settings.cpp:1388
// src: PC_PDB_2019 0x1429fcb50: fCombatDetectionLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcb50 and its atexit
// destructor 0x142b84790.
SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance("fCombatDetectionLowPriorityDistance", 2048.0f);

// @f4 0x1429fcbc0  shared/formulas/CombatAIFormulas_Settings.cpp:71
// src: PC_PDB_2019 0x1429fcbc0: fCombatDetectionRangeMax. One definition, two functions: its dynamic initializer 0x1429fcbc0 and its atexit
// destructor 0x142b847d0.
SettingT<GameSettingCollection> fCombatDetectionRangeMax("fCombatDetectionRangeMax", 8192.0f);

// @f4 0x1429fcc30  shared/formulas/CombatAIFormulas_Settings.cpp:70
// src: PC_PDB_2019 0x1429fcc30: fCombatDetectionRangeOffset. One definition, two functions: its dynamic initializer 0x1429fcc30 and its atexit
// destructor 0x142b84810.
SettingT<GameSettingCollection> fCombatDetectionRangeOffset("fCombatDetectionRangeOffset", 96.0f);

// @f4 0x1429fcca0  shared/formulas/CombatAIFormulas_Settings.cpp:1384
// src: PC_PDB_2019 0x1429fcca0: fCombatDetectionSuspectedAttackTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcca0 and its atexit
// destructor 0x142b84850.
SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit("fCombatDetectionSuspectedAttackTimeLimit", 15.0f);

// @f4 0x1429fcd10  shared/formulas/CombatAIFormulas_Settings.cpp:1385
// src: PC_PDB_2019 0x1429fcd10: fCombatDetectionSuspectedDistanceLimit. One definition, two functions: its dynamic initializer 0x1429fcd10 and its atexit
// destructor 0x142b84890.
SettingT<GameSettingCollection> fCombatDetectionSuspectedDistanceLimit("fCombatDetectionSuspectedDistanceLimit", 192.0f);

// @f4 0x1429fcd80  shared/formulas/CombatAIFormulas_Settings.cpp:1383
// src: PC_PDB_2019 0x1429fcd80: fCombatDetectionSuspectedKnownTimeLimit. One definition, two functions: its dynamic initializer 0x1429fcd80 and its atexit
// destructor 0x142b848d0.
SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit("fCombatDetectionSuspectedKnownTimeLimit", 5.0f);

// @f4 0x1429fcdf0  shared/formulas/CombatAIFormulas_Settings.cpp:1389
// src: PC_PDB_2019 0x1429fcdf0: fCombatDetectionVeryLowPriorityDistance. One definition, two functions: its dynamic initializer 0x1429fcdf0 and its atexit
// destructor 0x142b84910.
SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance("fCombatDetectionVeryLowPriorityDistance", 4096.0f);

// @f4 0x1429fce60  shared/formulas/CombatAIFormulas_Settings.cpp:969
// src: PC_PDB_2019 0x1429fce60: fCombatDiveBombChanceMax. One definition, two functions: its dynamic initializer 0x1429fce60 and its atexit
// destructor 0x142b84950.
SettingT<GameSettingCollection> fCombatDiveBombChanceMax("fCombatDiveBombChanceMax", 1.0f);

// @f4 0x1429fced0  shared/formulas/CombatAIFormulas_Settings.cpp:968
// src: PC_PDB_2019 0x1429fced0: fCombatDiveBombChanceMin. One definition, two functions: its dynamic initializer 0x1429fced0 and its atexit
// destructor 0x142b84990.
SettingT<GameSettingCollection> fCombatDiveBombChanceMin("fCombatDiveBombChanceMin", 0.0f);

// @f4 0x1429fcf40  shared/formulas/CombatAIFormulas_Settings.cpp:964
// src: PC_PDB_2019 0x1429fcf40: fCombatDiveBombOffsetPercent. One definition, two functions: its dynamic initializer 0x1429fcf40 and its atexit
// destructor 0x142b849d0.
SettingT<GameSettingCollection> fCombatDiveBombOffsetPercent("fCombatDiveBombOffsetPercent", 0.1f);

// @f4 0x1429fcfb0  shared/formulas/CombatAIFormulas_Settings.cpp:963
// src: PC_PDB_2019 0x1429fcfb0: fCombatDiveBombSlowDownDistance. One definition, two functions: its dynamic initializer 0x1429fcfb0 and its atexit
// destructor 0x142b84a10.
SettingT<GameSettingCollection> fCombatDiveBombSlowDownDistance("fCombatDiveBombSlowDownDistance", 4096.0f);

// @f4 0x1429fd020  shared/formulas/CombatAIFormulas_Settings.cpp:1284
// src: PC_PDB_2019 0x1429fd020: fCombatDodgeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd020 and its atexit
// destructor 0x142b84a50.
SettingT<GameSettingCollection> fCombatDodgeAccelerationMult("fCombatDodgeAccelerationMult", 10.0f);

// @f4 0x1429fd090  shared/formulas/CombatAIFormulas_Settings.cpp:1290
// src: PC_PDB_2019 0x1429fd090: fCombatDodgeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd090 and its atexit
// destructor 0x142b84a90.
SettingT<GameSettingCollection> fCombatDodgeAcceptableThreatScoreMult("fCombatDodgeAcceptableThreatScoreMult", 0.5f);

// @f4 0x1429fd100  shared/formulas/CombatAIFormulas_Settings.cpp:1291
// src: PC_PDB_2019 0x1429fd100: fCombatDodgeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd100 and its atexit
// destructor 0x142b84ad0.
SettingT<GameSettingCollection> fCombatDodgeAnimationDistanceOffset("fCombatDodgeAnimationDistanceOffset", -16.0f);

// @f4 0x1429fd170  shared/formulas/CombatAIFormulas_Settings.cpp:1286
// src: PC_PDB_2019 0x1429fd170: fCombatDodgeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd170 and its atexit
// destructor 0x142b84b10.
SettingT<GameSettingCollection> fCombatDodgeAnticipateThreatTime("fCombatDodgeAnticipateThreatTime", 2.0f);

// @f4 0x1429fd1e0  shared/formulas/CombatAIFormulas_Settings.cpp:1289
// src: PC_PDB_2019 0x1429fd1e0: fCombatDodgeBufferDistance. One definition, two functions: its dynamic initializer 0x1429fd1e0 and its atexit
// destructor 0x142b84b50.
SettingT<GameSettingCollection> fCombatDodgeBufferDistance("fCombatDodgeBufferDistance", 64.0f);

// @f4 0x1429fd250  shared/formulas/CombatAIFormulas_Settings.cpp:1283
// src: PC_PDB_2019 0x1429fd250: fCombatDodgeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd250 and its atexit
// destructor 0x142b84b90.
SettingT<GameSettingCollection> fCombatDodgeChanceMax("fCombatDodgeChanceMax", 1.0f);

// @f4 0x1429fd2c0  shared/formulas/CombatAIFormulas_Settings.cpp:1282
// src: PC_PDB_2019 0x1429fd2c0: fCombatDodgeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd2c0 and its atexit
// destructor 0x142b84bd0.
SettingT<GameSettingCollection> fCombatDodgeChanceMin("fCombatDodgeChanceMin", 0.0f);

// @f4 0x1429fd330  shared/formulas/CombatAIFormulas_Settings.cpp:1293
// src: PC_PDB_2019 0x1429fd330: fCombatDodgeCheckThreatTime. One definition, two functions: its dynamic initializer 0x1429fd330 and its atexit
// destructor 0x142b84c10.
SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime("fCombatDodgeCheckThreatTime", 0.1f);

// @f4 0x1429fd3a0  shared/formulas/CombatAIFormulas_Settings.cpp:1285
// src: PC_PDB_2019 0x1429fd3a0: fCombatDodgeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd3a0 and its atexit
// destructor 0x142b84c50.
SettingT<GameSettingCollection> fCombatDodgeDecelerationMult("fCombatDodgeDecelerationMult", 10.0f);

// @f4 0x1429fd410  shared/formulas/CombatAIFormulas_Settings.cpp:1294
// src: PC_PDB_2019 0x1429fd410: fCombatDodgeGlanceTime. One definition, two functions: its dynamic initializer 0x1429fd410 and its atexit
// destructor 0x142b84c90.
SettingT<GameSettingCollection> fCombatDodgeGlanceTime("fCombatDodgeGlanceTime", 0.5f);

// @f4 0x1429fd480  shared/formulas/CombatAIFormulas_Settings.cpp:1288
// src: PC_PDB_2019 0x1429fd480: fCombatDodgeMovingReactionTime. One definition, two functions: its dynamic initializer 0x1429fd480 and its atexit
// destructor 0x142b84cd0.
SettingT<GameSettingCollection> fCombatDodgeMovingReactionTime("fCombatDodgeMovingReactionTime", 0.25f);

// @f4 0x1429fd4f0  shared/formulas/CombatAIFormulas_Settings.cpp:1287
// src: PC_PDB_2019 0x1429fd4f0: fCombatDodgeReactionTime. One definition, two functions: its dynamic initializer 0x1429fd4f0 and its atexit
// destructor 0x142b84d10.
SettingT<GameSettingCollection> fCombatDodgeReactionTime("fCombatDodgeReactionTime", 0.15f);

// @f4 0x1429fd560  shared/formulas/CombatAIFormulas_Settings.cpp:1292
// src: PC_PDB_2019 0x1429fd560: fCombatDodgeWaitTime. One definition, two functions: its dynamic initializer 0x1429fd560 and its atexit
// destructor 0x142b84d50.
SettingT<GameSettingCollection> fCombatDodgeWaitTime("fCombatDodgeWaitTime", 1.0f);

// @f4 0x1429fd5d0  shared/formulas/CombatAIFormulas_Settings.cpp:52
// src: PC_PDB_2019 0x1429fd5d0: fCombatEffectiveDistanceAnticipateTime. One definition, two functions: its dynamic initializer 0x1429fd5d0 and its atexit
// destructor 0x142b84d90.
SettingT<GameSettingCollection> fCombatEffectiveDistanceAnticipateTime("fCombatEffectiveDistanceAnticipateTime", 1.0f);

// @f4 0x1429fd640  shared/formulas/CombatAIFormulas_Settings.cpp:1310
// src: PC_PDB_2019 0x1429fd640: fCombatEvadeAccelerationMult. One definition, two functions: its dynamic initializer 0x1429fd640 and its atexit
// destructor 0x142b84dd0.
SettingT<GameSettingCollection> fCombatEvadeAccelerationMult("fCombatEvadeAccelerationMult", 10.0f);

// @f4 0x1429fd6b0  shared/formulas/CombatAIFormulas_Settings.cpp:1303
// src: PC_PDB_2019 0x1429fd6b0: fCombatEvadeAcceptableThreatScoreMult. One definition, two functions: its dynamic initializer 0x1429fd6b0 and its atexit
// destructor 0x142b84e10.
SettingT<GameSettingCollection> fCombatEvadeAcceptableThreatScoreMult("fCombatEvadeAcceptableThreatScoreMult", 0.75f);

// @f4 0x1429fd720  shared/formulas/CombatAIFormulas_Settings.cpp:1312
// src: PC_PDB_2019 0x1429fd720: fCombatEvadeAnimationDistanceOffset. One definition, two functions: its dynamic initializer 0x1429fd720 and its atexit
// destructor 0x142b84e50.
SettingT<GameSettingCollection> fCombatEvadeAnimationDistanceOffset("fCombatEvadeAnimationDistanceOffset", -16.0f);

// @f4 0x1429fd790  shared/formulas/CombatAIFormulas_Settings.cpp:1305
// src: PC_PDB_2019 0x1429fd790: fCombatEvadeAnticipateThreatTime. One definition, two functions: its dynamic initializer 0x1429fd790 and its atexit
// destructor 0x142b84e90.
SettingT<GameSettingCollection> fCombatEvadeAnticipateThreatTime("fCombatEvadeAnticipateThreatTime", 1.0f);

// @f4 0x1429fd800  shared/formulas/CombatAIFormulas_Settings.cpp:1301
// src: PC_PDB_2019 0x1429fd800: fCombatEvadeChanceMax. One definition, two functions: its dynamic initializer 0x1429fd800 and its atexit
// destructor 0x142b84ed0.
SettingT<GameSettingCollection> fCombatEvadeChanceMax("fCombatEvadeChanceMax", 1.0f);

// @f4 0x1429fd870  shared/formulas/CombatAIFormulas_Settings.cpp:1300
// src: PC_PDB_2019 0x1429fd870: fCombatEvadeChanceMin. One definition, two functions: its dynamic initializer 0x1429fd870 and its atexit
// destructor 0x142b84f10.
SettingT<GameSettingCollection> fCombatEvadeChanceMin("fCombatEvadeChanceMin", 0.0f);

// @f4 0x1429fd8e0  shared/formulas/CombatAIFormulas_Settings.cpp:1311
// src: PC_PDB_2019 0x1429fd8e0: fCombatEvadeDecelerationMult. One definition, two functions: its dynamic initializer 0x1429fd8e0 and its atexit
// destructor 0x142b84f50.
SettingT<GameSettingCollection> fCombatEvadeDecelerationMult("fCombatEvadeDecelerationMult", 10.0f);

// @f4 0x1429fd950  shared/formulas/CombatAIFormulas_Settings.cpp:1306
// src: PC_PDB_2019 0x1429fd950: fCombatEvadeDistance. One definition, two functions: its dynamic initializer 0x1429fd950 and its atexit
// destructor 0x142b84f90.
SettingT<GameSettingCollection> fCombatEvadeDistance("fCombatEvadeDistance", 256.0f);

// @f4 0x1429fda30  shared/formulas/CombatAIFormulas_Settings.cpp:1304
// src: PC_PDB_2019 0x1429fda30: fCombatEvadeMinPathDistance. One definition, two functions: its dynamic initializer 0x1429fda30 and its atexit
// destructor 0x142b85010.
SettingT<GameSettingCollection> fCombatEvadeMinPathDistance("fCombatEvadeMinPathDistance", 256.0f);

// @f4 0x1429fdaa0  shared/formulas/CombatAIFormulas_Settings.cpp:1302
// src: PC_PDB_2019 0x1429fdaa0: fCombatEvadeReactionTime. One definition, two functions: its dynamic initializer 0x1429fdaa0 and its atexit
// destructor 0x142b85050.
SettingT<GameSettingCollection> fCombatEvadeReactionTime("fCombatEvadeReactionTime", 0.25f);

// @f4 0x1429fdb10  shared/formulas/CombatAIFormulas_Settings.cpp:1308
// src: PC_PDB_2019 0x1429fdb10: fCombatEvadeRestartPathDistance. One definition, two functions: its dynamic initializer 0x1429fdb10 and its atexit
// destructor 0x142b85090.
SettingT<GameSettingCollection> fCombatEvadeRestartPathDistance("fCombatEvadeRestartPathDistance", 64.0f);

// @f4 0x1429fdb80  shared/formulas/CombatAIFormulas_Settings.cpp:1309
// src: PC_PDB_2019 0x1429fdb80: fCombatEvadeThreatAngle. One definition, two functions: its dynamic initializer 0x1429fdb80 and its atexit
// destructor 0x142b850d0.
SettingT<GameSettingCollection> fCombatEvadeThreatAngle("fCombatEvadeThreatAngle", 20.0f);

// @f4 0x1429fdbf0  shared/formulas/CombatAIFormulas_Settings.cpp:372
// src: PC_PDB_2019 0x1429fdbf0: fCombatFallbackChanceMax. One definition, two functions: its dynamic initializer 0x1429fdbf0 and its atexit
// destructor 0x142b85110.
SettingT<GameSettingCollection> fCombatFallbackChanceMax("fCombatFallbackChanceMax", 0.5f);

// @f4 0x1429fdcd0  shared/formulas/CombatAIFormulas_Settings.cpp:374
// src: PC_PDB_2019 0x1429fdcd0: fCombatFallbackDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdcd0 and its atexit
// destructor 0x142b85190.
SettingT<GameSettingCollection> fCombatFallbackDistanceMax("fCombatFallbackDistanceMax", 256.0f);

// @f4 0x1429fdd40  shared/formulas/CombatAIFormulas_Settings.cpp:373
// src: PC_PDB_2019 0x1429fdd40: fCombatFallbackDistanceMin. One definition, two functions: its dynamic initializer 0x1429fdd40 and its atexit
// destructor 0x142b851d0.
SettingT<GameSettingCollection> fCombatFallbackDistanceMin("fCombatFallbackDistanceMin", 96.0f);

// @f4 0x1429fddb0  shared/formulas/CombatAIFormulas_Settings.cpp:376
// src: PC_PDB_2019 0x1429fddb0: fCombatFallbackMaxAngle. One definition, two functions: its dynamic initializer 0x1429fddb0 and its atexit
// destructor 0x142b85210.
SettingT<GameSettingCollection> fCombatFallbackMaxAngle("fCombatFallbackMaxAngle", 20.0f);

// @f4 0x1429fde20  shared/formulas/CombatAIFormulas_Settings.cpp:375
// src: PC_PDB_2019 0x1429fde20: fCombatFallbackMinMovementDistance. One definition, two functions: its dynamic initializer 0x1429fde20 and its atexit
// destructor 0x142b85250.
SettingT<GameSettingCollection> fCombatFallbackMinMovementDistance("fCombatFallbackMinMovementDistance", 64.0f);

// @f4 0x1429fde90  shared/formulas/CombatAIFormulas_Settings.cpp:378
// src: PC_PDB_2019 0x1429fde90: fCombatFallbackWaitTimeMax. One definition, two functions: its dynamic initializer 0x1429fde90 and its atexit
// destructor 0x142b85290.
SettingT<GameSettingCollection> fCombatFallbackWaitTimeMax("fCombatFallbackWaitTimeMax", 1.5f);

// @f4 0x1429fdf70  shared/formulas/CombatAIFormulas_Settings.cpp:1182
// src: PC_PDB_2019 0x1429fdf70: fCombatFindAllyAttackLocationAllyRadius. One definition, two functions: its dynamic initializer 0x1429fdf70 and its atexit
// destructor 0x142b85310.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationAllyRadius("fCombatFindAllyAttackLocationAllyRadius", 64.0f);

// @f4 0x1429fdfe0  shared/formulas/CombatAIFormulas_Settings.cpp:1181
// src: PC_PDB_2019 0x1429fdfe0: fCombatFindAllyAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fdfe0 and its atexit
// destructor 0x142b85350.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMax("fCombatFindAllyAttackLocationDistanceMax", 4096.0f);

// @f4 0x1429fe050  shared/formulas/CombatAIFormulas_Settings.cpp:1180
// src: PC_PDB_2019 0x1429fe050: fCombatFindAllyAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe050 and its atexit
// destructor 0x142b85390.
SettingT<GameSettingCollection> fCombatFindAllyAttackLocationDistanceMin("fCombatFindAllyAttackLocationDistanceMin", 256.0f);

// @f4 0x1429fe0c0  shared/formulas/CombatAIFormulas_Settings.cpp:1176
// src: PC_PDB_2019 0x1429fe0c0: fCombatFindAttackLocationAvoidTargetCost. One definition, two functions: its dynamic initializer 0x1429fe0c0 and its atexit
// destructor 0x142b853d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetCost("fCombatFindAttackLocationAvoidTargetCost", 2.0f);

// @f4 0x1429fe130  shared/formulas/CombatAIFormulas_Settings.cpp:1175
// src: PC_PDB_2019 0x1429fe130: fCombatFindAttackLocationAvoidTargetRadius. One definition, two functions: its dynamic initializer 0x1429fe130 and its atexit
// destructor 0x142b85410.
SettingT<GameSettingCollection> fCombatFindAttackLocationAvoidTargetRadius("fCombatFindAttackLocationAvoidTargetRadius", 256.0f);

// @f4 0x1429fe1a0  shared/formulas/CombatAIFormulas_Settings.cpp:1183
// src: PC_PDB_2019 0x1429fe1a0: fCombatFindAttackLocationCheckLOSInitialTime. One definition, two functions: its dynamic initializer 0x1429fe1a0 and its atexit
// destructor 0x142b85450.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSInitialTime("fCombatFindAttackLocationCheckLOSInitialTime", 1.0f);

// @f4 0x1429fe210  shared/formulas/CombatAIFormulas_Settings.cpp:1184
// src: PC_PDB_2019 0x1429fe210: fCombatFindAttackLocationCheckLOSUpdateTime. One definition, two functions: its dynamic initializer 0x1429fe210 and its atexit
// destructor 0x142b85490.
SettingT<GameSettingCollection> fCombatFindAttackLocationCheckLOSUpdateTime("fCombatFindAttackLocationCheckLOSUpdateTime", 0.25f);

// @f4 0x1429fe280  shared/formulas/CombatAIFormulas_Settings.cpp:1165
// src: PC_PDB_2019 0x1429fe280: fCombatFindAttackLocationFailedDelayTime. One definition, two functions: its dynamic initializer 0x1429fe280 and its atexit
// destructor 0x142b854d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationFailedDelayTime("fCombatFindAttackLocationFailedDelayTime", 5.0f);

// @f4 0x1429fe2f0  shared/formulas/CombatAIFormulas_Settings.cpp:1174
// src: PC_PDB_2019 0x1429fe2f0: fCombatFindAttackLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x1429fe2f0 and its atexit
// destructor 0x142b85510.
SettingT<GameSettingCollection> fCombatFindAttackLocationFindPartnerDistance("fCombatFindAttackLocationFindPartnerDistance", 768.0f);

// @f4 0x1429fe360  shared/formulas/CombatAIFormulas_Settings.cpp:1169
// src: PC_PDB_2019 0x1429fe360: fCombatFindAttackLocationGoalHeuristicOutsideRangeMult. One definition, two functions: its dynamic initializer 0x1429fe360 and its atexit
// destructor 0x142b85550.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangeMult("fCombatFindAttackLocationGoalHeuristicOutsideRangeMult", 2.0f);

// @f4 0x1429fe3d0  shared/formulas/CombatAIFormulas_Settings.cpp:1170
// src: PC_PDB_2019 0x1429fe3d0: fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty. One definition, two functions: its dynamic initializer 0x1429fe3d0 and its atexit
// destructor 0x142b85590.
SettingT<GameSettingCollection> fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty("fCombatFindAttackLocationGoalHeuristicOutsideRangePenalty", 1024.0f);

// @f4 0x1429fe440  shared/formulas/CombatAIFormulas_Settings.cpp:1179
// src: PC_PDB_2019 0x1429fe440: fCombatFindAttackLocationKeyAngle. One definition, two functions: its dynamic initializer 0x1429fe440 and its atexit
// destructor 0x142b855d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationKeyAngle("fCombatFindAttackLocationKeyAngle", 5.0f);

// @f4 0x1429fe4b0  shared/formulas/CombatAIFormulas_Settings.cpp:1177
// src: PC_PDB_2019 0x1429fe4b0: fCombatFindAttackLocationLedgeHeight. One definition, two functions: its dynamic initializer 0x1429fe4b0 and its atexit
// destructor 0x142b85610.
SettingT<GameSettingCollection> fCombatFindAttackLocationLedgeHeight("fCombatFindAttackLocationLedgeHeight", 128.0f);

// @f4 0x1429fe520  shared/formulas/CombatAIFormulas_Settings.cpp:1178
// src: PC_PDB_2019 0x1429fe520: fCombatFindAttackLocationMinimumDistance. One definition, two functions: its dynamic initializer 0x1429fe520 and its atexit
// destructor 0x142b85650.
SettingT<GameSettingCollection> fCombatFindAttackLocationMinimumDistance("fCombatFindAttackLocationMinimumDistance", 16.0f);

// @f4 0x1429fe590  shared/formulas/CombatAIFormulas_Settings.cpp:1166
// src: PC_PDB_2019 0x1429fe590: fCombatFindAttackLocationNearTargetDistance. One definition, two functions: its dynamic initializer 0x1429fe590 and its atexit
// destructor 0x142b85690.
SettingT<GameSettingCollection> fCombatFindAttackLocationNearTargetDistance("fCombatFindAttackLocationNearTargetDistance", 512.0f);

// @f4 0x1429fe600  shared/formulas/CombatAIFormulas_Settings.cpp:1173
// src: PC_PDB_2019 0x1429fe600: fCombatFindAttackLocationSearchDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe600 and its atexit
// destructor 0x142b856d0.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMax("fCombatFindAttackLocationSearchDistanceMax", 4096.0f);

// @f4 0x1429fe670  shared/formulas/CombatAIFormulas_Settings.cpp:1172
// src: PC_PDB_2019 0x1429fe670: fCombatFindAttackLocationSearchDistanceMid. One definition, two functions: its dynamic initializer 0x1429fe670 and its atexit
// destructor 0x142b85710.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMid("fCombatFindAttackLocationSearchDistanceMid", 2048.0f);

// @f4 0x1429fe6e0  shared/formulas/CombatAIFormulas_Settings.cpp:1171
// src: PC_PDB_2019 0x1429fe6e0: fCombatFindAttackLocationSearchDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe6e0 and its atexit
// destructor 0x142b85750.
SettingT<GameSettingCollection> fCombatFindAttackLocationSearchDistanceMin("fCombatFindAttackLocationSearchDistanceMin", 1024.0f);

// @f4 0x1429fe750  shared/formulas/CombatAIFormulas_Settings.cpp:1168
// src: PC_PDB_2019 0x1429fe750: fCombatFindLateralAttackLocationDistanceMax. One definition, two functions: its dynamic initializer 0x1429fe750 and its atexit
// destructor 0x142b85790.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMax("fCombatFindLateralAttackLocationDistanceMax", 512.0f);

// @f4 0x1429fe7c0  shared/formulas/CombatAIFormulas_Settings.cpp:1167
// src: PC_PDB_2019 0x1429fe7c0: fCombatFindLateralAttackLocationDistanceMin. One definition, two functions: its dynamic initializer 0x1429fe7c0 and its atexit
// destructor 0x142b857d0.
SettingT<GameSettingCollection> fCombatFindLateralAttackLocationDistanceMin("fCombatFindLateralAttackLocationDistanceMin", 64.0f);

// @f4 0x1429fe8a0  shared/formulas/CombatAIFormulas_Settings.cpp:1778
// src: PC_PDB_2019 0x1429fe8a0: fCombatFindPartnerUsingCoverScoreMult. One definition, two functions: its dynamic initializer 0x1429fe8a0 and its atexit
// destructor 0x142b85850.
SettingT<GameSettingCollection> fCombatFindPartnerUsingCoverScoreMult("fCombatFindPartnerUsingCoverScoreMult", 0.1f);

// @f4 0x1429fe910  shared/formulas/CombatAIFormulas_Settings.cpp:66
// src: PC_PDB_2019 0x1429fe910: fCombatFindValidLocationMinDistance. One definition, two functions: its dynamic initializer 0x1429fe910 and its atexit
// destructor 0x142b85890.
SettingT<GameSettingCollection> fCombatFindValidLocationMinDistance("fCombatFindValidLocationMinDistance", 128.0f);

// @f4 0x1429fe980  shared/formulas/CombatAIFormulas_Settings.cpp:520
// src: PC_PDB_2019 0x1429fe980: fCombatFlankingAngleOffset. One definition, two functions: its dynamic initializer 0x1429fe980 and its atexit
// destructor 0x142b858d0.
SettingT<GameSettingCollection> fCombatFlankingAngleOffset("fCombatFlankingAngleOffset", 22.5f);

// @f4 0x1429fe9f0  shared/formulas/CombatAIFormulas_Settings.cpp:517
// src: PC_PDB_2019 0x1429fe9f0: fCombatFlankingAngleOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fe9f0 and its atexit
// destructor 0x142b85910.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetCostMult("fCombatFlankingAngleOffsetCostMult", 10.0f);

// @f4 0x1429fea60  shared/formulas/CombatAIFormulas_Settings.cpp:521
// src: PC_PDB_2019 0x1429fea60: fCombatFlankingAngleOffsetMax. One definition, two functions: its dynamic initializer 0x1429fea60 and its atexit
// destructor 0x142b85950.
SettingT<GameSettingCollection> fCombatFlankingAngleOffsetMax("fCombatFlankingAngleOffsetMax", 30.0f);

// @f4 0x1429fead0  shared/formulas/CombatAIFormulas_Settings.cpp:519
// src: PC_PDB_2019 0x1429fead0: fCombatFlankingDirectionDistanceMult. One definition, two functions: its dynamic initializer 0x1429fead0 and its atexit
// destructor 0x142b85990.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistanceMult("fCombatFlankingDirectionDistanceMult", 0.2f);

// @f4 0x1429feb40  shared/formulas/CombatAIFormulas_Settings.cpp:529
// src: PC_PDB_2019 0x1429feb40: fCombatFlankingDirectionDistancePercentMult. One definition, two functions: its dynamic initializer 0x1429feb40 and its atexit
// destructor 0x142b859d0.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentMult("fCombatFlankingDirectionDistancePercentMult", 1.0f);

// @f4 0x1429febb0  shared/formulas/CombatAIFormulas_Settings.cpp:528
// src: PC_PDB_2019 0x1429febb0: fCombatFlankingDirectionDistancePercentRange. One definition, two functions: its dynamic initializer 0x1429febb0 and its atexit
// destructor 0x142b85a10.
SettingT<GameSettingCollection> fCombatFlankingDirectionDistancePercentRange("fCombatFlankingDirectionDistancePercentRange", 0.5f);

// @f4 0x1429fec20  shared/formulas/CombatAIFormulas_Settings.cpp:525
// src: PC_PDB_2019 0x1429fec20: fCombatFlankingDirectionGoalAngleOffset. One definition, two functions: its dynamic initializer 0x1429fec20 and its atexit
// destructor 0x142b85a50.
SettingT<GameSettingCollection> fCombatFlankingDirectionGoalAngleOffset("fCombatFlankingDirectionGoalAngleOffset", 15.0f);

// @f4 0x1429fec90  shared/formulas/CombatAIFormulas_Settings.cpp:527
// src: PC_PDB_2019 0x1429fec90: fCombatFlankingDirectionMult. One definition, two functions: its dynamic initializer 0x1429fec90 and its atexit
// destructor 0x142b85a90.
SettingT<GameSettingCollection> fCombatFlankingDirectionMult("fCombatFlankingDirectionMult", 10.0f);

// @f4 0x1429fed00  shared/formulas/CombatAIFormulas_Settings.cpp:516
// src: PC_PDB_2019 0x1429fed00: fCombatFlankingDirectionOffsetCostMult. One definition, two functions: its dynamic initializer 0x1429fed00 and its atexit
// destructor 0x142b85ad0.
SettingT<GameSettingCollection> fCombatFlankingDirectionOffsetCostMult("fCombatFlankingDirectionOffsetCostMult", 5.0f);

// @f4 0x1429fed70  shared/formulas/CombatAIFormulas_Settings.cpp:526
// src: PC_PDB_2019 0x1429fed70: fCombatFlankingDirectionRotateAngleOffset. One definition, two functions: its dynamic initializer 0x1429fed70 and its atexit
// destructor 0x142b85b10.
SettingT<GameSettingCollection> fCombatFlankingDirectionRotateAngleOffset("fCombatFlankingDirectionRotateAngleOffset", 15.0f);

// @f4 0x1429fede0  shared/formulas/CombatAIFormulas_Settings.cpp:532
// src: PC_PDB_2019 0x1429fede0: fCombatFlankingDirectionStartAngleCost. One definition, two functions: its dynamic initializer 0x1429fede0 and its atexit
// destructor 0x142b85b50.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleCost("fCombatFlankingDirectionStartAngleCost", 256.0f);

// @f4 0x1429fee50  shared/formulas/CombatAIFormulas_Settings.cpp:531
// src: PC_PDB_2019 0x1429fee50: fCombatFlankingDirectionStartAngleMax. One definition, two functions: its dynamic initializer 0x1429fee50 and its atexit
// destructor 0x142b85b90.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMax("fCombatFlankingDirectionStartAngleMax", 30.0f);

// @f4 0x1429feec0  shared/formulas/CombatAIFormulas_Settings.cpp:530
// src: PC_PDB_2019 0x1429feec0: fCombatFlankingDirectionStartAngleMin. One definition, two functions: its dynamic initializer 0x1429feec0 and its atexit
// destructor 0x142b85bd0.
SettingT<GameSettingCollection> fCombatFlankingDirectionStartAngleMin("fCombatFlankingDirectionStartAngleMin", 15.0f);

// @f4 0x1429fef30  shared/formulas/CombatAIFormulas_Settings.cpp:553
// src: PC_PDB_2019 0x1429fef30: fCombatFlankingDisableAttackTime. One definition, two functions: its dynamic initializer 0x1429fef30 and its atexit
// destructor 0x142b85c10.
SettingT<GameSettingCollection> fCombatFlankingDisableAttackTime("fCombatFlankingDisableAttackTime", 1.0f);

// @f4 0x1429fefa0  shared/formulas/CombatAIFormulas_Settings.cpp:513
// src: PC_PDB_2019 0x1429fefa0: fCombatFlankingDistanceMax. One definition, two functions: its dynamic initializer 0x1429fefa0 and its atexit
// destructor 0x142b85c50.
SettingT<GameSettingCollection> fCombatFlankingDistanceMax("fCombatFlankingDistanceMax", 1024.0f);

// @f4 0x1429ff010  shared/formulas/CombatAIFormulas_Settings.cpp:512
// src: PC_PDB_2019 0x1429ff010: fCombatFlankingDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff010 and its atexit
// destructor 0x142b85c90.
SettingT<GameSettingCollection> fCombatFlankingDistanceMin("fCombatFlankingDistanceMin", 64.0f);

// @f4 0x1429ff080  shared/formulas/CombatAIFormulas_Settings.cpp:560
// src: PC_PDB_2019 0x1429ff080: fCombatFlankingDistractChanceMax. One definition, two functions: its dynamic initializer 0x1429ff080 and its atexit
// destructor 0x142b85cd0.
SettingT<GameSettingCollection> fCombatFlankingDistractChanceMax("fCombatFlankingDistractChanceMax", 1.0f);

// @f4 0x1429ff1d0  shared/formulas/CombatAIFormulas_Settings.cpp:563
// src: PC_PDB_2019 0x1429ff1d0: fCombatFlankingDistractDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff1d0 and its atexit
// destructor 0x142b85d90.
SettingT<GameSettingCollection> fCombatFlankingDistractDistanceMin("fCombatFlankingDistractDistanceMin", 64.0f);

// @f4 0x1429ff240  shared/formulas/CombatAIFormulas_Settings.cpp:568
// src: PC_PDB_2019 0x1429ff240: fCombatFlankingDistractSwitchDirectionChance. One definition, two functions: its dynamic initializer 0x1429ff240 and its atexit
// destructor 0x142b85dd0.
SettingT<GameSettingCollection> fCombatFlankingDistractSwitchDirectionChance("fCombatFlankingDistractSwitchDirectionChance", 0.5f);

// @f4 0x1429ff2b0  shared/formulas/CombatAIFormulas_Settings.cpp:562
// src: PC_PDB_2019 0x1429ff2b0: fCombatFlankingDistractTargetLifeTimeMax. One definition, two functions: its dynamic initializer 0x1429ff2b0 and its atexit
// destructor 0x142b85e10.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMax("fCombatFlankingDistractTargetLifeTimeMax", 20.0f);

// @f4 0x1429ff320  shared/formulas/CombatAIFormulas_Settings.cpp:561
// src: PC_PDB_2019 0x1429ff320: fCombatFlankingDistractTargetLifeTimeMin. One definition, two functions: its dynamic initializer 0x1429ff320 and its atexit
// destructor 0x142b85e50.
SettingT<GameSettingCollection> fCombatFlankingDistractTargetLifeTimeMin("fCombatFlankingDistractTargetLifeTimeMin", 4.0f);

// @f4 0x1429ff390  shared/formulas/CombatAIFormulas_Settings.cpp:567
// src: PC_PDB_2019 0x1429ff390: fCombatFlankingDistractUpdateDistance. One definition, two functions: its dynamic initializer 0x1429ff390 and its atexit
// destructor 0x142b85e90.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateDistance("fCombatFlankingDistractUpdateDistance", 256.0f);

// @f4 0x1429ff400  shared/formulas/CombatAIFormulas_Settings.cpp:565
// src: PC_PDB_2019 0x1429ff400: fCombatFlankingDistractUpdateTime. One definition, two functions: its dynamic initializer 0x1429ff400 and its atexit
// destructor 0x142b85ed0.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTime("fCombatFlankingDistractUpdateTime", 0.5f);

// @f4 0x1429ff470  shared/formulas/CombatAIFormulas_Settings.cpp:566
// src: PC_PDB_2019 0x1429ff470: fCombatFlankingDistractUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429ff470 and its atexit
// destructor 0x142b85f10.
SettingT<GameSettingCollection> fCombatFlankingDistractUpdateTimeMax("fCombatFlankingDistractUpdateTimeMax", 5.0f);

// @f4 0x1429ff4e0  shared/formulas/CombatAIFormulas_Settings.cpp:534
// src: PC_PDB_2019 0x1429ff4e0: fCombatFlankingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429ff4e0 and its atexit
// destructor 0x142b85f50.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMax("fCombatFlankingGoalAngleFarMax", 30.0f);

// @f4 0x1429ff550  shared/formulas/CombatAIFormulas_Settings.cpp:536
// src: PC_PDB_2019 0x1429ff550: fCombatFlankingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429ff550 and its atexit
// destructor 0x142b85f90.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMaxDistance("fCombatFlankingGoalAngleFarMaxDistance", 1024.0f);

// @f4 0x1429ff5c0  shared/formulas/CombatAIFormulas_Settings.cpp:533
// src: PC_PDB_2019 0x1429ff5c0: fCombatFlankingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429ff5c0 and its atexit
// destructor 0x142b85fd0.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMin("fCombatFlankingGoalAngleFarMin", 10.0f);

// @f4 0x1429ff630  shared/formulas/CombatAIFormulas_Settings.cpp:535
// src: PC_PDB_2019 0x1429ff630: fCombatFlankingGoalAngleFarMinDistance. One definition, two functions: its dynamic initializer 0x1429ff630 and its atexit
// destructor 0x142b86010.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleFarMinDistance("fCombatFlankingGoalAngleFarMinDistance", 384.0f);

// @f4 0x1429ff6a0  shared/formulas/CombatAIFormulas_Settings.cpp:537
// src: PC_PDB_2019 0x1429ff6a0: fCombatFlankingGoalAngleNear. One definition, two functions: its dynamic initializer 0x1429ff6a0 and its atexit
// destructor 0x142b86050.
SettingT<GameSettingCollection> fCombatFlankingGoalAngleNear("fCombatFlankingGoalAngleNear", 180.0f);

// @f4 0x1429ff710  shared/formulas/CombatAIFormulas_Settings.cpp:546
// src: PC_PDB_2019 0x1429ff710: fCombatFlankingGoalCheckDistanceMax. One definition, two functions: its dynamic initializer 0x1429ff710 and its atexit
// destructor 0x142b86090.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMax("fCombatFlankingGoalCheckDistanceMax", 512.0f);

// @f4 0x1429ff780  shared/formulas/CombatAIFormulas_Settings.cpp:545
// src: PC_PDB_2019 0x1429ff780: fCombatFlankingGoalCheckDistanceMin. One definition, two functions: its dynamic initializer 0x1429ff780 and its atexit
// destructor 0x142b860d0.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMin("fCombatFlankingGoalCheckDistanceMin", 256.0f);

// @f4 0x1429ff7f0  shared/formulas/CombatAIFormulas_Settings.cpp:544
// src: PC_PDB_2019 0x1429ff7f0: fCombatFlankingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429ff7f0 and its atexit
// destructor 0x142b86110.
SettingT<GameSettingCollection> fCombatFlankingGoalCheckDistanceMult("fCombatFlankingGoalCheckDistanceMult", 0.75f);

// @f4 0x1429ff860  shared/formulas/CombatAIFormulas_Settings.cpp:518
// src: PC_PDB_2019 0x1429ff860: fCombatFlankingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429ff860 and its atexit
// destructor 0x142b86150.
SettingT<GameSettingCollection> fCombatFlankingLocationGridSize("fCombatFlankingLocationGridSize", 32.0f);

// @f4 0x1429ff8d0  shared/formulas/CombatAIFormulas_Settings.cpp:552
// src: PC_PDB_2019 0x1429ff8d0: fCombatFlankingMaxTurnAngleGoal. One definition, two functions: its dynamic initializer 0x1429ff8d0 and its atexit
// destructor 0x142b86190.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleGoal("fCombatFlankingMaxTurnAngleGoal", 75.0f);

// @f4 0x1429ff940  shared/formulas/CombatAIFormulas_Settings.cpp:551
// src: PC_PDB_2019 0x1429ff940: fCombatFlankingMaxTurnAngleMax. One definition, two functions: its dynamic initializer 0x1429ff940 and its atexit
// destructor 0x142b861d0.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMax("fCombatFlankingMaxTurnAngleMax", 60.0f);

// @f4 0x1429ff9b0  shared/formulas/CombatAIFormulas_Settings.cpp:550
// src: PC_PDB_2019 0x1429ff9b0: fCombatFlankingMaxTurnAngleMin. One definition, two functions: its dynamic initializer 0x1429ff9b0 and its atexit
// destructor 0x142b86210.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleMin("fCombatFlankingMaxTurnAngleMin", 45.0f);

// @f4 0x1429ffa20  shared/formulas/CombatAIFormulas_Settings.cpp:548
// src: PC_PDB_2019 0x1429ffa20: fCombatFlankingMaxTurnAngleRange. One definition, two functions: its dynamic initializer 0x1429ffa20 and its atexit
// destructor 0x142b86250.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleRange("fCombatFlankingMaxTurnAngleRange", 180.0f);

// @f4 0x1429ffa90  shared/formulas/CombatAIFormulas_Settings.cpp:549
// src: PC_PDB_2019 0x1429ffa90: fCombatFlankingMaxTurnAngleStart. One definition, two functions: its dynamic initializer 0x1429ffa90 and its atexit
// destructor 0x142b86290.
SettingT<GameSettingCollection> fCombatFlankingMaxTurnAngleStart("fCombatFlankingMaxTurnAngleStart", 15.0f);

// @f4 0x1429ffb00  shared/formulas/CombatAIFormulas_Settings.cpp:538
// src: PC_PDB_2019 0x1429ffb00: fCombatFlankingNearDistance. One definition, two functions: its dynamic initializer 0x1429ffb00 and its atexit
// destructor 0x142b862d0.
SettingT<GameSettingCollection> fCombatFlankingNearDistance("fCombatFlankingNearDistance", 384.0f);

// @f4 0x1429ffb70  shared/formulas/CombatAIFormulas_Settings.cpp:547
// src: PC_PDB_2019 0x1429ffb70: fCombatFlankingRotateAngle. One definition, two functions: its dynamic initializer 0x1429ffb70 and its atexit
// destructor 0x142b86310.
SettingT<GameSettingCollection> fCombatFlankingRotateAngle("fCombatFlankingRotateAngle", 135.0f);

// @f4 0x1429ffbe0  shared/formulas/CombatAIFormulas_Settings.cpp:555
// src: PC_PDB_2019 0x1429ffbe0: fCombatFlankingStalkRange. One definition, two functions: its dynamic initializer 0x1429ffbe0 and its atexit
// destructor 0x142b86350.
SettingT<GameSettingCollection> fCombatFlankingStalkRange("fCombatFlankingStalkRange", 256.0f);

// @f4 0x1429ffc50  shared/formulas/CombatAIFormulas_Settings.cpp:557
// src: PC_PDB_2019 0x1429ffc50: fCombatFlankingStalkTimeMax. One definition, two functions: its dynamic initializer 0x1429ffc50 and its atexit
// destructor 0x142b86390.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMax("fCombatFlankingStalkTimeMax", 10.0f);

// @f4 0x1429ffcc0  shared/formulas/CombatAIFormulas_Settings.cpp:556
// src: PC_PDB_2019 0x1429ffcc0: fCombatFlankingStalkTimeMin. One definition, two functions: its dynamic initializer 0x1429ffcc0 and its atexit
// destructor 0x142b863d0.
SettingT<GameSettingCollection> fCombatFlankingStalkTimeMin("fCombatFlankingStalkTimeMin", 0.01f);

// @f4 0x1429ffd30  shared/formulas/CombatAIFormulas_Settings.cpp:541
// src: PC_PDB_2019 0x1429ffd30: fCombatFlankingStepDistanceGoalMultMax. One definition, two functions: its dynamic initializer 0x1429ffd30 and its atexit
// destructor 0x142b86410.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceGoalMultMax("fCombatFlankingStepDistanceGoalMultMax", 0.25f);

// @f4 0x1429ffe10  shared/formulas/CombatAIFormulas_Settings.cpp:543
// src: PC_PDB_2019 0x1429ffe10: fCombatFlankingStepDistanceMax. One definition, two functions: its dynamic initializer 0x1429ffe10 and its atexit
// destructor 0x142b86490.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMax("fCombatFlankingStepDistanceMax", 384.0f);

// @f4 0x1429ffe80  shared/formulas/CombatAIFormulas_Settings.cpp:542
// src: PC_PDB_2019 0x1429ffe80: fCombatFlankingStepDistanceMin. One definition, two functions: its dynamic initializer 0x1429ffe80 and its atexit
// destructor 0x142b864d0.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMin("fCombatFlankingStepDistanceMin", 96.0f);

// @f4 0x1429ffef0  shared/formulas/CombatAIFormulas_Settings.cpp:539
// src: PC_PDB_2019 0x1429ffef0: fCombatFlankingStepDistanceMult. One definition, two functions: its dynamic initializer 0x1429ffef0 and its atexit
// destructor 0x142b86510.
SettingT<GameSettingCollection> fCombatFlankingStepDistanceMult("fCombatFlankingStepDistanceMult", 0.33f);

// @f4 0x1429fff60  shared/formulas/CombatAIFormulas_Settings.cpp:515
// src: PC_PDB_2019 0x1429fff60: fCombatFlankingVarianceMax. One definition, two functions: its dynamic initializer 0x1429fff60 and its atexit
// destructor 0x142b86550.
SettingT<GameSettingCollection> fCombatFlankingVarianceMax("fCombatFlankingVarianceMax", 0.5f);

// @f4 0x1429fffd0  shared/formulas/CombatAIFormulas_Settings.cpp:514
// src: PC_PDB_2019 0x1429fffd0: fCombatFlankingVarianceMin. One definition, two functions: its dynamic initializer 0x1429fffd0 and its atexit
// destructor 0x142b86590.
SettingT<GameSettingCollection> fCombatFlankingVarianceMin("fCombatFlankingVarianceMin", 0.0f);

// @f4 0x142a00040  shared/formulas/CombatAIFormulas_Settings.cpp:1229
// src: PC_PDB_2019 0x142a00040: fCombatFleeAllyDistanceMax. One definition, two functions: its dynamic initializer 0x142a00040 and its atexit
// destructor 0x142b865d0.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMax("fCombatFleeAllyDistanceMax", 4096.0f);

// @f4 0x142a000b0  shared/formulas/CombatAIFormulas_Settings.cpp:1228
// src: PC_PDB_2019 0x142a000b0: fCombatFleeAllyDistanceMin. One definition, two functions: its dynamic initializer 0x142a000b0 and its atexit
// destructor 0x142b86610.
SettingT<GameSettingCollection> fCombatFleeAllyDistanceMin("fCombatFleeAllyDistanceMin", 1536.0f);

// @f4 0x142a00120  shared/formulas/CombatAIFormulas_Settings.cpp:1230
// src: PC_PDB_2019 0x142a00120: fCombatFleeAllyRadius. One definition, two functions: its dynamic initializer 0x142a00120 and its atexit
// destructor 0x142b86650.
SettingT<GameSettingCollection> fCombatFleeAllyRadius("fCombatFleeAllyRadius", 64.0f);

// @f4 0x142a00200  shared/formulas/CombatAIFormulas_Settings.cpp:1234
// src: PC_PDB_2019 0x142a00200: fCombatFleeCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a00200 and its atexit
// destructor 0x142b866d0.
SettingT<GameSettingCollection> fCombatFleeCoverDistanceMin("fCombatFleeCoverDistanceMin", 1024.0f);

// @f4 0x142a00270  shared/formulas/CombatAIFormulas_Settings.cpp:1237
// src: PC_PDB_2019 0x142a00270: fCombatFleeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a00270 and its atexit
// destructor 0x142b86710.
SettingT<GameSettingCollection> fCombatFleeCoverSearchDistance("fCombatFleeCoverSearchDistance", 4096.0f);

// @f4 0x142a002e0  shared/formulas/CombatAIFormulas_Settings.cpp:1236
// src: PC_PDB_2019 0x142a002e0: fCombatFleeCoverSearchRadius. One definition, two functions: its dynamic initializer 0x142a002e0 and its atexit
// destructor 0x142b86750.
SettingT<GameSettingCollection> fCombatFleeCoverSearchRadius("fCombatFleeCoverSearchRadius", 3072.0f);

// @f4 0x142a00350  shared/formulas/CombatAIFormulas_Settings.cpp:1239
// src: PC_PDB_2019 0x142a00350: fCombatFleeDistanceExterior. One definition, two functions: its dynamic initializer 0x142a00350 and its atexit
// destructor 0x142b86790.
SettingT<GameSettingCollection> fCombatFleeDistanceExterior("fCombatFleeDistanceExterior", 4096.0f);

// @f4 0x142a003c0  shared/formulas/CombatAIFormulas_Settings.cpp:1238
// src: PC_PDB_2019 0x142a003c0: fCombatFleeDistanceInterior. One definition, two functions: its dynamic initializer 0x142a003c0 and its atexit
// destructor 0x142b867d0.
SettingT<GameSettingCollection> fCombatFleeDistanceInterior("fCombatFleeDistanceInterior", 2048.0f);

// @f4 0x142a00430  shared/formulas/CombatAIFormulas_Settings.cpp:1232
// src: PC_PDB_2019 0x142a00430: fCombatFleeDoorDistanceMax. One definition, two functions: its dynamic initializer 0x142a00430 and its atexit
// destructor 0x142b86810.
SettingT<GameSettingCollection> fCombatFleeDoorDistanceMax("fCombatFleeDoorDistanceMax", 1024.0f);

// @f4 0x142a004a0  shared/formulas/CombatAIFormulas_Settings.cpp:1233
// src: PC_PDB_2019 0x142a004a0: fCombatFleeDoorTargetCheckDistance. One definition, two functions: its dynamic initializer 0x142a004a0 and its atexit
// destructor 0x142b86850.
SettingT<GameSettingCollection> fCombatFleeDoorTargetCheckDistance("fCombatFleeDoorTargetCheckDistance", 128.0f);

// @f4 0x142a00510  shared/formulas/CombatAIFormulas_Settings.cpp:1244
// src: PC_PDB_2019 0x142a00510: fCombatFleeInitialDoorRestrictChance. One definition, two functions: its dynamic initializer 0x142a00510 and its atexit
// destructor 0x142b86890.
SettingT<GameSettingCollection> fCombatFleeInitialDoorRestrictChance("fCombatFleeInitialDoorRestrictChance", 0.75f);

// @f4 0x142a00580  shared/formulas/CombatAIFormulas_Settings.cpp:1242
// src: PC_PDB_2019 0x142a00580: fCombatFleeLastDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a00580 and its atexit
// destructor 0x142b868d0.
SettingT<GameSettingCollection> fCombatFleeLastDoorRestrictTime("fCombatFleeLastDoorRestrictTime", 30.0f);

// @f4 0x142a005f0  shared/formulas/CombatAIFormulas_Settings.cpp:1245
// src: PC_PDB_2019 0x142a005f0: fCombatFleePanicChance. One definition, two functions: its dynamic initializer 0x142a005f0 and its atexit
// destructor 0x142b86910.
SettingT<GameSettingCollection> fCombatFleePanicChance("fCombatFleePanicChance", 0.5f);

// @f4 0x142a00660  shared/formulas/CombatAIFormulas_Settings.cpp:1240
// src: PC_PDB_2019 0x142a00660: fCombatFleeTargetAvoidRadius. One definition, two functions: its dynamic initializer 0x142a00660 and its atexit
// destructor 0x142b86950.
SettingT<GameSettingCollection> fCombatFleeTargetAvoidRadius("fCombatFleeTargetAvoidRadius", 256.0f);

// @f4 0x142a006d0  shared/formulas/CombatAIFormulas_Settings.cpp:1241
// src: PC_PDB_2019 0x142a006d0: fCombatFleeTargetGatherRadius. One definition, two functions: its dynamic initializer 0x142a006d0 and its atexit
// destructor 0x142b86990.
SettingT<GameSettingCollection> fCombatFleeTargetGatherRadius("fCombatFleeTargetGatherRadius", 3072.0f);

// @f4 0x142a00740  shared/formulas/CombatAIFormulas_Settings.cpp:1231
// src: PC_PDB_2019 0x142a00740: fCombatFleeUseDoorChance. One definition, two functions: its dynamic initializer 0x142a00740 and its atexit
// destructor 0x142b869d0.
SettingT<GameSettingCollection> fCombatFleeUseDoorChance("fCombatFleeUseDoorChance", 0.33f);

// @f4 0x142a007b0  shared/formulas/CombatAIFormulas_Settings.cpp:1243
// src: PC_PDB_2019 0x142a007b0: fCombatFleeUseDoorRestrictTime. One definition, two functions: its dynamic initializer 0x142a007b0 and its atexit
// destructor 0x142b86a10.
SettingT<GameSettingCollection> fCombatFleeUseDoorRestrictTime("fCombatFleeUseDoorRestrictTime", 15.0f);

// @f4 0x142a00820  shared/formulas/CombatAIFormulas_Settings.cpp:43
// src: PC_PDB_2019 0x142a00820: fCombatFlightEffectiveDistance. One definition, two functions: its dynamic initializer 0x142a00820 and its atexit
// destructor 0x142b86a50.
SettingT<GameSettingCollection> fCombatFlightEffectiveDistance("fCombatFlightEffectiveDistance", 512.0f);

// @f4 0x142a00890  shared/formulas/CombatAIFormulas_Settings.cpp:42
// src: PC_PDB_2019 0x142a00890: fCombatFlightMinimumRange. One definition, two functions: its dynamic initializer 0x142a00890 and its atexit
// destructor 0x142b86a90.
SettingT<GameSettingCollection> fCombatFlightMinimumRange("fCombatFlightMinimumRange", 1536.0f);

// @f4 0x142a00900  shared/formulas/CombatAIFormulas_Settings.cpp:996
// src: PC_PDB_2019 0x142a00900: fCombatFlyingAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a00900 and its atexit
// destructor 0x142b86ad0.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMax("fCombatFlyingAttackChanceMax", 1.0f);

// @f4 0x142a00970  shared/formulas/CombatAIFormulas_Settings.cpp:995
// src: PC_PDB_2019 0x142a00970: fCombatFlyingAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a00970 and its atexit
// destructor 0x142b86b10.
SettingT<GameSettingCollection> fCombatFlyingAttackChanceMin("fCombatFlyingAttackChanceMin", 0.0f);

// @f4 0x142a00a50  shared/formulas/CombatAIFormulas_Settings.cpp:1561
// src: PC_PDB_2019 0x142a00a50: fCombatFollowTargetAccelerationMult. One definition, two functions: its dynamic initializer 0x142a00a50 and its atexit
// destructor 0x142b86b90.
SettingT<GameSettingCollection> fCombatFollowTargetAccelerationMult("fCombatFollowTargetAccelerationMult", 5.0f);

// @f4 0x142a00ac0  shared/formulas/CombatAIFormulas_Settings.cpp:1555
// src: PC_PDB_2019 0x142a00ac0: fCombatFollowTargetAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00ac0 and its atexit
// destructor 0x142b86bd0.
SettingT<GameSettingCollection> fCombatFollowTargetAimConeAngle("fCombatFollowTargetAimConeAngle", 120.0f);

// @f4 0x142a00b30  shared/formulas/CombatAIFormulas_Settings.cpp:1556
// src: PC_PDB_2019 0x142a00b30: fCombatFollowTargetAvoidAimConeAngle. One definition, two functions: its dynamic initializer 0x142a00b30 and its atexit
// destructor 0x142b86c10.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidAimConeAngle("fCombatFollowTargetAvoidAimConeAngle", 90.0f);

// @f4 0x142a00ba0  shared/formulas/CombatAIFormulas_Settings.cpp:1557
// src: PC_PDB_2019 0x142a00ba0: fCombatFollowTargetAvoidDistanceMult. One definition, two functions: its dynamic initializer 0x142a00ba0 and its atexit
// destructor 0x142b86c50.
SettingT<GameSettingCollection> fCombatFollowTargetAvoidDistanceMult("fCombatFollowTargetAvoidDistanceMult", 1.0f);

// @f4 0x142a00c10  shared/formulas/CombatAIFormulas_Settings.cpp:1569
// src: PC_PDB_2019 0x142a00c10: fCombatFollowTargetCheckNearPathDistance. One definition, two functions: its dynamic initializer 0x142a00c10 and its atexit
// destructor 0x142b86c90.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistance("fCombatFollowTargetCheckNearPathDistance", 96.0f);

// @f4 0x142a00c80  shared/formulas/CombatAIFormulas_Settings.cpp:1570
// src: PC_PDB_2019 0x142a00c80: fCombatFollowTargetCheckNearPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a00c80 and its atexit
// destructor 0x142b86cd0.
SettingT<GameSettingCollection> fCombatFollowTargetCheckNearPathDistanceThreshold("fCombatFollowTargetCheckNearPathDistanceThreshold", 64.0f);

// @f4 0x142a00cf0  shared/formulas/CombatAIFormulas_Settings.cpp:1562
// src: PC_PDB_2019 0x142a00cf0: fCombatFollowTargetDecelerationMult. One definition, two functions: its dynamic initializer 0x142a00cf0 and its atexit
// destructor 0x142b86d10.
SettingT<GameSettingCollection> fCombatFollowTargetDecelerationMult("fCombatFollowTargetDecelerationMult", 5.0f);

// @f4 0x142a00d60  shared/formulas/CombatAIFormulas_Settings.cpp:1554
// src: PC_PDB_2019 0x142a00d60: fCombatFollowTargetDesiredGoalAngle. One definition, two functions: its dynamic initializer 0x142a00d60 and its atexit
// destructor 0x142b86d50.
SettingT<GameSettingCollection> fCombatFollowTargetDesiredGoalAngle("fCombatFollowTargetDesiredGoalAngle", 135.0f);

// @f4 0x142a00e40  shared/formulas/CombatAIFormulas_Settings.cpp:1568
// src: PC_PDB_2019 0x142a00e40: fCombatFollowTargetMatchAimDistanceMax. One definition, two functions: its dynamic initializer 0x142a00e40 and its atexit
// destructor 0x142b86dd0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMax("fCombatFollowTargetMatchAimDistanceMax", 1024.0f);

// @f4 0x142a00eb0  shared/formulas/CombatAIFormulas_Settings.cpp:1567
// src: PC_PDB_2019 0x142a00eb0: fCombatFollowTargetMatchAimDistanceMin. One definition, two functions: its dynamic initializer 0x142a00eb0 and its atexit
// destructor 0x142b86e10.
SettingT<GameSettingCollection> fCombatFollowTargetMatchAimDistanceMin("fCombatFollowTargetMatchAimDistanceMin", 768.0f);

// @f4 0x142a00f20  shared/formulas/CombatAIFormulas_Settings.cpp:1563
// src: PC_PDB_2019 0x142a00f20: fCombatFollowTargetMatchSpeedTime. One definition, two functions: its dynamic initializer 0x142a00f20 and its atexit
// destructor 0x142b86e50.
SettingT<GameSettingCollection> fCombatFollowTargetMatchSpeedTime("fCombatFollowTargetMatchSpeedTime", 0.5f);

// @f4 0x142a00f90  shared/formulas/CombatAIFormulas_Settings.cpp:1566
// src: PC_PDB_2019 0x142a00f90: fCombatFollowTargetMatchStanceDistanceMax. One definition, two functions: its dynamic initializer 0x142a00f90 and its atexit
// destructor 0x142b86e90.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMax("fCombatFollowTargetMatchStanceDistanceMax", 256.0f);

// @f4 0x142a01000  shared/formulas/CombatAIFormulas_Settings.cpp:1565
// src: PC_PDB_2019 0x142a01000: fCombatFollowTargetMatchStanceDistanceMin. One definition, two functions: its dynamic initializer 0x142a01000 and its atexit
// destructor 0x142b86ed0.
SettingT<GameSettingCollection> fCombatFollowTargetMatchStanceDistanceMin("fCombatFollowTargetMatchStanceDistanceMin", 128.0f);

// @f4 0x142a01070  shared/formulas/CombatAIFormulas_Settings.cpp:1558
// src: PC_PDB_2019 0x142a01070: fCombatFollowTargetMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a01070 and its atexit
// destructor 0x142b86f10.
SettingT<GameSettingCollection> fCombatFollowTargetMinDistanceMult("fCombatFollowTargetMinDistanceMult", 0.5f);

// @f4 0x142a010e0  shared/formulas/CombatAIFormulas_Settings.cpp:1559
// src: PC_PDB_2019 0x142a010e0: fCombatFollowTargetRetryTime. One definition, two functions: its dynamic initializer 0x142a010e0 and its atexit
// destructor 0x142b86f50.
SettingT<GameSettingCollection> fCombatFollowTargetRetryTime("fCombatFollowTargetRetryTime", 3.0f);

// @f4 0x142a01150  shared/formulas/CombatAIFormulas_Settings.cpp:1572
// src: PC_PDB_2019 0x142a01150: fCombatFollowTargetStationaryDistanceOffset. One definition, two functions: its dynamic initializer 0x142a01150 and its atexit
// destructor 0x142b86f90.
SettingT<GameSettingCollection> fCombatFollowTargetStationaryDistanceOffset("fCombatFollowTargetStationaryDistanceOffset", 192.0f);

// @f4 0x142a011c0  shared/formulas/CombatAIFormulas_Settings.cpp:1571
// src: PC_PDB_2019 0x142a011c0: fCombatFollowTargetStationarySpeedThreshold. One definition, two functions: its dynamic initializer 0x142a011c0 and its atexit
// destructor 0x142b86fd0.
SettingT<GameSettingCollection> fCombatFollowTargetStationarySpeedThreshold("fCombatFollowTargetStationarySpeedThreshold", 64.0f);

// @f4 0x142a01230  shared/formulas/CombatAIFormulas_Settings.cpp:1560
// src: PC_PDB_2019 0x142a01230: fCombatFollowTargetUpdateTime. One definition, two functions: its dynamic initializer 0x142a01230 and its atexit
// destructor 0x142b87010.
SettingT<GameSettingCollection> fCombatFollowTargetUpdateTime("fCombatFollowTargetUpdateTime", 0.1f);

// @f4 0x142a012a0  shared/formulas/CombatAIFormulas_Settings.cpp:984
// src: PC_PDB_2019 0x142a012a0: fCombatGroundAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a012a0 and its atexit
// destructor 0x142b87050.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMax("fCombatGroundAttackChanceMax", 1.0f);

// @f4 0x142a01310  shared/formulas/CombatAIFormulas_Settings.cpp:983
// src: PC_PDB_2019 0x142a01310: fCombatGroundAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a01310 and its atexit
// destructor 0x142b87090.
SettingT<GameSettingCollection> fCombatGroundAttackChanceMin("fCombatGroundAttackChanceMin", 0.0f);

// @f4 0x142a01380  shared/formulas/CombatAIFormulas_Settings.cpp:986
// src: PC_PDB_2019 0x142a01380: fCombatGroundAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a01380 and its atexit
// destructor 0x142b870d0.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMax("fCombatGroundAttackTimeMax", 15.0f);

// @f4 0x142a013f0  shared/formulas/CombatAIFormulas_Settings.cpp:985
// src: PC_PDB_2019 0x142a013f0: fCombatGroundAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a013f0 and its atexit
// destructor 0x142b87110.
SettingT<GameSettingCollection> fCombatGroundAttackTimeMin("fCombatGroundAttackTimeMin", 7.5f);

// @f4 0x142a01460  shared/formulas/CombatAIFormulas_Settings.cpp:83
// src: PC_PDB_2019 0x142a01460: fCombatGroupMemberKilledCommentDistance. One definition, two functions: its dynamic initializer 0x142a01460 and its atexit
// destructor 0x142b87150.
SettingT<GameSettingCollection> fCombatGroupMemberKilledCommentDistance("fCombatGroupMemberKilledCommentDistance", 1024.0f);

// @f4 0x142a014d0  shared/formulas/CombatAIFormulas_Settings.cpp:84
// src: PC_PDB_2019 0x142a014d0: fCombatGroupMemberKilledGlanceDistance. One definition, two functions: its dynamic initializer 0x142a014d0 and its atexit
// destructor 0x142b87190.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceDistance("fCombatGroupMemberKilledGlanceDistance", 256.0f);

// @f4 0x142a01540  shared/formulas/CombatAIFormulas_Settings.cpp:87
// src: PC_PDB_2019 0x142a01540: fCombatGroupMemberKilledGlanceStartTimeMax. One definition, two functions: its dynamic initializer 0x142a01540 and its atexit
// destructor 0x142b871d0.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMax("fCombatGroupMemberKilledGlanceStartTimeMax", 0.33f);

// @f4 0x142a015b0  shared/formulas/CombatAIFormulas_Settings.cpp:86
// src: PC_PDB_2019 0x142a015b0: fCombatGroupMemberKilledGlanceStartTimeMin. One definition, two functions: its dynamic initializer 0x142a015b0 and its atexit
// destructor 0x142b87210.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceStartTimeMin("fCombatGroupMemberKilledGlanceStartTimeMin", 0.0f);

// @f4 0x142a01690  shared/formulas/CombatAIFormulas_Settings.cpp:88
// src: PC_PDB_2019 0x142a01690: fCombatGroupMemberKilledGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a01690 and its atexit
// destructor 0x142b87290.
SettingT<GameSettingCollection> fCombatGroupMemberKilledGlanceTimeMin("fCombatGroupMemberKilledGlanceTimeMin", 0.33f);

// @f4 0x142a01700  shared/formulas/CombatAIFormulas_Settings.cpp:17
// src: PC_PDB_2019 0x142a01700: fCombatGroupOffensiveMultMin. One definition, two functions: its dynamic initializer 0x142a01700 and its atexit
// destructor 0x142b872d0.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMin("fCombatGroupOffensiveMultMin", 0.0f);

// @f4 0x142a01770  shared/formulas/CombatAIFormulas_Settings.cpp:18
// src: PC_PDB_2019 0x142a01770: fCombatGroupOffensiveMultMinimumAngle. One definition, two functions: its dynamic initializer 0x142a01770 and its atexit
// destructor 0x142b87310.
SettingT<GameSettingCollection> fCombatGroupOffensiveMultMinimumAngle("fCombatGroupOffensiveMultMinimumAngle", 20.0f);

// @f4 0x142a017e0  shared/formulas/CombatAIFormulas_Settings.cpp:81
// src: PC_PDB_2019 0x142a017e0: fCombatGroupUpdateInitialTime. One definition, two functions: its dynamic initializer 0x142a017e0 and its atexit
// destructor 0x142b87350.
SettingT<GameSettingCollection> fCombatGroupUpdateInitialTime("fCombatGroupUpdateInitialTime", 0.5f);

// @f4 0x142a01850  shared/formulas/CombatAIFormulas_Settings.cpp:80
// src: PC_PDB_2019 0x142a01850: fCombatGroupUpdateTime. One definition, two functions: its dynamic initializer 0x142a01850 and its atexit
// destructor 0x142b87390.
SettingT<GameSettingCollection> fCombatGroupUpdateTime("fCombatGroupUpdateTime", 1.0f);

// @f4 0x142a018c0  shared/formulas/CombatAIFormulas_Settings.cpp:55
// src: PC_PDB_2019 0x142a018c0: fCombatHideAttackedTimeThreshold. One definition, two functions: its dynamic initializer 0x142a018c0 and its atexit
// destructor 0x142b873d0.
SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold("fCombatHideAttackedTimeThreshold", 1.0f);

// @f4 0x142a01930  shared/formulas/CombatAIFormulas_Settings.cpp:60
// src: PC_PDB_2019 0x142a01930: fCombatHideCheckViewConeDistanceMax. One definition, two functions: its dynamic initializer 0x142a01930 and its atexit
// destructor 0x142b87410.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax("fCombatHideCheckViewConeDistanceMax", 4096.0f);

// @f4 0x142a019a0  shared/formulas/CombatAIFormulas_Settings.cpp:59
// src: PC_PDB_2019 0x142a019a0: fCombatHideCheckViewConeDistanceMin. One definition, two functions: its dynamic initializer 0x142a019a0 and its atexit
// destructor 0x142b87450.
SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin("fCombatHideCheckViewConeDistanceMin", 1024.0f);

// @f4 0x142a01a10  shared/formulas/CombatAIFormulas_Settings.cpp:1246
// src: PC_PDB_2019 0x142a01a10: fCombatHideFailedTargetDistance. One definition, two functions: its dynamic initializer 0x142a01a10 and its atexit
// destructor 0x142b87490.
SettingT<GameSettingCollection> fCombatHideFailedTargetDistance("fCombatHideFailedTargetDistance", 128.0f);

// @f4 0x142a01a80  shared/formulas/CombatAIFormulas_Settings.cpp:1247
// src: PC_PDB_2019 0x142a01a80: fCombatHideFailedTargetLOSDistance. One definition, two functions: its dynamic initializer 0x142a01a80 and its atexit
// destructor 0x142b874d0.
SettingT<GameSettingCollection> fCombatHideFailedTargetLOSDistance("fCombatHideFailedTargetLOSDistance", 384.0f);

// @f4 0x142a01af0  shared/formulas/CombatAIFormulas_Settings.cpp:1250
// src: PC_PDB_2019 0x142a01af0: fCombatHidePlayerTeammateDistanceMax. One definition, two functions: its dynamic initializer 0x142a01af0 and its atexit
// destructor 0x142b87510.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMax("fCombatHidePlayerTeammateDistanceMax", 384.0f);

// @f4 0x142a01b60  shared/formulas/CombatAIFormulas_Settings.cpp:1249
// src: PC_PDB_2019 0x142a01b60: fCombatHidePlayerTeammateDistanceMid. One definition, two functions: its dynamic initializer 0x142a01b60 and its atexit
// destructor 0x142b87550.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMid("fCombatHidePlayerTeammateDistanceMid", 256.0f);

// @f4 0x142a01bd0  shared/formulas/CombatAIFormulas_Settings.cpp:1248
// src: PC_PDB_2019 0x142a01bd0: fCombatHidePlayerTeammateDistanceMin. One definition, two functions: its dynamic initializer 0x142a01bd0 and its atexit
// destructor 0x142b87590.
SettingT<GameSettingCollection> fCombatHidePlayerTeammateDistanceMin("fCombatHidePlayerTeammateDistanceMin", 192.0f);

// @f4 0x142a01c40  shared/formulas/CombatAIFormulas_Settings.cpp:56
// src: PC_PDB_2019 0x142a01c40: fCombatHideUnreachableLocationDistance. One definition, two functions: its dynamic initializer 0x142a01c40 and its atexit
// destructor 0x142b875d0.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistance("fCombatHideUnreachableLocationDistance", 128.0f);

// @f4 0x142a01cb0  shared/formulas/CombatAIFormulas_Settings.cpp:57
// src: PC_PDB_2019 0x142a01cb0: fCombatHideUnreachableLocationDistancePlayer. One definition, two functions: its dynamic initializer 0x142a01cb0 and its atexit
// destructor 0x142b87610.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationDistancePlayer("fCombatHideUnreachableLocationDistancePlayer", 1536.0f);

// @f4 0x142a01d20  shared/formulas/CombatAIFormulas_Settings.cpp:58
// src: PC_PDB_2019 0x142a01d20: fCombatHideUnreachableLocationTargetDistanceMult. One definition, two functions: its dynamic initializer 0x142a01d20 and its atexit
// destructor 0x142b87650.
SettingT<GameSettingCollection> fCombatHideUnreachableLocationTargetDistanceMult("fCombatHideUnreachableLocationTargetDistanceMult", 1.0f);

// @f4 0x142a01d90  shared/formulas/CombatAIFormulas_Settings.cpp:973
// src: PC_PDB_2019 0x142a01d90: fCombatHoverChanceMax. One definition, two functions: its dynamic initializer 0x142a01d90 and its atexit
// destructor 0x142b87690.
SettingT<GameSettingCollection> fCombatHoverChanceMax("fCombatHoverChanceMax", 1.0f);

// @f4 0x142a01e00  shared/formulas/CombatAIFormulas_Settings.cpp:972
// src: PC_PDB_2019 0x142a01e00: fCombatHoverChanceMin. One definition, two functions: its dynamic initializer 0x142a01e00 and its atexit
// destructor 0x142b876d0.
SettingT<GameSettingCollection> fCombatHoverChanceMin("fCombatHoverChanceMin", 0.0f);

// @f4 0x142a01e70  shared/formulas/CombatAIFormulas_Settings.cpp:976
// src: PC_PDB_2019 0x142a01e70: fCombatHoverHeightMax. One definition, two functions: its dynamic initializer 0x142a01e70 and its atexit
// destructor 0x142b87710.
SettingT<GameSettingCollection> fCombatHoverHeightMax("fCombatHoverHeightMax", 1536.0f);

// @f4 0x142a01ee0  shared/formulas/CombatAIFormulas_Settings.cpp:975
// src: PC_PDB_2019 0x142a01ee0: fCombatHoverHeightMin. One definition, two functions: its dynamic initializer 0x142a01ee0 and its atexit
// destructor 0x142b87750.
SettingT<GameSettingCollection> fCombatHoverHeightMin("fCombatHoverHeightMin", 0.0f);

// @f4 0x142a01f50  shared/formulas/CombatAIFormulas_Settings.cpp:978
// src: PC_PDB_2019 0x142a01f50: fCombatHoverLOSLostTimeLimit. One definition, two functions: its dynamic initializer 0x142a01f50 and its atexit
// destructor 0x142b87790.
SettingT<GameSettingCollection> fCombatHoverLOSLostTimeLimit("fCombatHoverLOSLostTimeLimit", 5.0f);

// @f4 0x142a01fc0  shared/formulas/CombatAIFormulas_Settings.cpp:974
// src: PC_PDB_2019 0x142a01fc0: fCombatHoverOptimalRangeBufferDistance. One definition, two functions: its dynamic initializer 0x142a01fc0 and its atexit
// destructor 0x142b877d0.
SettingT<GameSettingCollection> fCombatHoverOptimalRangeBufferDistance("fCombatHoverOptimalRangeBufferDistance", 256.0f);

// @f4 0x142a02030  shared/formulas/CombatAIFormulas_Settings.cpp:982
// src: PC_PDB_2019 0x142a02030: fCombatHoverStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a02030 and its atexit
// destructor 0x142b87810.
SettingT<GameSettingCollection> fCombatHoverStrafeDistanceMin("fCombatHoverStrafeDistanceMin", 768.0f);

// @f4 0x142a02110  shared/formulas/CombatAIFormulas_Settings.cpp:980
// src: PC_PDB_2019 0x142a02110: fCombatHoverStrafeTimeMax. One definition, two functions: its dynamic initializer 0x142a02110 and its atexit
// destructor 0x142b87890.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMax("fCombatHoverStrafeTimeMax", 0.0f);

// @f4 0x142a02180  shared/formulas/CombatAIFormulas_Settings.cpp:979
// src: PC_PDB_2019 0x142a02180: fCombatHoverStrafeTimeMin. One definition, two functions: its dynamic initializer 0x142a02180 and its atexit
// destructor 0x142b878d0.
SettingT<GameSettingCollection> fCombatHoverStrafeTimeMin("fCombatHoverStrafeTimeMin", 0.0f);

// @f4 0x142a021f0  shared/formulas/CombatAIFormulas_Settings.cpp:971
// src: PC_PDB_2019 0x142a021f0: fCombatHoverTimeMax. One definition, two functions: its dynamic initializer 0x142a021f0 and its atexit
// destructor 0x142b87910.
SettingT<GameSettingCollection> fCombatHoverTimeMax("fCombatHoverTimeMax", 120.0f);

// @f4 0x142a02260  shared/formulas/CombatAIFormulas_Settings.cpp:970
// src: PC_PDB_2019 0x142a02260: fCombatHoverTimeMin. One definition, two functions: its dynamic initializer 0x142a02260 and its atexit
// destructor 0x142b87950.
SettingT<GameSettingCollection> fCombatHoverTimeMin("fCombatHoverTimeMin", 10.0f);

// @f4 0x142a022d0  shared/formulas/CombatAIFormulas_Settings.cpp:63
// src: PC_PDB_2019 0x142a022d0: fCombatInitialMovementDelayTime. One definition, two functions: its dynamic initializer 0x142a022d0 and its atexit
// destructor 0x142b87990.
SettingT<GameSettingCollection> fCombatInitialMovementDelayTime("fCombatInitialMovementDelayTime", 0.25f);

// @f4 0x142a02340  shared/formulas/CombatAIFormulas_Settings.cpp:1216
// src: PC_PDB_2019 0x142a02340: fCombatInventoryAttackRangeModifier. One definition, two functions: its dynamic initializer 0x142a02340 and its atexit
// destructor 0x142b879d0.
SettingT<GameSettingCollection> fCombatInventoryAttackRangeModifier("fmodifiedTargetAttackRange", 512.0f);

// @f4 0x142a023b0  shared/formulas/CombatAIFormulas_Settings.cpp:1208
// src: PC_PDB_2019 0x142a023b0: fCombatInventoryDesiredRangeScoreMultMax. One definition, two functions: its dynamic initializer 0x142a023b0 and its atexit
// destructor 0x142b87a10.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMax("fCombatInventoryDesiredRangeScoreMultMax", 10.0f);

// @f4 0x142a02420  shared/formulas/CombatAIFormulas_Settings.cpp:1207
// src: PC_PDB_2019 0x142a02420: fCombatInventoryDesiredRangeScoreMultMid. One definition, two functions: its dynamic initializer 0x142a02420 and its atexit
// destructor 0x142b87a50.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMid("fCombatInventoryDesiredRangeScoreMultMid", 2.0f);

// @f4 0x142a02490  shared/formulas/CombatAIFormulas_Settings.cpp:1206
// src: PC_PDB_2019 0x142a02490: fCombatInventoryDesiredRangeScoreMultMin. One definition, two functions: its dynamic initializer 0x142a02490 and its atexit
// destructor 0x142b87a90.
SettingT<GameSettingCollection> fCombatInventoryDesiredRangeScoreMultMin("fCombatInventoryDesiredRangeScoreMultMin", 1.5f);

// @f4 0x142a02500  shared/formulas/CombatAIFormulas_Settings.cpp:1222
// src: PC_PDB_2019 0x142a02500: fCombatInventoryDualWieldScorePenalty. One definition, two functions: its dynamic initializer 0x142a02500 and its atexit
// destructor 0x142b87ad0.
SettingT<GameSettingCollection> fCombatInventoryDualWieldScorePenalty("fCombatInventoryDualWieldScorePenalty", 0.01f);

// @f4 0x142a02570  shared/formulas/CombatAIFormulas_Settings.cpp:1215
// src: PC_PDB_2019 0x142a02570: fCombatInventoryEquipmentMinScoreMult. One definition, two functions: its dynamic initializer 0x142a02570 and its atexit
// destructor 0x142b87b10.
SettingT<GameSettingCollection> fCombatInventoryEquipmentMinScoreMult("fCombatInventoryEquipmentMinScoreMult", 0.1f);

// @f4 0x142a025e0  shared/formulas/CombatAIFormulas_Settings.cpp:1221
// src: PC_PDB_2019 0x142a025e0: fCombatInventoryEquippedScoreBonus. One definition, two functions: its dynamic initializer 0x142a025e0 and its atexit
// destructor 0x142b87b50.
SettingT<GameSettingCollection> fCombatInventoryEquippedScoreBonus("fCombatInventoryEquippedScoreBonus", 0.1f);

// @f4 0x142a02650  shared/formulas/CombatAIFormulas_Settings.cpp:1197
// src: PC_PDB_2019 0x142a02650: fCombatInventoryGrenadeEquipRange. One definition, two functions: its dynamic initializer 0x142a02650 and its atexit
// destructor 0x142b87b90.
SettingT<GameSettingCollection> fCombatInventoryGrenadeEquipRange("fCombatInventoryGrenadeEquipRange", 512.0f);

// @f4 0x142a026c0  shared/formulas/CombatAIFormulas_Settings.cpp:1203
// src: PC_PDB_2019 0x142a026c0: fCombatInventoryMaxRangeEquippedBonus. One definition, two functions: its dynamic initializer 0x142a026c0 and its atexit
// destructor 0x142b87bd0.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeEquippedBonus("fCombatInventoryMaxRangeEquippedBonus", 384.0f);

// @f4 0x142a02730  shared/formulas/CombatAIFormulas_Settings.cpp:1204
// src: PC_PDB_2019 0x142a02730: fCombatInventoryMaxRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02730 and its atexit
// destructor 0x142b87c10.
SettingT<GameSettingCollection> fCombatInventoryMaxRangeScoreMult("fCombatInventoryMaxRangeScoreMult", 0.1f);

// @f4 0x142a027a0  shared/formulas/CombatAIFormulas_Settings.cpp:1196
// src: PC_PDB_2019 0x142a027a0: fCombatInventoryMeleeEquipRange. One definition, two functions: its dynamic initializer 0x142a027a0 and its atexit
// destructor 0x142b87c50.
SettingT<GameSettingCollection> fCombatInventoryMeleeEquipRange("fCombatInventoryMeleeEquipRange", 256.0f);

// @f4 0x142a02810  shared/formulas/CombatAIFormulas_Settings.cpp:1192
// src: PC_PDB_2019 0x142a02810: fCombatInventoryMinEquipTimeBlock. One definition, two functions: its dynamic initializer 0x142a02810 and its atexit
// destructor 0x142b87c90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeBlock("fCombatInventoryMinEquipTimeBlock", 5.0f);

// @f4 0x142a02880  shared/formulas/CombatAIFormulas_Settings.cpp:1190
// src: PC_PDB_2019 0x142a02880: fCombatInventoryMinEquipTimeDefault. One definition, two functions: its dynamic initializer 0x142a02880 and its atexit
// destructor 0x142b87cd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeDefault("fCombatInventoryMinEquipTimeDefault", 0.0f);

// @f4 0x142a028f0  shared/formulas/CombatAIFormulas_Settings.cpp:1193
// src: PC_PDB_2019 0x142a028f0: fCombatInventoryMinEquipTimeMagic. One definition, two functions: its dynamic initializer 0x142a028f0 and its atexit
// destructor 0x142b87d10.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeMagic("fCombatInventoryMinEquipTimeMagic", 3.0f);

// @f4 0x142a029d0  shared/formulas/CombatAIFormulas_Settings.cpp:1195
// src: PC_PDB_2019 0x142a029d0: fCombatInventoryMinEquipTimeTorch. One definition, two functions: its dynamic initializer 0x142a029d0 and its atexit
// destructor 0x142b87d90.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeTorch("fCombatInventoryMinEquipTimeTorch", 5.0f);

// @f4 0x142a02a40  shared/formulas/CombatAIFormulas_Settings.cpp:1191
// src: PC_PDB_2019 0x142a02a40: fCombatInventoryMinEquipTimeWeapon. One definition, two functions: its dynamic initializer 0x142a02a40 and its atexit
// destructor 0x142b87dd0.
SettingT<GameSettingCollection> fCombatInventoryMinEquipTimeWeapon("fCombatInventoryMinEquipTimeWeapon", 5.0f);

// @f4 0x142a02ab0  shared/formulas/CombatAIFormulas_Settings.cpp:1205
// src: PC_PDB_2019 0x142a02ab0: fCombatInventoryMinRangeScoreMult. One definition, two functions: its dynamic initializer 0x142a02ab0 and its atexit
// destructor 0x142b87e10.
SettingT<GameSettingCollection> fCombatInventoryMinRangeScoreMult("fCombatInventoryMinRangeScoreMult", 0.1f);

// @f4 0x142a02b20  shared/formulas/CombatAIFormulas_Settings.cpp:1202
// src: PC_PDB_2019 0x142a02b20: fCombatInventoryMinRangeUnequippedBonus. One definition, two functions: its dynamic initializer 0x142a02b20 and its atexit
// destructor 0x142b87e50.
SettingT<GameSettingCollection> fCombatInventoryMinRangeUnequippedBonus("fCombatInventoryMinRangeUnequippedBonus", 256.0f);

// @f4 0x142a02b90  shared/formulas/CombatAIFormulas_Settings.cpp:1211
// src: PC_PDB_2019 0x142a02b90: fCombatInventoryOptimalRangeCollisionOffset. One definition, two functions: its dynamic initializer 0x142a02b90 and its atexit
// destructor 0x142b87e90.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeCollisionOffset("fCombatInventoryOptimalRangeCollisionOffset", 1.0f);

// @f4 0x142a02c00  shared/formulas/CombatAIFormulas_Settings.cpp:1210
// src: PC_PDB_2019 0x142a02c00: fCombatInventoryOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a02c00 and its atexit
// destructor 0x142b87ed0.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangeMultMin("fCombatInventoryOptimalRangeMultMin", 128.0f);

// @f4 0x142a02c70  shared/formulas/CombatAIFormulas_Settings.cpp:1209
// src: PC_PDB_2019 0x142a02c70: fCombatInventoryOptimalRangePercent. One definition, two functions: its dynamic initializer 0x142a02c70 and its atexit
// destructor 0x142b87f10.
SettingT<GameSettingCollection> fCombatInventoryOptimalRangePercent("fCombatInventoryOptimalRangePercent", 0.5f);

// @f4 0x142a02ce0  shared/formulas/CombatAIFormulas_Settings.cpp:1212
// src: PC_PDB_2019 0x142a02ce0: fCombatInventoryOptimalWeaponRangeDamagePercent. One definition, two functions: its dynamic initializer 0x142a02ce0 and its atexit
// destructor 0x142b87f50.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeDamagePercent("fCombatInventoryOptimalWeaponRangeDamagePercent", 0.75f);

// @f4 0x142a02d50  shared/formulas/CombatAIFormulas_Settings.cpp:1213
// src: PC_PDB_2019 0x142a02d50: fCombatInventoryOptimalWeaponRangeMax. One definition, two functions: its dynamic initializer 0x142a02d50 and its atexit
// destructor 0x142b87f90.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeMax("fCombatInventoryOptimalWeaponRangeMax", 3072.0f);

// @f4 0x142a02dc0  shared/formulas/CombatAIFormulas_Settings.cpp:1214
// src: PC_PDB_2019 0x142a02dc0: fCombatInventoryOptimalWeaponRangeScopeMax. One definition, two functions: its dynamic initializer 0x142a02dc0 and its atexit
// destructor 0x142b87fd0.
SettingT<GameSettingCollection> fCombatInventoryOptimalWeaponRangeScopeMax("fCombatInventoryOptimalWeaponRangeScopeMax", 4096.0f);

// @f4 0x142a02e30  shared/formulas/CombatAIFormulas_Settings.cpp:1220
// src: PC_PDB_2019 0x142a02e30: fCombatInventoryRangedScoreMult. One definition, two functions: its dynamic initializer 0x142a02e30 and its atexit
// destructor 0x142b88010.
SettingT<GameSettingCollection> fCombatInventoryRangedScoreMult("fCombatInventoryRangedScoreMult", 2.0f);

// @f4 0x142a02ea0  shared/formulas/CombatAIFormulas_Settings.cpp:1218
// src: PC_PDB_2019 0x142a02ea0: fCombatInventoryResourceCurrentRequiredMult. One definition, two functions: its dynamic initializer 0x142a02ea0 and its atexit
// destructor 0x142b88050.
SettingT<GameSettingCollection> fCombatInventoryResourceCurrentRequiredMult("fCombatInventoryResourceCurrentRequiredMult", 1.0f);

// @f4 0x142a02f10  shared/formulas/CombatAIFormulas_Settings.cpp:1217
// src: PC_PDB_2019 0x142a02f10: fCombatInventoryResourceDesiredRequiredMult. One definition, two functions: its dynamic initializer 0x142a02f10 and its atexit
// destructor 0x142b88090.
SettingT<GameSettingCollection> fCombatInventoryResourceDesiredRequiredMult("fCombatInventoryResourceDesiredRequiredMult", 2.0f);

// @f4 0x142a02f80  shared/formulas/CombatAIFormulas_Settings.cpp:1219
// src: PC_PDB_2019 0x142a02f80: fCombatInventoryResourceRegenTime. One definition, two functions: its dynamic initializer 0x142a02f80 and its atexit
// destructor 0x142b880d0.
SettingT<GameSettingCollection> fCombatInventoryResourceRegenTime("fCombatInventoryResourceRegenTime", 3.0f);

// @f4 0x142a03060  shared/formulas/CombatAIFormulas_Settings.cpp:1198
// src: PC_PDB_2019 0x142a03060: fCombatInventoryThrownEquipRange. One definition, two functions: its dynamic initializer 0x142a03060 and its atexit
// destructor 0x142b88150.
SettingT<GameSettingCollection> fCombatInventoryThrownEquipRange("fCombatInventoryThrownEquipRange", 512.0f);

// @f4 0x142a031b0  shared/formulas/CombatAIFormulas_Settings.cpp:993
// src: PC_PDB_2019 0x142a031b0: fCombatLandingSearchDistance. One definition, two functions: its dynamic initializer 0x142a031b0 and its atexit
// destructor 0x142b88210.
SettingT<GameSettingCollection> fCombatLandingSearchDistance("fCombatLandingSearchDistance", 6000.0f);

// @f4 0x142a03220  shared/formulas/CombatAIFormulas_Settings.cpp:992
// src: PC_PDB_2019 0x142a03220: fCombatLandingZoneDistance. One definition, two functions: its dynamic initializer 0x142a03220 and its atexit
// destructor 0x142b88250.
SettingT<GameSettingCollection> fCombatLandingZoneDistance("fCombatLandingZoneDistance", 6000.0f);

// @f4 0x142a03290  shared/formulas/CombatAIFormulas_Settings.cpp:73
// src: PC_PDB_2019 0x142a03290: fCombatLowCombatUpdateTime. One definition, two functions: its dynamic initializer 0x142a03290 and its atexit
// destructor 0x142b88290.
SettingT<GameSettingCollection> fCombatLowCombatUpdateTime("fCombatLowCombatUpdateTime", 1.0f);

// @f4 0x142a03300  shared/formulas/CombatAIFormulas_Settings.cpp:1081
// src: PC_PDB_2019 0x142a03300: fCombatMagicArmorDistanceMax. One definition, two functions: its dynamic initializer 0x142a03300 and its atexit
// destructor 0x142b882d0.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax("fCombatMagicArmorDistanceMax", 512.0f);

// @f4 0x142a03370  shared/formulas/CombatAIFormulas_Settings.cpp:1080
// src: PC_PDB_2019 0x142a03370: fCombatMagicArmorDistanceMin. One definition, two functions: its dynamic initializer 0x142a03370 and its atexit
// destructor 0x142b88310.
SettingT<GameSettingCollection> fCombatMagicArmorDistanceMin("fCombatMagicArmorDistanceMin", 256.0f);

// @f4 0x142a033e0  shared/formulas/CombatAIFormulas_Settings.cpp:1079
// src: PC_PDB_2019 0x142a033e0: fCombatMagicArmorMinCastTime. One definition, two functions: its dynamic initializer 0x142a033e0 and its atexit
// destructor 0x142b88350.
SettingT<GameSettingCollection> fCombatMagicArmorMinCastTime("fCombatMagicArmorMinCastTime", 15.0f);

// @f4 0x142a03450  shared/formulas/CombatAIFormulas_Settings.cpp:1076
// src: PC_PDB_2019 0x142a03450: fCombatMagicBoundItemDistance. One definition, two functions: its dynamic initializer 0x142a03450 and its atexit
// destructor 0x142b88390.
SettingT<GameSettingCollection> fCombatMagicBoundItemDistance("fCombatMagicBoundItemDistance", 1024.0f);

// @f4 0x142a034c0  shared/formulas/CombatAIFormulas_Settings.cpp:1010
// src: PC_PDB_2019 0x142a034c0: fCombatMagicBuffDuration. One definition, two functions: its dynamic initializer 0x142a034c0 and its atexit
// destructor 0x142b883d0.
SettingT<GameSettingCollection> fCombatMagicBuffDuration("fCombatMagicBuffDuration", 30.0f);

// @f4 0x142a03530  shared/formulas/CombatAIFormulas_Settings.cpp:1073
// src: PC_PDB_2019 0x142a03530: fCombatMagicChameleonMinCastTime. One definition, two functions: its dynamic initializer 0x142a03530 and its atexit
// destructor 0x142b88410.
SettingT<GameSettingCollection> fCombatMagicChameleonMinCastTime("fCombatMagicChameleonMinCastTime", 10.0f);

// @f4 0x142a035a0  shared/formulas/CombatAIFormulas_Settings.cpp:1063
// src: PC_PDB_2019 0x142a035a0: fCombatMagicCloakDistanceMax. One definition, two functions: its dynamic initializer 0x142a035a0 and its atexit
// destructor 0x142b88450.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMax("fCombatMagicCloakDistanceMax", 384.0f);

// @f4 0x142a03610  shared/formulas/CombatAIFormulas_Settings.cpp:1062
// src: PC_PDB_2019 0x142a03610: fCombatMagicCloakDistanceMin. One definition, two functions: its dynamic initializer 0x142a03610 and its atexit
// destructor 0x142b88490.
SettingT<GameSettingCollection> fCombatMagicCloakDistanceMin("fCombatMagicCloakDistanceMin", 128.0f);

// @f4 0x142a03680  shared/formulas/CombatAIFormulas_Settings.cpp:1061
// src: PC_PDB_2019 0x142a03680: fCombatMagicCloakMinCastTime. One definition, two functions: its dynamic initializer 0x142a03680 and its atexit
// destructor 0x142b884d0.
SettingT<GameSettingCollection> fCombatMagicCloakMinCastTime("fCombatMagicCloakMinCastTime", 5.0f);

// @f4 0x142a036f0  shared/formulas/CombatAIFormulas_Settings.cpp:1015
// src: PC_PDB_2019 0x142a036f0: fCombatMagicConcentrationAimVariance. One definition, two functions: its dynamic initializer 0x142a036f0 and its atexit
// destructor 0x142b88510.
SettingT<GameSettingCollection> fCombatMagicConcentrationAimVariance("fCombatMagicConcentrationAimVariance", 0.0f);

// @f4 0x142a03760  shared/formulas/CombatAIFormulas_Settings.cpp:1016
// src: PC_PDB_2019 0x142a03760: fCombatMagicConcentrationFiringArcMult. One definition, two functions: its dynamic initializer 0x142a03760 and its atexit
// destructor 0x142b88550.
SettingT<GameSettingCollection> fCombatMagicConcentrationFiringArcMult("fCombatMagicConcentrationFiringArcMult", 1.5f);

// @f4 0x142a037d0  shared/formulas/CombatAIFormulas_Settings.cpp:1007
// src: PC_PDB_2019 0x142a037d0: fCombatMagicConcentrationMinCastTime. One definition, two functions: its dynamic initializer 0x142a037d0 and its atexit
// destructor 0x142b88590.
SettingT<GameSettingCollection> fCombatMagicConcentrationMinCastTime("fCombatMagicConcentrationMinCastTime", 2.0f);

// @f4 0x142a03840  shared/formulas/CombatAIFormulas_Settings.cpp:1013
// src: PC_PDB_2019 0x142a03840: fCombatMagicConcentrationScoreDuration. One definition, two functions: its dynamic initializer 0x142a03840 and its atexit
// destructor 0x142b885d0.
SettingT<GameSettingCollection> fCombatMagicConcentrationScoreDuration("fCombatMagicConcentrationScoreDuration", 3.0f);

// @f4 0x142a038b0  shared/formulas/CombatAIFormulas_Settings.cpp:1005
// src: PC_PDB_2019 0x142a038b0: fCombatMagicDefaultLongDuration. One definition, two functions: its dynamic initializer 0x142a038b0 and its atexit
// destructor 0x142b88610.
SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration("fCombatMagicDefaultLongDuration", 30.0f);

// @f4 0x142a03920  shared/formulas/CombatAIFormulas_Settings.cpp:1004
// src: PC_PDB_2019 0x142a03920: fCombatMagicDefaultMinCastTime. One definition, two functions: its dynamic initializer 0x142a03920 and its atexit
// destructor 0x142b88650.
SettingT<GameSettingCollection> fCombatMagicDefaultMinCastTime("fCombatMagicDefaultMinCastTime", 1.0f);

// @f4 0x142a03990  shared/formulas/CombatAIFormulas_Settings.cpp:1006
// src: PC_PDB_2019 0x142a03990: fCombatMagicDefaultShortDuration. One definition, two functions: its dynamic initializer 0x142a03990 and its atexit
// destructor 0x142b88690.
SettingT<GameSettingCollection> fCombatMagicDefaultShortDuration("fCombatMagicDefaultShortDuration", 15.0f);

// @f4 0x142a03a00  shared/formulas/CombatAIFormulas_Settings.cpp:1057
// src: PC_PDB_2019 0x142a03a00: fCombatMagicDisarmDistance. One definition, two functions: its dynamic initializer 0x142a03a00 and its atexit
// destructor 0x142b886d0.
SettingT<GameSettingCollection> fCombatMagicDisarmDistance("fCombatMagicDisarmDistance", 256.0f);

// @f4 0x142a03a70  shared/formulas/CombatAIFormulas_Settings.cpp:1058
// src: PC_PDB_2019 0x142a03a70: fCombatMagicDisarmRestrictTime. One definition, two functions: its dynamic initializer 0x142a03a70 and its atexit
// destructor 0x142b88710.
SettingT<GameSettingCollection> fCombatMagicDisarmRestrictTime("fCombatMagicDisarmRestrictTime", 30.0f);

// @f4 0x142a03ca0  shared/formulas/CombatAIFormulas_Settings.cpp:1069
// src: PC_PDB_2019 0x142a03ca0: fCombatMagicInvisibilityMinCastTime. One definition, two functions: its dynamic initializer 0x142a03ca0 and its atexit
// destructor 0x142b88850.
SettingT<GameSettingCollection> fCombatMagicInvisibilityMinCastTime("fCombatMagicInvisibilityMinCastTime", 15.0f);

// @f4 0x142a03d10  shared/formulas/CombatAIFormulas_Settings.cpp:1066
// src: PC_PDB_2019 0x142a03d10: fCombatMagicLightMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d10 and its atexit
// destructor 0x142b88890.
SettingT<GameSettingCollection> fCombatMagicLightMinCastTime("fCombatMagicLightMinCastTime", 10.0f);

// @f4 0x142a03d80  shared/formulas/CombatAIFormulas_Settings.cpp:1031
// src: PC_PDB_2019 0x142a03d80: fCombatMagicOffensiveMinCastTime. One definition, two functions: its dynamic initializer 0x142a03d80 and its atexit
// destructor 0x142b888d0.
SettingT<GameSettingCollection> fCombatMagicOffensiveMinCastTime("fCombatMagicOffensiveMinCastTime", 3.0f);

// @f4 0x142a03df0  shared/formulas/CombatAIFormulas_Settings.cpp:1093
// src: PC_PDB_2019 0x142a03df0: fCombatMagicParalyzeDistance. One definition, two functions: its dynamic initializer 0x142a03df0 and its atexit
// destructor 0x142b88910.
SettingT<GameSettingCollection> fCombatMagicParalyzeDistance("fCombatMagicParalyzeDistance", 384.0f);

// @f4 0x142a03e60  shared/formulas/CombatAIFormulas_Settings.cpp:1092
// src: PC_PDB_2019 0x142a03e60: fCombatMagicParalyzeMinCastTime. One definition, two functions: its dynamic initializer 0x142a03e60 and its atexit
// destructor 0x142b88950.
SettingT<GameSettingCollection> fCombatMagicParalyzeMinCastTime("fCombatMagicParalyzeMinCastTime", 2.0f);

// @f4 0x142a03ed0  shared/formulas/CombatAIFormulas_Settings.cpp:1094
// src: PC_PDB_2019 0x142a03ed0: fCombatMagicParalyzeRestrictTime. One definition, two functions: its dynamic initializer 0x142a03ed0 and its atexit
// destructor 0x142b88990.
SettingT<GameSettingCollection> fCombatMagicParalyzeRestrictTime("fCombatMagicParalyzeRestrictTime", 30.0f);

// @f4 0x142a03f40  shared/formulas/CombatAIFormulas_Settings.cpp:1008
// src: PC_PDB_2019 0x142a03f40: fCombatMagicProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a03f40 and its atexit
// destructor 0x142b889d0.
SettingT<GameSettingCollection> fCombatMagicProjectileFiringArc("fCombatMagicProjectileFiringArc", 30.0f);

// @f4 0x142a03fb0  shared/formulas/CombatAIFormulas_Settings.cpp:1088
// src: PC_PDB_2019 0x142a03fb0: fCombatMagicReanimateDistance. One definition, two functions: its dynamic initializer 0x142a03fb0 and its atexit
// destructor 0x142b88a10.
SettingT<GameSettingCollection> fCombatMagicReanimateDistance("fCombatMagicReanimateDistance", 1024.0f);

// @f4 0x142a04020  shared/formulas/CombatAIFormulas_Settings.cpp:1087
// src: PC_PDB_2019 0x142a04020: fCombatMagicReanimateMinCastTime. One definition, two functions: its dynamic initializer 0x142a04020 and its atexit
// destructor 0x142b88a50.
SettingT<GameSettingCollection> fCombatMagicReanimateMinCastTime("fCombatMagicReanimateMinCastTime", 15.0f);

// @f4 0x142a04090  shared/formulas/CombatAIFormulas_Settings.cpp:1089
// src: PC_PDB_2019 0x142a04090: fCombatMagicReanimateRestrictTime. One definition, two functions: its dynamic initializer 0x142a04090 and its atexit
// destructor 0x142b88a90.
SettingT<GameSettingCollection> fCombatMagicReanimateRestrictTime("fCombatMagicReanimateRestrictTime", 30.0f);

// @f4 0x142a04100  shared/formulas/CombatAIFormulas_Settings.cpp:1052
// src: PC_PDB_2019 0x142a04100: fCombatMagicStaggerDistance. One definition, two functions: its dynamic initializer 0x142a04100 and its atexit
// destructor 0x142b88ad0.
SettingT<GameSettingCollection> fCombatMagicStaggerDistance("fCombatMagicStaggerDistance", 256.0f);

// @f4 0x142a04170  shared/formulas/CombatAIFormulas_Settings.cpp:1054
// src: PC_PDB_2019 0x142a04170: fCombatMagicStaggerRestrictTimeMax. One definition, two functions: its dynamic initializer 0x142a04170 and its atexit
// destructor 0x142b88b10.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMax("fCombatMagicStaggerRestrictTimeMax", 15.0f);

// @f4 0x142a041e0  shared/formulas/CombatAIFormulas_Settings.cpp:1053
// src: PC_PDB_2019 0x142a041e0: fCombatMagicStaggerRestrictTimeMin. One definition, two functions: its dynamic initializer 0x142a041e0 and its atexit
// destructor 0x142b88b50.
SettingT<GameSettingCollection> fCombatMagicStaggerRestrictTimeMin("fCombatMagicStaggerRestrictTimeMin", 7.5f);

// @f4 0x142a04250  shared/formulas/CombatAIFormulas_Settings.cpp:1042
// src: PC_PDB_2019 0x142a04250: fCombatMagicSummonMinCastTime. One definition, two functions: its dynamic initializer 0x142a04250 and its atexit
// destructor 0x142b88b90.
SettingT<GameSettingCollection> fCombatMagicSummonMinCastTime("fCombatMagicSummonMinCastTime", 15.0f);

// @f4 0x142a042c0  shared/formulas/CombatAIFormulas_Settings.cpp:1043
// src: PC_PDB_2019 0x142a042c0: fCombatMagicSummonRestrictTime. One definition, two functions: its dynamic initializer 0x142a042c0 and its atexit
// destructor 0x142b88bd0.
SettingT<GameSettingCollection> fCombatMagicSummonRestrictTime("fCombatMagicSummonRestrictTime", 30.0f);

// @f4 0x142a04330  shared/formulas/CombatAIFormulas_Settings.cpp:1009
// src: PC_PDB_2019 0x142a04330: fCombatMagicTacticalDuration. One definition, two functions: its dynamic initializer 0x142a04330 and its atexit
// destructor 0x142b88c10.
SettingT<GameSettingCollection> fCombatMagicTacticalDuration("fCombatMagicTacticalDuration", 30.0f);

// @f4 0x142a043a0  shared/formulas/CombatAIFormulas_Settings.cpp:1084
// src: PC_PDB_2019 0x142a043a0: fCombatMagicTargetEffectMinCastTime. One definition, two functions: its dynamic initializer 0x142a043a0 and its atexit
// destructor 0x142b88c50.
SettingT<GameSettingCollection> fCombatMagicTargetEffectMinCastTime("fCombatMagicTargetEffectMinCastTime", 10.0f);

// @f4 0x142a044f0  shared/formulas/CombatAIFormulas_Settings.cpp:1039
// src: PC_PDB_2019 0x142a044f0: fCombatMagicWardAttackReachMult. One definition, two functions: its dynamic initializer 0x142a044f0 and its atexit
// destructor 0x142b88d10.
SettingT<GameSettingCollection> fCombatMagicWardAttackReachMult("fCombatMagicWardAttackReachMult", 1.5f);

// @f4 0x142a04560  shared/formulas/CombatAIFormulas_Settings.cpp:1035
// src: PC_PDB_2019 0x142a04560: fCombatMagicWardCooldownTime. One definition, two functions: its dynamic initializer 0x142a04560 and its atexit
// destructor 0x142b88d50.
SettingT<GameSettingCollection> fCombatMagicWardCooldownTime("fCombatMagicWardCooldownTime", 1.0f);

// @f4 0x142a045d0  shared/formulas/CombatAIFormulas_Settings.cpp:1037
// src: PC_PDB_2019 0x142a045d0: fCombatMagicWardMagickaCastLimit. One definition, two functions: its dynamic initializer 0x142a045d0 and its atexit
// destructor 0x142b88d90.
SettingT<GameSettingCollection> fCombatMagicWardMagickaCastLimit("fCombatMagicWardMagickaCastLimit", 0.25f);

// @f4 0x142a04640  shared/formulas/CombatAIFormulas_Settings.cpp:1036
// src: PC_PDB_2019 0x142a04640: fCombatMagicWardMagickaEquipLimit. One definition, two functions: its dynamic initializer 0x142a04640 and its atexit
// destructor 0x142b88dd0.
SettingT<GameSettingCollection> fCombatMagicWardMagickaEquipLimit("fCombatMagicWardMagickaEquipLimit", 0.5f);

// @f4 0x142a046b0  shared/formulas/CombatAIFormulas_Settings.cpp:1034
// src: PC_PDB_2019 0x142a046b0: fCombatMagicWardMinCastTime. One definition, two functions: its dynamic initializer 0x142a046b0 and its atexit
// destructor 0x142b88e10.
SettingT<GameSettingCollection> fCombatMagicWardMinCastTime("fCombatMagicWardMinCastTime", 1.5f);

// @f4 0x142a04720  shared/formulas/CombatAIFormulas_Settings.cpp:475
// src: PC_PDB_2019 0x142a04720: fCombatMaintainOptimalRangeCheckPathTime. One definition, two functions: its dynamic initializer 0x142a04720 and its atexit
// destructor 0x142b88e50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime("fCombatMaintainOptimalRangeCheckPathTime", 0.5f);

// @f4 0x142a04790  shared/formulas/CombatAIFormulas_Settings.cpp:477
// src: PC_PDB_2019 0x142a04790: fCombatMaintainOptimalRangeDelayTime. One definition, two functions: its dynamic initializer 0x142a04790 and its atexit
// destructor 0x142b88e90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime("fCombatMaintainOptimalRangeDelayTime", 3.0f);

// @f4 0x142a04800  shared/formulas/CombatAIFormulas_Settings.cpp:476
// src: PC_PDB_2019 0x142a04800: fCombatMaintainOptimalRangeDistanceMin. One definition, two functions: its dynamic initializer 0x142a04800 and its atexit
// destructor 0x142b88ed0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDistanceMin("fCombatMaintainOptimalRangeDistanceMin", 64.0f);

// @f4 0x142a04870  shared/formulas/CombatAIFormulas_Settings.cpp:474
// src: PC_PDB_2019 0x142a04870: fCombatMaintainOptimalRangeFullSpeedRadius. One definition, two functions: its dynamic initializer 0x142a04870 and its atexit
// destructor 0x142b88f10.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeFullSpeedRadius("fCombatMaintainOptimalRangeFullSpeedRadius", 1536.0f);

// @f4 0x142a048e0  shared/formulas/CombatAIFormulas_Settings.cpp:468
// src: PC_PDB_2019 0x142a048e0: fCombatMaintainOptimalRangeLateralAimAngleMax. One definition, two functions: its dynamic initializer 0x142a048e0 and its atexit
// destructor 0x142b88f50.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMax("fCombatMaintainOptimalRangeLateralAimAngleMax", 12.0f);

// @f4 0x142a04950  shared/formulas/CombatAIFormulas_Settings.cpp:467
// src: PC_PDB_2019 0x142a04950: fCombatMaintainOptimalRangeLateralAimAngleMin. One definition, two functions: its dynamic initializer 0x142a04950 and its atexit
// destructor 0x142b88f90.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralAimAngleMin("fCombatMaintainOptimalRangeLateralAimAngleMin", 4.0f);

// @f4 0x142a049c0  shared/formulas/CombatAIFormulas_Settings.cpp:470
// src: PC_PDB_2019 0x142a049c0: fCombatMaintainOptimalRangeLateralHeadingAngle. One definition, two functions: its dynamic initializer 0x142a049c0 and its atexit
// destructor 0x142b88fd0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralHeadingAngle("fCombatMaintainOptimalRangeLateralHeadingAngle", 1.0f);

// @f4 0x142a04a30  shared/formulas/CombatAIFormulas_Settings.cpp:469
// src: PC_PDB_2019 0x142a04a30: fCombatMaintainOptimalRangeLateralRotateMult. One definition, two functions: its dynamic initializer 0x142a04a30 and its atexit
// destructor 0x142b89010.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLateralRotateMult("fCombatMaintainOptimalRangeLateralRotateMult", 2.0f);

// @f4 0x142a04aa0  shared/formulas/CombatAIFormulas_Settings.cpp:460
// src: PC_PDB_2019 0x142a04aa0: fCombatMaintainOptimalRangeLocationWidthMult. One definition, two functions: its dynamic initializer 0x142a04aa0 and its atexit
// destructor 0x142b89050.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeLocationWidthMult("fCombatMaintainOptimalRangeLocationWidthMult", 2.0f);

// @f4 0x142a04b10  shared/formulas/CombatAIFormulas_Settings.cpp:456
// src: PC_PDB_2019 0x142a04b10: fCombatMaintainOptimalRangeMaxBackwardAngle. One definition, two functions: its dynamic initializer 0x142a04b10 and its atexit
// destructor 0x142b89090.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle("fCombatMaintainOptimalRangeMaxBackwardAngle", 60.0f);

// @f4 0x142a04b80  shared/formulas/CombatAIFormulas_Settings.cpp:455
// src: PC_PDB_2019 0x142a04b80: fCombatMaintainOptimalRangeMaxForwardAngle. One definition, two functions: its dynamic initializer 0x142a04b80 and its atexit
// destructor 0x142b890d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle("fCombatMaintainOptimalRangeMaxForwardAngle", 30.0f);

// @f4 0x142a04bf0  shared/formulas/CombatAIFormulas_Settings.cpp:458
// src: PC_PDB_2019 0x142a04bf0: fCombatMaintainOptimalRangeMinBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04bf0 and its atexit
// destructor 0x142b89110.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinBackwardDistance("fCombatMaintainOptimalRangeMinBackwardDistance", 64.0f);

// @f4 0x142a04c60  shared/formulas/CombatAIFormulas_Settings.cpp:457
// src: PC_PDB_2019 0x142a04c60: fCombatMaintainOptimalRangeMinForwardDistance. One definition, two functions: its dynamic initializer 0x142a04c60 and its atexit
// destructor 0x142b89150.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMinForwardDistance("fCombatMaintainOptimalRangeMinForwardDistance", 512.0f);

// @f4 0x142a04cd0  shared/formulas/CombatAIFormulas_Settings.cpp:465
// src: PC_PDB_2019 0x142a04cd0: fCombatMaintainOptimalRangeOffsetAngle. One definition, two functions: its dynamic initializer 0x142a04cd0 and its atexit
// destructor 0x142b89190.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetAngle("fCombatMaintainOptimalRangeOffsetAngle", 8.0f);

// @f4 0x142a04d40  shared/formulas/CombatAIFormulas_Settings.cpp:466
// src: PC_PDB_2019 0x142a04d40: fCombatMaintainOptimalRangeOffsetMaxRotateMult. One definition, two functions: its dynamic initializer 0x142a04d40 and its atexit
// destructor 0x142b891d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeOffsetMaxRotateMult("fCombatMaintainOptimalRangeOffsetMaxRotateMult", 0.5f);

// @f4 0x142a04db0  shared/formulas/CombatAIFormulas_Settings.cpp:462
// src: PC_PDB_2019 0x142a04db0: fCombatMaintainOptimalRangeRepathBackwardDistance. One definition, two functions: its dynamic initializer 0x142a04db0 and its atexit
// destructor 0x142b89210.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathBackwardDistance("fCombatMaintainOptimalRangeRepathBackwardDistance", 256.0f);

// @f4 0x142a04e20  shared/formulas/CombatAIFormulas_Settings.cpp:461
// src: PC_PDB_2019 0x142a04e20: fCombatMaintainOptimalRangeRepathForwardDistance. One definition, two functions: its dynamic initializer 0x142a04e20 and its atexit
// destructor 0x142b89250.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance("fCombatMaintainOptimalRangeRepathForwardDistance", 128.0f);

// @f4 0x142a04e90  shared/formulas/CombatAIFormulas_Settings.cpp:463
// src: PC_PDB_2019 0x142a04e90: fCombatMaintainOptimalRangeRepathMinDistance. One definition, two functions: its dynamic initializer 0x142a04e90 and its atexit
// destructor 0x142b89290.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance("fCombatMaintainOptimalRangeRepathMinDistance", 192.0f);

// @f4 0x142a04f00  shared/formulas/CombatAIFormulas_Settings.cpp:464
// src: PC_PDB_2019 0x142a04f00: fCombatMaintainOptimalRangeRepathTime. One definition, two functions: its dynamic initializer 0x142a04f00 and its atexit
// destructor 0x142b892d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime("fCombatMaintainOptimalRangeRepathTime", 2.5f);

// @f4 0x142a04f70  shared/formulas/CombatAIFormulas_Settings.cpp:479
// src: PC_PDB_2019 0x142a04f70: fCombatMaintainOptimalRangeStopMultBackward. One definition, two functions: its dynamic initializer 0x142a04f70 and its atexit
// destructor 0x142b89310.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward("fCombatMaintainOptimalRangeStopMultBackward", 0.25f);

// @f4 0x142a04fe0  shared/formulas/CombatAIFormulas_Settings.cpp:478
// src: PC_PDB_2019 0x142a04fe0: fCombatMaintainOptimalRangeStopMultForward. One definition, two functions: its dynamic initializer 0x142a04fe0 and its atexit
// destructor 0x142b89350.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward("fCombatMaintainOptimalRangeStopMultForward", 0.75f);

// @f4 0x142a05050  shared/formulas/CombatAIFormulas_Settings.cpp:471
// src: PC_PDB_2019 0x142a05050: fCombatMaintainOptimalRangeSwitchDirectionAimAngle. One definition, two functions: its dynamic initializer 0x142a05050 and its atexit
// destructor 0x142b89390.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAimAngle("fCombatMaintainOptimalRangeSwitchDirectionAimAngle", 1.0f);

// @f4 0x142a050c0  shared/formulas/CombatAIFormulas_Settings.cpp:472
// src: PC_PDB_2019 0x142a050c0: fCombatMaintainOptimalRangeSwitchDirectionAngle. One definition, two functions: its dynamic initializer 0x142a050c0 and its atexit
// destructor 0x142b893d0.
SettingT<GameSettingCollection> fCombatMaintainOptimalRangeSwitchDirectionAngle("fCombatMaintainOptimalRangeSwitchDirectionAngle", 2.0f);

// @f4 0x142a051a0  shared/formulas/CombatAIFormulas_Settings.cpp:27
// src: PC_PDB_2019 0x142a051a0: fCombatMaximumOptimalRange. One definition, two functions: its dynamic initializer 0x142a051a0 and its atexit
// destructor 0x142b89450.
SettingT<GameSettingCollection> fCombatMaximumOptimalRange("fCombatMaximumOptimalRange", 4096.0f);

// @f4 0x142a05210  shared/formulas/CombatAIFormulas_Settings.cpp:30
// src: PC_PDB_2019 0x142a05210: fCombatMaximumOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05210 and its atexit
// destructor 0x142b89490.
SettingT<GameSettingCollection> fCombatMaximumOptimalRangeMultMax("fCombatMaximumOptimalRangeMultMax", 1.33f);

// @f4 0x142a05360  shared/formulas/CombatAIFormulas_Settings.cpp:25
// src: PC_PDB_2019 0x142a05360: fCombatMaximumProjectileRange. One definition, two functions: its dynamic initializer 0x142a05360 and its atexit
// destructor 0x142b89550.
SettingT<GameSettingCollection> fCombatMaximumProjectileRange("fCombatMaximumProjectileRange", 6400.0f);

// @f4 0x142a053d0  shared/formulas/CombatAIFormulas_Settings.cpp:26
// src: PC_PDB_2019 0x142a053d0: fCombatMaximumRange. One definition, two functions: its dynamic initializer 0x142a053d0 and its atexit
// destructor 0x142b89590.
SettingT<GameSettingCollection> fCombatMaximumRange("fCombatMaximumRange", 6400.0f);

// @f4 0x142a05440  shared/formulas/CombatAIFormulas_Settings.cpp:153
// src: PC_PDB_2019 0x142a05440: fCombatMeleeIdleQuickTime. One definition, two functions: its dynamic initializer 0x142a05440 and its atexit
// destructor 0x142b895d0.
SettingT<GameSettingCollection> fCombatMeleeIdleQuickTime("fCombatMeleeIdleQuickTime", 0.05f);

// @f4 0x142a05520  shared/formulas/CombatAIFormulas_Settings.cpp:151
// src: PC_PDB_2019 0x142a05520: fCombatMeleeTrackTargetDistanceMax. One definition, two functions: its dynamic initializer 0x142a05520 and its atexit
// destructor 0x142b89650.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMax("fCombatMeleeTrackTargetDistanceMax", 512.0f);

// @f4 0x142a05590  shared/formulas/CombatAIFormulas_Settings.cpp:150
// src: PC_PDB_2019 0x142a05590: fCombatMeleeTrackTargetDistanceMin. One definition, two functions: its dynamic initializer 0x142a05590 and its atexit
// destructor 0x142b89690.
SettingT<GameSettingCollection> fCombatMeleeTrackTargetDistanceMin("fCombatMeleeTrackTargetDistanceMin", 128.0f);

// @f4 0x142a056e0  shared/formulas/CombatAIFormulas_Settings.cpp:425
// src: PC_PDB_2019 0x142a056e0: fCombatOptimalActiveMaxRangeMax. One definition, two functions: its dynamic initializer 0x142a056e0 and its atexit
// destructor 0x142b89750.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeMax("fCombatOptimalActiveMaxRangeMax", 3072.0f);

// @f4 0x142a05750  shared/formulas/CombatAIFormulas_Settings.cpp:423
// src: PC_PDB_2019 0x142a05750: fCombatOptimalActiveMaxRangeOffset. One definition, two functions: its dynamic initializer 0x142a05750 and its atexit
// destructor 0x142b89790.
SettingT<GameSettingCollection> fCombatOptimalActiveMaxRangeOffset("fCombatOptimalActiveMaxRangeOffset", 0.0f);

// @f4 0x142a05830  shared/formulas/CombatAIFormulas_Settings.cpp:422
// src: PC_PDB_2019 0x142a05830: fCombatOptimalActiveMinRangeOffset. One definition, two functions: its dynamic initializer 0x142a05830 and its atexit
// destructor 0x142b89810.
SettingT<GameSettingCollection> fCombatOptimalActiveMinRangeOffset("fCombatOptimalActiveMinRangeOffset", 1024.0f);

// @f4 0x142a058a0  shared/formulas/CombatAIFormulas_Settings.cpp:420
// src: PC_PDB_2019 0x142a058a0: fCombatOptimalActiveMinimumRangeMax. One definition, two functions: its dynamic initializer 0x142a058a0 and its atexit
// destructor 0x142b89850.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMax("fCombatOptimalActiveMinimumRangeMax", 64.0f);

// @f4 0x142a05910  shared/formulas/CombatAIFormulas_Settings.cpp:419
// src: PC_PDB_2019 0x142a05910: fCombatOptimalActiveMinimumRangeMid. One definition, two functions: its dynamic initializer 0x142a05910 and its atexit
// destructor 0x142b89890.
SettingT<GameSettingCollection> fCombatOptimalActiveMinimumRangeMid("fCombatOptimalActiveMinimumRangeMid", 128.0f);

// @f4 0x142a059f0  shared/formulas/CombatAIFormulas_Settings.cpp:421
// src: PC_PDB_2019 0x142a059f0: fCombatOptimalActiveRangeActorOffset. One definition, two functions: its dynamic initializer 0x142a059f0 and its atexit
// destructor 0x142b89910.
SettingT<GameSettingCollection> fCombatOptimalActiveRangeActorOffset("fCombatOptimalActiveRangeActorOffset", 128.0f);

// @f4 0x142a05a60  shared/formulas/CombatAIFormulas_Settings.cpp:417
// src: PC_PDB_2019 0x142a05a60: fCombatOptimalMaxRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05a60 and its atexit
// destructor 0x142b89950.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMin("fCombatOptimalMaxRangeOffsetMin", 128.0f);

// @f4 0x142a05ad0  shared/formulas/CombatAIFormulas_Settings.cpp:415
// src: PC_PDB_2019 0x142a05ad0: fCombatOptimalMaxRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05ad0 and its atexit
// destructor 0x142b89990.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMax("fCombatOptimalMaxRangeOffsetMultMax", 0.25f);

// @f4 0x142a05b40  shared/formulas/CombatAIFormulas_Settings.cpp:414
// src: PC_PDB_2019 0x142a05b40: fCombatOptimalMaxRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05b40 and its atexit
// destructor 0x142b899d0.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMid("fCombatOptimalMaxRangeOffsetMultMid", 0.1f);

// @f4 0x142a05bb0  shared/formulas/CombatAIFormulas_Settings.cpp:413
// src: PC_PDB_2019 0x142a05bb0: fCombatOptimalMaxRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05bb0 and its atexit
// destructor 0x142b89a10.
SettingT<GameSettingCollection> fCombatOptimalMaxRangeOffsetMultMin("fCombatOptimalMaxRangeOffsetMultMin", 0.1f);

// @f4 0x142a05c20  shared/formulas/CombatAIFormulas_Settings.cpp:416
// src: PC_PDB_2019 0x142a05c20: fCombatOptimalMinRangeOffsetMin. One definition, two functions: its dynamic initializer 0x142a05c20 and its atexit
// destructor 0x142b89a50.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMin("fCombatOptimalMinRangeOffsetMin", 128.0f);

// @f4 0x142a05c90  shared/formulas/CombatAIFormulas_Settings.cpp:412
// src: PC_PDB_2019 0x142a05c90: fCombatOptimalMinRangeOffsetMultMax. One definition, two functions: its dynamic initializer 0x142a05c90 and its atexit
// destructor 0x142b89a90.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMax("fCombatOptimalMinRangeOffsetMultMax", 0.1f);

// @f4 0x142a05d00  shared/formulas/CombatAIFormulas_Settings.cpp:411
// src: PC_PDB_2019 0x142a05d00: fCombatOptimalMinRangeOffsetMultMid. One definition, two functions: its dynamic initializer 0x142a05d00 and its atexit
// destructor 0x142b89ad0.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMid("fCombatOptimalMinRangeOffsetMultMid", 0.1f);

// @f4 0x142a05d70  shared/formulas/CombatAIFormulas_Settings.cpp:410
// src: PC_PDB_2019 0x142a05d70: fCombatOptimalMinRangeOffsetMultMin. One definition, two functions: its dynamic initializer 0x142a05d70 and its atexit
// destructor 0x142b89b10.
SettingT<GameSettingCollection> fCombatOptimalMinRangeOffsetMultMin("fCombatOptimalMinRangeOffsetMultMin", 0.33f);

// @f4 0x142a05de0  shared/formulas/CombatAIFormulas_Settings.cpp:33
// src: PC_PDB_2019 0x142a05de0: fCombatOptimalRangeMultMax. One definition, two functions: its dynamic initializer 0x142a05de0 and its atexit
// destructor 0x142b89b50.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMax("fCombatOptimalRangeMultMax", 1.5f);

// @f4 0x142a05e50  shared/formulas/CombatAIFormulas_Settings.cpp:32
// src: PC_PDB_2019 0x142a05e50: fCombatOptimalRangeMultMid. One definition, two functions: its dynamic initializer 0x142a05e50 and its atexit
// destructor 0x142b89b90.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMid("fCombatOptimalRangeMultMid", 1.0f);

// @f4 0x142a05ec0  shared/formulas/CombatAIFormulas_Settings.cpp:31
// src: PC_PDB_2019 0x142a05ec0: fCombatOptimalRangeMultMin. One definition, two functions: its dynamic initializer 0x142a05ec0 and its atexit
// destructor 0x142b89bd0.
SettingT<GameSettingCollection> fCombatOptimalRangeMultMin("fCombatOptimalRangeMultMin", 0.1f);

// @f4 0x142a05f30  shared/formulas/CombatAIFormulas_Settings.cpp:37
// src: PC_PDB_2019 0x142a05f30: fCombatOptimalRangeTargetVisibilityMultMax. One definition, two functions: its dynamic initializer 0x142a05f30 and its atexit
// destructor 0x142b89c10.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMax("fCombatOptimalRangeTargetVisibilityMultMax", 1.0f);

// @f4 0x142a05fa0  shared/formulas/CombatAIFormulas_Settings.cpp:36
// src: PC_PDB_2019 0x142a05fa0: fCombatOptimalRangeTargetVisibilityMultMin. One definition, two functions: its dynamic initializer 0x142a05fa0 and its atexit
// destructor 0x142b89c50.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityMultMin("fCombatOptimalRangeTargetVisibilityMultMin", 0.33f);

// @f4 0x142a06010  shared/formulas/CombatAIFormulas_Settings.cpp:35
// src: PC_PDB_2019 0x142a06010: fCombatOptimalRangeTargetVisibilityThresholdMax. One definition, two functions: its dynamic initializer 0x142a06010 and its atexit
// destructor 0x142b89c90.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMax("fCombatOptimalRangeTargetVisibilityThresholdMax", 0.5f);

// @f4 0x142a06080  shared/formulas/CombatAIFormulas_Settings.cpp:34
// src: PC_PDB_2019 0x142a06080: fCombatOptimalRangeTargetVisibilityThresholdMin. One definition, two functions: its dynamic initializer 0x142a06080 and its atexit
// destructor 0x142b89cd0.
SettingT<GameSettingCollection> fCombatOptimalRangeTargetVisibilityThresholdMin("fCombatOptimalRangeTargetVisibilityThresholdMin", 0.0f);

// @f4 0x142a060f0  shared/formulas/CombatAIFormulas_Settings.cpp:965
// src: PC_PDB_2019 0x142a060f0: fCombatOrbitDistance. One definition, two functions: its dynamic initializer 0x142a060f0 and its atexit
// destructor 0x142b89d10.
SettingT<GameSettingCollection> fCombatOrbitDistance("fCombatOrbitDistance", 6000.0f);

// @f4 0x142a06160  shared/formulas/CombatAIFormulas_Settings.cpp:967
// src: PC_PDB_2019 0x142a06160: fCombatOrbitTimeMax. One definition, two functions: its dynamic initializer 0x142a06160 and its atexit
// destructor 0x142b89d50.
SettingT<GameSettingCollection> fCombatOrbitTimeMax("fCombatOrbitTimeMax", 12.0f);

// @f4 0x142a061d0  shared/formulas/CombatAIFormulas_Settings.cpp:966
// src: PC_PDB_2019 0x142a061d0: fCombatOrbitTimeMin. One definition, two functions: its dynamic initializer 0x142a061d0 and its atexit
// destructor 0x142b89d90.
SettingT<GameSettingCollection> fCombatOrbitTimeMin("fCombatOrbitTimeMin", 3.0f);

// @f4 0x142a06240  shared/formulas/CombatAIFormulas_Settings.cpp:1095
// src: PC_PDB_2019 0x142a06240: fCombatParalyzeTacticalDuration. One definition, two functions: its dynamic initializer 0x142a06240 and its atexit
// destructor 0x142b89dd0.
SettingT<GameSettingCollection> fCombatParalyzeTacticalDuration("fCombatParalyzeTacticalDuration", 10.0f);

// @f4 0x142a062b0  shared/formulas/CombatAIFormulas_Settings.cpp:179
// src: PC_PDB_2019 0x142a062b0: fCombatParryChanceMax. One definition, two functions: its dynamic initializer 0x142a062b0 and its atexit
// destructor 0x142b89e10.
SettingT<GameSettingCollection> fCombatParryChanceMax("fCombatParryChanceMax", 1.0f);

// @f4 0x142a06320  shared/formulas/CombatAIFormulas_Settings.cpp:178
// src: PC_PDB_2019 0x142a06320: fCombatParryChanceMin. One definition, two functions: its dynamic initializer 0x142a06320 and its atexit
// destructor 0x142b89e50.
SettingT<GameSettingCollection> fCombatParryChanceMin("fCombatParryChanceMin", 0.0f);

// @f4 0x142a06390  shared/formulas/CombatAIFormulas_Settings.cpp:1504
// src: PC_PDB_2019 0x142a06390: fCombatPathingAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06390 and its atexit
// destructor 0x142b89e90.
SettingT<GameSettingCollection> fCombatPathingAccelerationMult("fCombatPathingAccelerationMult", 2.0f);

// @f4 0x142a06400  shared/formulas/CombatAIFormulas_Settings.cpp:1498
// src: PC_PDB_2019 0x142a06400: fCombatPathingAddNodeMaxCost. One definition, two functions: its dynamic initializer 0x142a06400 and its atexit
// destructor 0x142b89ed0.
SettingT<GameSettingCollection> fCombatPathingAddNodeMaxCost("fCombatPathingAddNodeMaxCost", 1073741800.0f);

// @f4 0x142a06470  shared/formulas/CombatAIFormulas_Settings.cpp:1499
// src: PC_PDB_2019 0x142a06470: fCombatPathingCurvedPathSmoothingMult. One definition, two functions: its dynamic initializer 0x142a06470 and its atexit
// destructor 0x142b89f10.
SettingT<GameSettingCollection> fCombatPathingCurvedPathSmoothingMult("fCombatPathingCurvedPathSmoothingMult", 0.1f);

// @f4 0x142a064e0  shared/formulas/CombatAIFormulas_Settings.cpp:1505
// src: PC_PDB_2019 0x142a064e0: fCombatPathingDecelerationMult. One definition, two functions: its dynamic initializer 0x142a064e0 and its atexit
// destructor 0x142b89f50.
SettingT<GameSettingCollection> fCombatPathingDecelerationMult("fCombatPathingDecelerationMult", 2.0f);

// @f4 0x142a06550  shared/formulas/CombatAIFormulas_Settings.cpp:1495
// src: PC_PDB_2019 0x142a06550: fCombatPathingDefaultTargetHeight. One definition, two functions: its dynamic initializer 0x142a06550 and its atexit
// destructor 0x142b89f90.
SettingT<GameSettingCollection> fCombatPathingDefaultTargetHeight("fCombatPathingDefaultTargetHeight", 32.0f);

// @f4 0x142a065c0  shared/formulas/CombatAIFormulas_Settings.cpp:1523
// src: PC_PDB_2019 0x142a065c0: fCombatPathingFindValidNavmeshLocationBuffer. One definition, two functions: its dynamic initializer 0x142a065c0 and its atexit
// destructor 0x142b89fd0.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationBuffer("fCombatPathingFindValidNavmeshLocationBuffer", 16.0f);

// @f4 0x142a06630  shared/formulas/CombatAIFormulas_Settings.cpp:1522
// src: PC_PDB_2019 0x142a06630: fCombatPathingFindValidNavmeshLocationOffset. One definition, two functions: its dynamic initializer 0x142a06630 and its atexit
// destructor 0x142b8a010.
SettingT<GameSettingCollection> fCombatPathingFindValidNavmeshLocationOffset("fCombatPathingFindValidNavmeshLocationOffset", 0.01f);

// @f4 0x142a066a0  shared/formulas/CombatAIFormulas_Settings.cpp:1520
// src: PC_PDB_2019 0x142a066a0: fCombatPathingFloatHeightOffset. One definition, two functions: its dynamic initializer 0x142a066a0 and its atexit
// destructor 0x142b8a050.
SettingT<GameSettingCollection> fCombatPathingFloatHeightOffset("fCombatPathingFloatHeightOffset", 64.0f);

// @f4 0x142a06710  shared/formulas/CombatAIFormulas_Settings.cpp:1510
// src: PC_PDB_2019 0x142a06710: fCombatPathingGetPathDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a06710 and its atexit
// destructor 0x142b8a090.
SettingT<GameSettingCollection> fCombatPathingGetPathDistanceThreshold("fCombatPathingGetPathDistanceThreshold", 128.0f);

// @f4 0x142a06780  shared/formulas/CombatAIFormulas_Settings.cpp:1518
// src: PC_PDB_2019 0x142a06780: fCombatPathingGoalRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a06780 and its atexit
// destructor 0x142b8a0d0.
SettingT<GameSettingCollection> fCombatPathingGoalRayCastPathDistance("fCombatPathingGoalRayCastPathDistance", 512.0f);

// @f4 0x142a067f0  shared/formulas/CombatAIFormulas_Settings.cpp:1519
// src: PC_PDB_2019 0x142a067f0: fCombatPathingHeightOffsetMult. One definition, two functions: its dynamic initializer 0x142a067f0 and its atexit
// destructor 0x142b8a110.
SettingT<GameSettingCollection> fCombatPathingHeightOffsetMult("fCombatPathingHeightOffsetMult", 3.0f);

// @f4 0x142a06860  shared/formulas/CombatAIFormulas_Settings.cpp:1501
// src: PC_PDB_2019 0x142a06860: fCombatPathingIncompletePathMinDistance. One definition, two functions: its dynamic initializer 0x142a06860 and its atexit
// destructor 0x142b8a150.
SettingT<GameSettingCollection> fCombatPathingIncompletePathMinDistance("fCombatPathingIncompletePathMinDistance", 64.0f);

// @f4 0x142a068d0  shared/formulas/CombatAIFormulas_Settings.cpp:1511
// src: PC_PDB_2019 0x142a068d0: fCombatPathingInitialHeadingSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a068d0 and its atexit
// destructor 0x142b8a190.
SettingT<GameSettingCollection> fCombatPathingInitialHeadingSpeedThreshold("fCombatPathingInitialHeadingSpeedThreshold", 96.0f);

// @f4 0x142a06940  shared/formulas/CombatAIFormulas_Settings.cpp:1497
// src: PC_PDB_2019 0x142a06940: fCombatPathingLocationCenterOffsetMult. One definition, two functions: its dynamic initializer 0x142a06940 and its atexit
// destructor 0x142b8a1d0.
SettingT<GameSettingCollection> fCombatPathingLocationCenterOffsetMult("fCombatPathingLocationCenterOffsetMult", 0.02f);

// @f4 0x142a069b0  shared/formulas/CombatAIFormulas_Settings.cpp:1503
// src: PC_PDB_2019 0x142a069b0: fCombatPathingNormalizedRotationSpeed. One definition, two functions: its dynamic initializer 0x142a069b0 and its atexit
// destructor 0x142b8a210.
SettingT<GameSettingCollection> fCombatPathingNormalizedRotationSpeed("fCombatPathingNormalizedRotationSpeed", 2.25f);

// @f4 0x142a06a20  shared/formulas/CombatAIFormulas_Settings.cpp:1526
// src: PC_PDB_2019 0x142a06a20: fCombatPathingObstacleAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a06a20 and its atexit
// destructor 0x142b8a250.
SettingT<GameSettingCollection> fCombatPathingObstacleAvoidNodeCost("fCombatPathingObstacleAvoidNodeCost", 1.0f);

// @f4 0x142a06a90  shared/formulas/CombatAIFormulas_Settings.cpp:1525
// src: PC_PDB_2019 0x142a06a90: fCombatPathingPreferredAreaCostMult. One definition, two functions: its dynamic initializer 0x142a06a90 and its atexit
// destructor 0x142b8a290.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaCostMult("fCombatPathingPreferredAreaCostMult", 0.5f);

// @f4 0x142a06b00  shared/formulas/CombatAIFormulas_Settings.cpp:1524
// src: PC_PDB_2019 0x142a06b00: fCombatPathingPreferredAreaExitCost. One definition, two functions: its dynamic initializer 0x142a06b00 and its atexit
// destructor 0x142b8a2d0.
SettingT<GameSettingCollection> fCombatPathingPreferredAreaExitCost("fCombatPathingPreferredAreaExitCost", 256.0f);

// @f4 0x142a06b70  shared/formulas/CombatAIFormulas_Settings.cpp:1516
// src: PC_PDB_2019 0x142a06b70: fCombatPathingRefLocationUpdateDistance. One definition, two functions: its dynamic initializer 0x142a06b70 and its atexit
// destructor 0x142b8a310.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateDistance("fCombatPathingRefLocationUpdateDistance", 32.0f);

// @f4 0x142a06cc0  shared/formulas/CombatAIFormulas_Settings.cpp:1513
// src: PC_PDB_2019 0x142a06cc0: fCombatPathingRefLocationUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a06cc0 and its atexit
// destructor 0x142b8a3d0.
SettingT<GameSettingCollection> fCombatPathingRefLocationUpdateTimeMax("fCombatPathingRefLocationUpdateTimeMax", 2.5f);

// @f4 0x142a06da0  shared/formulas/CombatAIFormulas_Settings.cpp:1509
// src: PC_PDB_2019 0x142a06da0: fCombatPathingRetryWaitTime. One definition, two functions: its dynamic initializer 0x142a06da0 and its atexit
// destructor 0x142b8a450.
SettingT<GameSettingCollection> fCombatPathingRetryWaitTime("fCombatPathingRetryWaitTime", 0.25f);

// @f4 0x142a06e10  shared/formulas/CombatAIFormulas_Settings.cpp:1506
// src: PC_PDB_2019 0x142a06e10: fCombatPathingRotationAccelerationMult. One definition, two functions: its dynamic initializer 0x142a06e10 and its atexit
// destructor 0x142b8a490.
SettingT<GameSettingCollection> fCombatPathingRotationAccelerationMult("fCombatPathingRotationAccelerationMult", 2.0f);

// @f4 0x142a06ef0  shared/formulas/CombatAIFormulas_Settings.cpp:1538
// src: PC_PDB_2019 0x142a06ef0: fCombatPathingSpeedValueFastWalk. One definition, two functions: its dynamic initializer 0x142a06ef0 and its atexit
// destructor 0x142b8a510.
SettingT<GameSettingCollection> fCombatPathingSpeedValueFastWalk("fCombatPathingSpeedValueFastWalk", 1.167f);

// @f4 0x142a06f60  shared/formulas/CombatAIFormulas_Settings.cpp:1539
// src: PC_PDB_2019 0x142a06f60: fCombatPathingSpeedValueJog. One definition, two functions: its dynamic initializer 0x142a06f60 and its atexit
// destructor 0x142b8a550.
SettingT<GameSettingCollection> fCombatPathingSpeedValueJog("fCombatPathingSpeedValueJog", 1.33f);

// @f4 0x142a06fd0  shared/formulas/CombatAIFormulas_Settings.cpp:1536
// src: PC_PDB_2019 0x142a06fd0: fCombatPathingSpeedValueNone. One definition, two functions: its dynamic initializer 0x142a06fd0 and its atexit
// destructor 0x142b8a590.
SettingT<GameSettingCollection> fCombatPathingSpeedValueNone("fCombatPathingSpeedValueNone", 0.0f);

// @f4 0x142a07040  shared/formulas/CombatAIFormulas_Settings.cpp:1541
// src: PC_PDB_2019 0x142a07040: fCombatPathingSpeedValueRun. One definition, two functions: its dynamic initializer 0x142a07040 and its atexit
// destructor 0x142b8a5d0.
SettingT<GameSettingCollection> fCombatPathingSpeedValueRun("fCombatPathingSpeedValueRun", 2.0f);

// @f4 0x142a07200  shared/formulas/CombatAIFormulas_Settings.cpp:1507
// src: PC_PDB_2019 0x142a07200: fCombatPathingStopDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07200 and its atexit
// destructor 0x142b8a6d0.
SettingT<GameSettingCollection> fCombatPathingStopDecelerationMult("fCombatPathingStopDecelerationMult", 4.0f);

// @f4 0x142a07270  shared/formulas/CombatAIFormulas_Settings.cpp:1508
// src: PC_PDB_2019 0x142a07270: fCombatPathingStopImmediateDecelerationMult. One definition, two functions: its dynamic initializer 0x142a07270 and its atexit
// destructor 0x142b8a710.
SettingT<GameSettingCollection> fCombatPathingStopImmediateDecelerationMult("fCombatPathingStopImmediateDecelerationMult", 100000.0f);

// @f4 0x142a072e0  shared/formulas/CombatAIFormulas_Settings.cpp:1529
// src: PC_PDB_2019 0x142a072e0: fCombatPathingStraightPathCheckDistance. One definition, two functions: its dynamic initializer 0x142a072e0 and its atexit
// destructor 0x142b8a750.
SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance("fCombatPathingStraightPathCheckDistance", 384.0f);

// @f4 0x142a073c0  shared/formulas/CombatAIFormulas_Settings.cpp:1532
// src: PC_PDB_2019 0x142a073c0: fCombatPathingStraightPathRadiusMin. One definition, two functions: its dynamic initializer 0x142a073c0 and its atexit
// destructor 0x142b8a7d0.
SettingT<GameSettingCollection> fCombatPathingStraightPathRadiusMin("fCombatPathingStraightPathRadiusMin", 8.0f);

// @f4 0x142a07430  shared/formulas/CombatAIFormulas_Settings.cpp:1531
// src: PC_PDB_2019 0x142a07430: fCombatPathingStraightPathSideEndOffsetMult. One definition, two functions: its dynamic initializer 0x142a07430 and its atexit
// destructor 0x142b8a810.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideEndOffsetMult("fCombatPathingStraightPathSideEndOffsetMult", 1.0f);

// @f4 0x142a074a0  shared/formulas/CombatAIFormulas_Settings.cpp:1530
// src: PC_PDB_2019 0x142a074a0: fCombatPathingStraightPathSideStartOffsetMult. One definition, two functions: its dynamic initializer 0x142a074a0 and its atexit
// destructor 0x142b8a850.
SettingT<GameSettingCollection> fCombatPathingStraightPathSideStartOffsetMult("fCombatPathingStraightPathSideStartOffsetMult", 1.0f);

// @f4 0x142a07510  shared/formulas/CombatAIFormulas_Settings.cpp:1496
// src: PC_PDB_2019 0x142a07510: fCombatPathingStraightRayCastPathDistance. One definition, two functions: its dynamic initializer 0x142a07510 and its atexit
// destructor 0x142b8a890.
SettingT<GameSettingCollection> fCombatPathingStraightRayCastPathDistance("fCombatPathingStraightRayCastPathDistance", 1024.0f);

// @f4 0x142a07580  shared/formulas/CombatAIFormulas_Settings.cpp:1502
// src: PC_PDB_2019 0x142a07580: fCombatPathingTeleportNodeHeightOffset. One definition, two functions: its dynamic initializer 0x142a07580 and its atexit
// destructor 0x142b8a8d0.
SettingT<GameSettingCollection> fCombatPathingTeleportNodeHeightOffset("fCombatPathingTeleportNodeHeightOffset", -1024.0f);

// @f4 0x142a075f0  shared/formulas/CombatAIFormulas_Settings.cpp:1591
// src: PC_PDB_2019 0x142a075f0: fCombatPathingTunnelControllerUpdateTime. One definition, two functions: its dynamic initializer 0x142a075f0 and its atexit
// destructor 0x142b8a910.
SettingT<GameSettingCollection> fCombatPathingTunnelControllerUpdateTime("fCombatPathingTunnelControllerUpdateTime", 0.1f);

// @f4 0x142a07660  shared/formulas/CombatAIFormulas_Settings.cpp:1589
// src: PC_PDB_2019 0x142a07660: fCombatPathingTunnelExitSearchCost. One definition, two functions: its dynamic initializer 0x142a07660 and its atexit
// destructor 0x142b8a950.
SettingT<GameSettingCollection> fCombatPathingTunnelExitSearchCost("fCombatPathingTunnelExitSearchCost", 0.0f);

// @f4 0x142a076d0  shared/formulas/CombatAIFormulas_Settings.cpp:1597
// src: PC_PDB_2019 0x142a076d0: fCombatPathingTunnelHavokSearchDistance. One definition, two functions: its dynamic initializer 0x142a076d0 and its atexit
// destructor 0x142b8a990.
SettingT<GameSettingCollection> fCombatPathingTunnelHavokSearchDistance("fCombatPathingTunnelHavokSearchDistance", 2048.0f);

// @f4 0x142a07740  shared/formulas/CombatAIFormulas_Settings.cpp:1595
// src: PC_PDB_2019 0x142a07740: fCombatPathingTunnelMaximumTime. One definition, two functions: its dynamic initializer 0x142a07740 and its atexit
// destructor 0x142b8a9d0.
SettingT<GameSettingCollection> fCombatPathingTunnelMaximumTime("fCombatPathingTunnelMaximumTime", 7.5f);

// @f4 0x142a077b0  shared/formulas/CombatAIFormulas_Settings.cpp:1596
// src: PC_PDB_2019 0x142a077b0: fCombatPathingTunnelRestrictTime. One definition, two functions: its dynamic initializer 0x142a077b0 and its atexit
// destructor 0x142b8aa10.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictTime("fCombatPathingTunnelRestrictTime", 5.0f);

// @f4 0x142a07820  shared/formulas/CombatAIFormulas_Settings.cpp:1588
// src: PC_PDB_2019 0x142a07820: fCombatPathingTunnelRestrictedSearchCost. One definition, two functions: its dynamic initializer 0x142a07820 and its atexit
// destructor 0x142b8aa50.
SettingT<GameSettingCollection> fCombatPathingTunnelRestrictedSearchCost("fCombatPathingTunnelRestrictedSearchCost", 1536.0f);

// @f4 0x142a07890  shared/formulas/CombatAIFormulas_Settings.cpp:1587
// src: PC_PDB_2019 0x142a07890: fCombatPathingTunnelSearchCostDistanceMax. One definition, two functions: its dynamic initializer 0x142a07890 and its atexit
// destructor 0x142b8aa90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMax("fCombatPathingTunnelSearchCostDistanceMax", 768.0f);

// @f4 0x142a07900  shared/formulas/CombatAIFormulas_Settings.cpp:1586
// src: PC_PDB_2019 0x142a07900: fCombatPathingTunnelSearchCostDistanceMin. One definition, two functions: its dynamic initializer 0x142a07900 and its atexit
// destructor 0x142b8aad0.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostDistanceMin("fCombatPathingTunnelSearchCostDistanceMin", 256.0f);

// @f4 0x142a07970  shared/formulas/CombatAIFormulas_Settings.cpp:1585
// src: PC_PDB_2019 0x142a07970: fCombatPathingTunnelSearchCostMax. One definition, two functions: its dynamic initializer 0x142a07970 and its atexit
// destructor 0x142b8ab10.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMax("fCombatPathingTunnelSearchCostMax", 1024.0f);

// @f4 0x142a079e0  shared/formulas/CombatAIFormulas_Settings.cpp:1584
// src: PC_PDB_2019 0x142a079e0: fCombatPathingTunnelSearchCostMin. One definition, two functions: its dynamic initializer 0x142a079e0 and its atexit
// destructor 0x142b8ab50.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCostMin("fCombatPathingTunnelSearchCostMin", 384.0f);

// @f4 0x142a07a50  shared/formulas/CombatAIFormulas_Settings.cpp:1590
// src: PC_PDB_2019 0x142a07a50: fCombatPathingTunnelSearchCurvedPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a07a50 and its atexit
// destructor 0x142b8ab90.
SettingT<GameSettingCollection> fCombatPathingTunnelSearchCurvedPathDistanceMin("fCombatPathingTunnelSearchCurvedPathDistanceMin", 512.0f);

// @f4 0x142a07ac0  shared/formulas/CombatAIFormulas_Settings.cpp:1592
// src: PC_PDB_2019 0x142a07ac0: fCombatPathingTunnelSpeed. One definition, two functions: its dynamic initializer 0x142a07ac0 and its atexit
// destructor 0x142b8abd0.
SettingT<GameSettingCollection> fCombatPathingTunnelSpeed("fCombatPathingTunnelSpeed", 768.0f);

// @f4 0x142a07b30  shared/formulas/CombatAIFormulas_Settings.cpp:1594
// src: PC_PDB_2019 0x142a07b30: fCombatPathingTunnelTimeMax. One definition, two functions: its dynamic initializer 0x142a07b30 and its atexit
// destructor 0x142b8ac10.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMax("fCombatPathingTunnelTimeMax", 2.0f);

// @f4 0x142a07ba0  shared/formulas/CombatAIFormulas_Settings.cpp:1593
// src: PC_PDB_2019 0x142a07ba0: fCombatPathingTunnelTimeMin. One definition, two functions: its dynamic initializer 0x142a07ba0 and its atexit
// destructor 0x142b8ac50.
SettingT<GameSettingCollection> fCombatPathingTunnelTimeMin("fCombatPathingTunnelTimeMin", 0.5f);

// @f4 0x142a07c10  shared/formulas/CombatAIFormulas_Settings.cpp:1500
// src: PC_PDB_2019 0x142a07c10: fCombatPathingUpdatePathCostMult. One definition, two functions: its dynamic initializer 0x142a07c10 and its atexit
// destructor 0x142b8ac90.
SettingT<GameSettingCollection> fCombatPathingUpdatePathCostMult("fCombatPathingUpdatePathCostMult", 0.67f);

// @f4 0x142a07c80  shared/formulas/CombatAIFormulas_Settings.cpp:988
// src: PC_PDB_2019 0x142a07c80: fCombatPerchAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a07c80 and its atexit
// destructor 0x142b8acd0.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMax("fCombatPerchAttackChanceMax", 1.0f);

// @f4 0x142a07cf0  shared/formulas/CombatAIFormulas_Settings.cpp:987
// src: PC_PDB_2019 0x142a07cf0: fCombatPerchAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a07cf0 and its atexit
// destructor 0x142b8ad10.
SettingT<GameSettingCollection> fCombatPerchAttackChanceMin("fCombatPerchAttackChanceMin", 0.0f);

// @f4 0x142a07d60  shared/formulas/CombatAIFormulas_Settings.cpp:990
// src: PC_PDB_2019 0x142a07d60: fCombatPerchAttackTimeMax. One definition, two functions: its dynamic initializer 0x142a07d60 and its atexit
// destructor 0x142b8ad50.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMax("fCombatPerchAttackTimeMax", 15.0f);

// @f4 0x142a07dd0  shared/formulas/CombatAIFormulas_Settings.cpp:989
// src: PC_PDB_2019 0x142a07dd0: fCombatPerchAttackTimeMin. One definition, two functions: its dynamic initializer 0x142a07dd0 and its atexit
// destructor 0x142b8ad90.
SettingT<GameSettingCollection> fCombatPerchAttackTimeMin("fCombatPerchAttackTimeMin", 7.5f);

// @f4 0x142a07e40  shared/formulas/CombatAIFormulas_Settings.cpp:991
// src: PC_PDB_2019 0x142a07e40: fCombatPerchMaxTargetAngle. One definition, two functions: its dynamic initializer 0x142a07e40 and its atexit
// destructor 0x142b8add0.
SettingT<GameSettingCollection> fCombatPerchMaxTargetAngle("fCombatPerchMaxTargetAngle", 75.0f);

// @f4 0x142a07f20  shared/formulas/CombatAIFormulas_Settings.cpp:684
// src: PC_PDB_2019 0x142a07f20: fCombatPositionLOFMinimumRange. One definition, two functions: its dynamic initializer 0x142a07f20 and its atexit
// destructor 0x142b8ae50.
SettingT<GameSettingCollection> fCombatPositionLOFMinimumRange("fCombatPositionLOFMinimumRange", 384.0f);

// @f4 0x142a07f90  shared/formulas/CombatAIFormulas_Settings.cpp:682
// src: PC_PDB_2019 0x142a07f90: fCombatPositionRadiusBuffer. One definition, two functions: its dynamic initializer 0x142a07f90 and its atexit
// destructor 0x142b8ae90.
SettingT<GameSettingCollection> fCombatPositionRadiusBuffer("fCombatPositionRadiusBuffer", 8.0f);

// @f4 0x142a08000  shared/formulas/CombatAIFormulas_Settings.cpp:41
// src: PC_PDB_2019 0x142a08000: fCombatProjectileGrenadeMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08000 and its atexit
// destructor 0x142b8aed0.
SettingT<GameSettingCollection> fCombatProjectileGrenadeMaxRangeMult("fCombatProjectileGrenadeMaxRangeMult", 1.0f);

// @f4 0x142a08070  shared/formulas/CombatAIFormulas_Settings.cpp:40
// src: PC_PDB_2019 0x142a08070: fCombatProjectileMaxRangeMult. One definition, two functions: its dynamic initializer 0x142a08070 and its atexit
// destructor 0x142b8af10.
SettingT<GameSettingCollection> fCombatProjectileMaxRangeMult("fCombatProjectileMaxRangeMult", 0.9f);

// @f4 0x142a080e0  shared/formulas/CombatAIFormulas_Settings.cpp:74
// src: PC_PDB_2019 0x142a080e0: fCombatQuestActorOffNavmeshTimeThreshold. One definition, two functions: its dynamic initializer 0x142a080e0 and its atexit
// destructor 0x142b8af50.
SettingT<GameSettingCollection> fCombatQuestActorOffNavmeshTimeThreshold("fCombatQuestActorOffNavmeshTimeThreshold", 10.0f);

// @f4 0x142a08150  shared/formulas/CombatAIFormulas_Settings.cpp:39
// src: PC_PDB_2019 0x142a08150: fCombatRangeSize. One definition, two functions: its dynamic initializer 0x142a08150 and its atexit
// destructor 0x142b8af90.
SettingT<GameSettingCollection> fCombatRangeSize("fCombatRangeSize", 256.0f);

// @f4 0x142a081c0  shared/formulas/CombatAIFormulas_Settings.cpp:314
// src: PC_PDB_2019 0x142a081c0: fCombatRangedBowAimVariance. One definition, two functions: its dynamic initializer 0x142a081c0 and its atexit
// destructor 0x142b8afd0.
SettingT<GameSettingCollection> fCombatRangedBowAimVariance("fCombatRangedBowAimVariance", 0.9f);

// @f4 0x142a082a0  shared/formulas/CombatAIFormulas_Settings.cpp:306
// src: PC_PDB_2019 0x142a082a0: fCombatRangedBowAttackChanceLastAttackBonusTime. One definition, two functions: its dynamic initializer 0x142a082a0 and its atexit
// destructor 0x142b8b050.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceLastAttackBonusTime("fCombatRangedBowAttackChanceLastAttackBonusTime", 10.0f);

// @f4 0x142a08310  shared/formulas/CombatAIFormulas_Settings.cpp:305
// src: PC_PDB_2019 0x142a08310: fCombatRangedBowAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a08310 and its atexit
// destructor 0x142b8b090.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMax("fCombatRangedBowAttackChanceMax", 1.0f);

// @f4 0x142a08380  shared/formulas/CombatAIFormulas_Settings.cpp:304
// src: PC_PDB_2019 0x142a08380: fCombatRangedBowAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a08380 and its atexit
// destructor 0x142b8b0d0.
SettingT<GameSettingCollection> fCombatRangedBowAttackChanceMin("fCombatRangedBowAttackChanceMin", 0.05f);

// @f4 0x142a083f0  shared/formulas/CombatAIFormulas_Settings.cpp:310
// src: PC_PDB_2019 0x142a083f0: fCombatRangedBowAttackHoldTimeAbsoluteMin. One definition, two functions: its dynamic initializer 0x142a083f0 and its atexit
// destructor 0x142b8b110.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeAbsoluteMin("fCombatRangedBowAttackHoldTimeAbsoluteMin", 0.1f);

// @f4 0x142a08460  shared/formulas/CombatAIFormulas_Settings.cpp:309
// src: PC_PDB_2019 0x142a08460: fCombatRangedBowAttackHoldTimeMax. One definition, two functions: its dynamic initializer 0x142a08460 and its atexit
// destructor 0x142b8b150.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMax("fCombatRangedBowAttackHoldTimeMax", 1.5f);

// @f4 0x142a084d0  shared/formulas/CombatAIFormulas_Settings.cpp:308
// src: PC_PDB_2019 0x142a084d0: fCombatRangedBowAttackHoldTimeMin. One definition, two functions: its dynamic initializer 0x142a084d0 and its atexit
// destructor 0x142b8b190.
SettingT<GameSettingCollection> fCombatRangedBowAttackHoldTimeMin("fCombatRangedBowAttackHoldTimeMin", 0.25f);

// @f4 0x142a085b0  shared/formulas/CombatAIFormulas_Settings.cpp:312
// src: PC_PDB_2019 0x142a085b0: fCombatRangedBowAttackMaximumHoldTime. One definition, two functions: its dynamic initializer 0x142a085b0 and its atexit
// destructor 0x142b8b210.
SettingT<GameSettingCollection> fCombatRangedBowAttackMaximumHoldTime("fCombatRangedBowAttackMaximumHoldTime", 10.0f);

// @f4 0x142a08620  shared/formulas/CombatAIFormulas_Settings.cpp:313
// src: PC_PDB_2019 0x142a08620: fCombatRangedBowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08620 and its atexit
// destructor 0x142b8b250.
SettingT<GameSettingCollection> fCombatRangedBowProjectileFiringArc("fCombatRangedBowProjectileFiringArc", 30.0f);

// @f4 0x142a08690  shared/formulas/CombatAIFormulas_Settings.cpp:403
// src: PC_PDB_2019 0x142a08690: fCombatRangedDistance. One definition, two functions: its dynamic initializer 0x142a08690 and its atexit
// destructor 0x142b8b290.
SettingT<GameSettingCollection> fCombatRangedDistance("fCombatRangedDistance", 1024.0f);

// @f4 0x142a08770  shared/formulas/CombatAIFormulas_Settings.cpp:345
// src: PC_PDB_2019 0x142a08770: fCombatRangedGrenadeFlushTargetDelay. One definition, two functions: its dynamic initializer 0x142a08770 and its atexit
// destructor 0x142b8b310.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetDelay("fCombatRangedGrenadeFlushTargetDelay", 15.0f);

// @f4 0x142a087e0  shared/formulas/CombatAIFormulas_Settings.cpp:346
// src: PC_PDB_2019 0x142a087e0: fCombatRangedGrenadeFlushTargetGroupDelay. One definition, two functions: its dynamic initializer 0x142a087e0 and its atexit
// destructor 0x142b8b350.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetGroupDelay("fCombatRangedGrenadeFlushTargetGroupDelay", 5.0f);

// @f4 0x142a08850  shared/formulas/CombatAIFormulas_Settings.cpp:344
// src: PC_PDB_2019 0x142a08850: fCombatRangedGrenadeFlushTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a08850 and its atexit
// destructor 0x142b8b390.
SettingT<GameSettingCollection> fCombatRangedGrenadeFlushTargetLastSeenTime("fCombatRangedGrenadeFlushTargetLastSeenTime", 5.0f);

// @f4 0x142a088c0  shared/formulas/CombatAIFormulas_Settings.cpp:332
// src: PC_PDB_2019 0x142a088c0: fCombatRangedGrenadeProjectileDelay. One definition, two functions: its dynamic initializer 0x142a088c0 and its atexit
// destructor 0x142b8b3d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileDelay("fCombatRangedGrenadeProjectileDelay", 0.5f);

// @f4 0x142a08930  shared/formulas/CombatAIFormulas_Settings.cpp:331
// src: PC_PDB_2019 0x142a08930: fCombatRangedGrenadeProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a08930 and its atexit
// destructor 0x142b8b410.
SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc("fCombatRangedGrenadeProjectileFiringArc", 30.0f);

// @f4 0x142a089a0  shared/formulas/CombatAIFormulas_Settings.cpp:354
// src: PC_PDB_2019 0x142a089a0: fCombatRangedGrenadeSuppressChance. One definition, two functions: its dynamic initializer 0x142a089a0 and its atexit
// destructor 0x142b8b450.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance("fCombatRangedGrenadeSuppressChance", 0.75f);

// @f4 0x142a08a10  shared/formulas/CombatAIFormulas_Settings.cpp:355
// src: PC_PDB_2019 0x142a08a10: fCombatRangedGrenadeSuppressChanceSelf. One definition, two functions: its dynamic initializer 0x142a08a10 and its atexit
// destructor 0x142b8b490.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf("fCombatRangedGrenadeSuppressChanceSelf", 0.5f);

// @f4 0x142a08a80  shared/formulas/CombatAIFormulas_Settings.cpp:356
// src: PC_PDB_2019 0x142a08a80: fCombatRangedGrenadeSuppressScoreMult. One definition, two functions: its dynamic initializer 0x142a08a80 and its atexit
// destructor 0x142b8b4d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult("fCombatRangedGrenadeSuppressScoreMult", 0.25f);

// @f4 0x142a08af0  shared/formulas/CombatAIFormulas_Settings.cpp:353
// src: PC_PDB_2019 0x142a08af0: fCombatRangedGrenadeThrowAtGroupMinExplosionRadius. One definition, two functions: its dynamic initializer 0x142a08af0 and its atexit
// destructor 0x142b8b510.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowAtGroupMinExplosionRadius("fCombatRangedGrenadeThrowAtGroupMinExplosionRadius", 192.0f);

// @f4 0x142a08b60  shared/formulas/CombatAIFormulas_Settings.cpp:335
// src: PC_PDB_2019 0x142a08b60: fCombatRangedGrenadeThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a08b60 and its atexit
// destructor 0x142b8b550.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMax("fCombatRangedGrenadeThrowChanceMax", 0.05f);

// @f4 0x142a08bd0  shared/formulas/CombatAIFormulas_Settings.cpp:334
// src: PC_PDB_2019 0x142a08bd0: fCombatRangedGrenadeThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a08bd0 and its atexit
// destructor 0x142b8b590.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMin("fCombatRangedGrenadeThrowChanceMin", 0.0f);

// @f4 0x142a08c40  shared/formulas/CombatAIFormulas_Settings.cpp:341
// src: PC_PDB_2019 0x142a08c40: fCombatRangedGrenadeThrowChanceMultCover. One definition, two functions: its dynamic initializer 0x142a08c40 and its atexit
// destructor 0x142b8b5d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultCover("fCombatRangedGrenadeThrowChanceMultCover", 0.5f);

// @f4 0x142a08cb0  shared/formulas/CombatAIFormulas_Settings.cpp:338
// src: PC_PDB_2019 0x142a08cb0: fCombatRangedGrenadeThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a08cb0 and its atexit
// destructor 0x142b8b610.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultInitial("fCombatRangedGrenadeThrowChanceMultInitial", 2.0f);

// @f4 0x142a08d20  shared/formulas/CombatAIFormulas_Settings.cpp:343
// src: PC_PDB_2019 0x142a08d20: fCombatRangedGrenadeThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a08d20 and its atexit
// destructor 0x142b8b650.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultLimited("fCombatRangedGrenadeThrowChanceMultLimited", 0.25f);

// @f4 0x142a08d90  shared/formulas/CombatAIFormulas_Settings.cpp:337
// src: PC_PDB_2019 0x142a08d90: fCombatRangedGrenadeThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a08d90 and its atexit
// destructor 0x142b8b690.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMax("fCombatRangedGrenadeThrowChanceMultMax", 10.0f);

// @f4 0x142a08e00  shared/formulas/CombatAIFormulas_Settings.cpp:336
// src: PC_PDB_2019 0x142a08e00: fCombatRangedGrenadeThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a08e00 and its atexit
// destructor 0x142b8b6d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultMin("fCombatRangedGrenadeThrowChanceMultMin", 1.0f);

// @f4 0x142a08e70  shared/formulas/CombatAIFormulas_Settings.cpp:342
// src: PC_PDB_2019 0x142a08e70: fCombatRangedGrenadeThrowChanceMultSuppressing. One definition, two functions: its dynamic initializer 0x142a08e70 and its atexit
// destructor 0x142b8b710.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultSuppressing("fCombatRangedGrenadeThrowChanceMultSuppressing", 10.0f);

// @f4 0x142a08ee0  shared/formulas/CombatAIFormulas_Settings.cpp:340
// src: PC_PDB_2019 0x142a08ee0: fCombatRangedGrenadeThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a08ee0 and its atexit
// destructor 0x142b8b750.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowChanceMultTimeMax("fCombatRangedGrenadeThrowChanceMultTimeMax", 30.0f);

// @f4 0x142a08fc0  shared/formulas/CombatAIFormulas_Settings.cpp:347
// src: PC_PDB_2019 0x142a08fc0: fCombatRangedGrenadeThrowDelay. One definition, two functions: its dynamic initializer 0x142a08fc0 and its atexit
// destructor 0x142b8b7d0.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowDelay("fCombatRangedGrenadeThrowDelay", 7.5f);

// @f4 0x142a090a0  shared/formulas/CombatAIFormulas_Settings.cpp:350
// src: PC_PDB_2019 0x142a090a0: fCombatRangedGrenadeThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a090a0 and its atexit
// destructor 0x142b8b850.
SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange("fCombatRangedGrenadeThrowMinimumRange", 512.0f);

// @f4 0x142a09180  shared/formulas/CombatAIFormulas_Settings.cpp:293
// src: PC_PDB_2019 0x142a09180: fCombatRangedGunAccuracyExplosionRadiusMult. One definition, two functions: its dynamic initializer 0x142a09180 and its atexit
// destructor 0x142b8b8d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyExplosionRadiusMult("fCombatRangedGunAccuracyExplosionRadiusMult", 0.5f);

// @f4 0x142a091f0  shared/formulas/CombatAIFormulas_Settings.cpp:292
// src: PC_PDB_2019 0x142a091f0: fCombatRangedGunAccuracyMinAccuracy. One definition, two functions: its dynamic initializer 0x142a091f0 and its atexit
// destructor 0x142b8b910.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinAccuracy("fCombatRangedGunAccuracyMinAccuracy", 0.4f);

// @f4 0x142a09260  shared/formulas/CombatAIFormulas_Settings.cpp:298
// src: PC_PDB_2019 0x142a09260: fCombatRangedGunAccuracyMinFireConeSize. One definition, two functions: its dynamic initializer 0x142a09260 and its atexit
// destructor 0x142b8b950.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinFireConeSize("fCombatRangedGunAccuracyMinFireConeSize", 0.1f);

// @f4 0x142a092d0  shared/formulas/CombatAIFormulas_Settings.cpp:291
// src: PC_PDB_2019 0x142a092d0: fCombatRangedGunAccuracyMinRange. One definition, two functions: its dynamic initializer 0x142a092d0 and its atexit
// destructor 0x142b8b990.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMinRange("fCombatRangedGunAccuracyMinRange", 512.0f);

// @f4 0x142a09340  shared/formulas/CombatAIFormulas_Settings.cpp:299
// src: PC_PDB_2019 0x142a09340: fCombatRangedGunAccuracyMultipleProjectileMult. One definition, two functions: its dynamic initializer 0x142a09340 and its atexit
// destructor 0x142b8b9d0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyMultipleProjectileMult("fCombatRangedGunAccuracyMultipleProjectileMult", 1.33f);

// @f4 0x142a093b0  shared/formulas/CombatAIFormulas_Settings.cpp:296
// src: PC_PDB_2019 0x142a093b0: fCombatRangedGunAccuracyRoFCapacityThreshold. One definition, two functions: its dynamic initializer 0x142a093b0 and its atexit
// destructor 0x142b8ba10.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFCapacityThreshold("fCombatRangedGunAccuracyRoFCapacityThreshold", 100.0f);

// @f4 0x142a09420  shared/formulas/CombatAIFormulas_Settings.cpp:297
// src: PC_PDB_2019 0x142a09420: fCombatRangedGunAccuracyRoFMult. One definition, two functions: its dynamic initializer 0x142a09420 and its atexit
// destructor 0x142b8ba50.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFMult("fCombatRangedGunAccuracyRoFMult", 3.0f);

// @f4 0x142a09490  shared/formulas/CombatAIFormulas_Settings.cpp:295
// src: PC_PDB_2019 0x142a09490: fCombatRangedGunAccuracyRoFThreshold. One definition, two functions: its dynamic initializer 0x142a09490 and its atexit
// destructor 0x142b8ba90.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyRoFThreshold("fCombatRangedGunAccuracyRoFThreshold", 20.0f);

// @f4 0x142a09500  shared/formulas/CombatAIFormulas_Settings.cpp:294
// src: PC_PDB_2019 0x142a09500: fCombatRangedGunAccuracyTargetDefaultSize. One definition, two functions: its dynamic initializer 0x142a09500 and its atexit
// destructor 0x142b8bad0.
SettingT<GameSettingCollection> fCombatRangedGunAccuracyTargetDefaultSize("fCombatRangedGunAccuracyTargetDefaultSize", 32.0f);

// @f4 0x142a09570  shared/formulas/CombatAIFormulas_Settings.cpp:198
// src: PC_PDB_2019 0x142a09570: fCombatRangedGunAimVariance. One definition, two functions: its dynamic initializer 0x142a09570 and its atexit
// destructor 0x142b8bb10.
SettingT<GameSettingCollection> fCombatRangedGunAimVariance("fCombatRangedGunAimVariance", 0.9f);

// @f4 0x142a095e0  shared/formulas/CombatAIFormulas_Settings.cpp:194
// src: PC_PDB_2019 0x142a095e0: fCombatRangedGunAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a095e0 and its atexit
// destructor 0x142b8bb50.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMax("fCombatRangedGunAttackChanceMax", 1.0f);

// @f4 0x142a09650  shared/formulas/CombatAIFormulas_Settings.cpp:193
// src: PC_PDB_2019 0x142a09650: fCombatRangedGunAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a09650 and its atexit
// destructor 0x142b8bb90.
SettingT<GameSettingCollection> fCombatRangedGunAttackChanceMin("fCombatRangedGunAttackChanceMin", 0.1f);

// @f4 0x142a096c0  shared/formulas/CombatAIFormulas_Settings.cpp:207
// src: PC_PDB_2019 0x142a096c0: fCombatRangedGunAutomaticRecoilMax. One definition, two functions: its dynamic initializer 0x142a096c0 and its atexit
// destructor 0x142b8bbd0.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax("fCombatRangedGunAutomaticRecoilMax", 6.0f);

// @f4 0x142a09730  shared/formulas/CombatAIFormulas_Settings.cpp:206
// src: PC_PDB_2019 0x142a09730: fCombatRangedGunAutomaticRecoilMid. One definition, two functions: its dynamic initializer 0x142a09730 and its atexit
// destructor 0x142b8bc10.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid("fCombatRangedGunAutomaticRecoilMid", 3.0f);

// @f4 0x142a097a0  shared/formulas/CombatAIFormulas_Settings.cpp:205
// src: PC_PDB_2019 0x142a097a0: fCombatRangedGunAutomaticRecoilMin. One definition, two functions: its dynamic initializer 0x142a097a0 and its atexit
// destructor 0x142b8bc50.
SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin("fCombatRangedGunAutomaticRecoilMin", 0.0f);

// @f4 0x142a09810  shared/formulas/CombatAIFormulas_Settings.cpp:197
// src: PC_PDB_2019 0x142a09810: fCombatRangedGunBlindFireFiringArc. One definition, two functions: its dynamic initializer 0x142a09810 and its atexit
// destructor 0x142b8bc90.
SettingT<GameSettingCollection> fCombatRangedGunBlindFireFiringArc("fCombatRangedGunBlindFireFiringArc", 150.0f);

// @f4 0x142a09880  shared/formulas/CombatAIFormulas_Settings.cpp:243
// src: PC_PDB_2019 0x142a09880: fCombatRangedGunBurstFireCrippledMultipleMultMax. One definition, two functions: its dynamic initializer 0x142a09880 and its atexit
// destructor 0x142b8bcd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMax("fCombatRangedGunBurstFireCrippledMultipleMultMax", -0.67f);

// @f4 0x142a098f0  shared/formulas/CombatAIFormulas_Settings.cpp:242
// src: PC_PDB_2019 0x142a098f0: fCombatRangedGunBurstFireCrippledMultipleMultMin. One definition, two functions: its dynamic initializer 0x142a098f0 and its atexit
// destructor 0x142b8bd10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledMultipleMultMin("fCombatRangedGunBurstFireCrippledMultipleMultMin", -0.25f);

// @f4 0x142a09960  shared/formulas/CombatAIFormulas_Settings.cpp:241
// src: PC_PDB_2019 0x142a09960: fCombatRangedGunBurstFireCrippledSingleMultMax. One definition, two functions: its dynamic initializer 0x142a09960 and its atexit
// destructor 0x142b8bd50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMax("fCombatRangedGunBurstFireCrippledSingleMultMax", -0.33f);

// @f4 0x142a099d0  shared/formulas/CombatAIFormulas_Settings.cpp:240
// src: PC_PDB_2019 0x142a099d0: fCombatRangedGunBurstFireCrippledSingleMultMin. One definition, two functions: its dynamic initializer 0x142a099d0 and its atexit
// destructor 0x142b8bd90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireCrippledSingleMultMin("fCombatRangedGunBurstFireCrippledSingleMultMin", -0.16f);

// @f4 0x142a09a40  shared/formulas/CombatAIFormulas_Settings.cpp:233
// src: PC_PDB_2019 0x142a09a40: fCombatRangedGunBurstFireTimeContinuous. One definition, two functions: its dynamic initializer 0x142a09a40 and its atexit
// destructor 0x142b8bdd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeContinuous("fCombatRangedGunBurstFireTimeContinuous", 1000.0f);

// @f4 0x142a09ab0  shared/formulas/CombatAIFormulas_Settings.cpp:235
// src: PC_PDB_2019 0x142a09ab0: fCombatRangedGunBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a09ab0 and its atexit
// destructor 0x142b8be10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeDistanceMult("fCombatRangedGunBurstFireTimeDistanceMult", 0.2f);

// @f4 0x142a09b20  shared/formulas/CombatAIFormulas_Settings.cpp:232
// src: PC_PDB_2019 0x142a09b20: fCombatRangedGunBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a09b20 and its atexit
// destructor 0x142b8be50.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax("fCombatRangedGunBurstFireTimeMax", 10.0f);

// @f4 0x142a09b90  shared/formulas/CombatAIFormulas_Settings.cpp:239
// src: PC_PDB_2019 0x142a09b90: fCombatRangedGunBurstFireTimeMaxDistance. One definition, two functions: its dynamic initializer 0x142a09b90 and its atexit
// destructor 0x142b8be90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistance("fCombatRangedGunBurstFireTimeMaxDistance", 1536.0f);

// @f4 0x142a09c00  shared/formulas/CombatAIFormulas_Settings.cpp:237
// src: PC_PDB_2019 0x142a09c00: fCombatRangedGunBurstFireTimeMaxDistanceMult. One definition, two functions: its dynamic initializer 0x142a09c00 and its atexit
// destructor 0x142b8bed0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMaxDistanceMult("fCombatRangedGunBurstFireTimeMaxDistanceMult", 1.5f);

// @f4 0x142a09c70  shared/formulas/CombatAIFormulas_Settings.cpp:231
// src: PC_PDB_2019 0x142a09c70: fCombatRangedGunBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a09c70 and its atexit
// destructor 0x142b8bf10.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid("fCombatRangedGunBurstFireTimeMid", 1.0f);

// @f4 0x142a09d50  shared/formulas/CombatAIFormulas_Settings.cpp:238
// src: PC_PDB_2019 0x142a09d50: fCombatRangedGunBurstFireTimeMinDistance. One definition, two functions: its dynamic initializer 0x142a09d50 and its atexit
// destructor 0x142b8bf90.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistance("fCombatRangedGunBurstFireTimeMinDistance", 384.0f);

// @f4 0x142a09dc0  shared/formulas/CombatAIFormulas_Settings.cpp:236
// src: PC_PDB_2019 0x142a09dc0: fCombatRangedGunBurstFireTimeMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a09dc0 and its atexit
// destructor 0x142b8bfd0.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMinDistanceMult("fCombatRangedGunBurstFireTimeMinDistanceMult", 0.5f);

// @f4 0x142a09e30  shared/formulas/CombatAIFormulas_Settings.cpp:234
// src: PC_PDB_2019 0x142a09e30: fCombatRangedGunBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a09e30 and its atexit
// destructor 0x142b8c010.
SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeVarianceMult("fCombatRangedGunBurstFireTimeVarianceMult", 0.15f);

// @f4 0x142a09ea0  shared/formulas/CombatAIFormulas_Settings.cpp:209
// src: PC_PDB_2019 0x142a09ea0: fCombatRangedGunChargeCooldownTimeMult. One definition, two functions: its dynamic initializer 0x142a09ea0 and its atexit
// destructor 0x142b8c050.
SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult("fCombatRangedGunChargeCooldownTimeMult", 1.0f);

// @f4 0x142a09f10  shared/formulas/CombatAIFormulas_Settings.cpp:208
// src: PC_PDB_2019 0x142a09f10: fCombatRangedGunChargeFireTimeMult. One definition, two functions: its dynamic initializer 0x142a09f10 and its atexit
// destructor 0x142b8c090.
SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult("fCombatRangedGunChargeFireTimeMult", 8.0f);

// @f4 0x142a09f80  shared/formulas/CombatAIFormulas_Settings.cpp:260
// src: PC_PDB_2019 0x142a09f80: fCombatRangedGunCooldownCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a09f80 and its atexit
// destructor 0x142b8c0d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax("fCombatRangedGunCooldownCrippledMultipleTimeMax", 2.0f);

// @f4 0x142a09ff0  shared/formulas/CombatAIFormulas_Settings.cpp:259
// src: PC_PDB_2019 0x142a09ff0: fCombatRangedGunCooldownCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a09ff0 and its atexit
// destructor 0x142b8c110.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin("fCombatRangedGunCooldownCrippledMultipleTimeMin", 1.0f);

// @f4 0x142a0a060  shared/formulas/CombatAIFormulas_Settings.cpp:258
// src: PC_PDB_2019 0x142a0a060: fCombatRangedGunCooldownCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a060 and its atexit
// destructor 0x142b8c150.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax("fCombatRangedGunCooldownCrippledSingleTimeMax", 1.0f);

// @f4 0x142a0a0d0  shared/formulas/CombatAIFormulas_Settings.cpp:257
// src: PC_PDB_2019 0x142a0a0d0: fCombatRangedGunCooldownCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a0d0 and its atexit
// destructor 0x142b8c190.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin("fCombatRangedGunCooldownCrippledSingleTimeMin", 0.5f);

// @f4 0x142a0a140  shared/formulas/CombatAIFormulas_Settings.cpp:262
// src: PC_PDB_2019 0x142a0a140: fCombatRangedGunCooldownMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a140 and its atexit
// destructor 0x142b8c1d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax("fCombatRangedGunCooldownMovementSpeedMultMax", 1.5f);

// @f4 0x142a0a1b0  shared/formulas/CombatAIFormulas_Settings.cpp:261
// src: PC_PDB_2019 0x142a0a1b0: fCombatRangedGunCooldownMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a1b0 and its atexit
// destructor 0x142b8c210.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin("fCombatRangedGunCooldownMovementSpeedMultMin", 0.5f);

// @f4 0x142a0a220  shared/formulas/CombatAIFormulas_Settings.cpp:255
// src: PC_PDB_2019 0x142a0a220: fCombatRangedGunCooldownRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a220 and its atexit
// destructor 0x142b8c250.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax("fCombatRangedGunCooldownRecoilTimeMax", 1.5f);

// @f4 0x142a0a290  shared/formulas/CombatAIFormulas_Settings.cpp:254
// src: PC_PDB_2019 0x142a0a290: fCombatRangedGunCooldownRecoilTimeMid. One definition, two functions: its dynamic initializer 0x142a0a290 and its atexit
// destructor 0x142b8c290.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid("fCombatRangedGunCooldownRecoilTimeMid", 0.75f);

// @f4 0x142a0a300  shared/formulas/CombatAIFormulas_Settings.cpp:253
// src: PC_PDB_2019 0x142a0a300: fCombatRangedGunCooldownRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a300 and its atexit
// destructor 0x142b8c2d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin("fCombatRangedGunCooldownRecoilTimeMin", 0.4f);

// @f4 0x142a0a370  shared/formulas/CombatAIFormulas_Settings.cpp:252
// src: PC_PDB_2019 0x142a0a370: fCombatRangedGunCooldownTimeMax. One definition, two functions: its dynamic initializer 0x142a0a370 and its atexit
// destructor 0x142b8c310.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax("fCombatRangedGunCooldownTimeMax", 0.5f);

// @f4 0x142a0a3e0  shared/formulas/CombatAIFormulas_Settings.cpp:251
// src: PC_PDB_2019 0x142a0a3e0: fCombatRangedGunCooldownTimeMin. One definition, two functions: its dynamic initializer 0x142a0a3e0 and its atexit
// destructor 0x142b8c350.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin("fCombatRangedGunCooldownTimeMin", 0.0f);

// @f4 0x142a0a450  shared/formulas/CombatAIFormulas_Settings.cpp:256
// src: PC_PDB_2019 0x142a0a450: fCombatRangedGunCooldownTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0a450 and its atexit
// destructor 0x142b8c390.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult("fCombatRangedGunCooldownTimeVarianceMult", 0.33f);

// @f4 0x142a0a4c0  shared/formulas/CombatAIFormulas_Settings.cpp:265
// src: PC_PDB_2019 0x142a0a4c0: fCombatRangedGunFireChargeMultMax. One definition, two functions: its dynamic initializer 0x142a0a4c0 and its atexit
// destructor 0x142b8c3d0.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMax("fCombatRangedGunFireChargeMultMax", 1.0f);

// @f4 0x142a0a530  shared/formulas/CombatAIFormulas_Settings.cpp:264
// src: PC_PDB_2019 0x142a0a530: fCombatRangedGunFireChargeMultMin. One definition, two functions: its dynamic initializer 0x142a0a530 and its atexit
// destructor 0x142b8c410.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMin("fCombatRangedGunFireChargeMultMin", 0.5f);

// @f4 0x142a0a5a0  shared/formulas/CombatAIFormulas_Settings.cpp:267
// src: PC_PDB_2019 0x142a0a5a0: fCombatRangedGunFireChargeSuppressionMultMax. One definition, two functions: its dynamic initializer 0x142a0a5a0 and its atexit
// destructor 0x142b8c450.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMax("fCombatRangedGunFireChargeSuppressionMultMax", 0.25f);

// @f4 0x142a0a610  shared/formulas/CombatAIFormulas_Settings.cpp:266
// src: PC_PDB_2019 0x142a0a610: fCombatRangedGunFireChargeSuppressionMultMin. One definition, two functions: its dynamic initializer 0x142a0a610 and its atexit
// destructor 0x142b8c490.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMin("fCombatRangedGunFireChargeSuppressionMultMin", 0.1f);

// @f4 0x142a0a6f0  shared/formulas/CombatAIFormulas_Settings.cpp:218
// src: PC_PDB_2019 0x142a0a6f0: fCombatRangedGunFireWaitCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a6f0 and its atexit
// destructor 0x142b8c510.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMin("fCombatRangedGunFireWaitCrippledMultipleTimeMin", 1.0f);

// @f4 0x142a0a760  shared/formulas/CombatAIFormulas_Settings.cpp:217
// src: PC_PDB_2019 0x142a0a760: fCombatRangedGunFireWaitCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a760 and its atexit
// destructor 0x142b8c550.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMax("fCombatRangedGunFireWaitCrippledSingleTimeMax", 1.0f);

// @f4 0x142a0a7d0  shared/formulas/CombatAIFormulas_Settings.cpp:216
// src: PC_PDB_2019 0x142a0a7d0: fCombatRangedGunFireWaitCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a7d0 and its atexit
// destructor 0x142b8c590.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMin("fCombatRangedGunFireWaitCrippledSingleTimeMin", 0.5f);

// @f4 0x142a0a840  shared/formulas/CombatAIFormulas_Settings.cpp:223
// src: PC_PDB_2019 0x142a0a840: fCombatRangedGunFireWaitMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a840 and its atexit
// destructor 0x142b8c5d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMax("fCombatRangedGunFireWaitMovementSpeedMultMax", 1.5f);

// @f4 0x142a0a8b0  shared/formulas/CombatAIFormulas_Settings.cpp:222
// src: PC_PDB_2019 0x142a0a8b0: fCombatRangedGunFireWaitMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a8b0 and its atexit
// destructor 0x142b8c610.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMin("fCombatRangedGunFireWaitMovementSpeedMultMin", 0.5f);

// @f4 0x142a0aa00  shared/formulas/CombatAIFormulas_Settings.cpp:215
// src: PC_PDB_2019 0x142a0aa00: fCombatRangedGunFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0aa00 and its atexit
// destructor 0x142b8c6d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax("fCombatRangedGunFireWaitTimeMax", 2.0f);

// @f4 0x142a0aa70  shared/formulas/CombatAIFormulas_Settings.cpp:214
// src: PC_PDB_2019 0x142a0aa70: fCombatRangedGunFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0aa70 and its atexit
// destructor 0x142b8c710.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin("fCombatRangedGunFireWaitTimeMin", 0.0f);

// @f4 0x142a0aae0  shared/formulas/CombatAIFormulas_Settings.cpp:212
// src: PC_PDB_2019 0x142a0aae0: fCombatRangedGunMovementSpeedMax. One definition, two functions: its dynamic initializer 0x142a0aae0 and its atexit
// destructor 0x142b8c750.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax("fCombatRangedGunMovementSpeedMax", 250.0f);

// @f4 0x142a0ab50  shared/formulas/CombatAIFormulas_Settings.cpp:211
// src: PC_PDB_2019 0x142a0ab50: fCombatRangedGunMovementSpeedMin. One definition, two functions: its dynamic initializer 0x142a0ab50 and its atexit
// destructor 0x142b8c790.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin("fCombatRangedGunMovementSpeedMin", 100.0f);

// @f4 0x142a0abc0  shared/formulas/CombatAIFormulas_Settings.cpp:210
// src: PC_PDB_2019 0x142a0abc0: fCombatRangedGunMovementSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a0abc0 and its atexit
// destructor 0x142b8c7d0.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold("fCombatRangedGunMovementSpeedThreshold", 32.0f);

// @f4 0x142a0ac30  shared/formulas/CombatAIFormulas_Settings.cpp:195
// src: PC_PDB_2019 0x142a0ac30: fCombatRangedGunProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0ac30 and its atexit
// destructor 0x142b8c810.
SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc("fCombatRangedGunProjectileFiringArc", 30.0f);

// @f4 0x142a0ad10  shared/formulas/CombatAIFormulas_Settings.cpp:274
// src: PC_PDB_2019 0x142a0ad10: fCombatRangedGunReadyHeadingAngleMin. One definition, two functions: its dynamic initializer 0x142a0ad10 and its atexit
// destructor 0x142b8c890.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMin("fCombatRangedGunReadyHeadingAngleMin", 30.0f);

// @f4 0x142a0ad80  shared/formulas/CombatAIFormulas_Settings.cpp:286
// src: PC_PDB_2019 0x142a0ad80: fCombatRangedGunReloadBehindCoverChanceMax. One definition, two functions: its dynamic initializer 0x142a0ad80 and its atexit
// destructor 0x142b8c8d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax("fCombatRangedGunReloadBehindCoverChanceMax", 1.0f);

// @f4 0x142a0adf0  shared/formulas/CombatAIFormulas_Settings.cpp:285
// src: PC_PDB_2019 0x142a0adf0: fCombatRangedGunReloadBehindCoverChanceMid. One definition, two functions: its dynamic initializer 0x142a0adf0 and its atexit
// destructor 0x142b8c910.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid("fCombatRangedGunReloadBehindCoverChanceMid", 0.75f);

// @f4 0x142a0ae60  shared/formulas/CombatAIFormulas_Settings.cpp:284
// src: PC_PDB_2019 0x142a0ae60: fCombatRangedGunReloadBehindCoverChanceMin. One definition, two functions: its dynamic initializer 0x142a0ae60 and its atexit
// destructor 0x142b8c950.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin("fCombatRangedGunReloadBehindCoverChanceMin", 0.0f);

// @f4 0x142a0aed0  shared/formulas/CombatAIFormulas_Settings.cpp:289
// src: PC_PDB_2019 0x142a0aed0: fCombatRangedGunReloadBehindCoverShuffleChance. One definition, two functions: its dynamic initializer 0x142a0aed0 and its atexit
// destructor 0x142b8c990.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverShuffleChance("fCombatRangedGunReloadBehindCoverShuffleChance", 1.0f);

// @f4 0x142a0af40  shared/formulas/CombatAIFormulas_Settings.cpp:288
// src: PC_PDB_2019 0x142a0af40: fCombatRangedGunReloadBehindCoverWidthMultMax. One definition, two functions: its dynamic initializer 0x142a0af40 and its atexit
// destructor 0x142b8c9d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMax("fCombatRangedGunReloadBehindCoverWidthMultMax", 3.0f);

// @f4 0x142a0afb0  shared/formulas/CombatAIFormulas_Settings.cpp:287
// src: PC_PDB_2019 0x142a0afb0: fCombatRangedGunReloadBehindCoverWidthMultMin. One definition, two functions: its dynamic initializer 0x142a0afb0 and its atexit
// destructor 0x142b8ca10.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMin("fCombatRangedGunReloadBehindCoverWidthMultMin", 1.0f);

// @f4 0x142a0b020  shared/formulas/CombatAIFormulas_Settings.cpp:282
// src: PC_PDB_2019 0x142a0b020: fCombatRangedGunReloadChargingChance. One definition, two functions: its dynamic initializer 0x142a0b020 and its atexit
// destructor 0x142b8ca50.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingChance("fCombatRangedGunReloadChargingChance", 0.75f);

// @f4 0x142a0b090  shared/formulas/CombatAIFormulas_Settings.cpp:281
// src: PC_PDB_2019 0x142a0b090: fCombatRangedGunReloadChargingClipPercent. One definition, two functions: its dynamic initializer 0x142a0b090 and its atexit
// destructor 0x142b8ca90.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent("fCombatRangedGunReloadChargingClipPercent", 1.0f);

// @f4 0x142a0b170  shared/formulas/CombatAIFormulas_Settings.cpp:283
// src: PC_PDB_2019 0x142a0b170: fCombatRangedGunReloadTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b170 and its atexit
// destructor 0x142b8cb10.
SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime("fCombatRangedGunReloadTargetLastSeenTime", 1.0f);

// @f4 0x142a0b1e0  shared/formulas/CombatAIFormulas_Settings.cpp:204
// src: PC_PDB_2019 0x142a0b1e0: fCombatRangedGunSemiAutoRecoilMax. One definition, two functions: its dynamic initializer 0x142a0b1e0 and its atexit
// destructor 0x142b8cb50.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax("fCombatRangedGunSemiAutoRecoilMax", 10.0f);

// @f4 0x142a0b250  shared/formulas/CombatAIFormulas_Settings.cpp:203
// src: PC_PDB_2019 0x142a0b250: fCombatRangedGunSemiAutoRecoilMin. One definition, two functions: its dynamic initializer 0x142a0b250 and its atexit
// destructor 0x142b8cb90.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin("fCombatRangedGunSemiAutoRecoilMin", 1.0f);

// @f4 0x142a0b2c0  shared/formulas/CombatAIFormulas_Settings.cpp:191
// src: PC_PDB_2019 0x142a0b2c0: fCombatRangedGunShotTime. One definition, two functions: its dynamic initializer 0x142a0b2c0 and its atexit
// destructor 0x142b8cbd0.
SettingT<GameSettingCollection> fCombatRangedGunShotTime("fCombatRangedGunShotTime", 0.1f);

// @f4 0x142a0b330  shared/formulas/CombatAIFormulas_Settings.cpp:278
// src: PC_PDB_2019 0x142a0b330: fCombatRangedGunSightedDistanceMax. One definition, two functions: its dynamic initializer 0x142a0b330 and its atexit
// destructor 0x142b8cc10.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMax("fCombatRangedGunSightedDistanceMax", 768.0f);

// @f4 0x142a0b3a0  shared/formulas/CombatAIFormulas_Settings.cpp:277
// src: PC_PDB_2019 0x142a0b3a0: fCombatRangedGunSightedDistanceMin. One definition, two functions: its dynamic initializer 0x142a0b3a0 and its atexit
// destructor 0x142b8cc50.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMin("fCombatRangedGunSightedDistanceMin", 512.0f);

// @f4 0x142a0b410  shared/formulas/CombatAIFormulas_Settings.cpp:276
// src: PC_PDB_2019 0x142a0b410: fCombatRangedGunSightedLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b410 and its atexit
// destructor 0x142b8cc90.
SettingT<GameSettingCollection> fCombatRangedGunSightedLastSeenTime("fCombatRangedGunSightedLastSeenTime", 5.0f);

// @f4 0x142a0b480  shared/formulas/CombatAIFormulas_Settings.cpp:248
// src: PC_PDB_2019 0x142a0b480: fCombatRangedGunSuppressionBurstFireTimeContinuousMax. One definition, two functions: its dynamic initializer 0x142a0b480 and its atexit
// destructor 0x142b8ccd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMax("fCombatRangedGunSuppressionBurstFireTimeContinuousMax", 6.0f);

// @f4 0x142a0b4f0  shared/formulas/CombatAIFormulas_Settings.cpp:247
// src: PC_PDB_2019 0x142a0b4f0: fCombatRangedGunSuppressionBurstFireTimeContinuousMin. One definition, two functions: its dynamic initializer 0x142a0b4f0 and its atexit
// destructor 0x142b8cd10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMin("fCombatRangedGunSuppressionBurstFireTimeContinuousMin", 3.0f);

// @f4 0x142a0b560  shared/formulas/CombatAIFormulas_Settings.cpp:249
// src: PC_PDB_2019 0x142a0b560: fCombatRangedGunSuppressionBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a0b560 and its atexit
// destructor 0x142b8cd50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeDistanceMult("fCombatRangedGunSuppressionBurstFireTimeDistanceMult", 0.25f);

// @f4 0x142a0b5d0  shared/formulas/CombatAIFormulas_Settings.cpp:246
// src: PC_PDB_2019 0x142a0b5d0: fCombatRangedGunSuppressionBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a0b5d0 and its atexit
// destructor 0x142b8cd90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMax("fCombatRangedGunSuppressionBurstFireTimeMax", 3.0f);

// @f4 0x142a0b6b0  shared/formulas/CombatAIFormulas_Settings.cpp:244
// src: PC_PDB_2019 0x142a0b6b0: fCombatRangedGunSuppressionBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a0b6b0 and its atexit
// destructor 0x142b8ce10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMin("fCombatRangedGunSuppressionBurstFireTimeMin", 1.5f);

// @f4 0x142a0b720  shared/formulas/CombatAIFormulas_Settings.cpp:250
// src: PC_PDB_2019 0x142a0b720: fCombatRangedGunSuppressionBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0b720 and its atexit
// destructor 0x142b8ce50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeVarianceMult("fCombatRangedGunSuppressionBurstFireTimeVarianceMult", 0.25f);

// @f4 0x142a0b790  shared/formulas/CombatAIFormulas_Settings.cpp:228
// src: PC_PDB_2019 0x142a0b790: fCombatRangedGunSuppressionFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0b790 and its atexit
// destructor 0x142b8ce90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax("fCombatRangedGunSuppressionFireWaitRecoilTimeMax", 0.75f);

// @f4 0x142a0b870  shared/formulas/CombatAIFormulas_Settings.cpp:226
// src: PC_PDB_2019 0x142a0b870: fCombatRangedGunSuppressionFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0b870 and its atexit
// destructor 0x142b8cf10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax("fCombatRangedGunSuppressionFireWaitTimeMax", 0.5f);

// @f4 0x142a0b8e0  shared/formulas/CombatAIFormulas_Settings.cpp:225
// src: PC_PDB_2019 0x142a0b8e0: fCombatRangedGunSuppressionFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0b8e0 and its atexit
// destructor 0x142b8cf50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin("fCombatRangedGunSuppressionFireWaitTimeMin", 0.0f);

// @f4 0x142a0b950  shared/formulas/CombatAIFormulas_Settings.cpp:196
// src: PC_PDB_2019 0x142a0b950: fCombatRangedGunSuppressionFiringArc. One definition, two functions: its dynamic initializer 0x142a0b950 and its atexit
// destructor 0x142b8cf90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc("fCombatRangedGunSuppressionFiringArc", 45.0f);

// @f4 0x142a0b9c0  shared/formulas/CombatAIFormulas_Settings.cpp:273
// src: PC_PDB_2019 0x142a0b9c0: fCombatRangedGunSuppressiveFireBurstTimeMin. One definition, two functions: its dynamic initializer 0x142a0b9c0 and its atexit
// destructor 0x142b8cfd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeMin("fCombatRangedGunSuppressiveFireBurstTimeMin", 1.0f);

// @f4 0x142a0ba30  shared/formulas/CombatAIFormulas_Settings.cpp:272
// src: PC_PDB_2019 0x142a0ba30: fCombatRangedGunSuppressiveFireBurstTimeVariance. One definition, two functions: its dynamic initializer 0x142a0ba30 and its atexit
// destructor 0x142b8d010.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeVariance("fCombatRangedGunSuppressiveFireBurstTimeVariance", 0.5f);

// @f4 0x142a0baa0  shared/formulas/CombatAIFormulas_Settings.cpp:271
// src: PC_PDB_2019 0x142a0baa0: fCombatRangedGunSuppressiveFireLastAttackedTime. One definition, two functions: its dynamic initializer 0x142a0baa0 and its atexit
// destructor 0x142b8d050.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastAttackedTime("fCombatRangedGunSuppressiveFireLastAttackedTime", 5.0f);

// @f4 0x142a0bb10  shared/formulas/CombatAIFormulas_Settings.cpp:270
// src: PC_PDB_2019 0x142a0bb10: fCombatRangedGunSuppressiveFireLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0bb10 and its atexit
// destructor 0x142b8d090.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastSeenTime("fCombatRangedGunSuppressiveFireLastSeenTime", 4.0f);

// @f4 0x142a0bb80  shared/formulas/CombatAIFormulas_Settings.cpp:201
// src: PC_PDB_2019 0x142a0bb80: fCombatRangedGunTargetVisibleAttackThreshold. One definition, two functions: its dynamic initializer 0x142a0bb80 and its atexit
// destructor 0x142b8d0d0.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold("fCombatRangedGunTargetVisibleAttackThreshold", 0.5f);

// @f4 0x142a0bbf0  shared/formulas/CombatAIFormulas_Settings.cpp:200
// src: PC_PDB_2019 0x142a0bbf0: fCombatRangedGunTargetVisibleReactionTimeMax. One definition, two functions: its dynamic initializer 0x142a0bbf0 and its atexit
// destructor 0x142b8d110.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax("fCombatRangedGunTargetVisibleReactionTimeMax", 0.67f);

// @f4 0x142a0bc60  shared/formulas/CombatAIFormulas_Settings.cpp:199
// src: PC_PDB_2019 0x142a0bc60: fCombatRangedGunTargetVisibleReactionTimeMin. One definition, two functions: its dynamic initializer 0x142a0bc60 and its atexit
// destructor 0x142b8d150.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin("fCombatRangedGunTargetVisibleReactionTimeMin", 0.33f);

// @f4 0x142a0bcd0  shared/formulas/CombatAIFormulas_Settings.cpp:279
// src: PC_PDB_2019 0x142a0bcd0: fCombatRangedGunUpdateGunStateTime. One definition, two functions: its dynamic initializer 0x142a0bcd0 and its atexit
// destructor 0x142b8d190.
SettingT<GameSettingCollection> fCombatRangedGunUpdateGunStateTime("fCombatRangedGunUpdateGunStateTime", 0.1f);

// @f4 0x142a0bd40  shared/formulas/CombatAIFormulas_Settings.cpp:192
// src: PC_PDB_2019 0x142a0bd40: fCombatRangedGunUpdateTime. One definition, two functions: its dynamic initializer 0x142a0bd40 and its atexit
// destructor 0x142b8d1d0.
SettingT<GameSettingCollection> fCombatRangedGunUpdateTime("fCombatRangedGunUpdateTime", 0.1f);

// @f4 0x142a0bdb0  shared/formulas/CombatAIFormulas_Settings.cpp:404
// src: PC_PDB_2019 0x142a0bdb0: fCombatRangedMinimumRange. One definition, two functions: its dynamic initializer 0x142a0bdb0 and its atexit
// destructor 0x142b8d210.
SettingT<GameSettingCollection> fCombatRangedMinimumRange("fCombatRangedMinimumRange", 256.0f);

// @f4 0x142a0be90  shared/formulas/CombatAIFormulas_Settings.cpp:408
// src: PC_PDB_2019 0x142a0be90: fCombatRangedMovementMaxWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0be90 and its atexit
// destructor 0x142b8d290.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMax("fCombatRangedMovementMaxWaitTimeMax", 5.0f);

// @f4 0x142a0bf00  shared/formulas/CombatAIFormulas_Settings.cpp:407
// src: PC_PDB_2019 0x142a0bf00: fCombatRangedMovementMaxWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bf00 and its atexit
// destructor 0x142b8d2d0.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMin("fCombatRangedMovementMaxWaitTimeMin", 0.75f);

// @f4 0x142a0bf70  shared/formulas/CombatAIFormulas_Settings.cpp:406
// src: PC_PDB_2019 0x142a0bf70: fCombatRangedMovementMinWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0bf70 and its atexit
// destructor 0x142b8d310.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMax("fCombatRangedMovementMinWaitTimeMax", 2.5f);

// @f4 0x142a0bfe0  shared/formulas/CombatAIFormulas_Settings.cpp:405
// src: PC_PDB_2019 0x142a0bfe0: fCombatRangedMovementMinWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bfe0 and its atexit
// destructor 0x142b8d350.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMin("fCombatRangedMovementMinWaitTimeMin", 0.25f);

// @f4 0x142a0c050  shared/formulas/CombatAIFormulas_Settings.cpp:188
// src: PC_PDB_2019 0x142a0c050: fCombatRangedTargetCloseDistanceMax. One definition, two functions: its dynamic initializer 0x142a0c050 and its atexit
// destructor 0x142b8d390.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax("fCombatRangedTargetCloseDistanceMax", 512.0f);

// @f4 0x142a0c0c0  shared/formulas/CombatAIFormulas_Settings.cpp:187
// src: PC_PDB_2019 0x142a0c0c0: fCombatRangedTargetCloseDistanceMin. One definition, two functions: its dynamic initializer 0x142a0c0c0 and its atexit
// destructor 0x142b8d3d0.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin("fCombatRangedTargetCloseDistanceMin", 256.0f);

// @f4 0x142a0c130  shared/formulas/CombatAIFormulas_Settings.cpp:186
// src: PC_PDB_2019 0x142a0c130: fCombatRangedTargetCloseOffsensiveMult. One definition, two functions: its dynamic initializer 0x142a0c130 and its atexit
// destructor 0x142b8d410.
SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult("fCombatRangedTargetCloseOffsensiveMult", 1.0f);

// @f4 0x142a0c210  shared/formulas/CombatAIFormulas_Settings.cpp:319
// src: PC_PDB_2019 0x142a0c210: fCombatRangedThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a0c210 and its atexit
// destructor 0x142b8d490.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMin("fCombatRangedThrowChanceMin", 0.0f);

// @f4 0x142a0c280  shared/formulas/CombatAIFormulas_Settings.cpp:323
// src: PC_PDB_2019 0x142a0c280: fCombatRangedThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a0c280 and its atexit
// destructor 0x142b8d4d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultInitial("fCombatRangedThrowChanceMultInitial", 8.0f);

// @f4 0x142a0c2f0  shared/formulas/CombatAIFormulas_Settings.cpp:326
// src: PC_PDB_2019 0x142a0c2f0: fCombatRangedThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a0c2f0 and its atexit
// destructor 0x142b8d510.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultLimited("fCombatRangedThrowChanceMultLimited", 0.5f);

// @f4 0x142a0c360  shared/formulas/CombatAIFormulas_Settings.cpp:322
// src: PC_PDB_2019 0x142a0c360: fCombatRangedThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a0c360 and its atexit
// destructor 0x142b8d550.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMax("fCombatRangedThrowChanceMultMax", 10.0f);

// @f4 0x142a0c3d0  shared/formulas/CombatAIFormulas_Settings.cpp:321
// src: PC_PDB_2019 0x142a0c3d0: fCombatRangedThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a0c3d0 and its atexit
// destructor 0x142b8d590.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMin("fCombatRangedThrowChanceMultMin", 1.0f);

// @f4 0x142a0c440  shared/formulas/CombatAIFormulas_Settings.cpp:325
// src: PC_PDB_2019 0x142a0c440: fCombatRangedThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a0c440 and its atexit
// destructor 0x142b8d5d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMax("fCombatRangedThrowChanceMultTimeMax", 15.0f);

// @f4 0x142a0c4b0  shared/formulas/CombatAIFormulas_Settings.cpp:324
// src: PC_PDB_2019 0x142a0c4b0: fCombatRangedThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a0c4b0 and its atexit
// destructor 0x142b8d610.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMin("fCombatRangedThrowChanceMultTimeMin", 2.5f);

// @f4 0x142a0c520  shared/formulas/CombatAIFormulas_Settings.cpp:327
// src: PC_PDB_2019 0x142a0c520: fCombatRangedThrowDelay. One definition, two functions: its dynamic initializer 0x142a0c520 and its atexit
// destructor 0x142b8d650.
SettingT<GameSettingCollection> fCombatRangedThrowDelay("fCombatRangedThrowDelay", 5.0f);

// @f4 0x142a0c590  shared/formulas/CombatAIFormulas_Settings.cpp:318
// src: PC_PDB_2019 0x142a0c590: fCombatRangedThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a0c590 and its atexit
// destructor 0x142b8d690.
SettingT<GameSettingCollection> fCombatRangedThrowMinimumRange("fCombatRangedThrowMinimumRange", 384.0f);

// @f4 0x142a0c600  shared/formulas/CombatAIFormulas_Settings.cpp:317
// src: PC_PDB_2019 0x142a0c600: fCombatRangedThrowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0c600 and its atexit
// destructor 0x142b8d6d0.
SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc("fCombatRangedThrowProjectileFiringArc", 90.0f);

// @f4 0x142a0c670  shared/formulas/CombatAIFormulas_Settings.cpp:328
// src: PC_PDB_2019 0x142a0c670: fCombatRangedThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a0c670 and its atexit
// destructor 0x142b8d710.
SettingT<GameSettingCollection> fCombatRangedThrowUnreachableDelay("fCombatRangedThrowUnreachableDelay", 2.5f);

// @f4 0x142a0c6e0  shared/formulas/CombatAIFormulas_Settings.cpp:1048
// src: PC_PDB_2019 0x142a0c6e0: fCombatRestoreHealthPercentMax. One definition, two functions: its dynamic initializer 0x142a0c6e0 and its atexit
// destructor 0x142b8d750.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMax("fCombatRestoreHealthPercentMax", 0.5f);

// @f4 0x142a0c750  shared/formulas/CombatAIFormulas_Settings.cpp:1047
// src: PC_PDB_2019 0x142a0c750: fCombatRestoreHealthPercentMin. One definition, two functions: its dynamic initializer 0x142a0c750 and its atexit
// destructor 0x142b8d790.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMin("fCombatRestoreHealthPercentMin", 0.0f);

// @f4 0x142a0c7c0  shared/formulas/CombatAIFormulas_Settings.cpp:1049
// src: PC_PDB_2019 0x142a0c7c0: fCombatRestoreHealthRestrictTime. One definition, two functions: its dynamic initializer 0x142a0c7c0 and its atexit
// destructor 0x142b8d7d0.
SettingT<GameSettingCollection> fCombatRestoreHealthRestrictTime("fCombatRestoreHealthRestrictTime", 15.0f);

// @f4 0x142a0c830  shared/formulas/CombatAIFormulas_Settings.cpp:1046
// src: PC_PDB_2019 0x142a0c830: fCombatRestoreStopCastThreshold. One definition, two functions: its dynamic initializer 0x142a0c830 and its atexit
// destructor 0x142b8d810.
SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold("fCombatRestoreStopCastThreshold", 0.25f);

// @f4 0x142a0c8a0  shared/formulas/CombatAIFormulas_Settings.cpp:145
// src: PC_PDB_2019 0x142a0c8a0: fCombatRetargetAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0c8a0 and its atexit
// destructor 0x142b8d850.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMax("fCombatRetargetAttackChanceMax", 1.0f);

// @f4 0x142a0c910  shared/formulas/CombatAIFormulas_Settings.cpp:144
// src: PC_PDB_2019 0x142a0c910: fCombatRetargetAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0c910 and its atexit
// destructor 0x142b8d890.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMin("fCombatRetargetAttackChanceMin", 0.025f);

// @f4 0x142a0c980  shared/formulas/CombatAIFormulas_Settings.cpp:65
// src: PC_PDB_2019 0x142a0c980: fCombatReturnToCombatAreaRetryTime. One definition, two functions: its dynamic initializer 0x142a0c980 and its atexit
// destructor 0x142b8d8d0.
SettingT<GameSettingCollection> fCombatReturnToCombatAreaRetryTime("fCombatReturnToCombatAreaRetryTime", 1.0f);

// @f4 0x142a0c9f0  shared/formulas/CombatAIFormulas_Settings.cpp:1406
// src: PC_PDB_2019 0x142a0c9f0: fCombatSearchAreaUpdateTime. One definition, two functions: its dynamic initializer 0x142a0c9f0 and its atexit
// destructor 0x142b8d910.
SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime("fCombatSearchAreaUpdateTime", 5.0f);

// @f4 0x142a0ca60  shared/formulas/CombatAIFormulas_Settings.cpp:1480
// src: PC_PDB_2019 0x142a0ca60: fCombatSearchCenterRadius. One definition, two functions: its dynamic initializer 0x142a0ca60 and its atexit
// destructor 0x142b8d950.
SettingT<GameSettingCollection> fCombatSearchCenterRadius("fCombatSearchCenterRadius", 128.0f);

// @f4 0x142a0cad0  shared/formulas/CombatAIFormulas_Settings.cpp:1426
// src: PC_PDB_2019 0x142a0cad0: fCombatSearchCheckDestinationCoverDistance. One definition, two functions: its dynamic initializer 0x142a0cad0 and its atexit
// destructor 0x142b8d990.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationCoverDistance("fCombatSearchCheckDestinationCoverDistance", 512.0f);

// @f4 0x142a0cd00  shared/formulas/CombatAIFormulas_Settings.cpp:1422
// src: PC_PDB_2019 0x142a0cd00: fCombatSearchCheckInterruptDelayTime. One definition, two functions: its dynamic initializer 0x142a0cd00 and its atexit
// destructor 0x142b8dad0.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptDelayTime("fCombatSearchCheckInterruptDelayTime", 0.5f);

// @f4 0x142a0cd70  shared/formulas/CombatAIFormulas_Settings.cpp:1420
// src: PC_PDB_2019 0x142a0cd70: fCombatSearchCheckInterruptInitialTime. One definition, two functions: its dynamic initializer 0x142a0cd70 and its atexit
// destructor 0x142b8db10.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime("fCombatSearchCheckInterruptInitialTime", 1.5f);

// @f4 0x142a0ce50  shared/formulas/CombatAIFormulas_Settings.cpp:1485
// src: PC_PDB_2019 0x142a0ce50: fCombatSearchDoorDistance. One definition, two functions: its dynamic initializer 0x142a0ce50 and its atexit
// destructor 0x142b8db90.
SettingT<GameSettingCollection> fCombatSearchDoorDistance("fCombatSearchDoorDistance", 384.0f);

// @f4 0x142a0cec0  shared/formulas/CombatAIFormulas_Settings.cpp:1486
// src: PC_PDB_2019 0x142a0cec0: fCombatSearchDoorDistanceLow. One definition, two functions: its dynamic initializer 0x142a0cec0 and its atexit
// destructor 0x142b8dbd0.
SettingT<GameSettingCollection> fCombatSearchDoorDistanceLow("fCombatSearchDoorDistanceLow", 4096.0f);

// @f4 0x142a0cf30  shared/formulas/CombatAIFormulas_Settings.cpp:1488
// src: PC_PDB_2019 0x142a0cf30: fCombatSearchDoorSearchDistance. One definition, two functions: its dynamic initializer 0x142a0cf30 and its atexit
// destructor 0x142b8dc10.
SettingT<GameSettingCollection> fCombatSearchDoorSearchDistance("fCombatSearchDoorSearchDistance", 1024.0f);

// @f4 0x142a0cfa0  shared/formulas/CombatAIFormulas_Settings.cpp:1487
// src: PC_PDB_2019 0x142a0cfa0: fCombatSearchDoorSearchRadius. One definition, two functions: its dynamic initializer 0x142a0cfa0 and its atexit
// destructor 0x142b8dc50.
SettingT<GameSettingCollection> fCombatSearchDoorSearchRadius("fCombatSearchDoorSearchRadius", 512.0f);

// @f4 0x142a0d010  shared/formulas/CombatAIFormulas_Settings.cpp:1410
// src: PC_PDB_2019 0x142a0d010: fCombatSearchExteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d010 and its atexit
// destructor 0x142b8dc90.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax("fCombatSearchExteriorRadiusMax", 3072.0f);

// @f4 0x142a0d080  shared/formulas/CombatAIFormulas_Settings.cpp:1409
// src: PC_PDB_2019 0x142a0d080: fCombatSearchExteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d080 and its atexit
// destructor 0x142b8dcd0.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin("fCombatSearchExteriorRadiusMin", 1536.0f);

// @f4 0x142a0d160  shared/formulas/CombatAIFormulas_Settings.cpp:1428
// src: PC_PDB_2019 0x142a0d160: fCombatSearchIgnoreLocationRadius. One definition, two functions: its dynamic initializer 0x142a0d160 and its atexit
// destructor 0x142b8dd50.
SettingT<GameSettingCollection> fCombatSearchIgnoreLocationRadius("fCombatSearchIgnoreLocationRadius", 384.0f);

// @f4 0x142a0d1d0  shared/formulas/CombatAIFormulas_Settings.cpp:1412
// src: PC_PDB_2019 0x142a0d1d0: fCombatSearchInteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d1d0 and its atexit
// destructor 0x142b8dd90.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax("fCombatSearchInteriorRadiusMax", 1536.0f);

// @f4 0x142a0d240  shared/formulas/CombatAIFormulas_Settings.cpp:1411
// src: PC_PDB_2019 0x142a0d240: fCombatSearchInteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d240 and its atexit
// destructor 0x142b8ddd0.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin("fCombatSearchInteriorRadiusMin", 768.0f);

// @f4 0x142a0d2b0  shared/formulas/CombatAIFormulas_Settings.cpp:1482
// src: PC_PDB_2019 0x142a0d2b0: fCombatSearchInvestigateTime. One definition, two functions: its dynamic initializer 0x142a0d2b0 and its atexit
// destructor 0x142b8de10.
SettingT<GameSettingCollection> fCombatSearchInvestigateTime("fCombatSearchInvestigateTime", 2.5f);

// @f4 0x142a0d320  shared/formulas/CombatAIFormulas_Settings.cpp:1456
// src: PC_PDB_2019 0x142a0d320: fCombatSearchLocationAlertTargetScore. One definition, two functions: its dynamic initializer 0x142a0d320 and its atexit
// destructor 0x142b8de50.
SettingT<GameSettingCollection> fCombatSearchLocationAlertTargetScore("fCombatSearchLocationAlertTargetScore", 15.0f);

// @f4 0x142a0d390  shared/formulas/CombatAIFormulas_Settings.cpp:1447
// src: PC_PDB_2019 0x142a0d390: fCombatSearchLocationAttackHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d390 and its atexit
// destructor 0x142b8de90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius("fCombatSearchLocationAttackHeardRadius", 512.0f);

// @f4 0x142a0d470  shared/formulas/CombatAIFormulas_Settings.cpp:1448
// src: PC_PDB_2019 0x142a0d470: fCombatSearchLocationAttackInitialRadius. One definition, two functions: its dynamic initializer 0x142a0d470 and its atexit
// destructor 0x142b8df10.
SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius("fCombatSearchLocationAttackInitialRadius", 1536.0f);

// @f4 0x142a0d4e0  shared/formulas/CombatAIFormulas_Settings.cpp:1449
// src: PC_PDB_2019 0x142a0d4e0: fCombatSearchLocationAttackKilledRadius. One definition, two functions: its dynamic initializer 0x142a0d4e0 and its atexit
// destructor 0x142b8df50.
SettingT<GameSettingCollection> fCombatSearchLocationAttackKilledRadius("fCombatSearchLocationAttackKilledRadius", 256.0f);

// @f4 0x142a0d5c0  shared/formulas/CombatAIFormulas_Settings.cpp:1446
// src: PC_PDB_2019 0x142a0d5c0: fCombatSearchLocationAttackSeenRadius. One definition, two functions: its dynamic initializer 0x142a0d5c0 and its atexit
// destructor 0x142b8dfd0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius("fCombatSearchLocationAttackSeenRadius", 256.0f);

// @f4 0x142a0d630  shared/formulas/CombatAIFormulas_Settings.cpp:1440
// src: PC_PDB_2019 0x142a0d630: fCombatSearchLocationCheckDistance. One definition, two functions: its dynamic initializer 0x142a0d630 and its atexit
// destructor 0x142b8e010.
SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance("fCombatSearchLocationCheckDistance", 512.0f);

// @f4 0x142a0d6a0  shared/formulas/CombatAIFormulas_Settings.cpp:1439
// src: PC_PDB_2019 0x142a0d6a0: fCombatSearchLocationCheckTime. One definition, two functions: its dynamic initializer 0x142a0d6a0 and its atexit
// destructor 0x142b8e050.
SettingT<GameSettingCollection> fCombatSearchLocationCheckTime("fCombatSearchLocationCheckTime", 1.0f);

// @f4 0x142a0d710  shared/formulas/CombatAIFormulas_Settings.cpp:1436
// src: PC_PDB_2019 0x142a0d710: fCombatSearchLocationCoverActiveDistance. One definition, two functions: its dynamic initializer 0x142a0d710 and its atexit
// destructor 0x142b8e090.
SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance("fCombatSearchLocationCoverActiveDistance", 1280.0f);
