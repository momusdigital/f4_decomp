// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429dc560  shared/formulas/AiFormulas.cpp:464
// src: PC_PDB_2019 0x1429dc560: fAIAwareofPlayerTimer. One definition, two functions: its dynamic initializer 0x1429dc560 and its atexit
// destructor 0x142b71d50.
SettingT<GameSettingCollection> fAIAwareofPlayerTimer("fAIAwareofPlayerTimer", 5.0f);

// @f4 0x1429dc5d0  shared/formulas/AiFormulas.cpp:408
// src: PC_PDB_2019 0x1429dc5d0: fAIBestHeadTrackDistance. One definition, two functions: its dynamic initializer 0x1429dc5d0 and its atexit
// destructor 0x142b71d90.
SettingT<GameSettingCollection> fAIBestHeadTrackDistance("fAIBestHeadTrackDistance", 500.0f);

// @f4 0x1429dc8e0  shared/formulas/AiFormulas.cpp:423
// src: PC_PDB_2019 0x1429dc8e0: fAIDefaultSpeechMult. One definition, two functions: its dynamic initializer 0x1429dc8e0 and its atexit
// destructor 0x142b71f50.
SettingT<GameSettingCollection> fAIDefaultSpeechMult("fAIDefaultSpeechMult", 0.05f);

// @f4 0x1429dd130  shared/formulas/AiFormulas.cpp:322
// src: PC_PDB_2019 0x1429dd130: fAIFurnitureDestinationRadius. One definition, two functions: its dynamic initializer 0x1429dd130 and its atexit
// destructor 0x142b72410.
SettingT<GameSettingCollection> fAIFurnitureDestinationRadius("fAIFurnitureDestinationRadius", 25.0f);

// @f4 0x1429dd600  shared/formulas/AiFormulas.cpp:429
// src: PC_PDB_2019 0x1429dd600: fAIHeadTrackStayInOffsetMax. One definition, two functions: its dynamic initializer 0x1429dd600 and its atexit
// destructor 0x142b726d0.
SettingT<GameSettingCollection> fAIHeadTrackStayInOffsetMax("fAIHeadTrackStayInOffsetMax", 6.0f);

// @f4 0x1429ddbb0  shared/formulas/AiFormulas.cpp:470
// src: PC_PDB_2019 0x1429ddbb0: fAIInDialogueModeWithPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ddbb0 and its atexit
// destructor 0x142b72a10.
SettingT<GameSettingCollection> fAIInDialogueModeWithPlayerDistance("fAIInDialogueModeWithPlayerDistance", 250.0f);

// @f4 0x1429ddc20  shared/formulas/AiFormulas.cpp:468
// src: PC_PDB_2019 0x1429ddc20: fAIInDialogueModewithPlayerTimer. One definition, two functions: its dynamic initializer 0x1429ddc20 and its atexit
// destructor 0x142b72a50.
SettingT<GameSettingCollection> fAIInDialogueModewithPlayerTimer("fAIInDialogueModewithPlayerTimer", 30.0f);

// @f4 0x1429ddd70  shared/formulas/AiFormulas.cpp:447
// src: PC_PDB_2019 0x1429ddd70: fAIInteriorSpectatorDetection. One definition, two functions: its dynamic initializer 0x1429ddd70 and its atexit
// destructor 0x142b72b10.
SettingT<GameSettingCollection> fAIInteriorSpectatorDetection("fAIInteriorSpectatorDetection", 600.0f);

// @f4 0x1429deb00  shared/formulas/AiFormulas.cpp:726
// src: PC_PDB_2019 0x1429deb00: fAIRangeSideSwitchCooldown. One definition, two functions: its dynamic initializer 0x1429deb00 and its atexit
// destructor 0x142b732d0.
SettingT<GameSettingCollection> fAIRangeSideSwitchCooldown("fAIRangeSideSwitchCooldown", 5.0f);

// @f4 0x1429df190  shared/formulas/AiFormulas.cpp:325
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);

// @f4 0x1429df820  shared/formulas/AiFormulas.cpp:529
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);

// @f4 0x1429df9e0  shared/formulas/AiFormulas.cpp:313
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);

// @f4 0x1429e0310  shared/formulas/AiFormulas.cpp:1368
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);

// @f4 0x1429e0700  shared/formulas/AiFormulas.cpp:562
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);

// @f4 0x1429e0e90  shared/formulas/AiFormulas.cpp:1620
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);

// @f4 0x1429e18a0  shared/formulas/AiFormulas.cpp:245
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);

// @f4 0x1429e1b40  shared/formulas/AiFormulas.cpp:223
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);

// @f4 0x1429e2240  shared/formulas/AiFormulas.cpp:137
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);

// @f4 0x1429e25c0  shared/formulas/AiFormulas.cpp:158
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);

// @f4 0x1429e27f0  shared/formulas/AiFormulas.cpp:128
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);

// @f4 0x1429e2860  shared/formulas/AiFormulas.cpp:129
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);

// @f4 0x1429e28d0  shared/formulas/AiFormulas.cpp:130
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);

// @f4 0x1429e2940  shared/formulas/AiFormulas.cpp:131
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);

// @f4 0x1429e29b0  shared/formulas/AiFormulas.cpp:159
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);

// @f4 0x1429e2a20  shared/formulas/AiFormulas.cpp:161
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);

// @f4 0x1429e2a90  shared/formulas/AiFormulas.cpp:160
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);

// @f4 0x1429e2b00  shared/formulas/AiFormulas.cpp:89
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);

// @f4 0x1429e2b70  shared/formulas/AiFormulas.cpp:136
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);

// @f4 0x1429e2be0  shared/formulas/AiFormulas.cpp:133
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);

// @f4 0x1429e2c50  shared/formulas/AiFormulas.cpp:135
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);

// @f4 0x1429e2cc0  shared/formulas/AiFormulas.cpp:132
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);

// @f4 0x1429e2d30  shared/formulas/AiFormulas.cpp:134
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);

// @f4 0x1429e2da0  shared/formulas/AiFormulas.cpp:104
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);

// @f4 0x1429e2e10  shared/formulas/AiFormulas.cpp:139
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);

// @f4 0x1429e2e80  shared/formulas/AiFormulas.cpp:145
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);

// @f4 0x1429e2ef0  shared/formulas/AiFormulas.cpp:144
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);

// @f4 0x1429e2f60  shared/formulas/AiFormulas.cpp:143
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);

// @f4 0x1429e2fd0  shared/formulas/AiFormulas.cpp:142
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);

// @f4 0x1429e3040  shared/formulas/AiFormulas.cpp:147
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);

// @f4 0x1429e3120  shared/formulas/AiFormulas.cpp:141
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);

// @f4 0x1429e3190  shared/formulas/AiFormulas.cpp:146
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);

// @f4 0x1429e3200  shared/formulas/AiFormulas.cpp:686
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);

// @f4 0x1429e3270  shared/formulas/AiFormulas.cpp:168
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);

// @f4 0x1429e32e0  shared/formulas/AiFormulas.cpp:496
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);

// @f4 0x1429e3350  shared/formulas/AiFormulas.cpp:497
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);

// @f4 0x1429e33c0  shared/formulas/AiFormulas.cpp:335
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);

// @f4 0x1429e3430  shared/formulas/AiFormulas.cpp:330
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);

// @f4 0x1429e34a0  shared/formulas/AiFormulas.cpp:329
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);

// @f4 0x1429e3510  shared/formulas/AiFormulas.cpp:193
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);

// @f4 0x1429e3580  shared/formulas/AiFormulas.cpp:512
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);

// @f4 0x1429e35f0  shared/formulas/AiFormulas.cpp:1576
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);

// @f4 0x1429e3660  shared/formulas/AiFormulas.cpp:715
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);

// @f4 0x1429e36d0  shared/formulas/AiFormulas.cpp:1573
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);

// @f4 0x1429e3740  shared/formulas/AiFormulas.cpp:716
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);

// @f4 0x1429e37b0  shared/formulas/AiFormulas.cpp:1572
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);

// @f4 0x1429e3820  shared/formulas/AiFormulas.cpp:690
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);

// @f4 0x1429e3890  shared/formulas/AiFormulas.cpp:691
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);

// @f4 0x1429e3900  shared/formulas/AiFormulas.cpp:490
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);

// @f4 0x1429e3970  shared/formulas/AiFormulas.cpp:1752
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);

// @f4 0x1429e39e0  shared/formulas/AiFormulas.cpp:1751
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);

// @f4 0x1429e3a50  shared/formulas/AiFormulas.cpp:238
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);

// @f4 0x1429e3ac0  shared/formulas/AiFormulas.cpp:239
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);

// @f4 0x1429e3b30  shared/formulas/AiFormulas.cpp:241
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);

// @f4 0x1429e3ba0  shared/formulas/AiFormulas.cpp:236
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);

// @f4 0x1429e3c10  shared/formulas/AiFormulas.cpp:237
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);

// @f4 0x1429e3c80  shared/formulas/AiFormulas.cpp:233
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);

// @f4 0x1429e3cf0  shared/formulas/AiFormulas.cpp:240
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);

// @f4 0x1429e3d60  shared/formulas/AiFormulas.cpp:235
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);

// @f4 0x1429e3dd0  shared/formulas/AiFormulas.cpp:231
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);

// @f4 0x1429e3e40  shared/formulas/AiFormulas.cpp:230
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);

// @f4 0x1429e3eb0  shared/formulas/AiFormulas.cpp:234
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);

// @f4 0x1429e3f20  shared/formulas/AiFormulas.cpp:232
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);

// @f4 0x1429e3f90  shared/formulas/AiFormulas.cpp:248
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);

// @f4 0x1429e4000  shared/formulas/AiFormulas.cpp:247
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);

// @f4 0x1429e4070  shared/formulas/AiFormulas.cpp:244
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);

// @f4 0x1429e40e0  shared/formulas/AiFormulas.cpp:243
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);

// @f4 0x1429e4150  shared/formulas/AiFormulas.cpp:499
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);

// @f4 0x1429e4240  shared/formulas/AiFormulas.cpp:667
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);

// @f4 0x1429e42b0  shared/formulas/AiFormulas.cpp:666
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);

// @f4 0x1429e4320  shared/formulas/AiFormulas.cpp:672
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);

// @f4 0x1429e4390  shared/formulas/AiFormulas.cpp:671
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);

// @f4 0x1429e4400  shared/formulas/AiFormulas.cpp:661
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);

// @f4 0x1429e4470  shared/formulas/AiFormulas.cpp:662
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);

// @f4 0x1429e44e0  shared/formulas/AiFormulas.cpp:663
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);

// @f4 0x1429e4550  shared/formulas/AiFormulas.cpp:668
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);

// @f4 0x1429e45c0  shared/formulas/AiFormulas.cpp:670
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);

// @f4 0x1429e4630  shared/formulas/AiFormulas.cpp:664
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);

// @f4 0x1429e46a0  shared/formulas/AiFormulas.cpp:675
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);

// @f4 0x1429e4710  shared/formulas/AiFormulas.cpp:659
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);

// @f4 0x1429e4780  shared/formulas/AiFormulas.cpp:674
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);

// @f4 0x1429e47f0  shared/formulas/AiFormulas.cpp:660
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);

// @f4 0x1429e4860  shared/formulas/AiFormulas.cpp:665
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);

// @f4 0x1429e48d0  shared/formulas/AiFormulas.cpp:669
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);

// @f4 0x1429e4940  shared/formulas/AiFormulas.cpp:293
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);

// @f4 0x1429e49b0  shared/formulas/AiFormulas.cpp:294
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);

// @f4 0x1429e4a20  shared/formulas/AiFormulas.cpp:687
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);

// @f4 0x1429e4a90  shared/formulas/AiFormulas.cpp:681
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);

// @f4 0x1429e4b00  shared/formulas/AiFormulas.cpp:720
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);

// @f4 0x1429e4b70  shared/formulas/AiFormulas.cpp:721
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);

// @f4 0x1429e4be0  shared/formulas/AiFormulas.cpp:570
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);

// @f4 0x1429e4c50  shared/formulas/AiFormulas.cpp:558
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);

// @f4 0x1429e4cc0  shared/formulas/AiFormulas.cpp:559
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);

// @f4 0x1429e4d30  shared/formulas/AiFormulas.cpp:440
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);

// @f4 0x1429e4da0  shared/formulas/AiFormulas.cpp:442
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);

// @f4 0x1429e4e10  shared/formulas/AiFormulas.cpp:439
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);

// @f4 0x1429e4e80  shared/formulas/AiFormulas.cpp:441
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);

// @f4 0x1429e4ef0  shared/formulas/AiFormulas.cpp:682
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);

// @f4 0x1429e4f60  shared/formulas/AiFormulas.cpp:1815
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);

// @f4 0x1429e4fd0  shared/formulas/AiFormulas.cpp:1816
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);

// @f4 0x1429e5040  shared/formulas/AiFormulas.cpp:1560
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);

// @f4 0x1429e50b0  shared/formulas/AiFormulas.cpp:683
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);

// @f4 0x1429e5120  shared/formulas/AiFormulas.cpp:262
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);

// @f4 0x1429e5190  shared/formulas/AiFormulas.cpp:263
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);

// @f4 0x1429e5200  shared/formulas/AiFormulas.cpp:261
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);

// @f4 0x1429e5270  shared/formulas/AiFormulas.cpp:260
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);

// @f4 0x1429e52e0  shared/formulas/AiFormulas.cpp:264
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);

// @f4 0x1429e5350  shared/formulas/AiFormulas.cpp:259
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);

// @f4 0x1429e53c0  shared/formulas/AiFormulas.cpp:489
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);

// @f4 0x1429e5430  shared/formulas/AiFormulas.cpp:651
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);

// @f4 0x1429e54a0  shared/formulas/AiFormulas.cpp:653
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);

// @f4 0x1429e5510  shared/formulas/AiFormulas.cpp:652
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);

// @f4 0x1429e5580  shared/formulas/AiFormulas.cpp:654
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);

// @f4 0x1429e55f0  shared/formulas/AiFormulas.cpp:551
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);

// @f4 0x1429e5660  shared/formulas/AiFormulas.cpp:84
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);

// @f4 0x1429e56d0  shared/formulas/AiFormulas.cpp:83
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);

// @f4 0x1429e5740  shared/formulas/AiFormulas.cpp:86
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);

// @f4 0x1429e57b0  shared/formulas/AiFormulas.cpp:85
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);

// @f4 0x1429e5820  shared/formulas/AiFormulas.cpp:82
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);

// @f4 0x1429e5890  shared/formulas/AiFormulas.cpp:92
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);

// @f4 0x1429e5900  shared/formulas/AiFormulas.cpp:93
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);

// @f4 0x1429e5970  shared/formulas/AiFormulas.cpp:369
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);

// @f4 0x1429e59e0  shared/formulas/AiFormulas.cpp:370
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);

// @f4 0x1429e5a50  shared/formulas/AiFormulas.cpp:373
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);

// @f4 0x1429e5ac0  shared/formulas/AiFormulas.cpp:374
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);

// @f4 0x1429e5b30  shared/formulas/AiFormulas.cpp:371
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);

// @f4 0x1429e5ba0  shared/formulas/AiFormulas.cpp:372
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);

// @f4 0x1429e5c10  shared/formulas/AiFormulas.cpp:375
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);

// @f4 0x1429e5c80  shared/formulas/AiFormulas.cpp:376
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);

// @f4 0x1429e5d10  shared/formulas/AiFormulas.cpp:723
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);

// @f4 0x1429e5d80  shared/formulas/AiFormulas.cpp:724
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);

// @f4 0x1429e5df0  shared/formulas/AiFormulas.cpp:593
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);

// @f4 0x1429e5e60  shared/formulas/AiFormulas.cpp:592
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);

// @f4 0x1429e5ed0  shared/formulas/AiFormulas.cpp:166
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);

// @f4 0x1429e5f40  shared/formulas/AiFormulas.cpp:167
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);

// @f4 0x1429e5fb0  shared/formulas/AiFormulas.cpp:493
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);

// @f4 0x1429e6020  shared/formulas/AiFormulas.cpp:688
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);

// @f4 0x1429e6090  shared/formulas/AiFormulas.cpp:164
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);

// @f4 0x1429e6100  shared/formulas/AiFormulas.cpp:518
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);

// @f4 0x1429e6170  shared/formulas/AiFormulas.cpp:568
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);

// @f4 0x1429e61e0  shared/formulas/AiFormulas.cpp:365
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);

// @f4 0x1429e6250  shared/formulas/AiFormulas.cpp:366
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);

// @f4 0x1429e62c0  shared/formulas/AiFormulas.cpp:358
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);

// @f4 0x1429e6330  shared/formulas/AiFormulas.cpp:359
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);

// @f4 0x1429e63a0  shared/formulas/AiFormulas.cpp:1257
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);

// @f4 0x1429e6410  shared/formulas/AiFormulas.cpp:1258
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);

// @f4 0x1429e6480  shared/formulas/AiFormulas.cpp:1261
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);

// @f4 0x1429e64f0  shared/formulas/AiFormulas.cpp:1262
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);

// @f4 0x1429e6560  shared/formulas/AiFormulas.cpp:1263
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);

// @f4 0x1429e65d0  shared/formulas/AiFormulas.cpp:1267
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);

// @f4 0x1429e6640  shared/formulas/AiFormulas.cpp:1266
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);

// @f4 0x1429e66b0  shared/formulas/AiFormulas.cpp:1268
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);

// @f4 0x1429e6720  shared/formulas/AiFormulas.cpp:1259
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);

// @f4 0x1429e6790  shared/formulas/AiFormulas.cpp:1260
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);

// @f4 0x1429e6800  shared/formulas/AiFormulas.cpp:1264
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);

// @f4 0x1429e6870  shared/formulas/AiFormulas.cpp:1265
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);

// @f4 0x1429e68e0  shared/formulas/AiFormulas.cpp:360
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);

// @f4 0x1429e6950  shared/formulas/AiFormulas.cpp:361
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);

// @f4 0x1429e69c0  shared/formulas/AiFormulas.cpp:362
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);

// @f4 0x1429e6a30  shared/formulas/AiFormulas.cpp:363
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);

// @f4 0x1429e6aa0  shared/formulas/AiFormulas.cpp:364
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);

// @f4 0x1429e6b10  shared/formulas/AiFormulas.cpp:178
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);

// @f4 0x1429e6b80  shared/formulas/AiFormulas.cpp:62
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);

// @f4 0x1429e6bf0  shared/formulas/AiFormulas.cpp:516
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);

// @f4 0x1429e6c60  shared/formulas/AiFormulas.cpp:61
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);

// @f4 0x1429e6cd0  shared/formulas/AiFormulas.cpp:815
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);

// @f4 0x1429e6d40  shared/formulas/AiFormulas.cpp:816
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);

// @f4 0x1429e6db0  shared/formulas/AiFormulas.cpp:702
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);

// @f4 0x1429e6e20  shared/formulas/AiFormulas.cpp:503
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);

// @f4 0x1429e6e90  shared/formulas/AiFormulas.cpp:502
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);

// @f4 0x1429e6f00  shared/formulas/AiFormulas.cpp:189
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);

// @f4 0x1429e6f70  shared/formulas/AiFormulas.cpp:1788
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);

// @f4 0x1429e6fe0  shared/formulas/AiFormulas.cpp:1787
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);

// @f4 0x1429e7050  shared/formulas/AiFormulas.cpp:1564
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);

// @f4 0x1429e70c0  shared/formulas/AiFormulas.cpp:315
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);

// @f4 0x1429e7130  shared/formulas/AiFormulas.cpp:314
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);

// @f4 0x1429e71a0  shared/formulas/AiFormulas.cpp:514
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);

// @f4 0x1429e7210  shared/formulas/AiFormulas.cpp:197
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);

// @f4 0x1429e7280  shared/formulas/AiFormulas.cpp:196
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);

// @f4 0x1429e72f0  shared/formulas/AiFormulas.cpp:510
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);

// @f4 0x1429e7360  shared/formulas/AiFormulas.cpp:576
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);

// @f4 0x1429e73d0  shared/formulas/AiFormulas.cpp:556
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);

// @f4 0x1429e7440  shared/formulas/AiFormulas.cpp:596
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);

// @f4 0x1429e74b0  shared/formulas/AiFormulas.cpp:586
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);

// @f4 0x1429e7520  shared/formulas/AiFormulas.cpp:599
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);

// @f4 0x1429e7590  shared/formulas/AiFormulas.cpp:589
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);

// @f4 0x1429e7600  shared/formulas/AiFormulas.cpp:579
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);

// @f4 0x1429e7670  shared/formulas/AiFormulas.cpp:612
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);

// @f4 0x1429e76e0  shared/formulas/AiFormulas.cpp:611
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);

// @f4 0x1429e7750  shared/formulas/AiFormulas.cpp:583
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);

// @f4 0x1429e77c0  shared/formulas/AiFormulas.cpp:582
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);

// @f4 0x1429e7830  shared/formulas/AiFormulas.cpp:616
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);

// @f4 0x1429e78a0  shared/formulas/AiFormulas.cpp:615
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);

// @f4 0x1429e7910  shared/formulas/AiFormulas.cpp:621
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);

// @f4 0x1429e7980  shared/formulas/AiFormulas.cpp:626
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);

// @f4 0x1429e79f0  shared/formulas/AiFormulas.cpp:627
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);

// @f4 0x1429e7a60  shared/formulas/AiFormulas.cpp:624
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);

// @f4 0x1429e7ad0  shared/formulas/AiFormulas.cpp:625
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);

// @f4 0x1429e7b40  shared/formulas/AiFormulas.cpp:622
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);

// @f4 0x1429e7bb0  shared/formulas/AiFormulas.cpp:623
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);

// @f4 0x1429e7c20  shared/formulas/AiFormulas.cpp:628
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);

// @f4 0x1429e7c90  shared/formulas/AiFormulas.cpp:638
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);

// @f4 0x1429e7d00  shared/formulas/AiFormulas.cpp:630
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);

// @f4 0x1429e7d70  shared/formulas/AiFormulas.cpp:635
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);

// @f4 0x1429e7de0  shared/formulas/AiFormulas.cpp:636
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);

// @f4 0x1429e7e50  shared/formulas/AiFormulas.cpp:633
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);

// @f4 0x1429e7ec0  shared/formulas/AiFormulas.cpp:634
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);

// @f4 0x1429e7f30  shared/formulas/AiFormulas.cpp:631
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);

// @f4 0x1429e7fa0  shared/formulas/AiFormulas.cpp:632
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);

// @f4 0x1429e8010  shared/formulas/AiFormulas.cpp:637
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);

// @f4 0x1429e8080  shared/formulas/AiFormulas.cpp:602
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);

// @f4 0x1429e80f0  shared/formulas/AiFormulas.cpp:614
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);

// @f4 0x1429e8160  shared/formulas/AiFormulas.cpp:613
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);

// @f4 0x1429e81d0  shared/formulas/AiFormulas.cpp:618
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);

// @f4 0x1429e8240  shared/formulas/AiFormulas.cpp:617
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);

// @f4 0x1429e82b0  shared/formulas/AiFormulas.cpp:608
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);

// @f4 0x1429e8320  shared/formulas/AiFormulas.cpp:607
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);

// @f4 0x1429e8390  shared/formulas/AiFormulas.cpp:606
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);

// @f4 0x1429e8400  shared/formulas/AiFormulas.cpp:605
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);

// @f4 0x1429e8470  shared/formulas/AiFormulas.cpp:644
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);

// @f4 0x1429e84e0  shared/formulas/AiFormulas.cpp:643
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);

// @f4 0x1429e8550  shared/formulas/AiFormulas.cpp:642
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);

// @f4 0x1429e85c0  shared/formulas/AiFormulas.cpp:641
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);

// @f4 0x1429e8630  shared/formulas/AiFormulas.cpp:494
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);

// @f4 0x1429e86e0  shared/formulas/AiFormulas.cpp:118
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);

// @f4 0x1429e8750  shared/formulas/AiFormulas.cpp:88
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);

// @f4 0x1429e87c0  shared/formulas/AiFormulas.cpp:65
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);

// @f4 0x1429e8830  shared/formulas/AiFormulas.cpp:64
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);

// @f4 0x1429e88a0  shared/formulas/AiFormulas.cpp:95
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);

// @f4 0x1429e8910  shared/formulas/AiFormulas.cpp:337
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);

// @f4 0x1429e8980  shared/formulas/AiFormulas.cpp:53
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);

// @f4 0x1429e89f0  shared/formulas/AiFormulas.cpp:336
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);

// @f4 0x1429e8a60  shared/formulas/AiFormulas.cpp:107
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);

// @f4 0x1429e8ad0  shared/formulas/AiFormulas.cpp:106
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);

// @f4 0x1429e8b40  shared/formulas/AiFormulas.cpp:105
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);

// @f4 0x1429e8bb0  shared/formulas/AiFormulas.cpp:108
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);

// @f4 0x1429e8c20  shared/formulas/AiFormulas.cpp:99
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);

// @f4 0x1429e8c90  shared/formulas/AiFormulas.cpp:71
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);

// @f4 0x1429e8d00  shared/formulas/AiFormulas.cpp:72
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);

// @f4 0x1429e8d70  shared/formulas/AiFormulas.cpp:66
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);

// @f4 0x1429e8de0  shared/formulas/AiFormulas.cpp:98
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);

// @f4 0x1429e8e50  shared/formulas/AiFormulas.cpp:103
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);

// @f4 0x1429e8ec0  shared/formulas/AiFormulas.cpp:77
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);

// @f4 0x1429e8f30  shared/formulas/AiFormulas.cpp:90
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);

// @f4 0x1429e8fa0  shared/formulas/AiFormulas.cpp:76
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);

// @f4 0x1429e9010  shared/formulas/AiFormulas.cpp:91
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);

// @f4 0x1429e9080  shared/formulas/AiFormulas.cpp:69
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);

// @f4 0x1429e90f0  shared/formulas/AiFormulas.cpp:63
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);

// @f4 0x1429e9160  shared/formulas/AiFormulas.cpp:97
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);

// @f4 0x1429e91d0  shared/formulas/AiFormulas.cpp:96
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);

// @f4 0x1429e9240  shared/formulas/AiFormulas.cpp:75
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);

// @f4 0x1429e92b0  shared/formulas/AiFormulas.cpp:87
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);

// @f4 0x1429e9320  shared/formulas/AiFormulas.cpp:55
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);

// @f4 0x1429e9390  shared/formulas/AiFormulas.cpp:73
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);

// @f4 0x1429e9400  shared/formulas/AiFormulas.cpp:102
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);

// @f4 0x1429e9470  shared/formulas/AiFormulas.cpp:94
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);

// @f4 0x1429e94e0  shared/formulas/AiFormulas.cpp:68
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);

// @f4 0x1429e9550  shared/formulas/AiFormulas.cpp:74
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);

// @f4 0x1429e95c0  shared/formulas/AiFormulas.cpp:56
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);

// @f4 0x1429e9630  shared/formulas/AiFormulas.cpp:78
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);

// @f4 0x1429e96a0  shared/formulas/AiFormulas.cpp:100
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);

// @f4 0x1429e9710  shared/formulas/AiFormulas.cpp:70
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);

// @f4 0x1429e9780  shared/formulas/AiFormulas.cpp:67
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);

// @f4 0x1429e97f0  shared/formulas/AiFormulas.cpp:101
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);

// @f4 0x1429e9860  shared/formulas/AiFormulas.cpp:59
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);

// @f4 0x1429e98d0  shared/formulas/AiFormulas.cpp:58
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);

// @f4 0x1429e9940  shared/formulas/AiFormulas.cpp:57
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);

// @f4 0x1429e99b0  shared/formulas/AiFormulas.cpp:60
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);

// @f4 0x1429e9a20  shared/formulas/AiFormulas.cpp:54
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);

// @f4 0x1429e9a90  shared/formulas/AiFormulas.cpp:540
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);

// @f4 0x1429e9b00  shared/formulas/AiFormulas.cpp:1675
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);

// @f4 0x1429e9b70  shared/formulas/AiFormulas.cpp:1674
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);

// @f4 0x1429e9be0  shared/formulas/AiFormulas.cpp:520
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);

// @f4 0x1429e9cc0  shared/formulas/AiFormulas.cpp:1562
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);

// @f4 0x1429e9d30  shared/formulas/AiFormulas.cpp:191
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);

// @f4 0x1429e9da0  shared/formulas/AiFormulas.cpp:678
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);

// @f4 0x1429e9e10  shared/formulas/AiFormulas.cpp:677
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);

// @f4 0x1429e9e80  shared/formulas/AiFormulas.cpp:550
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);

// @f4 0x1429e9ef0  shared/formulas/AiFormulas.cpp:249
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);

// @f4 0x1429e9f60  shared/formulas/AiFormulas.cpp:484
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);

// @f4 0x1429e9fd0  shared/formulas/AiFormulas.cpp:491
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);

// @f4 0x1429ea040  shared/formulas/AiFormulas.cpp:171
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);

// @f4 0x1429ea0b0  shared/formulas/AiFormulas.cpp:110
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);

// @f4 0x1429ea120  shared/formulas/AiFormulas.cpp:1406
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);

// @f4 0x1429ea190  shared/formulas/AiFormulas.cpp:549
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);

// @f4 0x1429ea200  shared/formulas/AiFormulas.cpp:548
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);

// @f4 0x1429ea270  shared/formulas/AiFormulas.cpp:175
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);

// @f4 0x1429ea2e0  shared/formulas/AiFormulas.cpp:174
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);

// @f4 0x1429ea350  shared/formulas/AiFormulas.cpp:173
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);

// @f4 0x1429ea3c0  shared/formulas/AiFormulas.cpp:176
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);

// @f4 0x1429ea430  shared/formulas/AiFormulas.cpp:172
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);

// @f4 0x1429ea4a0  shared/formulas/AiFormulas.cpp:1846
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);

// @f4 0x1429ea510  shared/formulas/AiFormulas.cpp:1847
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);
