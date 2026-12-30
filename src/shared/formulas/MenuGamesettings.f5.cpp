// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3ec80  shared/formulas/MenuGamesettings.cpp:310
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);

// @f4 0x142a3ecf0  shared/formulas/MenuGamesettings.cpp:884
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);

// @f4 0x142a3ed60  shared/formulas/MenuGamesettings.cpp:885
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);

// @f4 0x142a3edd0  shared/formulas/MenuGamesettings.cpp:883
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);

// @f4 0x142a3eeb0  shared/formulas/MenuGamesettings.cpp:191
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);

// @f4 0x142a3ef20  shared/formulas/MenuGamesettings.cpp:192
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);

// @f4 0x142a3ef90  shared/formulas/MenuGamesettings.cpp:190
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);

// @f4 0x142a3f000  shared/formulas/MenuGamesettings.cpp:188
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);

// @f4 0x142a3f070  shared/formulas/MenuGamesettings.cpp:189
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);

// @f4 0x142a3f0e0  shared/formulas/MenuGamesettings.cpp:307
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);

// @f4 0x142a3f150  shared/formulas/MenuGamesettings.cpp:308
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);

// @f4 0x142a3f1c0  shared/formulas/MenuGamesettings.cpp:208
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);

// @f4 0x142a3f230  shared/formulas/MenuGamesettings.cpp:207
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);

// @f4 0x142a3f2a0  shared/formulas/MenuGamesettings.cpp:206
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);

// @f4 0x142a3f310  shared/formulas/MenuGamesettings.cpp:293
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);

// @f4 0x142a3f380  shared/formulas/MenuGamesettings.cpp:130
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);

// @f4 0x142a3f3f0  shared/formulas/MenuGamesettings.cpp:306
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);

// @f4 0x142a3f460  shared/formulas/MenuGamesettings.cpp:299
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);

// @f4 0x142a3f4d0  shared/formulas/MenuGamesettings.cpp:305
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);

// @f4 0x142a3f540  shared/formulas/MenuGamesettings.cpp:126
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);

// @f4 0x142a3f5b0  shared/formulas/MenuGamesettings.cpp:125
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);

// @f4 0x142a3f620  shared/formulas/MenuGamesettings.cpp:297
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);

// @f4 0x142a3f690  shared/formulas/MenuGamesettings.cpp:298
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);

// @f4 0x142a3f700  shared/formulas/MenuGamesettings.cpp:329
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);

// @f4 0x142a3f770  shared/formulas/MenuGamesettings.cpp:311
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);

// @f4 0x142a3f7e0  shared/formulas/MenuGamesettings.cpp:270
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);

// @f4 0x142a3f850  shared/formulas/MenuGamesettings.cpp:273
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);

// @f4 0x142a3f8c0  shared/formulas/MenuGamesettings.cpp:271
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);

// @f4 0x142a3f930  shared/formulas/MenuGamesettings.cpp:272
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);

// @f4 0x142a3f9a0  shared/formulas/MenuGamesettings.cpp:275
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);

// @f4 0x142a3fa10  shared/formulas/MenuGamesettings.cpp:277
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);

// @f4 0x142a3fa80  shared/formulas/MenuGamesettings.cpp:276
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);

// @f4 0x142a3faf0  shared/formulas/MenuGamesettings.cpp:279
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);

// @f4 0x142a3fb60  shared/formulas/MenuGamesettings.cpp:278
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);

// @f4 0x142a3fbd0  shared/formulas/MenuGamesettings.cpp:303
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);

// @f4 0x142a3fc40  shared/formulas/MenuGamesettings.cpp:302
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);

// @f4 0x142a3fcb0  shared/formulas/MenuGamesettings.cpp:300
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);

// @f4 0x142a3fd20  shared/formulas/MenuGamesettings.cpp:301
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);

// @f4 0x142a3fd90  shared/formulas/MenuGamesettings.cpp:304
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);

// @f4 0x142a3fe00  shared/formulas/MenuGamesettings.cpp:309
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);

// @f4 0x142a3fe70  shared/formulas/MenuGamesettings.cpp:887
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);

// @f4 0x142a3fee0  shared/formulas/MenuGamesettings.cpp:888
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);

// @f4 0x142a3ff50  shared/formulas/MenuGamesettings.cpp:886
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);

// @f4 0x142a40030  shared/formulas/MenuGamesettings.cpp:1079
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);

// @f4 0x142a400a0  shared/formulas/MenuGamesettings.cpp:1080
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);

// @f4 0x142a40110  shared/formulas/MenuGamesettings.cpp:1081
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);

// @f4 0x142a40180  shared/formulas/MenuGamesettings.cpp:283
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);

// @f4 0x142a401f0  shared/formulas/MenuGamesettings.cpp:204
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);

// @f4 0x142a40260  shared/formulas/MenuGamesettings.cpp:314
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);

// @f4 0x142a402d0  shared/formulas/MenuGamesettings.cpp:315
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);

// @f4 0x142a40340  shared/formulas/MenuGamesettings.cpp:316
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);

// @f4 0x142a403b0  shared/formulas/MenuGamesettings.cpp:646
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);

// @f4 0x142a40420  shared/formulas/MenuGamesettings.cpp:548
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);

// @f4 0x142a40490  shared/formulas/MenuGamesettings.cpp:559
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);

// @f4 0x142a40500  shared/formulas/MenuGamesettings.cpp:549
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);

// @f4 0x142a40570  shared/formulas/MenuGamesettings.cpp:550
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);

// @f4 0x142a405e0  shared/formulas/MenuGamesettings.cpp:547
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);

// @f4 0x142a40650  shared/formulas/MenuGamesettings.cpp:557
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);

// @f4 0x142a406c0  shared/formulas/MenuGamesettings.cpp:558
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);

// @f4 0x142a40730  shared/formulas/MenuGamesettings.cpp:556
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);

// @f4 0x142a407a0  shared/formulas/MenuGamesettings.cpp:1125
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);

// @f4 0x142a40810  shared/formulas/MenuGamesettings.cpp:1126
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);

// @f4 0x142a40880  shared/formulas/MenuGamesettings.cpp:1124
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);
