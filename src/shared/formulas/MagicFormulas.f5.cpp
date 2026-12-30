// Functions of shared/formulas/MagicFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a37d30  shared/formulas/MagicFormulas.cpp:208
// src: PC_PDB_2019 0x142a37d30: fActiveEffectConditionUpdateInterval. One definition, two functions: its dynamic initializer 0x142a37d30 and its atexit
// destructor 0x142ba67a0.
SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval("fActiveEffectConditionUpdateInterval", 1.0f);

// @f4 0x142a37da0  shared/formulas/MagicFormulas.cpp:215
// src: PC_PDB_2019 0x142a37da0: fAddictionUsageMonitorThreshold. One definition, two functions: its dynamic initializer 0x142a37da0 and its atexit
// destructor 0x142ba67e0.
SettingT<GameSettingCollection> fAddictionUsageMonitorThreshold("fAddictionUsageMonitorThreshold", 25.0f);

// @f4 0x142a37e10  shared/formulas/MagicFormulas.cpp:107
// src: PC_PDB_2019 0x142a37e10: fAlchemyGoldMult. One definition, two functions: its dynamic initializer 0x142a37e10 and its atexit
// destructor 0x142ba6820.
SettingT<GameSettingCollection> fAlchemyGoldMult("fAlchemyGoldMult", 1.0f);

// @f4 0x142a37ea0  shared/formulas/MagicFormulas.cpp:210
// src: PC_PDB_2019 0x142a37ea0: fConcussionTimer. One definition, two functions: its dynamic initializer 0x142a37ea0 and its atexit
// destructor 0x142ba6860.
SettingT<GameSettingCollection> fConcussionTimer("fConcussionTimer", 15.0f);

// @f4 0x142a37f10  shared/formulas/MagicFormulas.cpp:106
// src: PC_PDB_2019 0x142a37f10: fEnchantmentGoldMult. One definition, two functions: its dynamic initializer 0x142a37f10 and its atexit
// destructor 0x142ba68a0.
SettingT<GameSettingCollection> fEnchantmentGoldMult("fEnchantmentGoldMult", 1.0f);

// @f4 0x142a37f80  shared/formulas/MagicFormulas.cpp:229
// src: PC_PDB_2019 0x142a37f80: fHazardMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a37f80 and its atexit
// destructor 0x142ba68e0.
SettingT<GameSettingCollection> fHazardMaxWaitTime("fHazardMaxWaitTime", 3.0f);

// @f4 0x142a37ff0  shared/formulas/MagicFormulas.cpp:230
// src: PC_PDB_2019 0x142a37ff0: fHazardSpacingMult. One definition, two functions: its dynamic initializer 0x142a37ff0 and its atexit
// destructor 0x142ba6920.
SettingT<GameSettingCollection> fHazardSpacingMult("fHazardSpacingMult", 0.8f);

// @f4 0x142a38060  shared/formulas/MagicFormulas.cpp:108
// src: PC_PDB_2019 0x142a38060: fItemPointsMult. One definition, two functions: its dynamic initializer 0x142a38060 and its atexit
// destructor 0x142ba6960.
SettingT<GameSettingCollection> fItemPointsMult("fItemPointsMult", 1.0f);

// @f4 0x142a380d0  shared/formulas/MagicFormulas.cpp:61
// src: PC_PDB_2019 0x142a380d0: fMagicAbsorbDistanceReachMult. One definition, two functions: its dynamic initializer 0x142a380d0 and its atexit
// destructor 0x142ba69a0.
SettingT<GameSettingCollection> fMagicAbsorbDistanceReachMult("fMagicAbsorbDistanceReachMult", 3.0f);

// @f4 0x142a38140  shared/formulas/MagicFormulas.cpp:194
// src: PC_PDB_2019 0x142a38140: fMagicAbsorbVisualTimer. One definition, two functions: its dynamic initializer 0x142a38140 and its atexit
// destructor 0x142ba69e0.
SettingT<GameSettingCollection> fMagicAbsorbVisualTimer("fMagicAbsorbVisualTimer", 4.0f);

// @f4 0x142a381b0  shared/formulas/MagicFormulas.cpp:479
// src: PC_PDB_2019 0x142a381b0: fMagicAccumulatingModifierEffectHoldDuration. One definition, two functions: its dynamic initializer 0x142a381b0 and its atexit
// destructor 0x142ba6a20.
SettingT<GameSettingCollection> fMagicAccumulatingModifierEffectHoldDuration("fMagicAccumulatingModifierEffectHoldDuration", 0.5f);

// @f4 0x142a38220  shared/formulas/MagicFormulas.cpp:39
// src: PC_PDB_2019 0x142a38220: fMagicAreaBaseCostMult. One definition, two functions: its dynamic initializer 0x142a38220 and its atexit
// destructor 0x142ba6a60.
SettingT<GameSettingCollection> fMagicAreaBaseCostMult("fMagicAreaBaseCostMult", 0.15f);

// @f4 0x142a38290  shared/formulas/MagicFormulas.cpp:79
// src: PC_PDB_2019 0x142a38290: fMagicAreaScale. One definition, two functions: its dynamic initializer 0x142a38290 and its atexit
// destructor 0x142ba6aa0.
SettingT<GameSettingCollection> fMagicAreaScale("fMagicAreaScale", 1.75f);

// @f4 0x142a38300  shared/formulas/MagicFormulas.cpp:80
// src: PC_PDB_2019 0x142a38300: fMagicAreaScaleMax. One definition, two functions: its dynamic initializer 0x142a38300 and its atexit
// destructor 0x142ba6ae0.
SettingT<GameSettingCollection> fMagicAreaScaleMax("fMagicAreaScaleMax", 100.0f);

// @f4 0x142a38370  shared/formulas/MagicFormulas.cpp:81
// src: PC_PDB_2019 0x142a38370: fMagicAreaScaleMin. One definition, two functions: its dynamic initializer 0x142a38370 and its atexit
// destructor 0x142ba6b20.
SettingT<GameSettingCollection> fMagicAreaScaleMin("fMagicAreaScaleMin", 2.5f);

// @f4 0x142a383e0  shared/formulas/MagicFormulas.cpp:223
// src: PC_PDB_2019 0x142a383e0: fMagicBarrierDepth. One definition, two functions: its dynamic initializer 0x142a383e0 and its atexit
// destructor 0x142ba6b60.
SettingT<GameSettingCollection> fMagicBarrierDepth("fMagicBarrierDepth", 30.0f);

// @f4 0x142a38450  shared/formulas/MagicFormulas.cpp:222
// src: PC_PDB_2019 0x142a38450: fMagicBarrierHeight. One definition, two functions: its dynamic initializer 0x142a38450 and its atexit
// destructor 0x142ba6ba0.
SettingT<GameSettingCollection> fMagicBarrierHeight("fMagicBarrierHeight", 500.0f);

// @f4 0x142a384c0  shared/formulas/MagicFormulas.cpp:221
// src: PC_PDB_2019 0x142a384c0: fMagicBarrierSpacing. One definition, two functions: its dynamic initializer 0x142a384c0 and its atexit
// destructor 0x142ba6be0.
SettingT<GameSettingCollection> fMagicBarrierSpacing("fMagicBarrierSpacing", 25.0f);

// @f4 0x142a38530  shared/formulas/MagicFormulas.cpp:64
// src: PC_PDB_2019 0x142a38530: fMagicBoltDuration. One definition, two functions: its dynamic initializer 0x142a38530 and its atexit
// destructor 0x142ba6c20.
SettingT<GameSettingCollection> fMagicBoltDuration("fMagicBoltDuration", 1.5f);

// @f4 0x142a385a0  shared/formulas/MagicFormulas.cpp:63
// src: PC_PDB_2019 0x142a385a0: fMagicBoltSegmentLength. One definition, two functions: its dynamic initializer 0x142a385a0 and its atexit
// destructor 0x142ba6c60.
SettingT<GameSettingCollection> fMagicBoltSegmentLength("fMagicBoltSegmentLength", 300.0f);

// @f4 0x142a38610  shared/formulas/MagicFormulas.cpp:149
// src: PC_PDB_2019 0x142a38610: fMagicCEEnchantMagOffset. One definition, two functions: its dynamic initializer 0x142a38610 and its atexit
// destructor 0x142ba6ca0.
SettingT<GameSettingCollection> fMagicCEEnchantMagOffset("fMagicCEEnchantMagOffset", 5.0f);

// @f4 0x142a38680  shared/formulas/MagicFormulas.cpp:45
// src: PC_PDB_2019 0x142a38680: fMagicCasterPCSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38680 and its atexit
// destructor 0x142ba6ce0.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostBase("fMagicCasterPCSkillCostBase", 0.005f);

// @f4 0x142a386f0  shared/formulas/MagicFormulas.cpp:46
// src: PC_PDB_2019 0x142a386f0: fMagicCasterPCSkillCostMult. One definition, two functions: its dynamic initializer 0x142a386f0 and its atexit
// destructor 0x142ba6d20.
SettingT<GameSettingCollection> fMagicCasterPCSkillCostMult("fMagicCasterPCSkillCostMult", 1.0f);

// @f4 0x142a38760  shared/formulas/MagicFormulas.cpp:43
// src: PC_PDB_2019 0x142a38760: fMagicCasterSkillCostBase. One definition, two functions: its dynamic initializer 0x142a38760 and its atexit
// destructor 0x142ba6d60.
SettingT<GameSettingCollection> fMagicCasterSkillCostBase("fMagicCasterSkillCostBase", 0.005f);

// @f4 0x142a387d0  shared/formulas/MagicFormulas.cpp:44
// src: PC_PDB_2019 0x142a387d0: fMagicCasterSkillCostMult. One definition, two functions: its dynamic initializer 0x142a387d0 and its atexit
// destructor 0x142ba6da0.
SettingT<GameSettingCollection> fMagicCasterSkillCostMult("fMagicCasterSkillCostMult", 1.0f);

// @f4 0x142a38840  shared/formulas/MagicFormulas.cpp:76
// src: PC_PDB_2019 0x142a38840: fMagicChainExplosionEffectivenessDelta. One definition, two functions: its dynamic initializer 0x142a38840 and its atexit
// destructor 0x142ba6de0.
SettingT<GameSettingCollection> fMagicChainExplosionEffectivenessDelta("fMagicChainExplosionEffectivenessDelta", 0.35f);

// @f4 0x142a388b0  shared/formulas/MagicFormulas.cpp:91
// src: PC_PDB_2019 0x142a388b0: fMagicCloudAreaMin. One definition, two functions: its dynamic initializer 0x142a388b0 and its atexit
// destructor 0x142ba6e20.
SettingT<GameSettingCollection> fMagicCloudAreaMin("fMagicCloudAreaMin", 1.0f);

// @f4 0x142a38920  shared/formulas/MagicFormulas.cpp:90
// src: PC_PDB_2019 0x142a38920: fMagicCloudDurationMin. One definition, two functions: its dynamic initializer 0x142a38920 and its atexit
// destructor 0x142ba6e60.
SettingT<GameSettingCollection> fMagicCloudDurationMin("fMagicCloudDurationMin", 5.0f);

// @f4 0x142a38990  shared/formulas/MagicFormulas.cpp:89
// src: PC_PDB_2019 0x142a38990: fMagicCloudFindTargetTime. One definition, two functions: its dynamic initializer 0x142a38990 and its atexit
// destructor 0x142ba6ea0.
SettingT<GameSettingCollection> fMagicCloudFindTargetTime("fMagicCloudFindTargetTime", 0.25f);

// @f4 0x142a38a00  shared/formulas/MagicFormulas.cpp:85
// src: PC_PDB_2019 0x142a38a00: fMagicCloudLifeScale. One definition, two functions: its dynamic initializer 0x142a38a00 and its atexit
// destructor 0x142ba6ee0.
SettingT<GameSettingCollection> fMagicCloudLifeScale("fMagicCloudLifeScale", 0.5f);

// @f4 0x142a38a70  shared/formulas/MagicFormulas.cpp:87
// src: PC_PDB_2019 0x142a38a70: fMagicCloudSizeScale. One definition, two functions: its dynamic initializer 0x142a38a70 and its atexit
// destructor 0x142ba6f20.
SettingT<GameSettingCollection> fMagicCloudSizeScale("fMagicCloudSizeScale", 2.0f);

// @f4 0x142a38ae0  shared/formulas/MagicFormulas.cpp:88
// src: PC_PDB_2019 0x142a38ae0: fMagicCloudSlowdownRate. One definition, two functions: its dynamic initializer 0x142a38ae0 and its atexit
// destructor 0x142ba6f60.
SettingT<GameSettingCollection> fMagicCloudSlowdownRate("fMagicCloudSlowdownRate", 0.2f);

// @f4 0x142a38b50  shared/formulas/MagicFormulas.cpp:83
// src: PC_PDB_2019 0x142a38b50: fMagicCloudSpeedBase. One definition, two functions: its dynamic initializer 0x142a38b50 and its atexit
// destructor 0x142ba6fa0.
SettingT<GameSettingCollection> fMagicCloudSpeedBase("fMagicCloudSpeedBase", 750.0f);

// @f4 0x142a38ca0  shared/formulas/MagicFormulas.cpp:196
// src: PC_PDB_2019 0x142a38ca0: fMagicCostScale. One definition, two functions: its dynamic initializer 0x142a38ca0 and its atexit
// destructor 0x142ba7060.
SettingT<GameSettingCollection> fMagicCostScale("fMagicCostScale", 1.1f);

// @f4 0x142a38d80  shared/formulas/MagicFormulas.cpp:59
// src: PC_PDB_2019 0x142a38d80: fMagicDefaultTouchDistance. One definition, two functions: its dynamic initializer 0x142a38d80 and its atexit
// destructor 0x142ba70e0.
SettingT<GameSettingCollection> fMagicDefaultTouchDistance("fMagicDefaultTouchDistance", 256.0f);

// @f4 0x142a38ed0  shared/formulas/MagicFormulas.cpp:147
// src: PC_PDB_2019 0x142a38ed0: fMagicDispelMagnitudeMult. One definition, two functions: its dynamic initializer 0x142a38ed0 and its atexit
// destructor 0x142ba71a0.
SettingT<GameSettingCollection> fMagicDispelMagnitudeMult("fMagicDispelMagnitudeMult", 5.0f);

// @f4 0x142a38fb0  shared/formulas/MagicFormulas.cpp:526
// src: PC_PDB_2019 0x142a38fb0: fMagicDualCastingCostMult. One definition, two functions: its dynamic initializer 0x142a38fb0 and its atexit
// destructor 0x142ba7220.
SettingT<GameSettingCollection> fMagicDualCastingCostMult("fMagicDualCastingCostMult", 1.5f);

// @f4 0x142a39020  shared/formulas/MagicFormulas.cpp:514
// src: PC_PDB_2019 0x142a39020: fMagicDualCastingEffectivenessBase. One definition, two functions: its dynamic initializer 0x142a39020 and its atexit
// destructor 0x142ba7260.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessBase("fMagicDualCastingEffectivenessBase", 2.0f);

// @f4 0x142a39090  shared/formulas/MagicFormulas.cpp:515
// src: PC_PDB_2019 0x142a39090: fMagicDualCastingEffectivenessMult. One definition, two functions: its dynamic initializer 0x142a39090 and its atexit
// destructor 0x142ba72a0.
SettingT<GameSettingCollection> fMagicDualCastingEffectivenessMult("fMagicDualCastingEffectivenessMult", 0.0f);

// @f4 0x142a39170  shared/formulas/MagicFormulas.cpp:504
// src: PC_PDB_2019 0x142a39170: fMagicDualCastingTimeMult. One definition, two functions: its dynamic initializer 0x142a39170 and its atexit
// destructor 0x142ba7320.
SettingT<GameSettingCollection> fMagicDualCastingTimeMult("fMagicDualCastingTimeMult", 1.5f);

// @f4 0x142a391e0  shared/formulas/MagicFormulas.cpp:40
// src: PC_PDB_2019 0x142a391e0: fMagicDurMagBaseCostMult. One definition, two functions: its dynamic initializer 0x142a391e0 and its atexit
// destructor 0x142ba7360.
SettingT<GameSettingCollection> fMagicDurMagBaseCostMult("fMagicDurMagBaseCostMult", 0.1f);

// @f4 0x142a39250  shared/formulas/MagicFormulas.cpp:48
// src: PC_PDB_2019 0x142a39250: fMagicEnchantmentChargeBase. One definition, two functions: its dynamic initializer 0x142a39250 and its atexit
// destructor 0x142ba73a0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeBase("fMagicEnchantmentChargeBase", 0.0f);

// @f4 0x142a392c0  shared/formulas/MagicFormulas.cpp:49
// src: PC_PDB_2019 0x142a392c0: fMagicEnchantmentChargeMult. One definition, two functions: its dynamic initializer 0x142a392c0 and its atexit
// destructor 0x142ba73e0.
SettingT<GameSettingCollection> fMagicEnchantmentChargeMult("fMagicEnchantmentChargeMult", 1.0f);

// @f4 0x142a39330  shared/formulas/MagicFormulas.cpp:51
// src: PC_PDB_2019 0x142a39330: fMagicEnchantmentDrainBase. One definition, two functions: its dynamic initializer 0x142a39330 and its atexit
// destructor 0x142ba7420.
SettingT<GameSettingCollection> fMagicEnchantmentDrainBase("fMagicEnchantmentDrainBase", 0.0f);

// @f4 0x142a393a0  shared/formulas/MagicFormulas.cpp:52
// src: PC_PDB_2019 0x142a393a0: fMagicEnchantmentDrainMult. One definition, two functions: its dynamic initializer 0x142a393a0 and its atexit
// destructor 0x142ba7460.
SettingT<GameSettingCollection> fMagicEnchantmentDrainMult("fMagicEnchantmentDrainMult", 0.25f);

// @f4 0x142a39410  shared/formulas/MagicFormulas.cpp:72
// src: PC_PDB_2019 0x142a39410: fMagicExplosionAgilityMult. One definition, two functions: its dynamic initializer 0x142a39410 and its atexit
// destructor 0x142ba74a0.
SettingT<GameSettingCollection> fMagicExplosionAgilityMult("fMagicExplosionAgilityMult", 0.0f);

// @f4 0x142a39480  shared/formulas/MagicFormulas.cpp:78
// src: PC_PDB_2019 0x142a39480: fMagicExplosionClutterMult. One definition, two functions: its dynamic initializer 0x142a39480 and its atexit
// destructor 0x142ba74e0.
SettingT<GameSettingCollection> fMagicExplosionClutterMult("fMagicExplosionClutterMult", 6.5f);

// @f4 0x142a394f0  shared/formulas/MagicFormulas.cpp:73
// src: PC_PDB_2019 0x142a394f0: fMagicExplosionIncorporealMult. One definition, two functions: its dynamic initializer 0x142a394f0 and its atexit
// destructor 0x142ba7520.
SettingT<GameSettingCollection> fMagicExplosionIncorporealMult("fMagicExplosionIncorporealMult", 600.0f);

// @f4 0x142a39560  shared/formulas/MagicFormulas.cpp:74
// src: PC_PDB_2019 0x142a39560: fMagicExplosionIncorporealTime. One definition, two functions: its dynamic initializer 0x142a39560 and its atexit
// destructor 0x142ba7560.
SettingT<GameSettingCollection> fMagicExplosionIncorporealTime("fMagicExplosionIncorporealTime", 1.25f);

// @f4 0x142a395d0  shared/formulas/MagicFormulas.cpp:70
// src: PC_PDB_2019 0x142a395d0: fMagicExplosionPowerBase. One definition, two functions: its dynamic initializer 0x142a395d0 and its atexit
// destructor 0x142ba75a0.
SettingT<GameSettingCollection> fMagicExplosionPowerBase("fMagicExplosionPowerBase", 100.0f);

// @f4 0x142a39640  shared/formulas/MagicFormulas.cpp:69
// src: PC_PDB_2019 0x142a39640: fMagicExplosionPowerMax. One definition, two functions: its dynamic initializer 0x142a39640 and its atexit
// destructor 0x142ba75e0.
SettingT<GameSettingCollection> fMagicExplosionPowerMax("fMagicExplosionPowerMax", 100.0f);

// @f4 0x142a39790  shared/formulas/MagicFormulas.cpp:244
// src: PC_PDB_2019 0x142a39790: fMagicGuideSpacing. One definition, two functions: its dynamic initializer 0x142a39790 and its atexit
// destructor 0x142ba76a0.
SettingT<GameSettingCollection> fMagicGuideSpacing("fMagicGuideSpacing", 500.0f);

// @f4 0x142a39870  shared/formulas/MagicFormulas.cpp:113
// src: PC_PDB_2019 0x142a39870: fMagicLightForwardOffset. One definition, two functions: its dynamic initializer 0x142a39870 and its atexit
// destructor 0x142ba7720.
SettingT<GameSettingCollection> fMagicLightForwardOffset("fMagicLightForwardOffset", 22.0f);

// @f4 0x142a39a30  shared/formulas/MagicFormulas.cpp:145
// src: PC_PDB_2019 0x142a39a30: fMagicNightEyeAmbient. One definition, two functions: its dynamic initializer 0x142a39a30 and its atexit
// destructor 0x142ba7820.
SettingT<GameSettingCollection> fMagicNightEyeAmbient("fMagicNightEyeAmbient", 0.75f);

// @f4 0x142a39aa0  shared/formulas/MagicFormulas.cpp:198
// src: PC_PDB_2019 0x142a39aa0: fMagicPCSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39aa0 and its atexit
// destructor 0x142ba7860.
SettingT<GameSettingCollection> fMagicPCSkillCostScale("fMagicPCSkillCostScale", 0.5f);

// @f4 0x142a39b10  shared/formulas/MagicFormulas.cpp:110
// src: PC_PDB_2019 0x142a39b10: fMagicPlayerMinimumInvisibility. One definition, two functions: its dynamic initializer 0x142a39b10 and its atexit
// destructor 0x142ba78a0.
SettingT<GameSettingCollection> fMagicPlayerMinimumInvisibility("fMagicPlayerMinimumInvisibility", 0.1f);

// @f4 0x142a39b80  shared/formulas/MagicFormulas.cpp:225
// src: PC_PDB_2019 0x142a39b80: fMagicPostDrawCastDelay. One definition, two functions: its dynamic initializer 0x142a39b80 and its atexit
// destructor 0x142ba78e0.
SettingT<GameSettingCollection> fMagicPostDrawCastDelay("fMagicPostDrawCastDelay", 1.5f);

// @f4 0x142a39c60  shared/formulas/MagicFormulas.cpp:41
// src: PC_PDB_2019 0x142a39c60: fMagicRangeTargetCostMult. One definition, two functions: its dynamic initializer 0x142a39c60 and its atexit
// destructor 0x142ba7960.
SettingT<GameSettingCollection> fMagicRangeTargetCostMult("fMagicRangeTargetCostMult", 1.5f);

// @f4 0x142a39cd0  shared/formulas/MagicFormulas.cpp:54
// src: PC_PDB_2019 0x142a39cd0: fMagicResistActorSkillBase. One definition, two functions: its dynamic initializer 0x142a39cd0 and its atexit
// destructor 0x142ba79a0.
SettingT<GameSettingCollection> fMagicResistActorSkillBase("fMagicResistActorSkillBase", 0.0f);

// @f4 0x142a39d40  shared/formulas/MagicFormulas.cpp:55
// src: PC_PDB_2019 0x142a39d40: fMagicResistActorSkillMult. One definition, two functions: its dynamic initializer 0x142a39d40 and its atexit
// destructor 0x142ba79e0.
SettingT<GameSettingCollection> fMagicResistActorSkillMult("fMagicResistActorSkillMult", -0.0025f);

// @f4 0x142a39db0  shared/formulas/MagicFormulas.cpp:56
// src: PC_PDB_2019 0x142a39db0: fMagicResistTargetWillpowerBase. One definition, two functions: its dynamic initializer 0x142a39db0 and its atexit
// destructor 0x142ba7a20.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerBase("fMagicResistTargetWillpowerBase", 0.0f);

// @f4 0x142a39e20  shared/formulas/MagicFormulas.cpp:57
// src: PC_PDB_2019 0x142a39e20: fMagicResistTargetWillpowerMult. One definition, two functions: its dynamic initializer 0x142a39e20 and its atexit
// destructor 0x142ba7a60.
SettingT<GameSettingCollection> fMagicResistTargetWillpowerMult("fMagicResistTargetWillpowerMult", 0.005f);

// @f4 0x142a39e90  shared/formulas/MagicFormulas.cpp:197
// src: PC_PDB_2019 0x142a39e90: fMagicSkillCostScale. One definition, two functions: its dynamic initializer 0x142a39e90 and its atexit
// destructor 0x142ba7aa0.
SettingT<GameSettingCollection> fMagicSkillCostScale("fMagicSkillCostScale", 0.5f);

// @f4 0x142a39f00  shared/formulas/MagicFormulas.cpp:203
// src: PC_PDB_2019 0x142a39f00: fMagicSummonMaxAppearTime. One definition, two functions: its dynamic initializer 0x142a39f00 and its atexit
// destructor 0x142ba7ae0.
SettingT<GameSettingCollection> fMagicSummonMaxAppearTime("fMagicSummonMaxAppearTime", 4.0f);

// @f4 0x142a39f70  shared/formulas/MagicFormulas.cpp:133
// src: PC_PDB_2019 0x142a39f70: fMagicTelekinesiDistanceMult. One definition, two functions: its dynamic initializer 0x142a39f70 and its atexit
// destructor 0x142ba7b20.
SettingT<GameSettingCollection> fMagicTelekinesiDistanceMult("fMagicTelekinesiDistanceMult", 1.0f);

// @f4 0x142a39fe0  shared/formulas/MagicFormulas.cpp:137
// src: PC_PDB_2019 0x142a39fe0: fMagicTelekinesisBaseDistance. One definition, two functions: its dynamic initializer 0x142a39fe0 and its atexit
// destructor 0x142ba7b60.
SettingT<GameSettingCollection> fMagicTelekinesisBaseDistance("fMagicTelekinesisBaseDistance", 15.0f);

// @f4 0x142a3a050  shared/formulas/MagicFormulas.cpp:131
// src: PC_PDB_2019 0x142a3a050: fMagicTelekinesisComplexMaxForce. One definition, two functions: its dynamic initializer 0x142a3a050 and its atexit
// destructor 0x142ba7ba0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);

// @f4 0x142a3a0c0  shared/formulas/MagicFormulas.cpp:130
// src: PC_PDB_2019 0x142a3a0c0: fMagicTelekinesisComplexObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a0c0 and its atexit
// destructor 0x142ba7be0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);

// @f4 0x142a3a130  shared/formulas/MagicFormulas.cpp:128
// src: PC_PDB_2019 0x142a3a130: fMagicTelekinesisComplexSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a130 and its atexit
// destructor 0x142ba7c20.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);

// @f4 0x142a3a280  shared/formulas/MagicFormulas.cpp:138
// src: PC_PDB_2019 0x142a3a280: fMagicTelekinesisDamageMult. One definition, two functions: its dynamic initializer 0x142a3a280 and its atexit
// destructor 0x142ba7ce0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);

// @f4 0x142a3a4b0  shared/formulas/MagicFormulas.cpp:127
// src: PC_PDB_2019 0x142a3a4b0: fMagicTelekinesisMaxForce. One definition, two functions: its dynamic initializer 0x142a3a4b0 and its atexit
// destructor 0x142ba7e20.
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);

// @f4 0x142a3a520  shared/formulas/MagicFormulas.cpp:120
// src: PC_PDB_2019 0x142a3a520: fMagicTelekinesisMoveAccelerate. One definition, two functions: its dynamic initializer 0x142a3a520 and its atexit
// destructor 0x142ba7e60.
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);

// @f4 0x142a3a590  shared/formulas/MagicFormulas.cpp:119
// src: PC_PDB_2019 0x142a3a590: fMagicTelekinesisMoveBase. One definition, two functions: its dynamic initializer 0x142a3a590 and its atexit
// destructor 0x142ba7ea0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);

// @f4 0x142a3a600  shared/formulas/MagicFormulas.cpp:121
// src: PC_PDB_2019 0x142a3a600: fMagicTelekinesisMoveMax. One definition, two functions: its dynamic initializer 0x142a3a600 and its atexit
// destructor 0x142ba7ee0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);

// @f4 0x142a3a670  shared/formulas/MagicFormulas.cpp:126
// src: PC_PDB_2019 0x142a3a670: fMagicTelekinesisObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a670 and its atexit
// destructor 0x142ba7f20.
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);

// @f4 0x142a3a6e0  shared/formulas/MagicFormulas.cpp:124
// src: PC_PDB_2019 0x142a3a6e0: fMagicTelekinesisSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a6e0 and its atexit
// destructor 0x142ba7f60.
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);

// @f4 0x142a3a750  shared/formulas/MagicFormulas.cpp:125
// src: PC_PDB_2019 0x142a3a750: fMagicTelekinesisSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a750 and its atexit
// destructor 0x142ba7fa0.
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);

// @f4 0x142a3a7c0  shared/formulas/MagicFormulas.cpp:123
// src: PC_PDB_2019 0x142a3a7c0: fMagicTelekinesisThrow. One definition, two functions: its dynamic initializer 0x142a3a7c0 and its atexit
// destructor 0x142ba7fe0.
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);

// @f4 0x142a3a830  shared/formulas/MagicFormulas.cpp:135
// src: PC_PDB_2019 0x142a3a830: fMagicTelekinesisThrowAccelerate. One definition, two functions: its dynamic initializer 0x142a3a830 and its atexit
// destructor 0x142ba8020.
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);

// @f4 0x142a3a8a0  shared/formulas/MagicFormulas.cpp:134
// src: PC_PDB_2019 0x142a3a8a0: fMagicTelekinesisThrowMax. One definition, two functions: its dynamic initializer 0x142a3a8a0 and its atexit
// destructor 0x142ba8060.
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);

// @f4 0x142a3a910  shared/formulas/MagicFormulas.cpp:154
// src: PC_PDB_2019 0x142a3a910: fMagicTrackingLimit. One definition, two functions: its dynamic initializer 0x142a3a910 and its atexit
// destructor 0x142ba80a0.
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);

// @f4 0x142a3a980  shared/formulas/MagicFormulas.cpp:155
// src: PC_PDB_2019 0x142a3a980: fMagicTrackingLimitComplex. One definition, two functions: its dynamic initializer 0x142a3a980 and its atexit
// destructor 0x142ba80e0.
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);

// @f4 0x142a3a9f0  shared/formulas/MagicFormulas.cpp:156
// src: PC_PDB_2019 0x142a3a9f0: fMagicTrackingMultBall. One definition, two functions: its dynamic initializer 0x142a3a9f0 and its atexit
// destructor 0x142ba8120.
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);

// @f4 0x142a3aa60  shared/formulas/MagicFormulas.cpp:157
// src: PC_PDB_2019 0x142a3aa60: fMagicTrackingMultBolt. One definition, two functions: its dynamic initializer 0x142a3aa60 and its atexit
// destructor 0x142ba8160.
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);

// @f4 0x142a3abb0  shared/formulas/MagicFormulas.cpp:213
// src: PC_PDB_2019 0x142a3abb0: fMagicVACNoPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3abb0 and its atexit
// destructor 0x142ba8220.
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);

// @f4 0x142a3ad70  shared/formulas/MagicFormulas.cpp:93
// src: PC_PDB_2019 0x142a3ad70: fMagickaReturnBase. One definition, two functions: its dynamic initializer 0x142a3ad70 and its atexit
// destructor 0x142ba8320.
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);

// @f4 0x142a3ade0  shared/formulas/MagicFormulas.cpp:94
// src: PC_PDB_2019 0x142a3ade0: fMagickaReturnMult. One definition, two functions: its dynamic initializer 0x142a3ade0 and its atexit
// destructor 0x142ba8360.
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);

// @f4 0x142a3ae70  shared/formulas/MagicFormulas.cpp:228
// src: PC_PDB_2019 0x142a3ae70: fModelReferenceEffectMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a3ae70 and its atexit
// destructor 0x142ba83a0.
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);

// @f4 0x142a3aee0  shared/formulas/MagicFormulas.cpp:206
// src: PC_PDB_2019 0x142a3aee0: fReflectedAbsorbChanceReduction. One definition, two functions: its dynamic initializer 0x142a3aee0 and its atexit
// destructor 0x142ba83e0.
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);

// @f4 0x142a3af50  shared/formulas/MagicFormulas.cpp:200
// src: PC_PDB_2019 0x142a3af50: fScrollCostMult. One definition, two functions: its dynamic initializer 0x142a3af50 and its atexit
// destructor 0x142ba8420.
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);

// @f4 0x142a3afc0  shared/formulas/MagicFormulas.cpp:164
// src: PC_PDB_2019 0x142a3afc0: fShockBoltGrowWidth. One definition, two functions: its dynamic initializer 0x142a3afc0 and its atexit
// destructor 0x142ba8460.
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);

// @f4 0x142a3b030  shared/formulas/MagicFormulas.cpp:163
// src: PC_PDB_2019 0x142a3b030: fShockBoltSmallWidth. One definition, two functions: its dynamic initializer 0x142a3b030 and its atexit
// destructor 0x142ba84a0.
SettingT<GameSettingCollection> fShockBoltSmallWidth("fShockBoltSmallWidth", 3.0f);

// @f4 0x142a3b0a0  shared/formulas/MagicFormulas.cpp:160
// src: PC_PDB_2019 0x142a3b0a0: fShockBoltsLength. One definition, two functions: its dynamic initializer 0x142a3b0a0 and its atexit
// destructor 0x142ba84e0.
SettingT<GameSettingCollection> fShockBoltsLength("fShockBoltsLength", 1024.0f);

// @f4 0x142a3b110  shared/formulas/MagicFormulas.cpp:161
// src: PC_PDB_2019 0x142a3b110: fShockBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b110 and its atexit
// destructor 0x142ba8520.
SettingT<GameSettingCollection> fShockBoltsRadius("fShockBoltsRadius", 48.0f);

// @f4 0x142a3b180  shared/formulas/MagicFormulas.cpp:162
// src: PC_PDB_2019 0x142a3b180: fShockBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b180 and its atexit
// destructor 0x142ba8560.
SettingT<GameSettingCollection> fShockBoltsRadiusStrength("fShockBoltsRadiusStrength", 3.0f);

// @f4 0x142a3b1f0  shared/formulas/MagicFormulas.cpp:184
// src: PC_PDB_2019 0x142a3b1f0: fShockBranchBoltsRadius. One definition, two functions: its dynamic initializer 0x142a3b1f0 and its atexit
// destructor 0x142ba85a0.
SettingT<GameSettingCollection> fShockBranchBoltsRadius("fShockBranchBoltsRadius", 24.0f);

// @f4 0x142a3b260  shared/formulas/MagicFormulas.cpp:185
// src: PC_PDB_2019 0x142a3b260: fShockBranchBoltsRadiusStrength. One definition, two functions: its dynamic initializer 0x142a3b260 and its atexit
// destructor 0x142ba85e0.
SettingT<GameSettingCollection> fShockBranchBoltsRadiusStrength("fShockBranchBoltsRadiusStrength", 3.0f);

// @f4 0x142a3b2d0  shared/formulas/MagicFormulas.cpp:190
// src: PC_PDB_2019 0x142a3b2d0: fShockBranchLifetime. One definition, two functions: its dynamic initializer 0x142a3b2d0 and its atexit
// destructor 0x142ba8620.
SettingT<GameSettingCollection> fShockBranchLifetime("fShockBranchLifetime", 1.0f);

// @f4 0x142a3b340  shared/formulas/MagicFormulas.cpp:187
// src: PC_PDB_2019 0x142a3b340: fShockBranchSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b340 and its atexit
// destructor 0x142ba8660.
SettingT<GameSettingCollection> fShockBranchSegmentLength("fShockBranchSegmentLength", 32.0f);

// @f4 0x142a3b3b0  shared/formulas/MagicFormulas.cpp:188
// src: PC_PDB_2019 0x142a3b3b0: fShockBranchSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b3b0 and its atexit
// destructor 0x142ba86a0.
SettingT<GameSettingCollection> fShockBranchSegmentVariance("fShockBranchSegmentVariance", 20.0f);

// @f4 0x142a3b420  shared/formulas/MagicFormulas.cpp:189
// src: PC_PDB_2019 0x142a3b420: fShockBranchSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b420 and its atexit
// destructor 0x142ba86e0.
SettingT<GameSettingCollection> fShockBranchSubSegmentVariance("fSubSegmentVariance", 0.0f);

// @f4 0x142a3b500  shared/formulas/MagicFormulas.cpp:170
// src: PC_PDB_2019 0x142a3b500: fShockCoreColorB. One definition, two functions: its dynamic initializer 0x142a3b500 and its atexit
// destructor 0x142ba8760.
SettingT<GameSettingCollection> fShockCoreColorB("fShockCoreColorB", 1.0f);

// @f4 0x142a3b570  shared/formulas/MagicFormulas.cpp:169
// src: PC_PDB_2019 0x142a3b570: fShockCoreColorG. One definition, two functions: its dynamic initializer 0x142a3b570 and its atexit
// destructor 0x142ba87a0.
SettingT<GameSettingCollection> fShockCoreColorG("fShockCoreColorG", 1.0f);

// @f4 0x142a3b5e0  shared/formulas/MagicFormulas.cpp:168
// src: PC_PDB_2019 0x142a3b5e0: fShockCoreColorR. One definition, two functions: its dynamic initializer 0x142a3b5e0 and its atexit
// destructor 0x142ba87e0.
SettingT<GameSettingCollection> fShockCoreColorR("fShockCoreColorR", 1.0f);

// @f4 0x142a3b650  shared/formulas/MagicFormulas.cpp:174
// src: PC_PDB_2019 0x142a3b650: fShockGlowColorB. One definition, two functions: its dynamic initializer 0x142a3b650 and its atexit
// destructor 0x142ba8820.
SettingT<GameSettingCollection> fShockGlowColorB("fShockGlowColorB", 1.0f);

// @f4 0x142a3b6c0  shared/formulas/MagicFormulas.cpp:173
// src: PC_PDB_2019 0x142a3b6c0: fShockGlowColorG. One definition, two functions: its dynamic initializer 0x142a3b6c0 and its atexit
// destructor 0x142ba8860.
SettingT<GameSettingCollection> fShockGlowColorG("fShockGlowColorG", 0.6f);

// @f4 0x142a3b730  shared/formulas/MagicFormulas.cpp:172
// src: PC_PDB_2019 0x142a3b730: fShockGlowColorR. One definition, two functions: its dynamic initializer 0x142a3b730 and its atexit
// destructor 0x142ba88a0.
SettingT<GameSettingCollection> fShockGlowColorR("fShockGlowColorR", 0.0f);

// @f4 0x142a3b7a0  shared/formulas/MagicFormulas.cpp:177
// src: PC_PDB_2019 0x142a3b7a0: fShockSegmentLength. One definition, two functions: its dynamic initializer 0x142a3b7a0 and its atexit
// destructor 0x142ba88e0.
SettingT<GameSettingCollection> fShockSegmentLength("fShockSegmentLength", 32.0f);

// @f4 0x142a3b810  shared/formulas/MagicFormulas.cpp:178
// src: PC_PDB_2019 0x142a3b810: fShockSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b810 and its atexit
// destructor 0x142ba8920.
SettingT<GameSettingCollection> fShockSegmentVariance("fShockSegmentVariance", 20.0f);

// @f4 0x142a3b880  shared/formulas/MagicFormulas.cpp:181
// src: PC_PDB_2019 0x142a3b880: fShockSubSegmentVariance. One definition, two functions: its dynamic initializer 0x142a3b880 and its atexit
// destructor 0x142ba8960.
SettingT<GameSettingCollection> fShockSubSegmentVariance("fShockSubSegmentVariance", 0.0f);

// @f4 0x142a3b8f0  shared/formulas/MagicFormulas.cpp:217
// src: PC_PDB_2019 0x142a3b8f0: fShoutTime1. One definition, two functions: its dynamic initializer 0x142a3b8f0 and its atexit
// destructor 0x142ba89a0.
SettingT<GameSettingCollection> fShoutTime1("fShoutTime1", 0.2f);

// @f4 0x142a3b960  shared/formulas/MagicFormulas.cpp:218
// src: PC_PDB_2019 0x142a3b960: fShoutTime2. One definition, two functions: its dynamic initializer 0x142a3b960 and its atexit
// destructor 0x142ba89e0.
SettingT<GameSettingCollection> fShoutTime2("fShoutTime2", 0.9f);

// @f4 0x142a3b9d0  shared/formulas/MagicFormulas.cpp:219
// src: PC_PDB_2019 0x142a3b9d0: fShoutTimeout. One definition, two functions: its dynamic initializer 0x142a3b9d0 and its atexit
// destructor 0x142ba8a20.
SettingT<GameSettingCollection> fShoutTimeout("fShoutTimeout", 8.0f);

// @f4 0x142a3ba80  shared/formulas/MagicFormulas.cpp:105
// src: PC_PDB_2019 0x142a3ba80: fSpellmakingGoldMult. One definition, two functions: its dynamic initializer 0x142a3ba80 and its atexit
// destructor 0x142ba8a60.
SettingT<GameSettingCollection> fSpellmakingGoldMult("fSpellmakingGoldMult", 1.0f);

// @f4 0x142a3baf0  shared/formulas/MagicFormulas.cpp:234
// src: PC_PDB_2019 0x142a3baf0: fSummonDistanceCheckThreshold. One definition, two functions: its dynamic initializer 0x142a3baf0 and its atexit
// destructor 0x142ba8aa0.
SettingT<GameSettingCollection> fSummonDistanceCheckThreshold("fSummonDistanceCheckThreshold", 750.0f);

// @f4 0x142a3bb60  shared/formulas/MagicFormulas.cpp:204
// src: PC_PDB_2019 0x142a3bb60: fSummonedCreatureSearchRadius. One definition, two functions: its dynamic initializer 0x142a3bb60 and its atexit
// destructor 0x142ba8ae0.
SettingT<GameSettingCollection> fSummonedCreatureSearchRadius("fSummonedCreatureSearchRadius", 512.0f);

// @f4 0x142a3bbd0  shared/formulas/MagicFormulas.cpp:247
// src: PC_PDB_2019 0x142a3bbd0: fVANSButtonHeldThreshold. One definition, two functions: its dynamic initializer 0x142a3bbd0 and its atexit
// destructor 0x142ba8b20.
SettingT<GameSettingCollection> fVANSButtonHeldThreshold("fVANSButtonHeldThreshold", 0.25f);

// @f4 0x142a3bc40  shared/formulas/MagicFormulas.cpp:250
// src: PC_PDB_2019 0x142a3bc40: fWardAngleForExplosions. One definition, two functions: its dynamic initializer 0x142a3bc40 and its atexit
// destructor 0x142ba8b60.
SettingT<GameSettingCollection> fWardAngleForExplosions("fWardAngleForExplosions", 90.0f);

// @f4 0x142a3bcb0  shared/formulas/MagicFormulas.cpp:101
// src: PC_PDB_2019 0x142a3bcb0: fWortAlchmult. One definition, two functions: its dynamic initializer 0x142a3bcb0 and its atexit
// destructor 0x142ba8ba0.
SettingT<GameSettingCollection> fWortAlchmult("fWortalchmult", 1.0f);

// @f4 0x142a3bd20  shared/formulas/MagicFormulas.cpp:103
// src: PC_PDB_2019 0x142a3bd20: fWortFailSkillUseMagnitude. One definition, two functions: its dynamic initializer 0x142a3bd20 and its atexit
// destructor 0x142ba8be0.
SettingT<GameSettingCollection> fWortFailSkillUseMagnitude("fWortFailSkillUseMagnitude", 1.0f);

// @f4 0x142a3bd90  shared/formulas/MagicFormulas.cpp:102
// src: PC_PDB_2019 0x142a3bd90: fWortStrMult. One definition, two functions: its dynamic initializer 0x142a3bd90 and its atexit
// destructor 0x142ba8c20.
SettingT<GameSettingCollection> fWortStrMult("fWortStrMult", 0.2f);

// @f4 0x142a3be00  shared/formulas/MagicFormulas.cpp:96
// src: PC_PDB_2019 0x142a3be00: fWortcraftChanceIntDenom. One definition, two functions: its dynamic initializer 0x142a3be00 and its atexit
// destructor 0x142ba8c60.
SettingT<GameSettingCollection> fWortcraftChanceIntDenom("fWortcraftChanceIntDenom", 5.0f);

// @f4 0x142a3be70  shared/formulas/MagicFormulas.cpp:97
// src: PC_PDB_2019 0x142a3be70: fWortcraftChanceLuckDenom. One definition, two functions: its dynamic initializer 0x142a3be70 and its atexit
// destructor 0x142ba8ca0.
SettingT<GameSettingCollection> fWortcraftChanceLuckDenom("fWortcraftChanceLuckDenom", 10.0f);

// @f4 0x142a3bee0  shared/formulas/MagicFormulas.cpp:98
// src: PC_PDB_2019 0x142a3bee0: fWortcraftStrChanceDenom. One definition, two functions: its dynamic initializer 0x142a3bee0 and its atexit
// destructor 0x142ba8ce0.
SettingT<GameSettingCollection> fWortcraftStrChanceDenom("fWortcraftStrChanceDenom", 4.0f);

// @f4 0x142a3bf50  shared/formulas/MagicFormulas.cpp:99
// src: PC_PDB_2019 0x142a3bf50: fWortcraftStrCostDenom. One definition, two functions: its dynamic initializer 0x142a3bf50 and its atexit
// destructor 0x142ba8d20.
SettingT<GameSettingCollection> fWortcraftStrCostDenom("fWortcraftStrCostDenom", 10.0f);
