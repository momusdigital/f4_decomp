// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b79a90
// src: PC_PDB_2019 0x1429ea120: fVoiceRateBase. One definition, two functions: its dynamic initializer 0x1429ea120 and its atexit
// destructor 0x142b79a90.
SettingT<GameSettingCollection> fVoiceRateBase("fVoiceRateBase", 5.0f);

// @f4 0x142b79ad0
// src: PC_PDB_2019 0x1429ea190: fWarningTimer. One definition, two functions: its dynamic initializer 0x1429ea190 and its atexit
// destructor 0x142b79ad0.
SettingT<GameSettingCollection> fWarningTimer("fWarningTimer", 5.0f);

// @f4 0x142b79b10
// src: PC_PDB_2019 0x1429ea200: fWarningWarnTimer. One definition, two functions: its dynamic initializer 0x1429ea200 and its atexit
// destructor 0x142b79b10.
SettingT<GameSettingCollection> fWarningWarnTimer("fWarningWarnTimer", 1.0f);

// @f4 0x142b79b50
// src: PC_PDB_2019 0x1429ea270: fWaterKnockdownSizeLarge. One definition, two functions: its dynamic initializer 0x1429ea270 and its atexit
// destructor 0x142b79b50.
SettingT<GameSettingCollection> fWaterKnockdownSizeLarge("fWaterKnockdownSizeLarge", 0.75f);

// @f4 0x142b79b90
// src: PC_PDB_2019 0x1429ea2e0: fWaterKnockdownSizeNormal. One definition, two functions: its dynamic initializer 0x1429ea2e0 and its atexit
// destructor 0x142b79b90.
SettingT<GameSettingCollection> fWaterKnockdownSizeNormal("fWaterKnockdownSizeNormal", 0.5f);

// @f4 0x142b79bd0
// src: PC_PDB_2019 0x1429ea350: fWaterKnockdownSizeSmall. One definition, two functions: its dynamic initializer 0x1429ea350 and its atexit
// destructor 0x142b79bd0.
SettingT<GameSettingCollection> fWaterKnockdownSizeSmall("fWaterKnockdownSizeSmall", 0.25f);

// @f4 0x142b79c10
// src: PC_PDB_2019 0x1429ea3c0: fWaterKnockdownSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429ea3c0 and its atexit
// destructor 0x142b79c10.
SettingT<GameSettingCollection> fWaterKnockdownSizeVeryLarge("fWaterKnockdownSizeVeryLarge", 1.0f);

// @f4 0x142b79c50
// src: PC_PDB_2019 0x1429ea430: fWaterKnockdownVelocity. One definition, two functions: its dynamic initializer 0x1429ea430 and its atexit
// destructor 0x142b79c50.
SettingT<GameSettingCollection> fWaterKnockdownVelocity("fWaterKnockdownVelocity", 10.0f);

// @f4 0x142b79c90
// src: PC_PDB_2019 0x1429ea4a0: fXPModBase. One definition, two functions: its dynamic initializer 0x1429ea4a0 and its atexit
// destructor 0x142b79c90.
SettingT<GameSettingCollection> fXPModBase("fXPModBase", 0.5f);

// @f4 0x142b79cd0
// src: PC_PDB_2019 0x1429ea510: fXPModMult. One definition, two functions: its dynamic initializer 0x1429ea510 and its atexit
// destructor 0x142b79cd0.
SettingT<GameSettingCollection> fXPModMult("fXPModMult", 0.1f);

// @f4 0x142b79d10
// src: PC_PDB_2019 0x1429ea580: iAIMaxSocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea580 and its atexit
// destructor 0x142b79d10.
SettingT<GameSettingCollection> iAIMaxSocialDistanceToTriggerEvent("iAIMaxSocialDistanceToTriggerEvent", 500);

// @f4 0x142b79d50
// src: PC_PDB_2019 0x1429ea5e0: iAINumberActorsComplexScene. One definition, two functions: its dynamic initializer 0x1429ea5e0 and its atexit
// destructor 0x142b79d50.
SettingT<GameSettingCollection> iAINumberActorsComplexScene("iAINumberActorsComplexScene", 20);

// @f4 0x142b79d90
// src: PC_PDB_2019 0x1429ea640: iAINumberDaysToStayAngryforCrime. One definition, two functions: its dynamic initializer 0x1429ea640 and its atexit
// destructor 0x142b79d90.
SettingT<GameSettingCollection> iAINumberDaysToStayAngryforCrime("iAINumberDaysToStayAngryforCrime", 1);

// @f4 0x142b79dd0
// src: PC_PDB_2019 0x1429ea6a0: iAINumberDaysToStayBribed. One definition, two functions: its dynamic initializer 0x1429ea6a0 and its atexit
// destructor 0x142b79dd0.
SettingT<GameSettingCollection> iAINumberDaysToStayBribed("iAINumberDaysToStayBribed", 1);

// @f4 0x142b79e10
// src: PC_PDB_2019 0x1429ea700: iAINumberDaysToStayIntimidated. One definition, two functions: its dynamic initializer 0x1429ea700 and its atexit
// destructor 0x142b79e10.
SettingT<GameSettingCollection> iAINumberDaysToStayIntimidated("iAINumberDaysToStayIntimidated", 1);

// @f4 0x142b79e50
// src: PC_PDB_2019 0x1429ea760: iAISocialDistanceToTriggerEvent. One definition, two functions: its dynamic initializer 0x1429ea760 and its atexit
// destructor 0x142b79e50.
SettingT<GameSettingCollection> iAISocialDistanceToTriggerEvent("iAISocialDistanceToTriggerEvent", 90);

// @f4 0x142b79e90
// src: PC_PDB_2019 0x1429ea7c0: iAIVoicefileFadeOut. One definition, two functions: its dynamic initializer 0x1429ea7c0 and its atexit
// destructor 0x142b79e90.
SettingT<GameSettingCollection> iAIVoicefileFadeOut("iAIVoicefileFadeOut", 1000);

// @f4 0x142b79ed0
// src: PC_PDB_2019 0x1429ea820: iActorIntelligenceHigh. One definition, two functions: its dynamic initializer 0x1429ea820 and its atexit
// destructor 0x142b79ed0.
SettingT<GameSettingCollection> iActorIntelligenceHigh("iActorIntelligenceHigh", 7);

// @f4 0x142b79f10
// src: PC_PDB_2019 0x1429ea880: iActorIntelligenceModerate. One definition, two functions: its dynamic initializer 0x1429ea880 and its atexit
// destructor 0x142b79f10.
SettingT<GameSettingCollection> iActorIntelligenceModerate("iActorIntelligenceModerate", 3);

// @f4 0x142b79f50
// src: PC_PDB_2019 0x1429ea8e0: iActorIntelligenceNone. One definition, two functions: its dynamic initializer 0x1429ea8e0 and its atexit
// destructor 0x142b79f50.
SettingT<GameSettingCollection> iActorIntelligenceNone("iActorIntelligenceNone", 0);

// @f4 0x142b79f90
// src: PC_PDB_2019 0x1429ea940: iActorIntelligenceNormal. One definition, two functions: its dynamic initializer 0x1429ea940 and its atexit
// destructor 0x142b79f90.
SettingT<GameSettingCollection> iActorIntelligenceNormal("iActorIntelligenceNormal", 5);

// @f4 0x142b79fd0
// src: PC_PDB_2019 0x1429ea9a0: iActorKeepTurnDegree. One definition, two functions: its dynamic initializer 0x1429ea9a0 and its atexit
// destructor 0x142b79fd0.
SettingT<GameSettingCollection> iActorKeepTurnDegree("iActorKeepTurnDegree", 10);

// @f4 0x142b7a010
// src: PC_PDB_2019 0x1429eaa00: iActorTorsoMaxRotation. One definition, two functions: its dynamic initializer 0x1429eaa00 and its atexit
// destructor 0x142b7a010.
SettingT<GameSettingCollection> iActorTorsoMaxRotation("iActorTorsoMaxRotation", 45);

// @f4 0x142b7a050
// src: PC_PDB_2019 0x1429eaa60: iAlertAgressionMin. One definition, two functions: its dynamic initializer 0x1429eaa60 and its atexit
// destructor 0x142b7a050.
SettingT<GameSettingCollection> iAlertAgressionMin("iAlertAgressionMin", 50);

// @f4 0x142b7a090
// src: PC_PDB_2019 0x1429eaac0: iAllyHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eaac0 and its atexit
// destructor 0x142b7a090.
SettingT<GameSettingCollection> iAllyHitCombatAllowed("iAllyHitCombatAllowed", 1000);

// @f4 0x142b7a0d0
// src: PC_PDB_2019 0x1429eab20: iAllyHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eab20 and its atexit
// destructor 0x142b7a0d0.
SettingT<GameSettingCollection> iAllyHitNonCombatAllowed("iAllyHitNonCombatAllowed", 3);

// @f4 0x142b7a110
// src: PC_PDB_2019 0x1429eab80: iArrestOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eab80 and its atexit
// destructor 0x142b7a110.
SettingT<GameSettingCollection> iArrestOnSightNonViolent("iArrestOnSightNonViolent", 1000);

// @f4 0x142b7a150
// src: PC_PDB_2019 0x1429eabe0: iArrestOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eabe0 and its atexit
// destructor 0x142b7a150.
SettingT<GameSettingCollection> iArrestOnSightViolent("iArrestOnSightViolent", 999);

// @f4 0x142b7a190
// src: PC_PDB_2019 0x1429eac40: iAttackOnSightNonViolent. One definition, two functions: its dynamic initializer 0x1429eac40 and its atexit
// destructor 0x142b7a190.
SettingT<GameSettingCollection> iAttackOnSightNonViolent("iAttackOnSightNonViolent", 0);

// @f4 0x142b7a1d0
// src: PC_PDB_2019 0x1429eaca0: iAttackOnSightViolent. One definition, two functions: its dynamic initializer 0x1429eaca0 and its atexit
// destructor 0x142b7a1d0.
SettingT<GameSettingCollection> iAttackOnSightViolent("iAttackOnSightViolent", 2999);

// @f4 0x142b7a210
// src: PC_PDB_2019 0x1429ead00: iBoneLODDistMult. One definition, two functions: its dynamic initializer 0x1429ead00 and its atexit
// destructor 0x142b7a210.
SettingT<GameSettingCollection> iBoneLODDistMult("iBoneLODDistMult", 1000);

// @f4 0x142b7a250
// src: PC_PDB_2019 0x1429ead60: iCombatCurrentTargetBonus. One definition, two functions: its dynamic initializer 0x1429ead60 and its atexit
// destructor 0x142b7a250.
SettingT<GameSettingCollection> iCombatCurrentTargetBonus("iCurrentTargetBonus", 50);

// @f4 0x142b7a290
// src: PC_PDB_2019 0x1429eadc0: iCrimeAlarmLowRecDistance. One definition, two functions: its dynamic initializer 0x1429eadc0 and its atexit
// destructor 0x142b7a290.
SettingT<GameSettingCollection> iCrimeAlarmLowRecDistance("iCrimeAlarmLowRecDistance", 2000);

// @f4 0x142b7a2d0
// src: PC_PDB_2019 0x1429eae20: iCrimeAlarmRecDistance. One definition, two functions: its dynamic initializer 0x1429eae20 and its atexit
// destructor 0x142b7a2d0.
SettingT<GameSettingCollection> iCrimeAlarmRecDistance("iCrimeAlarmRecDistance", 4000);

// @f4 0x142b7a310
// src: PC_PDB_2019 0x1429eae80: iCrimeCommentNumber. One definition, two functions: its dynamic initializer 0x1429eae80 and its atexit
// destructor 0x142b7a310.
SettingT<GameSettingCollection> iCrimeCommentNumber("iCrimeCommentNumber", 2);

// @f4 0x142b7a350
// src: PC_PDB_2019 0x1429eaee0: iCrimeEnemyCoolDownTimer. One definition, two functions: its dynamic initializer 0x1429eaee0 and its atexit
// destructor 0x142b7a350.
SettingT<GameSettingCollection> iCrimeEnemyCoolDownTimer("iCrimeEnemyCoolDownTimer", 24);

// @f4 0x142b7a390
// src: PC_PDB_2019 0x1429eaf40: iCrimeFavorBaseValue. One definition, two functions: its dynamic initializer 0x1429eaf40 and its atexit
// destructor 0x142b7a390.
SettingT<GameSettingCollection> iCrimeFavorBaseValue("iCrimeFavorBaseValue", 0);

// @f4 0x142b7a3d0
// src: PC_PDB_2019 0x1429eafa0: iCrimeRegardBaseValue. One definition, two functions: its dynamic initializer 0x1429eafa0 and its atexit
// destructor 0x142b7a3d0.
SettingT<GameSettingCollection> iCrimeRegardBaseValue("iCrimeRegardBaseValue", 0);

// @f4 0x142b7a410
// src: PC_PDB_2019 0x1429eb000: iCrimeStealDontCareValue. One definition, two functions: its dynamic initializer 0x1429eb000 and its atexit
// destructor 0x142b7a410.
SettingT<GameSettingCollection> iCrimeStealDontCareValue("iCrimeStealDontCareValue", 3);

// @f4 0x142b7a450
// src: PC_PDB_2019 0x1429eb060: iDetectEventLightLevelExterior. One definition, two functions: its dynamic initializer 0x1429eb060 and its atexit
// destructor 0x142b7a450.
SettingT<GameSettingCollection> iDetectEventLightLevelExterior("iDetectEventLightLevelExterior", 100);

// @f4 0x142b7a490
// src: PC_PDB_2019 0x1429eb0c0: iDetectEventLightLevelInterior. One definition, two functions: its dynamic initializer 0x1429eb0c0 and its atexit
// destructor 0x142b7a490.
SettingT<GameSettingCollection> iDetectEventLightLevelInterior("iDetectEventLightLevelInterior", 100);

// @f4 0x142b7a4d0
// src: PC_PDB_2019 0x1429eb120: iDetectionObjectVisibilityMax. One definition, two functions: its dynamic initializer 0x1429eb120 and its atexit
// destructor 0x142b7a4d0.
SettingT<GameSettingCollection> iDetectionObjectVisibilityMax("iDetectionObjectVisibilityMax", 3);

// @f4 0x142b7a510
// src: PC_PDB_2019 0x1429eb180: iDispKaramMax. One definition, two functions: its dynamic initializer 0x1429eb180 and its atexit
// destructor 0x142b7a510.
SettingT<GameSettingCollection> iDispKaramMax("iDispKaramMax", 20);

// @f4 0x142b7a550
// src: PC_PDB_2019 0x1429eb1e0: iDistancetoAttackedTarget. One definition, two functions: its dynamic initializer 0x1429eb1e0 and its atexit
// destructor 0x142b7a550.
SettingT<GameSettingCollection> iDistancetoAttackedTarget("iDistancetoAttackedTarget", 384);

// @f4 0x142b7a590
// src: PC_PDB_2019 0x1429eb240: iFavorAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429eb240 and its atexit
// destructor 0x142b7a590.
SettingT<GameSettingCollection> iFavorAcquaintanceValue("iFavorAcquaintanceValue", 0);

// @f4 0x142b7a5d0
// src: PC_PDB_2019 0x1429eb2a0: iFavorAllyValue. One definition, two functions: its dynamic initializer 0x1429eb2a0 and its atexit
// destructor 0x142b7a5d0.
SettingT<GameSettingCollection> iFavorAllyValue("iFavorAllyValue", 300);

// @f4 0x142b7a610
// src: PC_PDB_2019 0x1429eb300: iFavorArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429eb300 and its atexit
// destructor 0x142b7a610.
SettingT<GameSettingCollection> iFavorArchnemesisValue("iFavorArchnemesisValue", 0);

// @f4 0x142b7a650
// src: PC_PDB_2019 0x1429eb360: iFavorConfidantValue. One definition, two functions: its dynamic initializer 0x1429eb360 and its atexit
// destructor 0x142b7a650.
SettingT<GameSettingCollection> iFavorConfidantValue("iFavorConfidantValue", 200);

// @f4 0x142b7a690
// src: PC_PDB_2019 0x1429eb3c0: iFavorEnemyValue. One definition, two functions: its dynamic initializer 0x1429eb3c0 and its atexit
// destructor 0x142b7a690.
SettingT<GameSettingCollection> iFavorEnemyValue("iFavorEnemyValue", 0);

// @f4 0x142b7a6d0
// src: PC_PDB_2019 0x1429eb420: iFavorFoeValue. One definition, two functions: its dynamic initializer 0x1429eb420 and its atexit
// destructor 0x142b7a6d0.
SettingT<GameSettingCollection> iFavorFoeValue("iFavorFoeValue", 0);

// @f4 0x142b7a710
// src: PC_PDB_2019 0x1429eb480: iFavorFriendValue. One definition, two functions: its dynamic initializer 0x1429eb480 and its atexit
// destructor 0x142b7a710.
SettingT<GameSettingCollection> iFavorFriendValue("iFavorFriendValue", 100);

// @f4 0x142b7a750
// src: PC_PDB_2019 0x1429eb4e0: iFavorLoverValue. One definition, two functions: its dynamic initializer 0x1429eb4e0 and its atexit
// destructor 0x142b7a750.
SettingT<GameSettingCollection> iFavorLoverValue("iFavorLoverValue", 400);

// @f4 0x142b7a790
// src: PC_PDB_2019 0x1429eb540: iFavorPointsRestore. One definition, two functions: its dynamic initializer 0x1429eb540 and its atexit
// destructor 0x142b7a790.
SettingT<GameSettingCollection> iFavorPointsRestore("iFavorPointsRestore", 4);

// @f4 0x142b7a7d0
// src: PC_PDB_2019 0x1429eb5a0: iFavorRivalValue. One definition, two functions: its dynamic initializer 0x1429eb5a0 and its atexit
// destructor 0x142b7a7d0.
SettingT<GameSettingCollection> iFavorRivalValue("iFavorRivalValue", 0);

// @f4 0x142b7a810
// src: PC_PDB_2019 0x1429eb600: iFriendHitCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb600 and its atexit
// destructor 0x142b7a810.
SettingT<GameSettingCollection> iFriendHitCombatAllowed("iFriendHitCombatAllowed", 3);

// @f4 0x142b7a850
// src: PC_PDB_2019 0x1429eb660: iFriendHitNonCombatAllowed. One definition, two functions: its dynamic initializer 0x1429eb660 and its atexit
// destructor 0x142b7a850.
SettingT<GameSettingCollection> iFriendHitNonCombatAllowed("iFriendHitNonCombatAllowed", 0);

// @f4 0x142b7a890
// src: PC_PDB_2019 0x1429eb6c0: iGuardWarnings. One definition, two functions: its dynamic initializer 0x1429eb6c0 and its atexit
// destructor 0x142b7a890.
SettingT<GameSettingCollection> iGuardWarnings("iGuardWarnings", 2);

// @f4 0x142b7a8d0
// src: PC_PDB_2019 0x1429eb720: iKarmaMax. One definition, two functions: its dynamic initializer 0x1429eb720 and its atexit
// destructor 0x142b7a8d0.
SettingT<GameSettingCollection> iKarmaMax("iKarmaMax", 1000);

// @f4 0x142b7a910
// src: PC_PDB_2019 0x1429eb780: iKarmaMin. One definition, two functions: its dynamic initializer 0x1429eb780 and its atexit
// destructor 0x142b7a910.
SettingT<GameSettingCollection> iKarmaMin("iKarmaMin", -1000);

// @f4 0x142b7a950
// src: PC_PDB_2019 0x1429eb7e0: iLightLevelExteriorMod. One definition, two functions: its dynamic initializer 0x1429eb7e0 and its atexit
// destructor 0x142b7a950.
SettingT<GameSettingCollection> iLightLevelExteriorMod("iLightLevelExteriorMod", 0);

// @f4 0x142b7a990
// src: PC_PDB_2019 0x1429eb840: iLightLevelInteriorMod. One definition, two functions: its dynamic initializer 0x1429eb840 and its atexit
// destructor 0x142b7a990.
SettingT<GameSettingCollection> iLightLevelInteriorMod("iLightLevelInteriorMod", 50);

// @f4 0x142b7a9d0
// src: PC_PDB_2019 0x1429eb8a0: iLightLevelMax. One definition, two functions: its dynamic initializer 0x1429eb8a0 and its atexit
// destructor 0x142b7a9d0.
SettingT<GameSettingCollection> iLightLevelMax("iLightLevelMax", 300);

// @f4 0x142b7aa10
// src: PC_PDB_2019 0x1429eb900: iMoodFaceValue. One definition, two functions: its dynamic initializer 0x1429eb900 and its atexit
// destructor 0x142b7aa10.
SettingT<GameSettingCollection> iMoodFaceValue("iMoodFaceValue", 50);

// @f4 0x142b7aa50
// src: PC_PDB_2019 0x1429eb960: iNumberActorsAllowedToFollowPlayer. One definition, two functions: its dynamic initializer 0x1429eb960 and its atexit
// destructor 0x142b7aa50.
SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer("iNumberActorsAllowedToFollowPlayer", 6);

// @f4 0x142b7aa90
// src: PC_PDB_2019 0x1429eb9c0: iNumberActorsInCombatPlayer. One definition, two functions: its dynamic initializer 0x1429eb9c0 and its atexit
// destructor 0x142b7aa90.
SettingT<GameSettingCollection> iNumberActorsInCombatPlayer("iNumberActorsInCombatPlayer", 20);

// @f4 0x142b7aad0
// src: PC_PDB_2019 0x1429eba20: iNumberGuardsCrimeResponse. One definition, two functions: its dynamic initializer 0x1429eba20 and its atexit
// destructor 0x142b7aad0.
SettingT<GameSettingCollection> iNumberGuardsCrimeResponse("iNumberGuardsCrimeResponse", 4);

// @f4 0x142b7ab10
// src: PC_PDB_2019 0x1429eba80: iPickPocketWarnings. One definition, two functions: its dynamic initializer 0x1429eba80 and its atexit
// destructor 0x142b7ab10.
SettingT<GameSettingCollection> iPickPocketWarnings("iPickPocketWarnings", 2);

// @f4 0x142b7ab50
// src: PC_PDB_2019 0x1429ebae0: iRelationshipAcquaintanceValue. One definition, two functions: its dynamic initializer 0x1429ebae0 and its atexit
// destructor 0x142b7ab50.
SettingT<GameSettingCollection> iRelationshipAcquaintanceValue("iRelationshipAcquaintanceValue", 0);

// @f4 0x142b7ab90
// src: PC_PDB_2019 0x1429ebb40: iRelationshipAllyValue. One definition, two functions: its dynamic initializer 0x1429ebb40 and its atexit
// destructor 0x142b7ab90.
SettingT<GameSettingCollection> iRelationshipAllyValue("iRelationshipAllyValue", 300);

// @f4 0x142b7abd0
// src: PC_PDB_2019 0x1429ebba0: iRelationshipArchnemesisValue. One definition, two functions: its dynamic initializer 0x1429ebba0 and its atexit
// destructor 0x142b7abd0.
SettingT<GameSettingCollection> iRelationshipArchnemesisValue("iRelationshipArchnemesisValue", -400);

// @f4 0x142b7ac10
// src: PC_PDB_2019 0x1429ebc00: iRelationshipConfidantValue. One definition, two functions: its dynamic initializer 0x1429ebc00 and its atexit
// destructor 0x142b7ac10.
SettingT<GameSettingCollection> iRelationshipConfidantValue("iRelationshipConfidantValue", 200);

// @f4 0x142b7ac50
// src: PC_PDB_2019 0x1429ebc60: iRelationshipEnemyValue. One definition, two functions: its dynamic initializer 0x1429ebc60 and its atexit
// destructor 0x142b7ac50.
SettingT<GameSettingCollection> iRelationshipEnemyValue("iRelationshipEnemyValue", -300);

// @f4 0x142b7ac90
// src: PC_PDB_2019 0x1429ebcc0: iRelationshipFoeValue. One definition, two functions: its dynamic initializer 0x1429ebcc0 and its atexit
// destructor 0x142b7ac90.
SettingT<GameSettingCollection> iRelationshipFoeValue("iRelationshipFoeValue", -200);

// @f4 0x142b7acd0
// src: PC_PDB_2019 0x1429ebd20: iRelationshipFriendValue. One definition, two functions: its dynamic initializer 0x1429ebd20 and its atexit
// destructor 0x142b7acd0.
SettingT<GameSettingCollection> iRelationshipFriendValue("iRelationshipFriendValue", 100);

// @f4 0x142b7ad10
// src: PC_PDB_2019 0x1429ebd80: iRelationshipLoverValue. One definition, two functions: its dynamic initializer 0x1429ebd80 and its atexit
// destructor 0x142b7ad10.
SettingT<GameSettingCollection> iRelationshipLoverValue("iRelationshipLoverValue", 400);

// @f4 0x142b7ad50
// src: PC_PDB_2019 0x1429ebde0: iRelationshipRivalValue. One definition, two functions: its dynamic initializer 0x1429ebde0 and its atexit
// destructor 0x142b7ad50.
SettingT<GameSettingCollection> iRelationshipRivalValue("iRelationshipRivalValue", -100);

// @f4 0x142b7ad90
// src: PC_PDB_2019 0x1429ebe40: iSecondsToSleepPerUpdate. One definition, two functions: its dynamic initializer 0x1429ebe40 and its atexit
// destructor 0x142b7ad90.
SettingT<GameSettingCollection> iSecondsToSleepPerUpdate("iSecondsToSleepPerUpdate", 900);

// @f4 0x142b7add0
// src: PC_PDB_2019 0x1429ebea0: iSkillPointsTagSkillMult. One definition, two functions: its dynamic initializer 0x1429ebea0 and its atexit
// destructor 0x142b7add0.
SettingT<GameSettingCollection> iSkillPointsTagSkillMult("iSkillPointsTagSkillMult", 1);

// @f4 0x142b7ae10
// src: PC_PDB_2019 0x1429ebf00: iSneakSkillUseDistance. One definition, two functions: its dynamic initializer 0x1429ebf00 and its atexit
// destructor 0x142b7ae10.
SettingT<GameSettingCollection> iSneakSkillUseDistance("iSneakSkillUseDistance", 1000);

// @f4 0x142b7ae50
// src: PC_PDB_2019 0x1429ebf60: iSoundLevelLoud. One definition, two functions: its dynamic initializer 0x1429ebf60 and its atexit
// destructor 0x142b7ae50.
SettingT<GameSettingCollection> iSoundLevelLoud("iSoundLevelLoud", 100);

// @f4 0x142b7ae90
// src: PC_PDB_2019 0x1429ebfc0: iSoundLevelNormal. One definition, two functions: its dynamic initializer 0x1429ebfc0 and its atexit
// destructor 0x142b7ae90.
SettingT<GameSettingCollection> iSoundLevelNormal("iSoundLevelNormal", 50);

// @f4 0x142b7aed0
// src: PC_PDB_2019 0x1429ec020: iSoundLevelQuiet. One definition, two functions: its dynamic initializer 0x1429ec020 and its atexit
// destructor 0x142b7aed0.
SettingT<GameSettingCollection> iSoundLevelQuiet("iSoundLevelQuiet", 25);

// @f4 0x142b7af10
// src: PC_PDB_2019 0x1429ec080: iSoundLevelSilent. One definition, two functions: its dynamic initializer 0x1429ec080 and its atexit
// destructor 0x142b7af10.
SettingT<GameSettingCollection> iSoundLevelSilent("iSoundLevelSilent", 10);

// @f4 0x142b7af50
// src: PC_PDB_2019 0x1429ec0e0: iSoundLevelVeryLoud. One definition, two functions: its dynamic initializer 0x1429ec0e0 and its atexit
// destructor 0x142b7af50.
SettingT<GameSettingCollection> iSoundLevelVeryLoud("iSoundLevelVeryLoud", 200);

// @f4 0x142b7af90
// src: PC_PDB_2019 0x1429ec140: iStealWarnings. One definition, two functions: its dynamic initializer 0x1429ec140 and its atexit
// destructor 0x142b7af90.
SettingT<GameSettingCollection> iStealWarnings("iStealWarnings", 2);

// @f4 0x142b7afd0
// src: PC_PDB_2019 0x1429ec1a0: iTrespassWarnings. One definition, two functions: its dynamic initializer 0x1429ec1a0 and its atexit
// destructor 0x142b7afd0.
SettingT<GameSettingCollection> iTrespassWarnings("iTrespassWarnings", 2);

// @f4 0x142b7b010
// src: PC_PDB_2019 0x1429ec200: iVoicePointsDefault. One definition, two functions: its dynamic initializer 0x1429ec200 and its atexit
// destructor 0x142b7b010.
SettingT<GameSettingCollection> iVoicePointsDefault("iVoicePointsDefault", 50);
