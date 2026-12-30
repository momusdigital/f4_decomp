// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3ec20  shared/formulas/MenuGamesettings.cpp:317
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);

// @f4 0x142a3ee40  shared/formulas/MenuGamesettings.cpp:485
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);

// @f4 0x142a3ffc0  shared/formulas/MenuGamesettings.cpp:1078
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);

// @f4 0x142a408f0  shared/formulas/MenuGamesettings.cpp:726
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);

// @f4 0x142a40950  shared/formulas/MenuGamesettings.cpp:724
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);

// @f4 0x142a409b0  shared/formulas/MenuGamesettings.cpp:725
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);

// @f4 0x142a40a10  shared/formulas/MenuGamesettings.cpp:233
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);

// @f4 0x142a40a70  shared/formulas/MenuGamesettings.cpp:232
// src: PC_PDB_2019 0x142a40a70: iFeaturedItemVaultboyDisplayTime. One definition, two functions: its dynamic initializer 0x142a40a70 and its atexit
// destructor 0x142baacb0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyDisplayTime("iFeaturedItemVaultboyDisplayTime", 4000);

// @f4 0x142a40ad0  shared/formulas/MenuGamesettings.cpp:231
// src: PC_PDB_2019 0x142a40ad0: iFeaturedItemVaultboyWaitTime. One definition, two functions: its dynamic initializer 0x142a40ad0 and its atexit
// destructor 0x142baacf0.
SettingT<GameSettingCollection> iFeaturedItemVaultboyWaitTime("iFeaturedItemVaultboyWaitTime", 500);

// @f4 0x142a40b30  shared/formulas/MenuGamesettings.cpp:261
// src: PC_PDB_2019 0x142a40b30: iHUDEnemyHealthSkullIconLevelDifference. One definition, two functions: its dynamic initializer 0x142a40b30 and its atexit
// destructor 0x142baad30.
SettingT<GameSettingCollection> iHUDEnemyHealthSkullIconLevelDifference("iHUDEnemyHealthSkullIconLevelDifference", 10);

// @f4 0x142a40b90  shared/formulas/MenuGamesettings.cpp:467
// src: PC_PDB_2019 0x142a40b90: iHairColor00. One definition, two functions: its dynamic initializer 0x142a40b90 and its atexit
// destructor 0x142baad70.
SettingT<GameSettingCollection> iHairColor00("iHairColor00", 8289918);

// @f4 0x142a40bf0  shared/formulas/MenuGamesettings.cpp:468
// src: PC_PDB_2019 0x142a40bf0: iHairColor01. One definition, two functions: its dynamic initializer 0x142a40bf0 and its atexit
// destructor 0x142baadb0.
SettingT<GameSettingCollection> iHairColor01("iHairColor01", 3618617);

// @f4 0x142a40c50  shared/formulas/MenuGamesettings.cpp:469
// src: PC_PDB_2019 0x142a40c50: iHairColor02. One definition, two functions: its dynamic initializer 0x142a40c50 and its atexit
// destructor 0x142baadf0.
SettingT<GameSettingCollection> iHairColor02("iHairColor02", 2039585);

// @f4 0x142a40cb0  shared/formulas/MenuGamesettings.cpp:470
// src: PC_PDB_2019 0x142a40cb0: iHairColor03. One definition, two functions: its dynamic initializer 0x142a40cb0 and its atexit
// destructor 0x142baae30.
SettingT<GameSettingCollection> iHairColor03("iHairColor03", 4289146);

// @f4 0x142a40d10  shared/formulas/MenuGamesettings.cpp:471
// src: PC_PDB_2019 0x142a40d10: iHairColor04. One definition, two functions: its dynamic initializer 0x142a40d10 and its atexit
// destructor 0x142baae70.
SettingT<GameSettingCollection> iHairColor04("iHairColor04", 4680837);

// @f4 0x142a40d70  shared/formulas/MenuGamesettings.cpp:472
// src: PC_PDB_2019 0x142a40d70: iHairColor05. One definition, two functions: its dynamic initializer 0x142a40d70 and its atexit
// destructor 0x142baaeb0.
SettingT<GameSettingCollection> iHairColor05("iHairColor05", 3557724);

// @f4 0x142a40dd0  shared/formulas/MenuGamesettings.cpp:473
// src: PC_PDB_2019 0x142a40dd0: iHairColor06. One definition, two functions: its dynamic initializer 0x142a40dd0 and its atexit
// destructor 0x142baaef0.
SettingT<GameSettingCollection> iHairColor06("iHairColor06", 3360589);

// @f4 0x142a40e30  shared/formulas/MenuGamesettings.cpp:474
// src: PC_PDB_2019 0x142a40e30: iHairColor07. One definition, two functions: its dynamic initializer 0x142a40e30 and its atexit
// destructor 0x142baaf30.
SettingT<GameSettingCollection> iHairColor07("iHairColor07", 2830157);

// @f4 0x142a40e90  shared/formulas/MenuGamesettings.cpp:475
// src: PC_PDB_2019 0x142a40e90: iHairColor08. One definition, two functions: its dynamic initializer 0x142a40e90 and its atexit
// destructor 0x142baaf70.
SettingT<GameSettingCollection> iHairColor08("iHairColor08", 2965094);

// @f4 0x142a40ef0  shared/formulas/MenuGamesettings.cpp:476
// src: PC_PDB_2019 0x142a40ef0: iHairColor09. One definition, two functions: its dynamic initializer 0x142a40ef0 and its atexit
// destructor 0x142baafb0.
SettingT<GameSettingCollection> iHairColor09("iHairColor09", 4287105);

// @f4 0x142a40f50  shared/formulas/MenuGamesettings.cpp:477
// src: PC_PDB_2019 0x142a40f50: iHairColor10. One definition, two functions: its dynamic initializer 0x142a40f50 and its atexit
// destructor 0x142baaff0.
SettingT<GameSettingCollection> iHairColor10("iHairColor10", 1000298);

// @f4 0x142a40fb0  shared/formulas/MenuGamesettings.cpp:478
// src: PC_PDB_2019 0x142a40fb0: iHairColor11. One definition, two functions: its dynamic initializer 0x142a40fb0 and its atexit
// destructor 0x142bab030.
SettingT<GameSettingCollection> iHairColor11("iHairColor11", 1974080);

// @f4 0x142a41010  shared/formulas/MenuGamesettings.cpp:479
// src: PC_PDB_2019 0x142a41010: iHairColor12. One definition, two functions: its dynamic initializer 0x142a41010 and its atexit
// destructor 0x142bab070.
SettingT<GameSettingCollection> iHairColor12("iHairColor12", 2958114);

// @f4 0x142a41070  shared/formulas/MenuGamesettings.cpp:480
// src: PC_PDB_2019 0x142a41070: iHairColor13. One definition, two functions: its dynamic initializer 0x142a41070 and its atexit
// destructor 0x142bab0b0.
SettingT<GameSettingCollection> iHairColor13("iHairColor13", 2239537);

// @f4 0x142a410d0  shared/formulas/MenuGamesettings.cpp:481
// src: PC_PDB_2019 0x142a410d0: iHairColor14. One definition, two functions: its dynamic initializer 0x142a410d0 and its atexit
// destructor 0x142bab0f0.
SettingT<GameSettingCollection> iHairColor14("iHairColor14", 7237230);

// @f4 0x142a41130  shared/formulas/MenuGamesettings.cpp:482
// src: PC_PDB_2019 0x142a41130: iHairColor15. One definition, two functions: its dynamic initializer 0x142a41130 and its atexit
// destructor 0x142bab130.
SettingT<GameSettingCollection> iHairColor15("iHairColor15", 5400188);

// @f4 0x142a41190  shared/formulas/MenuGamesettings.cpp:347
// src: PC_PDB_2019 0x142a41190: iInventoryAskQuantityAt. One definition, two functions: its dynamic initializer 0x142a41190 and its atexit
// destructor 0x142bab170.
SettingT<GameSettingCollection> iInventoryAskQuantityAt("iInventoryAskQuantityAt", 5);

// @f4 0x142a411f0  shared/formulas/MenuGamesettings.cpp:228
// src: PC_PDB_2019 0x142a411f0: iLevelUpReminder. One definition, two functions: its dynamic initializer 0x142a411f0 and its atexit
// destructor 0x142bab1b0.
SettingT<GameSettingCollection> iLevelUpReminder("iLevelUpReminder", 300000);

// @f4 0x142a41250  shared/formulas/MenuGamesettings.cpp:296
// src: PC_PDB_2019 0x142a41250: iMapMarkerFadeStartDistance. One definition, two functions: its dynamic initializer 0x142a41250 and its atexit
// destructor 0x142bab1f0.
SettingT<GameSettingCollection> iMapMarkerFadeStartDistance("iMapMarkerFadeStartDistance", 7500);

// @f4 0x142a412b0  shared/formulas/MenuGamesettings.cpp:295
// src: PC_PDB_2019 0x142a412b0: iMapMarkerFullAlphaDistance. One definition, two functions: its dynamic initializer 0x142a412b0 and its atexit
// destructor 0x142bab230.
SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance("iMapMarkerFullAlphaDistance", 100);

// @f4 0x142a41310  shared/formulas/MenuGamesettings.cpp:294
// src: PC_PDB_2019 0x142a41310: iMapMarkerRevealDistance. One definition, two functions: its dynamic initializer 0x142a41310 and its atexit
// destructor 0x142bab270.
SettingT<GameSettingCollection> iMapMarkerRevealDistance("iMapMarkerRevealDistance", 1000);

// @f4 0x142a41370  shared/formulas/MenuGamesettings.cpp:263
// src: PC_PDB_2019 0x142a41370: iObjectivesWaitTime. One definition, two functions: its dynamic initializer 0x142a41370 and its atexit
// destructor 0x142bab2b0.
SettingT<GameSettingCollection> iObjectivesWaitTime("iObjectivesWaitTime:Interface", 250);

// @f4 0x142a413d0  shared/formulas/MenuGamesettings.cpp:328
// src: PC_PDB_2019 0x142a413d0: iPipboyCategoryVariationChance. One definition, two functions: its dynamic initializer 0x142a413d0 and its atexit
// destructor 0x142bab2f0.
SettingT<GameSettingCollection> iPipboyCategoryVariationChance("iPipboyCategoryVariationChance", 5);

// @f4 0x142a41430  shared/formulas/MenuGamesettings.cpp:327
// src: PC_PDB_2019 0x142a41430: iPipboyTabVariationChance. One definition, two functions: its dynamic initializer 0x142a41430 and its atexit
// destructor 0x142bab330.
SettingT<GameSettingCollection> iPipboyTabVariationChance("iPipboyTabVariationChance", 5);

// @f4 0x142a41490  shared/formulas/MenuGamesettings.cpp:281
// src: PC_PDB_2019 0x142a41490: iQuestReminderPipboyDisabledTime. One definition, two functions: its dynamic initializer 0x142a41490 and its atexit
// destructor 0x142bab370.
SettingT<GameSettingCollection> iQuestReminderPipboyDisabledTime("iQuestReminderPipboyDisabledTime", 30);

// @f4 0x142a414f0  shared/formulas/MenuGamesettings.cpp:230
// src: PC_PDB_2019 0x142a414f0: iQuestUpdateTime. One definition, two functions: its dynamic initializer 0x142a414f0 and its atexit
// destructor 0x142bab3b0.
SettingT<GameSettingCollection> iQuestUpdateTime("iQuestUpdateTime", 2000);

// @f4 0x142a41550  shared/formulas/MenuGamesettings.cpp:264
// src: PC_PDB_2019 0x142a41550: iQuestWaitTime. One definition, two functions: its dynamic initializer 0x142a41550 and its atexit
// destructor 0x142bab3f0.
SettingT<GameSettingCollection> iQuestWaitTime("iQuestWaitTime:Interface", 1000);

// @f4 0x142a415b0  shared/formulas/MenuGamesettings.cpp:647
// src: PC_PDB_2019 0x142a415b0: iTerminalDisplayRate. One definition, two functions: its dynamic initializer 0x142a415b0 and its atexit
// destructor 0x142bab430.
SettingT<GameSettingCollection> iTerminalDisplayRate("iTerminalDisplayRate", 60);

// @f4 0x142a41610  shared/formulas/MenuGamesettings.cpp:546
// src: PC_PDB_2019 0x142a41610: iVATSConcentratedFireBonus. One definition, two functions: its dynamic initializer 0x142a41610 and its atexit
// destructor 0x142bab470.
SettingT<GameSettingCollection> iVATSConcentratedFireBonus("iVATSConcentratedFireBonus", 5);

// @f4 0x142a41670  shared/formulas/MenuGamesettings.cpp:879
// src: PC_PDB_2019 0x142a41670: iWorkshopSettlerPopulationMax. One definition, two functions: its dynamic initializer 0x142a41670 and its atexit
// destructor 0x142bab4b0.
SettingT<GameSettingCollection> iWorkshopSettlerPopulationMax("iWorkshopSettlerPopulationMax", 10);

// @f4 0x142a416d0  shared/formulas/MenuGamesettings.cpp:70
// src: PC_PDB_2019 0x142a416d0: sAccept. One definition, two functions: its dynamic initializer 0x142a416d0 and its atexit
// destructor 0x142bab4f0.
SettingT<GameSettingCollection> sAccept("sAccept", "Accept");

// @f4 0x142a41730  shared/formulas/MenuGamesettings.cpp:214
// src: PC_PDB_2019 0x142a41730: sActivate. One definition, two functions: its dynamic initializer 0x142a41730 and its atexit
// destructor 0x142bab530.
SettingT<GameSettingCollection> sActivate("sActivate", "Activate");

// @f4 0x142a41790  shared/formulas/MenuGamesettings.cpp:771
// src: PC_PDB_2019 0x142a41790: sActivationChoiceMessage. One definition, two functions: its dynamic initializer 0x142a41790 and its atexit
// destructor 0x142bab570.
SettingT<GameSettingCollection> sActivationChoiceMessage("sActivationChoiceMessage", "What would you like to do?");

// @f4 0x142a417f0  shared/formulas/MenuGamesettings.cpp:179
// src: PC_PDB_2019 0x142a417f0: sActiveEffects. One definition, two functions: its dynamic initializer 0x142a417f0 and its atexit
// destructor 0x142bab5b0.
SettingT<GameSettingCollection> sActiveEffects("sActiveEffects", "ACTIVE EFFECTS");

// @f4 0x142a41850  shared/formulas/MenuGamesettings.cpp:152
// src: PC_PDB_2019 0x142a41850: sActiveExplosiveDescription. One definition, two functions: its dynamic initializer 0x142a41850 and its atexit
// destructor 0x142bab5f0.
SettingT<GameSettingCollection> sActiveExplosiveDescription("sActiveExplosiveDescription", "Live");

// @f4 0x142a418b0  shared/formulas/MenuGamesettings.cpp:969
// src: PC_PDB_2019 0x142a418b0: sAdd. One definition, two functions: its dynamic initializer 0x142a418b0 and its atexit
// destructor 0x142bab630.
SettingT<GameSettingCollection> sAdd("sAdd", "Add");

// @f4 0x142a41910  shared/formulas/MenuGamesettings.cpp:829
// src: PC_PDB_2019 0x142a41910: sAddCrimeGold. One definition, two functions: its dynamic initializer 0x142a41910 and its atexit
// destructor 0x142bab670.
SettingT<GameSettingCollection> sAddCrimeGold("sAddCrimeGold", "crimegold added to");

// @f4 0x142a41970  shared/formulas/MenuGamesettings.cpp:86
// src: PC_PDB_2019 0x142a41970: sAddItemtoInventory. One definition, two functions: its dynamic initializer 0x142a41970 and its atexit
// destructor 0x142bab6b0.
SettingT<GameSettingCollection> sAddItemtoInventory("sAddItemtoInventory", "Added");

// @f4 0x142a419d0  shared/formulas/MenuGamesettings.cpp:87
// src: PC_PDB_2019 0x142a419d0: sAddItemtoSpellList. One definition, two functions: its dynamic initializer 0x142a419d0 and its atexit
// destructor 0x142bab6f0.
SettingT<GameSettingCollection> sAddItemtoSpellList("sAddItemtoSpellList", "added");

// @f4 0x142a41a30  shared/formulas/MenuGamesettings.cpp:734
// src: PC_PDB_2019 0x142a41a30: sAddedEffects. One definition, two functions: its dynamic initializer 0x142a41a30 and its atexit
// destructor 0x142bab730.
SettingT<GameSettingCollection> sAddedEffects("sAddedEffects", "Added Effects");

// @f4 0x142a41a90  shared/formulas/MenuGamesettings.cpp:137
// src: PC_PDB_2019 0x142a41a90: sAddedNote. One definition, two functions: its dynamic initializer 0x142a41a90 and its atexit
// destructor 0x142bab770.
SettingT<GameSettingCollection> sAddedNote("sAddedNote", "Note Added: %s");

// @f4 0x142a41af0  shared/formulas/MenuGamesettings.cpp:964
// src: PC_PDB_2019 0x142a41af0: sAlchemy. One definition, two functions: its dynamic initializer 0x142a41af0 and its atexit
// destructor 0x142bab7b0.
SettingT<GameSettingCollection> sAlchemy("sAlchemy", "Alchemy");

// @f4 0x142a41b50  shared/formulas/MenuGamesettings.cpp:966
// src: PC_PDB_2019 0x142a41b50: sAlchemyMenuDescription. One definition, two functions: its dynamic initializer 0x142a41b50 and its atexit
// destructor 0x142bab7f0.
SettingT<GameSettingCollection> sAlchemyMenuDescription("sAlchemyMenuDescription", "Combine ingredients to make potions");

// @f4 0x142a41bb0  shared/formulas/MenuGamesettings.cpp:160
// src: PC_PDB_2019 0x142a41bb0: sAllItems. One definition, two functions: its dynamic initializer 0x142a41bb0 and its atexit
// destructor 0x142bab830.
SettingT<GameSettingCollection> sAllItems("sAllItems", "ALL");

// @f4 0x142a41c10  shared/formulas/MenuGamesettings.cpp:538
// src: PC_PDB_2019 0x142a41c10: sAlreadyKnown. One definition, two functions: its dynamic initializer 0x142a41c10 and its atexit
// destructor 0x142bab870.
SettingT<GameSettingCollection> sAlreadyKnown("sAlreadyKnown", "You already know");

// @f4 0x142a41c70  shared/formulas/MenuGamesettings.cpp:153
// src: PC_PDB_2019 0x142a41c70: sAlreadyPlacedMine. One definition, two functions: its dynamic initializer 0x142a41c70 and its atexit
// destructor 0x142bab8b0.
SettingT<GameSettingCollection> sAlreadyPlacedMine("sAlreadyPlacedMine", "An active mine has already been placed on this enemy.");

// @f4 0x142a41cd0  shared/formulas/MenuGamesettings.cpp:172
// src: PC_PDB_2019 0x142a41cd0: sAlteration. One definition, two functions: its dynamic initializer 0x142a41cd0 and its atexit
// destructor 0x142bab8f0.
SettingT<GameSettingCollection> sAlteration("sAlteration", "ALTERATION");

// @f4 0x142a41d30  shared/formulas/MenuGamesettings.cpp:583
// src: PC_PDB_2019 0x142a41d30: sAnimationCanNotEquipArmor. One definition, two functions: its dynamic initializer 0x142a41d30 and its atexit
// destructor 0x142bab930.
SettingT<GameSettingCollection> sAnimationCanNotEquipArmor("sAnimationCanNotEquipArmor", "You cannot change armor while attacking.");

// @f4 0x142a41d90  shared/formulas/MenuGamesettings.cpp:582
// src: PC_PDB_2019 0x142a41d90: sAnimationCanNotEquipWeapon. One definition, two functions: its dynamic initializer 0x142a41d90 and its atexit
// destructor 0x142bab970.
SettingT<GameSettingCollection> sAnimationCanNotEquipWeapon("sAnimationCanNotEquipWeapon", "You cannot change weapons while attacking.");

// @f4 0x142a41df0  shared/formulas/MenuGamesettings.cpp:590
// src: PC_PDB_2019 0x142a41df0: sAnimationCanNotUnequip. One definition, two functions: its dynamic initializer 0x142a41df0 and its atexit
// destructor 0x142bab9b0.
SettingT<GameSettingCollection> sAnimationCanNotUnequip("sAnimationCanNotUnequip", "You cannot change weapons while attacking.");

// @f4 0x142a41e50  shared/formulas/MenuGamesettings.cpp:578
// src: PC_PDB_2019 0x142a41e50: sAnimatonCanNotDropItem. One definition, two functions: its dynamic initializer 0x142a41e50 and its atexit
// destructor 0x142bab9f0.
SettingT<GameSettingCollection> sAnimatonCanNotDropItem("sDropEquippedItemWarning", "You cannot drop an equipped item until you complete your current action.");

// @f4 0x142a41eb0  shared/formulas/MenuGamesettings.cpp:162
// src: PC_PDB_2019 0x142a41eb0: sApparel. One definition, two functions: its dynamic initializer 0x142a41eb0 and its atexit
// destructor 0x142baba30.
SettingT<GameSettingCollection> sApparel("sApparel", "APPAREL");

// @f4 0x142a41f10  shared/formulas/MenuGamesettings.cpp:982
// src: PC_PDB_2019 0x142a41f10: sApprenticeDisplayName. One definition, two functions: its dynamic initializer 0x142a41f10 and its atexit
// destructor 0x142baba70.
SettingT<GameSettingCollection> sApprenticeDisplayName("sApprenticeDisplayName", "Apprentice");

// @f4 0x142a41f70  shared/formulas/MenuGamesettings.cpp:738
// src: PC_PDB_2019 0x142a41f70: sAreaText. One definition, two functions: its dynamic initializer 0x142a41f70 and its atexit
// destructor 0x142babab0.
SettingT<GameSettingCollection> sAreaText("sAreaText", "Area");

// @f4 0x142a41fd0  shared/formulas/MenuGamesettings.cpp:938
// src: PC_PDB_2019 0x142a41fd0: sArmor. One definition, two functions: its dynamic initializer 0x142a41fd0 and its atexit
// destructor 0x142babaf0.
SettingT<GameSettingCollection> sArmor("sArmor", "ARMOR");

// @f4 0x142a42030  shared/formulas/MenuGamesettings.cpp:936
// src: PC_PDB_2019 0x142a42030: sArmorEnchantments. One definition, two functions: its dynamic initializer 0x142a42030 and its atexit
// destructor 0x142babb30.
SettingT<GameSettingCollection> sArmorEnchantments("sArmorEnchantments", "ARMOR ENCHANTMENTS");

// @f4 0x142a42090  shared/formulas/MenuGamesettings.cpp:923
// src: PC_PDB_2019 0x142a42090: sArmorRating. One definition, two functions: its dynamic initializer 0x142a42090 and its atexit
// destructor 0x142babb70.
SettingT<GameSettingCollection> sArmorRating("sArmorRating", "Armor Rating");

// @f4 0x142a420f0  shared/formulas/MenuGamesettings.cpp:925
// src: PC_PDB_2019 0x142a420f0: sArmorSmithing. One definition, two functions: its dynamic initializer 0x142a420f0 and its atexit
// destructor 0x142babbb0.
SettingT<GameSettingCollection> sArmorSmithing("sArmorSmithing", "Armor Smithing");

// @f4 0x142a42150  shared/formulas/MenuGamesettings.cpp:222
// src: PC_PDB_2019 0x142a42150: sAttack. One definition, two functions: its dynamic initializer 0x142a42150 and its atexit
// destructor 0x142babbf0.
SettingT<GameSettingCollection> sAttack("sAttack", "Attack");

// @f4 0x142a421b0  shared/formulas/MenuGamesettings.cpp:812
// src: PC_PDB_2019 0x142a421b0: sAttributeDamaged. One definition, two functions: its dynamic initializer 0x142a421b0 and its atexit
// destructor 0x142babc30.
SettingT<GameSettingCollection> sAttributeDamaged("sAttributeDamaged", "has been damaged");

// @f4 0x142a42210  shared/formulas/MenuGamesettings.cpp:813
// src: PC_PDB_2019 0x142a42210: sAttributeDrained. One definition, two functions: its dynamic initializer 0x142a42210 and its atexit
// destructor 0x142babc70.
SettingT<GameSettingCollection> sAttributeDrained("sAttributeDrained", "is being drained");

// @f4 0x142a42270  shared/formulas/MenuGamesettings.cpp:696
// src: PC_PDB_2019 0x142a42270: sAutoLoading. One definition, two functions: its dynamic initializer 0x142a42270 and its atexit
// destructor 0x142babcb0.
SettingT<GameSettingCollection> sAutoLoading("sAutoLoading", "Autoloading...");

// @f4 0x142a422d0  shared/formulas/MenuGamesettings.cpp:618
// src: PC_PDB_2019 0x142a422d0: sAutoLockPickBrokePick. One definition, two functions: its dynamic initializer 0x142a422d0 and its atexit
// destructor 0x142babcf0.
SettingT<GameSettingCollection> sAutoLockPickBrokePick("sAutoLockPickBrokePick", "You broke a bobby pin.");

// @f4 0x142a42330  shared/formulas/MenuGamesettings.cpp:622
// src: PC_PDB_2019 0x142a42330: sAutoLockPickContainer. One definition, two functions: its dynamic initializer 0x142a42330 and its atexit
// destructor 0x142babd30.
SettingT<GameSettingCollection> sAutoLockPickContainer("sAutoLockPickContainer", "You have unlocked the container.");

// @f4 0x142a42390  shared/formulas/MenuGamesettings.cpp:621
// src: PC_PDB_2019 0x142a42390: sAutoLockPickDoor. One definition, two functions: its dynamic initializer 0x142a42390 and its atexit
// destructor 0x142babd70.
SettingT<GameSettingCollection> sAutoLockPickDoor("sAutoLockPickDoor", "You have unlocked the door.");

// @f4 0x142a423f0  shared/formulas/MenuGamesettings.cpp:617
// src: PC_PDB_2019 0x142a423f0: sAutoLockPickGateFail. One definition, two functions: its dynamic initializer 0x142a423f0 and its atexit
// destructor 0x142babdb0.
SettingT<GameSettingCollection> sAutoLockPickGateFail("sAutoLockPickGateFail", "Your perception is too low.");

// @f4 0x142a42450  shared/formulas/MenuGamesettings.cpp:623
// src: PC_PDB_2019 0x142a42450: sAutoLockPickInaccessible. One definition, two functions: its dynamic initializer 0x142a42450 and its atexit
// destructor 0x142babdf0.
SettingT<GameSettingCollection> sAutoLockPickInaccessible("sAutoLockPickInaccessible", "This cannot be opened.");

// @f4 0x142a424b0  shared/formulas/MenuGamesettings.cpp:619
// src: PC_PDB_2019 0x142a424b0: sAutoLockPickKeyOnly. One definition, two functions: its dynamic initializer 0x142a424b0 and its atexit
// destructor 0x142babe30.
SettingT<GameSettingCollection> sAutoLockPickKeyOnly("sAutoLockPickKeyOnly", "Only %s can unlock.");

// @f4 0x142a42510  shared/formulas/MenuGamesettings.cpp:620
// src: PC_PDB_2019 0x142a42510: sAutoLockPickNoKey. One definition, two functions: its dynamic initializer 0x142a42510 and its atexit
// destructor 0x142babe70.
SettingT<GameSettingCollection> sAutoLockPickNoKey("sAutoLockPickNoKey", "This is unlocked elsewhere.");

// @f4 0x142a42570  shared/formulas/MenuGamesettings.cpp:616
// src: PC_PDB_2019 0x142a42570: sAutoLockPickNoPicks. One definition, two functions: its dynamic initializer 0x142a42570 and its atexit
// destructor 0x142babeb0.
SettingT<GameSettingCollection> sAutoLockPickNoPicks("sAutoLockPickNoPicks", "No bobby pins.");

// @f4 0x142a425d0  shared/formulas/MenuGamesettings.cpp:624
// src: PC_PDB_2019 0x142a425d0: sAutoLockPickTerminal. One definition, two functions: its dynamic initializer 0x142a425d0 and its atexit
// destructor 0x142babef0.
SettingT<GameSettingCollection> sAutoLockPickTerminal("sAutoLockPickTerminal", "This is opened with a terminal.");

// @f4 0x142a42630  shared/formulas/MenuGamesettings.cpp:656
// src: PC_PDB_2019 0x142a42630: sAutoSaveDisabledDueToLackOfSpace. One definition, two functions: its dynamic initializer 0x142a42630 and its atexit
// destructor 0x142babf30.
SettingT<GameSettingCollection> sAutoSaveDisabledDueToLackOfSpace("sAutoSaveDisabledDueToLackOfSpace", "Save location full. Disabling Autosave.");

// @f4 0x142a42690  shared/formulas/MenuGamesettings.cpp:694
// src: PC_PDB_2019 0x142a42690: sAutoSaving. One definition, two functions: its dynamic initializer 0x142a42690 and its atexit
// destructor 0x142babf70.
SettingT<GameSettingCollection> sAutoSaving("sAutoSaving", "Autosaving...");

// @f4 0x142a426f0  shared/formulas/MenuGamesettings.cpp:695
// src: PC_PDB_2019 0x142a426f0: sAutoSavingLong. One definition, two functions: its dynamic initializer 0x142a426f0 and its atexit
// destructor 0x142babfb0.
SettingT<GameSettingCollection> sAutoSavingLong("sAutoSavingLong", "Saving content. Please don't turn off your console.");

// @f4 0x142a42750  shared/formulas/MenuGamesettings.cpp:527
// src: PC_PDB_2019 0x142a42750: sAutosaveAbbrev. One definition, two functions: its dynamic initializer 0x142a42750 and its atexit
// destructor 0x142babff0.
SettingT<GameSettingCollection> sAutosaveAbbrev("sAutosaveAbbrev", "AUTO");

// @f4 0x142a427b0  shared/formulas/MenuGamesettings.cpp:72
// src: PC_PDB_2019 0x142a427b0: sBack. One definition, two functions: its dynamic initializer 0x142a427b0 and its atexit
// destructor 0x142bac030.
SettingT<GameSettingCollection> sBack("sBack", "Back");

// @f4 0x142a42810  shared/formulas/MenuGamesettings.cpp:1129
// src: PC_PDB_2019 0x142a42810: sBaseBot. One definition, two functions: its dynamic initializer 0x142a42810 and its atexit
// destructor 0x142bac070.
SettingT<GameSettingCollection> sBaseBot("sBaseBot", "Construct new bot.");

// @f4 0x142a42870  shared/formulas/MenuGamesettings.cpp:205
// src: PC_PDB_2019 0x142a42870: sBleedingOutMessage. One definition, two functions: its dynamic initializer 0x142a42870 and its atexit
// destructor 0x142bac0b0.
SettingT<GameSettingCollection> sBleedingOutMessage("sBleedingOutMessage", "You are bleeding out!");

// @f4 0x142a428d0  shared/formulas/MenuGamesettings.cpp:168
// src: PC_PDB_2019 0x142a428d0: sBooks. One definition, two functions: its dynamic initializer 0x142a428d0 and its atexit
// destructor 0x142bac0f0.
SettingT<GameSettingCollection> sBooks("sBooks", "BOOKS");

// @f4 0x142a42930  shared/formulas/MenuGamesettings.cpp:290
// src: PC_PDB_2019 0x142a42930: sBroken. One definition, two functions: its dynamic initializer 0x142a42930 and its atexit
// destructor 0x142bac130.
SettingT<GameSettingCollection> sBroken("sBroken", "[Locked - Broken]");

// @f4 0x142a42990  shared/formulas/MenuGamesettings.cpp:890
// src: PC_PDB_2019 0x142a42990: sBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42990 and its atexit
// destructor 0x142bac170.
SettingT<GameSettingCollection> sBuildBaseBot("sBuildBaseBot", "Build base bot?");

// @f4 0x142a429f0  shared/formulas/MenuGamesettings.cpp:592
// src: PC_PDB_2019 0x142a429f0: sCanNotEquipWornEnchantment. One definition, two functions: its dynamic initializer 0x142a429f0 and its atexit
// destructor 0x142bac1b0.
SettingT<GameSettingCollection> sCanNotEquipWornEnchantment("sCanNotEquipWornEnchantment", "You cannot equip this item right now.");

// @f4 0x142a42a50  shared/formulas/MenuGamesettings.cpp:722
// src: PC_PDB_2019 0x142a42a50: sCanNotReadBook. One definition, two functions: its dynamic initializer 0x142a42a50 and its atexit
// destructor 0x142bac1f0.
SettingT<GameSettingCollection> sCanNotReadBook("sCanNotReadBook", "You cannot read a book while in combat.");

// @f4 0x142a42ab0  shared/formulas/MenuGamesettings.cpp:974
// src: PC_PDB_2019 0x142a42ab0: sCanNotTrainAnymore. One definition, two functions: its dynamic initializer 0x142a42ab0 and its atexit
// destructor 0x142bac230.
SettingT<GameSettingCollection> sCanNotTrainAnymore("sCanNotTrainAnymore", "You have reached your training limit for your current level.");

// @f4 0x142a42b10  shared/formulas/MenuGamesettings.cpp:975
// src: PC_PDB_2019 0x142a42b10: sCanNotTrainHigher. One definition, two functions: its dynamic initializer 0x142a42b10 and its atexit
// destructor 0x142bac270.
SettingT<GameSettingCollection> sCanNotTrainHigher("sCanNotTrainHigher", "This NPC cannot help you train any higher.");

// @f4 0x142a42b70  shared/formulas/MenuGamesettings.cpp:69
// src: PC_PDB_2019 0x142a42b70: sCancel. One definition, two functions: its dynamic initializer 0x142a42b70 and its atexit
// destructor 0x142bac2b0.
SettingT<GameSettingCollection> sCancel("sCancel", "Cancel");

// @f4 0x142a42bd0  shared/formulas/MenuGamesettings.cpp:891
// src: PC_PDB_2019 0x142a42bd0: sCannotBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a42bd0 and its atexit
// destructor 0x142bac2f0.
SettingT<GameSettingCollection> sCannotBuildBaseBot("sCannotBuildBaseBot", "You lack the requirements to build the base bot.");

// @f4 0x142a42c30  shared/formulas/MenuGamesettings.cpp:848
// src: PC_PDB_2019 0x142a42c30: sCannotBuildMessage. One definition, two functions: its dynamic initializer 0x142a42c30 and its atexit
// destructor 0x142bac330.
SettingT<GameSettingCollection> sCannotBuildMessage("sCannotBuildMessage", "You lack the requirements to create this item.");

// @f4 0x142a42c90  shared/formulas/MenuGamesettings.cpp:849
// src: PC_PDB_2019 0x142a42c90: sCannotRepairMessage. One definition, two functions: its dynamic initializer 0x142a42c90 and its atexit
// destructor 0x142bac370.
SettingT<GameSettingCollection> sCannotRepairMessage("sCannotRepairMessage", "You lack the requirements to repair this item.");

// @f4 0x142a42cf0  shared/formulas/MenuGamesettings.cpp:875
// src: PC_PDB_2019 0x142a42cf0: sCannotScrap. One definition, two functions: its dynamic initializer 0x142a42cf0 and its atexit
// destructor 0x142bac3b0.
SettingT<GameSettingCollection> sCannotScrap("sCannotScrap", "This item cannot be scrapped");

// @f4 0x142a42d50  shared/formulas/MenuGamesettings.cpp:593
// src: PC_PDB_2019 0x142a42d50: sCantEquipAttackCondition. One definition, two functions: its dynamic initializer 0x142a42d50 and its atexit
// destructor 0x142bac3f0.
SettingT<GameSettingCollection> sCantEquipAttackCondition("sCantEquipAttackCondition", "Cannot equip weapon, your arm is damaged.");

// @f4 0x142a42db0  shared/formulas/MenuGamesettings.cpp:588
// src: PC_PDB_2019 0x142a42db0: sCantEquipBrokenItem. One definition, two functions: its dynamic initializer 0x142a42db0 and its atexit
// destructor 0x142bac430.
SettingT<GameSettingCollection> sCantEquipBrokenItem("sCantEquipBrokenItem", "You must repair this item before equipping it.");

// @f4 0x142a42e10  shared/formulas/MenuGamesettings.cpp:584
// src: PC_PDB_2019 0x142a42e10: sCantEquipGeneric. One definition, two functions: its dynamic initializer 0x142a42e10 and its atexit
// destructor 0x142bac470.
SettingT<GameSettingCollection> sCantEquipGeneric("sCantEquipGeneric", "You cannot equip this item.");

// @f4 0x142a42e70  shared/formulas/MenuGamesettings.cpp:589
// src: PC_PDB_2019 0x142a42e70: sCantEquipMods. One definition, two functions: its dynamic initializer 0x142a42e70 and its atexit
// destructor 0x142bac4b0.
SettingT<GameSettingCollection> sCantEquipMods("sCantEquipMods", "Mods can only be attached at a workbench.");

// @f4 0x142a42ed0  shared/formulas/MenuGamesettings.cpp:586
// src: PC_PDB_2019 0x142a42ed0: sCantEquipNonPA. One definition, two functions: its dynamic initializer 0x142a42ed0 and its atexit
// destructor 0x142bac4f0.
SettingT<GameSettingCollection> sCantEquipNonPA("sCantEquipNonPA", "You cannot equip this while in Power Armor.");

// @f4 0x142a42f30  shared/formulas/MenuGamesettings.cpp:585
// src: PC_PDB_2019 0x142a42f30: sCantEquipPA. One definition, two functions: its dynamic initializer 0x142a42f30 and its atexit
// destructor 0x142bac530.
SettingT<GameSettingCollection> sCantEquipPA("sCantEquipPA", "You must be in Power Armor to equip this.");

// @f4 0x142a42f90  shared/formulas/MenuGamesettings.cpp:587
// src: PC_PDB_2019 0x142a42f90: sCantEquipPowerArmor. One definition, two functions: its dynamic initializer 0x142a42f90 and its atexit
// destructor 0x142bac570.
SettingT<GameSettingCollection> sCantEquipPowerArmor("sCantEquipPowerArmor", "Power armor training is required to equip this item.");

// @f4 0x142a42ff0  shared/formulas/MenuGamesettings.cpp:118
// src: PC_PDB_2019 0x142a42ff0: sCantExitPowerArmor. One definition, two functions: its dynamic initializer 0x142a42ff0 and its atexit
// destructor 0x142bac5b0.
SettingT<GameSettingCollection> sCantExitPowerArmor("sCantExitPowerArmor", "You can't exit your armor here.");

// @f4 0x142a43050  shared/formulas/MenuGamesettings.cpp:200
// src: PC_PDB_2019 0x142a43050: sCantFavoriteItem. One definition, two functions: its dynamic initializer 0x142a43050 and its atexit
// destructor 0x142bac5f0.
SettingT<GameSettingCollection> sCantFavoriteItem("sCantFavoriteItem", "You cannot favorite that item.");

// @f4 0x142a430b0  shared/formulas/MenuGamesettings.cpp:692
// src: PC_PDB_2019 0x142a430b0: sCantFindQuickLoad. One definition, two functions: its dynamic initializer 0x142a430b0 and its atexit
// destructor 0x142bac630.
SettingT<GameSettingCollection> sCantFindQuickLoad("sCantFindQuickLoad", "No quicksave found.");

// @f4 0x142a43110  shared/formulas/MenuGamesettings.cpp:594
// src: PC_PDB_2019 0x142a43110: sCantPlaceItemInContainer. One definition, two functions: its dynamic initializer 0x142a43110 and its atexit
// destructor 0x142bac670.
SettingT<GameSettingCollection> sCantPlaceItemInContainer("sCantPlaceItemInContainer", "You cannot store that here.");

// @f4 0x142a43170  shared/formulas/MenuGamesettings.cpp:691
// src: PC_PDB_2019 0x142a43170: sCantQuickLoad. One definition, two functions: its dynamic initializer 0x142a43170 and its atexit
// destructor 0x142bac6b0.
SettingT<GameSettingCollection> sCantQuickLoad("sCantQuickLoad", "You can't Quickload while the game is paused.");

// @f4 0x142a431d0  shared/formulas/MenuGamesettings.cpp:690
// src: PC_PDB_2019 0x142a431d0: sCantQuickSave. One definition, two functions: its dynamic initializer 0x142a431d0 and its atexit
// destructor 0x142bac6f0.
SettingT<GameSettingCollection> sCantQuickSave("sCantQuickSave", "You can't Quicksave while the game is paused.");

// @f4 0x142a43230  shared/formulas/MenuGamesettings.cpp:576
// src: PC_PDB_2019 0x142a43230: sCantRemoveWornItem. One definition, two functions: its dynamic initializer 0x142a43230 and its atexit
// destructor 0x142bac730.
SettingT<GameSettingCollection> sCantRemoveWornItem("sCantRemoveWornItem", "Unable to remove the worn item.");

// @f4 0x142a43290  shared/formulas/MenuGamesettings.cpp:499
// src: PC_PDB_2019 0x142a43290: sCantRepairPastMax. One definition, two functions: its dynamic initializer 0x142a43290 and its atexit
// destructor 0x142bac770.
SettingT<GameSettingCollection> sCantRepairPastMax("sCantRepairPastMax", "CANNOT REPAIR PAST %.0f%s");

// @f4 0x142a432f0  shared/formulas/MenuGamesettings.cpp:687
// src: PC_PDB_2019 0x142a432f0: sCantSaveNow. One definition, two functions: its dynamic initializer 0x142a432f0 and its atexit
// destructor 0x142bac7b0.
SettingT<GameSettingCollection> sCantSaveNow("sCantSaveNow", "You cannot save right now.");

// @f4 0x142a43350  shared/formulas/MenuGamesettings.cpp:591
// src: PC_PDB_2019 0x142a43350: sCantUnequipGeneric. One definition, two functions: its dynamic initializer 0x142a43350 and its atexit
// destructor 0x142bac7f0.
SettingT<GameSettingCollection> sCantUnequipGeneric("sCantUnequipGeneric", "You cannot unequip this item.");

// @f4 0x142a433b0  shared/formulas/MenuGamesettings.cpp:488
// src: PC_PDB_2019 0x142a433b0: sChangeItemSelection. One definition, two functions: its dynamic initializer 0x142a433b0 and its atexit
// destructor 0x142bac830.
SettingT<GameSettingCollection> sChangeItemSelection("sChangeItemSelection", "Change Item Selection");

// @f4 0x142a43410  shared/formulas/MenuGamesettings.cpp:525
// src: PC_PDB_2019 0x142a43410: sCharGenControlsDisabled. One definition, two functions: its dynamic initializer 0x142a43410 and its atexit
// destructor 0x142bac870.
SettingT<GameSettingCollection> sCharGenControlsDisabled("sCharGenControlsDisabled", "Your hands are bound.");

// @f4 0x142a43470  shared/formulas/MenuGamesettings.cpp:748
// src: PC_PDB_2019 0x142a43470: sChemsAddicted. One definition, two functions: its dynamic initializer 0x142a43470 and its atexit
// destructor 0x142bac8b0.
SettingT<GameSettingCollection> sChemsAddicted("sChemsAddicted", "You have become addicted to %s.");

// @f4 0x142a434d0  shared/formulas/MenuGamesettings.cpp:749
// src: PC_PDB_2019 0x142a434d0: sChemsWithdrawal. One definition, two functions: its dynamic initializer 0x142a434d0 and its atexit
// destructor 0x142bac8f0.
SettingT<GameSettingCollection> sChemsWithdrawal("sChemsWithdrawal", "You are suffering from %s withdrawal.");

// @f4 0x142a43530  shared/formulas/MenuGamesettings.cpp:747
// src: PC_PDB_2019 0x142a43530: sChemsWornOff. One definition, two functions: its dynamic initializer 0x142a43530 and its atexit
// destructor 0x142bac930.
SettingT<GameSettingCollection> sChemsWornOff("sChemsWornOff", "%s has worn off.");

// @f4 0x142a43590  shared/formulas/MenuGamesettings.cpp:80
// src: PC_PDB_2019 0x142a43590: sChoose. One definition, two functions: its dynamic initializer 0x142a43590 and its atexit
// destructor 0x142bac970.
SettingT<GameSettingCollection> sChoose("sChoose", "Choose");

// @f4 0x142a435f0  shared/formulas/MenuGamesettings.cpp:965
// src: PC_PDB_2019 0x142a435f0: sClearSelections. One definition, two functions: its dynamic initializer 0x142a435f0 and its atexit
// destructor 0x142bac9b0.
SettingT<GameSettingCollection> sClearSelections("sClearSelections", "Clear Selections");

// @f4 0x142a43650  shared/formulas/MenuGamesettings.cpp:380
// src: PC_PDB_2019 0x142a43650: sCleared. One definition, two functions: its dynamic initializer 0x142a43650 and its atexit
// destructor 0x142bac9f0.
SettingT<GameSettingCollection> sCleared("sCleared", "Cleared");

// @f4 0x142a436b0  shared/formulas/MenuGamesettings.cpp:212
// src: PC_PDB_2019 0x142a436b0: sClose. One definition, two functions: its dynamic initializer 0x142a436b0 and its atexit
// destructor 0x142baca30.
SettingT<GameSettingCollection> sClose("sClose", "Close");

// @f4 0x142a43710  shared/formulas/MenuGamesettings.cpp:723
// src: PC_PDB_2019 0x142a43710: sCombatCannotActivate. One definition, two functions: its dynamic initializer 0x142a43710 and its atexit
// destructor 0x142baca70.
SettingT<GameSettingCollection> sCombatCannotActivate("sCombatCannotActivate", "You cannot use this while in combat.");

// @f4 0x142a43770  shared/formulas/MenuGamesettings.cpp:373
// src: PC_PDB_2019 0x142a43770: sConfirmAttribute. One definition, two functions: its dynamic initializer 0x142a43770 and its atexit
// destructor 0x142bacab0.
SettingT<GameSettingCollection> sConfirmAttribute("sConfirmAttribute", "Increase %s?");

// @f4 0x142a437d0  shared/formulas/MenuGamesettings.cpp:265
// src: PC_PDB_2019 0x142a437d0: sConfirmContainerTakeAll. One definition, two functions: its dynamic initializer 0x142a437d0 and its atexit
// destructor 0x142bacaf0.
SettingT<GameSettingCollection> sConfirmContainerTakeAll("sConfirmContainerTakeAll", "Are you sure you want to take all?");

// @f4 0x142a43830  shared/formulas/MenuGamesettings.cpp:267
// src: PC_PDB_2019 0x142a43830: sConfirmDeleteContent. One definition, two functions: its dynamic initializer 0x142a43830 and its atexit
// destructor 0x142bacb30.
SettingT<GameSettingCollection> sConfirmDeleteContent("sConfirmDeleteContent", "Are you sure you want to delete this DLC? Game data will be reset.");

// @f4 0x142a43890  shared/formulas/MenuGamesettings.cpp:953
// src: PC_PDB_2019 0x142a43890: sConfirmDisenchant. One definition, two functions: its dynamic initializer 0x142a43890 and its atexit
// destructor 0x142bacb70.
SettingT<GameSettingCollection> sConfirmDisenchant("sConfirmDisenchant", "Are you sure you want to destroy this item and learn its enchantment?");

// @f4 0x142a438f0  shared/formulas/MenuGamesettings.cpp:846
// src: PC_PDB_2019 0x142a438f0: sConfirmExitWorkshopMessage. One definition, two functions: its dynamic initializer 0x142a438f0 and its atexit
// destructor 0x142bacbb0.
SettingT<GameSettingCollection> sConfirmExitWorkshopMessage("sConfirmExitWorkshopMessage", "Do you want to exit Workshop mode?");

// @f4 0x142a43950  shared/formulas/MenuGamesettings.cpp:175
// src: PC_PDB_2019 0x142a43950: sConjuration. One definition, two functions: its dynamic initializer 0x142a43950 and its atexit
// destructor 0x142bacbf0.
SettingT<GameSettingCollection> sConjuration("sConjuration", "CONJURATION");

// @f4 0x142a439b0  shared/formulas/MenuGamesettings.cpp:901
// src: PC_PDB_2019 0x142a439b0: sConstructibleMenuConfirm. One definition, two functions: its dynamic initializer 0x142a439b0 and its atexit
// destructor 0x142bacc30.
SettingT<GameSettingCollection> sConstructibleMenuConfirm("sConstructibleMenuConfirm", "Do you want to create this item?");

// @f4 0x142a43a10  shared/formulas/MenuGamesettings.cpp:898
// src: PC_PDB_2019 0x142a43a10: sConstructibleMenuDescription. One definition, two functions: its dynamic initializer 0x142a43a10 and its atexit
// destructor 0x142bacc70.
SettingT<GameSettingCollection> sConstructibleMenuDescription("sConstructibleMenuDescription", "Choose an item to create");

// @f4 0x142a43a70  shared/formulas/MenuGamesettings.cpp:116
// src: PC_PDB_2019 0x142a43a70: sContainerActivate. One definition, two functions: its dynamic initializer 0x142a43a70 and its atexit
// destructor 0x142baccb0.
SettingT<GameSettingCollection> sContainerActivate("sContainerActivate", "[$OWNER]'s [$CONTAINER]");

// @f4 0x142a43ad0  shared/formulas/MenuGamesettings.cpp:143
// src: PC_PDB_2019 0x142a43ad0: sContainerItemsTitle. One definition, two functions: its dynamic initializer 0x142a43ad0 and its atexit
// destructor 0x142baccf0.
SettingT<GameSettingCollection> sContainerItemsTitle("sContainerItemsTitle", "Inventory");

// @f4 0x142a43b30  shared/formulas/MenuGamesettings.cpp:142
// src: PC_PDB_2019 0x142a43b30: sContainerPlaceChance. One definition, two functions: its dynamic initializer 0x142a43b30 and its atexit
// destructor 0x142bacd30.
SettingT<GameSettingCollection> sContainerPlaceChance("sContainerPlaceChance", "TO PLACE");

// @f4 0x142a43b90  shared/formulas/MenuGamesettings.cpp:141
// src: PC_PDB_2019 0x142a43b90: sContainerStealChance. One definition, two functions: its dynamic initializer 0x142a43b90 and its atexit
// destructor 0x142bacd70.
SettingT<GameSettingCollection> sContainerStealChance("sContainerStealChance", "TO STEAL");

// @f4 0x142a43bf0  shared/formulas/MenuGamesettings.cpp:99
// src: PC_PDB_2019 0x142a43bf0: sContinue. One definition, two functions: its dynamic initializer 0x142a43bf0 and its atexit
// destructor 0x142bacdb0.
SettingT<GameSettingCollection> sContinue("sContinue", "Continue");

// @f4 0x142a43c50  shared/formulas/MenuGamesettings.cpp:814
// src: PC_PDB_2019 0x142a43c50: sContractedDisease. One definition, two functions: its dynamic initializer 0x142a43c50 and its atexit
// destructor 0x142bacdf0.
SettingT<GameSettingCollection> sContractedDisease("sContractedDisease", "You have contracted");

// @f4 0x142a43cb0  shared/formulas/MenuGamesettings.cpp:603
// src: PC_PDB_2019 0x142a43cb0: sControllerOption. One definition, two functions: its dynamic initializer 0x142a43cb0 and its atexit
// destructor 0x142bace30.
SettingT<GameSettingCollection> sControllerOption("sControllerOption", "Turn off controller in the Controls section of the Settings menu to switch back to Keyboard/Mouse.");

// @f4 0x142a43d10  shared/formulas/MenuGamesettings.cpp:705
// src: PC_PDB_2019 0x142a43d10: sCorruptContentMessage. One definition, two functions: its dynamic initializer 0x142a43d10 and its atexit
// destructor 0x142bace70.
SettingT<GameSettingCollection> sCorruptContentMessage("sCorruptContentMessage", "Some of your downloaded content is corrupt and could not be loaded.");

// @f4 0x142a43d70  shared/formulas/MenuGamesettings.cpp:844
// src: PC_PDB_2019 0x142a43d70: sCraft. One definition, two functions: its dynamic initializer 0x142a43d70 and its atexit
// destructor 0x142baceb0.
SettingT<GameSettingCollection> sCraft("sCraft", "Craft");

// @f4 0x142a43dd0  shared/formulas/MenuGamesettings.cpp:899
// src: PC_PDB_2019 0x142a43dd0: sCreate. One definition, two functions: its dynamic initializer 0x142a43dd0 and its atexit
// destructor 0x142bacef0.
SettingT<GameSettingCollection> sCreate("sCreate", "Create");

// @f4 0x142a43e30  shared/formulas/MenuGamesettings.cpp:961
// src: PC_PDB_2019 0x142a43e30: sCreated. One definition, two functions: its dynamic initializer 0x142a43e30 and its atexit
// destructor 0x142bacf30.
SettingT<GameSettingCollection> sCreated("sCreated", "Created");

// @f4 0x142a43e90  shared/formulas/MenuGamesettings.cpp:182
// src: PC_PDB_2019 0x142a43e90: sCreatedPoisonNamePrefix. One definition, two functions: its dynamic initializer 0x142a43e90 and its atexit
// destructor 0x142bacf70.
SettingT<GameSettingCollection> sCreatedPoisonNamePrefix("sCreatedPoisonNamePrefix", "Poison of ");

// @f4 0x142a43ef0  shared/formulas/MenuGamesettings.cpp:181
// src: PC_PDB_2019 0x142a43ef0: sCreatedPotionNamePrefix. One definition, two functions: its dynamic initializer 0x142a43ef0 and its atexit
// destructor 0x142bacfb0.
SettingT<GameSettingCollection> sCreatedPotionNamePrefix("sCreatedPotionNamePrefix", "Potion of ");

// @f4 0x142a43f50  shared/formulas/MenuGamesettings.cpp:729
// src: PC_PDB_2019 0x142a43f50: sCriticalStrike. One definition, two functions: its dynamic initializer 0x142a43f50 and its atexit
// destructor 0x142bacff0.
SettingT<GameSettingCollection> sCriticalStrike("sCriticalStrike", "Critical Strike on");

// @f4 0x142a43fb0  shared/formulas/MenuGamesettings.cpp:379
// src: PC_PDB_2019 0x142a43fb0: sCurrentLocation. One definition, two functions: its dynamic initializer 0x142a43fb0 and its atexit
// destructor 0x142bad030.
SettingT<GameSettingCollection> sCurrentLocation("sCurrentLocation", "Current Location");

// @f4 0x142a44010  shared/formulas/MenuGamesettings.cpp:131
// src: PC_PDB_2019 0x142a44010: sCurrentObjective. One definition, two functions: its dynamic initializer 0x142a44010 and its atexit
// destructor 0x142bad070.
SettingT<GameSettingCollection> sCurrentObjective("sCurrentObjective", "CURRENT OBJECTIVE");

// @f4 0x142a44070  shared/formulas/MenuGamesettings.cpp:64
// src: PC_PDB_2019 0x142a44070: sCursorFilename. One definition, two functions: its dynamic initializer 0x142a44070 and its atexit
// destructor 0x142bad0b0.
SettingT<GameSettingCollection> sCursorFilename("sCursorFilename", "Interface\\Icons\\Misc\\cursor.dds");

// @f4 0x142a440d0  shared/formulas/MenuGamesettings.cpp:903
// src: PC_PDB_2019 0x142a440d0: sDaedric. One definition, two functions: its dynamic initializer 0x142a440d0 and its atexit
// destructor 0x142bad0f0.
SettingT<GameSettingCollection> sDaedric("sDaedric", "DAEDRIC");

// @f4 0x142a44130  shared/formulas/MenuGamesettings.cpp:922
// src: PC_PDB_2019 0x142a44130: sDamage. One definition, two functions: its dynamic initializer 0x142a44130 and its atexit
// destructor 0x142bad130.
SettingT<GameSettingCollection> sDamage("sDamage", "Damage");

// @f4 0x142a44190  shared/formulas/MenuGamesettings.cpp:102
// src: PC_PDB_2019 0x142a44190: sDefaultMessage. One definition, two functions: its dynamic initializer 0x142a44190 and its atexit
// destructor 0x142bad170.
SettingT<GameSettingCollection> sDefaultMessage("sDefaultMessage", "DEFAULT MESSAGE TEXT");

// @f4 0x142a441f0  shared/formulas/MenuGamesettings.cpp:530
// src: PC_PDB_2019 0x142a441f0: sDefaultPlayerName. One definition, two functions: its dynamic initializer 0x142a441f0 and its atexit
// destructor 0x142bad1b0.
SettingT<GameSettingCollection> sDefaultPlayerName("sDefaultPlayerName", "Player Name");

// @f4 0x142a44250  shared/formulas/MenuGamesettings.cpp:684
// src: PC_PDB_2019 0x142a44250: sDeleteSaveGame. One definition, two functions: its dynamic initializer 0x142a44250 and its atexit
// destructor 0x142bad1f0.
SettingT<GameSettingCollection> sDeleteSaveGame("sDeleteSaveGame", "Are you sure you want to delete this save game?");

// @f4 0x142a442b0  shared/formulas/MenuGamesettings.cpp:700
// src: PC_PDB_2019 0x142a442b0: sDeleteSuccessful. One definition, two functions: its dynamic initializer 0x142a442b0 and its atexit
// destructor 0x142bad230.
SettingT<GameSettingCollection> sDeleteSuccessful("sDeleteSuccessful", "Save game deleted.");

// @f4 0x142a44310  shared/formulas/MenuGamesettings.cpp:174
// src: PC_PDB_2019 0x142a44310: sDestruction. One definition, two functions: its dynamic initializer 0x142a44310 and its atexit
// destructor 0x142bad270.
SettingT<GameSettingCollection> sDestruction("sDestruction", "DESTRUCTION");

// @f4 0x142a44370  shared/formulas/MenuGamesettings.cpp:701
// src: PC_PDB_2019 0x142a44370: sDeviceRemoved. One definition, two functions: its dynamic initializer 0x142a44370 and its atexit
// destructor 0x142bad2b0.
SettingT<GameSettingCollection> sDeviceRemoved("sDeviceRemoved", "The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.");

// @f4 0x142a443d0  shared/formulas/MenuGamesettings.cpp:194
// src: PC_PDB_2019 0x142a443d0: sDialogResponseNegative. One definition, two functions: its dynamic initializer 0x142a443d0 and its atexit
// destructor 0x142bad2f0.
SettingT<GameSettingCollection> sDialogResponseNegative("sDialogResponseNegative", "Negative");

// @f4 0x142a44430  shared/formulas/MenuGamesettings.cpp:195
// src: PC_PDB_2019 0x142a44430: sDialogResponseNeutral. One definition, two functions: its dynamic initializer 0x142a44430 and its atexit
// destructor 0x142bad330.
SettingT<GameSettingCollection> sDialogResponseNeutral("sDialogResponseNeutral", "Neutral");

// @f4 0x142a44490  shared/formulas/MenuGamesettings.cpp:193
// src: PC_PDB_2019 0x142a44490: sDialogResponsePositive. One definition, two functions: its dynamic initializer 0x142a44490 and its atexit
// destructor 0x142bad370.
SettingT<GameSettingCollection> sDialogResponsePositive("sDialogResponsePositive", "Positive");

// @f4 0x142a444f0  shared/formulas/MenuGamesettings.cpp:196
// src: PC_PDB_2019 0x142a444f0: sDialogResponseQuestion. One definition, two functions: its dynamic initializer 0x142a444f0 and its atexit
// destructor 0x142bad3b0.
SettingT<GameSettingCollection> sDialogResponseQuestion("sDialogResponseQuestion", "Question");

// @f4 0x142a44550  shared/formulas/MenuGamesettings.cpp:321
// src: PC_PDB_2019 0x142a44550: sDisableHelp. One definition, two functions: its dynamic initializer 0x142a44550 and its atexit
// destructor 0x142bad3f0.
SettingT<GameSettingCollection> sDisableHelp("sDisableHelp", "Disable Help");

// @f4 0x142a445b0  shared/formulas/MenuGamesettings.cpp:604
// src: PC_PDB_2019 0x142a445b0: sDisableXBoxController. One definition, two functions: its dynamic initializer 0x142a445b0 and its atexit
// destructor 0x142bad430.
SettingT<GameSettingCollection> sDisableXBoxController("sDisableXBoxController", "Please connect a controller to continue.");

// @f4 0x142a44610  shared/formulas/MenuGamesettings.cpp:226
// src: PC_PDB_2019 0x142a44610: sDisarm. One definition, two functions: its dynamic initializer 0x142a44610 and its atexit
// destructor 0x142bad470.
SettingT<GameSettingCollection> sDisarm("sDisram", "Disarm");

// @f4 0x142a44670  shared/formulas/MenuGamesettings.cpp:963
// src: PC_PDB_2019 0x142a44670: sDiscoveredEffects. One definition, two functions: its dynamic initializer 0x142a44670 and its atexit
// destructor 0x142bad4b0.
SettingT<GameSettingCollection> sDiscoveredEffects("sDiscoveredEffects", "Discovered effects");

// @f4 0x142a446d0  shared/formulas/MenuGamesettings.cpp:348
// src: PC_PDB_2019 0x142a446d0: sDiscoveredIngredientEffectEating. One definition, two functions: its dynamic initializer 0x142a446d0 and its atexit
// destructor 0x142bad4f0.
SettingT<GameSettingCollection> sDiscoveredIngredientEffectEating("sDiscoveredIngredientEffectEating", "%s discovered from %s");

// @f4 0x142a44730  shared/formulas/MenuGamesettings.cpp:790
// src: PC_PDB_2019 0x142a44730: sDiscoveredText. One definition, two functions: its dynamic initializer 0x142a44730 and its atexit
// destructor 0x142bad530.
SettingT<GameSettingCollection> sDiscoveredText("sDiscoveredText", "Discovered");

// @f4 0x142a44790  shared/formulas/MenuGamesettings.cpp:954
// src: PC_PDB_2019 0x142a44790: sDisenchant. One definition, two functions: its dynamic initializer 0x142a44790 and its atexit
// destructor 0x142bad570.
SettingT<GameSettingCollection> sDisenchant("sDisenchant", "Disenchant");

// @f4 0x142a447f0  shared/formulas/MenuGamesettings.cpp:81
// src: PC_PDB_2019 0x142a447f0: sDone. One definition, two functions: its dynamic initializer 0x142a447f0 and its atexit
// destructor 0x142bad5b0.
SettingT<GameSettingCollection> sDone("sDone", "Done");

// @f4 0x142a44850  shared/formulas/MenuGamesettings.cpp:904
// src: PC_PDB_2019 0x142a44850: sDragon. One definition, two functions: its dynamic initializer 0x142a44850 and its atexit
// destructor 0x142bad5f0.
SettingT<GameSettingCollection> sDragon("sDragon", "DRAGON");

// @f4 0x142a448b0  shared/formulas/MenuGamesettings.cpp:916
// src: PC_PDB_2019 0x142a448b0: sDraugr. One definition, two functions: its dynamic initializer 0x142a448b0 and its atexit
// destructor 0x142bad630.
SettingT<GameSettingCollection> sDraugr("sDraugr", "DRAUGR");

// @f4 0x142a44910  shared/formulas/MenuGamesettings.cpp:577
// src: PC_PDB_2019 0x142a44910: sDropQuestItemWarning. One definition, two functions: its dynamic initializer 0x142a44910 and its atexit
// destructor 0x142bad670.
SettingT<GameSettingCollection> sDropQuestItemWarning("sDropQuestItemWarning", "You cannot remove Quest Items from your Inventory.");

// @f4 0x142a44970  shared/formulas/MenuGamesettings.cpp:820
// src: PC_PDB_2019 0x142a44970: sDungeonCleared. One definition, two functions: its dynamic initializer 0x142a44970 and its atexit
// destructor 0x142bad6b0.
SettingT<GameSettingCollection> sDungeonCleared("sDungeonCleared", "Dungeon Cleared!");

// @f4 0x142a449d0  shared/formulas/MenuGamesettings.cpp:736
// src: PC_PDB_2019 0x142a449d0: sDurationText. One definition, two functions: its dynamic initializer 0x142a449d0 and its atexit
// destructor 0x142bad6f0.
SettingT<GameSettingCollection> sDurationText("sDurationText", "Duration");

// @f4 0x142a44a30  shared/formulas/MenuGamesettings.cpp:905
// src: PC_PDB_2019 0x142a44a30: sDwarven. One definition, two functions: its dynamic initializer 0x142a44a30 and its atexit
// destructor 0x142bad730.
SettingT<GameSettingCollection> sDwarven("sDwarven", "DWARVEN");

// @f4 0x142a44a90  shared/formulas/MenuGamesettings.cpp:906
// src: PC_PDB_2019 0x142a44a90: sEbony. One definition, two functions: its dynamic initializer 0x142a44a90 and its atexit
// destructor 0x142bad770.
SettingT<GameSettingCollection> sEbony("sEbony", "EBONY");

// @f4 0x142a44af0  shared/formulas/MenuGamesettings.cpp:743
// src: PC_PDB_2019 0x142a44af0: sEffectAlreadyAdded. One definition, two functions: its dynamic initializer 0x142a44af0 and its atexit
// destructor 0x142bad7b0.
SettingT<GameSettingCollection> sEffectAlreadyAdded("sEffectAlreadyAdded", "Effect has already been added.  Edit the effect instead.");

// @f4 0x142a44b50  shared/formulas/MenuGamesettings.cpp:346
// src: PC_PDB_2019 0x142a44b50: sEffectsListDisplayHour. One definition, two functions: its dynamic initializer 0x142a44b50 and its atexit
// destructor 0x142bad7f0.
SettingT<GameSettingCollection> sEffectsListDisplayHour("sEffectsListDisplayHour", "hour");

// @f4 0x142a44bb0  shared/formulas/MenuGamesettings.cpp:343
// src: PC_PDB_2019 0x142a44bb0: sEffectsListDisplayHours. One definition, two functions: its dynamic initializer 0x142a44bb0 and its atexit
// destructor 0x142bad830.
SettingT<GameSettingCollection> sEffectsListDisplayHours("sEffectsListDisplayHours", "hours");

// @f4 0x142a44c10  shared/formulas/MenuGamesettings.cpp:345
// src: PC_PDB_2019 0x142a44c10: sEffectsListDisplayMin. One definition, two functions: its dynamic initializer 0x142a44c10 and its atexit
// destructor 0x142bad870.
SettingT<GameSettingCollection> sEffectsListDisplayMin("sEffectsListDisplayMin", "min");

// @f4 0x142a44c70  shared/formulas/MenuGamesettings.cpp:342
// src: PC_PDB_2019 0x142a44c70: sEffectsListDisplayMins. One definition, two functions: its dynamic initializer 0x142a44c70 and its atexit
// destructor 0x142bad8b0.
SettingT<GameSettingCollection> sEffectsListDisplayMins("sEffectsListDisplayMins", "mins");

// @f4 0x142a44cd0  shared/formulas/MenuGamesettings.cpp:344
// src: PC_PDB_2019 0x142a44cd0: sEffectsListDisplaySec. One definition, two functions: its dynamic initializer 0x142a44cd0 and its atexit
// destructor 0x142bad8f0.
SettingT<GameSettingCollection> sEffectsListDisplaySec("sEffectsListDisplaySec", "sec");

// @f4 0x142a44d30  shared/formulas/MenuGamesettings.cpp:340
// src: PC_PDB_2019 0x142a44d30: sEffectsListDisplaySecs. One definition, two functions: its dynamic initializer 0x142a44d30 and its atexit
// destructor 0x142bad930.
SettingT<GameSettingCollection> sEffectsListDisplaySecs("sEffectsListDisplaySecs", "secs");

// @f4 0x142a44d90  shared/formulas/MenuGamesettings.cpp:341
// src: PC_PDB_2019 0x142a44d90: sEffectsListDisplaySecsShort. One definition, two functions: its dynamic initializer 0x142a44d90 and its atexit
// destructor 0x142bad970.
SettingT<GameSettingCollection> sEffectsListDisplaySecsShort("sEffectsListDisplaySecsShort", "s");

// @f4 0x142a44df0  shared/formulas/MenuGamesettings.cpp:642
// src: PC_PDB_2019 0x142a44df0: sEjectTape. One definition, two functions: its dynamic initializer 0x142a44df0 and its atexit
// destructor 0x142bad9b0.
SettingT<GameSettingCollection> sEjectTape("sEjectTape", "Eject Holotape");

// @f4 0x142a44e50  shared/formulas/MenuGamesettings.cpp:908
// src: PC_PDB_2019 0x142a44e50: sElven. One definition, two functions: its dynamic initializer 0x142a44e50 and its atexit
// destructor 0x142bad9f0.
SettingT<GameSettingCollection> sElven("sElven", "ELVEN");

// @f4 0x142a44eb0  shared/formulas/MenuGamesettings.cpp:114
// src: PC_PDB_2019 0x142a44eb0: sEmpty. One definition, two functions: its dynamic initializer 0x142a44eb0 and its atexit
// destructor 0x142bada30.
SettingT<GameSettingCollection> sEmpty("sEmpty", "Empty");

// @f4 0x142a44f10  shared/formulas/MenuGamesettings.cpp:322
// src: PC_PDB_2019 0x142a44f10: sEnableHelp. One definition, two functions: its dynamic initializer 0x142a44f10 and its atexit
// destructor 0x142bada70.
SettingT<GameSettingCollection> sEnableHelp("sEnableHelp", "Enable Help");

// @f4 0x142a44f70  shared/formulas/MenuGamesettings.cpp:958
// src: PC_PDB_2019 0x142a44f70: sEnchantArmorIncompatible. One definition, two functions: its dynamic initializer 0x142a44f70 and its atexit
// destructor 0x142badab0.
SettingT<GameSettingCollection> sEnchantArmorIncompatible("sEnchantArmorIncompatible", "Chosen enchantment cannot be applied to this item");

// @f4 0x142a44fd0  shared/formulas/MenuGamesettings.cpp:952
// src: PC_PDB_2019 0x142a44fd0: sEnchantDeconstructMenuDescription. One definition, two functions: its dynamic initializer 0x142a44fd0 and its atexit
// destructor 0x142badaf0.
SettingT<GameSettingCollection> sEnchantDeconstructMenuDescription("sEnchantDeconstructMenuDescription", "Choose an item to destroy and learn its effects");

// @f4 0x142a45030  shared/formulas/MenuGamesettings.cpp:957
// src: PC_PDB_2019 0x142a45030: sEnchantInsufficientCharge. One definition, two functions: its dynamic initializer 0x142a45030 and its atexit
// destructor 0x142badb30.
SettingT<GameSettingCollection> sEnchantInsufficientCharge("sEnchantInsufficientCharge", "Insufficient charge for enchantment");

// @f4 0x142a45090  shared/formulas/MenuGamesettings.cpp:946
// src: PC_PDB_2019 0x142a45090: sEnchantItem. One definition, two functions: its dynamic initializer 0x142a45090 and its atexit
// destructor 0x142badb70.
SettingT<GameSettingCollection> sEnchantItem("sEnchantItem", "Enchant item?");

// @f4 0x142a450f0  shared/formulas/MenuGamesettings.cpp:940
// src: PC_PDB_2019 0x142a450f0: sEnchantMenuDescription. One definition, two functions: its dynamic initializer 0x142a450f0 and its atexit
// destructor 0x142badbb0.
SettingT<GameSettingCollection> sEnchantMenuDescription("sEnchantMenuDescription", "Choose an item to destroy and learn its Enchantment, or combine an Item, Enchantment, and Soul Gem to create magic items");

// @f4 0x142a45150  shared/formulas/MenuGamesettings.cpp:956
// src: PC_PDB_2019 0x142a45150: sEnchantMustChooseItems. One definition, two functions: its dynamic initializer 0x142a45150 and its atexit
// destructor 0x142badbf0.
SettingT<GameSettingCollection> sEnchantMustChooseItems("sEnchantMustChooseItems", "Choose an item, enchantment, and soul gem");

// @f4 0x142a451b0  shared/formulas/MenuGamesettings.cpp:939
// src: PC_PDB_2019 0x142a451b0: sEnchanting. One definition, two functions: its dynamic initializer 0x142a451b0 and its atexit
// destructor 0x142badc30.
SettingT<GameSettingCollection> sEnchanting("sEnchanting", "Enchanting");

// @f4 0x142a45210  shared/formulas/MenuGamesettings.cpp:942
// src: PC_PDB_2019 0x142a45210: sEnchantment. One definition, two functions: its dynamic initializer 0x142a45210 and its atexit
// destructor 0x142badc70.
SettingT<GameSettingCollection> sEnchantment("sEnchantment", "Enchantment");

// @f4 0x142a45270  shared/formulas/MenuGamesettings.cpp:955
// src: PC_PDB_2019 0x142a45270: sEnchantmentKnown. One definition, two functions: its dynamic initializer 0x142a45270 and its atexit
// destructor 0x142badcb0.
SettingT<GameSettingCollection> sEnchantmentKnown("sEnchantmentKnown", "The enchantment on this item is already known");

// @f4 0x142a452d0  shared/formulas/MenuGamesettings.cpp:951
// src: PC_PDB_2019 0x142a452d0: sEnchantmentsLearned. One definition, two functions: its dynamic initializer 0x142a452d0 and its atexit
// destructor 0x142badcf0.
SettingT<GameSettingCollection> sEnchantmentsLearned("sEnchantmentsLearned", "You learned the %s enchantment from destroying this item.");

// @f4 0x142a45330  shared/formulas/MenuGamesettings.cpp:948
// src: PC_PDB_2019 0x142a45330: sEnterItemName. One definition, two functions: its dynamic initializer 0x142a45330 and its atexit
// destructor 0x142badd30.
SettingT<GameSettingCollection> sEnterItemName("sEnterItemName", "Enter Item Name");

// @f4 0x142a45390  shared/formulas/MenuGamesettings.cpp:110
// src: PC_PDB_2019 0x142a45390: sEnterName. One definition, two functions: its dynamic initializer 0x142a45390 and its atexit
// destructor 0x142badd70.
SettingT<GameSettingCollection> sEnterName("sEnterName", "Enter character name.");

// @f4 0x142a453f0  shared/formulas/MenuGamesettings.cpp:112
// src: PC_PDB_2019 0x142a453f0: sEnterNameGeneric. One definition, two functions: its dynamic initializer 0x142a453f0 and its atexit
// destructor 0x142baddb0.
SettingT<GameSettingCollection> sEnterNameGeneric("sEnterNameGeneric", "Enter name.");

// @f4 0x142a45450  shared/formulas/MenuGamesettings.cpp:89
// src: PC_PDB_2019 0x142a45450: sEquipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a45450 and its atexit
// destructor 0x142baddf0.
SettingT<GameSettingCollection> sEquipItemOnPlayer("sEquipItemOnPlayer", "was equipped.");

// @f4 0x142a454b0  shared/formulas/MenuGamesettings.cpp:721
// src: PC_PDB_2019 0x142a454b0: sEssentialCharacterDown. One definition, two functions: its dynamic initializer 0x142a454b0 and its atexit
// destructor 0x142bade30.
SettingT<GameSettingCollection> sEssentialCharacterDown("sEssentialCharacterDown", "is unconscious.");

// @f4 0x142a45510  shared/formulas/MenuGamesettings.cpp:105
// src: PC_PDB_2019 0x142a45510: sExit. One definition, two functions: its dynamic initializer 0x142a45510 and its atexit
// destructor 0x142bade70.
SettingT<GameSettingCollection> sExit("sExit", "Exit");

// @f4 0x142a45570  shared/formulas/MenuGamesettings.cpp:1121
// src: PC_PDB_2019 0x142a45570: sExitWorkbenchMenu. One definition, two functions: its dynamic initializer 0x142a45570 and its atexit
// destructor 0x142badeb0.
SettingT<GameSettingCollection> sExitWorkbenchMenu("sExitWorkbenchMenu", "Exit Workbench?");

// @f4 0x142a455d0  shared/formulas/MenuGamesettings.cpp:529
// src: PC_PDB_2019 0x142a455d0: sExitsaveAbbrev. One definition, two functions: its dynamic initializer 0x142a455d0 and its atexit
// destructor 0x142badef0.
SettingT<GameSettingCollection> sExitsaveAbbrev("sExitsaveAbbrev", "EXIT");

// @f4 0x142a45630  shared/formulas/MenuGamesettings.cpp:978
// src: PC_PDB_2019 0x142a45630: sExpert. One definition, two functions: its dynamic initializer 0x142a45630 and its atexit
// destructor 0x142badf30.
SettingT<GameSettingCollection> sExpert("sExpert", "Expert");

// @f4 0x142a45690  shared/formulas/MenuGamesettings.cpp:984
// src: PC_PDB_2019 0x142a45690: sExpertDisplayName. One definition, two functions: its dynamic initializer 0x142a45690 and its atexit
// destructor 0x142badf70.
SettingT<GameSettingCollection> sExpertDisplayName("sExpertDisplayName", "Expert");

// @f4 0x142a456f0  shared/formulas/MenuGamesettings.cpp:107
// src: PC_PDB_2019 0x142a456f0: sFailedActivation. One definition, two functions: its dynamic initializer 0x142a456f0 and its atexit
// destructor 0x142badfb0.
SettingT<GameSettingCollection> sFailedActivation("sFailedActivation", "This object cannot be activated right now.");

// @f4 0x142a45750  shared/formulas/MenuGamesettings.cpp:909
// src: PC_PDB_2019 0x142a45750: sFalmer. One definition, two functions: its dynamic initializer 0x142a45750 and its atexit
// destructor 0x142badff0.
SettingT<GameSettingCollection> sFalmer("sFalmer", "FALMER");

// @f4 0x142a457b0  shared/formulas/MenuGamesettings.cpp:781
// src: PC_PDB_2019 0x142a457b0: sFastTravelNoTravelHealthDamage. One definition, two functions: its dynamic initializer 0x142a457b0 and its atexit
// destructor 0x142bae030.
SettingT<GameSettingCollection> sFastTravelNoTravelHealthDamage("sFastTravelNoTravelHealthDamage", "You can't fast travel while taking health damage");

// @f4 0x142a45810  shared/formulas/MenuGamesettings.cpp:266
// src: PC_PDB_2019 0x142a45810: sFatigueWarningString. One definition, two functions: its dynamic initializer 0x142a45810 and its atexit
// destructor 0x142bae070.
SettingT<GameSettingCollection> sFatigueWarningString("sFatigueWarningString", "+FATIGUE");

// @f4 0x142a45870  shared/formulas/MenuGamesettings.cpp:892
// src: PC_PDB_2019 0x142a45870: sFavoriteComponents. One definition, two functions: its dynamic initializer 0x142a45870 and its atexit
// destructor 0x142bae0b0.
SettingT<GameSettingCollection> sFavoriteComponents("sFavoriteComponents", "TAG FOR SEARCH");

// @f4 0x142a458d0  shared/formulas/MenuGamesettings.cpp:170
// src: PC_PDB_2019 0x142a458d0: sFavorites. One definition, two functions: its dynamic initializer 0x142a458d0 and its atexit
// destructor 0x142bae0f0.
SettingT<GameSettingCollection> sFavorites("sFavorites", "FAVORITES");

// @f4 0x142a45930  shared/formulas/MenuGamesettings.cpp:693
// src: PC_PDB_2019 0x142a45930: sFileNotFound. One definition, two functions: its dynamic initializer 0x142a45930 and its atexit
// destructor 0x142bae130.
SettingT<GameSettingCollection> sFileNotFound("sFileNotFound", "File does not exist");

// @f4 0x142a45990  shared/formulas/MenuGamesettings.cpp:710
// src: PC_PDB_2019 0x142a45990: sFindingContentMessage. One definition, two functions: its dynamic initializer 0x142a45990 and its atexit
// destructor 0x142bae170.
SettingT<GameSettingCollection> sFindingContentMessage("sFindingContentMessage", "Looking for content.  Please wait.");

// @f4 0x142a459f0  shared/formulas/MenuGamesettings.cpp:163
// src: PC_PDB_2019 0x142a459f0: sFood. One definition, two functions: its dynamic initializer 0x142a459f0 and its atexit
// destructor 0x142bae1b0.
SettingT<GameSettingCollection> sFood("sFood", "FOOD");

// @f4 0x142a45a50  shared/formulas/MenuGamesettings.cpp:73
// src: PC_PDB_2019 0x142a45a50: sFor. One definition, two functions: its dynamic initializer 0x142a45a50 and its atexit
// destructor 0x142bae1f0.
SettingT<GameSettingCollection> sFor("sFor", "for");

// @f4 0x142a45ab0  shared/formulas/MenuGamesettings.cpp:201
// src: PC_PDB_2019 0x142a45ab0: sFullHealth. One definition, two functions: its dynamic initializer 0x142a45ab0 and its atexit
// destructor 0x142bae230.
SettingT<GameSettingCollection> sFullHealth("sFullHealth", "You are already at full health.");

// @f4 0x142a45b10  shared/formulas/MenuGamesettings.cpp:217
// src: PC_PDB_2019 0x142a45b10: sFurnitureSleep. One definition, two functions: its dynamic initializer 0x142a45b10 and its atexit
// destructor 0x142bae270.
SettingT<GameSettingCollection> sFurnitureSleep("sFurnitureSleep", "Sleep");

// @f4 0x142a45b70  shared/formulas/MenuGamesettings.cpp:910
// src: PC_PDB_2019 0x142a45b70: sGlass. One definition, two functions: its dynamic initializer 0x142a45b70 and its atexit
// destructor 0x142bae2b0.
SettingT<GameSettingCollection> sGlass("sGlass", "GLASS");

// @f4 0x142a45bd0  shared/formulas/MenuGamesettings.cpp:75
// src: PC_PDB_2019 0x142a45bd0: sGold. One definition, two functions: its dynamic initializer 0x142a45bd0 and its atexit
// destructor 0x142bae2f0.
SettingT<GameSettingCollection> sGold("sGold", "gold");

// @f4 0x142a45c30  shared/formulas/MenuGamesettings.cpp:765
// src: PC_PDB_2019 0x142a45c30: sGotAwayWithStealing. One definition, two functions: its dynamic initializer 0x142a45c30 and its atexit
// destructor 0x142bae330.
SettingT<GameSettingCollection> sGotAwayWithStealing("sGotAwayWithStealing", "got away with stealing");

// @f4 0x142a45c90  shared/formulas/MenuGamesettings.cpp:235
// src: PC_PDB_2019 0x142a45c90: sHUDArmorRating. One definition, two functions: its dynamic initializer 0x142a45c90 and its atexit
// destructor 0x142bae370.
SettingT<GameSettingCollection> sHUDArmorRating("sHUDArmorRating", "ARMOR RATING");

// @f4 0x142a45cf0  shared/formulas/MenuGamesettings.cpp:254
// src: PC_PDB_2019 0x142a45cf0: sHUDCommandAssign. One definition, two functions: its dynamic initializer 0x142a45cf0 and its atexit
// destructor 0x142bae3b0.
SettingT<GameSettingCollection> sHUDCommandAssign("sHUDCommandAssign", "Assign");

// @f4 0x142a45d50  shared/formulas/MenuGamesettings.cpp:250
// src: PC_PDB_2019 0x142a45d50: sHUDCommandAttack. One definition, two functions: its dynamic initializer 0x142a45d50 and its atexit
// destructor 0x142bae3f0.
SettingT<GameSettingCollection> sHUDCommandAttack("sHUDCommandAttack", "Attack");

// @f4 0x142a45db0  shared/formulas/MenuGamesettings.cpp:245
// src: PC_PDB_2019 0x142a45db0: sHUDCommandCall. One definition, two functions: its dynamic initializer 0x142a45db0 and its atexit
// destructor 0x142bae430.
SettingT<GameSettingCollection> sHUDCommandCall("sHUDCommandCall", "Command");

// @f4 0x142a45e10  shared/formulas/MenuGamesettings.cpp:244
// src: PC_PDB_2019 0x142a45e10: sHUDCommandDrink. One definition, two functions: its dynamic initializer 0x142a45e10 and its atexit
// destructor 0x142bae470.
SettingT<GameSettingCollection> sHUDCommandDrink("sHUDCommandDrink", "Drink Water");

// @f4 0x142a45e70  shared/formulas/MenuGamesettings.cpp:256
// src: PC_PDB_2019 0x142a45e70: sHUDCommandEnter. One definition, two functions: its dynamic initializer 0x142a45e70 and its atexit
// destructor 0x142bae4b0.
SettingT<GameSettingCollection> sHUDCommandEnter("sHUDCommandEnter", "Enter");

// @f4 0x142a45ed0  shared/formulas/MenuGamesettings.cpp:247
// src: PC_PDB_2019 0x142a45ed0: sHUDCommandFollow. One definition, two functions: its dynamic initializer 0x142a45ed0 and its atexit
// destructor 0x142bae4f0.
SettingT<GameSettingCollection> sHUDCommandFollow("sHUDCommandFollow", "Follow");

// @f4 0x142a45f30  shared/formulas/MenuGamesettings.cpp:253
// src: PC_PDB_2019 0x142a45f30: sHUDCommandHeal. One definition, two functions: its dynamic initializer 0x142a45f30 and its atexit
// destructor 0x142bae530.
SettingT<GameSettingCollection> sHUDCommandHeal("sHUDCommandHeal", "Stimpak");

// @f4 0x142a45f90  shared/formulas/MenuGamesettings.cpp:248
// src: PC_PDB_2019 0x142a45f90: sHUDCommandInspect. One definition, two functions: its dynamic initializer 0x142a45f90 and its atexit
// destructor 0x142bae570.
SettingT<GameSettingCollection> sHUDCommandInspect("sHUDCommandInspect", "Inspect");

// @f4 0x142a45ff0  shared/formulas/MenuGamesettings.cpp:249
// src: PC_PDB_2019 0x142a45ff0: sHUDCommandInspectChair. One definition, two functions: its dynamic initializer 0x142a45ff0 and its atexit
// destructor 0x142bae5b0.
SettingT<GameSettingCollection> sHUDCommandInspectChair("sHUDCommandInspectChair", "Sit");

// @f4 0x142a46050  shared/formulas/MenuGamesettings.cpp:252
// src: PC_PDB_2019 0x142a46050: sHUDCommandMove. One definition, two functions: its dynamic initializer 0x142a46050 and its atexit
// destructor 0x142bae5f0.
SettingT<GameSettingCollection> sHUDCommandMove("sHUDCommandMove", "Go");

// @f4 0x142a460b0  shared/formulas/MenuGamesettings.cpp:251
// src: PC_PDB_2019 0x142a460b0: sHUDCommandRetrieve. One definition, two functions: its dynamic initializer 0x142a460b0 and its atexit
// destructor 0x142bae630.
SettingT<GameSettingCollection> sHUDCommandRetrieve("sHUDCommandRetrieve", "Get");

// @f4 0x142a46110  shared/formulas/MenuGamesettings.cpp:255
// src: PC_PDB_2019 0x142a46110: sHUDCommandRide. One definition, two functions: its dynamic initializer 0x142a46110 and its atexit
// destructor 0x142bae670.
SettingT<GameSettingCollection> sHUDCommandRide("sHUDCommandRide", "Ride");

// @f4 0x142a46170  shared/formulas/MenuGamesettings.cpp:246
// src: PC_PDB_2019 0x142a46170: sHUDCommandStay. One definition, two functions: its dynamic initializer 0x142a46170 and its atexit
// destructor 0x142bae6b0.
SettingT<GameSettingCollection> sHUDCommandStay("sHUDCommandStay", "Stay");

// @f4 0x142a461d0  shared/formulas/MenuGamesettings.cpp:237
// src: PC_PDB_2019 0x142a461d0: sHUDCompleted. One definition, two functions: its dynamic initializer 0x142a461d0 and its atexit
// destructor 0x142bae6f0.
SettingT<GameSettingCollection> sHUDCompleted("sHUDCompleted", "Completed");

// @f4 0x142a46230  shared/formulas/MenuGamesettings.cpp:234
// src: PC_PDB_2019 0x142a46230: sHUDDamage. One definition, two functions: its dynamic initializer 0x142a46230 and its atexit
// destructor 0x142bae730.
SettingT<GameSettingCollection> sHUDDamage("sHUDDamage", "DAMAGE");

// @f4 0x142a46290  shared/formulas/MenuGamesettings.cpp:243
// src: PC_PDB_2019 0x142a46290: sHUDDrink. One definition, two functions: its dynamic initializer 0x142a46290 and its atexit
// destructor 0x142bae770.
SettingT<GameSettingCollection> sHUDDrink("sHUDDrink", "WATER\nDRINK");

// @f4 0x142a462f0  shared/formulas/MenuGamesettings.cpp:238
// src: PC_PDB_2019 0x142a462f0: sHUDFailed. One definition, two functions: its dynamic initializer 0x142a462f0 and its atexit
// destructor 0x142bae7b0.
SettingT<GameSettingCollection> sHUDFailed("sHUDFailed", "Failed");

// @f4 0x142a46350  shared/formulas/MenuGamesettings.cpp:239
// src: PC_PDB_2019 0x142a46350: sHUDFailed_UpperCase. One definition, two functions: its dynamic initializer 0x142a46350 and its atexit
// destructor 0x142bae7f0.
SettingT<GameSettingCollection> sHUDFailed_UpperCase("sHUDFailed_UpperCase", "FAILED");

// @f4 0x142a463b0  shared/formulas/MenuGamesettings.cpp:242
// src: PC_PDB_2019 0x142a463b0: sHUDLevelUp. One definition, two functions: its dynamic initializer 0x142a463b0 and its atexit
// destructor 0x142bae830.
SettingT<GameSettingCollection> sHUDLevelUp("sHUDLevelUp", "LEVEL UP!");

// @f4 0x142a46410  shared/formulas/MenuGamesettings.cpp:257
// src: PC_PDB_2019 0x142a46410: sHUDRads. One definition, two functions: its dynamic initializer 0x142a46410 and its atexit
// destructor 0x142bae870.
SettingT<GameSettingCollection> sHUDRads("sHUDRads", "RADS");

// @f4 0x142a46470  shared/formulas/MenuGamesettings.cpp:236
// src: PC_PDB_2019 0x142a46470: sHUDStarted. One definition, two functions: its dynamic initializer 0x142a46470 and its atexit
// destructor 0x142bae8b0.
SettingT<GameSettingCollection> sHUDStarted("sHUDStarted", "Started");

// @f4 0x142a464d0  shared/formulas/MenuGamesettings.cpp:241
// src: PC_PDB_2019 0x142a464d0: sHUDXP. One definition, two functions: its dynamic initializer 0x142a464d0 and its atexit
// destructor 0x142bae8f0.
SettingT<GameSettingCollection> sHUDXP("sHUDXP", "XP");

// @f4 0x142a46530  shared/formulas/MenuGamesettings.cpp:630
// src: PC_PDB_2019 0x142a46530: sHackingAccepted. One definition, two functions: its dynamic initializer 0x142a46530 and its atexit
// destructor 0x142bae930.
SettingT<GameSettingCollection> sHackingAccepted("sHackingAccepted", "Password Accepted.");

// @f4 0x142a46590  shared/formulas/MenuGamesettings.cpp:635
// src: PC_PDB_2019 0x142a46590: sHackingDudRemoved. One definition, two functions: its dynamic initializer 0x142a46590 and its atexit
// destructor 0x142bae970.
SettingT<GameSettingCollection> sHackingDudRemoved("sHackingDudRemoved", "Dud Removed");

// @f4 0x142a465f0  shared/formulas/MenuGamesettings.cpp:634
// src: PC_PDB_2019 0x142a465f0: sHackingError. One definition, two functions: its dynamic initializer 0x142a465f0 and its atexit
// destructor 0x142bae9b0.
SettingT<GameSettingCollection> sHackingError("sHackingError", "Error");

// @f4 0x142a46650  shared/formulas/MenuGamesettings.cpp:627
// src: PC_PDB_2019 0x142a46650: sHackingGateFail. One definition, two functions: its dynamic initializer 0x142a46650 and its atexit
// destructor 0x142bae9f0.
SettingT<GameSettingCollection> sHackingGateFail("sHackingGateFail", "Your intelligence is too low.");

// @f4 0x142a466b0  shared/formulas/MenuGamesettings.cpp:628
// src: PC_PDB_2019 0x142a466b0: sHackingKeyOnly. One definition, two functions: its dynamic initializer 0x142a466b0 and its atexit
// destructor 0x142baea30.
SettingT<GameSettingCollection> sHackingKeyOnly("sHackingKeyOnly", "%s needed for terminal.");

// @f4 0x142a46710  shared/formulas/MenuGamesettings.cpp:632
// src: PC_PDB_2019 0x142a46710: sHackingLikeness. One definition, two functions: its dynamic initializer 0x142a46710 and its atexit
// destructor 0x142baea70.
SettingT<GameSettingCollection> sHackingLikeness("sHackingLikeness", "Likeness=%d");

// @f4 0x142a46770  shared/formulas/MenuGamesettings.cpp:633
// src: PC_PDB_2019 0x142a46770: sHackingLockout. One definition, two functions: its dynamic initializer 0x142a46770 and its atexit
// destructor 0x142baeab0.
SettingT<GameSettingCollection> sHackingLockout("sHackingLockout", "Init Lockout");

// @f4 0x142a467d0  shared/formulas/MenuGamesettings.cpp:631
// src: PC_PDB_2019 0x142a467d0: sHackingRejected. One definition, two functions: its dynamic initializer 0x142a467d0 and its atexit
// destructor 0x142baeaf0.
SettingT<GameSettingCollection> sHackingRejected("sHackingRejected", "Entry denied");

// @f4 0x142a46830  shared/formulas/MenuGamesettings.cpp:636
// src: PC_PDB_2019 0x142a46830: sHackingTriesReset. One definition, two functions: its dynamic initializer 0x142a46830 and its atexit
// destructor 0x142baeb30.
SettingT<GameSettingCollection> sHackingTriesReset("sHackingTriesReset", "Tries Reset");

// @f4 0x142a46890  shared/formulas/MenuGamesettings.cpp:450
// src: PC_PDB_2019 0x142a46890: sHairColor0. One definition, two functions: its dynamic initializer 0x142a46890 and its atexit
// destructor 0x142baeb70.
SettingT<GameSettingCollection> sHairColor0("sHairColor0", "sHairColor0");

// @f4 0x142a468f0  shared/formulas/MenuGamesettings.cpp:460
// src: PC_PDB_2019 0x142a468f0: sHairColor10. One definition, two functions: its dynamic initializer 0x142a468f0 and its atexit
// destructor 0x142baebb0.
SettingT<GameSettingCollection> sHairColor10("sHairColor10", "sHairColor10");

// @f4 0x142a46950  shared/formulas/MenuGamesettings.cpp:461
// src: PC_PDB_2019 0x142a46950: sHairColor11. One definition, two functions: its dynamic initializer 0x142a46950 and its atexit
// destructor 0x142baebf0.
SettingT<GameSettingCollection> sHairColor11("sHairColor11", "sHairColor11");

// @f4 0x142a469b0  shared/formulas/MenuGamesettings.cpp:462
// src: PC_PDB_2019 0x142a469b0: sHairColor12. One definition, two functions: its dynamic initializer 0x142a469b0 and its atexit
// destructor 0x142baec30.
SettingT<GameSettingCollection> sHairColor12("sHairColor12", "sHairColor12");

// @f4 0x142a46a10  shared/formulas/MenuGamesettings.cpp:463
// src: PC_PDB_2019 0x142a46a10: sHairColor13. One definition, two functions: its dynamic initializer 0x142a46a10 and its atexit
// destructor 0x142baec70.
SettingT<GameSettingCollection> sHairColor13("sHairColor13", "sHairColor13");

// @f4 0x142a46a70  shared/formulas/MenuGamesettings.cpp:464
// src: PC_PDB_2019 0x142a46a70: sHairColor14. One definition, two functions: its dynamic initializer 0x142a46a70 and its atexit
// destructor 0x142baecb0.
SettingT<GameSettingCollection> sHairColor14("sHairColor14", "sHairColor14");

// @f4 0x142a46ad0  shared/formulas/MenuGamesettings.cpp:465
// src: PC_PDB_2019 0x142a46ad0: sHairColor15. One definition, two functions: its dynamic initializer 0x142a46ad0 and its atexit
// destructor 0x142baecf0.
SettingT<GameSettingCollection> sHairColor15("sHairColor15", "sHairColor15");

// @f4 0x142a46b30  shared/formulas/MenuGamesettings.cpp:451
// src: PC_PDB_2019 0x142a46b30: sHairColor1. One definition, two functions: its dynamic initializer 0x142a46b30 and its atexit
// destructor 0x142baed30.
SettingT<GameSettingCollection> sHairColor1("sHairColor1", "sHairColor1");

// @f4 0x142a46b90  shared/formulas/MenuGamesettings.cpp:452
// src: PC_PDB_2019 0x142a46b90: sHairColor2. One definition, two functions: its dynamic initializer 0x142a46b90 and its atexit
// destructor 0x142baed70.
SettingT<GameSettingCollection> sHairColor2("sHairColor2", "sHairColor2");

// @f4 0x142a46bf0  shared/formulas/MenuGamesettings.cpp:453
// src: PC_PDB_2019 0x142a46bf0: sHairColor3. One definition, two functions: its dynamic initializer 0x142a46bf0 and its atexit
// destructor 0x142baedb0.
SettingT<GameSettingCollection> sHairColor3("sHairColor3", "sHairColor3");

// @f4 0x142a46c50  shared/formulas/MenuGamesettings.cpp:454
// src: PC_PDB_2019 0x142a46c50: sHairColor4. One definition, two functions: its dynamic initializer 0x142a46c50 and its atexit
// destructor 0x142baedf0.
SettingT<GameSettingCollection> sHairColor4("sHairColor4", "sHairColor4");

// @f4 0x142a46cb0  shared/formulas/MenuGamesettings.cpp:455
// src: PC_PDB_2019 0x142a46cb0: sHairColor5. One definition, two functions: its dynamic initializer 0x142a46cb0 and its atexit
// destructor 0x142baee30.
SettingT<GameSettingCollection> sHairColor5("sHairColor5", "sHairColor5");

// @f4 0x142a46d10  shared/formulas/MenuGamesettings.cpp:456
// src: PC_PDB_2019 0x142a46d10: sHairColor6. One definition, two functions: its dynamic initializer 0x142a46d10 and its atexit
// destructor 0x142baee70.
SettingT<GameSettingCollection> sHairColor6("sHairColor6", "sHairColor6");

// @f4 0x142a46d70  shared/formulas/MenuGamesettings.cpp:457
// src: PC_PDB_2019 0x142a46d70: sHairColor7. One definition, two functions: its dynamic initializer 0x142a46d70 and its atexit
// destructor 0x142baeeb0.
SettingT<GameSettingCollection> sHairColor7("sHairColor7", "sHairColor7");

// @f4 0x142a46dd0  shared/formulas/MenuGamesettings.cpp:458
// src: PC_PDB_2019 0x142a46dd0: sHairColor8. One definition, two functions: its dynamic initializer 0x142a46dd0 and its atexit
// destructor 0x142baeef0.
SettingT<GameSettingCollection> sHairColor8("sHairColor8", "sHairColor8");

// @f4 0x142a46e30  shared/formulas/MenuGamesettings.cpp:459
// src: PC_PDB_2019 0x142a46e30: sHairColor9. One definition, two functions: its dynamic initializer 0x142a46e30 and its atexit
// destructor 0x142baef30.
SettingT<GameSettingCollection> sHairColor9("sHairColor9", "sHairColor9");

// @f4 0x142a46e90  shared/formulas/MenuGamesettings.cpp:209
// src: PC_PDB_2019 0x142a46e90: sHarvest. One definition, two functions: its dynamic initializer 0x142a46e90 and its atexit
// destructor 0x142baef70.
SettingT<GameSettingCollection> sHarvest("sHarvest", "Harvest");

// @f4 0x142a46ef0  shared/formulas/MenuGamesettings.cpp:147
// src: PC_PDB_2019 0x142a46ef0: sHealth. One definition, two functions: its dynamic initializer 0x142a46ef0 and its atexit
// destructor 0x142baefb0.
SettingT<GameSettingCollection> sHealth("sHealth", "HP");

// @f4 0x142a46f50  shared/formulas/MenuGamesettings.cpp:598
// src: PC_PDB_2019 0x142a46f50: sHeavyArmorNoJump. One definition, two functions: its dynamic initializer 0x142a46f50 and its atexit
// destructor 0x142baeff0.
SettingT<GameSettingCollection> sHeavyArmorNoJump("sHeavyArmorNoJump", "Your heavy armor prevents you from jumping.");

// @f4 0x142a46fb0  shared/formulas/MenuGamesettings.cpp:599
// src: PC_PDB_2019 0x142a46fb0: sHeavyArmorSink. One definition, two functions: its dynamic initializer 0x142a46fb0 and its atexit
// destructor 0x142baf030.
SettingT<GameSettingCollection> sHeavyArmorSink("sHeavyArmorSink", "Your heavy armor is causing you to sink.");

// @f4 0x142a47010  shared/formulas/MenuGamesettings.cpp:917
// src: PC_PDB_2019 0x142a47010: sHide. One definition, two functions: its dynamic initializer 0x142a47010 and its atexit
// destructor 0x142baf070.
SettingT<GameSettingCollection> sHide("sHide", "HIDE");

// @f4 0x142a47070  shared/formulas/MenuGamesettings.cpp:104
// src: PC_PDB_2019 0x142a47070: sHigh. One definition, two functions: its dynamic initializer 0x142a47070 and its atexit
// destructor 0x142baf0b0.
SettingT<GameSettingCollection> sHigh("sHigh", "High");

// @f4 0x142a470d0  shared/formulas/MenuGamesettings.cpp:113
// src: PC_PDB_2019 0x142a470d0: sHolotape. One definition, two functions: its dynamic initializer 0x142a470d0 and its atexit
// destructor 0x142baf0f0.
SettingT<GameSettingCollection> sHolotape("sHolotape", "Holotape");

// @f4 0x142a47130  shared/formulas/MenuGamesettings.cpp:173
// src: PC_PDB_2019 0x142a47130: sIllusion. One definition, two functions: its dynamic initializer 0x142a47130 and its atexit
// destructor 0x142baf130.
SettingT<GameSettingCollection> sIllusion("sIllusion", "ILLUSION");

// @f4 0x142a47190  shared/formulas/MenuGamesettings.cpp:1074
// src: PC_PDB_2019 0x142a47190: sImmortalModeDeath. One definition, two functions: its dynamic initializer 0x142a47190 and its atexit
// destructor 0x142baf170.
SettingT<GameSettingCollection> sImmortalModeDeath("sImmortalModeDeath", "Player would have died.");

// @f4 0x142a471f0  shared/formulas/MenuGamesettings.cpp:913
// src: PC_PDB_2019 0x142a471f0: sImperial. One definition, two functions: its dynamic initializer 0x142a471f0 and its atexit
// destructor 0x142baf1b0.
SettingT<GameSettingCollection> sImperial("sImperial", "IMPERIAL");

// @f4 0x142a47250  shared/formulas/MenuGamesettings.cpp:607
// src: PC_PDB_2019 0x142a47250: sImpossibleLock. One definition, two functions: its dynamic initializer 0x142a47250 and its atexit
// destructor 0x142baf1f0.
SettingT<GameSettingCollection> sImpossibleLock("sImpossibleLock", "This lock cannot be picked. It requires a key to open.");

// @f4 0x142a472b0  shared/formulas/MenuGamesettings.cpp:927
// src: PC_PDB_2019 0x142a472b0: sImprovement. One definition, two functions: its dynamic initializer 0x142a472b0 and its atexit
// destructor 0x142baf230.
SettingT<GameSettingCollection> sImprovement("sImprovement", "Improvement");

// @f4 0x142a47310  shared/formulas/MenuGamesettings.cpp:289
// src: PC_PDB_2019 0x142a47310: sInaccessible. One definition, two functions: its dynamic initializer 0x142a47310 and its atexit
// destructor 0x142baf270.
SettingT<GameSettingCollection> sInaccessible("sInaccessible", "[INACCESSIBLE]");

// @f4 0x142a47370  shared/formulas/MenuGamesettings.cpp:967
// src: PC_PDB_2019 0x142a47370: sIngredient. One definition, two functions: its dynamic initializer 0x142a47370 and its atexit
// destructor 0x142baf2b0.
SettingT<GameSettingCollection> sIngredient("sIngredient", "Ingredient");

// @f4 0x142a473d0  shared/formulas/MenuGamesettings.cpp:746
// src: PC_PDB_2019 0x142a473d0: sIngredientFail. One definition, two functions: its dynamic initializer 0x142a473d0 and its atexit
// destructor 0x142baf2f0.
SettingT<GameSettingCollection> sIngredientFail("sIngredientFail", " Ingredient had no effect.");

// @f4 0x142a47430  shared/formulas/MenuGamesettings.cpp:165
// src: PC_PDB_2019 0x142a47430: sIngredients. One definition, two functions: its dynamic initializer 0x142a47430 and its atexit
// destructor 0x142baf330.
SettingT<GameSettingCollection> sIngredients("sIngredients", "INGREDIENTS");

// @f4 0x142a47490  shared/formulas/MenuGamesettings.cpp:976
// src: PC_PDB_2019 0x142a47490: sInsufficientGoldToTrain. One definition, two functions: its dynamic initializer 0x142a47490 and its atexit
// destructor 0x142baf370.
SettingT<GameSettingCollection> sInsufficientGoldToTrain("sInsufficientGoldToTrain", "You have insufficient gold to train.");

// @f4 0x142a474f0  shared/formulas/MenuGamesettings.cpp:763
// src: PC_PDB_2019 0x142a474f0: sInvalidPickpocket. One definition, two functions: its dynamic initializer 0x142a474f0 and its atexit
// destructor 0x142baf3b0.
SettingT<GameSettingCollection> sInvalidPickpocket("sInvalidPickpocket", "You cannot place items in a container while pickpocketing.");

// @f4 0x142a47550  shared/formulas/MenuGamesettings.cpp:332
// src: PC_PDB_2019 0x142a47550: sInventoryPlayerArmor. One definition, two functions: its dynamic initializer 0x142a47550 and its atexit
// destructor 0x142baf3f0.
SettingT<GameSettingCollection> sInventoryPlayerArmor("sInventoryPlayerArmor", "DR");

// @f4 0x142a475b0  shared/formulas/MenuGamesettings.cpp:331
// src: PC_PDB_2019 0x142a475b0: sInventoryPlayerDamage. One definition, two functions: its dynamic initializer 0x142a475b0 and its atexit
// destructor 0x142baf430.
SettingT<GameSettingCollection> sInventoryPlayerDamage("sInventoryPlayerDamage", "Damage");

// @f4 0x142a47610  shared/formulas/MenuGamesettings.cpp:333
// src: PC_PDB_2019 0x142a47610: sInventoryPlayerMoney. One definition, two functions: its dynamic initializer 0x142a47610 and its atexit
// destructor 0x142baf470.
SettingT<GameSettingCollection> sInventoryPlayerMoney("sInventoryPlayerMoney", "Caps");

// @f4 0x142a47670  shared/formulas/MenuGamesettings.cpp:334
// src: PC_PDB_2019 0x142a47670: sInventoryPlayerMoneySingularLabel. One definition, two functions: its dynamic initializer 0x142a47670 and its atexit
// destructor 0x142baf4b0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularLabel("sInventoryPlayerMoneySingularLabel", "cap");

// @f4 0x142a476d0  shared/formulas/MenuGamesettings.cpp:335
// src: PC_PDB_2019 0x142a476d0: sInventoryPlayerMoneySingularList. One definition, two functions: its dynamic initializer 0x142a476d0 and its atexit
// destructor 0x142baf4f0.
SettingT<GameSettingCollection> sInventoryPlayerMoneySingularList("sInventoryPlayerMoneySingularList", "Bottle Cap");

// @f4 0x142a47730  shared/formulas/MenuGamesettings.cpp:330
// src: PC_PDB_2019 0x142a47730: sInventoryPlayerWeight. One definition, two functions: its dynamic initializer 0x142a47730 and its atexit
// destructor 0x142baf530.
SettingT<GameSettingCollection> sInventoryPlayerWeight("sInventoryPlayerWeight", "Weight");

// @f4 0x142a47790  shared/formulas/MenuGamesettings.cpp:115
// src: PC_PDB_2019 0x142a47790: sInvestConfirm. One definition, two functions: its dynamic initializer 0x142a47790 and its atexit
// destructor 0x142baf570.
SettingT<GameSettingCollection> sInvestConfirm("sInvestConfirm", "Invest %u caps?");

// @f4 0x142a477f0  shared/formulas/MenuGamesettings.cpp:127
// src: PC_PDB_2019 0x142a477f0: sInvestedInStore. One definition, two functions: its dynamic initializer 0x142a477f0 and its atexit
// destructor 0x142baf5b0.
SettingT<GameSettingCollection> sInvestedInStore("sInvestedInStore", "You've invested in this store.");

// @f4 0x142a47850  shared/formulas/MenuGamesettings.cpp:915
// src: PC_PDB_2019 0x142a47850: sIron. One definition, two functions: its dynamic initializer 0x142a47850 and its atexit
// destructor 0x142baf5f0.
SettingT<GameSettingCollection> sIron("sIron", "IRON");

// @f4 0x142a478b0  shared/formulas/MenuGamesettings.cpp:941
// src: PC_PDB_2019 0x142a478b0: sItem. One definition, two functions: its dynamic initializer 0x142a478b0 and its atexit
// destructor 0x142baf630.
SettingT<GameSettingCollection> sItem("sItem", "Item");

// @f4 0x142a47910  shared/formulas/MenuGamesettings.cpp:360
// src: PC_PDB_2019 0x142a47910: sItemCardACC. One definition, two functions: its dynamic initializer 0x142a47910 and its atexit
// destructor 0x142baf670.
SettingT<GameSettingCollection> sItemCardACC("sItemCardACC", "acc");

// @f4 0x142a47970  shared/formulas/MenuGamesettings.cpp:359
// src: PC_PDB_2019 0x142a47970: sItemCardAMMO. One definition, two functions: its dynamic initializer 0x142a47970 and its atexit
// destructor 0x142baf6b0.
SettingT<GameSettingCollection> sItemCardAMMO("sItemCardAMMO", "ammo");

// @f4 0x142a479d0  shared/formulas/MenuGamesettings.cpp:352
// src: PC_PDB_2019 0x142a479d0: sItemCardAR. One definition, two functions: its dynamic initializer 0x142a479d0 and its atexit
// destructor 0x142baf6f0.
SettingT<GameSettingCollection> sItemCardAR("sItemCardAR", "dr");

// @f4 0x142a47a30  shared/formulas/MenuGamesettings.cpp:353
// src: PC_PDB_2019 0x142a47a30: sItemCardCND. One definition, two functions: its dynamic initializer 0x142a47a30 and its atexit
// destructor 0x142baf730.
SettingT<GameSettingCollection> sItemCardCND("sItemCardCND", "cnd");

// @f4 0x142a47a90  shared/formulas/MenuGamesettings.cpp:364
// src: PC_PDB_2019 0x142a47a90: sItemCardCarryWt. One definition, two functions: its dynamic initializer 0x142a47a90 and its atexit
// destructor 0x142baf770.
SettingT<GameSettingCollection> sItemCardCarryWt("sItemCardCarryWt", "Carry Weight");

// @f4 0x142a47af0  shared/formulas/MenuGamesettings.cpp:363
// src: PC_PDB_2019 0x142a47af0: sItemCardCharge. One definition, two functions: its dynamic initializer 0x142a47af0 and its atexit
// destructor 0x142baf7b0.
SettingT<GameSettingCollection> sItemCardCharge("sItemCardCharge", "charge");

// @f4 0x142a47b50  shared/formulas/MenuGamesettings.cpp:355
// src: PC_PDB_2019 0x142a47b50: sItemCardDMG. One definition, two functions: its dynamic initializer 0x142a47b50 and its atexit
// destructor 0x142baf7f0.
SettingT<GameSettingCollection> sItemCardDMG("sItemCardDMG", "dmg");

// @f4 0x142a47bb0  shared/formulas/MenuGamesettings.cpp:354
// src: PC_PDB_2019 0x142a47bb0: sItemCardDR. One definition, two functions: its dynamic initializer 0x142a47bb0 and its atexit
// destructor 0x142baf830.
SettingT<GameSettingCollection> sItemCardDR("sItemCardDR", "dr");

// @f4 0x142a47c10  shared/formulas/MenuGamesettings.cpp:351
// src: PC_PDB_2019 0x142a47c10: sItemCardMax. One definition, two functions: its dynamic initializer 0x142a47c10 and its atexit
// destructor 0x142baf870.
SettingT<GameSettingCollection> sItemCardMax("sItemCardMax", "Max %s");

// @f4 0x142a47c70  shared/formulas/MenuGamesettings.cpp:361
// src: PC_PDB_2019 0x142a47c70: sItemCardRNG. One definition, two functions: its dynamic initializer 0x142a47c70 and its atexit
// destructor 0x142baf8b0.
SettingT<GameSettingCollection> sItemCardRNG("sItemCardRNG", "rng");

// @f4 0x142a47cd0  shared/formulas/MenuGamesettings.cpp:362
// src: PC_PDB_2019 0x142a47cd0: sItemCardROF. One definition, two functions: its dynamic initializer 0x142a47cd0 and its atexit
// destructor 0x142baf8f0.
SettingT<GameSettingCollection> sItemCardROF("sItemCardROF", "ROF");

// @f4 0x142a47d30  shared/formulas/MenuGamesettings.cpp:356
// src: PC_PDB_2019 0x142a47d30: sItemCardStolen. One definition, two functions: its dynamic initializer 0x142a47d30 and its atexit
// destructor 0x142baf930.
SettingT<GameSettingCollection> sItemCardStolen("sItemCardStolen", "stolen");

// @f4 0x142a47d90  shared/formulas/MenuGamesettings.cpp:357
// src: PC_PDB_2019 0x142a47d90: sItemCardVAL. One definition, two functions: its dynamic initializer 0x142a47d90 and its atexit
// destructor 0x142baf970.
SettingT<GameSettingCollection> sItemCardVAL("sItemCardVAL", "val");

// @f4 0x142a47df0  shared/formulas/MenuGamesettings.cpp:358
// src: PC_PDB_2019 0x142a47df0: sItemCardWT. One definition, two functions: its dynamic initializer 0x142a47df0 and its atexit
// destructor 0x142baf9b0.
SettingT<GameSettingCollection> sItemCardWT("sItemCardWT", "wt");

// @f4 0x142a47e50  shared/formulas/MenuGamesettings.cpp:124
// src: PC_PDB_2019 0x142a47e50: sItemTooExpensive. One definition, two functions: its dynamic initializer 0x142a47e50 and its atexit
// destructor 0x142baf9f0.
SettingT<GameSettingCollection> sItemTooExpensive("sItemTooExpensive", "You don't have enough gold.");

// @f4 0x142a47eb0  shared/formulas/MenuGamesettings.cpp:123
// src: PC_PDB_2019 0x142a47eb0: sItemTooHeavy. One definition, two functions: its dynamic initializer 0x142a47eb0 and its atexit
// destructor 0x142bafa30.
SettingT<GameSettingCollection> sItemTooHeavy("sItemTooHeavy", "The item is too heavy to carry.");

// @f4 0x142a47f10  shared/formulas/MenuGamesettings.cpp:919
// src: PC_PDB_2019 0x142a47f10: sJewelry. One definition, two functions: its dynamic initializer 0x142a47f10 and its atexit
// destructor 0x142bafa70.
SettingT<GameSettingCollection> sJewelry("sJewelry", "JEWELRY");

// @f4 0x142a47f70  shared/formulas/MenuGamesettings.cpp:977
// src: PC_PDB_2019 0x142a47f70: sJourneyman. One definition, two functions: its dynamic initializer 0x142a47f70 and its atexit
// destructor 0x142bafab0.
SettingT<GameSettingCollection> sJourneyman("sJourneyman", "Journeyman");

// @f4 0x142a47fd0  shared/formulas/MenuGamesettings.cpp:983
// src: PC_PDB_2019 0x142a47fd0: sJourneymanDisplayName. One definition, two functions: its dynamic initializer 0x142a47fd0 and its atexit
// destructor 0x142bafaf0.
SettingT<GameSettingCollection> sJourneymanDisplayName("sJourneymanDisplayName", "Journeyman");

// @f4 0x142a48030  shared/formulas/MenuGamesettings.cpp:154
// src: PC_PDB_2019 0x142a48030: sJunk. One definition, two functions: its dynamic initializer 0x142a48030 and its atexit
// destructor 0x142bafb30.
SettingT<GameSettingCollection> sJunk("sJunk", "Junk");

// @f4 0x142a48090  shared/formulas/MenuGamesettings.cpp:169
// src: PC_PDB_2019 0x142a48090: sKeys. One definition, two functions: its dynamic initializer 0x142a48090 and its atexit
// destructor 0x142bafb70.
SettingT<GameSettingCollection> sKeys("sKeys", "KEYS");

// @f4 0x142a480f0  shared/formulas/MenuGamesettings.cpp:839
// src: PC_PDB_2019 0x142a480f0: sKinectAllyTooFarToTrade. One definition, two functions: its dynamic initializer 0x142a480f0 and its atexit
// destructor 0x142bafbb0.
SettingT<GameSettingCollection> sKinectAllyTooFarToTrade("sKinectAllyTooFarToTrade", "Your follower is too far to trade with.");

// @f4 0x142a48150  shared/formulas/MenuGamesettings.cpp:841
// src: PC_PDB_2019 0x142a48150: sKinectCantInit. One definition, two functions: its dynamic initializer 0x142a48150 and its atexit
// destructor 0x142bafbf0.
SettingT<GameSettingCollection> sKinectCantInit("sKinectCantInit", "The Kinect Sensor has failed to initialize. Voice commands have been disabled. Ensure that your Kinect Sensor is connected and updated.");

// @f4 0x142a481b0  shared/formulas/MenuGamesettings.cpp:840
// src: PC_PDB_2019 0x142a481b0: sKinectNotCalibrated. One definition, two functions: its dynamic initializer 0x142a481b0 and its atexit
// destructor 0x142bafc30.
SettingT<GameSettingCollection> sKinectNotCalibrated("sKinectNotCalibrated", "Your Kinect Sensor has not been calibrated. Voice commands have been disabled. Please use the Kinect Tuner to calibrate your Kinect Sensor.");

// @f4 0x142a48210  shared/formulas/MenuGamesettings.cpp:733
// src: PC_PDB_2019 0x142a48210: sKnownEffects. One definition, two functions: its dynamic initializer 0x142a48210 and its atexit
// destructor 0x142bafc70.
SettingT<GameSettingCollection> sKnownEffects("sKnownEffects", "Known Effects");

// @f4 0x142a48270  shared/formulas/MenuGamesettings.cpp:931
// src: PC_PDB_2019 0x142a48270: sLackRequiredPerkToImproveMagical. One definition, two functions: its dynamic initializer 0x142a48270 and its atexit
// destructor 0x142bafcb0.
SettingT<GameSettingCollection> sLackRequiredPerkToImproveMagical("sLackRequiredPerkToImproveMagical", "You lack the perk to improve magical items");

// @f4 0x142a482d0  shared/formulas/MenuGamesettings.cpp:930
// src: PC_PDB_2019 0x142a482d0: sLackRequiredPerksToImprove. One definition, two functions: its dynamic initializer 0x142a482d0 and its atexit
// destructor 0x142bafcf0.
SettingT<GameSettingCollection> sLackRequiredPerksToImprove("sLackRequiredPerksToImprove", "You lack the required perks to improve this item");

// @f4 0x142a48330  shared/formulas/MenuGamesettings.cpp:929
// src: PC_PDB_2019 0x142a48330: sLackRequiredSkillToImprove. One definition, two functions: its dynamic initializer 0x142a48330 and its atexit
// destructor 0x142bafd30.
SettingT<GameSettingCollection> sLackRequiredSkillToImprove("sLackRequiredSkillToImprove", "You lack the required skill to improve this item");

// @f4 0x142a48390  shared/formulas/MenuGamesettings.cpp:900
// src: PC_PDB_2019 0x142a48390: sLackRequiredToCreate. One definition, two functions: its dynamic initializer 0x142a48390 and its atexit
// destructor 0x142bafd70.
SettingT<GameSettingCollection> sLackRequiredToCreate("sLackRequiredToCreate", "You lack the required components to create this item");

// @f4 0x142a483f0  shared/formulas/MenuGamesettings.cpp:928
// src: PC_PDB_2019 0x142a483f0: sLackRequiredToImprove. One definition, two functions: its dynamic initializer 0x142a483f0 and its atexit
// destructor 0x142bafdb0.
SettingT<GameSettingCollection> sLackRequiredToImprove("sLackRequiredToImprove", "You lack the required components to improve this item");

// @f4 0x142a48450  shared/formulas/MenuGamesettings.cpp:79
// src: PC_PDB_2019 0x142a48450: sLarge. One definition, two functions: its dynamic initializer 0x142a48450 and its atexit
// destructor 0x142bafdf0.
SettingT<GameSettingCollection> sLarge("sLarge", "Large");

// @f4 0x142a484b0  shared/formulas/MenuGamesettings.cpp:949
// src: PC_PDB_2019 0x142a484b0: sLearn. One definition, two functions: its dynamic initializer 0x142a484b0 and its atexit
// destructor 0x142bafe30.
SettingT<GameSettingCollection> sLearn("sLearn", "Learn");

// @f4 0x142a48510  shared/formulas/MenuGamesettings.cpp:950
// src: PC_PDB_2019 0x142a48510: sLearningEnchantments. One definition, two functions: its dynamic initializer 0x142a48510 and its atexit
// destructor 0x142bafe70.
SettingT<GameSettingCollection> sLearningEnchantments("sLearningEnchantments", "Learning Enchantments");

// @f4 0x142a48570  shared/formulas/MenuGamesettings.cpp:911
// src: PC_PDB_2019 0x142a48570: sLeather. One definition, two functions: its dynamic initializer 0x142a48570 and its atexit
// destructor 0x142bafeb0.
SettingT<GameSettingCollection> sLeather("sLeather", "LEATHER");

// @f4 0x142a485d0  shared/formulas/MenuGamesettings.cpp:372
// src: PC_PDB_2019 0x142a485d0: sLevelAbbrev. One definition, two functions: its dynamic initializer 0x142a485d0 and its atexit
// destructor 0x142bafef0.
SettingT<GameSettingCollection> sLevelAbbrev("sLevelAbbrev", "Level");

// @f4 0x142a48630  shared/formulas/MenuGamesettings.cpp:132
// src: PC_PDB_2019 0x142a48630: sLevelProgress. One definition, two functions: its dynamic initializer 0x142a48630 and its atexit
// destructor 0x142baff30.
SettingT<GameSettingCollection> sLevelProgress("sLevelProgress", "Level Progress");

// @f4 0x142a48690  shared/formulas/MenuGamesettings.cpp:229
// src: PC_PDB_2019 0x142a48690: sLevelUpAvailable. One definition, two functions: its dynamic initializer 0x142a48690 and its atexit
// destructor 0x142baff70.
SettingT<GameSettingCollection> sLevelUpAvailable("sLevelUpAvailable", "Open the Perks menu to level up.");

// @f4 0x142a486f0  shared/formulas/MenuGamesettings.cpp:374
// src: PC_PDB_2019 0x142a486f0: sLevelUpPromptText. One definition, two functions: its dynamic initializer 0x142a486f0 and its atexit
// destructor 0x142baffb0.
SettingT<GameSettingCollection> sLevelUpPromptText("sLevelUpPromptText", "Hold [Pipboy] to open Perks menu.");

// @f4 0x142a48750  shared/formulas/MenuGamesettings.cpp:685
// src: PC_PDB_2019 0x142a48750: sLoadFromMainMenu. One definition, two functions: its dynamic initializer 0x142a48750 and its atexit
// destructor 0x142bafff0.
SettingT<GameSettingCollection> sLoadFromMainMenu("sLoadFromMainMenu", "Are you sure you want to load this game?");

// @f4 0x142a487b0  shared/formulas/MenuGamesettings.cpp:686
// src: PC_PDB_2019 0x142a487b0: sLoadWhilePlaying. One definition, two functions: its dynamic initializer 0x142a487b0 and its atexit
// destructor 0x142bb0030.
SettingT<GameSettingCollection> sLoadWhilePlaying("sLoadWhilePlaying", "Are you sure you want to load this game?  All unsaved progress will be lost.");

// @f4 0x142a48810  shared/formulas/MenuGamesettings.cpp:697
// src: PC_PDB_2019 0x142a48810: sLoading. One definition, two functions: its dynamic initializer 0x142a48810 and its atexit
// destructor 0x142bb0070.
SettingT<GameSettingCollection> sLoading("sLoading", "Loading...");

// @f4 0x142a48870  shared/formulas/MenuGamesettings.cpp:789
// src: PC_PDB_2019 0x142a48870: sLoadingArea. One definition, two functions: its dynamic initializer 0x142a48870 and its atexit
// destructor 0x142bb00b0.
SettingT<GameSettingCollection> sLoadingArea("sLoadingArea", "Loading area...");

// @f4 0x142a488d0  shared/formulas/MenuGamesettings.cpp:709
// src: PC_PDB_2019 0x142a488d0: sLoadingContentMessage. One definition, two functions: its dynamic initializer 0x142a488d0 and its atexit
// destructor 0x142bb00f0.
SettingT<GameSettingCollection> sLoadingContentMessage("sLoadingContentMessage", "Loading extra content. Please wait.");

// @f4 0x142a48930  shared/formulas/MenuGamesettings.cpp:612
// src: PC_PDB_2019 0x142a48930: sLockBroken. One definition, two functions: its dynamic initializer 0x142a48930 and its atexit
// destructor 0x142bb0130.
SettingT<GameSettingCollection> sLockBroken("sLockBroken", "The lock has been broken.");

// @f4 0x142a48990  shared/formulas/MenuGamesettings.cpp:613
// src: PC_PDB_2019 0x142a48990: sLocked. One definition, two functions: its dynamic initializer 0x142a48990 and its atexit
// destructor 0x142bb0170.
SettingT<GameSettingCollection> sLocked("sLocked", "Locked");

// @f4 0x142a489f0  shared/formulas/MenuGamesettings.cpp:608
// src: PC_PDB_2019 0x142a489f0: sLockpickInsufficientPerks. One definition, two functions: its dynamic initializer 0x142a489f0 and its atexit
// destructor 0x142bb01b0.
SettingT<GameSettingCollection> sLockpickInsufficientPerks("sLockpickInsufficientPerks", "You lack the required perk to pick this lock.");

// @f4 0x142a48a50  shared/formulas/MenuGamesettings.cpp:835
// src: PC_PDB_2019 0x142a48a50: sLockpickingCaught. One definition, two functions: its dynamic initializer 0x142a48a50 and its atexit
// destructor 0x142bb01f0.
SettingT<GameSettingCollection> sLockpickingCaught("sLockpickingCaught", "You've been caught lockpicking. The owner is now hostile.");

// @f4 0x142a48ab0  shared/formulas/MenuGamesettings.cpp:602
// src: PC_PDB_2019 0x142a48ab0: sLostController. One definition, two functions: its dynamic initializer 0x142a48ab0 and its atexit
// destructor 0x142bb0230.
SettingT<GameSettingCollection> sLostController("sLostController", "The controller has been disconnected. Click OK to use the Keyboard/Mouse, or reconnect the controller and press the A Button.");

// @f4 0x142a48b10  shared/formulas/MenuGamesettings.cpp:103
// src: PC_PDB_2019 0x142a48b10: sLow. One definition, two functions: its dynamic initializer 0x142a48b10 and its atexit
// destructor 0x142bb0270.
SettingT<GameSettingCollection> sLow("sLow", "Low");

// @f4 0x142a48b70  shared/formulas/MenuGamesettings.cpp:817
// src: PC_PDB_2019 0x142a48b70: sMagicEffectNotApplied. One definition, two functions: its dynamic initializer 0x142a48b70 and its atexit
// destructor 0x142bb02b0.
SettingT<GameSettingCollection> sMagicEffectNotApplied("sMagicEffectNotApplied", "%s is immune to %s.");

// @f4 0x142a48bd0  shared/formulas/MenuGamesettings.cpp:816
// src: PC_PDB_2019 0x142a48bd0: sMagicEffectResisted. One definition, two functions: its dynamic initializer 0x142a48bd0 and its atexit
// destructor 0x142bb02f0.
SettingT<GameSettingCollection> sMagicEffectResisted("sMagicEffectResisted", "%s is too powerful for %s.");

// @f4 0x142a48c30  shared/formulas/MenuGamesettings.cpp:822
// src: PC_PDB_2019 0x142a48c30: sMagicEnhanceWeaponNoWeapon. One definition, two functions: its dynamic initializer 0x142a48c30 and its atexit
// destructor 0x142bb0330.
SettingT<GameSettingCollection> sMagicEnhanceWeaponNoWeapon("sMagicEnhanceWeaponNoWeapon", "You must have a weapon drawn.");

// @f4 0x142a48c90  shared/formulas/MenuGamesettings.cpp:823
// src: PC_PDB_2019 0x142a48c90: sMagicEnhanceWeaponWeaponEnchanted. One definition, two functions: its dynamic initializer 0x142a48c90 and its atexit
// destructor 0x142bb0370.
SettingT<GameSettingCollection> sMagicEnhanceWeaponWeaponEnchanted("sMagicEnhanceWeaponWeaponEnchanted", "Your current weapon is already enchanted.");

// @f4 0x142a48cf0  shared/formulas/MenuGamesettings.cpp:737
// src: PC_PDB_2019 0x142a48cf0: sMagnitudeIsLevelText. One definition, two functions: its dynamic initializer 0x142a48cf0 and its atexit
// destructor 0x142bb03b0.
SettingT<GameSettingCollection> sMagnitudeIsLevelText("sMagnitudeIsLevelText", "Target Level");

// @f4 0x142a48d50  shared/formulas/MenuGamesettings.cpp:735
// src: PC_PDB_2019 0x142a48d50: sMagnitudeText. One definition, two functions: its dynamic initializer 0x142a48d50 and its atexit
// destructor 0x142bb03f0.
SettingT<GameSettingCollection> sMagnitudeText("sMagnitudeText", "Magnitude");

// @f4 0x142a48db0  shared/formulas/MenuGamesettings.cpp:378
// src: PC_PDB_2019 0x142a48db0: sMapMarkerAdded. One definition, two functions: its dynamic initializer 0x142a48db0 and its atexit
// destructor 0x142bb0430.
SettingT<GameSettingCollection> sMapMarkerAdded("sMapMarkerAdded", "Map marker added.");

// @f4 0x142a48e10  shared/formulas/MenuGamesettings.cpp:979
// src: PC_PDB_2019 0x142a48e10: sMaster. One definition, two functions: its dynamic initializer 0x142a48e10 and its atexit
// destructor 0x142bb0470.
SettingT<GameSettingCollection> sMaster("sMaster", "Master");

// @f4 0x142a48e70  shared/formulas/MenuGamesettings.cpp:985
// src: PC_PDB_2019 0x142a48e70: sMasterDisplayName. One definition, two functions: its dynamic initializer 0x142a48e70 and its atexit
// destructor 0x142bb04b0.
SettingT<GameSettingCollection> sMasterDisplayName("sMasterDisplayName", "Master");

// @f4 0x142a48ed0  shared/formulas/MenuGamesettings.cpp:78
// src: PC_PDB_2019 0x142a48ed0: sMedium. One definition, two functions: its dynamic initializer 0x142a48ed0 and its atexit
// destructor 0x142bb04f0.
SettingT<GameSettingCollection> sMedium("sMedium", "Medium");

// @f4 0x142a48f30  shared/formulas/MenuGamesettings.cpp:671
// src: PC_PDB_2019 0x142a48f30: sMenuDispalyDayAbbreviation. One definition, two functions: its dynamic initializer 0x142a48f30 and its atexit
// destructor 0x142bb0530.
SettingT<GameSettingCollection> sMenuDispalyDayAbbreviation("sMenuDispalyDayAbbreviation", "d");

// @f4 0x142a48f90  shared/formulas/MenuGamesettings.cpp:674
// src: PC_PDB_2019 0x142a48f90: sMenuDispalyDays. One definition, two functions: its dynamic initializer 0x142a48f90 and its atexit
// destructor 0x142bb0570.
SettingT<GameSettingCollection> sMenuDispalyDays("sMenuDispalyDays", " days");

// @f4 0x142a48ff0  shared/formulas/MenuGamesettings.cpp:672
// src: PC_PDB_2019 0x142a48ff0: sMenuDispalyHourAbbreviation. One definition, two functions: its dynamic initializer 0x142a48ff0 and its atexit
// destructor 0x142bb05b0.
SettingT<GameSettingCollection> sMenuDispalyHourAbbreviation("sMenuDispalyHourAbbreviation", "h");

// @f4 0x142a49050  shared/formulas/MenuGamesettings.cpp:675
// src: PC_PDB_2019 0x142a49050: sMenuDispalyHours. One definition, two functions: its dynamic initializer 0x142a49050 and its atexit
// destructor 0x142bb05f0.
SettingT<GameSettingCollection> sMenuDispalyHours("sMenuDispalyHours", " hours");

// @f4 0x142a490b0  shared/formulas/MenuGamesettings.cpp:673
// src: PC_PDB_2019 0x142a490b0: sMenuDispalyMinuteAbbreviation. One definition, two functions: its dynamic initializer 0x142a490b0 and its atexit
// destructor 0x142bb0630.
SettingT<GameSettingCollection> sMenuDispalyMinuteAbbreviation("sMenuDispalyMinuteAbbreviation", "m");

// @f4 0x142a49110  shared/formulas/MenuGamesettings.cpp:676
// src: PC_PDB_2019 0x142a49110: sMenuDispalyMinutes. One definition, two functions: its dynamic initializer 0x142a49110 and its atexit
// destructor 0x142bb0670.
SettingT<GameSettingCollection> sMenuDispalyMinutes("sMenuDispalyMinutes", " minutes");

// @f4 0x142a49170  shared/formulas/MenuGamesettings.cpp:667
// src: PC_PDB_2019 0x142a49170: sMenuDisplayAutosaveName. One definition, two functions: its dynamic initializer 0x142a49170 and its atexit
// destructor 0x142bb06b0.
SettingT<GameSettingCollection> sMenuDisplayAutosaveName("sMenuDisplayAutosaveName", "Autosave");

// @f4 0x142a491d0  shared/formulas/MenuGamesettings.cpp:670
// src: PC_PDB_2019 0x142a491d0: sMenuDisplayDayString. One definition, two functions: its dynamic initializer 0x142a491d0 and its atexit
// destructor 0x142bb06f0.
SettingT<GameSettingCollection> sMenuDisplayDayString("sMenuDisplayDayString", "Day");

// @f4 0x142a49230  shared/formulas/MenuGamesettings.cpp:665
// src: PC_PDB_2019 0x142a49230: sMenuDisplayExitsaveName. One definition, two functions: its dynamic initializer 0x142a49230 and its atexit
// destructor 0x142bb0730.
SettingT<GameSettingCollection> sMenuDisplayExitsaveName("sMenuDisplayExitsaveName", "Exitsave");

// @f4 0x142a49290  shared/formulas/MenuGamesettings.cpp:668
// src: PC_PDB_2019 0x142a49290: sMenuDisplayLevelString. One definition, two functions: its dynamic initializer 0x142a49290 and its atexit
// destructor 0x142bb0770.
SettingT<GameSettingCollection> sMenuDisplayLevelString("sMenuDisplayLevelString", "Level");

// @f4 0x142a492f0  shared/formulas/MenuGamesettings.cpp:664
// src: PC_PDB_2019 0x142a492f0: sMenuDisplayNewSave. One definition, two functions: its dynamic initializer 0x142a492f0 and its atexit
// destructor 0x142bb07b0.
SettingT<GameSettingCollection> sMenuDisplayNewSave("sMenuDisplayNewSave", "New Save");

// @f4 0x142a49350  shared/formulas/MenuGamesettings.cpp:663
// src: PC_PDB_2019 0x142a49350: sMenuDisplayNoSaves. One definition, two functions: its dynamic initializer 0x142a49350 and its atexit
// destructor 0x142bb07f0.
SettingT<GameSettingCollection> sMenuDisplayNoSaves("sMenuDisplayNoSaves", "No saved games.");

// @f4 0x142a493b0  shared/formulas/MenuGamesettings.cpp:662
// src: PC_PDB_2019 0x142a493b0: sMenuDisplayPlayTime. One definition, two functions: its dynamic initializer 0x142a493b0 and its atexit
// destructor 0x142bb0830.
SettingT<GameSettingCollection> sMenuDisplayPlayTime("sMenuDisplayPlayTime", "Play Time");

// @f4 0x142a49410  shared/formulas/MenuGamesettings.cpp:666
// src: PC_PDB_2019 0x142a49410: sMenuDisplayQuicksaveName. One definition, two functions: its dynamic initializer 0x142a49410 and its atexit
// destructor 0x142bb0870.
SettingT<GameSettingCollection> sMenuDisplayQuicksaveName("sMenuDisplayQuicksaveName", "Quicksave");

// @f4 0x142a49470  shared/formulas/MenuGamesettings.cpp:661
// src: PC_PDB_2019 0x142a49470: sMenuDisplaySave. One definition, two functions: its dynamic initializer 0x142a49470 and its atexit
// destructor 0x142bb08b0.
SettingT<GameSettingCollection> sMenuDisplaySave("sMenuDisplaySave", "Save");

// @f4 0x142a494d0  shared/formulas/MenuGamesettings.cpp:660
// src: PC_PDB_2019 0x142a494d0: sMenuDisplayShortXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a494d0 and its atexit
// destructor 0x142bb08f0.
SettingT<GameSettingCollection> sMenuDisplayShortXBoxSaveMessage("sMenuDisplayShortXBoxSaveMessage", "Saving...");

// @f4 0x142a49530  shared/formulas/MenuGamesettings.cpp:669
// src: PC_PDB_2019 0x142a49530: sMenuDisplayUnknownLocationString. One definition, two functions: its dynamic initializer 0x142a49530 and its atexit
// destructor 0x142bb0930.
SettingT<GameSettingCollection> sMenuDisplayUnknownLocationString("sMenuDisplayUnknownLocationString", "Unknown Location");

// @f4 0x142a49590  shared/formulas/MenuGamesettings.cpp:659
// src: PC_PDB_2019 0x142a49590: sMenuDisplayXBoxSaveMessage. One definition, two functions: its dynamic initializer 0x142a49590 and its atexit
// destructor 0x142bb0970.
SettingT<GameSettingCollection> sMenuDisplayXBoxSaveMessage("sMenuDisplayXBoxSaveMessage", "Saving content. Please don't turn off your console.");

// @f4 0x142a495f0  shared/formulas/MenuGamesettings.cpp:167
// src: PC_PDB_2019 0x142a495f0: sMisc. One definition, two functions: its dynamic initializer 0x142a495f0 and its atexit
// destructor 0x142bb09b0.
SettingT<GameSettingCollection> sMisc("sMisc", "MISC");

// @f4 0x142a49650  shared/formulas/MenuGamesettings.cpp:745
// src: PC_PDB_2019 0x142a49650: sMiscConstantEffect. One definition, two functions: its dynamic initializer 0x142a49650 and its atexit
// destructor 0x142bb09f0.
SettingT<GameSettingCollection> sMiscConstantEffect("sMiscConstantEffect", "Constant Effect");

// @f4 0x142a496b0  shared/formulas/MenuGamesettings.cpp:808
// src: PC_PDB_2019 0x142a496b0: sMiscPlayerDeadLoadOption. One definition, two functions: its dynamic initializer 0x142a496b0 and its atexit
// destructor 0x142bb0a30.
SettingT<GameSettingCollection> sMiscPlayerDeadLoadOption("sMiscPlayerDeadLoadOption", "Reload");

// @f4 0x142a49710  shared/formulas/MenuGamesettings.cpp:809
// src: PC_PDB_2019 0x142a49710: sMiscPlayerDeadMenuOption. One definition, two functions: its dynamic initializer 0x142a49710 and its atexit
// destructor 0x142bb0a70.
SettingT<GameSettingCollection> sMiscPlayerDeadMenuOption("sMiscPlayerDeadMenuOption", "Main Menu");

// @f4 0x142a49770  shared/formulas/MenuGamesettings.cpp:807
// src: PC_PDB_2019 0x142a49770: sMiscPlayerDeadMessage. One definition, two functions: its dynamic initializer 0x142a49770 and its atexit
// destructor 0x142bb0ab0.
SettingT<GameSettingCollection> sMiscPlayerDeadMessage("sMiscPlayerDeadMessage", "Reloading the most recent save game");

// @f4 0x142a497d0  shared/formulas/MenuGamesettings.cpp:97
// src: PC_PDB_2019 0x142a497d0: sMiscQuestDescription. One definition, two functions: its dynamic initializer 0x142a497d0 and its atexit
// destructor 0x142bb0af0.
SettingT<GameSettingCollection> sMiscQuestDescription("sMiscQuestDescription", "Miscellaneous quests!");

// @f4 0x142a49830  shared/formulas/MenuGamesettings.cpp:96
// src: PC_PDB_2019 0x142a49830: sMiscQuestName. One definition, two functions: its dynamic initializer 0x142a49830 and its atexit
// destructor 0x142bb0b30.
SettingT<GameSettingCollection> sMiscQuestName("sMiscQuestName", "Miscellaneous");

// @f4 0x142a49890  shared/formulas/MenuGamesettings.cpp:744
// src: PC_PDB_2019 0x142a49890: sMiscUnknownEffect. One definition, two functions: its dynamic initializer 0x142a49890 and its atexit
// destructor 0x142bb0b70.
SettingT<GameSettingCollection> sMiscUnknownEffect("sMiscUnknownEffect", "(Unknown Effect)");

// @f4 0x142a498f0  shared/formulas/MenuGamesettings.cpp:101
// src: PC_PDB_2019 0x142a498f0: sMissingImage. One definition, two functions: its dynamic initializer 0x142a498f0 and its atexit
// destructor 0x142bb0bb0.
SettingT<GameSettingCollection> sMissingImage("sMissingImage", "Data\\Textures\\Interface\\Shared\\missing_image.dds");

// @f4 0x142a49950  shared/formulas/MenuGamesettings.cpp:100
// src: PC_PDB_2019 0x142a49950: sMissingName. One definition, two functions: its dynamic initializer 0x142a49950 and its atexit
// destructor 0x142bb0bf0.
SettingT<GameSettingCollection> sMissingName("sMissingName", "[Missing Name]");

// @f4 0x142a499b0  shared/formulas/MenuGamesettings.cpp:1122
// src: PC_PDB_2019 0x142a499b0: sModMenuCannotBuild. One definition, two functions: its dynamic initializer 0x142a499b0 and its atexit
// destructor 0x142bb0c30.
SettingT<GameSettingCollection> sModMenuCannotBuild("sModMenuCannotBuild", "Requirements not met.");

// @f4 0x142a49a10  shared/formulas/MenuGamesettings.cpp:1115
// src: PC_PDB_2019 0x142a49a10: sModMenuCannotDetach. One definition, two functions: its dynamic initializer 0x142a49a10 and its atexit
// destructor 0x142bb0c70.
SettingT<GameSettingCollection> sModMenuCannotDetach("sModMenuCannotDetach", "Mod cannot be detached.");

// @f4 0x142a49a70  shared/formulas/MenuGamesettings.cpp:1117
// src: PC_PDB_2019 0x142a49a70: sModMenuNoArmorToMod. One definition, two functions: its dynamic initializer 0x142a49a70 and its atexit
// destructor 0x142bb0cb0.
SettingT<GameSettingCollection> sModMenuNoArmorToMod("sModMenuNoArmorToMod", "You have no armor to modify.");

// @f4 0x142a49ad0  shared/formulas/MenuGamesettings.cpp:1119
// src: PC_PDB_2019 0x142a49ad0: sModMenuNoPowerArmorToMod. One definition, two functions: its dynamic initializer 0x142a49ad0 and its atexit
// destructor 0x142bb0cf0.
SettingT<GameSettingCollection> sModMenuNoPowerArmorToMod("sModMenuNoPowerArmorToMod", "No pieces equipped on Power Armor to modify.");

// @f4 0x142a49b30  shared/formulas/MenuGamesettings.cpp:1118
// src: PC_PDB_2019 0x142a49b30: sModMenuNoWeaponsToMod. One definition, two functions: its dynamic initializer 0x142a49b30 and its atexit
// destructor 0x142bb0d30.
SettingT<GameSettingCollection> sModMenuNoWeaponsToMod("sModMenuNoWeaponsToMod", "You have no weapons to modify.");

// @f4 0x142a49b90  shared/formulas/MenuGamesettings.cpp:1116
// src: PC_PDB_2019 0x142a49b90: sModMenuNone. One definition, two functions: its dynamic initializer 0x142a49b90 and its atexit
// destructor 0x142bb0d70.
SettingT<GameSettingCollection> sModMenuNone("sModMenuNone", "None");

// @f4 0x142a49bf0  shared/formulas/MenuGamesettings.cpp:531
// src: PC_PDB_2019 0x142a49bf0: sModdedString. One definition, two functions: its dynamic initializer 0x142a49bf0 and its atexit
// destructor 0x142bb0db0.
SettingT<GameSettingCollection> sModdedString("sModdedString", "Modded");

// @f4 0x142a49c50  shared/formulas/MenuGamesettings.cpp:889
// src: PC_PDB_2019 0x142a49c50: sMustBuildBaseBot. One definition, two functions: its dynamic initializer 0x142a49c50 and its atexit
// destructor 0x142bb0df0.
SettingT<GameSettingCollection> sMustBuildBaseBot("sMustBuildBaseBot", "You must build the base bot first");

// @f4 0x142a49cb0  shared/formulas/MenuGamesettings.cpp:145
// src: PC_PDB_2019 0x142a49cb0: sName. One definition, two functions: its dynamic initializer 0x142a49cb0 and its atexit
// destructor 0x142bb0e30.
SettingT<GameSettingCollection> sName("sName", "Name");

// @f4 0x142a49d10  shared/formulas/MenuGamesettings.cpp:71
// src: PC_PDB_2019 0x142a49d10: sNext. One definition, two functions: its dynamic initializer 0x142a49d10 and its atexit
// destructor 0x142bb0e70.
SettingT<GameSettingCollection> sNext("sNext", "Next");

// @f4 0x142a49d70  shared/formulas/MenuGamesettings.cpp:370
// src: PC_PDB_2019 0x142a49d70: sNextRankAvailableText. One definition, two functions: its dynamic initializer 0x142a49d70 and its atexit
// destructor 0x142bb0eb0.
SettingT<GameSettingCollection> sNextRankAvailableText("sNextRankAvailableText", "NEXT RANK AVAILABLE!");

// @f4 0x142bb10b0
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");

// @f4 0x142bb10f0
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");

// @f4 0x142bb1130
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");

// @f4 0x142bb1170
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");

// @f4 0x142bb11b0
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");

// @f4 0x142bb11f0
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");

// @f4 0x142bb1230
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");

// @f4 0x142bb1270
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");

// @f4 0x142bb12b0
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");

// @f4 0x142bb12f0
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");

// @f4 0x142bb1330
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");

// @f4 0x142bb1370
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");

// @f4 0x142bb13b0
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");

// @f4 0x142bb13f0
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");

// @f4 0x142bb1430
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");

// @f4 0x142bb1470
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");

// @f4 0x142bb14b0
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");

// @f4 0x142bb14f0
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");

// @f4 0x142bb1530
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");

// @f4 0x142bb1570
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");

// @f4 0x142bb15b0
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");

// @f4 0x142bb15f0
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");

// @f4 0x142bb1630
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");

// @f4 0x142bb1670
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");

// @f4 0x142bb16b0
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");

// @f4 0x142bb16f0
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");

// @f4 0x142bb1730
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");

// @f4 0x142bb1770
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");

// @f4 0x142bb17b0
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");

// @f4 0x142bb17f0
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");

// @f4 0x142bb1830
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");

// @f4 0x142bb1870
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");

// @f4 0x142bb18b0
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");

// @f4 0x142bb18f0
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");

// @f4 0x142bb1930
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");

// @f4 0x142bb1970
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");

// @f4 0x142bb19b0
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");

// @f4 0x142bb19f0
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");

// @f4 0x142bb1a30
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");

// @f4 0x142bb1a70
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");

// @f4 0x142bb1ab0
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");

// @f4 0x142bb1af0
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");

// @f4 0x142bb1b30
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");

// @f4 0x142bb1b70
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");

// @f4 0x142bb1bb0
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");

// @f4 0x142bb1bf0
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");

// @f4 0x142bb1c30
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");

// @f4 0x142bb1c70
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");

// @f4 0x142bb1cb0
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");

// @f4 0x142bb1cf0
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");

// @f4 0x142bb1d30
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");

// @f4 0x142bb1d70
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");

// @f4 0x142bb1db0
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");

// @f4 0x142bb1df0
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");

// @f4 0x142bb1e30
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");

// @f4 0x142bb1e70
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");

// @f4 0x142bb1eb0
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");

// @f4 0x142bb1ef0
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");

// @f4 0x142bb1f30
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");

// @f4 0x142bb1f70
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");

// @f4 0x142bb1fb0
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");

// @f4 0x142bb1ff0
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");

// @f4 0x142bb2030
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");

// @f4 0x142bb2070
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");

// @f4 0x142bb20b0
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");

// @f4 0x142bb20f0
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");

// @f4 0x142bb2130
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");

// @f4 0x142bb2170
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");

// @f4 0x142bb21b0
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");

// @f4 0x142bb21f0
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");

// @f4 0x142bb2230
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");

// @f4 0x142bb2270
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");

// @f4 0x142bb22b0
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");

// @f4 0x142bb22f0
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");

// @f4 0x142bb2330
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");

// @f4 0x142bb2370
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");

// @f4 0x142bb23b0
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");

// @f4 0x142bb23f0
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");

// @f4 0x142bb2430
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");

// @f4 0x142bb2470
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");

// @f4 0x142bb24b0
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");

// @f4 0x142bb24f0
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");

// @f4 0x142bb2530
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");

// @f4 0x142bb2570
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");

// @f4 0x142bb25b0
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");

// @f4 0x142bb25f0
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");

// @f4 0x142bb2630
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");

// @f4 0x142bb2670
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");

// @f4 0x142bb26b0
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");

// @f4 0x142bb26f0
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");

// @f4 0x142bb2730
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");

// @f4 0x142bb2770
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");

// @f4 0x142bb27b0
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");

// @f4 0x142bb27f0
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");

// @f4 0x142bb2830
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");

// @f4 0x142bb2870
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");

// @f4 0x142bb28b0
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");

// @f4 0x142bb28f0
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");

// @f4 0x142bb2930
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");

// @f4 0x142bb2970
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");

// @f4 0x142bb29b0
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");

// @f4 0x142bb29f0
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");

// @f4 0x142bb2a30
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");

// @f4 0x142bb2a70
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");

// @f4 0x142bb2ab0
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");

// @f4 0x142bb2af0
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");

// @f4 0x142bb2b30
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");

// @f4 0x142bb2b70
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");

// @f4 0x142bb2bb0
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");

// @f4 0x142bb2bf0
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");

// @f4 0x142bb2c30
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");

// @f4 0x142bb2c70
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");

// @f4 0x142bb2cb0
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");

// @f4 0x142bb2cf0
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");

// @f4 0x142bb2d30
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");

// @f4 0x142bb2d70
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");

// @f4 0x142bb2db0
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");

// @f4 0x142bb2df0
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");

// @f4 0x142bb2e30
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");

// @f4 0x142bb2e70
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");

// @f4 0x142bb2eb0
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");

// @f4 0x142bb2ef0
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");

// @f4 0x142bb2f30
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");

// @f4 0x142bb2f70
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");

// @f4 0x142bb2fb0
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");

// @f4 0x142bb2ff0
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");

// @f4 0x142bb3030
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");

// @f4 0x142bb3070
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");

// @f4 0x142bb30b0
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");

// @f4 0x142bb30f0
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");

// @f4 0x142bb3130
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");

// @f4 0x142bb3170
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");

// @f4 0x142bb31b0
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");

// @f4 0x142bb31f0
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");

// @f4 0x142bb3230
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");

// @f4 0x142bb3270
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");

// @f4 0x142bb32b0
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");

// @f4 0x142bb32f0
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");

// @f4 0x142bb3330
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");

// @f4 0x142bb3370
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");

// @f4 0x142bb33b0
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");

// @f4 0x142bb33f0
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");

// @f4 0x142bb3430
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");

// @f4 0x142bb3470
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");

// @f4 0x142bb34b0
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");

// @f4 0x142bb34f0
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");

// @f4 0x142bb3530
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");

// @f4 0x142bb3570
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");

// @f4 0x142bb35b0
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");

// @f4 0x142bb35f0
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");

// @f4 0x142bb3630
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");

// @f4 0x142bb3670
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");

// @f4 0x142bb36b0
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");

// @f4 0x142bb36f0
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");

// @f4 0x142bb3730
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");

// @f4 0x142bb3770
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");

// @f4 0x142bb37b0
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");

// @f4 0x142bb37f0
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");

// @f4 0x142bb3830
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");

// @f4 0x142bb3870
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");

// @f4 0x142bb38b0
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");

// @f4 0x142bb38f0
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");

// @f4 0x142bb3930
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");

// @f4 0x142bb3970
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");

// @f4 0x142bb39b0
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");

// @f4 0x142bb39f0
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");

// @f4 0x142bb3a30
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");

// @f4 0x142bb3a70
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");

// @f4 0x142bb3ab0
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");

// @f4 0x142bb3af0
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");

// @f4 0x142bb3b30
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");

// @f4 0x142bb3b70
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");

// @f4 0x142bb3bb0
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");

// @f4 0x142bb3bf0
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");

// @f4 0x142bb3c30
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");

// @f4 0x142bb3c70
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");

// @f4 0x142bb3cb0
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");

// @f4 0x142bb3cf0
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");

// @f4 0x142bb3d30
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");

// @f4 0x142bb3d70
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");

// @f4 0x142bb3db0
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");

// @f4 0x142bb3df0
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");

// @f4 0x142bb3e30
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");

// @f4 0x142bb3e70
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");

// @f4 0x142bb3eb0
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");

// @f4 0x142bb3ef0
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");

// @f4 0x142bb3f30
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");

// @f4 0x142bb3f70
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");

// @f4 0x142bb3fb0
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");

// @f4 0x142bb3ff0
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");

// @f4 0x142bb4030
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");

// @f4 0x142bb4070
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");

// @f4 0x142bb40b0
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");

// @f4 0x142bb40f0
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");

// @f4 0x142bb4130
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");

// @f4 0x142bb4170
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");

// @f4 0x142bb41b0
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");

// @f4 0x142bb41f0
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");

// @f4 0x142bb4230
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");

// @f4 0x142bb4270
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");

// @f4 0x142bb42b0
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");

// @f4 0x142bb42f0
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");

// @f4 0x142bb4330
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");

// @f4 0x142bb4370
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");

// @f4 0x142bb43b0
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");

// @f4 0x142bb43f0
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");

// @f4 0x142bb4430
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");

// @f4 0x142bb4470
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");

// @f4 0x142bb44b0
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");

// @f4 0x142bb44f0
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");

// @f4 0x142bb4530
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");

// @f4 0x142bb4570
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");

// @f4 0x142bb45b0
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");

// @f4 0x142bb45f0
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");

// @f4 0x142bb4630
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");

// @f4 0x142bb4670
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");

// @f4 0x142bb46b0
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");

// @f4 0x142bb46f0
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");

// @f4 0x142bb4730
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");

// @f4 0x142bb4770
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");

// @f4 0x142bb47b0
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");

// @f4 0x142bb47f0
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");

// @f4 0x142bb4830
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");

// @f4 0x142bb4870
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");

// @f4 0x142bb48b0
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");

// @f4 0x142bb48f0
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");

// @f4 0x142bb4930
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");

// @f4 0x142bb4970
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");

// @f4 0x142bb49b0
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");

// @f4 0x142bb49f0
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");

// @f4 0x142bb4a30
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");

// @f4 0x142bb4a70
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");

// @f4 0x142bb4ab0
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");

// @f4 0x142bb4af0
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");

// @f4 0x142bb4b30
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");

// @f4 0x142bb4b70
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");

// @f4 0x142bb4bb0
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");

// @f4 0x142bb4bf0
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");

// @f4 0x142bb4c30
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");

// @f4 0x142bb4c70
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");

// @f4 0x142bb4cb0
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");

// @f4 0x142bb4cf0
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");

// @f4 0x142bb4d30
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");

// @f4 0x142bb4d70
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");

// @f4 0x142bb4db0
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");

// @f4 0x142bb4df0
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");

// @f4 0x142bb4e30
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");

// @f4 0x142bb4e70
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");

// @f4 0x142bb4eb0
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");

// @f4 0x142bb4ef0
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");

// @f4 0x142bb4f30
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");

// @f4 0x142bb4f70
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");

// @f4 0x142bb4fb0
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");

// @f4 0x142bb4ff0
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");

// @f4 0x142bb5030
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");

// @f4 0x142bb5070
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");

// @f4 0x142bb50b0
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");

// @f4 0x142bb50f0
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");

// @f4 0x142bb5130
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");

// @f4 0x142bb5170
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");

// @f4 0x142bb51b0
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");

// @f4 0x142bb51f0
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");

// @f4 0x142bb5230
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");

// @f4 0x142bb5270
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");

// @f4 0x142bb52b0
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");

// @f4 0x142bb52f0
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");

// @f4 0x142bb5330
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");

// @f4 0x142bb5370
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");

// @f4 0x142bb53b0
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");

// @f4 0x142bb53f0
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");

// @f4 0x142bb5430
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");

// @f4 0x142bb5470
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");

// @f4 0x142bb54b0
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");

// @f4 0x142bb54f0
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");

// @f4 0x142bb5530
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");

// @f4 0x142bb5570
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");

// @f4 0x142bb55b0
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");

// @f4 0x142bb55f0
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");

// @f4 0x142bb5630
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");

// @f4 0x142bb5670
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");

// @f4 0x142bb56b0
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");

// @f4 0x142bb56f0
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");

// @f4 0x142bb5730
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");

// @f4 0x142bb5770
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");

// @f4 0x142bb57b0
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");

// @f4 0x142bb57f0
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");

// @f4 0x142bb5830
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");

// @f4 0x142bb5870
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");

// @f4 0x142bb58b0
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");

// @f4 0x142bb58f0
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");

// @f4 0x142bb5930
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");

// @f4 0x142bb5970
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");

// @f4 0x142bb59b0
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");

// @f4 0x142bb59f0
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");

// @f4 0x142bb5a30
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");

// @f4 0x142bb5a70
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");

// @f4 0x142bb5ab0
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");

// @f4 0x142bb5af0
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");

// @f4 0x142bb5b30
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");

// @f4 0x142bb5b70
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");

// @f4 0x142bb5bb0
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");

// @f4 0x142bb5bf0
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");

// @f4 0x142bb5c30
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");

// @f4 0x142bb5c70
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");

// @f4 0x142bb5cb0
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");

// @f4 0x142bb5cf0
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");

// @f4 0x142bb5d30
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");

// @f4 0x142bb5d70
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");

// @f4 0x142bb5db0
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");

// @f4 0x142bb5df0
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");

// @f4 0x142bb5e30
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");

// @f4 0x142bb5e70
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");

// @f4 0x142bb5eb0
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");

// @f4 0x142bb5ef0
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");

// @f4 0x142bb5f30
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");

// @f4 0x142bb5f70
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");

// @f4 0x142bb5fb0
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");

// @f4 0x142bb5ff0
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");

// @f4 0x142bb6030
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");

// @f4 0x142bb6070
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");

// @f4 0x142bb60b0
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");

// @f4 0x142bb60f0
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);

// @f4 0x142bb6130
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);
