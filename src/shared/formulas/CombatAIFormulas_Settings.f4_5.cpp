// Functions of shared/formulas/CombatAIFormulas_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b8c090
// src: PC_PDB_2019 0x142a09f10: fCombatRangedGunChargeFireTimeMult. One definition, two functions: its dynamic initializer 0x142a09f10 and its atexit
// destructor 0x142b8c090.
SettingT<GameSettingCollection> fCombatRangedGunChargeFireTimeMult("fCombatRangedGunChargeFireTimeMult", 8.0f);

// @f4 0x142b8c0d0
// src: PC_PDB_2019 0x142a09f80: fCombatRangedGunCooldownCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a09f80 and its atexit
// destructor 0x142b8c0d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax("fCombatRangedGunCooldownCrippledMultipleTimeMax", 2.0f);

// @f4 0x142b8c110
// src: PC_PDB_2019 0x142a09ff0: fCombatRangedGunCooldownCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a09ff0 and its atexit
// destructor 0x142b8c110.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin("fCombatRangedGunCooldownCrippledMultipleTimeMin", 1.0f);

// @f4 0x142b8c150
// src: PC_PDB_2019 0x142a0a060: fCombatRangedGunCooldownCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a060 and its atexit
// destructor 0x142b8c150.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax("fCombatRangedGunCooldownCrippledSingleTimeMax", 1.0f);

// @f4 0x142b8c190
// src: PC_PDB_2019 0x142a0a0d0: fCombatRangedGunCooldownCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a0d0 and its atexit
// destructor 0x142b8c190.
SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin("fCombatRangedGunCooldownCrippledSingleTimeMin", 0.5f);

// @f4 0x142b8c1d0
// src: PC_PDB_2019 0x142a0a140: fCombatRangedGunCooldownMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a140 and its atexit
// destructor 0x142b8c1d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax("fCombatRangedGunCooldownMovementSpeedMultMax", 1.5f);

// @f4 0x142b8c210
// src: PC_PDB_2019 0x142a0a1b0: fCombatRangedGunCooldownMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a1b0 and its atexit
// destructor 0x142b8c210.
SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin("fCombatRangedGunCooldownMovementSpeedMultMin", 0.5f);

// @f4 0x142b8c250
// src: PC_PDB_2019 0x142a0a220: fCombatRangedGunCooldownRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a220 and its atexit
// destructor 0x142b8c250.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax("fCombatRangedGunCooldownRecoilTimeMax", 1.5f);

// @f4 0x142b8c290
// src: PC_PDB_2019 0x142a0a290: fCombatRangedGunCooldownRecoilTimeMid. One definition, two functions: its dynamic initializer 0x142a0a290 and its atexit
// destructor 0x142b8c290.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid("fCombatRangedGunCooldownRecoilTimeMid", 0.75f);

// @f4 0x142b8c2d0
// src: PC_PDB_2019 0x142a0a300: fCombatRangedGunCooldownRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a300 and its atexit
// destructor 0x142b8c2d0.
SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin("fCombatRangedGunCooldownRecoilTimeMin", 0.4f);

// @f4 0x142b8c310
// src: PC_PDB_2019 0x142a0a370: fCombatRangedGunCooldownTimeMax. One definition, two functions: its dynamic initializer 0x142a0a370 and its atexit
// destructor 0x142b8c310.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax("fCombatRangedGunCooldownTimeMax", 0.5f);

// @f4 0x142b8c350
// src: PC_PDB_2019 0x142a0a3e0: fCombatRangedGunCooldownTimeMin. One definition, two functions: its dynamic initializer 0x142a0a3e0 and its atexit
// destructor 0x142b8c350.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin("fCombatRangedGunCooldownTimeMin", 0.0f);

// @f4 0x142b8c390
// src: PC_PDB_2019 0x142a0a450: fCombatRangedGunCooldownTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0a450 and its atexit
// destructor 0x142b8c390.
SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult("fCombatRangedGunCooldownTimeVarianceMult", 0.33f);

// @f4 0x142b8c3d0
// src: PC_PDB_2019 0x142a0a4c0: fCombatRangedGunFireChargeMultMax. One definition, two functions: its dynamic initializer 0x142a0a4c0 and its atexit
// destructor 0x142b8c3d0.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMax("fCombatRangedGunFireChargeMultMax", 1.0f);

// @f4 0x142b8c410
// src: PC_PDB_2019 0x142a0a530: fCombatRangedGunFireChargeMultMin. One definition, two functions: its dynamic initializer 0x142a0a530 and its atexit
// destructor 0x142b8c410.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeMultMin("fCombatRangedGunFireChargeMultMin", 0.5f);

// @f4 0x142b8c450
// src: PC_PDB_2019 0x142a0a5a0: fCombatRangedGunFireChargeSuppressionMultMax. One definition, two functions: its dynamic initializer 0x142a0a5a0 and its atexit
// destructor 0x142b8c450.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMax("fCombatRangedGunFireChargeSuppressionMultMax", 0.25f);

// @f4 0x142b8c490
// src: PC_PDB_2019 0x142a0a610: fCombatRangedGunFireChargeSuppressionMultMin. One definition, two functions: its dynamic initializer 0x142a0a610 and its atexit
// destructor 0x142b8c490.
SettingT<GameSettingCollection> fCombatRangedGunFireChargeSuppressionMultMin("fCombatRangedGunFireChargeSuppressionMultMin", 0.1f);

// @f4 0x142b8c4d0
// src: PC_PDB_2019 0x142a0a680: fCombatRangedGunFireWaitCrippledMultipleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a680 and its atexit
// destructor 0x142b8c4d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMax("fCombatRangedGunFireWaitCrippledMultipleTimeMax", 2.0f);

// @f4 0x142b8c510
// src: PC_PDB_2019 0x142a0a6f0: fCombatRangedGunFireWaitCrippledMultipleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a6f0 and its atexit
// destructor 0x142b8c510.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledMultipleTimeMin("fCombatRangedGunFireWaitCrippledMultipleTimeMin", 1.0f);

// @f4 0x142b8c550
// src: PC_PDB_2019 0x142a0a760: fCombatRangedGunFireWaitCrippledSingleTimeMax. One definition, two functions: its dynamic initializer 0x142a0a760 and its atexit
// destructor 0x142b8c550.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMax("fCombatRangedGunFireWaitCrippledSingleTimeMax", 1.0f);

// @f4 0x142b8c590
// src: PC_PDB_2019 0x142a0a7d0: fCombatRangedGunFireWaitCrippledSingleTimeMin. One definition, two functions: its dynamic initializer 0x142a0a7d0 and its atexit
// destructor 0x142b8c590.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitCrippledSingleTimeMin("fCombatRangedGunFireWaitCrippledSingleTimeMin", 0.5f);

// @f4 0x142b8c5d0
// src: PC_PDB_2019 0x142a0a840: fCombatRangedGunFireWaitMovementSpeedMultMax. One definition, two functions: its dynamic initializer 0x142a0a840 and its atexit
// destructor 0x142b8c5d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMax("fCombatRangedGunFireWaitMovementSpeedMultMax", 1.5f);

// @f4 0x142b8c610
// src: PC_PDB_2019 0x142a0a8b0: fCombatRangedGunFireWaitMovementSpeedMultMin. One definition, two functions: its dynamic initializer 0x142a0a8b0 and its atexit
// destructor 0x142b8c610.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitMovementSpeedMultMin("fCombatRangedGunFireWaitMovementSpeedMultMin", 0.5f);

// @f4 0x142b8c650
// src: PC_PDB_2019 0x142a0a920: fCombatRangedGunFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0a920 and its atexit
// destructor 0x142b8c650.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax("fCombatRangedGunFireWaitRecoilTimeMax", 1.5f);

// @f4 0x142b8c690
// src: PC_PDB_2019 0x142a0a990: fCombatRangedGunFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0a990 and its atexit
// destructor 0x142b8c690.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin("fCombatRangedGunFireWaitRecoilTimeMin", 0.0f);

// @f4 0x142b8c6d0
// src: PC_PDB_2019 0x142a0aa00: fCombatRangedGunFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0aa00 and its atexit
// destructor 0x142b8c6d0.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax("fCombatRangedGunFireWaitTimeMax", 2.0f);

// @f4 0x142b8c710
// src: PC_PDB_2019 0x142a0aa70: fCombatRangedGunFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0aa70 and its atexit
// destructor 0x142b8c710.
SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin("fCombatRangedGunFireWaitTimeMin", 0.0f);

// @f4 0x142b8c750
// src: PC_PDB_2019 0x142a0aae0: fCombatRangedGunMovementSpeedMax. One definition, two functions: its dynamic initializer 0x142a0aae0 and its atexit
// destructor 0x142b8c750.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax("fCombatRangedGunMovementSpeedMax", 250.0f);

// @f4 0x142b8c790
// src: PC_PDB_2019 0x142a0ab50: fCombatRangedGunMovementSpeedMin. One definition, two functions: its dynamic initializer 0x142a0ab50 and its atexit
// destructor 0x142b8c790.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin("fCombatRangedGunMovementSpeedMin", 100.0f);

// @f4 0x142b8c7d0
// src: PC_PDB_2019 0x142a0abc0: fCombatRangedGunMovementSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a0abc0 and its atexit
// destructor 0x142b8c7d0.
SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold("fCombatRangedGunMovementSpeedThreshold", 32.0f);

// @f4 0x142b8c810
// src: PC_PDB_2019 0x142a0ac30: fCombatRangedGunProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0ac30 and its atexit
// destructor 0x142b8c810.
SettingT<GameSettingCollection> fCombatRangedGunProjectileFiringArc("fCombatRangedGunProjectileFiringArc", 30.0f);

// @f4 0x142b8c850
// src: PC_PDB_2019 0x142a0aca0: fCombatRangedGunReadyHeadingAngleMax. One definition, two functions: its dynamic initializer 0x142a0aca0 and its atexit
// destructor 0x142b8c850.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMax("fCombatRangedGunReadyHeadingAngleMax", 45.0f);

// @f4 0x142b8c890
// src: PC_PDB_2019 0x142a0ad10: fCombatRangedGunReadyHeadingAngleMin. One definition, two functions: its dynamic initializer 0x142a0ad10 and its atexit
// destructor 0x142b8c890.
SettingT<GameSettingCollection> fCombatRangedGunReadyHeadingAngleMin("fCombatRangedGunReadyHeadingAngleMin", 30.0f);

// @f4 0x142b8c8d0
// src: PC_PDB_2019 0x142a0ad80: fCombatRangedGunReloadBehindCoverChanceMax. One definition, two functions: its dynamic initializer 0x142a0ad80 and its atexit
// destructor 0x142b8c8d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMax("fCombatRangedGunReloadBehindCoverChanceMax", 1.0f);

// @f4 0x142b8c910
// src: PC_PDB_2019 0x142a0adf0: fCombatRangedGunReloadBehindCoverChanceMid. One definition, two functions: its dynamic initializer 0x142a0adf0 and its atexit
// destructor 0x142b8c910.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMid("fCombatRangedGunReloadBehindCoverChanceMid", 0.75f);

// @f4 0x142b8c950
// src: PC_PDB_2019 0x142a0ae60: fCombatRangedGunReloadBehindCoverChanceMin. One definition, two functions: its dynamic initializer 0x142a0ae60 and its atexit
// destructor 0x142b8c950.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverChanceMin("fCombatRangedGunReloadBehindCoverChanceMin", 0.0f);

// @f4 0x142b8c990
// src: PC_PDB_2019 0x142a0aed0: fCombatRangedGunReloadBehindCoverShuffleChance. One definition, two functions: its dynamic initializer 0x142a0aed0 and its atexit
// destructor 0x142b8c990.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverShuffleChance("fCombatRangedGunReloadBehindCoverShuffleChance", 1.0f);

// @f4 0x142b8c9d0
// src: PC_PDB_2019 0x142a0af40: fCombatRangedGunReloadBehindCoverWidthMultMax. One definition, two functions: its dynamic initializer 0x142a0af40 and its atexit
// destructor 0x142b8c9d0.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMax("fCombatRangedGunReloadBehindCoverWidthMultMax", 3.0f);

// @f4 0x142b8ca10
// src: PC_PDB_2019 0x142a0afb0: fCombatRangedGunReloadBehindCoverWidthMultMin. One definition, two functions: its dynamic initializer 0x142a0afb0 and its atexit
// destructor 0x142b8ca10.
SettingT<GameSettingCollection> fCombatRangedGunReloadBehindCoverWidthMultMin("fCombatRangedGunReloadBehindCoverWidthMultMin", 1.0f);

// @f4 0x142b8ca50
// src: PC_PDB_2019 0x142a0b020: fCombatRangedGunReloadChargingChance. One definition, two functions: its dynamic initializer 0x142a0b020 and its atexit
// destructor 0x142b8ca50.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingChance("fCombatRangedGunReloadChargingChance", 0.75f);

// @f4 0x142b8ca90
// src: PC_PDB_2019 0x142a0b090: fCombatRangedGunReloadChargingClipPercent. One definition, two functions: its dynamic initializer 0x142a0b090 and its atexit
// destructor 0x142b8ca90.
SettingT<GameSettingCollection> fCombatRangedGunReloadChargingClipPercent("fCombatRangedGunReloadChargingClipPercent", 1.0f);

// @f4 0x142b8cad0
// src: PC_PDB_2019 0x142a0b100: fCombatRangedGunReloadClipPercent. One definition, two functions: its dynamic initializer 0x142a0b100 and its atexit
// destructor 0x142b8cad0.
SettingT<GameSettingCollection> fCombatRangedGunReloadClipPercent("fCombatRangedGunReloadClipPercent", 0.67f);

// @f4 0x142b8cb10
// src: PC_PDB_2019 0x142a0b170: fCombatRangedGunReloadTargetLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b170 and its atexit
// destructor 0x142b8cb10.
SettingT<GameSettingCollection> fCombatRangedGunReloadTargetLastSeenTime("fCombatRangedGunReloadTargetLastSeenTime", 1.0f);

// @f4 0x142b8cb50
// src: PC_PDB_2019 0x142a0b1e0: fCombatRangedGunSemiAutoRecoilMax. One definition, two functions: its dynamic initializer 0x142a0b1e0 and its atexit
// destructor 0x142b8cb50.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax("fCombatRangedGunSemiAutoRecoilMax", 10.0f);

// @f4 0x142b8cb90
// src: PC_PDB_2019 0x142a0b250: fCombatRangedGunSemiAutoRecoilMin. One definition, two functions: its dynamic initializer 0x142a0b250 and its atexit
// destructor 0x142b8cb90.
SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin("fCombatRangedGunSemiAutoRecoilMin", 1.0f);

// @f4 0x142b8cbd0
// src: PC_PDB_2019 0x142a0b2c0: fCombatRangedGunShotTime. One definition, two functions: its dynamic initializer 0x142a0b2c0 and its atexit
// destructor 0x142b8cbd0.
SettingT<GameSettingCollection> fCombatRangedGunShotTime("fCombatRangedGunShotTime", 0.1f);

// @f4 0x142b8cc10
// src: PC_PDB_2019 0x142a0b330: fCombatRangedGunSightedDistanceMax. One definition, two functions: its dynamic initializer 0x142a0b330 and its atexit
// destructor 0x142b8cc10.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMax("fCombatRangedGunSightedDistanceMax", 768.0f);

// @f4 0x142b8cc50
// src: PC_PDB_2019 0x142a0b3a0: fCombatRangedGunSightedDistanceMin. One definition, two functions: its dynamic initializer 0x142a0b3a0 and its atexit
// destructor 0x142b8cc50.
SettingT<GameSettingCollection> fCombatRangedGunSightedDistanceMin("fCombatRangedGunSightedDistanceMin", 512.0f);

// @f4 0x142b8cc90
// src: PC_PDB_2019 0x142a0b410: fCombatRangedGunSightedLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0b410 and its atexit
// destructor 0x142b8cc90.
SettingT<GameSettingCollection> fCombatRangedGunSightedLastSeenTime("fCombatRangedGunSightedLastSeenTime", 5.0f);

// @f4 0x142b8ccd0
// src: PC_PDB_2019 0x142a0b480: fCombatRangedGunSuppressionBurstFireTimeContinuousMax. One definition, two functions: its dynamic initializer 0x142a0b480 and its atexit
// destructor 0x142b8ccd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMax("fCombatRangedGunSuppressionBurstFireTimeContinuousMax", 6.0f);

// @f4 0x142b8cd10
// src: PC_PDB_2019 0x142a0b4f0: fCombatRangedGunSuppressionBurstFireTimeContinuousMin. One definition, two functions: its dynamic initializer 0x142a0b4f0 and its atexit
// destructor 0x142b8cd10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeContinuousMin("fCombatRangedGunSuppressionBurstFireTimeContinuousMin", 3.0f);

// @f4 0x142b8cd50
// src: PC_PDB_2019 0x142a0b560: fCombatRangedGunSuppressionBurstFireTimeDistanceMult. One definition, two functions: its dynamic initializer 0x142a0b560 and its atexit
// destructor 0x142b8cd50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeDistanceMult("fCombatRangedGunSuppressionBurstFireTimeDistanceMult", 0.25f);

// @f4 0x142b8cd90
// src: PC_PDB_2019 0x142a0b5d0: fCombatRangedGunSuppressionBurstFireTimeMax. One definition, two functions: its dynamic initializer 0x142a0b5d0 and its atexit
// destructor 0x142b8cd90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMax("fCombatRangedGunSuppressionBurstFireTimeMax", 3.0f);

// @f4 0x142b8cdd0
// src: PC_PDB_2019 0x142a0b640: fCombatRangedGunSuppressionBurstFireTimeMid. One definition, two functions: its dynamic initializer 0x142a0b640 and its atexit
// destructor 0x142b8cdd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMid("fCombatRangedGunSuppressionBurstFireTimeMid", 2.0f);

// @f4 0x142b8ce10
// src: PC_PDB_2019 0x142a0b6b0: fCombatRangedGunSuppressionBurstFireTimeMin. One definition, two functions: its dynamic initializer 0x142a0b6b0 and its atexit
// destructor 0x142b8ce10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeMin("fCombatRangedGunSuppressionBurstFireTimeMin", 1.5f);

// @f4 0x142b8ce50
// src: PC_PDB_2019 0x142a0b720: fCombatRangedGunSuppressionBurstFireTimeVarianceMult. One definition, two functions: its dynamic initializer 0x142a0b720 and its atexit
// destructor 0x142b8ce50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionBurstFireTimeVarianceMult("fCombatRangedGunSuppressionBurstFireTimeVarianceMult", 0.25f);

// @f4 0x142b8ce90
// src: PC_PDB_2019 0x142a0b790: fCombatRangedGunSuppressionFireWaitRecoilTimeMax. One definition, two functions: its dynamic initializer 0x142a0b790 and its atexit
// destructor 0x142b8ce90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMax("fCombatRangedGunSuppressionFireWaitRecoilTimeMax", 0.75f);

// @f4 0x142b8ced0
// src: PC_PDB_2019 0x142a0b800: fCombatRangedGunSuppressionFireWaitRecoilTimeMin. One definition, two functions: its dynamic initializer 0x142a0b800 and its atexit
// destructor 0x142b8ced0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitRecoilTimeMin("fCombatRangedGunSuppressionFireWaitRecoilTimeMin", 0.0f);

// @f4 0x142b8cf10
// src: PC_PDB_2019 0x142a0b870: fCombatRangedGunSuppressionFireWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0b870 and its atexit
// destructor 0x142b8cf10.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMax("fCombatRangedGunSuppressionFireWaitTimeMax", 0.5f);

// @f4 0x142b8cf50
// src: PC_PDB_2019 0x142a0b8e0: fCombatRangedGunSuppressionFireWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0b8e0 and its atexit
// destructor 0x142b8cf50.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFireWaitTimeMin("fCombatRangedGunSuppressionFireWaitTimeMin", 0.0f);

// @f4 0x142b8cf90
// src: PC_PDB_2019 0x142a0b950: fCombatRangedGunSuppressionFiringArc. One definition, two functions: its dynamic initializer 0x142a0b950 and its atexit
// destructor 0x142b8cf90.
SettingT<GameSettingCollection> fCombatRangedGunSuppressionFiringArc("fCombatRangedGunSuppressionFiringArc", 45.0f);

// @f4 0x142b8cfd0
// src: PC_PDB_2019 0x142a0b9c0: fCombatRangedGunSuppressiveFireBurstTimeMin. One definition, two functions: its dynamic initializer 0x142a0b9c0 and its atexit
// destructor 0x142b8cfd0.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeMin("fCombatRangedGunSuppressiveFireBurstTimeMin", 1.0f);

// @f4 0x142b8d010
// src: PC_PDB_2019 0x142a0ba30: fCombatRangedGunSuppressiveFireBurstTimeVariance. One definition, two functions: its dynamic initializer 0x142a0ba30 and its atexit
// destructor 0x142b8d010.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireBurstTimeVariance("fCombatRangedGunSuppressiveFireBurstTimeVariance", 0.5f);

// @f4 0x142b8d050
// src: PC_PDB_2019 0x142a0baa0: fCombatRangedGunSuppressiveFireLastAttackedTime. One definition, two functions: its dynamic initializer 0x142a0baa0 and its atexit
// destructor 0x142b8d050.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastAttackedTime("fCombatRangedGunSuppressiveFireLastAttackedTime", 5.0f);

// @f4 0x142b8d090
// src: PC_PDB_2019 0x142a0bb10: fCombatRangedGunSuppressiveFireLastSeenTime. One definition, two functions: its dynamic initializer 0x142a0bb10 and its atexit
// destructor 0x142b8d090.
SettingT<GameSettingCollection> fCombatRangedGunSuppressiveFireLastSeenTime("fCombatRangedGunSuppressiveFireLastSeenTime", 4.0f);

// @f4 0x142b8d0d0
// src: PC_PDB_2019 0x142a0bb80: fCombatRangedGunTargetVisibleAttackThreshold. One definition, two functions: its dynamic initializer 0x142a0bb80 and its atexit
// destructor 0x142b8d0d0.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleAttackThreshold("fCombatRangedGunTargetVisibleAttackThreshold", 0.5f);

// @f4 0x142b8d110
// src: PC_PDB_2019 0x142a0bbf0: fCombatRangedGunTargetVisibleReactionTimeMax. One definition, two functions: its dynamic initializer 0x142a0bbf0 and its atexit
// destructor 0x142b8d110.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMax("fCombatRangedGunTargetVisibleReactionTimeMax", 0.67f);

// @f4 0x142b8d150
// src: PC_PDB_2019 0x142a0bc60: fCombatRangedGunTargetVisibleReactionTimeMin. One definition, two functions: its dynamic initializer 0x142a0bc60 and its atexit
// destructor 0x142b8d150.
SettingT<GameSettingCollection> fCombatRangedGunTargetVisibleReactionTimeMin("fCombatRangedGunTargetVisibleReactionTimeMin", 0.33f);

// @f4 0x142b8d190
// src: PC_PDB_2019 0x142a0bcd0: fCombatRangedGunUpdateGunStateTime. One definition, two functions: its dynamic initializer 0x142a0bcd0 and its atexit
// destructor 0x142b8d190.
SettingT<GameSettingCollection> fCombatRangedGunUpdateGunStateTime("fCombatRangedGunUpdateGunStateTime", 0.1f);

// @f4 0x142b8d1d0
// src: PC_PDB_2019 0x142a0bd40: fCombatRangedGunUpdateTime. One definition, two functions: its dynamic initializer 0x142a0bd40 and its atexit
// destructor 0x142b8d1d0.
SettingT<GameSettingCollection> fCombatRangedGunUpdateTime("fCombatRangedGunUpdateTime", 0.1f);

// @f4 0x142b8d210
// src: PC_PDB_2019 0x142a0bdb0: fCombatRangedMinimumRange. One definition, two functions: its dynamic initializer 0x142a0bdb0 and its atexit
// destructor 0x142b8d210.
SettingT<GameSettingCollection> fCombatRangedMinimumRange("fCombatRangedMinimumRange", 256.0f);

// @f4 0x142b8d250
// src: PC_PDB_2019 0x142a0be20: fCombatRangedMovementInitialDelayTime. One definition, two functions: its dynamic initializer 0x142a0be20 and its atexit
// destructor 0x142b8d250.
SettingT<GameSettingCollection> fCombatRangedMovementInitialDelayTime("fCombatRangedMovementInitialDelayTime", 0.01f);

// @f4 0x142b8d290
// src: PC_PDB_2019 0x142a0be90: fCombatRangedMovementMaxWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0be90 and its atexit
// destructor 0x142b8d290.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMax("fCombatRangedMovementMaxWaitTimeMax", 5.0f);

// @f4 0x142b8d2d0
// src: PC_PDB_2019 0x142a0bf00: fCombatRangedMovementMaxWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bf00 and its atexit
// destructor 0x142b8d2d0.
SettingT<GameSettingCollection> fCombatRangedMovementMaxWaitTimeMin("fCombatRangedMovementMaxWaitTimeMin", 0.75f);

// @f4 0x142b8d310
// src: PC_PDB_2019 0x142a0bf70: fCombatRangedMovementMinWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0bf70 and its atexit
// destructor 0x142b8d310.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMax("fCombatRangedMovementMinWaitTimeMax", 2.5f);

// @f4 0x142b8d350
// src: PC_PDB_2019 0x142a0bfe0: fCombatRangedMovementMinWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0bfe0 and its atexit
// destructor 0x142b8d350.
SettingT<GameSettingCollection> fCombatRangedMovementMinWaitTimeMin("fCombatRangedMovementMinWaitTimeMin", 0.25f);

// @f4 0x142b8d390
// src: PC_PDB_2019 0x142a0c050: fCombatRangedTargetCloseDistanceMax. One definition, two functions: its dynamic initializer 0x142a0c050 and its atexit
// destructor 0x142b8d390.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMax("fCombatRangedTargetCloseDistanceMax", 512.0f);

// @f4 0x142b8d3d0
// src: PC_PDB_2019 0x142a0c0c0: fCombatRangedTargetCloseDistanceMin. One definition, two functions: its dynamic initializer 0x142a0c0c0 and its atexit
// destructor 0x142b8d3d0.
SettingT<GameSettingCollection> fCombatRangedTargetCloseDistanceMin("fCombatRangedTargetCloseDistanceMin", 256.0f);

// @f4 0x142b8d410
// src: PC_PDB_2019 0x142a0c130: fCombatRangedTargetCloseOffsensiveMult. One definition, two functions: its dynamic initializer 0x142a0c130 and its atexit
// destructor 0x142b8d410.
SettingT<GameSettingCollection> fCombatRangedTargetCloseOffsensiveMult("fCombatRangedTargetCloseOffsensiveMult", 1.0f);

// @f4 0x142b8d450
// src: PC_PDB_2019 0x142a0c1a0: fCombatRangedThrowChanceMax. One definition, two functions: its dynamic initializer 0x142a0c1a0 and its atexit
// destructor 0x142b8d450.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMax("fCombatRangedThrowChanceMax", 0.1f);

// @f4 0x142b8d490
// src: PC_PDB_2019 0x142a0c210: fCombatRangedThrowChanceMin. One definition, two functions: its dynamic initializer 0x142a0c210 and its atexit
// destructor 0x142b8d490.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMin("fCombatRangedThrowChanceMin", 0.0f);

// @f4 0x142b8d4d0
// src: PC_PDB_2019 0x142a0c280: fCombatRangedThrowChanceMultInitial. One definition, two functions: its dynamic initializer 0x142a0c280 and its atexit
// destructor 0x142b8d4d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultInitial("fCombatRangedThrowChanceMultInitial", 8.0f);

// @f4 0x142b8d510
// src: PC_PDB_2019 0x142a0c2f0: fCombatRangedThrowChanceMultLimited. One definition, two functions: its dynamic initializer 0x142a0c2f0 and its atexit
// destructor 0x142b8d510.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultLimited("fCombatRangedThrowChanceMultLimited", 0.5f);

// @f4 0x142b8d550
// src: PC_PDB_2019 0x142a0c360: fCombatRangedThrowChanceMultMax. One definition, two functions: its dynamic initializer 0x142a0c360 and its atexit
// destructor 0x142b8d550.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMax("fCombatRangedThrowChanceMultMax", 10.0f);

// @f4 0x142b8d590
// src: PC_PDB_2019 0x142a0c3d0: fCombatRangedThrowChanceMultMin. One definition, two functions: its dynamic initializer 0x142a0c3d0 and its atexit
// destructor 0x142b8d590.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultMin("fCombatRangedThrowChanceMultMin", 1.0f);

// @f4 0x142b8d5d0
// src: PC_PDB_2019 0x142a0c440: fCombatRangedThrowChanceMultTimeMax. One definition, two functions: its dynamic initializer 0x142a0c440 and its atexit
// destructor 0x142b8d5d0.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMax("fCombatRangedThrowChanceMultTimeMax", 15.0f);

// @f4 0x142b8d610
// src: PC_PDB_2019 0x142a0c4b0: fCombatRangedThrowChanceMultTimeMin. One definition, two functions: its dynamic initializer 0x142a0c4b0 and its atexit
// destructor 0x142b8d610.
SettingT<GameSettingCollection> fCombatRangedThrowChanceMultTimeMin("fCombatRangedThrowChanceMultTimeMin", 2.5f);

// @f4 0x142b8d650
// src: PC_PDB_2019 0x142a0c520: fCombatRangedThrowDelay. One definition, two functions: its dynamic initializer 0x142a0c520 and its atexit
// destructor 0x142b8d650.
SettingT<GameSettingCollection> fCombatRangedThrowDelay("fCombatRangedThrowDelay", 5.0f);

// @f4 0x142b8d690
// src: PC_PDB_2019 0x142a0c590: fCombatRangedThrowMinimumRange. One definition, two functions: its dynamic initializer 0x142a0c590 and its atexit
// destructor 0x142b8d690.
SettingT<GameSettingCollection> fCombatRangedThrowMinimumRange("fCombatRangedThrowMinimumRange", 384.0f);

// @f4 0x142b8d6d0
// src: PC_PDB_2019 0x142a0c600: fCombatRangedThrowProjectileFiringArc. One definition, two functions: its dynamic initializer 0x142a0c600 and its atexit
// destructor 0x142b8d6d0.
SettingT<GameSettingCollection> fCombatRangedThrowProjectileFiringArc("fCombatRangedThrowProjectileFiringArc", 90.0f);

// @f4 0x142b8d710
// src: PC_PDB_2019 0x142a0c670: fCombatRangedThrowUnreachableDelay. One definition, two functions: its dynamic initializer 0x142a0c670 and its atexit
// destructor 0x142b8d710.
SettingT<GameSettingCollection> fCombatRangedThrowUnreachableDelay("fCombatRangedThrowUnreachableDelay", 2.5f);

// @f4 0x142b8d750
// src: PC_PDB_2019 0x142a0c6e0: fCombatRestoreHealthPercentMax. One definition, two functions: its dynamic initializer 0x142a0c6e0 and its atexit
// destructor 0x142b8d750.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMax("fCombatRestoreHealthPercentMax", 0.5f);

// @f4 0x142b8d790
// src: PC_PDB_2019 0x142a0c750: fCombatRestoreHealthPercentMin. One definition, two functions: its dynamic initializer 0x142a0c750 and its atexit
// destructor 0x142b8d790.
SettingT<GameSettingCollection> fCombatRestoreHealthPercentMin("fCombatRestoreHealthPercentMin", 0.0f);

// @f4 0x142b8d7d0
// src: PC_PDB_2019 0x142a0c7c0: fCombatRestoreHealthRestrictTime. One definition, two functions: its dynamic initializer 0x142a0c7c0 and its atexit
// destructor 0x142b8d7d0.
SettingT<GameSettingCollection> fCombatRestoreHealthRestrictTime("fCombatRestoreHealthRestrictTime", 15.0f);

// @f4 0x142b8d810
// src: PC_PDB_2019 0x142a0c830: fCombatRestoreStopCastThreshold. One definition, two functions: its dynamic initializer 0x142a0c830 and its atexit
// destructor 0x142b8d810.
SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold("fCombatRestoreStopCastThreshold", 0.25f);

// @f4 0x142b8d850
// src: PC_PDB_2019 0x142a0c8a0: fCombatRetargetAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0c8a0 and its atexit
// destructor 0x142b8d850.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMax("fCombatRetargetAttackChanceMax", 1.0f);

// @f4 0x142b8d890
// src: PC_PDB_2019 0x142a0c910: fCombatRetargetAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0c910 and its atexit
// destructor 0x142b8d890.
SettingT<GameSettingCollection> fCombatRetargetAttackChanceMin("fCombatRetargetAttackChanceMin", 0.025f);

// @f4 0x142b8d8d0
// src: PC_PDB_2019 0x142a0c980: fCombatReturnToCombatAreaRetryTime. One definition, two functions: its dynamic initializer 0x142a0c980 and its atexit
// destructor 0x142b8d8d0.
SettingT<GameSettingCollection> fCombatReturnToCombatAreaRetryTime("fCombatReturnToCombatAreaRetryTime", 1.0f);

// @f4 0x142b8d910
// src: PC_PDB_2019 0x142a0c9f0: fCombatSearchAreaUpdateTime. One definition, two functions: its dynamic initializer 0x142a0c9f0 and its atexit
// destructor 0x142b8d910.
SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime("fCombatSearchAreaUpdateTime", 5.0f);

// @f4 0x142b8d950
// src: PC_PDB_2019 0x142a0ca60: fCombatSearchCenterRadius. One definition, two functions: its dynamic initializer 0x142a0ca60 and its atexit
// destructor 0x142b8d950.
SettingT<GameSettingCollection> fCombatSearchCenterRadius("fCombatSearchCenterRadius", 128.0f);

// @f4 0x142b8d990
// src: PC_PDB_2019 0x142a0cad0: fCombatSearchCheckDestinationCoverDistance. One definition, two functions: its dynamic initializer 0x142a0cad0 and its atexit
// destructor 0x142b8d990.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationCoverDistance("fCombatSearchCheckDestinationCoverDistance", 512.0f);

// @f4 0x142b8d9d0
// src: PC_PDB_2019 0x142a0cb40: fCombatSearchCheckDestinationDistanceMax. One definition, two functions: its dynamic initializer 0x142a0cb40 and its atexit
// destructor 0x142b8d9d0.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMax("fCombatSearchCheckDestinationDistanceMax", 384.0f);

// @f4 0x142b8da10
// src: PC_PDB_2019 0x142a0cbb0: fCombatSearchCheckDestinationDistanceMid. One definition, two functions: its dynamic initializer 0x142a0cbb0 and its atexit
// destructor 0x142b8da10.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMid("fCombatSearchCheckDestinationDistanceMid", 256.0f);

// @f4 0x142b8da50
// src: PC_PDB_2019 0x142a0cc20: fCombatSearchCheckDestinationDistanceMin. One definition, two functions: its dynamic initializer 0x142a0cc20 and its atexit
// destructor 0x142b8da50.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationDistanceMin("fCombatSearchCheckDestinationDistanceMin", 128.0f);

// @f4 0x142b8da90
// src: PC_PDB_2019 0x142a0cc90: fCombatSearchCheckDestinationTime. One definition, two functions: its dynamic initializer 0x142a0cc90 and its atexit
// destructor 0x142b8da90.
SettingT<GameSettingCollection> fCombatSearchCheckDestinationTime("fCombatSearchCheckDestinationTime", 1.0f);

// @f4 0x142b8dad0
// src: PC_PDB_2019 0x142a0cd00: fCombatSearchCheckInterruptDelayTime. One definition, two functions: its dynamic initializer 0x142a0cd00 and its atexit
// destructor 0x142b8dad0.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptDelayTime("fCombatSearchCheckInterruptDelayTime", 0.5f);

// @f4 0x142b8db10
// src: PC_PDB_2019 0x142a0cd70: fCombatSearchCheckInterruptInitialTime. One definition, two functions: its dynamic initializer 0x142a0cd70 and its atexit
// destructor 0x142b8db10.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptInitialTime("fCombatSearchCheckInterruptInitialTime", 1.5f);

// @f4 0x142b8db50
// src: PC_PDB_2019 0x142a0cde0: fCombatSearchCheckInterruptUpdateTime. One definition, two functions: its dynamic initializer 0x142a0cde0 and its atexit
// destructor 0x142b8db50.
SettingT<GameSettingCollection> fCombatSearchCheckInterruptUpdateTime("fCombatSearchCheckInterruptUpdateTime", 0.5f);

// @f4 0x142b8db90
// src: PC_PDB_2019 0x142a0ce50: fCombatSearchDoorDistance. One definition, two functions: its dynamic initializer 0x142a0ce50 and its atexit
// destructor 0x142b8db90.
SettingT<GameSettingCollection> fCombatSearchDoorDistance("fCombatSearchDoorDistance", 384.0f);

// @f4 0x142b8dbd0
// src: PC_PDB_2019 0x142a0cec0: fCombatSearchDoorDistanceLow. One definition, two functions: its dynamic initializer 0x142a0cec0 and its atexit
// destructor 0x142b8dbd0.
SettingT<GameSettingCollection> fCombatSearchDoorDistanceLow("fCombatSearchDoorDistanceLow", 4096.0f);

// @f4 0x142b8dc10
// src: PC_PDB_2019 0x142a0cf30: fCombatSearchDoorSearchDistance. One definition, two functions: its dynamic initializer 0x142a0cf30 and its atexit
// destructor 0x142b8dc10.
SettingT<GameSettingCollection> fCombatSearchDoorSearchDistance("fCombatSearchDoorSearchDistance", 1024.0f);

// @f4 0x142b8dc50
// src: PC_PDB_2019 0x142a0cfa0: fCombatSearchDoorSearchRadius. One definition, two functions: its dynamic initializer 0x142a0cfa0 and its atexit
// destructor 0x142b8dc50.
SettingT<GameSettingCollection> fCombatSearchDoorSearchRadius("fCombatSearchDoorSearchRadius", 512.0f);

// @f4 0x142b8dc90
// src: PC_PDB_2019 0x142a0d010: fCombatSearchExteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d010 and its atexit
// destructor 0x142b8dc90.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax("fCombatSearchExteriorRadiusMax", 3072.0f);

// @f4 0x142b8dcd0
// src: PC_PDB_2019 0x142a0d080: fCombatSearchExteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d080 and its atexit
// destructor 0x142b8dcd0.
SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin("fCombatSearchExteriorRadiusMin", 1536.0f);

// @f4 0x142b8dd10
// src: PC_PDB_2019 0x142a0d0f0: fCombatSearchFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0d0f0 and its atexit
// destructor 0x142b8dd10.
SettingT<GameSettingCollection> fCombatSearchFindPartnerDistance("fCombatSearchFindPartnerDistance", 384.0f);

// @f4 0x142b8dd50
// src: PC_PDB_2019 0x142a0d160: fCombatSearchIgnoreLocationRadius. One definition, two functions: its dynamic initializer 0x142a0d160 and its atexit
// destructor 0x142b8dd50.
SettingT<GameSettingCollection> fCombatSearchIgnoreLocationRadius("fCombatSearchIgnoreLocationRadius", 384.0f);

// @f4 0x142b8dd90
// src: PC_PDB_2019 0x142a0d1d0: fCombatSearchInteriorRadiusMax. One definition, two functions: its dynamic initializer 0x142a0d1d0 and its atexit
// destructor 0x142b8dd90.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax("fCombatSearchInteriorRadiusMax", 1536.0f);

// @f4 0x142b8ddd0
// src: PC_PDB_2019 0x142a0d240: fCombatSearchInteriorRadiusMin. One definition, two functions: its dynamic initializer 0x142a0d240 and its atexit
// destructor 0x142b8ddd0.
SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin("fCombatSearchInteriorRadiusMin", 768.0f);

// @f4 0x142b8de10
// src: PC_PDB_2019 0x142a0d2b0: fCombatSearchInvestigateTime. One definition, two functions: its dynamic initializer 0x142a0d2b0 and its atexit
// destructor 0x142b8de10.
SettingT<GameSettingCollection> fCombatSearchInvestigateTime("fCombatSearchInvestigateTime", 2.5f);

// @f4 0x142b8de50
// src: PC_PDB_2019 0x142a0d320: fCombatSearchLocationAlertTargetScore. One definition, two functions: its dynamic initializer 0x142a0d320 and its atexit
// destructor 0x142b8de50.
SettingT<GameSettingCollection> fCombatSearchLocationAlertTargetScore("fCombatSearchLocationAlertTargetScore", 15.0f);

// @f4 0x142b8de90
// src: PC_PDB_2019 0x142a0d390: fCombatSearchLocationAttackHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d390 and its atexit
// destructor 0x142b8de90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius("fCombatSearchLocationAttackHeardRadius", 512.0f);

// @f4 0x142b8ded0
// src: PC_PDB_2019 0x142a0d400: fCombatSearchLocationAttackHitRadius. One definition, two functions: its dynamic initializer 0x142a0d400 and its atexit
// destructor 0x142b8ded0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackHitRadius("fCombatSearchLocationAttackHitRadius", 128.0f);

// @f4 0x142b8df10
// src: PC_PDB_2019 0x142a0d470: fCombatSearchLocationAttackInitialRadius. One definition, two functions: its dynamic initializer 0x142a0d470 and its atexit
// destructor 0x142b8df10.
SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius("fCombatSearchLocationAttackInitialRadius", 1536.0f);

// @f4 0x142b8df50
// src: PC_PDB_2019 0x142a0d4e0: fCombatSearchLocationAttackKilledRadius. One definition, two functions: its dynamic initializer 0x142a0d4e0 and its atexit
// destructor 0x142b8df50.
SettingT<GameSettingCollection> fCombatSearchLocationAttackKilledRadius("fCombatSearchLocationAttackKilledRadius", 256.0f);

// @f4 0x142b8df90
// src: PC_PDB_2019 0x142a0d550: fCombatSearchLocationAttackLocationScore. One definition, two functions: its dynamic initializer 0x142a0d550 and its atexit
// destructor 0x142b8df90.
SettingT<GameSettingCollection> fCombatSearchLocationAttackLocationScore("fCombatSearchLocationAttackLocationScore", 60.0f);

// @f4 0x142b8dfd0
// src: PC_PDB_2019 0x142a0d5c0: fCombatSearchLocationAttackSeenRadius. One definition, two functions: its dynamic initializer 0x142a0d5c0 and its atexit
// destructor 0x142b8dfd0.
SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius("fCombatSearchLocationAttackSeenRadius", 256.0f);

// @f4 0x142b8e010
// src: PC_PDB_2019 0x142a0d630: fCombatSearchLocationCheckDistance. One definition, two functions: its dynamic initializer 0x142a0d630 and its atexit
// destructor 0x142b8e010.
SettingT<GameSettingCollection> fCombatSearchLocationCheckDistance("fCombatSearchLocationCheckDistance", 512.0f);

// @f4 0x142b8e050
// src: PC_PDB_2019 0x142a0d6a0: fCombatSearchLocationCheckTime. One definition, two functions: its dynamic initializer 0x142a0d6a0 and its atexit
// destructor 0x142b8e050.
SettingT<GameSettingCollection> fCombatSearchLocationCheckTime("fCombatSearchLocationCheckTime", 1.0f);

// @f4 0x142b8e090
// src: PC_PDB_2019 0x142a0d710: fCombatSearchLocationCoverActiveDistance. One definition, two functions: its dynamic initializer 0x142a0d710 and its atexit
// destructor 0x142b8e090.
SettingT<GameSettingCollection> fCombatSearchLocationCoverActiveDistance("fCombatSearchLocationCoverActiveDistance", 1280.0f);

// @f4 0x142b8e0d0
// src: PC_PDB_2019 0x142a0d780: fCombatSearchLocationCoverDistanceMax. One definition, two functions: its dynamic initializer 0x142a0d780 and its atexit
// destructor 0x142b8e0d0.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMax("fCombatSearchLocationCoverDistanceMax", 1280.0f);

// @f4 0x142b8e110
// src: PC_PDB_2019 0x142a0d7f0: fCombatSearchLocationCoverDistanceMin. One definition, two functions: its dynamic initializer 0x142a0d7f0 and its atexit
// destructor 0x142b8e110.
SettingT<GameSettingCollection> fCombatSearchLocationCoverDistanceMin("fCombatSearchLocationCoverDistanceMin", 768.0f);

// @f4 0x142b8e150
// src: PC_PDB_2019 0x142a0d860: fCombatSearchLocationCriticalScore. One definition, two functions: its dynamic initializer 0x142a0d860 and its atexit
// destructor 0x142b8e150.
SettingT<GameSettingCollection> fCombatSearchLocationCriticalScore("fCombatSearchLocationCriticalScore", 40.0f);

// @f4 0x142b8e190
// src: PC_PDB_2019 0x142a0d8d0: fCombatSearchLocationDetectionEventScore. One definition, two functions: its dynamic initializer 0x142a0d8d0 and its atexit
// destructor 0x142b8e190.
SettingT<GameSettingCollection> fCombatSearchLocationDetectionEventScore("fCombatSearchLocationDetectionEventScore", 35.0f);

// @f4 0x142b8e1d0
// src: PC_PDB_2019 0x142a0d940: fCombatSearchLocationDuplicateDistance. One definition, two functions: its dynamic initializer 0x142a0d940 and its atexit
// destructor 0x142b8e1d0.
SettingT<GameSettingCollection> fCombatSearchLocationDuplicateDistance("fCombatSearchLocationDuplicateDistance", 128.0f);

// @f4 0x142b8e210
// src: PC_PDB_2019 0x142a0d9b0: fCombatSearchLocationEventHeardRadius. One definition, two functions: its dynamic initializer 0x142a0d9b0 and its atexit
// destructor 0x142b8e210.
SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius("fCombatSearchLocationEventHeardRadius", 256.0f);

// @f4 0x142b8e250
// src: PC_PDB_2019 0x142a0da20: fCombatSearchLocationEventInitialRadius. One definition, two functions: its dynamic initializer 0x142a0da20 and its atexit
// destructor 0x142b8e250.
SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius("fCombatSearchLocationEventInitialRadius", 256.0f);

// @f4 0x142b8e290
// src: PC_PDB_2019 0x142a0da90: fCombatSearchLocationEventSeenRadius. One definition, two functions: its dynamic initializer 0x142a0da90 and its atexit
// destructor 0x142b8e290.
SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius("fCombatSearchLocationEventSeenRadius", 64.0f);

// @f4 0x142b8e2d0
// src: PC_PDB_2019 0x142a0db00: fCombatSearchLocationFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0db00 and its atexit
// destructor 0x142b8e2d0.
SettingT<GameSettingCollection> fCombatSearchLocationFindPartnerDistance("fCombatSearchLocationFindPartnerDistance", 384.0f);

// @f4 0x142b8e310
// src: PC_PDB_2019 0x142a0db70: fCombatSearchLocationImportantScore. One definition, two functions: its dynamic initializer 0x142a0db70 and its atexit
// destructor 0x142b8e310.
SettingT<GameSettingCollection> fCombatSearchLocationImportantScore("fCombatSearchLocationImportantScore", 30.0f);

// @f4 0x142b8e350
// src: PC_PDB_2019 0x142a0dbe0: fCombatSearchLocationInitialCheckTime. One definition, two functions: its dynamic initializer 0x142a0dbe0 and its atexit
// destructor 0x142b8e350.
SettingT<GameSettingCollection> fCombatSearchLocationInitialCheckTime("fCombatSearchLocationInitialCheckTime", 2.0f);

// @f4 0x142b8e390
// src: PC_PDB_2019 0x142a0dc50: fCombatSearchLocationInvestigateDistance. One definition, two functions: its dynamic initializer 0x142a0dc50 and its atexit
// destructor 0x142b8e390.
SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance("fCombatSearchLocationInvestigateDistance", 256.0f);

// @f4 0x142b8e3d0
// src: PC_PDB_2019 0x142a0dcc0: fCombatSearchLocationLOSDistance. One definition, two functions: its dynamic initializer 0x142a0dcc0 and its atexit
// destructor 0x142b8e3d0.
SettingT<GameSettingCollection> fCombatSearchLocationLOSDistance("fCombatSearchLocationLOSDistance", 768.0f);

// @f4 0x142b8e410
// src: PC_PDB_2019 0x142a0dd30: fCombatSearchLocationLOSGoalHeuristic. One definition, two functions: its dynamic initializer 0x142a0dd30 and its atexit
// destructor 0x142b8e410.
SettingT<GameSettingCollection> fCombatSearchLocationLOSGoalHeuristic("fCombatSearchLocationLOSGoalHeuristic", 1536.0f);

// @f4 0x142b8e450
// src: PC_PDB_2019 0x142a0dda0: fCombatSearchLocationLostTargetScore. One definition, two functions: its dynamic initializer 0x142a0dda0 and its atexit
// destructor 0x142b8e450.
SettingT<GameSettingCollection> fCombatSearchLocationLostTargetScore("fCombatSearchLocationLostTargetScore", 45.0f);

// @f4 0x142b8e490
// src: PC_PDB_2019 0x142a0de10: fCombatSearchLocationRadiusStandard. One definition, two functions: its dynamic initializer 0x142a0de10 and its atexit
// destructor 0x142b8e490.
SettingT<GameSettingCollection> fCombatSearchLocationRadiusStandard("fCombatSearchLocationRadiusStandard", 64.0f);

// @f4 0x142b8e4d0
// src: PC_PDB_2019 0x142a0de80: fCombatSearchLocationRemoveScoreThreshold. One definition, two functions: its dynamic initializer 0x142a0de80 and its atexit
// destructor 0x142b8e4d0.
SettingT<GameSettingCollection> fCombatSearchLocationRemoveScoreThreshold("fCombatSearchLocationRemoveScoreThreshold", -30.0f);

// @f4 0x142b8e510
// src: PC_PDB_2019 0x142a0def0: fCombatSearchLocationScoreMaxRadius. One definition, two functions: its dynamic initializer 0x142a0def0 and its atexit
// destructor 0x142b8e510.
SettingT<GameSettingCollection> fCombatSearchLocationScoreMaxRadius("fCombatSearchLocationScoreMaxRadius", 4096.0f);

// @f4 0x142b8e550
// src: PC_PDB_2019 0x142a0df60: fCombatSearchLocationScoreRadius. One definition, two functions: its dynamic initializer 0x142a0df60 and its atexit
// destructor 0x142b8e550.
SettingT<GameSettingCollection> fCombatSearchLocationScoreRadius("fCombatSearchLocationScoreRadius", 600.0f);

// @f4 0x142b8e590
// src: PC_PDB_2019 0x142a0dfd0: fCombatSearchLocationSearchCenterScore. One definition, two functions: its dynamic initializer 0x142a0dfd0 and its atexit
// destructor 0x142b8e590.
SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore("fCombatSearchLocationSearchCenterScore", 20.0f);

// @f4 0x142b8e5d0
// src: PC_PDB_2019 0x142a0e040: fCombatSearchLocationStandardScore. One definition, two functions: its dynamic initializer 0x142a0e040 and its atexit
// destructor 0x142b8e5d0.
SettingT<GameSettingCollection> fCombatSearchLocationStandardScore("fCombatSearchLocationStandardScore", 0.0f);

// @f4 0x142b8e610
// src: PC_PDB_2019 0x142a0e0b0: fCombatSearchLookTime. One definition, two functions: its dynamic initializer 0x142a0e0b0 and its atexit
// destructor 0x142b8e610.
SettingT<GameSettingCollection> fCombatSearchLookTime("fCombatSearchLookTime", 1.0f);

// @f4 0x142b8e650
// src: PC_PDB_2019 0x142a0e120: fCombatSearchRadiusBufferDistance. One definition, two functions: its dynamic initializer 0x142a0e120 and its atexit
// destructor 0x142b8e650.
SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance("fCombatSearchRadiusBufferDistance", 256.0f);

// @f4 0x142b8e690
// src: PC_PDB_2019 0x142a0e190: fCombatSearchRadiusMemberDistance. One definition, two functions: its dynamic initializer 0x142a0e190 and its atexit
// destructor 0x142b8e690.
SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance("fCombatSearchRadiusMemberDistance", 4096.0f);

// @f4 0x142b8e6d0
// src: PC_PDB_2019 0x142a0e200: fCombatSearchSightRadius. One definition, two functions: its dynamic initializer 0x142a0e200 and its atexit
// destructor 0x142b8e6d0.
SettingT<GameSettingCollection> fCombatSearchSightRadius("fCombatSearchSightRadius", 1536.0f);

// @f4 0x142b8e710
// src: PC_PDB_2019 0x142a0e270: fCombatSearchStartAttackLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e270 and its atexit
// destructor 0x142b8e710.
SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit("fCombatSearchStartAttackLocationTimeLimit", 10.0f);

// @f4 0x142b8e750
// src: PC_PDB_2019 0x142a0e2e0: fCombatSearchStartDetectionEventTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e2e0 and its atexit
// destructor 0x142b8e750.
SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit("fCombatSearchStartDetectionEventTimeLimit", 5.0f);

// @f4 0x142b8e790
// src: PC_PDB_2019 0x142a0e350: fCombatSearchStartKnownLocationTimeLimit. One definition, two functions: its dynamic initializer 0x142a0e350 and its atexit
// destructor 0x142b8e790.
SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit("fCombatSearchStartKnownLocationTimeLimit", 30.0f);

// @f4 0x142b8e7d0
// src: PC_PDB_2019 0x142a0e3c0: fCombatSearchStartWaitDistanceMax. One definition, two functions: its dynamic initializer 0x142a0e3c0 and its atexit
// destructor 0x142b8e7d0.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMax("fCombatSearchStartWaitDistanceMax", 1024.0f);

// @f4 0x142b8e810
// src: PC_PDB_2019 0x142a0e430: fCombatSearchStartWaitDistanceMin. One definition, two functions: its dynamic initializer 0x142a0e430 and its atexit
// destructor 0x142b8e810.
SettingT<GameSettingCollection> fCombatSearchStartWaitDistanceMin("fCombatSearchStartWaitDistanceMin", 256.0f);

// @f4 0x142b8e850
// src: PC_PDB_2019 0x142a0e4a0: fCombatSearchStartWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e4a0 and its atexit
// destructor 0x142b8e850.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMax("fCombatSearchStartWaitTimeMax", 1.0f);

// @f4 0x142b8e890
// src: PC_PDB_2019 0x142a0e510: fCombatSearchStartWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e510 and its atexit
// destructor 0x142b8e890.
SettingT<GameSettingCollection> fCombatSearchStartWaitTimeMin("fCombatSearchStartWaitTimeMin", 0.25f);

// @f4 0x142b8e8d0
// src: PC_PDB_2019 0x142a0e580: fCombatSearchTakeCoverPeekTimeMax. One definition, two functions: its dynamic initializer 0x142a0e580 and its atexit
// destructor 0x142b8e8d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMax("fCombatSearchTakeCoverPeekTimeMax", 3.0f);

// @f4 0x142b8e910
// src: PC_PDB_2019 0x142a0e5f0: fCombatSearchTakeCoverPeekTimeMin. One definition, two functions: its dynamic initializer 0x142a0e5f0 and its atexit
// destructor 0x142b8e910.
SettingT<GameSettingCollection> fCombatSearchTakeCoverPeekTimeMin("fCombatSearchTakeCoverPeekTimeMin", 2.0f);

// @f4 0x142b8e950
// src: PC_PDB_2019 0x142a0e660: fCombatSearchTakeCoverReactionTime. One definition, two functions: its dynamic initializer 0x142a0e660 and its atexit
// destructor 0x142b8e950.
SettingT<GameSettingCollection> fCombatSearchTakeCoverReactionTime("fCombatSearchTakeCoverReactionTime", 2.5f);

// @f4 0x142b8e990
// src: PC_PDB_2019 0x142a0e6d0: fCombatSearchTakeCoverSearchDistance. One definition, two functions: its dynamic initializer 0x142a0e6d0 and its atexit
// destructor 0x142b8e990.
SettingT<GameSettingCollection> fCombatSearchTakeCoverSearchDistance("fCombatSearchTakeCoverSearchDistance", 2048.0f);

// @f4 0x142b8e9d0
// src: PC_PDB_2019 0x142a0e740: fCombatSearchTakeCoverWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a0e740 and its atexit
// destructor 0x142b8e9d0.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMax("fCombatSearchTakeCoverWaitTimeMax", 3.0f);

// @f4 0x142b8ea10
// src: PC_PDB_2019 0x142a0e7b0: fCombatSearchTakeCoverWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a0e7b0 and its atexit
// destructor 0x142b8ea10.
SettingT<GameSettingCollection> fCombatSearchTakeCoverWaitTimeMin("fCombatSearchTakeCoverWaitTimeMin", 1.5f);

// @f4 0x142b8ea50
// src: PC_PDB_2019 0x142a0e820: fCombatSearchUpdateTime. One definition, two functions: its dynamic initializer 0x142a0e820 and its atexit
// destructor 0x142b8ea50.
SettingT<GameSettingCollection> fCombatSearchUpdateTime("fCombatSearchUpdateTime", 1.0f);

// @f4 0x142b8ea90
// src: PC_PDB_2019 0x142a0e890: fCombatSearchWanderDistance. One definition, two functions: its dynamic initializer 0x142a0e890 and its atexit
// destructor 0x142b8ea90.
SettingT<GameSettingCollection> fCombatSearchWanderDistance("fCombatSearchWanderDistance", 512.0f);

// @f4 0x142b8ead0
// src: PC_PDB_2019 0x142a0e900: fCombatSearchWanderFindPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0e900 and its atexit
// destructor 0x142b8ead0.
SettingT<GameSettingCollection> fCombatSearchWanderFindPartnerDistance("fCombatSearchWanderFindPartnerDistance", 384.0f);

// @f4 0x142b8eb10
// src: PC_PDB_2019 0x142a0e970: fCombatSharedPathMeetPartnerFollowPathMinimumLength. One definition, two functions: its dynamic initializer 0x142a0e970 and its atexit
// destructor 0x142b8eb10.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerFollowPathMinimumLength("fCombatSharedPathMeetPartnerFollowPathMinimumLength", 256.0f);

// @f4 0x142b8eb50
// src: PC_PDB_2019 0x142a0e9e0: fCombatSharedPathMeetPartnerStartPathDistance. One definition, two functions: its dynamic initializer 0x142a0e9e0 and its atexit
// destructor 0x142b8eb50.
SettingT<GameSettingCollection> fCombatSharedPathMeetPartnerStartPathDistance("fCombatSharedPathMeetPartnerStartPathDistance", 96.0f);

// @f4 0x142b8eb90
// src: PC_PDB_2019 0x142a0ea50: fCombatSharedPathPartnerFollowDistance. One definition, two functions: its dynamic initializer 0x142a0ea50 and its atexit
// destructor 0x142b8eb90.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance("fCombatSharedPathPartnerFollowDistance", 64.0f);

// @f4 0x142b8ebd0
// src: PC_PDB_2019 0x142a0eac0: fCombatSharedPathPartnerFollowSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eac0 and its atexit
// destructor 0x142b8ebd0.
SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowSearchDistanceMult("fCombatSharedPathPartnerFollowSearchDistanceMult", 1.5f);

// @f4 0x142b8ec10
// src: PC_PDB_2019 0x142a0eb30: fCombatSharedPathPartnerSearchDistanceMult. One definition, two functions: its dynamic initializer 0x142a0eb30 and its atexit
// destructor 0x142b8ec10.
SettingT<GameSettingCollection> fCombatSharedPathPartnerSearchDistanceMult("fCombatSharedPathPartnerSearchDistanceMult", 1.5f);

// @f4 0x142b8ec50
// src: PC_PDB_2019 0x142a0eba0: fCombatSharedPathStartPartnerDistance. One definition, two functions: its dynamic initializer 0x142a0eba0 and its atexit
// destructor 0x142b8ec50.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerDistance("fCombatSharedPathStartPathPartnerDistance", 256.0f);

// @f4 0x142b8ec90
// src: PC_PDB_2019 0x142a0ec10: fCombatSharedPathStartPartnerPathDistance. One definition, two functions: its dynamic initializer 0x142a0ec10 and its atexit
// destructor 0x142b8ec90.
SettingT<GameSettingCollection> fCombatSharedPathStartPartnerPathDistance("fCombatSharedPathStartPartnerPathDistance", 128.0f);

// @f4 0x142b8ecd0
// src: PC_PDB_2019 0x142a0ec80: fCombatSharedPathUpdatePartnerTime. One definition, two functions: its dynamic initializer 0x142a0ec80 and its atexit
// destructor 0x142b8ecd0.
SettingT<GameSettingCollection> fCombatSharedPathUpdatePartnerTime("fCombatSharedPathUpdatePartnerTime", 0.25f);

// @f4 0x142b8ed10
// src: PC_PDB_2019 0x142a0ecf0: fCombatShoutHeadTrackingAngleMovingMult. One definition, two functions: its dynamic initializer 0x142a0ecf0 and its atexit
// destructor 0x142b8ed10.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMovingMult("fCombatShoutHeadTrackingAngleMovingMult", 0.5f);

// @f4 0x142b8ed50
// src: PC_PDB_2019 0x142a0ed60: fCombatShoutHeadTrackingAngleMult. One definition, two functions: its dynamic initializer 0x142a0ed60 and its atexit
// destructor 0x142b8ed50.
SettingT<GameSettingCollection> fCombatShoutHeadTrackingAngleMult("fCombatShoutHeadTrackingAngleMult", 0.9f);

// @f4 0x142b8ed90
// src: PC_PDB_2019 0x142a0edd0: fCombatShoutLongRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0edd0 and its atexit
// destructor 0x142b8ed90.
SettingT<GameSettingCollection> fCombatShoutLongRecoveryTime("fCombatShoutLongRecoveryTime", 60.0f);

// @f4 0x142b8edd0
// src: PC_PDB_2019 0x142a0ee40: fCombatShoutMaxHeadTrackingAngle. One definition, two functions: its dynamic initializer 0x142a0ee40 and its atexit
// destructor 0x142b8edd0.
SettingT<GameSettingCollection> fCombatShoutMaxHeadTrackingAngle("fCombatShoutMaxHeadTrackingAngle", 180.0f);

// @f4 0x142b8ee10
// src: PC_PDB_2019 0x142a0eeb0: fCombatShoutReleaseTime. One definition, two functions: its dynamic initializer 0x142a0eeb0 and its atexit
// destructor 0x142b8ee10.
SettingT<GameSettingCollection> fCombatShoutReleaseTime("fCombatShoutReleaseTime", 0.5f);

// @f4 0x142b8ee50
// src: PC_PDB_2019 0x142a0ef20: fCombatShoutShortRecoveryTime. One definition, two functions: its dynamic initializer 0x142a0ef20 and its atexit
// destructor 0x142b8ee50.
SettingT<GameSettingCollection> fCombatShoutShortRecoveryTime("fCombatShoutShortRecoveryTime", 10.0f);

// @f4 0x142b8ee90
// src: PC_PDB_2019 0x142a0ef90: fCombatSpecialAttackChanceMax. One definition, two functions: its dynamic initializer 0x142a0ef90 and its atexit
// destructor 0x142b8ee90.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMax("fCombatSpecialAttackChanceMax", 1.0f);

// @f4 0x142b8eed0
// src: PC_PDB_2019 0x142a0f000: fCombatSpecialAttackChanceMin. One definition, two functions: its dynamic initializer 0x142a0f000 and its atexit
// destructor 0x142b8eed0.
SettingT<GameSettingCollection> fCombatSpecialAttackChanceMin("fCombatSpecialAttackChanceMin", 0.0f);

// @f4 0x142b8ef10
// src: PC_PDB_2019 0x142a0f070: fCombatSpecialAttackDelayTime. One definition, two functions: its dynamic initializer 0x142a0f070 and its atexit
// destructor 0x142b8ef10.
SettingT<GameSettingCollection> fCombatSpecialAttackDelayTime("fCombatSpecialAttackDelayTime", 5.0f);

// @f4 0x142b8ef50
// src: PC_PDB_2019 0x142a0f0e0: fCombatStealthPointAttackedMaxValue. One definition, two functions: its dynamic initializer 0x142a0f0e0 and its atexit
// destructor 0x142b8ef50.
SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue("fCombatStealthPointAttackedMaxValue", 65.0f);

// @f4 0x142b8ef90
// src: PC_PDB_2019 0x142a0f150: fCombatStealthPointDetectedEventMaxValue. One definition, two functions: its dynamic initializer 0x142a0f150 and its atexit
// destructor 0x142b8ef90.
SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue("fCombatStealthPointDetectedEventMaxValue", 80.0f);

// @f4 0x142b8efd0
// src: PC_PDB_2019 0x142a0f1c0: fCombatStealthPointDetectionSoundThresholdRadius. One definition, two functions: its dynamic initializer 0x142a0f1c0 and its atexit
// destructor 0x142b8efd0.
SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius("fCombatStealthPointDetectionSoundThresholdRadius", 512.0f);

// @f4 0x142b8f010
// src: PC_PDB_2019 0x142a0f230: fCombatStealthPointDrainSoundMult. One definition, two functions: its dynamic initializer 0x142a0f230 and its atexit
// destructor 0x142b8f010.
SettingT<GameSettingCollection> fCombatStealthPointDrainSoundMult("fCombatStealthPointDrainSoundMult", 1.5f);

// @f4 0x142b8f050
// src: PC_PDB_2019 0x142a0f2a0: fCombatStealthPointDrainVisualMult. One definition, two functions: its dynamic initializer 0x142a0f2a0 and its atexit
// destructor 0x142b8f050.
SettingT<GameSettingCollection> fCombatStealthPointDrainVisualMult("fCombatStealthPointDrainVisualMult", 3.0f);

// @f4 0x142b8f090
// src: PC_PDB_2019 0x142a0f310: fCombatStealthPointKilledMaxValue. One definition, two functions: its dynamic initializer 0x142a0f310 and its atexit
// destructor 0x142b8f090.
SettingT<GameSettingCollection> fCombatStealthPointKilledMaxValue("fCombatStealthPointKilledMaxValue", 50.0f);

// @f4 0x142b8f0d0
// src: PC_PDB_2019 0x142a0f380: fCombatStealthPointLOSSoundValueThreshold. One definition, two functions: its dynamic initializer 0x142a0f380 and its atexit
// destructor 0x142b8f0d0.
SettingT<GameSettingCollection> fCombatStealthPointLOSSoundValueThreshold("fCombatStealthPointLOSSoundValueThreshold", 50.0f);

// @f4 0x142b8f110
// src: PC_PDB_2019 0x142a0f3f0: fCombatStealthPointMax. One definition, two functions: its dynamic initializer 0x142a0f3f0 and its atexit
// destructor 0x142b8f110.
SettingT<GameSettingCollection> fCombatStealthPointMax("fCombatStealthPointMax", 100.0f);

// @f4 0x142b8f150
// src: PC_PDB_2019 0x142a0f460: fCombatStealthPointRegenAlertDelayTime. One definition, two functions: its dynamic initializer 0x142a0f460 and its atexit
// destructor 0x142b8f150.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertDelayTime("fCombatStealthPointRegenAlertDelayTime", 10.0f);

// @f4 0x142b8f190
// src: PC_PDB_2019 0x142a0f4d0: fCombatStealthPointRegenAlertMult. One definition, two functions: its dynamic initializer 0x142a0f4d0 and its atexit
// destructor 0x142b8f190.
SettingT<GameSettingCollection> fCombatStealthPointRegenAlertMult("fCombatStealthPointRegenAlertMult", 20.0f);

// @f4 0x142b8f1d0
// src: PC_PDB_2019 0x142a0f540: fCombatStealthPointRegenAttackedDelayTime. One definition, two functions: its dynamic initializer 0x142a0f540 and its atexit
// destructor 0x142b8f1d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenAttackedDelayTime("fCombatStealthPointRegenAttackedDelayTime", 20.0f);

// @f4 0x142b8f210
// src: PC_PDB_2019 0x142a0f5b0: fCombatStealthPointRegenDetectedEventDelayTime. One definition, two functions: its dynamic initializer 0x142a0f5b0 and its atexit
// destructor 0x142b8f210.
SettingT<GameSettingCollection> fCombatStealthPointRegenDetectedEventDelayTime("fCombatStealthPointRegenDetectedEventDelayTime", 12.5f);

// @f4 0x142b8f250
// src: PC_PDB_2019 0x142a0f620: fCombatStealthPointRegenHostileMult. One definition, two functions: its dynamic initializer 0x142a0f620 and its atexit
// destructor 0x142b8f250.
SettingT<GameSettingCollection> fCombatStealthPointRegenHostileMult("fCombatStealthPointRegenHostileMult", 10.0f);

// @f4 0x142b8f290
// src: PC_PDB_2019 0x142a0f690: fCombatStealthPointRegenLostDelayTime. One definition, two functions: its dynamic initializer 0x142a0f690 and its atexit
// destructor 0x142b8f290.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostDelayTime("fCombatStealthPointRegenLostDelayTime", 1.0f);

// @f4 0x142b8f2d0
// src: PC_PDB_2019 0x142a0f700: fCombatStealthPointRegenLostMult. One definition, two functions: its dynamic initializer 0x142a0f700 and its atexit
// destructor 0x142b8f2d0.
SettingT<GameSettingCollection> fCombatStealthPointRegenLostMult("fCombatStealthPointRegenLostMult", 10.0f);

// @f4 0x142b8f310
// src: PC_PDB_2019 0x142a0f770: fCombatStealthPointRegenMin. One definition, two functions: its dynamic initializer 0x142a0f770 and its atexit
// destructor 0x142b8f310.
SettingT<GameSettingCollection> fCombatStealthPointRegenMin("fCombatStealthPointRegenMin", 1.0f);

// @f4 0x142b8f350
// src: PC_PDB_2019 0x142a0f7e0: fCombatStealthPointRegenSearchLocationDelayTime. One definition, two functions: its dynamic initializer 0x142a0f7e0 and its atexit
// destructor 0x142b8f350.
SettingT<GameSettingCollection> fCombatStealthPointRegenSearchLocationDelayTime("fCombatStealthPointRegenSearchLocationDelayTime", 30.0f);

// @f4 0x142b8f390
// src: PC_PDB_2019 0x142a0f850: fCombatStealthPointSoundThreshold. One definition, two functions: its dynamic initializer 0x142a0f850 and its atexit
// destructor 0x142b8f390.
SettingT<GameSettingCollection> fCombatStealthPointSoundThreshold("fCombatStealthPointSoundThreshold", 20.0f);

// @f4 0x142b8f3d0
// src: PC_PDB_2019 0x142a0f8c0: fCombatStrafeChanceMax. One definition, two functions: its dynamic initializer 0x142a0f8c0 and its atexit
// destructor 0x142b8f3d0.
SettingT<GameSettingCollection> fCombatStrafeChanceMax("fCombatStrafeChanceMax", 1.0f);

// @f4 0x142b8f410
// src: PC_PDB_2019 0x142a0f930: fCombatStrafeChanceMin. One definition, two functions: its dynamic initializer 0x142a0f930 and its atexit
// destructor 0x142b8f410.
SettingT<GameSettingCollection> fCombatStrafeChanceMin("fCombatStrafeChanceMin", 0.0f);

// @f4 0x142b8f450
// src: PC_PDB_2019 0x142a0f9a0: fCombatStrafeChanceTargetAimBonus. One definition, two functions: its dynamic initializer 0x142a0f9a0 and its atexit
// destructor 0x142b8f450.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimBonus("fCombatStrafeChanceTargetAimBonus", 0.25f);

// @f4 0x142b8f490
// src: PC_PDB_2019 0x142a0fa10: fCombatStrafeChanceTargetAimCone. One definition, two functions: its dynamic initializer 0x142a0fa10 and its atexit
// destructor 0x142b8f490.
SettingT<GameSettingCollection> fCombatStrafeChanceTargetAimCone("fCombatStrafeChanceTargetAimCone", 2.5f);

// @f4 0x142b8f4d0
// src: PC_PDB_2019 0x142a0fa80: fCombatStrafeCrouchChance. One definition, two functions: its dynamic initializer 0x142a0fa80 and its atexit
// destructor 0x142b8f4d0.
SettingT<GameSettingCollection> fCombatStrafeCrouchChance("fCombatStrafeCrouchChance", 0.75f);

// @f4 0x142b8f510
// src: PC_PDB_2019 0x142a0faf0: fCombatStrafeCrouchDistanceMax. One definition, two functions: its dynamic initializer 0x142a0faf0 and its atexit
// destructor 0x142b8f510.
SettingT<GameSettingCollection> fCombatStrafeCrouchDistanceMax("fCombatStrafeCrouchDistanceMax", 192.0f);

// @f4 0x142b8f550
// src: PC_PDB_2019 0x142a0fb60: fCombatStrafeDelayTimeMax. One definition, two functions: its dynamic initializer 0x142a0fb60 and its atexit
// destructor 0x142b8f550.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMax("fCombatStrafeDelayTimeMax", 5.0f);

// @f4 0x142b8f590
// src: PC_PDB_2019 0x142a0fbd0: fCombatStrafeDelayTimeMin. One definition, two functions: its dynamic initializer 0x142a0fbd0 and its atexit
// destructor 0x142b8f590.
SettingT<GameSettingCollection> fCombatStrafeDelayTimeMin("fCombatStrafeDelayTimeMin", 0.5f);

// @f4 0x142b8f5d0
// src: PC_PDB_2019 0x142a0fc40: fCombatStrafeDistanceMax. One definition, two functions: its dynamic initializer 0x142a0fc40 and its atexit
// destructor 0x142b8f5d0.
SettingT<GameSettingCollection> fCombatStrafeDistanceMax("fCombatStrafeDistanceMax", 384.0f);

// @f4 0x142b8f610
// src: PC_PDB_2019 0x142a0fcb0: fCombatStrafeDistanceMin. One definition, two functions: its dynamic initializer 0x142a0fcb0 and its atexit
// destructor 0x142b8f610.
SettingT<GameSettingCollection> fCombatStrafeDistanceMin("fCombatStrafeDistanceMin", 64.0f);

// @f4 0x142b8f650
// src: PC_PDB_2019 0x142a0fd20: fCombatStrafeMaxAngle. One definition, two functions: its dynamic initializer 0x142a0fd20 and its atexit
// destructor 0x142b8f650.
SettingT<GameSettingCollection> fCombatStrafeMaxAngle("fCombatStrafeMaxAngle", 45.0f);

// @f4 0x142b8f690
// src: PC_PDB_2019 0x142a0fd90: fCombatStrafeMinDistanceRadiusMult. One definition, two functions: its dynamic initializer 0x142a0fd90 and its atexit
// destructor 0x142b8f690.
SettingT<GameSettingCollection> fCombatStrafeMinDistanceRadiusMult("fCombatStrafeMinDistanceRadiusMult", 3.0f);

// @f4 0x142b8f6d0
// src: PC_PDB_2019 0x142a0fe00: fCombatStrafeOffsetMult. One definition, two functions: its dynamic initializer 0x142a0fe00 and its atexit
// destructor 0x142b8f6d0.
SettingT<GameSettingCollection> fCombatStrafeOffsetMult("fCombatStrafeOffsetMult", 0.25f);

// @f4 0x142b8f710
// src: PC_PDB_2019 0x142a0fe70: fCombatStrafeShuffleChance. One definition, two functions: its dynamic initializer 0x142a0fe70 and its atexit
// destructor 0x142b8f710.
SettingT<GameSettingCollection> fCombatStrafeShuffleChance("fCombatStrafeShuffleChance", 1.0f);

// @f4 0x142b8f750
// src: PC_PDB_2019 0x142a0fee0: fCombatStrafeShuffleDistanceMult. One definition, two functions: its dynamic initializer 0x142a0fee0 and its atexit
// destructor 0x142b8f750.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceMult("fCombatStrafeShuffleDistanceMult", 0.67f);

// @f4 0x142b8f790
// src: PC_PDB_2019 0x142a0ff50: fCombatStrafeShuffleDistanceOffset. One definition, two functions: its dynamic initializer 0x142a0ff50 and its atexit
// destructor 0x142b8f790.
SettingT<GameSettingCollection> fCombatStrafeShuffleDistanceOffset("fCombatStrafeShuffleDistanceOffset", 192.0f);

// @f4 0x142b8f7d0
// src: PC_PDB_2019 0x142a0ffc0: fCombatSuppressiveFireAdvanceDistance. One definition, two functions: its dynamic initializer 0x142a0ffc0 and its atexit
// destructor 0x142b8f7d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireAdvanceDistance("fCombatSuppressiveFireAdvanceDistance", 128.0f);

// @f4 0x142b8f810
// src: PC_PDB_2019 0x142a10030: fCombatSuppressiveFireFallbackDistance. One definition, two functions: its dynamic initializer 0x142a10030 and its atexit
// destructor 0x142b8f810.
SettingT<GameSettingCollection> fCombatSuppressiveFireFallbackDistance("fCombatSuppressiveFireFallbackDistance", 384.0f);

// @f4 0x142b8f850
// src: PC_PDB_2019 0x142a100a0: fCombatSuppressiveFireOrderChance. One definition, two functions: its dynamic initializer 0x142a100a0 and its atexit
// destructor 0x142b8f850.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChance("fCombatSuppressiveFireOrderChance", 0.5f);

// @f4 0x142b8f890
// src: PC_PDB_2019 0x142a10110: fCombatSuppressiveFireOrderChanceFallback. One definition, two functions: its dynamic initializer 0x142a10110 and its atexit
// destructor 0x142b8f890.
SettingT<GameSettingCollection> fCombatSuppressiveFireOrderChanceFallback("fCombatSuppressiveFireOrderChanceFallback", 1.0f);

// @f4 0x142b8f8d0
// src: PC_PDB_2019 0x142a10180: fCombatSuppressiveFirePathingWaitTime. One definition, two functions: its dynamic initializer 0x142a10180 and its atexit
// destructor 0x142b8f8d0.
SettingT<GameSettingCollection> fCombatSuppressiveFirePathingWaitTime("fCombatSuppressiveFirePathingWaitTime", 0.5f);

// @f4 0x142b8f910
// src: PC_PDB_2019 0x142a101f0: fCombatSuppressiveFireReloadCheckCoverTime. One definition, two functions: its dynamic initializer 0x142a101f0 and its atexit
// destructor 0x142b8f910.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckCoverTime("fCombatSuppressiveFireReloadCheckCoverTime", 1.0f);

// @f4 0x142b8f950
// src: PC_PDB_2019 0x142a10260: fCombatSuppressiveFireReloadCheckTime. One definition, two functions: its dynamic initializer 0x142a10260 and its atexit
// destructor 0x142b8f950.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadCheckTime("fCombatSuppressiveFireReloadCheckTime", 1.5f);

// @f4 0x142b8f990
// src: PC_PDB_2019 0x142a102d0: fCombatSuppressiveFireReloadImmediateScoreMult. One definition, two functions: its dynamic initializer 0x142a102d0 and its atexit
// destructor 0x142b8f990.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadImmediateScoreMult("fCombatSuppressiveFireReloadImmediateScoreMult", 0.1f);

// @f4 0x142b8f9d0
// src: PC_PDB_2019 0x142a10340: fCombatSuppressiveFireReloadScoreMult. One definition, two functions: its dynamic initializer 0x142a10340 and its atexit
// destructor 0x142b8f9d0.
SettingT<GameSettingCollection> fCombatSuppressiveFireReloadScoreMult("fCombatSuppressiveFireReloadScoreMult", 0.5f);

// @f4 0x142b8fa10
// src: PC_PDB_2019 0x142a103b0: fCombatSuppressiveFireScoreAngle. One definition, two functions: its dynamic initializer 0x142a103b0 and its atexit
// destructor 0x142b8fa10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngle("fCombatSuppressiveFireScoreAngle", 30.0f);

// @f4 0x142b8fa50
// src: PC_PDB_2019 0x142a10420: fCombatSuppressiveFireScoreAngleMax. One definition, two functions: its dynamic initializer 0x142a10420 and its atexit
// destructor 0x142b8fa50.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreAngleMax("fCombatSuppressiveFireScoreAngleMax", 4.0f);

// @f4 0x142b8fa90
// src: PC_PDB_2019 0x142a10490: fCombatSuppressiveFireScoreDistance. One definition, two functions: its dynamic initializer 0x142a10490 and its atexit
// destructor 0x142b8fa90.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistance("fCombatSuppressiveFireScoreDistance", 1024.0f);

// @f4 0x142b8fad0
// src: PC_PDB_2019 0x142a10500: fCombatSuppressiveFireScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a10500 and its atexit
// destructor 0x142b8fad0.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreDistanceMax("fCombatSuppressiveFireScoreDistanceMax", 16.0f);

// @f4 0x142b8fb10
// src: PC_PDB_2019 0x142a10570: fCombatSuppressiveFireScoreSelf. One definition, two functions: its dynamic initializer 0x142a10570 and its atexit
// destructor 0x142b8fb10.
SettingT<GameSettingCollection> fCombatSuppressiveFireScoreSelf("fCombatSuppressiveFireScoreSelf", 0.05f);

// @f4 0x142b8fb50
// src: PC_PDB_2019 0x142a105e0: fCombatSuppressiveFireThreatDistance. One definition, two functions: its dynamic initializer 0x142a105e0 and its atexit
// destructor 0x142b8fb50.
SettingT<GameSettingCollection> fCombatSuppressiveFireThreatDistance("fCombatSuppressiveFireThreatDistance", 256.0f);

// @f4 0x142b8fb90
// src: PC_PDB_2019 0x142a10650: fCombatSurroundDistanceMax. One definition, two functions: its dynamic initializer 0x142a10650 and its atexit
// destructor 0x142b8fb90.
SettingT<GameSettingCollection> fCombatSurroundDistanceMax("fCombatSurroundDistanceMax", 384.0f);

// @f4 0x142b8fbd0
// src: PC_PDB_2019 0x142a106c0: fCombatSurroundDistanceMin. One definition, two functions: its dynamic initializer 0x142a106c0 and its atexit
// destructor 0x142b8fbd0.
SettingT<GameSettingCollection> fCombatSurroundDistanceMin("fCombatSurroundDistanceMin", 128.0f);

// @f4 0x142b8fc10
// src: PC_PDB_2019 0x142a10730: fCombatTargetEngagedLastSeenDistance. One definition, two functions: its dynamic initializer 0x142a10730 and its atexit
// destructor 0x142b8fc10.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenDistance("fCombatTargetEngagedLastSeenDistance", 128.0f);

// @f4 0x142b8fc50
// src: PC_PDB_2019 0x142a107a0: fCombatTargetEngagedLastSeenTimeMax. One definition, two functions: its dynamic initializer 0x142a107a0 and its atexit
// destructor 0x142b8fc50.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMax("fCombatTargetEngagedLastSeenTimeMax", 8.0f);

// @f4 0x142b8fc90
// src: PC_PDB_2019 0x142a10810: fCombatTargetEngagedLastSeenTimeMin. One definition, two functions: its dynamic initializer 0x142a10810 and its atexit
// destructor 0x142b8fc90.
SettingT<GameSettingCollection> fCombatTargetEngagedLastSeenTimeMin("fCombatTargetEngagedLastSeenTimeMin", 3.0f);

// @f4 0x142b8fcd0
// src: PC_PDB_2019 0x142a10880: fCombatTargetLocationAvoidNodeRadiusOffset. One definition, two functions: its dynamic initializer 0x142a10880 and its atexit
// destructor 0x142b8fcd0.
SettingT<GameSettingCollection> fCombatTargetLocationAvoidNodeRadiusOffset("fCombatTargetLocationAvoidNodeRadiusOffset", -16.0f);

// @f4 0x142b8fd10
// src: PC_PDB_2019 0x142a108f0: fCombatTargetLocationCurrentReservationDistanceMult. One definition, two functions: its dynamic initializer 0x142a108f0 and its atexit
// destructor 0x142b8fd10.
SettingT<GameSettingCollection> fCombatTargetLocationCurrentReservationDistanceMult("fCombatTargetLocationCurrentReservationDistanceMult", 0.75f);

// @f4 0x142b8fd50
// src: PC_PDB_2019 0x142a10960: fCombatTargetLocationGoalDistanceOffsetAngle. One definition, two functions: its dynamic initializer 0x142a10960 and its atexit
// destructor 0x142b8fd50.
SettingT<GameSettingCollection> fCombatTargetLocationGoalDistanceOffsetAngle("fCombatTargetLocationGoalDistanceOffsetAngle", 120.0f);

// @f4 0x142b8fd90
// src: PC_PDB_2019 0x142a109d0: fCombatTargetLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a109d0 and its atexit
// destructor 0x142b8fd90.
SettingT<GameSettingCollection> fCombatTargetLocationMaxDistance("fCombatTargetLocationMaxDistance", 2048.0f);

// @f4 0x142b8fdd0
// src: PC_PDB_2019 0x142a10a40: fCombatTargetLocationMinDistanceMult. One definition, two functions: its dynamic initializer 0x142a10a40 and its atexit
// destructor 0x142b8fdd0.
SettingT<GameSettingCollection> fCombatTargetLocationMinDistanceMult("fCombatTargetLocationMinDistanceMult", 0.67f);

// @f4 0x142b8fe10
// src: PC_PDB_2019 0x142a10ab0: fCombatTargetLocationRadiusSizeMult. One definition, two functions: its dynamic initializer 0x142a10ab0 and its atexit
// destructor 0x142b8fe10.
SettingT<GameSettingCollection> fCombatTargetLocationRadiusSizeMult("fCombatTargetLocationRadiusSizeMult", 1.25f);

// @f4 0x142b8fe50
// src: PC_PDB_2019 0x142a10b20: fCombatTargetLocationRepositionAngleMult. One definition, two functions: its dynamic initializer 0x142a10b20 and its atexit
// destructor 0x142b8fe50.
SettingT<GameSettingCollection> fCombatTargetLocationRepositionAngleMult("fCombatTargetLocationRepositionAngleMult", 0.67f);

// @f4 0x142b8fe90
// src: PC_PDB_2019 0x142a10b90: fCombatTargetLocationWidthMax. One definition, two functions: its dynamic initializer 0x142a10b90 and its atexit
// destructor 0x142b8fe90.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMax("fCombatTargetLocationWidthMax", 180.0f);

// @f4 0x142b8fed0
// src: PC_PDB_2019 0x142a10c00: fCombatTargetLocationWidthMin. One definition, two functions: its dynamic initializer 0x142a10c00 and its atexit
// destructor 0x142b8fed0.
SettingT<GameSettingCollection> fCombatTargetLocationWidthMin("fCombatTargetLocationWidthMin", 10.0f);

// @f4 0x142b8ff10
// src: PC_PDB_2019 0x142a10c70: fCombatTargetLocationWidthSizeMult. One definition, two functions: its dynamic initializer 0x142a10c70 and its atexit
// destructor 0x142b8ff10.
SettingT<GameSettingCollection> fCombatTargetLocationWidthSizeMult("fCombatTargetLocationWidthSizeMult", 2.0f);

// @f4 0x142b8ff50
// src: PC_PDB_2019 0x142a10ce0: fCombatTargetRecentlySeenTime. One definition, two functions: its dynamic initializer 0x142a10ce0 and its atexit
// destructor 0x142b8ff50.
SettingT<GameSettingCollection> fCombatTargetRecentlySeenTime("fCombatTargetRecentlySeenTime", 15.0f);

// @f4 0x142b8ff90
// src: PC_PDB_2019 0x142a10d50: fCombatTargetRefValidMinDistance. One definition, two functions: its dynamic initializer 0x142a10d50 and its atexit
// destructor 0x142b8ff90.
SettingT<GameSettingCollection> fCombatTargetRefValidMinDistance("fCombatTargetRefValidMinDistance", 256.0f);

// @f4 0x142b8ffd0
// src: PC_PDB_2019 0x142a10dc0: fCombatTargetSelectorAimConeOffset. One definition, two functions: its dynamic initializer 0x142a10dc0 and its atexit
// destructor 0x142b8ffd0.
SettingT<GameSettingCollection> fCombatTargetSelectorAimConeOffset("fCombatTargetSelectorAimConeOffset", 15.0f);

// @f4 0x142b90010
// src: PC_PDB_2019 0x142a10e30: fCombatTargetSelectorDetectionTimeLimit. One definition, two functions: its dynamic initializer 0x142a10e30 and its atexit
// destructor 0x142b90010.
SettingT<GameSettingCollection> fCombatTargetSelectorDetectionTimeLimit("fCombatTargetSelectorDetectionTimeLimit", 2.0f);

// @f4 0x142b90050
// src: PC_PDB_2019 0x142a10ea0: fCombatTargetSelectorDistanceHeightMult. One definition, two functions: its dynamic initializer 0x142a10ea0 and its atexit
// destructor 0x142b90050.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceHeightMult("fCombatTargetSelectorDistanceHeightMult", 2.0f);

// @f4 0x142b90090
// src: PC_PDB_2019 0x142a10f10: fCombatTargetSelectorDistanceMax. One definition, two functions: its dynamic initializer 0x142a10f10 and its atexit
// destructor 0x142b90090.
SettingT<GameSettingCollection> fCombatTargetSelectorDistanceMax("fCombatTargetSelectorDistanceMax", 4096.0f);

// @f4 0x142b900d0
// src: PC_PDB_2019 0x142a10f80: fCombatTargetSelectorFocusTargetDistance. One definition, two functions: its dynamic initializer 0x142a10f80 and its atexit
// destructor 0x142b900d0.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetDistance("fCombatTargetSelectorFocusTargetDistance", 512.0f);

// @f4 0x142b90110
// src: PC_PDB_2019 0x142a10ff0: fCombatTargetSelectorFocusTargetLastAttackTime. One definition, two functions: its dynamic initializer 0x142a10ff0 and its atexit
// destructor 0x142b90110.
SettingT<GameSettingCollection> fCombatTargetSelectorFocusTargetLastAttackTime("fCombatTargetSelectorFocusTargetLastAttackTime", 5.0f);

// @f4 0x142b90150
// src: PC_PDB_2019 0x142a11060: fCombatTargetSelectorLastAttackTimeLimit. One definition, two functions: its dynamic initializer 0x142a11060 and its atexit
// destructor 0x142b90150.
SettingT<GameSettingCollection> fCombatTargetSelectorLastAttackTimeLimit("fCombatTargetSelectorLastAttackTimeLimit", 5.0f);

// @f4 0x142b90190
// src: PC_PDB_2019 0x142a110d0: fCombatTargetSelectorLastKnownTimeLimit. One definition, two functions: its dynamic initializer 0x142a110d0 and its atexit
// destructor 0x142b90190.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeLimit("fCombatTargetSelectorLastKnownTimeLimit", 1.0f);

// @f4 0x142b901d0
// src: PC_PDB_2019 0x142a11140: fCombatTargetSelectorLastKnownTimeMax. One definition, two functions: its dynamic initializer 0x142a11140 and its atexit
// destructor 0x142b901d0.
SettingT<GameSettingCollection> fCombatTargetSelectorLastKnownTimeMax("fCombatTargetSelectorLastKnownTimeMax", 120.0f);

// @f4 0x142b90210
// src: PC_PDB_2019 0x142a111b0: fCombatTargetSelectorLastSuspectedTimeLimit. One definition, two functions: its dynamic initializer 0x142a111b0 and its atexit
// destructor 0x142b90210.
SettingT<GameSettingCollection> fCombatTargetSelectorLastSuspectedTimeLimit("fCombatTargetSelectorLastSuspectedTimeLimit", 30.0f);

// @f4 0x142b90250
// src: PC_PDB_2019 0x142a11220: fCombatTargetSelectorOptimalRangeMult. One definition, two functions: its dynamic initializer 0x142a11220 and its atexit
// destructor 0x142b90250.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeMult("fCombatTargetSelectorOptimalRangeMult", 0.5f);

// @f4 0x142b90290
// src: PC_PDB_2019 0x142a11290: fCombatTargetSelectorOptimalRangeOffset. One definition, two functions: its dynamic initializer 0x142a11290 and its atexit
// destructor 0x142b90290.
SettingT<GameSettingCollection> fCombatTargetSelectorOptimalRangeOffset("fCombatTargetSelectorOptimalRangeOffset", 384.0f);

// @f4 0x142b902d0
// src: PC_PDB_2019 0x142a11300: fCombatTargetSelectorRecentLOSTimeLimit. One definition, two functions: its dynamic initializer 0x142a11300 and its atexit
// destructor 0x142b902d0.
SettingT<GameSettingCollection> fCombatTargetSelectorRecentLOSTimeLimit("fCombatTargetSelectorRecentLOSTimeLimit", 2.0f);

// @f4 0x142b90310
// src: PC_PDB_2019 0x142a11370: fCombatTargetSelectorScore360LOS. One definition, two functions: its dynamic initializer 0x142a11370 and its atexit
// destructor 0x142b90310.
SettingT<GameSettingCollection> fCombatTargetSelectorScore360LOS("fCombatTargetSelectorScore360LOS", 1000.0f);

// @f4 0x142b90350
// src: PC_PDB_2019 0x142a113e0: fCombatTargetSelectorScoreCurrentTarget. One definition, two functions: its dynamic initializer 0x142a113e0 and its atexit
// destructor 0x142b90350.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreCurrentTarget("fCombatTargetSelectorScoreCurrentTarget", 100.0f);

// @f4 0x142b90390
// src: PC_PDB_2019 0x142a11450: fCombatTargetSelectorScoreDistanceMax. One definition, two functions: its dynamic initializer 0x142a11450 and its atexit
// destructor 0x142b90390.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMax("fCombatTargetSelectorScoreDistanceMax", 1000.0f);

// @f4 0x142b903d0
// src: PC_PDB_2019 0x142a114c0: fCombatTargetSelectorScoreDistanceMin. One definition, two functions: its dynamic initializer 0x142a114c0 and its atexit
// destructor 0x142b903d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreDistanceMin("fCombatTargetSelectorScoreDistanceMin", 1250.0f);

// @f4 0x142b90410
// src: PC_PDB_2019 0x142a11530: fCombatTargetSelectorScoreFocusTarget. One definition, two functions: its dynamic initializer 0x142a11530 and its atexit
// destructor 0x142b90410.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreFocusTarget("fCombatTargetSelectorScoreFocusTarget", -500.0f);

// @f4 0x142b90450
// src: PC_PDB_2019 0x142a115a0: fCombatTargetSelectorScoreLastKnownTime. One definition, two functions: its dynamic initializer 0x142a115a0 and its atexit
// destructor 0x142b90450.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreLastKnownTime("fCombatTargetSelectorScoreLastKnownTime", -1.0f);

// @f4 0x142b90490
// src: PC_PDB_2019 0x142a11610: fCombatTargetSelectorScorePreferredTarget. One definition, two functions: its dynamic initializer 0x142a11610 and its atexit
// destructor 0x142b90490.
SettingT<GameSettingCollection> fCombatTargetSelectorScorePreferredTarget("fCombatTargetSelectorScorePreferredTarget", 10000.0f);

// @f4 0x142b904d0
// src: PC_PDB_2019 0x142a11680: fCombatTargetSelectorScoreTargetBehind. One definition, two functions: its dynamic initializer 0x142a11680 and its atexit
// destructor 0x142b904d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetBehind("fCombatTargetSelectorScoreTargetBehind ", 100.0f);

// @f4 0x142b90510
// src: PC_PDB_2019 0x142a116f0: fCombatTargetSelectorScoreTargetClose. One definition, two functions: its dynamic initializer 0x142a116f0 and its atexit
// destructor 0x142b90510.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetClose("fCombatTargetSelectorScoreTargetClose", 50.0f);

// @f4 0x142b90550
// src: PC_PDB_2019 0x142a11760: fCombatTargetSelectorScoreTargetDirection. One definition, two functions: its dynamic initializer 0x142a11760 and its atexit
// destructor 0x142b90550.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDirection("fCombatTargetSelectorScoreTargetDirection", 100.0f);

// @f4 0x142b90590
// src: PC_PDB_2019 0x142a117d0: fCombatTargetSelectorScoreTargetDying. One definition, two functions: its dynamic initializer 0x142a117d0 and its atexit
// destructor 0x142b90590.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetDying("fCombatTargetSelectorScoreTargetDying", -500.0f);

// @f4 0x142b905d0
// src: PC_PDB_2019 0x142a11840: fCombatTargetSelectorScoreTargetEngaged. One definition, two functions: its dynamic initializer 0x142a11840 and its atexit
// destructor 0x142b905d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetEngaged("fCombatTargetSelectorScoreTargetEngaged", 100.0f);

// @f4 0x142b90610
// src: PC_PDB_2019 0x142a118b0: fCombatTargetSelectorScoreTargetFleeing. One definition, two functions: its dynamic initializer 0x142a118b0 and its atexit
// destructor 0x142b90610.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetFleeing("fCombatTargetSelectorScoreTargetFleeing", -500.0f);

// @f4 0x142b90650
// src: PC_PDB_2019 0x142a11920: fCombatTargetSelectorScoreTargetMountedMelee. One definition, two functions: its dynamic initializer 0x142a11920 and its atexit
// destructor 0x142b90650.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetMountedMelee("fCombatTargetSelectorScoreTargetMountedMelee", -1000.0f);

// @f4 0x142b90690
// src: PC_PDB_2019 0x142a11990: fCombatTargetSelectorScoreTargetSharedBonus. One definition, two functions: its dynamic initializer 0x142a11990 and its atexit
// destructor 0x142b90690.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedBonus("fCombatTargetSelectorScoreTargetSharedBonus", 50.0f);

// @f4 0x142b906d0
// src: PC_PDB_2019 0x142a11a00: fCombatTargetSelectorScoreTargetSharedPenalty. One definition, two functions: its dynamic initializer 0x142a11a00 and its atexit
// destructor 0x142b906d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSharedPenalty("fCombatTargetSelectorScoreTargetSharedPenalty", -100.0f);

// @f4 0x142b90710
// src: PC_PDB_2019 0x142a11a70: fCombatTargetSelectorScoreTargetSpaceInvalid. One definition, two functions: its dynamic initializer 0x142a11a70 and its atexit
// destructor 0x142b90710.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetSpaceInvalid("fCombatTargetSelectorScoreTargetSpaceInvalid", -2500.0f);

// @f4 0x142b90750
// src: PC_PDB_2019 0x142a11ae0: fCombatTargetSelectorScoreTargetUnreachable. One definition, two functions: its dynamic initializer 0x142a11ae0 and its atexit
// destructor 0x142b90750.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreTargetUnreachable("fCombatTargetSelectorScoreTargetUnreachable", -2000.0f);

// @f4 0x142b90790
// src: PC_PDB_2019 0x142a11b50: fCombatTargetSelectorScoreThreatPercent1. One definition, two functions: its dynamic initializer 0x142a11b50 and its atexit
// destructor 0x142b90790.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent1("fCombatTargetSelectorScoreThreatPercent1", -500.0f);

// @f4 0x142b907d0
// src: PC_PDB_2019 0x142a11bc0: fCombatTargetSelectorScoreThreatPercent2. One definition, two functions: its dynamic initializer 0x142a11bc0 and its atexit
// destructor 0x142b907d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent2("fCombatTargetSelectorScoreThreatPercent2", -250.0f);

// @f4 0x142b90810
// src: PC_PDB_2019 0x142a11c30: fCombatTargetSelectorScoreThreatPercent3. One definition, two functions: its dynamic initializer 0x142a11c30 and its atexit
// destructor 0x142b90810.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent3("fCombatTargetSelectorScoreThreatPercent3", 0.0f);

// @f4 0x142b90850
// src: PC_PDB_2019 0x142a11ca0: fCombatTargetSelectorScoreThreatPercent4. One definition, two functions: its dynamic initializer 0x142a11ca0 and its atexit
// destructor 0x142b90850.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent4("fCombatTargetSelectorScoreThreatPercent4", 150.0f);

// @f4 0x142b90890
// src: PC_PDB_2019 0x142a11d10: fCombatTargetSelectorScoreThreatPercent5. One definition, two functions: its dynamic initializer 0x142a11d10 and its atexit
// destructor 0x142b90890.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreThreatPercent5("fCombatTargetSelectorScoreThreatPercent5", 250.0f);

// @f4 0x142b908d0
// src: PC_PDB_2019 0x142a11d80: fCombatTargetSelectorScoreUndetected. One definition, two functions: its dynamic initializer 0x142a11d80 and its atexit
// destructor 0x142b908d0.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreUndetected("fCombatTargetSelectorScoreUndetected", -100000.0f);

// @f4 0x142b90910
// src: PC_PDB_2019 0x142a11df0: fCombatTargetSelectorScoreWeaponType. One definition, two functions: its dynamic initializer 0x142a11df0 and its atexit
// destructor 0x142b90910.
SettingT<GameSettingCollection> fCombatTargetSelectorScoreWeaponType("fCombatTargetSelectorScoreWeaponType", 100.0f);

// @f4 0x142b90950
// src: PC_PDB_2019 0x142a11e60: fCombatTargetSelectorSwitchedUpdateTime. One definition, two functions: its dynamic initializer 0x142a11e60 and its atexit
// destructor 0x142b90950.
SettingT<GameSettingCollection> fCombatTargetSelectorSwitchedUpdateTime("fCombatTargetSelectorSwitchedUpdateTime", 3.0f);

// @f4 0x142b90990
// src: PC_PDB_2019 0x142a11ed0: fCombatTargetSelectorTargetBehindLastAttackTime. One definition, two functions: its dynamic initializer 0x142a11ed0 and its atexit
// destructor 0x142b90990.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetBehindLastAttackTime("fCombatTargetSelectorTargetBehindLastAttackTime", 5.0f);

// @f4 0x142b909d0
// src: PC_PDB_2019 0x142a11f40: fCombatTargetSelectorTargetCloseDistance. One definition, two functions: its dynamic initializer 0x142a11f40 and its atexit
// destructor 0x142b909d0.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetCloseDistance("fCombatTargetSelectorTargetCloseDistance", 256.0f);

// @f4 0x142b90a10
// src: PC_PDB_2019 0x142a11fb0: fCombatTargetSelectorTargetDirectionCone. One definition, two functions: its dynamic initializer 0x142a11fb0 and its atexit
// destructor 0x142b90a10.
SettingT<GameSettingCollection> fCombatTargetSelectorTargetDirectionCone("fCombatTargetSelectorTargetDirectionCone", 120.0f);

// @f4 0x142b90a50
// src: PC_PDB_2019 0x142a12020: fCombatTargetSelectorThreatDistanceMax. One definition, two functions: its dynamic initializer 0x142a12020 and its atexit
// destructor 0x142b90a50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMax("fCombatTargetSelectorThreatDistanceMax", 3072.0f);

// @f4 0x142b90a90
// src: PC_PDB_2019 0x142a12090: fCombatTargetSelectorThreatDistanceMin. One definition, two functions: its dynamic initializer 0x142a12090 and its atexit
// destructor 0x142b90a90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMin("fCombatTargetSelectorThreatDistanceMin", 1536.0f);

// @f4 0x142b90ad0
// src: PC_PDB_2019 0x142a12100: fCombatTargetSelectorThreatDistanceMultMax. One definition, two functions: its dynamic initializer 0x142a12100 and its atexit
// destructor 0x142b90ad0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMax("fCombatTargetSelectorThreatDistanceMultMax", 0.25f);

// @f4 0x142b90b10
// src: PC_PDB_2019 0x142a12170: fCombatTargetSelectorThreatDistanceMultMin. One definition, two functions: its dynamic initializer 0x142a12170 and its atexit
// destructor 0x142b90b10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatDistanceMultMin("fCombatTargetSelectorThreatDistanceMultMin", 1.0f);

// @f4 0x142b90b50
// src: PC_PDB_2019 0x142a121e0: fCombatTargetSelectorThreatEngagedDistanceOffset. One definition, two functions: its dynamic initializer 0x142a121e0 and its atexit
// destructor 0x142b90b50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatEngagedDistanceOffset("fCombatTargetSelectorThreatEngagedDistanceOffset", 768.0f);

// @f4 0x142b90b90
// src: PC_PDB_2019 0x142a12250: fCombatTargetSelectorThreatPercent1. One definition, two functions: its dynamic initializer 0x142a12250 and its atexit
// destructor 0x142b90b90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent1("fCombatTargetSelectorThreatPercent1", 0.01f);

// @f4 0x142b90bd0
// src: PC_PDB_2019 0x142a122c0: fCombatTargetSelectorThreatPercent2. One definition, two functions: its dynamic initializer 0x142a122c0 and its atexit
// destructor 0x142b90bd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent2("fCombatTargetSelectorThreatPercent2", 0.05f);

// @f4 0x142b90c10
// src: PC_PDB_2019 0x142a12330: fCombatTargetSelectorThreatPercent3. One definition, two functions: its dynamic initializer 0x142a12330 and its atexit
// destructor 0x142b90c10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent3("fCombatTargetSelectorThreatPercent3", 0.1f);

// @f4 0x142b90c50
// src: PC_PDB_2019 0x142a123a0: fCombatTargetSelectorThreatPercent4. One definition, two functions: its dynamic initializer 0x142a123a0 and its atexit
// destructor 0x142b90c50.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent4("fCombatTargetSelectorThreatPercent4", 0.25f);

// @f4 0x142b90c90
// src: PC_PDB_2019 0x142a12410: fCombatTargetSelectorThreatPercent5. One definition, two functions: its dynamic initializer 0x142a12410 and its atexit
// destructor 0x142b90c90.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercent5("fCombatTargetSelectorThreatPercent5", 0.5f);

// @f4 0x142b90cd0
// src: PC_PDB_2019 0x142a12480: fCombatTargetSelectorThreatPercentMemberHealthMultMax. One definition, two functions: its dynamic initializer 0x142a12480 and its atexit
// destructor 0x142b90cd0.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMax("fCombatTargetSelectorThreatPercentMemberHealthMultMax", 0.33f);

// @f4 0x142b90d10
// src: PC_PDB_2019 0x142a124f0: fCombatTargetSelectorThreatPercentMemberHealthMultMin. One definition, two functions: its dynamic initializer 0x142a124f0 and its atexit
// destructor 0x142b90d10.
SettingT<GameSettingCollection> fCombatTargetSelectorThreatPercentMemberHealthMultMin("fCombatTargetSelectorThreatPercentMemberHealthMultMin", 0.1f);

// @f4 0x142b90d50
// src: PC_PDB_2019 0x142a12560: fCombatTargetSelectorUpdateTime. One definition, two functions: its dynamic initializer 0x142a12560 and its atexit
// destructor 0x142b90d50.
SettingT<GameSettingCollection> fCombatTargetSelectorUpdateTime("fCombatTargetSelectorUpdateTime", 1.0f);

// @f4 0x142b90d90
// src: PC_PDB_2019 0x142a125d0: fCombatTargetThreatenedDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a125d0 and its atexit
// destructor 0x142b90d90.
SettingT<GameSettingCollection> fCombatTargetThreatenedDistanceThreshold("fCombatTargetThreatenedDistanceThreshold", 512.0f);

// @f4 0x142b90dd0
// src: PC_PDB_2019 0x142a12640: fCombatTargetValidLastSeenTime. One definition, two functions: its dynamic initializer 0x142a12640 and its atexit
// destructor 0x142b90dd0.
SettingT<GameSettingCollection> fCombatTargetValidLastSeenTime("fCombatTargetValidLastSeenTime", 60.0f);

// @f4 0x142b90e10
// src: PC_PDB_2019 0x142a126b0: fCombatTargetVisibilityDecayRate. One definition, two functions: its dynamic initializer 0x142a126b0 and its atexit
// destructor 0x142b90e10.
SettingT<GameSettingCollection> fCombatTargetVisibilityDecayRate("fCombatTargetVisibilityDecayRate", 0.1f);

// @f4 0x142b90e50
// src: PC_PDB_2019 0x142a12720: fCombatTargetVisibilityGrowthRate. One definition, two functions: its dynamic initializer 0x142a12720 and its atexit
// destructor 0x142b90e50.
SettingT<GameSettingCollection> fCombatTargetVisibilityGrowthRate("fCombatTargetVisibilityGrowthRate", 0.15f);

// @f4 0x142b90e90
// src: PC_PDB_2019 0x142a12790: fCombatThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12790 and its atexit
// destructor 0x142b90e90.
SettingT<GameSettingCollection> fCombatThreatAnticipateTime("fCombatThreatAnticipateTime", 1.0f);

// @f4 0x142b90ed0
// src: PC_PDB_2019 0x142a12800: fCombatThreatBufferRadius. One definition, two functions: its dynamic initializer 0x142a12800 and its atexit
// destructor 0x142b90ed0.
SettingT<GameSettingCollection> fCombatThreatBufferRadius("fCombatThreatBufferRadius", 16.0f);

// @f4 0x142b90f10
// src: PC_PDB_2019 0x142a12870: fCombatThreatCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12870 and its atexit
// destructor 0x142b90f10.
SettingT<GameSettingCollection> fCombatThreatCacheVelocityTime("fCombatThreatCacheVelocityTime", 0.33f);

// @f4 0x142b90f50
// src: PC_PDB_2019 0x142a128e0: fCombatThreatCheckLocationTime. One definition, two functions: its dynamic initializer 0x142a128e0 and its atexit
// destructor 0x142b90f50.
SettingT<GameSettingCollection> fCombatThreatCheckLocationTime("fCombatThreatCheckLocationTime", 3.0f);

// @f4 0x142b90f90
// src: PC_PDB_2019 0x142a12950: fCombatThreatCollisionMaximumMoveTime. One definition, two functions: its dynamic initializer 0x142a12950 and its atexit
// destructor 0x142b90f90.
SettingT<GameSettingCollection> fCombatThreatCollisionMaximumMoveTime("fCombatThreatCollisionMaximumMoveTime", 0.5f);

// @f4 0x142b90fd0
// src: PC_PDB_2019 0x142a129c0: fCombatThreatDangerousObjectHealth. One definition, two functions: its dynamic initializer 0x142a129c0 and its atexit
// destructor 0x142b90fd0.
SettingT<GameSettingCollection> fCombatThreatDangerousObjectHealth("fCombatThreatDangerousObjectHealth", 30.0f);

// @f4 0x142b91010
// src: PC_PDB_2019 0x142a12a30: fCombatThreatExplosionDetectionDistance. One definition, two functions: its dynamic initializer 0x142a12a30 and its atexit
// destructor 0x142b91010.
SettingT<GameSettingCollection> fCombatThreatExplosionDetectionDistance("fCombatThreatExplosionDetectionDistance", 384.0f);

// @f4 0x142b91050
// src: PC_PDB_2019 0x142a12aa0: fCombatThreatExplosionExpireTime. One definition, two functions: its dynamic initializer 0x142a12aa0 and its atexit
// destructor 0x142b91050.
SettingT<GameSettingCollection> fCombatThreatExplosionExpireTime("fCombatThreatExplosionExpireTime", 1.0f);

// @f4 0x142b91090
// src: PC_PDB_2019 0x142a12b10: fCombatThreatExplosionMinimumDamage. One definition, two functions: its dynamic initializer 0x142a12b10 and its atexit
// destructor 0x142b91090.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumDamage("fCombatThreatExplosionMinimumDamage", 20.0f);

// @f4 0x142b910d0
// src: PC_PDB_2019 0x142a12b80: fCombatThreatExplosionMinimumRadius. One definition, two functions: its dynamic initializer 0x142a12b80 and its atexit
// destructor 0x142b910d0.
SettingT<GameSettingCollection> fCombatThreatExplosionMinimumRadius("fCombatThreatExplosionMinimumRadius", 32.0f);

// @f4 0x142b91110
// src: PC_PDB_2019 0x142a12bf0: fCombatThreatExplosiveObjectThreatTime. One definition, two functions: its dynamic initializer 0x142a12bf0 and its atexit
// destructor 0x142b91110.
SettingT<GameSettingCollection> fCombatThreatExplosiveObjectThreatTime("fCombatThreatExplosiveObjectThreatTime", 3.0f);

// @f4 0x142b91150
// src: PC_PDB_2019 0x142a12c60: fCombatThreatGrenadeStartTime. One definition, two functions: its dynamic initializer 0x142a12c60 and its atexit
// destructor 0x142b91150.
SettingT<GameSettingCollection> fCombatThreatGrenadeStartTime("fCombatThreatGrenadeStartTime", 0.5f);

// @f4 0x142b91190
// src: PC_PDB_2019 0x142a12cd0: fCombatThreatLOFExpireTime. One definition, two functions: its dynamic initializer 0x142a12cd0 and its atexit
// destructor 0x142b91190.
SettingT<GameSettingCollection> fCombatThreatLOFExpireTime("fCombatThreatLOFExpireTime", 0.25f);

// @f4 0x142b911d0
// src: PC_PDB_2019 0x142a12d40: fCombatThreatLOFMaxLength. One definition, two functions: its dynamic initializer 0x142a12d40 and its atexit
// destructor 0x142b911d0.
SettingT<GameSettingCollection> fCombatThreatLOFMaxLength("fCombatThreatLOFMaxLength", 4096.0f);

// @f4 0x142b91210
// src: PC_PDB_2019 0x142a12db0: fCombatThreatLOFSpeedThreshold. One definition, two functions: its dynamic initializer 0x142a12db0 and its atexit
// destructor 0x142b91210.
SettingT<GameSettingCollection> fCombatThreatLOFSpeedThreshold("fCombatThreatLOFSpeedThreshold", 2500.0f);

// @f4 0x142b91250
// src: PC_PDB_2019 0x142a12e20: fCombatThreatMeleeExpireTime. One definition, two functions: its dynamic initializer 0x142a12e20 and its atexit
// destructor 0x142b91250.
SettingT<GameSettingCollection> fCombatThreatMeleeExpireTime("fCombatThreatMeleeExpireTime", 0.5f);

// @f4 0x142b91290
// src: PC_PDB_2019 0x142a12e90: fCombatThreatMineEndTime. One definition, two functions: its dynamic initializer 0x142a12e90 and its atexit
// destructor 0x142b91290.
SettingT<GameSettingCollection> fCombatThreatMineEndTime("fCombatThreatMineEndTime", 3.0f);

// @f4 0x142b912d0
// src: PC_PDB_2019 0x142a12f00: fCombatThreatMissedThreatAnticipateTime. One definition, two functions: its dynamic initializer 0x142a12f00 and its atexit
// destructor 0x142b912d0.
SettingT<GameSettingCollection> fCombatThreatMissedThreatAnticipateTime("fCombatThreatMissedThreatAnticipateTime", 0.25f);

// @f4 0x142b91310
// src: PC_PDB_2019 0x142a12f70: fCombatThreatMissedThreatRadius. One definition, two functions: its dynamic initializer 0x142a12f70 and its atexit
// destructor 0x142b91310.
SettingT<GameSettingCollection> fCombatThreatMissedThreatRadius("fCombatThreatMissedThreatRadius", 64.0f);

// @f4 0x142b91350
// src: PC_PDB_2019 0x142a12fe0: fCombatThreatProjectileCacheVelocityTime. One definition, two functions: its dynamic initializer 0x142a12fe0 and its atexit
// destructor 0x142b91350.
SettingT<GameSettingCollection> fCombatThreatProjectileCacheVelocityTime("fCombatThreatProjectileCacheVelocityTime", 0.1f);

// @f4 0x142b91390
// src: PC_PDB_2019 0x142a13050: fCombatThreatProjectileMaxDistance. One definition, two functions: its dynamic initializer 0x142a13050 and its atexit
// destructor 0x142b91390.
SettingT<GameSettingCollection> fCombatThreatProjectileMaxDistance("fCombatThreatProjectileMaxDistance", 8192.0f);

// @f4 0x142b913d0
// src: PC_PDB_2019 0x142a130c0: fCombatThreatSetupPathAnticipateTime. One definition, two functions: its dynamic initializer 0x142a130c0 and its atexit
// destructor 0x142b913d0.
SettingT<GameSettingCollection> fCombatThreatSetupPathAnticipateTime("fCombatThreatSetupPathAnticipateTime", 0.5f);

// @f4 0x142b91410
// src: PC_PDB_2019 0x142a13130: fCombatThreatSetupPathAvoidNodeCost. One definition, two functions: its dynamic initializer 0x142a13130 and its atexit
// destructor 0x142b91410.
SettingT<GameSettingCollection> fCombatThreatSetupPathAvoidNodeCost("fCombatThreatSetupPathAvoidNodeCost", 1.5f);

// @f4 0x142b91450
// src: PC_PDB_2019 0x142a131a0: fCombatThreatSetupPathEndTime. One definition, two functions: its dynamic initializer 0x142a131a0 and its atexit
// destructor 0x142b91450.
SettingT<GameSettingCollection> fCombatThreatSetupPathEndTime("fCombatThreatSetupPathEndTime", 10.0f);

// @f4 0x142b91490
// src: PC_PDB_2019 0x142a13210: fCombatThreatSetupPathStartTime. One definition, two functions: its dynamic initializer 0x142a13210 and its atexit
// destructor 0x142b91490.
SettingT<GameSettingCollection> fCombatThreatSetupPathStartTime("fCombatThreatSetupPathStartTime", 0.25f);

// @f4 0x142b914d0
// src: PC_PDB_2019 0x142a13280: fCombatThreatTimedExplosionLength. One definition, two functions: its dynamic initializer 0x142a13280 and its atexit
// destructor 0x142b914d0.
SettingT<GameSettingCollection> fCombatThreatTimedExplosionLength("fCombatThreatTimedExplosionLength", 7.5f);

// @f4 0x142b91510
// src: PC_PDB_2019 0x142a132f0: fCombatThreatUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142a132f0 and its atexit
// destructor 0x142b91510.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMax("fCombatThreatUpdateTimeMax", 0.25f);

// @f4 0x142b91550
// src: PC_PDB_2019 0x142a13360: fCombatThreatUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142a13360 and its atexit
// destructor 0x142b91550.
SettingT<GameSettingCollection> fCombatThreatUpdateTimeMin("fCombatThreatUpdateTimeMin", 0.125f);

// @f4 0x142b91590
// src: PC_PDB_2019 0x142a133d0: fCombatThreatViewCone. One definition, two functions: its dynamic initializer 0x142a133d0 and its atexit
// destructor 0x142b91590.
SettingT<GameSettingCollection> fCombatThreatViewCone("fCombatThreatViewCone", 120.0f);

// @f4 0x142b915d0
// src: PC_PDB_2019 0x142a13440: fCombatUnreachableTargetCheckTime. One definition, two functions: its dynamic initializer 0x142a13440 and its atexit
// destructor 0x142b915d0.
SettingT<GameSettingCollection> fCombatUnreachableTargetCheckTime("fCombatUnreachableTargetCheckTime", 1.0f);

// @f4 0x142b91610
// src: PC_PDB_2019 0x142a134b0: fCombatUnreachableTargetCurrentScoreMult. One definition, two functions: its dynamic initializer 0x142a134b0 and its atexit
// destructor 0x142b91610.
SettingT<GameSettingCollection> fCombatUnreachableTargetCurrentScoreMult("fCombatUnreachableTargetCurrentScoreMult", 2.0f);

// @f4 0x142b91650
// src: PC_PDB_2019 0x142a13520: fCombatUnreachableTargetPlayerScoreMult. One definition, two functions: its dynamic initializer 0x142a13520 and its atexit
// destructor 0x142b91650.
SettingT<GameSettingCollection> fCombatUnreachableTargetPlayerScoreMult("fCombatUnreachableTargetPlayerScoreMult", 2.0f);

// @f4 0x142b91690
// src: PC_PDB_2019 0x142a13590: fCombatUseTurretInitialUpdateTime. One definition, two functions: its dynamic initializer 0x142a13590 and its atexit
// destructor 0x142b91690.
SettingT<GameSettingCollection> fCombatUseTurretInitialUpdateTime("fCombatUseTurretInitialUpdateTime", 2.0f);

// @f4 0x142b916d0
// src: PC_PDB_2019 0x142a13600: fCombatUseTurretTargetAngleThreshold. One definition, two functions: its dynamic initializer 0x142a13600 and its atexit
// destructor 0x142b916d0.
SettingT<GameSettingCollection> fCombatUseTurretTargetAngleThreshold("fCombatUseTurretTargetAngleThreshold", 50.0f);

// @f4 0x142b91710
// src: PC_PDB_2019 0x142a13670: fCombatUseTurretUpdateTime. One definition, two functions: its dynamic initializer 0x142a13670 and its atexit
// destructor 0x142b91710.
SettingT<GameSettingCollection> fCombatUseTurretUpdateTime("fCombatUseTurretUpdateTime", 0.5f);

// @f4 0x142b91750
// src: PC_PDB_2019 0x142a136e0: fCombatViewAngleThresholdMax. One definition, two functions: its dynamic initializer 0x142a136e0 and its atexit
// destructor 0x142b91750.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMax("fCombatViewAngleThresholdMax", 180.0f);

// @f4 0x142b91790
// src: PC_PDB_2019 0x142a13750: fCombatViewAngleThresholdMin. One definition, two functions: its dynamic initializer 0x142a13750 and its atexit
// destructor 0x142b91790.
SettingT<GameSettingCollection> fCombatViewAngleThresholdMin("fCombatViewAngleThresholdMin", 90.0f);

// @f4 0x142b917d0
// src: PC_PDB_2019 0x142a137c0: fCombatViewDistanceThreshold. One definition, two functions: its dynamic initializer 0x142a137c0 and its atexit
// destructor 0x142b917d0.
SettingT<GameSettingCollection> fCombatViewDistanceThreshold("fCombatViewDistanceThreshold", 384.0f);

// @f4 0x142b91810
// src: PC_PDB_2019 0x142a13830: fCombatViewGlanceTimeMax. One definition, two functions: its dynamic initializer 0x142a13830 and its atexit
// destructor 0x142b91810.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMax("fCombatViewGlanceTimeMax", 0.4f);

// @f4 0x142b91850
// src: PC_PDB_2019 0x142a138a0: fCombatViewGlanceTimeMin. One definition, two functions: its dynamic initializer 0x142a138a0 and its atexit
// destructor 0x142b91850.
SettingT<GameSettingCollection> fCombatViewGlanceTimeMin("fCombatViewGlanceTimeMin", 0.25f);

// @f4 0x142b91890
// src: PC_PDB_2019 0x142a13910: fCombatViewPathDistanceMax. One definition, two functions: its dynamic initializer 0x142a13910 and its atexit
// destructor 0x142b91890.
SettingT<GameSettingCollection> fCombatViewPathDistanceMax("fCombatViewPathDistanceMax", 256.0f);

// @f4 0x142b918d0
// src: PC_PDB_2019 0x142a13980: fCombatViewPathDistanceMin. One definition, two functions: its dynamic initializer 0x142a13980 and its atexit
// destructor 0x142b918d0.
SettingT<GameSettingCollection> fCombatViewPathDistanceMin("fCombatViewPathDistanceMin", 128.0f);

// @f4 0x142b91910
// src: PC_PDB_2019 0x142a139f0: fCombatViewPathLookAheadTime. One definition, two functions: its dynamic initializer 0x142a139f0 and its atexit
// destructor 0x142b91910.
SettingT<GameSettingCollection> fCombatViewPathLookAheadTime("fCombatViewPathLookAheadTime", 1.0f);

// @f4 0x142b91950
// src: PC_PDB_2019 0x142a13a60: fCombatViewPathUpdateTime. One definition, two functions: its dynamic initializer 0x142a13a60 and its atexit
// destructor 0x142b91950.
SettingT<GameSettingCollection> fCombatViewPathUpdateTime("fCombatViewPathUpdateTime", 0.1f);

// @f4 0x142b91990
// src: PC_PDB_2019 0x142a13ad0: fCombatViewPathWaitTimeMax. One definition, two functions: its dynamic initializer 0x142a13ad0 and its atexit
// destructor 0x142b91990.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMax("fCombatViewPathWaitTimeMax", 5.0f);

// @f4 0x142b919d0
// src: PC_PDB_2019 0x142a13b40: fCombatViewPathWaitTimeMin. One definition, two functions: its dynamic initializer 0x142a13b40 and its atexit
// destructor 0x142b919d0.
SettingT<GameSettingCollection> fCombatViewPathWaitTimeMin("fCombatViewPathWaitTimeMin", 2.5f);

// @f4 0x142b91a10
// src: PC_PDB_2019 0x142a13bb0: fCombatViewTargetLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a13bb0 and its atexit
// destructor 0x142b91a10.
SettingT<GameSettingCollection> fCombatViewTargetLastSeenTimeLimit("fCombatViewTargetLastSeenTimeLimit", 5.0f);

// @f4 0x142b91a50
// src: PC_PDB_2019 0x142a13c20: fcombatRangedGunFireChargeUpdateTime. One definition, two functions: its dynamic initializer 0x142a13c20 and its atexit
// destructor 0x142b91a50.
SettingT<GameSettingCollection> fcombatRangedGunFireChargeUpdateTime("fcombatRangedGunFireChargeUpdateTime", 0.1f);

// @f4 0x142b91a90
// src: PC_PDB_2019 0x142a13c90: iCombatAimMaxIterations. One definition, two functions: its dynamic initializer 0x142a13c90 and its atexit
// destructor 0x142b91a90.
SettingT<GameSettingCollection> iCombatAimMaxIterations("iCombatAimMaxIterations", 10);

// @f4 0x142b91ad0
// src: PC_PDB_2019 0x142a13cf0: iCombatAlternateTargetAttractionMinGroupCount. One definition, two functions: its dynamic initializer 0x142a13cf0 and its atexit
// destructor 0x142b91ad0.
SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount("iCombatAlternateTargetAttractionMinGroupCount", 4);

// @f4 0x142b91b10
// src: PC_PDB_2019 0x142a13d50: iCombatChargingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13d50 and its atexit
// destructor 0x142b91b10.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetCount("iCombatChargingAngleOffsetCount", 2);

// @f4 0x142b91b50
// src: PC_PDB_2019 0x142a13db0: iCombatChargingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13db0 and its atexit
// destructor 0x142b91b50.
SettingT<GameSettingCollection> iCombatChargingAngleOffsetGoalCount("iCombatChargingAngleOffsetGoalCount", 2);

// @f4 0x142b91b90
// src: PC_PDB_2019 0x142a13e10: iCombatChargingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a13e10 and its atexit
// destructor 0x142b91b90.
SettingT<GameSettingCollection> iCombatChargingDirectionOffsetCount("iCombatChargingDirectionOffsetCount", 2);

// @f4 0x142b91bd0
// src: PC_PDB_2019 0x142a13e70: iCombatCoverBlindFireMinClipCount. One definition, two functions: its dynamic initializer 0x142a13e70 and its atexit
// destructor 0x142b91bd0.
SettingT<GameSettingCollection> iCombatCoverBlindFireMinClipCount("iCombatCoverBlindFireMinClipCount", 5);

// @f4 0x142b91c10
// src: PC_PDB_2019 0x142a13ed0: iCombatCoverFlankMemberCount. One definition, two functions: its dynamic initializer 0x142a13ed0 and its atexit
// destructor 0x142b91c10.
SettingT<GameSettingCollection> iCombatCoverFlankMemberCount("iCombatCoverFlankMemberCount", 2);

// @f4 0x142b91c50
// src: PC_PDB_2019 0x142a13f30: iCombatCoverMantleCollisionQueryCount. One definition, two functions: its dynamic initializer 0x142a13f30 and its atexit
// destructor 0x142b91c50.
SettingT<GameSettingCollection> iCombatCoverMantleCollisionQueryCount("iCombatMantleCollisionQueryCount", 6);

// @f4 0x142b91c90
// src: PC_PDB_2019 0x142a13f90: iCombatFlankingAngleOffsetCount. One definition, two functions: its dynamic initializer 0x142a13f90 and its atexit
// destructor 0x142b91c90.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetCount("iCombatFlankingAngleOffsetCount", 2);

// @f4 0x142b91cd0
// src: PC_PDB_2019 0x142a13ff0: iCombatFlankingAngleOffsetGoalCount. One definition, two functions: its dynamic initializer 0x142a13ff0 and its atexit
// destructor 0x142b91cd0.
SettingT<GameSettingCollection> iCombatFlankingAngleOffsetGoalCount("iCombatFlankingAngleOffsetGoalCount", 2);

// @f4 0x142b91d10
// src: PC_PDB_2019 0x142a14050: iCombatFlankingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a14050 and its atexit
// destructor 0x142b91d10.
SettingT<GameSettingCollection> iCombatFlankingDirectionOffsetCount("iCombatFlankingDirectionOffsetCount", 2);

// @f4 0x142b91d50
// src: PC_PDB_2019 0x142a140b0: iCombatFollowTargetGoalLocationCount. One definition, two functions: its dynamic initializer 0x142a140b0 and its atexit
// destructor 0x142b91d50.
SettingT<GameSettingCollection> iCombatFollowTargetGoalLocationCount("iCombatFollowTargetGoalLocationCount", 24);

// @f4 0x142b91d90
// src: PC_PDB_2019 0x142a14110: iCombatGroupMemberKilledGlanceCount. One definition, two functions: its dynamic initializer 0x142a14110 and its atexit
// destructor 0x142b91d90.
SettingT<GameSettingCollection> iCombatGroupMemberKilledGlanceCount("iCombatGroupMemberKilledGlanceCount", 2);

// @f4 0x142b91dd0
// src: PC_PDB_2019 0x142a14170: iCombatHoverLocationCheckCount. One definition, two functions: its dynamic initializer 0x142a14170 and its atexit
// destructor 0x142b91dd0.
SettingT<GameSettingCollection> iCombatHoverLocationCheckCount("iCombatHoverLocationCheckCount", 8);

// @f4 0x142b91e10
// src: PC_PDB_2019 0x142a141d0: iCombatMaintainOptimalRangeLocationCount. One definition, two functions: its dynamic initializer 0x142a141d0 and its atexit
// destructor 0x142b91e10.
SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount("iCombatMaintainOptimalRangeLocationCount", 5);

// @f4 0x142b91e50
// src: PC_PDB_2019 0x142a14230: iCombatOptimalRangeTargetVisibilityGroupCount. One definition, two functions: its dynamic initializer 0x142a14230 and its atexit
// destructor 0x142b91e50.
SettingT<GameSettingCollection> iCombatOptimalRangeTargetVisibilityGroupCount("iCombatOptimalRangeTargetVisibilityGroupCount", 2);

// @f4 0x142b91e90
// src: PC_PDB_2019 0x142a14290: iCombatPathingSplineSubSegmentCount. One definition, two functions: its dynamic initializer 0x142a14290 and its atexit
// destructor 0x142b91e90.
SettingT<GameSettingCollection> iCombatPathingSplineSubSegmentCount("iCombatPathingSplineSubSegmentCount", 10);

// @f4 0x142b91ed0
// src: PC_PDB_2019 0x142a142f0: iCombatPathingStraightPathIntervalMaxCount. One definition, two functions: its dynamic initializer 0x142a142f0 and its atexit
// destructor 0x142b91ed0.
SettingT<GameSettingCollection> iCombatPathingStraightPathIntervalMaxCount("iCombatPathingStraightPathIntervalMaxCount", 4);

// @f4 0x142b91f10
// src: PC_PDB_2019 0x142a14350: iCombatRangedGrenadeThrowAtGroupTargetCountMax. One definition, two functions: its dynamic initializer 0x142a14350 and its atexit
// destructor 0x142b91f10.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMax("iCombatRangedGrenadeThrowAtGroupTargetCountMax", 3);

// @f4 0x142b91f50
// src: PC_PDB_2019 0x142a143b0: iCombatRangedGrenadeThrowAtGroupTargetCountMin. One definition, two functions: its dynamic initializer 0x142a143b0 and its atexit
// destructor 0x142b91f50.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMin("iCombatRangedGrenadeThrowAtGroupTargetCountMin", 2);

// @f4 0x142b91f90
// src: PC_PDB_2019 0x142a14410: iCombatRetargetAttackMinimumTargetCount. One definition, two functions: its dynamic initializer 0x142a14410 and its atexit
// destructor 0x142b91f90.
SettingT<GameSettingCollection> iCombatRetargetAttackMinimumTargetCount("iCombatRetargetAttackMinimumTargetCount", 2);

// @f4 0x142b91fd0
// src: PC_PDB_2019 0x142a14470: iCombatSearchDoorFailureMax. One definition, two functions: its dynamic initializer 0x142a14470 and its atexit
// destructor 0x142b91fd0.
SettingT<GameSettingCollection> iCombatSearchDoorFailureMax("iCombatSearchDoorFailureMax", 3);

// @f4 0x142b92010
// src: PC_PDB_2019 0x142a144d0: iCombatStealthPointDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a144d0 and its atexit
// destructor 0x142b92010.
SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold("iCombatStealthPointDetectionSoundThreshold", 30);

// @f4 0x142b92050
// src: PC_PDB_2019 0x142a14530: iCombatStealthPointDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a14530 and its atexit
// destructor 0x142b92050.
SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold("iCombatStealthPointDetectionVisualThreshold", 25);

// @f4 0x142b92090
// src: PC_PDB_2019 0x142a14590: iCombatStealthPointSneakDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a14590 and its atexit
// destructor 0x142b92090.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold("iCombatStealthPointSneakDetectionSoundThreshold", 40);

// @f4 0x142b920d0
// src: PC_PDB_2019 0x142a145f0: iCombatStealthPointSneakDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a145f0 and its atexit
// destructor 0x142b920d0.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold("iCombatStealthPointSneakDetectionVisualThreshold", 70);

// @f4 0x142b92110
// src: PC_PDB_2019 0x142a14650: iCombatTargetLocationCount. One definition, two functions: its dynamic initializer 0x142a14650 and its atexit
// destructor 0x142b92110.
SettingT<GameSettingCollection> iCombatTargetLocationCount("iCombatTargetLocationCount", 24);

// @f4 0x142b92150
// src: PC_PDB_2019 0x142a146b0: iCombatTargetSelectorFocusTargetMinLevel. One definition, two functions: its dynamic initializer 0x142a146b0 and its atexit
// destructor 0x142b92150.
SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel("iCombatTargetSelectorFocusTargetMinLevel", 25);

// @f4 0x142b92190
// src: PC_PDB_2019 0x142a14710: iCombatTargetSelectorTargetSharedPenaltyThreshold. One definition, two functions: its dynamic initializer 0x142a14710 and its atexit
// destructor 0x142b92190.
SettingT<GameSettingCollection> iCombatTargetSelectorTargetSharedPenaltyThreshold("iCombatTargetSelectorTargetSharedPenaltyThreshold", 2);

// @f4 0x142b921d0
// src: PC_PDB_2019 0x142a14770: iCombatUnloadedActorLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a14770 and its atexit
// destructor 0x142b921d0.
SettingT<GameSettingCollection> iCombatUnloadedActorLastSeenTimeLimit("iCombatUnloadedActorLastSeenTimeLimit", 6);

// @f4 0x142b92210
// src: PC_PDB_2019 0x142a147d0: uiCombatChargingRepathThresholdFail. One definition, two functions: its dynamic initializer 0x142a147d0 and its atexit
// destructor 0x142b92210.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdFail("uiCombatChargingRepathThresholdFail", 6u);

// @f4 0x142b92250
// src: PC_PDB_2019 0x142a14830: uiCombatChargingRepathThresholdGoDirect. One definition, two functions: its dynamic initializer 0x142a14830 and its atexit
// destructor 0x142b92250.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect("uiCombatChargingRepathThresholdGoDirect", 3u);
