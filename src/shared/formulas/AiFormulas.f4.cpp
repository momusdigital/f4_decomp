// Functions of shared/formulas/AiFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b73650
// src: PC_PDB_2019 0x1429df120: fAISocialchanceForConversationInterior. One definition, two functions: its dynamic initializer 0x1429df120 and its atexit
// destructor 0x142b73650.
SettingT<GameSettingCollection> fAISocialchanceForConversationInterior("fAISocialchanceForConversationInterior", 25.0f);

// @f4 0x142b73690
// src: PC_PDB_2019 0x1429df190: fAISpectatorCommentTimer. One definition, two functions: its dynamic initializer 0x1429df190 and its atexit
// destructor 0x142b73690.
SettingT<GameSettingCollection> fAISpectatorCommentTimer("fAISpectatorCommentTimer", 20.0f);

// @f4 0x142b736d0
// src: PC_PDB_2019 0x1429df200: fAISpectatorRememberThreatTimer. One definition, two functions: its dynamic initializer 0x1429df200 and its atexit
// destructor 0x142b736d0.
SettingT<GameSettingCollection> fAISpectatorRememberThreatTimer("fAISpectatorRememberThreatTimer", 20.0f);

// @f4 0x142b73710
// src: PC_PDB_2019 0x1429df270: fAISpectatorShutdownDistance. One definition, two functions: its dynamic initializer 0x1429df270 and its atexit
// destructor 0x142b73710.
SettingT<GameSettingCollection> fAISpectatorShutdownDistance("fAISpectatorShutdownDistance", 1000.0f);

// @f4 0x142b73750
// src: PC_PDB_2019 0x1429df2e0: fAISpectatorThreatDistExplosion. One definition, two functions: its dynamic initializer 0x1429df2e0 and its atexit
// destructor 0x142b73750.
SettingT<GameSettingCollection> fAISpectatorThreatDistExplosion("fAISpectatorThreatDistExplosion", 512.0f);

// @f4 0x142b73790
// src: PC_PDB_2019 0x1429df350: fAISpectatorThreatDistMelee. One definition, two functions: its dynamic initializer 0x1429df350 and its atexit
// destructor 0x142b73790.
SettingT<GameSettingCollection> fAISpectatorThreatDistMelee("fAISpectatorThreatDistMelee", 512.0f);

// @f4 0x142b737d0
// src: PC_PDB_2019 0x1429df3c0: fAISpectatorThreatDistMine. One definition, two functions: its dynamic initializer 0x1429df3c0 and its atexit
// destructor 0x142b737d0.
SettingT<GameSettingCollection> fAISpectatorThreatDistMine("fAISpectatorThreatDistMine", 256.0f);

// @f4 0x142b73810
// src: PC_PDB_2019 0x1429df430: fAISpectatorThreatDistRanged. One definition, two functions: its dynamic initializer 0x1429df430 and its atexit
// destructor 0x142b73810.
SettingT<GameSettingCollection> fAISpectatorThreatDistRanged("fAISpectatorThreatDistRanged", 256.0f);

// @f4 0x142b73850
// src: PC_PDB_2019 0x1429df4a0: fAISpeechChallengeRewardDelay. One definition, two functions: its dynamic initializer 0x1429df4a0 and its atexit
// destructor 0x142b73850.
SettingT<GameSettingCollection> fAISpeechChallengeRewardDelay("fAISpeechChallengeRewardDelay", 1.0f);

// @f4 0x142b73890
// src: PC_PDB_2019 0x1429df510: fAIStayAwayHysteresis. One definition, two functions: its dynamic initializer 0x1429df510 and its atexit
// destructor 0x142b73890.
SettingT<GameSettingCollection> fAIStayAwayHysteresis("fAIStayAwayHysteresis", 25.0f);

// @f4 0x142b738d0
// src: PC_PDB_2019 0x1429df580: fAIStayonScriptHeadtrack. One definition, two functions: its dynamic initializer 0x1429df580 and its atexit
// destructor 0x142b738d0.
SettingT<GameSettingCollection> fAIStayonScriptHeadtrack("fAIStayonScriptHeadtrack", 20.0f);

// @f4 0x142b73910
// src: PC_PDB_2019 0x1429df5f0: fAISwitchHeadtrackTargetTimerMax. One definition, two functions: its dynamic initializer 0x1429df5f0 and its atexit
// destructor 0x142b73910.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMax("fAISwitchHeadtrackTargetTimerMax", 10.0f);

// @f4 0x142b73950
// src: PC_PDB_2019 0x1429df660: fAISwitchHeadtrackTargetTimerMin. One definition, two functions: its dynamic initializer 0x1429df660 and its atexit
// destructor 0x142b73950.
SettingT<GameSettingCollection> fAISwitchHeadtrackTargetTimerMin("fAISwitchHeadtrackTargetTimerMin", 2.0f);

// @f4 0x142b73990
// src: PC_PDB_2019 0x1429df6d0: fAITeammateKeepWeaponDrawnAfterCombatTimer. One definition, two functions: its dynamic initializer 0x1429df6d0 and its atexit
// destructor 0x142b73990.
SettingT<GameSettingCollection> fAITeammateKeepWeaponDrawnAfterCombatTimer("fAITeammateKeepWeaponDrawnAfterCombatTimer", 20.0f);

// @f4 0x142b739d0
// src: PC_PDB_2019 0x1429df740: fAITrespassWarningTimer. One definition, two functions: its dynamic initializer 0x1429df740 and its atexit
// destructor 0x142b739d0.
SettingT<GameSettingCollection> fAITrespassWarningTimer("fAITrespassWarningTimer", 10.0f);

// @f4 0x142b73a10
// src: PC_PDB_2019 0x1429df7b0: fAIUseMagicToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df7b0 and its atexit
// destructor 0x142b73a10.
SettingT<GameSettingCollection> fAIUseMagicToleranceDegrees("fAIUseMagicToleranceDegrees", 5.0f);

// @f4 0x142b73a50
// src: PC_PDB_2019 0x1429df820: fAIUseWeaponAnimationTimeoutSeconds. One definition, two functions: its dynamic initializer 0x1429df820 and its atexit
// destructor 0x142b73a50.
SettingT<GameSettingCollection> fAIUseWeaponAnimationTimeoutSeconds("fAIUseWeaponAnimationTimeoutSeconds", 10.0f);

// @f4 0x142b73a90
// src: PC_PDB_2019 0x1429df890: fAIUseWeaponDistance. One definition, two functions: its dynamic initializer 0x1429df890 and its atexit
// destructor 0x142b73a90.
SettingT<GameSettingCollection> fAIUseWeaponDistance("fAIUseWeaponDistance", 5000.0f);

// @f4 0x142b73ad0
// src: PC_PDB_2019 0x1429df900: fAIUseWeaponToleranceDegrees. One definition, two functions: its dynamic initializer 0x1429df900 and its atexit
// destructor 0x142b73ad0.
SettingT<GameSettingCollection> fAIUseWeaponToleranceDegrees("fAIUseWeaponToleranceDegrees", 20.0f);

// @f4 0x142b73b10
// src: PC_PDB_2019 0x1429df970: fAIWaitingforScriptCallback. One definition, two functions: its dynamic initializer 0x1429df970 and its atexit
// destructor 0x142b73b10.
SettingT<GameSettingCollection> fAIWaitingforScriptCallback("fAIWaitingforScriptCallback", 5.0f);

// @f4 0x142b73b50
// src: PC_PDB_2019 0x1429df9e0: fAIWalkAwayTimerForConversation. One definition, two functions: its dynamic initializer 0x1429df9e0 and its atexit
// destructor 0x142b73b50.
SettingT<GameSettingCollection> fAIWalkAwayTimerForConversation("fAIWalkAwayTimerForConversation", 2.0f);

// @f4 0x142b73b90
// src: PC_PDB_2019 0x1429dfa50: fAIWanderDefaultMinDist. One definition, two functions: its dynamic initializer 0x1429dfa50 and its atexit
// destructor 0x142b73b90.
SettingT<GameSettingCollection> fAIWanderDefaultMinDist("fAIWanderDefaultMinDist", 200.0f);

// @f4 0x142b73bd0
// src: PC_PDB_2019 0x1429dfac0: fAItalktoNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfac0 and its atexit
// destructor 0x142b73bd0.
SettingT<GameSettingCollection> fAItalktoNPCtimer("fAItalktoNPCtimer", 60.0f);

// @f4 0x142b73c10
// src: PC_PDB_2019 0x1429dfb30: fAItalktosameNPCtimer. One definition, two functions: its dynamic initializer 0x1429dfb30 and its atexit
// destructor 0x142b73c10.
SettingT<GameSettingCollection> fAItalktosameNPCtimer("fAItalktosameNPCtimer", 120.0f);

// @f4 0x142b73c50
// src: PC_PDB_2019 0x1429dfba0: fAVDActionPointsBase. One definition, two functions: its dynamic initializer 0x1429dfba0 and its atexit
// destructor 0x142b73c50.
SettingT<GameSettingCollection> fAVDActionPointsBase("fAVDActionPointsBase", 65.0f);

// @f4 0x142b73c90
// src: PC_PDB_2019 0x1429dfc10: fAVDActionPointsMult. One definition, two functions: its dynamic initializer 0x1429dfc10 and its atexit
// destructor 0x142b73c90.
SettingT<GameSettingCollection> fAVDActionPointsMult("fAVDActionPointsMult", 2.0f);

// @f4 0x142b73cd0
// src: PC_PDB_2019 0x1429dfc80: fAVDCarryWeightBase. One definition, two functions: its dynamic initializer 0x1429dfc80 and its atexit
// destructor 0x142b73cd0.
SettingT<GameSettingCollection> fAVDCarryWeightBase("fAVDCarryWeightBase", 150.0f);

// @f4 0x142b73d10
// src: PC_PDB_2019 0x1429dfcf0: fAVDCarryWeightMult. One definition, two functions: its dynamic initializer 0x1429dfcf0 and its atexit
// destructor 0x142b73d10.
SettingT<GameSettingCollection> fAVDCarryWeightMult("fAVDCarryWeightMult", 25.0f);

// @f4 0x142b73d50
// src: PC_PDB_2019 0x1429dfd60: fAVDCharismaBaseEasy. One definition, two functions: its dynamic initializer 0x1429dfd60 and its atexit
// destructor 0x142b73d50.
SettingT<GameSettingCollection> fAVDCharismaBaseEasy("fAVDCharismaBaseEasy", 50.0f);

// @f4 0x142b73d90
// src: PC_PDB_2019 0x1429dfdd0: fAVDCharismaBaseHard. One definition, two functions: its dynamic initializer 0x1429dfdd0 and its atexit
// destructor 0x142b73d90.
SettingT<GameSettingCollection> fAVDCharismaBaseHard("fAVDCharismaBaseHard", 0.0f);

// @f4 0x142b73dd0
// src: PC_PDB_2019 0x1429dfe40: fAVDCharismaBaseMedium. One definition, two functions: its dynamic initializer 0x1429dfe40 and its atexit
// destructor 0x142b73dd0.
SettingT<GameSettingCollection> fAVDCharismaBaseMedium("fAVDCharismaBaseMedium", 25.0f);

// @f4 0x142b73e10
// src: PC_PDB_2019 0x1429dfeb0: fAVDCharismaMax. One definition, two functions: its dynamic initializer 0x1429dfeb0 and its atexit
// destructor 0x142b73e10.
SettingT<GameSettingCollection> fAVDCharismaMax("fAVDCharismaMax", 95.0f);

// @f4 0x142b73e50
// src: PC_PDB_2019 0x1429dff20: fAVDCharismaMin. One definition, two functions: its dynamic initializer 0x1429dff20 and its atexit
// destructor 0x142b73e50.
SettingT<GameSettingCollection> fAVDCharismaMin("fAVDCharismaMin", 5.0f);

// @f4 0x142b73e90
// src: PC_PDB_2019 0x1429dff90: fAVDCharismaMultEasy. One definition, two functions: its dynamic initializer 0x1429dff90 and its atexit
// destructor 0x142b73e90.
SettingT<GameSettingCollection> fAVDCharismaMultEasy("fAVDCharismaMultEasy", 5.0f);

// @f4 0x142b73ed0
// src: PC_PDB_2019 0x1429e0000: fAVDCharismaMultHard. One definition, two functions: its dynamic initializer 0x1429e0000 and its atexit
// destructor 0x142b73ed0.
SettingT<GameSettingCollection> fAVDCharismaMultHard("fAVDCharismaMultHard", 3.0f);

// @f4 0x142b73f10
// src: PC_PDB_2019 0x1429e0070: fAVDCharismaMultMedium. One definition, two functions: its dynamic initializer 0x1429e0070 and its atexit
// destructor 0x142b73f10.
SettingT<GameSettingCollection> fAVDCharismaMultMedium("fAVDCharismaMultMedium", 4.0f);

// @f4 0x142b73f50
// src: PC_PDB_2019 0x1429e00e0: fAVDCharismaXPEasy. One definition, two functions: its dynamic initializer 0x1429e00e0 and its atexit
// destructor 0x142b73f50.
SettingT<GameSettingCollection> fAVDCharismaXPEasy("fAVDCharismaXPEasy", 5.0f);

// @f4 0x142b73f90
// src: PC_PDB_2019 0x1429e0150: fAVDCharismaXPHard. One definition, two functions: its dynamic initializer 0x1429e0150 and its atexit
// destructor 0x142b73f90.
SettingT<GameSettingCollection> fAVDCharismaXPHard("fAVDCharismaXPHard", 15.0f);

// @f4 0x142b73fd0
// src: PC_PDB_2019 0x1429e01c0: fAVDCharismaXPMedium. One definition, two functions: its dynamic initializer 0x1429e01c0 and its atexit
// destructor 0x142b73fd0.
SettingT<GameSettingCollection> fAVDCharismaXPMedium("fAVDCharismaXPMedium", 10.0f);

// @f4 0x142b74010
// src: PC_PDB_2019 0x1429e0230: fAVDHealthStartEndMult. One definition, two functions: its dynamic initializer 0x1429e0230 and its atexit
// destructor 0x142b74010.
SettingT<GameSettingCollection> fAVDHealthStartEndMult("fAVDHealthStartEndMult", 10.0f);

// @f4 0x142b74050
// src: PC_PDB_2019 0x1429e02a0: fAVDMeleeDamageMult. One definition, two functions: its dynamic initializer 0x1429e02a0 and its atexit
// destructor 0x142b74050.
SettingT<GameSettingCollection> fAVDMeleeDamageMult("fAVDMeleeDamageMult", 0.01f);

// @f4 0x142b74090
// src: PC_PDB_2019 0x1429e0310: fAVDUnarmedDamageMult. One definition, two functions: its dynamic initializer 0x1429e0310 and its atexit
// destructor 0x142b74090.
SettingT<GameSettingCollection> fAVDUnarmedDamageMult("fAVDUnarmedDamageMult", 0.5f);

// @f4 0x142b740d0
// src: PC_PDB_2019 0x1429e0380: fActionPointsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e0380 and its atexit
// destructor 0x142b740d0.
SettingT<GameSettingCollection> fActionPointsRegenDelayMax("fActionPointsRegenDelayMax", 5.0f);

// @f4 0x142b74110
// src: PC_PDB_2019 0x1429e03f0: fActorAlertSoundTimer. One definition, two functions: its dynamic initializer 0x1429e03f0 and its atexit
// destructor 0x142b74110.
SettingT<GameSettingCollection> fActorAlertSoundTimer("fActorAlertSoundTimer", 2.0f);

// @f4 0x142b74150
// src: PC_PDB_2019 0x1429e0460: fActorAlphaFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e0460 and its atexit
// destructor 0x142b74150.
SettingT<GameSettingCollection> fActorAlphaFadeSeconds("fActorAlphaFadeSeconds", 1.0f);

// @f4 0x142b74190
// src: PC_PDB_2019 0x1429e04d0: fActorDefaultTurningSpeed. One definition, two functions: its dynamic initializer 0x1429e04d0 and its atexit
// destructor 0x142b74190.
SettingT<GameSettingCollection> fActorDefaultTurningSpeed("fActorDefaultTurningSpeed", 6.2831855f);

// @f4 0x142b741d0
// src: PC_PDB_2019 0x1429e0540: fActorLookingHeightMult. One definition, two functions: its dynamic initializer 0x1429e0540 and its atexit
// destructor 0x142b741d0.
SettingT<GameSettingCollection> fActorLookingHeightMult("fActorLookingHeightMult", 0.75f);

// @f4 0x142b74210
// src: PC_PDB_2019 0x1429e05b0: fActorTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e05b0 and its atexit
// destructor 0x142b74210.
SettingT<GameSettingCollection> fActorTeleportFadeSeconds("fActorTeleportFadeSeconds", 0.5f);

// @f4 0x142b74250
// src: PC_PDB_2019 0x1429e0620: fAggroRadiusViolatedAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0620 and its atexit
// destructor 0x142b74250.
SettingT<GameSettingCollection> fAggroRadiusViolatedAttackRadiusMult("fAggroRadiusViolatedAttackRadiusMult", 0.67f);

// @f4 0x142b74290
// src: PC_PDB_2019 0x1429e0690: fAggroRadiusViolatedCheckProjectileDistance. One definition, two functions: its dynamic initializer 0x1429e0690 and its atexit
// destructor 0x142b74290.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileDistance("fAggroRadiusViolatedCheckProjectileDistance", 384.0f);

// @f4 0x142b742d0
// src: PC_PDB_2019 0x1429e0700: fAggroRadiusViolatedCheckProjectileTime. One definition, two functions: its dynamic initializer 0x1429e0700 and its atexit
// destructor 0x142b742d0.
SettingT<GameSettingCollection> fAggroRadiusViolatedCheckProjectileTime("fAggroRadiusViolatedCheckProjectileTime", 0.1f);

// @f4 0x142b74310
// src: PC_PDB_2019 0x1429e0770: fAggroRadiusViolatedWarnAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e0770 and its atexit
// destructor 0x142b74310.
SettingT<GameSettingCollection> fAggroRadiusViolatedWarnAttackRadiusMult("fAggroRadiusViolatedWarnAttackRadiusMult", 0.33f);

// @f4 0x142b74350
// src: PC_PDB_2019 0x1429e07e0: fAiAcquireKillBase. One definition, two functions: its dynamic initializer 0x1429e07e0 and its atexit
// destructor 0x142b74350.
SettingT<GameSettingCollection> fAiAcquireKillBase("fAiAcquireKillBase", 50.0f);

// @f4 0x142b74390
// src: PC_PDB_2019 0x1429e0850: fAiAcquireKillMult. One definition, two functions: its dynamic initializer 0x1429e0850 and its atexit
// destructor 0x142b74390.
SettingT<GameSettingCollection> fAiAcquireKillMult("fAiAcquireKillMult", -1.0f);

// @f4 0x142b743d0
// src: PC_PDB_2019 0x1429e08c0: fAiAcquirePickBase. One definition, two functions: its dynamic initializer 0x1429e08c0 and its atexit
// destructor 0x142b743d0.
SettingT<GameSettingCollection> fAiAcquirePickBase("fAiAcquirePickBase", 0.0f);

// @f4 0x142b74410
// src: PC_PDB_2019 0x1429e0930: fAiAcquirePickMult. One definition, two functions: its dynamic initializer 0x1429e0930 and its atexit
// destructor 0x142b74410.
SettingT<GameSettingCollection> fAiAcquirePickMult("fAiAcquirePickMult", -1.0f);

// @f4 0x142b74450
// src: PC_PDB_2019 0x1429e09a0: fAiAcquireStealBase. One definition, two functions: its dynamic initializer 0x1429e09a0 and its atexit
// destructor 0x142b74450.
SettingT<GameSettingCollection> fAiAcquireStealBase("fAiAcquireStealBase", 0.0f);

// @f4 0x142b74490
// src: PC_PDB_2019 0x1429e0a10: fAiAcquireStealMult. One definition, two functions: its dynamic initializer 0x1429e0a10 and its atexit
// destructor 0x142b74490.
SettingT<GameSettingCollection> fAiAcquireStealMult("fAiAcquireStealMult", -1.0f);

// @f4 0x142b744d0
// src: PC_PDB_2019 0x1429e0a80: fAmbushOverRideRadiusforPlayerDetection. One definition, two functions: its dynamic initializer 0x1429e0a80 and its atexit
// destructor 0x142b744d0.
SettingT<GameSettingCollection> fAmbushOverRideRadiusforPlayerDetection("fAmbushOverRideRadiusforPlayerDetection", 1000.0f);

// @f4 0x142b74510
// src: PC_PDB_2019 0x1429e0af0: fAttractionObjectRememberOccluded. One definition, two functions: its dynamic initializer 0x1429e0af0 and its atexit
// destructor 0x142b74510.
SettingT<GameSettingCollection> fAttractionObjectRememberOccluded("fAttractionObjectRememberOccluded", 1.0f);

// @f4 0x142b74550
// src: PC_PDB_2019 0x1429e0b60: fAttractionObjectRememberVisible. One definition, two functions: its dynamic initializer 0x1429e0b60 and its atexit
// destructor 0x142b74550.
SettingT<GameSettingCollection> fAttractionObjectRememberVisible("fAttractionObjectRememberVisible", 10.0f);

// @f4 0x142b74590
// src: PC_PDB_2019 0x1429e0bd0: fAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e0bd0 and its atexit
// destructor 0x142b74590.
SettingT<GameSettingCollection> fAvoidPlayerDistance("fAvoidPlayerDistance", 100.0f);

// @f4 0x142b745d0
// src: PC_PDB_2019 0x1429e0c60: fBarterBuyMax. One definition, two functions: its dynamic initializer 0x1429e0c60 and its atexit
// destructor 0x142b745d0.
SettingT<GameSettingCollection> fBarterBuyMax("fBarterBuyMax", 1.05f);

// @f4 0x142b74610
// src: PC_PDB_2019 0x1429e0cd0: fBarterMax. One definition, two functions: its dynamic initializer 0x1429e0cd0 and its atexit
// destructor 0x142b74610.
SettingT<GameSettingCollection> fBarterMax("fBarterMax", 2.5f);

// @f4 0x142b74650
// src: PC_PDB_2019 0x1429e0d40: fBarterMin. One definition, two functions: its dynamic initializer 0x1429e0d40 and its atexit
// destructor 0x142b74650.
SettingT<GameSettingCollection> fBarterMin("fBarterMin", 1.5f);

// @f4 0x142b74690
// src: PC_PDB_2019 0x1429e0db0: fBarterSellMax. One definition, two functions: its dynamic initializer 0x1429e0db0 and its atexit
// destructor 0x142b74690.
SettingT<GameSettingCollection> fBarterSellMax("fBarterSellMax", 0.95f);

// @f4 0x142b746d0
// src: PC_PDB_2019 0x1429e0e20: fBigBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e0e20 and its atexit
// destructor 0x142b746d0.
SettingT<GameSettingCollection> fBigBumpSpeed("fBigBumpSpeed", 600.0f);

// @f4 0x142b74710
// src: PC_PDB_2019 0x1429e0e90: fBleedoutCheck. One definition, two functions: its dynamic initializer 0x1429e0e90 and its atexit
// destructor 0x142b74710.
SettingT<GameSettingCollection> fBleedoutCheck("fBleedoutCheck", 1.0f);

// @f4 0x142b74750
// src: PC_PDB_2019 0x1429e0f00: fBleedoutDefault. One definition, two functions: its dynamic initializer 0x1429e0f00 and its atexit
// destructor 0x142b74750.
SettingT<GameSettingCollection> fBleedoutDefault("fBleedoutDefault", 0.2f);

// @f4 0x142b74790
// src: PC_PDB_2019 0x1429e0f70: fBleedoutMin. One definition, two functions: its dynamic initializer 0x1429e0f70 and its atexit
// destructor 0x142b74790.
SettingT<GameSettingCollection> fBleedoutMin("fBleedoutMin", 5.0f);

// @f4 0x142b747d0
// src: PC_PDB_2019 0x1429e0fe0: fBleedoutRate. One definition, two functions: its dynamic initializer 0x1429e0fe0 and its atexit
// destructor 0x142b747d0.
SettingT<GameSettingCollection> fBleedoutRate("fBleedoutRate", 15.0f);

// @f4 0x142b74810
// src: PC_PDB_2019 0x1429e1050: fBleedoutRecover. One definition, two functions: its dynamic initializer 0x1429e1050 and its atexit
// destructor 0x142b74810.
SettingT<GameSettingCollection> fBleedoutRecover("fBleedoutRecover", 0.0f);

// @f4 0x142b74850
// src: PC_PDB_2019 0x1429e10c0: fBowHoldTimer. One definition, two functions: its dynamic initializer 0x1429e10c0 and its atexit
// destructor 0x142b74850.
SettingT<GameSettingCollection> fBowHoldTimer("fBowHoldTimer", 0.8f);

// @f4 0x142b74890
// src: PC_PDB_2019 0x1429e1130: fBribeCostCurve. One definition, two functions: its dynamic initializer 0x1429e1130 and its atexit
// destructor 0x142b74890.
SettingT<GameSettingCollection> fBribeCostCurve("fBribeCostCurve", 1.5f);

// @f4 0x142b748d0
// src: PC_PDB_2019 0x1429e11a0: fBribeMoralityMult. One definition, two functions: its dynamic initializer 0x1429e11a0 and its atexit
// destructor 0x142b748d0.
SettingT<GameSettingCollection> fBribeMoralityMult("fBribeMoralityMult", 1.0f);

// @f4 0x142b74910
// src: PC_PDB_2019 0x1429e1210: fBribeNPCLevelMult. One definition, two functions: its dynamic initializer 0x1429e1210 and its atexit
// destructor 0x142b74910.
SettingT<GameSettingCollection> fBribeNPCLevelMult("fBribeNPCLevelMult", 0.1f);

// @f4 0x142b74950
// src: PC_PDB_2019 0x1429e1280: fBribeScale. One definition, two functions: its dynamic initializer 0x1429e1280 and its atexit
// destructor 0x142b74950.
SettingT<GameSettingCollection> fBribeScale("fBribeScale", 1.0f);

// @f4 0x142b74990
// src: PC_PDB_2019 0x1429e12f0: fBribeSpeechcraftMult. One definition, two functions: its dynamic initializer 0x1429e12f0 and its atexit
// destructor 0x142b74990.
SettingT<GameSettingCollection> fBribeSpeechcraftMult("fBribeSpeechcraftMult", 0.03f);

// @f4 0x142b749d0
// src: PC_PDB_2019 0x1429e1360: fBumpReactionIdealMoveDist. One definition, two functions: its dynamic initializer 0x1429e1360 and its atexit
// destructor 0x142b749d0.
SettingT<GameSettingCollection> fBumpReactionIdealMoveDist("fBumpReactionIdealMoveDist", 150.0f);

// @f4 0x142b74a10
// src: PC_PDB_2019 0x1429e13d0: fBumpReactionMaxMoveDist. One definition, two functions: its dynamic initializer 0x1429e13d0 and its atexit
// destructor 0x142b74a10.
SettingT<GameSettingCollection> fBumpReactionMaxMoveDist("fBumpReactionMaxMoveDist", 500.0f);

// @f4 0x142b74a50
// src: PC_PDB_2019 0x1429e1440: fBumpReactionMinMoveDist. One definition, two functions: its dynamic initializer 0x1429e1440 and its atexit
// destructor 0x142b74a50.
SettingT<GameSettingCollection> fBumpReactionMinMoveDist("fBumpReactionMinMoveDist", 50.0f);

// @f4 0x142b74a90
// src: PC_PDB_2019 0x1429e14b0: fBumpReactionSmallDelayTime. One definition, two functions: its dynamic initializer 0x1429e14b0 and its atexit
// destructor 0x142b74a90.
SettingT<GameSettingCollection> fBumpReactionSmallDelayTime("fBumpReactionSmallDelayTime", 5.0f);

// @f4 0x142b74ad0
// src: PC_PDB_2019 0x1429e1520: fBumpReactionSmallWaitTimer. One definition, two functions: its dynamic initializer 0x1429e1520 and its atexit
// destructor 0x142b74ad0.
SettingT<GameSettingCollection> fBumpReactionSmallWaitTimer("fBumpReactionSmallWaitTimer", 5.0f);

// @f4 0x142b74b10
// src: PC_PDB_2019 0x1429e1590: fCheckDeadBodyTimer. One definition, two functions: its dynamic initializer 0x1429e1590 and its atexit
// destructor 0x142b74b10.
SettingT<GameSettingCollection> fCheckDeadBodyTimer("fCheckDeadBodyTimer", 20.0f);

// @f4 0x142b74b50
// src: PC_PDB_2019 0x1429e1600: fClosetoPlayerDistance. One definition, two functions: its dynamic initializer 0x1429e1600 and its atexit
// destructor 0x142b74b50.
SettingT<GameSettingCollection> fClosetoPlayerDistance("fClosetoPlayerDistance", 800.0f);

// @f4 0x142b74b90
// src: PC_PDB_2019 0x1429e1670: fCombatActionPointsRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1670 and its atexit
// destructor 0x142b74b90.
SettingT<GameSettingCollection> fCombatActionPointsRegenRateMult("fCombatActionPointsRegenRateMult", 0.75f);

// @f4 0x142b74bd0
// src: PC_PDB_2019 0x1429e16e0: fCombatAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e16e0 and its atexit
// destructor 0x142b74bd0.
SettingT<GameSettingCollection> fCombatAngleTolerance("fCombatAngleTolerance", 1.0f);

// @f4 0x142b74c10
// src: PC_PDB_2019 0x1429e1750: fCombatConditionRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e1750 and its atexit
// destructor 0x142b74c10.
SettingT<GameSettingCollection> fCombatConditionRegenRateMult("fCombatConditionRegenRateMult", 0.2f);

// @f4 0x142b74c50
// src: PC_PDB_2019 0x1429e17c0: fCombatHealthRegenRateMult. One definition, two functions: its dynamic initializer 0x1429e17c0 and its atexit
// destructor 0x142b74c50.
SettingT<GameSettingCollection> fCombatHealthRegenRateMult("fCombatHealthRegenRateMult", 0.75f);

// @f4 0x142b74c90
// src: PC_PDB_2019 0x1429e1830: fCombatRoundAmount. One definition, two functions: its dynamic initializer 0x1429e1830 and its atexit
// destructor 0x142b74c90.
SettingT<GameSettingCollection> fCombatRoundAmount("fCombatRoundAmount", 3.0f);

// @f4 0x142b74cd0
// src: PC_PDB_2019 0x1429e18a0: fCommandRequestPickDistance. One definition, two functions: its dynamic initializer 0x1429e18a0 and its atexit
// destructor 0x142b74cd0.
SettingT<GameSettingCollection> fCommandRequestPickDistance("fCommandRequestPickDistance", 2000.0f);

// @f4 0x142b74d10
// src: PC_PDB_2019 0x1429e1910: fCommandRunDistance. One definition, two functions: its dynamic initializer 0x1429e1910 and its atexit
// destructor 0x142b74d10.
SettingT<GameSettingCollection> fCommandRunDistance("fCommandRunDistance", 500.0f);

// @f4 0x142b74d50
// src: PC_PDB_2019 0x1429e1980: fConditionRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e1980 and its atexit
// destructor 0x142b74d50.
SettingT<GameSettingCollection> fConditionRegenDelayMax("fConditionRegenDelayMax", 15.0f);

// @f4 0x142b74d90
// src: PC_PDB_2019 0x1429e19f0: fCrimeAlarmRespMult. One definition, two functions: its dynamic initializer 0x1429e19f0 and its atexit
// destructor 0x142b74d90.
SettingT<GameSettingCollection> fCrimeAlarmRespMult("fCrimeAlarmRespMult", 1.7f);

// @f4 0x142b74dd0
// src: PC_PDB_2019 0x1429e1a60: fCrimeFavorMult. One definition, two functions: its dynamic initializer 0x1429e1a60 and its atexit
// destructor 0x142b74dd0.
SettingT<GameSettingCollection> fCrimeFavorMult("fCrimeFavorMult", 1.0f);

// @f4 0x142b74e10
// src: PC_PDB_2019 0x1429e1ad0: fCrimePersonalRegardMult. One definition, two functions: its dynamic initializer 0x1429e1ad0 and its atexit
// destructor 0x142b74e10.
SettingT<GameSettingCollection> fCrimePersonalRegardMult("fCrimePersonalRegardMult", 1.0f);

// @f4 0x142b74e50
// src: PC_PDB_2019 0x1429e1b40: fCrimeRegardMult. One definition, two functions: its dynamic initializer 0x1429e1b40 and its atexit
// destructor 0x142b74e50.
SettingT<GameSettingCollection> fCrimeRegardMult("fCrimeRegardMult", 0.25f);

// @f4 0x142b74e90
// src: PC_PDB_2019 0x1429e1bb0: fCrimeSoundBase. One definition, two functions: its dynamic initializer 0x1429e1bb0 and its atexit
// destructor 0x142b74e90.
SettingT<GameSettingCollection> fCrimeSoundBase("fCrimeSoundBase", 1.0f);

// @f4 0x142b74ed0
// src: PC_PDB_2019 0x1429e1c20: fCrimeSoundMult. One definition, two functions: its dynamic initializer 0x1429e1c20 and its atexit
// destructor 0x142b74ed0.
SettingT<GameSettingCollection> fCrimeSoundMult("fCrimeSoundMult", 1.0f);

// @f4 0x142b74f10
// src: PC_PDB_2019 0x1429e1c90: fCrimeWitnessRegardMult. One definition, two functions: its dynamic initializer 0x1429e1c90 and its atexit
// destructor 0x142b74f10.
SettingT<GameSettingCollection> fCrimeWitnessRegardMult("fCrimeWitnessRegardMult", 0.25f);

// @f4 0x142b74f50
// src: PC_PDB_2019 0x1429e1d00: fDeadReactionDistance. One definition, two functions: its dynamic initializer 0x1429e1d00 and its atexit
// destructor 0x142b74f50.
SettingT<GameSettingCollection> fDeadReactionDistance("fDeadReactionDistance", 400.0f);

// @f4 0x142b74f90
// src: PC_PDB_2019 0x1429e1d70: fDefaultAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e1d70 and its atexit
// destructor 0x142b74f90.
SettingT<GameSettingCollection> fDefaultAngleTolerance("fDefaultAngleTolerance", 5.0f);

// @f4 0x142b74fd0
// src: PC_PDB_2019 0x1429e1de0: fDefaultBowSpeedBonus. One definition, two functions: its dynamic initializer 0x1429e1de0 and its atexit
// destructor 0x142b74fd0.
SettingT<GameSettingCollection> fDefaultBowSpeedBonus("fDefaultBowSpeedBonus", 0.5f);

// @f4 0x142b75010
// src: PC_PDB_2019 0x1429e1e50: fDetectEventDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e1e50 and its atexit
// destructor 0x142b75010.
SettingT<GameSettingCollection> fDetectEventDistanceNPC("fDetectEventDistanceNPC", 512.0f);

// @f4 0x142b75050
// src: PC_PDB_2019 0x1429e1ec0: fDetectEventDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e1ec0 and its atexit
// destructor 0x142b75050.
SettingT<GameSettingCollection> fDetectEventDistancePlayer("fDetectEventDistancePlayer", 2048.0f);

// @f4 0x142b75090
// src: PC_PDB_2019 0x1429e1f30: fDetectEventDistanceVeryLoudMult. One definition, two functions: its dynamic initializer 0x1429e1f30 and its atexit
// destructor 0x142b75090.
SettingT<GameSettingCollection> fDetectEventDistanceVeryLoudMult("fDetectEventDistanceVeryLoudMult", 2.0f);

// @f4 0x142b750d0
// src: PC_PDB_2019 0x1429e1fa0: fDetectEventMaxDistanceMult. One definition, two functions: its dynamic initializer 0x1429e1fa0 and its atexit
// destructor 0x142b750d0.
SettingT<GameSettingCollection> fDetectEventMaxDistanceMult("fDetectEventMaxDistanceMult", 2.0f);

// @f4 0x142b75110
// src: PC_PDB_2019 0x1429e2010: fDetectProjectileDistanceNPC. One definition, two functions: its dynamic initializer 0x1429e2010 and its atexit
// destructor 0x142b75110.
SettingT<GameSettingCollection> fDetectProjectileDistanceNPC("fDetectProjectileDistanceNPC", 256.0f);

// @f4 0x142b75150
// src: PC_PDB_2019 0x1429e2080: fDetectProjectileDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2080 and its atexit
// destructor 0x142b75150.
SettingT<GameSettingCollection> fDetectProjectileDistancePlayer("fDetectProjectileDistancePlayer", 512.0f);

// @f4 0x142b75190
// src: PC_PDB_2019 0x1429e20f0: fDetectProjectileTime. One definition, two functions: its dynamic initializer 0x1429e20f0 and its atexit
// destructor 0x142b75190.
SettingT<GameSettingCollection> fDetectProjectileTime("fDetectProjectileTime", 0.33f);

// @f4 0x142b751d0
// src: PC_PDB_2019 0x1429e2160: fDetectionActionTimer. One definition, two functions: its dynamic initializer 0x1429e2160 and its atexit
// destructor 0x142b751d0.
SettingT<GameSettingCollection> fDetectionActionTimer("fDetectionActionTimer", 1.2f);

// @f4 0x142b75210
// src: PC_PDB_2019 0x1429e21d0: fDetectionCheckShouldHelpDeadAllyTime. One definition, two functions: its dynamic initializer 0x1429e21d0 and its atexit
// destructor 0x142b75210.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpDeadAllyTime("fDetectionCheckShouldHelpDeadAllyTime", 5.0f);

// @f4 0x142b75250
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);

// @f4 0x142b75290
// src: PC_PDB_2019 0x1429e22b0: fDetectionCombatNonTargetDistanceMult. One definition, two functions: its dynamic initializer 0x1429e22b0 and its atexit
// destructor 0x142b75290.
SettingT<GameSettingCollection> fDetectionCombatNonTargetDistanceMult("fDetectionCombatNonTargetDistanceMult", 0.75f);

// @f4 0x142b752d0
// src: PC_PDB_2019 0x1429e2320: fDetectionCommentTimer. One definition, two functions: its dynamic initializer 0x1429e2320 and its atexit
// destructor 0x142b752d0.
SettingT<GameSettingCollection> fDetectionCommentTimer("fDetectionCommentTimer", 20.0f);

// @f4 0x142b75310
// src: PC_PDB_2019 0x1429e2390: fDetectionCoverDistance. One definition, two functions: its dynamic initializer 0x1429e2390 and its atexit
// destructor 0x142b75310.
SettingT<GameSettingCollection> fDetectionCoverDistance("fDetectionCoverDistance", 192.0f);

// @f4 0x142b75350
// src: PC_PDB_2019 0x1429e2400: fDetectionCoverOffset. One definition, two functions: its dynamic initializer 0x1429e2400 and its atexit
// destructor 0x142b75350.
SettingT<GameSettingCollection> fDetectionCoverOffset("fDetectionCoverOffset", 12.0f);

// @f4 0x142b75390
// src: PC_PDB_2019 0x1429e2470: fDetectionCoverVerticalDistanceMult. One definition, two functions: its dynamic initializer 0x1429e2470 and its atexit
// destructor 0x142b75390.
SettingT<GameSettingCollection> fDetectionCoverVerticalDistanceMult("fDetectionCoverVerticalDistanceMult", 2.0f);

// @f4 0x142b753d0
// src: PC_PDB_2019 0x1429e24e0: fDetectionCoverVerticalHeight. One definition, two functions: its dynamic initializer 0x1429e24e0 and its atexit
// destructor 0x142b753d0.
SettingT<GameSettingCollection> fDetectionCoverVerticalHeight("fDetectionCoverVerticalHeight", 256.0f);

// @f4 0x142b75410
// src: PC_PDB_2019 0x1429e2550: fDetectionCoverVerticalOffset. One definition, two functions: its dynamic initializer 0x1429e2550 and its atexit
// destructor 0x142b75410.
SettingT<GameSettingCollection> fDetectionCoverVerticalOffset("fDetectionCoverVerticalOffset", 18.0f);

// @f4 0x142b75450
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);

// @f4 0x142b75490
// src: PC_PDB_2019 0x1429e2630: fDetectionForceDetectTime. One definition, two functions: its dynamic initializer 0x1429e2630 and its atexit
// destructor 0x142b75490.
SettingT<GameSettingCollection> fDetectionForceDetectTime("fDetectionForceDetectTime", 1.0f);

// @f4 0x142b754d0
// src: PC_PDB_2019 0x1429e26a0: fDetectionLOSDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e26a0 and its atexit
// destructor 0x142b754d0.
SettingT<GameSettingCollection> fDetectionLOSDistanceAngle("fDetectionLOSDistanceAngle", 45.0f);

// @f4 0x142b75510
// src: PC_PDB_2019 0x1429e2710: fDetectionLOSDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e2710 and its atexit
// destructor 0x142b75510.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultExterior("fDetectionLOSDistanceMultExterior", 0.5f);

// @f4 0x142b75550
// src: PC_PDB_2019 0x1429e2780: fDetectionLOSDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e2780 and its atexit
// destructor 0x142b75550.
SettingT<GameSettingCollection> fDetectionLOSDistanceMultInterior("fDetectionLOSDistanceMultInterior", 0.5f);

// @f4 0x142b75590
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);

// @f4 0x142b755d0
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);

// @f4 0x142b75610
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);

// @f4 0x142b75650
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);

// @f4 0x142b75690
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);

// @f4 0x142b756d0
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);

// @f4 0x142b75710
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);

// @f4 0x142b75750
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);

// @f4 0x142b75790
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);

// @f4 0x142b757d0
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);

// @f4 0x142b75810
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);

// @f4 0x142b75850
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);

// @f4 0x142b75890
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);

// @f4 0x142b758d0
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);

// @f4 0x142b75910
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);

// @f4 0x142b75950
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);

// @f4 0x142b75990
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);

// @f4 0x142b759d0
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);

// @f4 0x142b75a10
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);

// @f4 0x142b75a50
// src: PC_PDB_2019 0x1429e3040: fDetectionVisualDistanceDownMult. One definition, two functions: its dynamic initializer 0x1429e3040 and its atexit
// destructor 0x142b75a50.
SettingT<GameSettingCollection> fDetectionVisualDistanceDownMult("fDetectionVisualDistanceDownMult", 0.1f);

// @f4 0x142b75a90
// src: PC_PDB_2019 0x1429e30b0: fDetectionVisualDistanceMultExterior. One definition, two functions: its dynamic initializer 0x1429e30b0 and its atexit
// destructor 0x142b75a90.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultExterior("fDetectionVisualDistanceMultExterior", 0.33f);

// @f4 0x142b75ad0
// src: PC_PDB_2019 0x1429e3120: fDetectionVisualDistanceMultInterior. One definition, two functions: its dynamic initializer 0x1429e3120 and its atexit
// destructor 0x142b75ad0.
SettingT<GameSettingCollection> fDetectionVisualDistanceMultInterior("fDetectionVisualDistanceMultInterior", 0.33f);

// @f4 0x142b75b10
// src: PC_PDB_2019 0x1429e3190: fDetectionVisualDistanceUpMult. One definition, two functions: its dynamic initializer 0x1429e3190 and its atexit
// destructor 0x142b75b10.
SettingT<GameSettingCollection> fDetectionVisualDistanceUpMult("fDetectionVisualDistanceUpMult", 0.1f);

// @f4 0x142b75b50
// src: PC_PDB_2019 0x1429e3200: fDialogueCameraPlayerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e3200 and its atexit
// destructor 0x142b75b50.
SettingT<GameSettingCollection> fDialogueCameraPlayerAngleTolerance("fDialogueCameraPlayerAngleTolerance", 10.0f);

// @f4 0x142b75b90
// src: PC_PDB_2019 0x1429e3270: fDirectionalFogPower. One definition, two functions: its dynamic initializer 0x1429e3270 and its atexit
// destructor 0x142b75b90.
SettingT<GameSettingCollection> fDirectionalFogPower("fDirectionalFogPower", 8.0f);

// @f4 0x142b75bd0
// src: PC_PDB_2019 0x1429e32e0: fDistanceExteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e32e0 and its atexit
// destructor 0x142b75bd0.
SettingT<GameSettingCollection> fDistanceExteriorReactCombat("fDistanceExteriorReactCombat", 600.0f);

// @f4 0x142b75c10
// src: PC_PDB_2019 0x1429e3350: fDistanceInteriorReactCombat. One definition, two functions: its dynamic initializer 0x1429e3350 and its atexit
// destructor 0x142b75c10.
SettingT<GameSettingCollection> fDistanceInteriorReactCombat("fDistanceInteriorReactCombat", 300.0f);

// @f4 0x142b75c50
// src: PC_PDB_2019 0x1429e33c0: fDistanceProjectileExplosionDetection. One definition, two functions: its dynamic initializer 0x1429e33c0 and its atexit
// destructor 0x142b75c50.
SettingT<GameSettingCollection> fDistanceProjectileExplosionDetection("fDistanceProjectileExplosionDetection", 400.0f);

// @f4 0x142b75c90
// src: PC_PDB_2019 0x1429e3430: fDistanceforAttractionObject. One definition, two functions: its dynamic initializer 0x1429e3430 and its atexit
// destructor 0x142b75c90.
SettingT<GameSettingCollection> fDistanceforAttractionObject("fDistanceforAttractionObject", 600.0f);

// @f4 0x142b75cd0
// src: PC_PDB_2019 0x1429e34a0: fDistancetoPlayerforConversations. One definition, two functions: its dynamic initializer 0x1429e34a0 and its atexit
// destructor 0x142b75cd0.
SettingT<GameSettingCollection> fDistancetoPlayerforConversations("fDistancetoPlayerforConversations", 3000.0f);

// @f4 0x142b75d10
// src: PC_PDB_2019 0x1429e3510: fDrinkRepeatRate. One definition, two functions: its dynamic initializer 0x1429e3510 and its atexit
// destructor 0x142b75d10.
SettingT<GameSettingCollection> fDrinkRepeatRate("fDrinkRepeatRate", 1.0f);

// @f4 0x142b75d50
// src: PC_PDB_2019 0x1429e3580: fDyingTimer. One definition, two functions: its dynamic initializer 0x1429e3580 and its atexit
// destructor 0x142b75d50.
SettingT<GameSettingCollection> fDyingTimer("fDyingTimer", 3.0f);

// @f4 0x142b75d90
// src: PC_PDB_2019 0x1429e35f0: fEssentialDownCombatHealthRegenMult. One definition, two functions: its dynamic initializer 0x1429e35f0 and its atexit
// destructor 0x142b75d90.
SettingT<GameSettingCollection> fEssentialDownCombatHealthRegenMult("fEssentialDownCombatHealthRegenMult", 0.75f);

// @f4 0x142b75dd0
// src: PC_PDB_2019 0x1429e3660: fEssentialNPCMinimumHealth. One definition, two functions: its dynamic initializer 0x1429e3660 and its atexit
// destructor 0x142b75dd0.
SettingT<GameSettingCollection> fEssentialNPCMinimumHealth("fEssentialNPCMinimumHealth", -30.0f);

// @f4 0x142b75e10
// src: PC_PDB_2019 0x1429e36d0: fEssentialNonCombatFatigueRate. One definition, two functions: its dynamic initializer 0x1429e36d0 and its atexit
// destructor 0x142b75e10.
SettingT<GameSettingCollection> fEssentialNonCombatFatigueRate("fEssentialNonCombatFatigueRate", 10.0f);

// @f4 0x142b75e50
// src: PC_PDB_2019 0x1429e3740: fEssentialNonCombatHealRateBonus. One definition, two functions: its dynamic initializer 0x1429e3740 and its atexit
// destructor 0x142b75e50.
SettingT<GameSettingCollection> fEssentialNonCombatHealRateBonus("fEssentialNonCombatHealRateBonus", 5.0f);

// @f4 0x142b75e90
// src: PC_PDB_2019 0x1429e37b0: fEssentialNonCombatRadsRate. One definition, two functions: its dynamic initializer 0x1429e37b0 and its atexit
// destructor 0x142b75e90.
SettingT<GameSettingCollection> fEssentialNonCombatRadsRate("fEssentialNonCombatRadsRate", 10.0f);

// @f4 0x142b75ed0
// src: PC_PDB_2019 0x1429e3820: fEvaluatePackageTimer. One definition, two functions: its dynamic initializer 0x1429e3820 and its atexit
// destructor 0x142b75ed0.
SettingT<GameSettingCollection> fEvaluatePackageTimer("fEvaluatePackageTimer", 15.0f);

// @f4 0x142b75f10
// src: PC_PDB_2019 0x1429e3890: fEvaluateProcedureTimer. One definition, two functions: its dynamic initializer 0x1429e3890 and its atexit
// destructor 0x142b75f10.
SettingT<GameSettingCollection> fEvaluateProcedureTimer("fEvaluateProcedureTimer", 3.0f);

// @f4 0x142b75f50
// src: PC_PDB_2019 0x1429e3900: fFastWalkInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e3900 and its atexit
// destructor 0x142b75f50.
SettingT<GameSettingCollection> fFastWalkInterpolationBetweenWalkAndRun("fFastWalkInterpolationBetweenWalkAndRun", 0.25f);

// @f4 0x142b75f90
// src: PC_PDB_2019 0x1429e3970: fFatigueAPCurve. One definition, two functions: its dynamic initializer 0x1429e3970 and its atexit
// destructor 0x142b75f90.
SettingT<GameSettingCollection> fFatigueAPCurve("fFatigueAPCurve", 1.0f);

// @f4 0x142b75fd0
// src: PC_PDB_2019 0x1429e39e0: fFatigueAPMin. One definition, two functions: its dynamic initializer 0x1429e39e0 and its atexit
// destructor 0x142b75fd0.
SettingT<GameSettingCollection> fFatigueAPMin("fFatigueAPMin", 0.0f);

// @f4 0x142b76010
// src: PC_PDB_2019 0x1429e3a50: fFavorCostActivator. One definition, two functions: its dynamic initializer 0x1429e3a50 and its atexit
// destructor 0x142b76010.
SettingT<GameSettingCollection> fFavorCostActivator("fFavorCostActivator", 5.0f);

// @f4 0x142b76050
// src: PC_PDB_2019 0x1429e3ac0: fFavorCostAttack. One definition, two functions: its dynamic initializer 0x1429e3ac0 and its atexit
// destructor 0x142b76050.
SettingT<GameSettingCollection> fFavorCostAttack("fFavorCostAttack", 50.0f);

// @f4 0x142b76090
// src: PC_PDB_2019 0x1429e3b30: fFavorCostAttackCrimeMult. One definition, two functions: its dynamic initializer 0x1429e3b30 and its atexit
// destructor 0x142b76090.
SettingT<GameSettingCollection> fFavorCostAttackCrimeMult("fFavorCostAttackCrimeMult", 3.0f);

// @f4 0x142b760d0
// src: PC_PDB_2019 0x1429e3ba0: fFavorCostLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3ba0 and its atexit
// destructor 0x142b760d0.
SettingT<GameSettingCollection> fFavorCostLoadDoor("fFavorCostLoadDoor", 10.0f);

// @f4 0x142b76110
// src: PC_PDB_2019 0x1429e3c10: fFavorCostNonLoadDoor. One definition, two functions: its dynamic initializer 0x1429e3c10 and its atexit
// destructor 0x142b76110.
SettingT<GameSettingCollection> fFavorCostNonLoadDoor("fFavorCostNonLoadDoor", 0.0f);

// @f4 0x142b76150
// src: PC_PDB_2019 0x1429e3c80: fFavorCostOwnedDoorMult. One definition, two functions: its dynamic initializer 0x1429e3c80 and its atexit
// destructor 0x142b76150.
SettingT<GameSettingCollection> fFavorCostOwnedDoorMult("fFavorCostOwnedDoorMult", 2.0f);

// @f4 0x142b76190
// src: PC_PDB_2019 0x1429e3cf0: fFavorCostStealContainerCrime. One definition, two functions: its dynamic initializer 0x1429e3cf0 and its atexit
// destructor 0x142b76190.
SettingT<GameSettingCollection> fFavorCostStealContainerCrime("fFavorCostStealContainerCrime", 25.0f);

// @f4 0x142b761d0
// src: PC_PDB_2019 0x1429e3d60: fFavorCostStealContainerMult. One definition, two functions: its dynamic initializer 0x1429e3d60 and its atexit
// destructor 0x142b761d0.
SettingT<GameSettingCollection> fFavorCostStealContainerMult("fFavorCostStealContainerMult", 1.0f);

// @f4 0x142b76210
// src: PC_PDB_2019 0x1429e3dd0: fFavorCostStealObjectMult. One definition, two functions: its dynamic initializer 0x1429e3dd0 and its atexit
// destructor 0x142b76210.
SettingT<GameSettingCollection> fFavorCostStealObjectMult("fFavorCostStealObjectMult", 1.0f);

// @f4 0x142b76250
// src: PC_PDB_2019 0x1429e3e40: fFavorCostTakeObject. One definition, two functions: its dynamic initializer 0x1429e3e40 and its atexit
// destructor 0x142b76250.
SettingT<GameSettingCollection> fFavorCostTakeObject("fFavorCostTakeObject", 5.0f);

// @f4 0x142b76290
// src: PC_PDB_2019 0x1429e3eb0: fFavorCostUnlockContainer. One definition, two functions: its dynamic initializer 0x1429e3eb0 and its atexit
// destructor 0x142b76290.
SettingT<GameSettingCollection> fFavorCostUnlockContainer("fFavorCostUnlockContainer", 25.0f);

// @f4 0x142b762d0
// src: PC_PDB_2019 0x1429e3f20: fFavorCostUnlockDoor. One definition, two functions: its dynamic initializer 0x1429e3f20 and its atexit
// destructor 0x142b762d0.
SettingT<GameSettingCollection> fFavorCostUnlockDoor("fFavorCostUnlockDoor", 25.0f);

// @f4 0x142b76310
// src: PC_PDB_2019 0x1429e3f90: fFavorEventStopDistance. One definition, two functions: its dynamic initializer 0x1429e3f90 and its atexit
// destructor 0x142b76310.
SettingT<GameSettingCollection> fFavorEventStopDistance("fFavorEventStopDistance", 650.0f);

// @f4 0x142b76350
// src: PC_PDB_2019 0x1429e4000: fFavorEventTriggerDistance. One definition, two functions: its dynamic initializer 0x1429e4000 and its atexit
// destructor 0x142b76350.
SettingT<GameSettingCollection> fFavorEventTriggerDistance("fFavorEventTriggerDistance", 220.0f);

// @f4 0x142b76390
// src: PC_PDB_2019 0x1429e4070: fFavorRequestRadius. One definition, two functions: its dynamic initializer 0x1429e4070 and its atexit
// destructor 0x142b76390.
SettingT<GameSettingCollection> fFavorRequestRadius("fFavorRequestRadius", 1000.0f);

// @f4 0x142b763d0
// src: PC_PDB_2019 0x1429e40e0: fFavorRequestWaitTimer. One definition, two functions: its dynamic initializer 0x1429e40e0 and its atexit
// destructor 0x142b763d0.
SettingT<GameSettingCollection> fFavorRequestWaitTimer("fFavorRequestWaitTimer", 20.0f);

// @f4 0x142b76410
// src: PC_PDB_2019 0x1429e4150: fFleeIsSafeTimer. One definition, two functions: its dynamic initializer 0x1429e4150 and its atexit
// destructor 0x142b76410.
SettingT<GameSettingCollection> fFleeIsSafeTimer("fFleeIsSafeTimer", 30.0f);

// @f4 0x142b76490
// src: PC_PDB_2019 0x1429e4240: fFollowExtraCatchUpSpeedMult. One definition, two functions: its dynamic initializer 0x1429e4240 and its atexit
// destructor 0x142b76490.
SettingT<GameSettingCollection> fFollowExtraCatchUpSpeedMult("fFollowExtraCatchUpSpeedMult", 0.2f);

// @f4 0x142b764d0
// src: PC_PDB_2019 0x1429e42b0: fFollowMatchSpeedZoneWidth. One definition, two functions: its dynamic initializer 0x1429e42b0 and its atexit
// destructor 0x142b764d0.
SettingT<GameSettingCollection> fFollowMatchSpeedZoneWidth("fFollowMatchSpeedZoneWidth", 128.0f);

// @f4 0x142b76510
// src: PC_PDB_2019 0x1429e4320: fFollowMaxRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4320 and its atexit
// destructor 0x142b76510.
SettingT<GameSettingCollection> fFollowMaxRadiusPadding("fFollowMaxRadiusPadding", 50.0f);

// @f4 0x142b76550
// src: PC_PDB_2019 0x1429e4390: fFollowMinRadiusPadding. One definition, two functions: its dynamic initializer 0x1429e4390 and its atexit
// destructor 0x142b76550.
SettingT<GameSettingCollection> fFollowMinRadiusPadding("fFollowMinRadiusPadding", 50.0f);

// @f4 0x142b76590
// src: PC_PDB_2019 0x1429e4400: fFollowRunMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4400 and its atexit
// destructor 0x142b76590.
SettingT<GameSettingCollection> fFollowRunMaxSpeedupMultiplier("fFollowRunMaxSpeedupMultiplier", 1.25f);

// @f4 0x142b765d0
// src: PC_PDB_2019 0x1429e4470: fFollowRunMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e4470 and its atexit
// destructor 0x142b765d0.
SettingT<GameSettingCollection> fFollowRunMinSlowdownMultiplier("fFollowRunMinSlowdownMultiplier", 0.9f);

// @f4 0x142b76610
// src: PC_PDB_2019 0x1429e44e0: fFollowSlowdownZoneWidth. One definition, two functions: its dynamic initializer 0x1429e44e0 and its atexit
// destructor 0x142b76610.
SettingT<GameSettingCollection> fFollowSlowdownZoneWidth("fFollowSlowdownZoneWidth", 150.0f);

// @f4 0x142b76650
// src: PC_PDB_2019 0x1429e4550: fFollowSpaceBetweenFollowers. One definition, two functions: its dynamic initializer 0x1429e4550 and its atexit
// destructor 0x142b76650.
SettingT<GameSettingCollection> fFollowSpaceBetweenFollowers("fFollowSpaceBetweenFollowers", 100.0f);

// @f4 0x142b76690
// src: PC_PDB_2019 0x1429e45c0: fFollowStartSprintDistance. One definition, two functions: its dynamic initializer 0x1429e45c0 and its atexit
// destructor 0x142b76690.
SettingT<GameSettingCollection> fFollowStartSprintDistance("fFollowStartSprintDistance", 500.0f);

// @f4 0x142b766d0
// src: PC_PDB_2019 0x1429e4630: fFollowStopZoneMinMult. One definition, two functions: its dynamic initializer 0x1429e4630 and its atexit
// destructor 0x142b766d0.
SettingT<GameSettingCollection> fFollowStopZoneMinMult("fFollowStopZoneMinMult", 0.5f);

// @f4 0x142b76710
// src: PC_PDB_2019 0x1429e46a0: fFollowWalkMaxPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e46a0 and its atexit
// destructor 0x142b76710.
SettingT<GameSettingCollection> fFollowWalkMaxPlayerinDialogueDistance("fFollowWalkMaxPlayerinDialogueDistance", 400.0f);

// @f4 0x142b76750
// src: PC_PDB_2019 0x1429e4710: fFollowWalkMaxSpeedupMultiplier. One definition, two functions: its dynamic initializer 0x1429e4710 and its atexit
// destructor 0x142b76750.
SettingT<GameSettingCollection> fFollowWalkMaxSpeedupMultiplier("fFollowWalkMaxSpeedupMultiplier", 1.5f);

// @f4 0x142b76790
// src: PC_PDB_2019 0x1429e4780: fFollowWalkMinPlayerinDialogueDistance. One definition, two functions: its dynamic initializer 0x1429e4780 and its atexit
// destructor 0x142b76790.
SettingT<GameSettingCollection> fFollowWalkMinPlayerinDialogueDistance("fFollowWalkMinPlayerinDialogueDistance", 300.0f);

// @f4 0x142b767d0
// src: PC_PDB_2019 0x1429e47f0: fFollowWalkMinSlowdownMultiplier. One definition, two functions: its dynamic initializer 0x1429e47f0 and its atexit
// destructor 0x142b767d0.
SettingT<GameSettingCollection> fFollowWalkMinSlowdownMultiplier("fFollowWalkMinSlowdownMultiplier", 0.75f);

// @f4 0x142b76810
// src: PC_PDB_2019 0x1429e4860: fFollowWalkZoneMult. One definition, two functions: its dynamic initializer 0x1429e4860 and its atexit
// destructor 0x142b76810.
SettingT<GameSettingCollection> fFollowWalkZoneMult("fFollowWalkZoneMult", 1.0f);

// @f4 0x142b76850
// src: PC_PDB_2019 0x1429e48d0: fFollowerSpacingAtTeleportDoors. One definition, two functions: its dynamic initializer 0x1429e48d0 and its atexit
// destructor 0x142b76850.
SettingT<GameSettingCollection> fFollowerSpacingAtTeleportDoors("fFollowerSpacingAtDoors", 200.0f);

// @f4 0x142b76890
// src: PC_PDB_2019 0x1429e4940: fFriendHitTimer. One definition, two functions: its dynamic initializer 0x1429e4940 and its atexit
// destructor 0x142b76890.
SettingT<GameSettingCollection> fFriendHitTimer("fFriendHitTimer", 10.0f);

// @f4 0x142b768d0
// src: PC_PDB_2019 0x1429e49b0: fFriendMinimumLastHitTime. One definition, two functions: its dynamic initializer 0x1429e49b0 and its atexit
// destructor 0x142b768d0.
SettingT<GameSettingCollection> fFriendMinimumLastHitTime("fFriendMinimumLastHitTime", 0.5f);

// @f4 0x142b76910
// src: PC_PDB_2019 0x1429e4a20: fFurnitureEntryHolsterDistance. One definition, two functions: its dynamic initializer 0x1429e4a20 and its atexit
// destructor 0x142b76910.
SettingT<GameSettingCollection> fFurnitureEntryHolsterDistance("fFurnitureEntryHolsterDistance", 275.0f);

// @f4 0x142b76950
// src: PC_PDB_2019 0x1429e4a90: fFurnitureMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4a90 and its atexit
// destructor 0x142b76950.
SettingT<GameSettingCollection> fFurnitureMarkerAngleTolerance("fFurnitureMarkerAngleTolerance", 1.0f);

// @f4 0x142b76990
// src: PC_PDB_2019 0x1429e4b00: fFurnitureScaleAnimDurationNPC. One definition, two functions: its dynamic initializer 0x1429e4b00 and its atexit
// destructor 0x142b76990.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationNPC("fFurnitureScaleAnimDurationNPC", 0.5f);

// @f4 0x142b769d0
// src: PC_PDB_2019 0x1429e4b70: fFurnitureScaleAnimDurationPlayer. One definition, two functions: its dynamic initializer 0x1429e4b70 and its atexit
// destructor 0x142b769d0.
SettingT<GameSettingCollection> fFurnitureScaleAnimDurationPlayer("fFurnitureScaleAnimDurationPlayer", 0.01f);

// @f4 0x142b76a10
// src: PC_PDB_2019 0x1429e4be0: fGuardPackageAttackRadiusMult. One definition, two functions: its dynamic initializer 0x1429e4be0 and its atexit
// destructor 0x142b76a10.
SettingT<GameSettingCollection> fGuardPackageAttackRadiusMult("fGuardPackageAttackRadiusMult", 0.25f);

// @f4 0x142b76a50
// src: PC_PDB_2019 0x1429e4c50: fGuardWarnApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4c50 and its atexit
// destructor 0x142b76a50.
SettingT<GameSettingCollection> fGuardWarnApproachDistance("fGuardWarnApproachDistance", 450.0f);

// @f4 0x142b76a90
// src: PC_PDB_2019 0x1429e4cc0: fGuardWarnStartApproachDistance. One definition, two functions: its dynamic initializer 0x1429e4cc0 and its atexit
// destructor 0x142b76a90.
SettingT<GameSettingCollection> fGuardWarnStartApproachDistance("fGuardWarnStartApproachDistance", 950.0f);

// @f4 0x142b76ad0
// src: PC_PDB_2019 0x1429e4d30: fHeadTrackSpeedMax. One definition, two functions: its dynamic initializer 0x1429e4d30 and its atexit
// destructor 0x142b76ad0.
SettingT<GameSettingCollection> fHeadTrackSpeedMax("fHeadTrackSpeedMax", 150.0f);

// @f4 0x142b76b10
// src: PC_PDB_2019 0x1429e4da0: fHeadTrackSpeedMaxAngle. One definition, two functions: its dynamic initializer 0x1429e4da0 and its atexit
// destructor 0x142b76b10.
SettingT<GameSettingCollection> fHeadTrackSpeedMaxAngle("fHeadTrackSpeedMaxAngle", 40.0f);

// @f4 0x142b76b50
// src: PC_PDB_2019 0x1429e4e10: fHeadTrackSpeedMin. One definition, two functions: its dynamic initializer 0x1429e4e10 and its atexit
// destructor 0x142b76b50.
SettingT<GameSettingCollection> fHeadTrackSpeedMin("fHeadTrackSpeedMin", 50.0f);

// @f4 0x142b76b90
// src: PC_PDB_2019 0x1429e4e80: fHeadTrackSpeedMinAngle. One definition, two functions: its dynamic initializer 0x1429e4e80 and its atexit
// destructor 0x142b76b90.
SettingT<GameSettingCollection> fHeadTrackSpeedMinAngle("fHeadTrackSpeedMinAngle", 5.0f);

// @f4 0x142b76bd0
// src: PC_PDB_2019 0x1429e4ef0: fHeadingMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e4ef0 and its atexit
// destructor 0x142b76bd0.
SettingT<GameSettingCollection> fHeadingMarkerAngleTolerance("fHeadingMarkerAngleTolerance", 5.0f);

// @f4 0x142b76c10
// src: PC_PDB_2019 0x1429e4f60: fHealthEnduranceMult. One definition, two functions: its dynamic initializer 0x1429e4f60 and its atexit
// destructor 0x142b76c10.
SettingT<GameSettingCollection> fHealthEnduranceMult("fHealthEnduranceMult", 0.5f);

// @f4 0x142b76c50
// src: PC_PDB_2019 0x1429e4fd0: fHealthEnduranceOffset. One definition, two functions: its dynamic initializer 0x1429e4fd0 and its atexit
// destructor 0x142b76c50.
SettingT<GameSettingCollection> fHealthEnduranceOffset("fHealthEnduranceOffset", 5.0f);

// @f4 0x142b76c90
// src: PC_PDB_2019 0x1429e5040: fHealthRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e5040 and its atexit
// destructor 0x142b76c90.
SettingT<GameSettingCollection> fHealthRegenDelayMax("fHealthRegenDelayMax", 5.0f);

// @f4 0x142b76cd0
// src: PC_PDB_2019 0x1429e50b0: fIdleMarkerAngleTolerance. One definition, two functions: its dynamic initializer 0x1429e50b0 and its atexit
// destructor 0x142b76cd0.
SettingT<GameSettingCollection> fIdleMarkerAngleTolerance("fIdleMarkerAngleTolerance", 1.0f);

// @f4 0x142b76d10
// src: PC_PDB_2019 0x1429e5120: fIntimidateConfidenceMultAverage. One definition, two functions: its dynamic initializer 0x1429e5120 and its atexit
// destructor 0x142b76d10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultAverage("fIntimidateConfidenceMultAverage", 1.0f);

// @f4 0x142b76d50
// src: PC_PDB_2019 0x1429e5190: fIntimidateConfidenceMultBrave. One definition, two functions: its dynamic initializer 0x1429e5190 and its atexit
// destructor 0x142b76d50.
SettingT<GameSettingCollection> fIntimidateConfidenceMultBrave("fIntimidateConfidenceMultBrave", 1.5f);

// @f4 0x142b76d90
// src: PC_PDB_2019 0x1429e5200: fIntimidateConfidenceMultCautious. One definition, two functions: its dynamic initializer 0x1429e5200 and its atexit
// destructor 0x142b76d90.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCautious("fIntimidateConfidenceMultCautious", 0.5f);

// @f4 0x142b76dd0
// src: PC_PDB_2019 0x1429e5270: fIntimidateConfidenceMultCowardly. One definition, two functions: its dynamic initializer 0x1429e5270 and its atexit
// destructor 0x142b76dd0.
SettingT<GameSettingCollection> fIntimidateConfidenceMultCowardly("fIntimidateConfidenceMultCowardly", 0.0f);

// @f4 0x142b76e10
// src: PC_PDB_2019 0x1429e52e0: fIntimidateConfidenceMultFoolhardy. One definition, two functions: its dynamic initializer 0x1429e52e0 and its atexit
// destructor 0x142b76e10.
SettingT<GameSettingCollection> fIntimidateConfidenceMultFoolhardy("fIntimidateConfidenceMultFoolhardy", 100.0f);

// @f4 0x142b76e50
// src: PC_PDB_2019 0x1429e5350: fIntimidateSpeechcraftCurve. One definition, two functions: its dynamic initializer 0x1429e5350 and its atexit
// destructor 0x142b76e50.
SettingT<GameSettingCollection> fIntimidateSpeechcraftCurve("fIntimidateSpeechcraftCurve", 1.5f);

// @f4 0x142b76e90
// src: PC_PDB_2019 0x1429e53c0: fJogInterpolationBetweenWalkAndRun. One definition, two functions: its dynamic initializer 0x1429e53c0 and its atexit
// destructor 0x142b76e90.
SettingT<GameSettingCollection> fJogInterpolationBetweenWalkAndRun("fJogInterpolationBetweenWalkAndRun", 0.5f);

// @f4 0x142b76ed0
// src: PC_PDB_2019 0x1429e5430: fKarmaModKillingEvilActor. One definition, two functions: its dynamic initializer 0x1429e5430 and its atexit
// destructor 0x142b76ed0.
SettingT<GameSettingCollection> fKarmaModKillingEvilActor("fKarmaModKillingEvilActor", 1.0f);

// @f4 0x142b76f10
// src: PC_PDB_2019 0x1429e54a0: fKarmaModMurderingNonEvilCreature. One definition, two functions: its dynamic initializer 0x1429e54a0 and its atexit
// destructor 0x142b76f10.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilCreature("fKarmaModMurderingNonEvilCreature", -25.0f);

// @f4 0x142b76f50
// src: PC_PDB_2019 0x1429e5510: fKarmaModMurderingNonEvilNPC. One definition, two functions: its dynamic initializer 0x1429e5510 and its atexit
// destructor 0x142b76f50.
SettingT<GameSettingCollection> fKarmaModMurderingNonEvilNPC("fKarmaModMurderingNonEvilNPC", -100.0f);

// @f4 0x142b76f90
// src: PC_PDB_2019 0x1429e5580: fKarmaModStealing. One definition, two functions: its dynamic initializer 0x1429e5580 and its atexit
// destructor 0x142b76f90.
SettingT<GameSettingCollection> fKarmaModStealing("fKarmaModStealing", -5.0f);

// @f4 0x142b76fd0
// src: PC_PDB_2019 0x1429e55f0: fKillWitnessesTimerSetting. One definition, two functions: its dynamic initializer 0x1429e55f0 and its atexit
// destructor 0x142b76fd0.
SettingT<GameSettingCollection> fKillWitnessesTimerSetting("fKillWitnessesTimerSetting", 30.0f);

// @f4 0x142b77010
// src: PC_PDB_2019 0x1429e5660: fLightLevelMuzzleFlashRadiusMax. One definition, two functions: its dynamic initializer 0x1429e5660 and its atexit
// destructor 0x142b77010.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMax("fLightLevelMuzzleFlashRadiusMax", 512.0f);

// @f4 0x142b77050
// src: PC_PDB_2019 0x1429e56d0: fLightLevelMuzzleFlashRadiusMin. One definition, two functions: its dynamic initializer 0x1429e56d0 and its atexit
// destructor 0x142b77050.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMin("fLightLevelMuzzleFlashRadiusMin", 0.0f);

// @f4 0x142b77090
// src: PC_PDB_2019 0x1429e5740: fLightLevelMuzzleFlashRadiusMultMax. One definition, two functions: its dynamic initializer 0x1429e5740 and its atexit
// destructor 0x142b77090.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMax("fLightLevelMuzzleFlashRadiusMultMax", 1.0f);

// @f4 0x142b770d0
// src: PC_PDB_2019 0x1429e57b0: fLightLevelMuzzleFlashRadiusMultMin. One definition, two functions: its dynamic initializer 0x1429e57b0 and its atexit
// destructor 0x142b770d0.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashRadiusMultMin("fLightLevelMuzzleFlashRadiusMultMin", 0.0f);

// @f4 0x142b77110
// src: PC_PDB_2019 0x1429e5820: fLightLevelMuzzleFlashTimeThreshold. One definition, two functions: its dynamic initializer 0x1429e5820 and its atexit
// destructor 0x142b77110.
SettingT<GameSettingCollection> fLightLevelMuzzleFlashTimeThreshold("fLightLevelMuzzleFlashTimeThreshold", 1.5f);

// @f4 0x142b77150
// src: PC_PDB_2019 0x1429e5890: fLightRecalcTimer. One definition, two functions: its dynamic initializer 0x1429e5890 and its atexit
// destructor 0x142b77150.
SettingT<GameSettingCollection> fLightRecalcTimer("fLightRecalcTimer", 2.0f);

// @f4 0x142b77190
// src: PC_PDB_2019 0x1429e5900: fLightRecalcTimerPlayer. One definition, two functions: its dynamic initializer 0x1429e5900 and its atexit
// destructor 0x142b77190.
SettingT<GameSettingCollection> fLightRecalcTimerPlayer("fLightRecalcTimerPlayer", 0.5f);

// @f4 0x142b771d0
// src: PC_PDB_2019 0x1429e5970: fLockLevelBase. One definition, two functions: its dynamic initializer 0x1429e5970 and its atexit
// destructor 0x142b771d0.
SettingT<GameSettingCollection> fLockLevelBase("fLockLevelBase", 0.0f);

// @f4 0x142b77210
// src: PC_PDB_2019 0x1429e59e0: fLockLevelMult. One definition, two functions: its dynamic initializer 0x1429e59e0 and its atexit
// destructor 0x142b77210.
SettingT<GameSettingCollection> fLockLevelMult("fLockLevelMult", -1.0f);

// @f4 0x142b77250
// src: PC_PDB_2019 0x1429e5a50: fLockPickBreakBase. One definition, two functions: its dynamic initializer 0x1429e5a50 and its atexit
// destructor 0x142b77250.
SettingT<GameSettingCollection> fLockPickBreakBase("fLockPickBreakBase", 0.05f);

// @f4 0x142b77290
// src: PC_PDB_2019 0x1429e5ac0: fLockPickBreakMult. One definition, two functions: its dynamic initializer 0x1429e5ac0 and its atexit
// destructor 0x142b77290.
SettingT<GameSettingCollection> fLockPickBreakMult("fLockPickBreakMult", -0.001f);

// @f4 0x142b772d0
// src: PC_PDB_2019 0x1429e5b30: fLockPickQualityBase. One definition, two functions: its dynamic initializer 0x1429e5b30 and its atexit
// destructor 0x142b772d0.
SettingT<GameSettingCollection> fLockPickQualityBase("fLockPickQualityBase", 1.0f);

// @f4 0x142b77310
// src: PC_PDB_2019 0x1429e5ba0: fLockPickQualityMult. One definition, two functions: its dynamic initializer 0x1429e5ba0 and its atexit
// destructor 0x142b77310.
SettingT<GameSettingCollection> fLockPickQualityMult("fLockPickQualityMult", 0.02f);

// @f4 0x142b77350
// src: PC_PDB_2019 0x1429e5c10: fLockTrapGoOffBase. One definition, two functions: its dynamic initializer 0x1429e5c10 and its atexit
// destructor 0x142b77350.
SettingT<GameSettingCollection> fLockTrapGoOffBase("fLockTrapGoOffBase", 0.02f);

// @f4 0x142b77390
// src: PC_PDB_2019 0x1429e5c80: fLockTrapGoOffMult. One definition, two functions: its dynamic initializer 0x1429e5c80 and its atexit
// destructor 0x142b77390.
SettingT<GameSettingCollection> fLockTrapGoOffMult("fLockTrapGoOffMult", -0.002f);

// @f4 0x142b773d0
// src: PC_PDB_2019 0x1429e5d10: fMaxFurnitureApproachAngleToMaintainSpeed. One definition, two functions: its dynamic initializer 0x1429e5d10 and its atexit
// destructor 0x142b773d0.
SettingT<GameSettingCollection> fMaxFurnitureApproachAngleToMaintainSpeed("fMaxFurnitureApproachAngleToMaintainSpeed", 0.18f);

// @f4 0x142b77410
// src: PC_PDB_2019 0x1429e5d80: fMaxFurnitureExitAngleToConsiderSmooth. One definition, two functions: its dynamic initializer 0x1429e5d80 and its atexit
// destructor 0x142b77410.
SettingT<GameSettingCollection> fMaxFurnitureExitAngleToConsiderSmooth("fMaxFurnitureExitAngleToConsiderSmooth", 0.7f);

// @f4 0x142b77450
// src: PC_PDB_2019 0x1429e5df0: fMaxSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5df0 and its atexit
// destructor 0x142b77450.
SettingT<GameSettingCollection> fMaxSandboxRescanSeconds("fMaxSandboxRescanSeconds", 6.0f);

// @f4 0x142b77490
// src: PC_PDB_2019 0x1429e5e60: fMinSandboxRescanSeconds. One definition, two functions: its dynamic initializer 0x1429e5e60 and its atexit
// destructor 0x142b77490.
SettingT<GameSettingCollection> fMinSandboxRescanSeconds("fMinSandboxRescanSeconds", 3.0f);

// @f4 0x142b774d0
// src: PC_PDB_2019 0x1429e5ed0: fMotionBlurIntensity. One definition, two functions: its dynamic initializer 0x1429e5ed0 and its atexit
// destructor 0x142b774d0.
SettingT<GameSettingCollection> fMotionBlurIntensity("fMotionBlurIntensity", 50.0f);

// @f4 0x142b77510
// src: PC_PDB_2019 0x1429e5f40: fMotionBlurMaxBlur. One definition, two functions: its dynamic initializer 0x1429e5f40 and its atexit
// destructor 0x142b77510.
SettingT<GameSettingCollection> fMotionBlurMaxBlur("fMotionBlurMaxBlur", 0.01f);

// @f4 0x142b77550
// src: PC_PDB_2019 0x1429e5fb0: fMountedMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e5fb0 and its atexit
// destructor 0x142b77550.
SettingT<GameSettingCollection> fMountedMaxLookingDown("fMountedMaxLookingDown", 40.0f);

// @f4 0x142b77590
// src: PC_PDB_2019 0x1429e6020: fNormalizedSpeedForPlayerToPathToFurnitureS. One definition, two functions: its dynamic initializer 0x1429e6020 and its atexit
// destructor 0x142b77590.
SettingT<GameSettingCollection> fNormalizedSpeedForPlayerToPathToFurnitureS("fNormalizedSpeedForPlayerToPathToFurniture", 1.5f);

// @f4 0x142b775d0
// src: PC_PDB_2019 0x1429e6090: fObjectVisibilityExtentsOffset. One definition, two functions: its dynamic initializer 0x1429e6090 and its atexit
// destructor 0x142b775d0.
SettingT<GameSettingCollection> fObjectVisibilityExtentsOffset("fObjectVisibilityExtentsOffset", 16.0f);

// @f4 0x142b77610
// src: PC_PDB_2019 0x1429e6100: fObjectWeightPickupDetectionMult. One definition, two functions: its dynamic initializer 0x1429e6100 and its atexit
// destructor 0x142b77610.
SettingT<GameSettingCollection> fObjectWeightPickupDetectionMult("fObjectWeightPickupDetectionMult", 1.0f);

// @f4 0x142b77650
// src: PC_PDB_2019 0x1429e6170: fPerceptionMult. One definition, two functions: its dynamic initializer 0x1429e6170 and its atexit
// destructor 0x142b77650.
SettingT<GameSettingCollection> fPerceptionMult("fPerceptionMult", 400.0f);

// @f4 0x142b77690
// src: PC_PDB_2019 0x1429e61e0: fPickLevelBase. One definition, two functions: its dynamic initializer 0x1429e61e0 and its atexit
// destructor 0x142b77690.
SettingT<GameSettingCollection> fPickLevelBase("fPickLevelBase", 0.0f);

// @f4 0x142b776d0
// src: PC_PDB_2019 0x1429e6250: fPickLevelMult. One definition, two functions: its dynamic initializer 0x1429e6250 and its atexit
// destructor 0x142b776d0.
SettingT<GameSettingCollection> fPickLevelMult("fPickLevelMult", 0.0f);

// @f4 0x142b77710
// src: PC_PDB_2019 0x1429e62c0: fPickNumBase. One definition, two functions: its dynamic initializer 0x1429e62c0 and its atexit
// destructor 0x142b77710.
SettingT<GameSettingCollection> fPickNumBase("fPickNumBase", 1.0f);

// @f4 0x142b77750
// src: PC_PDB_2019 0x1429e6330: fPickNumMult. One definition, two functions: its dynamic initializer 0x1429e6330 and its atexit
// destructor 0x142b77750.
SettingT<GameSettingCollection> fPickNumMult("fPickNumMult", 0.1f);

// @f4 0x142b77790
// src: PC_PDB_2019 0x1429e63a0: fPickPocketActorSkillBase. One definition, two functions: its dynamic initializer 0x1429e63a0 and its atexit
// destructor 0x142b77790.
SettingT<GameSettingCollection> fPickPocketActorSkillBase("fPickPocketActorSkillBase", 50.0f);

// @f4 0x142b777d0
// src: PC_PDB_2019 0x1429e6410: fPickPocketActorSkillMult. One definition, two functions: its dynamic initializer 0x1429e6410 and its atexit
// destructor 0x142b777d0.
SettingT<GameSettingCollection> fPickPocketActorSkillMult("fPickPocketActorSkillMult", 5.0f);

// @f4 0x142b77810
// src: PC_PDB_2019 0x1429e6480: fPickPocketAmountBase. One definition, two functions: its dynamic initializer 0x1429e6480 and its atexit
// destructor 0x142b77810.
SettingT<GameSettingCollection> fPickPocketAmountBase("fPickPocketAmountBase", 0.0f);

// @f4 0x142b77850
// src: PC_PDB_2019 0x1429e64f0: fPickPocketAmountMult. One definition, two functions: its dynamic initializer 0x1429e64f0 and its atexit
// destructor 0x142b77850.
SettingT<GameSettingCollection> fPickPocketAmountMult("fPickPocketAmountMult", -0.25f);

// @f4 0x142b77890
// src: PC_PDB_2019 0x1429e6560: fPickPocketDetected. One definition, two functions: its dynamic initializer 0x1429e6560 and its atexit
// destructor 0x142b77890.
SettingT<GameSettingCollection> fPickPocketDetected("fPickPocketDetected", 25.0f);

// @f4 0x142b778d0
// src: PC_PDB_2019 0x1429e65d0: fPickPocketMaxChance. One definition, two functions: its dynamic initializer 0x1429e65d0 and its atexit
// destructor 0x142b778d0.
SettingT<GameSettingCollection> fPickPocketMaxChance("fPickPocketMaxChance", 95.0f);

// @f4 0x142b77910
// src: PC_PDB_2019 0x1429e6640: fPickPocketMinChance. One definition, two functions: its dynamic initializer 0x1429e6640 and its atexit
// destructor 0x142b77910.
SettingT<GameSettingCollection> fPickPocketMinChance("fPickPocketMinChance", 5.0f);

// @f4 0x142b77950
// src: PC_PDB_2019 0x1429e66b0: fPickPocketPlaceChanceMult. One definition, two functions: its dynamic initializer 0x1429e66b0 and its atexit
// destructor 0x142b77950.
SettingT<GameSettingCollection> fPickPocketPlaceChanceMult("fPickPocketPlantChanceMult", 1.0f);

// @f4 0x142b77990
// src: PC_PDB_2019 0x1429e6720: fPickPocketTargetSkillBase. One definition, two functions: its dynamic initializer 0x1429e6720 and its atexit
// destructor 0x142b77990.
SettingT<GameSettingCollection> fPickPocketTargetSkillBase("fPickPocketTargetSkillBase", 0.0f);

// @f4 0x142b779d0
// src: PC_PDB_2019 0x1429e6790: fPickPocketTargetSkillMult. One definition, two functions: its dynamic initializer 0x1429e6790 and its atexit
// destructor 0x142b779d0.
SettingT<GameSettingCollection> fPickPocketTargetSkillMult("fPickPocketTargetSkillMult", -5.0f);

// @f4 0x142b77a10
// src: PC_PDB_2019 0x1429e6800: fPickPocketWeightBase. One definition, two functions: its dynamic initializer 0x1429e6800 and its atexit
// destructor 0x142b77a10.
SettingT<GameSettingCollection> fPickPocketWeightBase("fPickPocketWeightBase", 0.0f);

// @f4 0x142b77a50
// src: PC_PDB_2019 0x1429e6870: fPickPocketWeightMult. One definition, two functions: its dynamic initializer 0x1429e6870 and its atexit
// destructor 0x142b77a50.
SettingT<GameSettingCollection> fPickPocketWeightMult("fPickPocketWeightMult", -0.5f);

// @f4 0x142b77a90
// src: PC_PDB_2019 0x1429e68e0: fPickSpring1. One definition, two functions: its dynamic initializer 0x1429e68e0 and its atexit
// destructor 0x142b77a90.
SettingT<GameSettingCollection> fPickSpring1("fPickSpring1", 5.0f);

// @f4 0x142b77ad0
// src: PC_PDB_2019 0x1429e6950: fPickSpring2. One definition, two functions: its dynamic initializer 0x1429e6950 and its atexit
// destructor 0x142b77ad0.
SettingT<GameSettingCollection> fPickSpring2("fPickSpring2", 4.0f);

// @f4 0x142b77b10
// src: PC_PDB_2019 0x1429e69c0: fPickSpring3. One definition, two functions: its dynamic initializer 0x1429e69c0 and its atexit
// destructor 0x142b77b10.
SettingT<GameSettingCollection> fPickSpring3("fPickSpring3", 3.0f);

// @f4 0x142b77b50
// src: PC_PDB_2019 0x1429e6a30: fPickSpring4. One definition, two functions: its dynamic initializer 0x1429e6a30 and its atexit
// destructor 0x142b77b50.
SettingT<GameSettingCollection> fPickSpring4("fPickSpring4", 2.0f);

// @f4 0x142b77b90
// src: PC_PDB_2019 0x1429e6aa0: fPickSpring5. One definition, two functions: its dynamic initializer 0x1429e6aa0 and its atexit
// destructor 0x142b77b90.
SettingT<GameSettingCollection> fPickSpring5("fPickSpring5", 1.0f);

// @f4 0x142b77bd0
// src: PC_PDB_2019 0x1429e6b10: fPickUpWeaponDelay. One definition, two functions: its dynamic initializer 0x1429e6b10 and its atexit
// destructor 0x142b77bd0.
SettingT<GameSettingCollection> fPickUpWeaponDelay("fPickUpWeaponDelay", 0.8f);

// @f4 0x142b77c10
// src: PC_PDB_2019 0x1429e6b80: fPlayerBaseSneakPerkMult. One definition, two functions: its dynamic initializer 0x1429e6b80 and its atexit
// destructor 0x142b77c10.
SettingT<GameSettingCollection> fPlayerBaseSneakPerkMult("fPlayerBaseSneakPerkMult", 10.0f);

// @f4 0x142b77c50
// src: PC_PDB_2019 0x1429e6bf0: fPlayerDeathReloadTime. One definition, two functions: its dynamic initializer 0x1429e6bf0 and its atexit
// destructor 0x142b77c50.
SettingT<GameSettingCollection> fPlayerDeathReloadTime("fPlayerDeathReloadTime", 5.0f);

// @f4 0x142b77c90
// src: PC_PDB_2019 0x1429e6c60: fPlayerDetectionSkillMult. One definition, two functions: its dynamic initializer 0x1429e6c60 and its atexit
// destructor 0x142b77c90.
SettingT<GameSettingCollection> fPlayerDetectionSkillMult("fPlayerDetectionSkillMult", 0.4f);

// @f4 0x142b77cd0
// src: PC_PDB_2019 0x1429e6cd0: fPlayerDetectionSneakBase. One definition, two functions: its dynamic initializer 0x1429e6cd0 and its atexit
// destructor 0x142b77cd0.
SettingT<GameSettingCollection> fPlayerDetectionSneakBase("fPlayerDetectionSneakBase", 0.0f);

// @f4 0x142b77d10
// src: PC_PDB_2019 0x1429e6d40: fPlayerDetectionSneakMult. One definition, two functions: its dynamic initializer 0x1429e6d40 and its atexit
// destructor 0x142b77d10.
SettingT<GameSettingCollection> fPlayerDetectionSneakMult("fPlayerDetectionSneakMult", 1.0f);

// @f4 0x142b77d50
// src: PC_PDB_2019 0x1429e6db0: fPlayerGreetingSameActorTimer. One definition, two functions: its dynamic initializer 0x1429e6db0 and its atexit
// destructor 0x142b77d50.
SettingT<GameSettingCollection> fPlayerGreetingSameActorTimer("fPlayerGreetingSameActorTimer", 2.0f);

// @f4 0x142b77d90
// src: PC_PDB_2019 0x1429e6e20: fPlayerMobilityBothLegsCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e20 and its atexit
// destructor 0x142b77d90.
SettingT<GameSettingCollection> fPlayerMobilityBothLegsCrippledSpeedMult("fPlayerMobilityBothLegsCrippledSpeedMult", 0.4f);

// @f4 0x142b77dd0
// src: PC_PDB_2019 0x1429e6e90: fPlayerMobilityOneLegCrippledSpeedMult. One definition, two functions: its dynamic initializer 0x1429e6e90 and its atexit
// destructor 0x142b77dd0.
SettingT<GameSettingCollection> fPlayerMobilityOneLegCrippledSpeedMult("fPlayerMobilityOneLegCrippledSpeedMult", 0.5f);

// @f4 0x142b77e10
// src: PC_PDB_2019 0x1429e6f00: fPlayerTeleportFadeSeconds. One definition, two functions: its dynamic initializer 0x1429e6f00 and its atexit
// destructor 0x142b77e10.
SettingT<GameSettingCollection> fPlayerTeleportFadeSeconds("fPlayerTeleportFadeSeconds", 0.001f);

// @f4 0x142b77e50
// src: PC_PDB_2019 0x1429e6f70: fRadiationHealthCurve. One definition, two functions: its dynamic initializer 0x1429e6f70 and its atexit
// destructor 0x142b77e50.
SettingT<GameSettingCollection> fRadiationHealthCurve("fRadiationHealthCurve", 1.0f);

// @f4 0x142b77e90
// src: PC_PDB_2019 0x1429e6fe0: fRadiationHealthMin. One definition, two functions: its dynamic initializer 0x1429e6fe0 and its atexit
// destructor 0x142b77e90.
SettingT<GameSettingCollection> fRadiationHealthMin("fRadiationHealthMin", 0.0f);

// @f4 0x142b77ed0
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);

// @f4 0x142b77f10
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);

// @f4 0x142b77f50
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);

// @f4 0x142b77f90
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);

// @f4 0x142b77fd0
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);

// @f4 0x142b78010
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);

// @f4 0x142b78050
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);

// @f4 0x142b78090
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);

// @f4 0x142b780d0
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);

// @f4 0x142b78110
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);

// @f4 0x142b78150
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);

// @f4 0x142b78190
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);

// @f4 0x142b781d0
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);

// @f4 0x142b78210
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);

// @f4 0x142b78250
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);

// @f4 0x142b78290
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);

// @f4 0x142b782d0
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);

// @f4 0x142b78310
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);

// @f4 0x142b78350
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);

// @f4 0x142b78390
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);

// @f4 0x142b783d0
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);

// @f4 0x142b78410
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);

// @f4 0x142b78450
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);

// @f4 0x142b78490
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);

// @f4 0x142b784d0
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);

// @f4 0x142b78510
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);

// @f4 0x142b78550
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);

// @f4 0x142b78590
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);

// @f4 0x142b785d0
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);

// @f4 0x142b78610
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);

// @f4 0x142b78650
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);

// @f4 0x142b78690
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);

// @f4 0x142b786d0
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);

// @f4 0x142b78710
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);

// @f4 0x142b78750
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);

// @f4 0x142b78790
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);

// @f4 0x142b787d0
// src: PC_PDB_2019 0x1429e8010: fSandboxEnergyMultWandering. One definition, two functions: its dynamic initializer 0x1429e8010 and its atexit
// destructor 0x142b787d0.
SettingT<GameSettingCollection> fSandboxEnergyMultWandering("fSandboxEnergyMultWandering", 0.2f);

// @f4 0x142b78810
// src: PC_PDB_2019 0x1429e8080: fSandboxGoalTooCloseToPlayer. One definition, two functions: its dynamic initializer 0x1429e8080 and its atexit
// destructor 0x142b78810.
SettingT<GameSettingCollection> fSandboxGoalTooCloseToPlayer("fSandboxGoalTooCloseToPlayer", 50.0f);

// @f4 0x142b78850
// src: PC_PDB_2019 0x1429e80f0: fSandboxLunchMax. One definition, two functions: its dynamic initializer 0x1429e80f0 and its atexit
// destructor 0x142b78850.
SettingT<GameSettingCollection> fSandboxLunchMax("fSandboxLunchMax", 12.5f);

// @f4 0x142b78890
// src: PC_PDB_2019 0x1429e8160: fSandboxLunchMin. One definition, two functions: its dynamic initializer 0x1429e8160 and its atexit
// destructor 0x142b78890.
SettingT<GameSettingCollection> fSandboxLunchMin("fSandboxLunchMin", 11.5f);

// @f4 0x142b788d0
// src: PC_PDB_2019 0x1429e81d0: fSandboxMealDurationMax. One definition, two functions: its dynamic initializer 0x1429e81d0 and its atexit
// destructor 0x142b788d0.
SettingT<GameSettingCollection> fSandboxMealDurationMax("fSandboxMealDurationMax", 0.25f);

// @f4 0x142b78910
// src: PC_PDB_2019 0x1429e8240: fSandboxMealDurationMin. One definition, two functions: its dynamic initializer 0x1429e8240 and its atexit
// destructor 0x142b78910.
SettingT<GameSettingCollection> fSandboxMealDurationMin("fSandboxMealDurationMin", 0.1f);

// @f4 0x142b78950
// src: PC_PDB_2019 0x1429e82b0: fSandboxSleepDurationMax. One definition, two functions: its dynamic initializer 0x1429e82b0 and its atexit
// destructor 0x142b78950.
SettingT<GameSettingCollection> fSandboxSleepDurationMax("fSandboxSleepDurationMax", 10.0f);

// @f4 0x142b78990
// src: PC_PDB_2019 0x1429e8320: fSandboxSleepDurationMin. One definition, two functions: its dynamic initializer 0x1429e8320 and its atexit
// destructor 0x142b78990.
SettingT<GameSettingCollection> fSandboxSleepDurationMin("fSandboxSleepDurationMin", 6.0f);

// @f4 0x142b789d0
// src: PC_PDB_2019 0x1429e8390: fSandboxSleepStartMax. One definition, two functions: its dynamic initializer 0x1429e8390 and its atexit
// destructor 0x142b789d0.
SettingT<GameSettingCollection> fSandboxSleepStartMax("fSandboxSleepStartMax", 1.0f);

// @f4 0x142b78a10
// src: PC_PDB_2019 0x1429e8400: fSandboxSleepStartMin. One definition, two functions: its dynamic initializer 0x1429e8400 and its atexit
// destructor 0x142b78a10.
SettingT<GameSettingCollection> fSandboxSleepStartMin("fSandboxSleepStartMin", 19.0f);

// @f4 0x142b78a50
// src: PC_PDB_2019 0x1429e8470: fSceneFillerMaxDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e8470 and its atexit
// destructor 0x142b78a50.
SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer("fSceneFillerMaxDistFromPlayer", 1000.0f);

// @f4 0x142b78a90
// src: PC_PDB_2019 0x1429e84e0: fSceneFillerMinDistFromPlayer. One definition, two functions: its dynamic initializer 0x1429e84e0 and its atexit
// destructor 0x142b78a90.
SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer("fSceneFillerMinDistFromPlayer", 100.0f);

// @f4 0x142b78ad0
// src: PC_PDB_2019 0x1429e8550: fSceneFillerSecondsAfterRepositionBeforeNextReposition. One definition, two functions: its dynamic initializer 0x1429e8550 and its atexit
// destructor 0x142b78ad0.
SettingT<GameSettingCollection> fSceneFillerSecondsAfterRepositionBeforeNextReposition("fSceneFillerSecondsAfterRepositionBeforeNextReposition", 2.0f);

// @f4 0x142b78b10
// src: PC_PDB_2019 0x1429e85c0: fSceneFillerSecondsOffscreenBeforeReposition. One definition, two functions: its dynamic initializer 0x1429e85c0 and its atexit
// destructor 0x142b78b10.
SettingT<GameSettingCollection> fSceneFillerSecondsOffscreenBeforeReposition("fSceneFillerTimeOffscreenBeforeReposition", 4.0f);

// @f4 0x142b78b50
// src: PC_PDB_2019 0x1429e8630: fSittingMaxLookingDown. One definition, two functions: its dynamic initializer 0x1429e8630 and its atexit
// destructor 0x142b78b50.
SettingT<GameSettingCollection> fSittingMaxLookingDown("fSittingMaxLookingDown", 40.0f);

// @f4 0x142b78b90
// src: PC_PDB_2019 0x1429e86e0: fSmallBumpSpeed. One definition, two functions: its dynamic initializer 0x1429e86e0 and its atexit
// destructor 0x142b78b90.
SettingT<GameSettingCollection> fSmallBumpSpeed("fSmallBumpSpeed", 300.0f);

// @f4 0x142b78bd0
// src: PC_PDB_2019 0x1429e8750: fSneakActionMult. One definition, two functions: its dynamic initializer 0x1429e8750 and its atexit
// destructor 0x142b78bd0.
SettingT<GameSettingCollection> fSneakActionMult("fSneakActionMult", 1.0f);

// @f4 0x142b78c10
// src: PC_PDB_2019 0x1429e87c0: fSneakAgilitySkillMax. One definition, two functions: its dynamic initializer 0x1429e87c0 and its atexit
// destructor 0x142b78c10.
SettingT<GameSettingCollection> fSneakAgilitySkillMax("fSneakAgilitySkillMax", 50.0f);

// @f4 0x142b78c50
// src: PC_PDB_2019 0x1429e8830: fSneakAgilitySkillMin. One definition, two functions: its dynamic initializer 0x1429e8830 and its atexit
// destructor 0x142b78c50.
SettingT<GameSettingCollection> fSneakAgilitySkillMin("fSneakAgilitySkillMin", 0.0f);

// @f4 0x142b78c90
// src: PC_PDB_2019 0x1429e88a0: fSneakAlertMod. One definition, two functions: its dynamic initializer 0x1429e88a0 and its atexit
// destructor 0x142b78c90.
SettingT<GameSettingCollection> fSneakAlertMod("fSneakAlertMod", 0.0f);

// @f4 0x142b78cd0
// src: PC_PDB_2019 0x1429e8910: fSneakAmbushNonTargetMod. One definition, two functions: its dynamic initializer 0x1429e8910 and its atexit
// destructor 0x142b78cd0.
SettingT<GameSettingCollection> fSneakAmbushNonTargetMod("fSneakAmbushNonTargetMod", -0.25f);

// @f4 0x142b78d10
// src: PC_PDB_2019 0x1429e8980: fSneakAmbushTargetMod. One definition, two functions: its dynamic initializer 0x1429e8980 and its atexit
// destructor 0x142b78d10.
SettingT<GameSettingCollection> fSneakAmbushTargetMod("fSneakAmbushTargetMod", 0.5f);

// @f4 0x142b78d50
// src: PC_PDB_2019 0x1429e89f0: fSneakCombatMod. One definition, two functions: its dynamic initializer 0x1429e89f0 and its atexit
// destructor 0x142b78d50.
SettingT<GameSettingCollection> fSneakCombatMod("fSneakCombatMod", -0.4f);

// @f4 0x142b78d90
// src: PC_PDB_2019 0x1429e8a60: fSneakDetectionSizeLarge. One definition, two functions: its dynamic initializer 0x1429e8a60 and its atexit
// destructor 0x142b78d90.
SettingT<GameSettingCollection> fSneakDetectionSizeLarge("fSneakDetectionSizeLarge", 1.5f);

// @f4 0x142b78dd0
// src: PC_PDB_2019 0x1429e8ad0: fSneakDetectionSizeNormal. One definition, two functions: its dynamic initializer 0x1429e8ad0 and its atexit
// destructor 0x142b78dd0.
SettingT<GameSettingCollection> fSneakDetectionSizeNormal("fSneakDetectionSizeNormal", 1.0f);

// @f4 0x142b78e10
// src: PC_PDB_2019 0x1429e8b40: fSneakDetectionSizeSmall. One definition, two functions: its dynamic initializer 0x1429e8b40 and its atexit
// destructor 0x142b78e10.
SettingT<GameSettingCollection> fSneakDetectionSizeSmall("fSneakDetectionSizeSmall", 0.5f);

// @f4 0x142b78e50
// src: PC_PDB_2019 0x1429e8bb0: fSneakDetectionSizeVeryLarge. One definition, two functions: its dynamic initializer 0x1429e8bb0 and its atexit
// destructor 0x142b78e50.
SettingT<GameSettingCollection> fSneakDetectionSizeVeryLarge("fSneakDetectionSizeVeryLarge", 2.0f);

// @f4 0x142b78e90
// src: PC_PDB_2019 0x1429e8c20: fSneakDistanceAttenuationExponent. One definition, two functions: its dynamic initializer 0x1429e8c20 and its atexit
// destructor 0x142b78e90.
SettingT<GameSettingCollection> fSneakDistanceAttenuationExponent("fSneakDistanceAttenuationExponent", 2.0f);

// @f4 0x142b78ed0
// src: PC_PDB_2019 0x1429e8c90: fSneakEquippedWeightBase. One definition, two functions: its dynamic initializer 0x1429e8c90 and its atexit
// destructor 0x142b78ed0.
SettingT<GameSettingCollection> fSneakEquippedWeightBase("fSneakEquippedWeightBase", 12.0f);

// @f4 0x142b78f10
// src: PC_PDB_2019 0x1429e8d00: fSneakEquippedWeightMult. One definition, two functions: its dynamic initializer 0x1429e8d00 and its atexit
// destructor 0x142b78f10.
SettingT<GameSettingCollection> fSneakEquippedWeightMult("fSneakEquippedWeightMult", 0.5f);

// @f4 0x142b78f50
// src: PC_PDB_2019 0x1429e8d70: fSneakExteriorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8d70 and its atexit
// destructor 0x142b78f50.
SettingT<GameSettingCollection> fSneakExteriorDistanceMult("fSneakExteriorDistanceMult", 1.25f);

// @f4 0x142b78f90
// src: PC_PDB_2019 0x1429e8de0: fSneakFlyingDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8de0 and its atexit
// destructor 0x142b78f90.
SettingT<GameSettingCollection> fSneakFlyingDistanceMult("fSneakFlyingDistanceMult", 3.0f);

// @f4 0x142b78fd0
// src: PC_PDB_2019 0x1429e8e50: fSneakLargeActorDistanceMult. One definition, two functions: its dynamic initializer 0x1429e8e50 and its atexit
// destructor 0x142b78fd0.
SettingT<GameSettingCollection> fSneakLargeActorDistanceMult("fSneakLargeActorDistanceMult", 1.0f);

// @f4 0x142b79010
// src: PC_PDB_2019 0x1429e8ec0: fSneakLightExteriorMult. One definition, two functions: its dynamic initializer 0x1429e8ec0 and its atexit
// destructor 0x142b79010.
SettingT<GameSettingCollection> fSneakLightExteriorMult("fSneakLightExteriorMult", 0.5f);

// @f4 0x142b79050
// src: PC_PDB_2019 0x1429e8f30: fSneakLightMoveMult. One definition, two functions: its dynamic initializer 0x1429e8f30 and its atexit
// destructor 0x142b79050.
SettingT<GameSettingCollection> fSneakLightMoveMult("fSneakLightMoveMult", 0.2f);

// @f4 0x142b79090
// src: PC_PDB_2019 0x1429e8fa0: fSneakLightMult. One definition, two functions: its dynamic initializer 0x1429e8fa0 and its atexit
// destructor 0x142b79090.
SettingT<GameSettingCollection> fSneakLightMult("fSneakLightMult", 0.33f);

// @f4 0x142b790d0
// src: PC_PDB_2019 0x1429e9010: fSneakLightRunMult. One definition, two functions: its dynamic initializer 0x1429e9010 and its atexit
// destructor 0x142b790d0.
SettingT<GameSettingCollection> fSneakLightRunMult("fSneakLightRunMult", 0.4f);

// @f4 0x142b79110
// src: PC_PDB_2019 0x1429e9080: fSneakMaxDistance. One definition, two functions: its dynamic initializer 0x1429e9080 and its atexit
// destructor 0x142b79110.
SettingT<GameSettingCollection> fSneakMaxDistance("fSneakMaxDistance", 4096.0f);

// @f4 0x142b79150
// src: PC_PDB_2019 0x1429e90f0: fSneakNoticedMin. One definition, two functions: its dynamic initializer 0x1429e90f0 and its atexit
// destructor 0x142b79150.
SettingT<GameSettingCollection> fSneakNoticedMin("fSneakNoticedMin", 0.0f);

// @f4 0x142b79190
// src: PC_PDB_2019 0x1429e9160: fSneakPerceptionSkillMax. One definition, two functions: its dynamic initializer 0x1429e9160 and its atexit
// destructor 0x142b79190.
SettingT<GameSettingCollection> fSneakPerceptionSkillMax("fSneakPerceptionSkillMax", 90.0f);

// @f4 0x142b791d0
// src: PC_PDB_2019 0x1429e91d0: fSneakPerceptionSkillMin. One definition, two functions: its dynamic initializer 0x1429e91d0 and its atexit
// destructor 0x142b791d0.
SettingT<GameSettingCollection> fSneakPerceptionSkillMin("fSneakPerceptionSkillMin", 10.0f);

// @f4 0x142b79210
// src: PC_PDB_2019 0x1429e9240: fSneakRunningMult. One definition, two functions: its dynamic initializer 0x1429e9240 and its atexit
// destructor 0x142b79210.
SettingT<GameSettingCollection> fSneakRunningMult("fSneakRunningMult", 2.0f);

// @f4 0x142b79250
// src: PC_PDB_2019 0x1429e92b0: fSneakSizeBase. One definition, two functions: its dynamic initializer 0x1429e92b0 and its atexit
// destructor 0x142b79250.
SettingT<GameSettingCollection> fSneakSizeBase("fSneakSizeBase", 20.0f);

// @f4 0x142b79290
// src: PC_PDB_2019 0x1429e9320: fSneakSkillMovementMult. One definition, two functions: its dynamic initializer 0x1429e9320 and its atexit
// destructor 0x142b79290.
SettingT<GameSettingCollection> fSneakSkillMovementMult("fSneakSkillMovementMult", 0.25f);

// @f4 0x142b792d0
// src: PC_PDB_2019 0x1429e9390: fSneakSkillMult. One definition, two functions: its dynamic initializer 0x1429e9390 and its atexit
// destructor 0x142b792d0.
SettingT<GameSettingCollection> fSneakSkillMult("fSneakSkillMult", 0.5f);

// @f4 0x142b79310
// src: PC_PDB_2019 0x1429e9400: fSneakSleepBonus. One definition, two functions: its dynamic initializer 0x1429e9400 and its atexit
// destructor 0x142b79310.
SettingT<GameSettingCollection> fSneakSleepBonus("fSneakSleepBonus", 0.0f);

// @f4 0x142b79350
// src: PC_PDB_2019 0x1429e9470: fSneakSleepMod. One definition, two functions: its dynamic initializer 0x1429e9470 and its atexit
// destructor 0x142b79350.
SettingT<GameSettingCollection> fSneakSleepMod("fSneakSleepMod", 0.0f);

// @f4 0x142b79390
// src: PC_PDB_2019 0x1429e94e0: fSneakSoundBaseValue. One definition, two functions: its dynamic initializer 0x1429e94e0 and its atexit
// destructor 0x142b79390.
SettingT<GameSettingCollection> fSneakSoundBaseValue("fSneakSoundBaseValue", -20.0f);

// @f4 0x142b793d0
// src: PC_PDB_2019 0x1429e9550: fSneakSoundLosMult. One definition, two functions: its dynamic initializer 0x1429e9550 and its atexit
// destructor 0x142b793d0.
SettingT<GameSettingCollection> fSneakSoundLosMult("fSneakSoundLosMult", 0.3f);

// @f4 0x142b79410
// src: PC_PDB_2019 0x1429e95c0: fSneakSoundRatingMult. One definition, two functions: its dynamic initializer 0x1429e95c0 and its atexit
// destructor 0x142b79410.
SettingT<GameSettingCollection> fSneakSoundRatingMult("fSneakSoundRatingMult", 0.025f);

// @f4 0x142b79450
// src: PC_PDB_2019 0x1429e9630: fSneakSoundsMult. One definition, two functions: its dynamic initializer 0x1429e9630 and its atexit
// destructor 0x142b79450.
SettingT<GameSettingCollection> fSneakSoundsMult("fSneakSoundsMult", 1.0f);

// @f4 0x142b79490
// src: PC_PDB_2019 0x1429e96a0: fSneakStealthBoyMult. One definition, two functions: its dynamic initializer 0x1429e96a0 and its atexit
// destructor 0x142b79490.
SettingT<GameSettingCollection> fSneakStealthBoyMult("fSneakStealthBoyMult", 0.0f);

// @f4 0x142b794d0
// src: PC_PDB_2019 0x1429e9710: fSneakTargetObservedDistanceMult. One definition, two functions: its dynamic initializer 0x1429e9710 and its atexit
// destructor 0x142b794d0.
SettingT<GameSettingCollection> fSneakTargetObservedDistanceMult("fSneakTargetObservedDistanceMult", 1.25f);

// @f4 0x142b79510
// src: PC_PDB_2019 0x1429e9780: fSneakVisualBaseValue. One definition, two functions: its dynamic initializer 0x1429e9780 and its atexit
// destructor 0x142b79510.
SettingT<GameSettingCollection> fSneakVisualBaseValue("fSneakVisualBaseValue", -20.0f);

// @f4 0x142b79550
// src: PC_PDB_2019 0x1429e97f0: fSneakVisualCoverMod. One definition, two functions: its dynamic initializer 0x1429e97f0 and its atexit
// destructor 0x142b79550.
SettingT<GameSettingCollection> fSneakVisualCoverMod("fSneakVisualCoverMod", 0.5f);

// @f4 0x142b79590
// src: PC_PDB_2019 0x1429e9860: fSneakVisualMinAngle. One definition, two functions: its dynamic initializer 0x1429e9860 and its atexit
// destructor 0x142b79590.
SettingT<GameSettingCollection> fSneakVisualMinAngle("fSneakVisualMinAngle", 45.0f);

// @f4 0x142b795d0
// src: PC_PDB_2019 0x1429e98d0: fSneakVisualMinDistanceMax. One definition, two functions: its dynamic initializer 0x1429e98d0 and its atexit
// destructor 0x142b795d0.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMax("fSneakVisualMinDistanceMax", 300.0f);

// @f4 0x142b79610
// src: PC_PDB_2019 0x1429e9940: fSneakVisualMinDistanceMin. One definition, two functions: its dynamic initializer 0x1429e9940 and its atexit
// destructor 0x142b79610.
SettingT<GameSettingCollection> fSneakVisualMinDistanceMin("fSneakVisualMinDistanceMin", 150.0f);

// @f4 0x142b79650
// src: PC_PDB_2019 0x1429e99b0: fSneakVisualMinValue. One definition, two functions: its dynamic initializer 0x1429e99b0 and its atexit
// destructor 0x142b79650.
SettingT<GameSettingCollection> fSneakVisualMinValue("fSneakVisualMinValue", 25.0f);

// @f4 0x142b79690
// src: PC_PDB_2019 0x1429e9a20: fSneakVisualRatingMult. One definition, two functions: its dynamic initializer 0x1429e9a20 and its atexit
// destructor 0x142b79690.
SettingT<GameSettingCollection> fSneakVisualRatingMult("fSneakVisualRatingMult", 0.025f);

// @f4 0x142b796d0
// src: PC_PDB_2019 0x1429e9a90: fSortActorDistanceListTimer. One definition, two functions: its dynamic initializer 0x1429e9a90 and its atexit
// destructor 0x142b796d0.
SettingT<GameSettingCollection> fSortActorDistanceListTimer("fSortActorDistanceListTimer", 3.0f);

// @f4 0x142b79710
// src: PC_PDB_2019 0x1429e9b00: fSpeechcraftFavorMax. One definition, two functions: its dynamic initializer 0x1429e9b00 and its atexit
// destructor 0x142b79710.
SettingT<GameSettingCollection> fSpeechcraftFavorMax("fSpeechcraftFavorMax", 1.0f);

// @f4 0x142b79750
// src: PC_PDB_2019 0x1429e9b70: fSpeechcraftFavorMin. One definition, two functions: its dynamic initializer 0x1429e9b70 and its atexit
// destructor 0x142b79750.
SettingT<GameSettingCollection> fSpeechcraftFavorMin("fSpeechcraftFavorMin", 0.5f);

// @f4 0x142b79790
// src: PC_PDB_2019 0x1429e9be0: fSpellCastingDetectionHitActorMod. One definition, two functions: its dynamic initializer 0x1429e9be0 and its atexit
// destructor 0x142b79790.
SettingT<GameSettingCollection> fSpellCastingDetectionHitActorMod("fSpellCastingDetectionHitActorMod", 40.0f);

// @f4 0x142b797d0
// src: PC_PDB_2019 0x1429e9c50: fSpellCastingDetectionMod. One definition, two functions: its dynamic initializer 0x1429e9c50 and its atexit
// destructor 0x142b797d0.
SettingT<GameSettingCollection> fSpellCastingDetectionMod("fSpellCastingDetectionMod", 10.0f);

// @f4 0x142b79810
// src: PC_PDB_2019 0x1429e9cc0: fStaminaRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e9cc0 and its atexit
// destructor 0x142b79810.
SettingT<GameSettingCollection> fStaminaRegenDelayMax("fStaminaRegenDelayMax", 5.0f);

// @f4 0x142b79850
// src: PC_PDB_2019 0x1429e9d30: fSummonedCreatureFadeOutSeconds. One definition, two functions: its dynamic initializer 0x1429e9d30 and its atexit
// destructor 0x142b79850.
SettingT<GameSettingCollection> fSummonedCreatureFadeOutSeconds("fSummonedCreatureFadeOutSeconds", 3.0f);

// @f4 0x142b79890
// src: PC_PDB_2019 0x1429e9da0: fSummonedCreatureMaxFollowDist. One definition, two functions: its dynamic initializer 0x1429e9da0 and its atexit
// destructor 0x142b79890.
SettingT<GameSettingCollection> fSummonedCreatureMaxFollowDist("fSummonedCreatureMaxFollowDist", 400.0f);

// @f4 0x142b798d0
// src: PC_PDB_2019 0x1429e9e10: fSummonedCreatureMinFollowDist. One definition, two functions: its dynamic initializer 0x1429e9e10 and its atexit
// destructor 0x142b798d0.
SettingT<GameSettingCollection> fSummonedCreatureMinFollowDist("fSummonedCreatureMinFollowDist", 200.0f);

// @f4 0x142b79910
// src: PC_PDB_2019 0x1429e9e80: fTakeBackTimerSetting. One definition, two functions: its dynamic initializer 0x1429e9e80 and its atexit
// destructor 0x142b79910.
SettingT<GameSettingCollection> fTakeBackTimerSetting("fTakeBackTimerSetting", 20.0f);

// @f4 0x142b79950
// src: PC_PDB_2019 0x1429e9ef0: fTeammateAggroOnDistancefromPlayer. One definition, two functions: its dynamic initializer 0x1429e9ef0 and its atexit
// destructor 0x142b79950.
SettingT<GameSettingCollection> fTeammateAggroOnDistancefromPlayer("fTeammateAggroOnDistancefromPlayer", 4000.0f);

// @f4 0x142b79990
// src: PC_PDB_2019 0x1429e9f60: fTeleportDoorActivateDelayTimer. One definition, two functions: its dynamic initializer 0x1429e9f60 and its atexit
// destructor 0x142b79990.
SettingT<GameSettingCollection> fTeleportDoorActivateDelayTimer("fTeleportDoorActivateDelayTimer", 0.0f);

// @f4 0x142b799d0
// src: PC_PDB_2019 0x1429e9fd0: fTeleportDoorActivatePlayerBusyTimer. One definition, two functions: its dynamic initializer 0x1429e9fd0 and its atexit
// destructor 0x142b799d0.
SettingT<GameSettingCollection> fTeleportDoorActivatePlayerBusyTimer("fTeleportDoorActivatePlayerBusyTimer", 7.0f);

// @f4 0x142b79a10
// src: PC_PDB_2019 0x1429ea040: fTimeBetweenIdleChatter. One definition, two functions: its dynamic initializer 0x1429ea040 and its atexit
// destructor 0x142b79a10.
SettingT<GameSettingCollection> fTimeBetweenIdleChatter("fTimeBetweenIdleChatter", 4.0f);

// @f4 0x142b79a50
// src: PC_PDB_2019 0x1429ea0b0: fTriggerAvoidPlayerDistance. One definition, two functions: its dynamic initializer 0x1429ea0b0 and its atexit
// destructor 0x142b79a50.
SettingT<GameSettingCollection> fTriggerAvoidPlayerDistance("fTriggerAvoidPlayerDistance", 400.0f);
