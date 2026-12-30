// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142a49dd0  shared/formulas/MenuGamesettings.cpp:68
// src: PC_PDB_2019 0x142a49dd0: sNo. One definition, two functions: its dynamic initializer 0x142a49dd0 and its atexit
// destructor 0x142bb0ef0.
SettingT<GameSettingCollection> sNo("sNo", "No");

// @f4 0x142a49e30  shared/formulas/MenuGamesettings.cpp:111
// src: PC_PDB_2019 0x142a49e30: sNoAmmo. One definition, two functions: its dynamic initializer 0x142a49e30 and its atexit
// destructor 0x142bb0f30.
SettingT<GameSettingCollection> sNoAmmo("sNoAmmo", "Missing required ammo.");

// @f4 0x142a49e90  shared/formulas/MenuGamesettings.cpp:759
// src: PC_PDB_2019 0x142a49e90: sNoChildUse. One definition, two functions: its dynamic initializer 0x142a49e90 and its atexit
// destructor 0x142bb0f70.
SettingT<GameSettingCollection> sNoChildUse("sNoChildUse", "Children cannot use that.");

// @f4 0x142a49ef0  shared/formulas/MenuGamesettings.cpp:767
// src: PC_PDB_2019 0x142a49ef0: sNoEatItem. One definition, two functions: its dynamic initializer 0x142a49ef0 and its atexit
// destructor 0x142bb0fb0.
SettingT<GameSettingCollection> sNoEatItem("sNoEatItem", "You shouldn't eat that.");

// @f4 0x142a49f50  shared/formulas/MenuGamesettings.cpp:766
// src: PC_PDB_2019 0x142a49f50: sNoEatQuestItem. One definition, two functions: its dynamic initializer 0x142a49f50 and its atexit
// destructor 0x142bb0ff0.
SettingT<GameSettingCollection> sNoEatQuestItem("sNoEatQuestItem", "You can not eat quest items.");

// @f4 0x142a49fb0  shared/formulas/MenuGamesettings.cpp:783
// src: PC_PDB_2019 0x142a49fb0: sNoFastTravelAlarm. One definition, two functions: its dynamic initializer 0x142a49fb0 and its atexit
// destructor 0x142bb1030.
SettingT<GameSettingCollection> sNoFastTravelAlarm("sNoFastTravelAlarm", "You cannot fast travel while guards are pursuing you.");

// @f4 0x142a4a010  shared/formulas/MenuGamesettings.cpp:778
// src: PC_PDB_2019 0x142a4a010: sNoFastTravelCell. One definition, two functions: its dynamic initializer 0x142a4a010 and its atexit
// destructor 0x142bb1070.
SettingT<GameSettingCollection> sNoFastTravelCell("sNoFastTravelCell", "You cannot fast travel from this location.");

// @f4 0x142a4a070  shared/formulas/MenuGamesettings.cpp:776
// src: PC_PDB_2019 0x142a4a070: sNoFastTravelCombat. One definition, two functions: its dynamic initializer 0x142a4a070 and its atexit
// destructor 0x142bb10b0.
SettingT<GameSettingCollection> sNoFastTravelCombat("sNoFastTravelCombat", "You cannot fast travel during combat!");

// @f4 0x142a4a0d0  shared/formulas/MenuGamesettings.cpp:775
// src: PC_PDB_2019 0x142a4a0d0: sNoFastTravelDefault. One definition, two functions: its dynamic initializer 0x142a4a0d0 and its atexit
// destructor 0x142bb10f0.
SettingT<GameSettingCollection> sNoFastTravelDefault("sNoFastTravelDefault", "You cannot fast travel at this time.");

// @f4 0x142a4a130  shared/formulas/MenuGamesettings.cpp:777
// src: PC_PDB_2019 0x142a4a130: sNoFastTravelHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a130 and its atexit
// destructor 0x142bb1130.
SettingT<GameSettingCollection> sNoFastTravelHostileActorsNear("sNoFastTravelHostileActorsNear", "You cannot fast travel when enemies are nearby.");

// @f4 0x142a4a190  shared/formulas/MenuGamesettings.cpp:784
// src: PC_PDB_2019 0x142a4a190: sNoFastTravelInAir. One definition, two functions: its dynamic initializer 0x142a4a190 and its atexit
// destructor 0x142bb1170.
SettingT<GameSettingCollection> sNoFastTravelInAir("sNoFastTravelInAir", "You can't fast travel while jumping or falling.");

// @f4 0x142a4a1f0  shared/formulas/MenuGamesettings.cpp:780
// src: PC_PDB_2019 0x142a4a1f0: sNoFastTravelOverencumbered. One definition, two functions: its dynamic initializer 0x142a4a1f0 and its atexit
// destructor 0x142bb11b0.
SettingT<GameSettingCollection> sNoFastTravelOverencumbered("sNoFastTravelOverencumbered", "You cannot fast travel while overencumbered.");

// @f4 0x142a4a250  shared/formulas/MenuGamesettings.cpp:779
// src: PC_PDB_2019 0x142a4a250: sNoFastTravelScriptBlock. One definition, two functions: its dynamic initializer 0x142a4a250 and its atexit
// destructor 0x142bb11f0.
SettingT<GameSettingCollection> sNoFastTravelScriptBlock("sNoFastTravelScriptBlock", "Fast travel is currently unavailable from this location.");

// @f4 0x142a4a2b0  shared/formulas/MenuGamesettings.cpp:786
// src: PC_PDB_2019 0x142a4a2b0: sNoFastTravelSurvivalMode. One definition, two functions: its dynamic initializer 0x142a4a2b0 and its atexit
// destructor 0x142bb1230.
SettingT<GameSettingCollection> sNoFastTravelSurvivalMode("sNoFastTravelSurvivalMode", "You cannot fast travel to this location.");

// @f4 0x142a4a310  shared/formulas/MenuGamesettings.cpp:787
// src: PC_PDB_2019 0x142a4a310: sNoFastTravelSurvivalModeOfferToPlaceMarker. One definition, two functions: its dynamic initializer 0x142a4a310 and its atexit
// destructor 0x142bb1270.
SettingT<GameSettingCollection> sNoFastTravelSurvivalModeOfferToPlaceMarker("sNoFastTravelSurvivalModeOfferToPlaceMarker", "You cannot fast travel to this location. Place marker?");

// @f4 0x142a4a370  shared/formulas/MenuGamesettings.cpp:782
// src: PC_PDB_2019 0x142a4a370: sNoFastTravelUndiscovered. One definition, two functions: its dynamic initializer 0x142a4a370 and its atexit
// destructor 0x142bb12b0.
SettingT<GameSettingCollection> sNoFastTravelUndiscovered("sNoFastTravelUndiscovered", "You have not discovered this location yet.");

// @f4 0x142a4a3d0  shared/formulas/MenuGamesettings.cpp:785
// src: PC_PDB_2019 0x142a4a3d0: sNoFastTravelVertibirdExterior. One definition, two functions: its dynamic initializer 0x142a4a3d0 and its atexit
// destructor 0x142bb12f0.
SettingT<GameSettingCollection> sNoFastTravelVertibirdExterior("sNoFastTravelVertibirdExterior", "You can only travel to an exterior location on a Vertibird.");

// @f4 0x142a4a430  shared/formulas/MenuGamesettings.cpp:496
// src: PC_PDB_2019 0x142a4a430: sNoItemsToRepair. One definition, two functions: its dynamic initializer 0x142a4a430 and its atexit
// destructor 0x142bb1330.
SettingT<GameSettingCollection> sNoItemsToRepair("sNoItemsToRepair", "No items to repair");

// @f4 0x142a4a490  shared/formulas/MenuGamesettings.cpp:580
// src: PC_PDB_2019 0x142a4a490: sNoJumpWarning. One definition, two functions: its dynamic initializer 0x142a4a490 and its atexit
// destructor 0x142bb1370.
SettingT<GameSettingCollection> sNoJumpWarning("sNoJumpWarning", "You can not drop objects while in the air.");

// @f4 0x142a4a4f0  shared/formulas/MenuGamesettings.cpp:581
// src: PC_PDB_2019 0x142a4a4f0: sNoKeyDropWarning. One definition, two functions: its dynamic initializer 0x142a4a4f0 and its atexit
// destructor 0x142bb13b0.
SettingT<GameSettingCollection> sNoKeyDropWarning("sNoKeyDropWarning", "You cannot drop keys.");

// @f4 0x142a4a550  shared/formulas/MenuGamesettings.cpp:610
// src: PC_PDB_2019 0x142a4a550: sNoLockPickIfCrimeAlert. One definition, two functions: its dynamic initializer 0x142a4a550 and its atexit
// destructor 0x142bb13f0.
SettingT<GameSettingCollection> sNoLockPickIfCrimeAlert("sNoLockPickIfCrimeAlert", "You can't pick a lock while being pursued by guards.");

// @f4 0x142a4a5b0  shared/formulas/MenuGamesettings.cpp:768
// src: PC_PDB_2019 0x142a4a5b0: sNoMoreFollowers. One definition, two functions: its dynamic initializer 0x142a4a5b0 and its atexit
// destructor 0x142bb1430.
SettingT<GameSettingCollection> sNoMoreFollowers("sNoMoreFollowers", "You have too many followers.");

// @f4 0x142a4a610  shared/formulas/MenuGamesettings.cpp:850
// src: PC_PDB_2019 0x142a4a610: sNoNeedToRepairMessage. One definition, two functions: its dynamic initializer 0x142a4a610 and its atexit
// destructor 0x142bb1470.
SettingT<GameSettingCollection> sNoNeedToRepairMessage("sNoNeedToRepairMessage", "This item does not need to be repaired.");

// @f4 0x142a4a670  shared/formulas/MenuGamesettings.cpp:758
// src: PC_PDB_2019 0x142a4a670: sNoPickpocketAgain. One definition, two functions: its dynamic initializer 0x142a4a670 and its atexit
// destructor 0x142bb14b0.
SettingT<GameSettingCollection> sNoPickpocketAgain("sNoPickPocketAgain", " has already caught you.");

// @f4 0x142a4a6d0  shared/formulas/MenuGamesettings.cpp:501
// src: PC_PDB_2019 0x142a4a6d0: sNoRepairHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a6d0 and its atexit
// destructor 0x142bb14f0.
SettingT<GameSettingCollection> sNoRepairHostileActorsNear("sNoRepairHostileActorsNear", "You cannot repair items when enemies are nearby.");

// @f4 0x142a4a730  shared/formulas/MenuGamesettings.cpp:500
// src: PC_PDB_2019 0x142a4a730: sNoRepairInCombat. One definition, two functions: its dynamic initializer 0x142a4a730 and its atexit
// destructor 0x142bb1530.
SettingT<GameSettingCollection> sNoRepairInCombat("sNoRepairInCombat", "You cannot repair items while in combat.");

// @f4 0x142a4a790  shared/formulas/MenuGamesettings.cpp:704
// src: PC_PDB_2019 0x142a4a790: sNoRestart. One definition, two functions: its dynamic initializer 0x142a4a790 and its atexit
// destructor 0x142bb1570.
SettingT<GameSettingCollection> sNoRestart("sNoRestart", "No, keep playing.");

// @f4 0x142a4a7f0  shared/formulas/MenuGamesettings.cpp:760
// src: PC_PDB_2019 0x142a4a7f0: sNoSitOnOwnedFurniture. One definition, two functions: its dynamic initializer 0x142a4a7f0 and its atexit
// destructor 0x142bb15b0.
SettingT<GameSettingCollection> sNoSitOnOwnedFurniture("sNoSitOnOwnedFurniture", "You cannot sit on owned furniture.");

// @f4 0x142a4a850  shared/formulas/MenuGamesettings.cpp:513
// src: PC_PDB_2019 0x142a4a850: sNoSleepDefault. One definition, two functions: its dynamic initializer 0x142a4a850 and its atexit
// destructor 0x142bb15f0.
SettingT<GameSettingCollection> sNoSleepDefault("sNoSleepDefault", "You cannot sleep at this time.");

// @f4 0x142a4a8b0  shared/formulas/MenuGamesettings.cpp:516
// src: PC_PDB_2019 0x142a4a8b0: sNoSleepHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4a8b0 and its atexit
// destructor 0x142bb1630.
SettingT<GameSettingCollection> sNoSleepHostileActorsNear("sNoSleepHostileActorsNear", "You cannot sleep when enemies are nearby.");

// @f4 0x142a4a910  shared/formulas/MenuGamesettings.cpp:517
// src: PC_PDB_2019 0x142a4a910: sNoSleepInAir. One definition, two functions: its dynamic initializer 0x142a4a910 and its atexit
// destructor 0x142bb1670.
SettingT<GameSettingCollection> sNoSleepInAir("sNoSleepInAir", "You cannot sleep in the air.");

// @f4 0x142a4a970  shared/formulas/MenuGamesettings.cpp:518
// src: PC_PDB_2019 0x142a4a970: sNoSleepInCell. One definition, two functions: its dynamic initializer 0x142a4a970 and its atexit
// destructor 0x142bb16b0.
SettingT<GameSettingCollection> sNoSleepInCell("sNoSleepInCell", "You cannot sleep in this location.");

// @f4 0x142a4a9d0  shared/formulas/MenuGamesettings.cpp:522
// src: PC_PDB_2019 0x142a4a9d0: sNoSleepInOwnedBed. One definition, two functions: its dynamic initializer 0x142a4a9d0 and its atexit
// destructor 0x142bb16f0.
SettingT<GameSettingCollection> sNoSleepInOwnedBed("sNoSleepInOwnedBed", "You cannot sleep in an owned bed.");

// @f4 0x142a4aa30  shared/formulas/MenuGamesettings.cpp:519
// src: PC_PDB_2019 0x142a4aa30: sNoSleepTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aa30 and its atexit
// destructor 0x142bb1730.
SettingT<GameSettingCollection> sNoSleepTakingHealthDamage("sNoSleepTakingHealthDamage", "You cannot sleep while taking health damage.");

// @f4 0x142a4aa90  shared/formulas/MenuGamesettings.cpp:520
// src: PC_PDB_2019 0x142a4aa90: sNoSleepTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4aa90 and its atexit
// destructor 0x142bb1770.
SettingT<GameSettingCollection> sNoSleepTakingRadDamage("sNoSleepTakingRadDamage", "You cannot sleep while taking radiation damage.");

// @f4 0x142a4aaf0  shared/formulas/MenuGamesettings.cpp:514
// src: PC_PDB_2019 0x142a4aaf0: sNoSleepTrespass. One definition, two functions: its dynamic initializer 0x142a4aaf0 and its atexit
// destructor 0x142bb17b0.
SettingT<GameSettingCollection> sNoSleepTrespass("sNoSleepTrespass", "You cannot sleep while trespassing.");

// @f4 0x142a4ab50  shared/formulas/MenuGamesettings.cpp:515
// src: PC_PDB_2019 0x142a4ab50: sNoSleepWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4ab50 and its atexit
// destructor 0x142bb17f0.
SettingT<GameSettingCollection> sNoSleepWarnToLeave("sNoSleepWarnToLeave", "You cannot sleep while being asked to leave.");

// @f4 0x142a4abb0  shared/formulas/MenuGamesettings.cpp:521
// src: PC_PDB_2019 0x142a4abb0: sNoSleepWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4abb0 and its atexit
// destructor 0x142bb1830.
SettingT<GameSettingCollection> sNoSleepWhileAlarm("sNoSleepWhileAlarm", "You cannot sleep while guards are pursuing you.");

// @f4 0x142a4ac10  shared/formulas/MenuGamesettings.cpp:497
// src: PC_PDB_2019 0x142a4ac10: sNoSpareParts. One definition, two functions: its dynamic initializer 0x142a4ac10 and its atexit
// destructor 0x142bb1870.
SettingT<GameSettingCollection> sNoSpareParts("sNoSpareParts", "NO USABLE SPARE PARTS");

// @f4 0x142a4ac70  shared/formulas/MenuGamesettings.cpp:757
// src: PC_PDB_2019 0x142a4ac70: sNoTalkFleeing. One definition, two functions: its dynamic initializer 0x142a4ac70 and its atexit
// destructor 0x142bb18b0.
SettingT<GameSettingCollection> sNoTalkFleeing("sNoTalkFleeing", " is fleeing for their life.");

// @f4 0x142a4acd0  shared/formulas/MenuGamesettings.cpp:756
// src: PC_PDB_2019 0x142a4acd0: sNoTalkUnConscious. One definition, two functions: its dynamic initializer 0x142a4acd0 and its atexit
// destructor 0x142bb18f0.
SettingT<GameSettingCollection> sNoTalkUnConscious("sNoTalkUnConscious", " is unconscious.");

// @f4 0x142a4ad30  shared/formulas/MenuGamesettings.cpp:504
// src: PC_PDB_2019 0x142a4ad30: sNoWaitDefault. One definition, two functions: its dynamic initializer 0x142a4ad30 and its atexit
// destructor 0x142bb1930.
SettingT<GameSettingCollection> sNoWaitDefault("sNoWaitDefault", "You cannot wait at this time.");

// @f4 0x142a4ad90  shared/formulas/MenuGamesettings.cpp:507
// src: PC_PDB_2019 0x142a4ad90: sNoWaitHostileActorsNear. One definition, two functions: its dynamic initializer 0x142a4ad90 and its atexit
// destructor 0x142bb1970.
SettingT<GameSettingCollection> sNoWaitHostileActorsNear("sNoWaitHostileActorsNear", "You cannot wait when enemies are nearby.");

// @f4 0x142a4adf0  shared/formulas/MenuGamesettings.cpp:508
// src: PC_PDB_2019 0x142a4adf0: sNoWaitInAir. One definition, two functions: its dynamic initializer 0x142a4adf0 and its atexit
// destructor 0x142bb19b0.
SettingT<GameSettingCollection> sNoWaitInAir("sNoWaitInAir", "You cannot wait in the air.");

// @f4 0x142a4ae50  shared/formulas/MenuGamesettings.cpp:509
// src: PC_PDB_2019 0x142a4ae50: sNoWaitInCell. One definition, two functions: its dynamic initializer 0x142a4ae50 and its atexit
// destructor 0x142bb19f0.
SettingT<GameSettingCollection> sNoWaitInCell("sNoWaitInCell", "You cannot wait in this location.");

// @f4 0x142a4aeb0  shared/formulas/MenuGamesettings.cpp:510
// src: PC_PDB_2019 0x142a4aeb0: sNoWaitTakingHealthDamage. One definition, two functions: its dynamic initializer 0x142a4aeb0 and its atexit
// destructor 0x142bb1a30.
SettingT<GameSettingCollection> sNoWaitTakingHealthDamage("sNoWaitTakingHealthDamage", "You cannot wait while taking health damage.");

// @f4 0x142a4af10  shared/formulas/MenuGamesettings.cpp:511
// src: PC_PDB_2019 0x142a4af10: sNoWaitTakingRadDamage. One definition, two functions: its dynamic initializer 0x142a4af10 and its atexit
// destructor 0x142bb1a70.
SettingT<GameSettingCollection> sNoWaitTakingRadDamage("sNoWaitTakingRadDamage", "You cannot wait while taking radiation damage.");

// @f4 0x142a4af70  shared/formulas/MenuGamesettings.cpp:505
// src: PC_PDB_2019 0x142a4af70: sNoWaitTrespass. One definition, two functions: its dynamic initializer 0x142a4af70 and its atexit
// destructor 0x142bb1ab0.
SettingT<GameSettingCollection> sNoWaitTrespass("sNoWaitTrespass", "You cannot wait while trespassing.");

// @f4 0x142a4afd0  shared/formulas/MenuGamesettings.cpp:506
// src: PC_PDB_2019 0x142a4afd0: sNoWaitWarnToLeave. One definition, two functions: its dynamic initializer 0x142a4afd0 and its atexit
// destructor 0x142bb1af0.
SettingT<GameSettingCollection> sNoWaitWarnToLeave("sNoWaitWarnToLeave", "You cannot wait while being asked to leave.");

// @f4 0x142a4b030  shared/formulas/MenuGamesettings.cpp:512
// src: PC_PDB_2019 0x142a4b030: sNoWaitWhileAlarm. One definition, two functions: its dynamic initializer 0x142a4b030 and its atexit
// destructor 0x142bb1b30.
SettingT<GameSettingCollection> sNoWaitWhileAlarm("sNoWaitWhileAlarm", "You cannot wait while guards are pursuing you.");

// @f4 0x142a4b090  shared/formulas/MenuGamesettings.cpp:82
// src: PC_PDB_2019 0x142a4b090: sNone. One definition, two functions: its dynamic initializer 0x142a4b090 and its atexit
// destructor 0x142bb1b70.
SettingT<GameSettingCollection> sNone("sNone", "None");

// @f4 0x142a4b0f0  shared/formulas/MenuGamesettings.cpp:799
// src: PC_PDB_2019 0x142a4b0f0: sNotAllowedToUseAutoDoorsWhileonHorse. One definition, two functions: its dynamic initializer 0x142a4b0f0 and its atexit
// destructor 0x142bb1bb0.
SettingT<GameSettingCollection> sNotAllowedToUseAutoDoorsWhileonHorse("sNotAllowedToUseAutoDoorsWhileonHorse", "Dismount Horse before going through door.");

// @f4 0x142a4b150  shared/formulas/MenuGamesettings.cpp:579
// src: PC_PDB_2019 0x142a4b150: sNotEnoughRoomWarning. One definition, two functions: its dynamic initializer 0x142a4b150 and its atexit
// destructor 0x142bb1bf0.
SettingT<GameSettingCollection> sNotEnoughRoomWarning("sNotEnoughRoomWarning", "You do not have enough room to drop this object.");

// @f4 0x142a4b1b0  shared/formulas/MenuGamesettings.cpp:122
// src: PC_PDB_2019 0x142a4b1b0: sNotEnoughVendorGold. One definition, two functions: its dynamic initializer 0x142a4b1b0 and its atexit
// destructor 0x142bb1c30.
SettingT<GameSettingCollection> sNotEnoughVendorGold("sNotEnoughVendorGold", "Transaction value: %d gold.\nVendor only has %d gold.");

// @f4 0x142a4b210  shared/formulas/MenuGamesettings.cpp:981
// src: PC_PDB_2019 0x142a4b210: sNoviceDisplayName. One definition, two functions: its dynamic initializer 0x142a4b210 and its atexit
// destructor 0x142bb1c70.
SettingT<GameSettingCollection> sNoviceDisplayName("sNoviceDisplayName", "Novice");

// @f4 0x142a4b270  shared/formulas/MenuGamesettings.cpp:134
// src: PC_PDB_2019 0x142a4b270: sNumberAbbrev. One definition, two functions: its dynamic initializer 0x142a4b270 and its atexit
// destructor 0x142bb1cb0.
SettingT<GameSettingCollection> sNumberAbbrev("sNumberAbbrev", "No.");

// @f4 0x142a4b2d0  shared/formulas/MenuGamesettings.cpp:108
// src: PC_PDB_2019 0x142a4b2d0: sObjectInUse. One definition, two functions: its dynamic initializer 0x142a4b2d0 and its atexit
// destructor 0x142bb1cf0.
SettingT<GameSettingCollection> sObjectInUse("sObjectInUse", "This object is already in use by someone else.");

// @f4 0x142a4b330  shared/formulas/MenuGamesettings.cpp:524
// src: PC_PDB_2019 0x142a4b330: sOf. One definition, two functions: its dynamic initializer 0x142a4b330 and its atexit
// destructor 0x142bb1d30.
SettingT<GameSettingCollection> sOf("sOf", " of ");

// @f4 0x142a4b390  shared/formulas/MenuGamesettings.cpp:85
// src: PC_PDB_2019 0x142a4b390: sOff. One definition, two functions: its dynamic initializer 0x142a4b390 and its atexit
// destructor 0x142bb1d70.
SettingT<GameSettingCollection> sOff("sOff", "OFF");

// @f4 0x142a4b3f0  shared/formulas/MenuGamesettings.cpp:66
// src: PC_PDB_2019 0x142a4b3f0: sOk. One definition, two functions: its dynamic initializer 0x142a4b3f0 and its atexit
// destructor 0x142bb1db0.
SettingT<GameSettingCollection> sOk("sOk", "OK");

// @f4 0x142a4b450  shared/formulas/MenuGamesettings.cpp:84
// src: PC_PDB_2019 0x142a4b450: sOn. One definition, two functions: its dynamic initializer 0x142a4b450 and its atexit
// destructor 0x142bb1df0.
SettingT<GameSettingCollection> sOn("sOn", "ON");

// @f4 0x142a4b4b0  shared/formulas/MenuGamesettings.cpp:211
// src: PC_PDB_2019 0x142a4b4b0: sOpen. One definition, two functions: its dynamic initializer 0x142a4b4b0 and its atexit
// destructor 0x142bb1e30.
SettingT<GameSettingCollection> sOpen("sOpen", "Open");

// @f4 0x142a4b510  shared/formulas/MenuGamesettings.cpp:609
// src: PC_PDB_2019 0x142a4b510: sOpenWithKey. One definition, two functions: its dynamic initializer 0x142a4b510 and its atexit
// destructor 0x142bb1e70.
SettingT<GameSettingCollection> sOpenWithKey("sOpenWithKey", "Unlocked with %s.");

// @f4 0x142a4b570  shared/formulas/MenuGamesettings.cpp:762
// src: PC_PDB_2019 0x142a4b570: sOpenedContainer. One definition, two functions: its dynamic initializer 0x142a4b570 and its atexit
// destructor 0x142bb1eb0.
SettingT<GameSettingCollection> sOpenedContainer("sOpenedContainer", "Opened the container with a key.");

// @f4 0x142a4b5d0  shared/formulas/MenuGamesettings.cpp:968
// src: PC_PDB_2019 0x142a4b5d0: sOptional. One definition, two functions: its dynamic initializer 0x142a4b5d0 and its atexit
// destructor 0x142bb1ef0.
SettingT<GameSettingCollection> sOptional("sOptional", "Optional");

// @f4 0x142a4b630  shared/formulas/MenuGamesettings.cpp:240
// src: PC_PDB_2019 0x142a4b630: sOr. One definition, two functions: its dynamic initializer 0x142a4b630 and its atexit
// destructor 0x142bb1f30.
SettingT<GameSettingCollection> sOr("sOr", "OR");

// @f4 0x142a4b690  shared/formulas/MenuGamesettings.cpp:907
// src: PC_PDB_2019 0x142a4b690: sOrcish. One definition, two functions: its dynamic initializer 0x142a4b690 and its atexit
// destructor 0x142bb1f70.
SettingT<GameSettingCollection> sOrcish("sOrcish", "ORCISH");

// @f4 0x142a4b6f0  shared/formulas/MenuGamesettings.cpp:611
// src: PC_PDB_2019 0x142a4b6f0: sOutOfLockpicks. One definition, two functions: its dynamic initializer 0x142a4b6f0 and its atexit
// destructor 0x142bb1fb0.
SettingT<GameSettingCollection> sOutOfLockpicks("sOutOfLockpicks", "You are out of lockpicks.");

// @f4 0x142a4b750  shared/formulas/MenuGamesettings.cpp:711
// src: PC_PDB_2019 0x142a4b750: sOutOfUserDiskSpace. One definition, two functions: its dynamic initializer 0x142a4b750 and its atexit
// destructor 0x142bb1ff0.
SettingT<GameSettingCollection> sOutOfUserDiskSpace("sOutOfUserDiskSpace", "The maximum number of saves has been reached. Please delete older saves in order to be able to create a new one.");

// @f4 0x142a4b7b0  shared/formulas/MenuGamesettings.cpp:597
// src: PC_PDB_2019 0x142a4b7b0: sOverEncumbered. One definition, two functions: its dynamic initializer 0x142a4b7b0 and its atexit
// destructor 0x142bb2030.
SettingT<GameSettingCollection> sOverEncumbered("sOverEncumbered", "You are carrying too much to be able to run.");

// @f4 0x142a4b810  shared/formulas/MenuGamesettings.cpp:223
// src: PC_PDB_2019 0x142a4b810: sOwned. One definition, two functions: its dynamic initializer 0x142a4b810 and its atexit
// destructor 0x142bb2070.
SettingT<GameSettingCollection> sOwned("sOwned", "Owned");

// @f4 0x142a4b870  shared/formulas/MenuGamesettings.cpp:109
// src: PC_PDB_2019 0x142a4b870: sPADisallowed. One definition, two functions: its dynamic initializer 0x142a4b870 and its atexit
// destructor 0x142bb20b0.
SettingT<GameSettingCollection> sPADisallowed("sPADisallowed", "You can't do that while in Power Armor.");

// @f4 0x142a4b8d0  shared/formulas/MenuGamesettings.cpp:260
// src: PC_PDB_2019 0x142a4b8d0: sPANoPowerExitPrompt. One definition, two functions: its dynamic initializer 0x142a4b8d0 and its atexit
// destructor 0x142bb20f0.
SettingT<GameSettingCollection> sPANoPowerExitPrompt("sPANoPowerExitPrompt", "No Power. Hold [Activate] to Exit.");

// @f4 0x142a4b930  shared/formulas/MenuGamesettings.cpp:117
// src: PC_PDB_2019 0x142a4b930: sPARequired. One definition, two functions: its dynamic initializer 0x142a4b930 and its atexit
// destructor 0x142bb2130.
SettingT<GameSettingCollection> sPARequired("sPARequred", "You must be in Power Armor to use this.");

// @f4 0x142a4b990  shared/formulas/MenuGamesettings.cpp:827
// src: PC_PDB_2019 0x142a4b990: sPCRelationshipNegativeChangeText. One definition, two functions: its dynamic initializer 0x142a4b990 and its atexit
// destructor 0x142bb2170.
SettingT<GameSettingCollection> sPCRelationshipNegativeChangeText("sPCRelationshipNegativeChangeText", " is no longer your ");

// @f4 0x142a4b9f0  shared/formulas/MenuGamesettings.cpp:826
// src: PC_PDB_2019 0x142a4b9f0: sPCRelationshipPositiveChangeText. One definition, two functions: its dynamic initializer 0x142a4b9f0 and its atexit
// destructor 0x142bb21b0.
SettingT<GameSettingCollection> sPCRelationshipPositiveChangeText("sPCRelationshipPositiveChangeText", " is now your ");

// @f4 0x142a4ba50  shared/formulas/MenuGamesettings.cpp:258
// src: PC_PDB_2019 0x142a4ba50: sPerkAdded. One definition, two functions: its dynamic initializer 0x142a4ba50 and its atexit
// destructor 0x142bb21f0.
SettingT<GameSettingCollection> sPerkAdded("sPerkAdded", "%s Added");

// @f4 0x142a4bab0  shared/formulas/MenuGamesettings.cpp:770
// src: PC_PDB_2019 0x142a4bab0: sPickpocket. One definition, two functions: its dynamic initializer 0x142a4bab0 and its atexit
// destructor 0x142bb2230.
SettingT<GameSettingCollection> sPickpocket("sPickpocket", "Pickpocket");

// @f4 0x142a4bb10  shared/formulas/MenuGamesettings.cpp:155
// src: PC_PDB_2019 0x142a4bb10: sPickpocketFail. One definition, two functions: its dynamic initializer 0x142a4bb10 and its atexit
// destructor 0x142bb2270.
SettingT<GameSettingCollection> sPickpocketFail("sPickpocketFail", "You've been caught pickpocketing.");

// @f4 0x142a4bb70  shared/formulas/MenuGamesettings.cpp:326
// src: PC_PDB_2019 0x142a4bb70: sPipboyUnavailable. One definition, two functions: its dynamic initializer 0x142a4bb70 and its atexit
// destructor 0x142bb22b0.
SettingT<GameSettingCollection> sPipboyUnavailable("sPipboyUnavailable", "The Pip-Boy is unavailable.");

// @f4 0x142a4bbd0  shared/formulas/MenuGamesettings.cpp:640
// src: PC_PDB_2019 0x142a4bbd0: sPlayTape. One definition, two functions: its dynamic initializer 0x142a4bbd0 and its atexit
// destructor 0x142bb22f0.
SettingT<GameSettingCollection> sPlayTape("sPlayTape", "Play Tape");

// @f4 0x142a4bc30  shared/formulas/MenuGamesettings.cpp:533
// src: PC_PDB_2019 0x142a4bc30: sPlayTime. One definition, two functions: its dynamic initializer 0x142a4bc30 and its atexit
// destructor 0x142bb2330.
SettingT<GameSettingCollection> sPlayTime("sPlayTime", "Play Time");

// @f4 0x142a4bc90  shared/formulas/MenuGamesettings.cpp:227
// src: PC_PDB_2019 0x142a4bc90: sPlayerDisarmedMessage. One definition, two functions: its dynamic initializer 0x142a4bc90 and its atexit
// destructor 0x142bb2370.
SettingT<GameSettingCollection> sPlayerDisarmedMessage("sPlayerDisarmedMessage", "You have been disarmed!");

// @f4 0x142a4bcf0  shared/formulas/MenuGamesettings.cpp:788
// src: PC_PDB_2019 0x142a4bcf0: sPlayerLeavingBorderRegion. One definition, two functions: its dynamic initializer 0x142a4bcf0 and its atexit
// destructor 0x142bb23b0.
SettingT<GameSettingCollection> sPlayerLeavingBorderRegion("sPlayerLeavingBorderRegion", "You cannot go that way.");

// @f4 0x142a4bd50  shared/formulas/MenuGamesettings.cpp:377
// src: PC_PDB_2019 0x142a4bd50: sPlayerSetMarkerName. One definition, two functions: its dynamic initializer 0x142a4bd50 and its atexit
// destructor 0x142bb23f0.
SettingT<GameSettingCollection> sPlayerSetMarkerName("sPlayerSetMarkerName", "Custom Destination");

// @f4 0x142a4bdb0  shared/formulas/MenuGamesettings.cpp:643
// src: PC_PDB_2019 0x142a4bdb0: sPleaseWaitHolotape. One definition, two functions: its dynamic initializer 0x142a4bdb0 and its atexit
// destructor 0x142bb2430.
SettingT<GameSettingCollection> sPleaseWaitHolotape("sPleaseWaitHolotape", "Loading holotape.  Please wait...");

// @f4 0x142a4be10  shared/formulas/MenuGamesettings.cpp:644
// src: PC_PDB_2019 0x142a4be10: sPleaseWaitLogin. One definition, two functions: its dynamic initializer 0x142a4be10 and its atexit
// destructor 0x142bb2470.
SettingT<GameSettingCollection> sPleaseWaitLogin("sPleaseWaitLogin", "Accessing system.  Please wait...");

// @f4 0x142a4be70  shared/formulas/MenuGamesettings.cpp:715
// src: PC_PDB_2019 0x142a4be70: sPoisonAlreadyPoisonedMessage. One definition, two functions: its dynamic initializer 0x142a4be70 and its atexit
// destructor 0x142bb24b0.
SettingT<GameSettingCollection> sPoisonAlreadyPoisonedMessage("sPoisonAlreadyPoisonedMessage", "The current weapon is already poisoned.");

// @f4 0x142a4bed0  shared/formulas/MenuGamesettings.cpp:717
// src: PC_PDB_2019 0x142a4bed0: sPoisonBowConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bed0 and its atexit
// destructor 0x142bb24f0.
SettingT<GameSettingCollection> sPoisonBowConfirmMessage("sPoisonBowConfirmMessage", "Do you want to poison your next shot with the ");

// @f4 0x142a4bf30  shared/formulas/MenuGamesettings.cpp:716
// src: PC_PDB_2019 0x142a4bf30: sPoisonConfirmMessage. One definition, two functions: its dynamic initializer 0x142a4bf30 and its atexit
// destructor 0x142bb2530.
SettingT<GameSettingCollection> sPoisonConfirmMessage("sPoisonConfirmMessage", "Do you want to poison the ");

// @f4 0x142a4bf90  shared/formulas/MenuGamesettings.cpp:714
// src: PC_PDB_2019 0x142a4bf90: sPoisonNoWeaponMessage. One definition, two functions: its dynamic initializer 0x142a4bf90 and its atexit
// destructor 0x142bb2570.
SettingT<GameSettingCollection> sPoisonNoWeaponMessage("sPoisonNoWeaponMessage", "You must first equip a weapon to poison it.");

// @f4 0x142a4bff0  shared/formulas/MenuGamesettings.cpp:718
// src: PC_PDB_2019 0x142a4bff0: sPoisonUnableToPoison. One definition, two functions: its dynamic initializer 0x142a4bff0 and its atexit
// destructor 0x142bb25b0.
SettingT<GameSettingCollection> sPoisonUnableToPoison("sPoisonUnableToPoison", "Current weapon cannot be poisoned.");

// @f4 0x142a4c050  shared/formulas/MenuGamesettings.cpp:815
// src: PC_PDB_2019 0x142a4c050: sPoisoned. One definition, two functions: its dynamic initializer 0x142a4c050 and its atexit
// destructor 0x142bb25f0.
SettingT<GameSettingCollection> sPoisoned("sPoisoned", "You have been poisoned.");

// @f4 0x142a4c0b0  shared/formulas/MenuGamesettings.cpp:962
// src: PC_PDB_2019 0x142a4c0b0: sPotionCreationFailed. One definition, two functions: its dynamic initializer 0x142a4c0b0 and its atexit
// destructor 0x142bb2630.
SettingT<GameSettingCollection> sPotionCreationFailed("sPotionCreationFailed", "Potion creation failed");

// @f4 0x142a4c110  shared/formulas/MenuGamesettings.cpp:164
// src: PC_PDB_2019 0x142a4c110: sPotions. One definition, two functions: its dynamic initializer 0x142a4c110 and its atexit
// destructor 0x142bb2670.
SettingT<GameSettingCollection> sPotions("sPotions", "POTIONS");

// @f4 0x142a4c170  shared/formulas/MenuGamesettings.cpp:772
// src: PC_PDB_2019 0x142a4c170: sPowerArmorNoBatteryMessage. One definition, two functions: its dynamic initializer 0x142a4c170 and its atexit
// destructor 0x142bb26b0.
SettingT<GameSettingCollection> sPowerArmorNoBatteryMessage("sNoBatteryMessage", "Power armor requires a fusion cell to use.");

// @f4 0x142a4c1d0  shared/formulas/MenuGamesettings.cpp:177
// src: PC_PDB_2019 0x142a4c1d0: sPowers. One definition, two functions: its dynamic initializer 0x142a4c1d0 and its atexit
// destructor 0x142bb26f0.
SettingT<GameSettingCollection> sPowers("sPowers", "POWERS");

// @f4 0x142a4c230  shared/formulas/MenuGamesettings.cpp:1133
// src: PC_PDB_2019 0x142a4c230: sPresenceInMenu. One definition, two functions: its dynamic initializer 0x142a4c230 and its atexit
// destructor 0x142bb2730.
SettingT<GameSettingCollection> sPresenceInMenu("sPresenceInMenu", "In Menu");

// @f4 0x142a4c290  shared/formulas/MenuGamesettings.cpp:1134
// src: PC_PDB_2019 0x142a4c290: sPresencePlayingLevel. One definition, two functions: its dynamic initializer 0x142a4c290 and its atexit
// destructor 0x142bb2770.
SettingT<GameSettingCollection> sPresencePlayingLevel("sPresencePlayingLevel", "Level: %d");

// @f4 0x142a4c2f0  shared/formulas/MenuGamesettings.cpp:320
// src: PC_PDB_2019 0x142a4c2f0: sPrevious. One definition, two functions: its dynamic initializer 0x142a4c2f0 and its atexit
// destructor 0x142bb27b0.
SettingT<GameSettingCollection> sPrevious("sPrevious", "Previous");

// @f4 0x142a4c350  shared/formulas/MenuGamesettings.cpp:944
// src: PC_PDB_2019 0x142a4c350: sPreviousSelection. One definition, two functions: its dynamic initializer 0x142a4c350 and its atexit
// destructor 0x142bb27f0.
SettingT<GameSettingCollection> sPreviousSelection("sPreviousSelection", "Previous Selection");

// @f4 0x142a4c3b0  shared/formulas/MenuGamesettings.cpp:484
// src: PC_PDB_2019 0x142a4c3b0: sPrisoner. One definition, two functions: its dynamic initializer 0x142a4c3b0 and its atexit
// destructor 0x142bb2830.
SettingT<GameSettingCollection> sPrisoner("sPrisoner", "Prisoner");

// @f4 0x142a4c410  shared/formulas/MenuGamesettings.cpp:146
// src: PC_PDB_2019 0x142a4c410: sQuantity. One definition, two functions: its dynamic initializer 0x142a4c410 and its atexit
// destructor 0x142bb2870.
SettingT<GameSettingCollection> sQuantity("sQuantity", "Quantity");

// @f4 0x142a4c470  shared/formulas/MenuGamesettings.cpp:92
// src: PC_PDB_2019 0x142a4c470: sQuestAdded. One definition, two functions: its dynamic initializer 0x142a4c470 and its atexit
// destructor 0x142bb28b0.
SettingT<GameSettingCollection> sQuestAdded("sQuestAddedText", "Quest added");

// @f4 0x142a4c4d0  shared/formulas/MenuGamesettings.cpp:93
// src: PC_PDB_2019 0x142a4c4d0: sQuestCompleted. One definition, two functions: its dynamic initializer 0x142a4c4d0 and its atexit
// destructor 0x142bb28f0.
SettingT<GameSettingCollection> sQuestCompleted("sQuestCompletedText", "Quest completed");

// @f4 0x142a4c530  shared/formulas/MenuGamesettings.cpp:95
// src: PC_PDB_2019 0x142a4c530: sQuestFailed. One definition, two functions: its dynamic initializer 0x142a4c530 and its atexit
// destructor 0x142bb2930.
SettingT<GameSettingCollection> sQuestFailed("sQuestFailed", "Quest FAILED");

// @f4 0x142a4c590  shared/formulas/MenuGamesettings.cpp:98
// src: PC_PDB_2019 0x142a4c590: sQuestTitle. One definition, two functions: its dynamic initializer 0x142a4c590 and its atexit
// destructor 0x142bb2970.
SettingT<GameSettingCollection> sQuestTitle("sQuestTitle", "QUESTS");

// @f4 0x142a4c5f0  shared/formulas/MenuGamesettings.cpp:94
// src: PC_PDB_2019 0x142a4c5f0: sQuestUpdated. One definition, two functions: its dynamic initializer 0x142a4c5f0 and its atexit
// destructor 0x142bb29b0.
SettingT<GameSettingCollection> sQuestUpdated("sQuestUpdatedText", "Quest updated");

// @f4 0x142a4c650  shared/formulas/MenuGamesettings.cpp:689
// src: PC_PDB_2019 0x142a4c650: sQuickLoading. One definition, two functions: its dynamic initializer 0x142a4c650 and its atexit
// destructor 0x142bb29f0.
SettingT<GameSettingCollection> sQuickLoading("sQuickLoading", "Quickloading...");

// @f4 0x142a4c6b0  shared/formulas/MenuGamesettings.cpp:688
// src: PC_PDB_2019 0x142a4c6b0: sQuickSaving. One definition, two functions: its dynamic initializer 0x142a4c6b0 and its atexit
// destructor 0x142bb2a30.
SettingT<GameSettingCollection> sQuickSaving("sQuickSaving", "Quicksaving...");

// @f4 0x142a4c710  shared/formulas/MenuGamesettings.cpp:528
// src: PC_PDB_2019 0x142a4c710: sQuicksaveAbbrev. One definition, two functions: its dynamic initializer 0x142a4c710 and its atexit
// destructor 0x142bb2a70.
SettingT<GameSettingCollection> sQuicksaveAbbrev("sQuicksaveAbbrev", "QUICK");

// @f4 0x142a4c770  shared/formulas/MenuGamesettings.cpp:971
// src: PC_PDB_2019 0x142a4c770: sQuitAlchemy. One definition, two functions: its dynamic initializer 0x142a4c770 and its atexit
// destructor 0x142bb2ab0.
SettingT<GameSettingCollection> sQuitAlchemy("sQuitAlchemy", "Quit alchemy?");

// @f4 0x142a4c7d0  shared/formulas/MenuGamesettings.cpp:945
// src: PC_PDB_2019 0x142a4c7d0: sQuitEnchanting. One definition, two functions: its dynamic initializer 0x142a4c7d0 and its atexit
// destructor 0x142bb2af0.
SettingT<GameSettingCollection> sQuitEnchanting("sQuitEnchanting", "Quit enchanting?");

// @f4 0x142a4c830  shared/formulas/MenuGamesettings.cpp:388
// src: PC_PDB_2019 0x142a4c830: sRSMAge. One definition, two functions: its dynamic initializer 0x142a4c830 and its atexit
// destructor 0x142bb2b30.
SettingT<GameSettingCollection> sRSMAge("sRSMAge", "Age");

// @f4 0x142a4c890  shared/formulas/MenuGamesettings.cpp:442
// src: PC_PDB_2019 0x142a4c890: sRSMBody. One definition, two functions: its dynamic initializer 0x142a4c890 and its atexit
// destructor 0x142bb2b70.
SettingT<GameSettingCollection> sRSMBody("sRSMBody", "Body");

// @f4 0x142a4c8f0  shared/formulas/MenuGamesettings.cpp:446
// src: PC_PDB_2019 0x142a4c8f0: sRSMBrow. One definition, two functions: its dynamic initializer 0x142a4c8f0 and its atexit
// destructor 0x142bb2bb0.
SettingT<GameSettingCollection> sRSMBrow("sRSMBrow", "Brow");

// @f4 0x142a4c950  shared/formulas/MenuGamesettings.cpp:419
// src: PC_PDB_2019 0x142a4c950: sRSMBrowForward. One definition, two functions: its dynamic initializer 0x142a4c950 and its atexit
// destructor 0x142bb2bf0.
SettingT<GameSettingCollection> sRSMBrowForward("sRSMBrowForward", "Brow Forward");

// @f4 0x142a4c9b0  shared/formulas/MenuGamesettings.cpp:417
// src: PC_PDB_2019 0x142a4c9b0: sRSMBrowHeight. One definition, two functions: its dynamic initializer 0x142a4c9b0 and its atexit
// destructor 0x142bb2c30.
SettingT<GameSettingCollection> sRSMBrowHeight("sRSMBrowHeight", "Brow Height");

// @f4 0x142a4ca10  shared/formulas/MenuGamesettings.cpp:394
// src: PC_PDB_2019 0x142a4ca10: sRSMBrowTypes. One definition, two functions: its dynamic initializer 0x142a4ca10 and its atexit
// destructor 0x142bb2c70.
SettingT<GameSettingCollection> sRSMBrowTypes("sRSMBrowTypes", "Brow Type");

// @f4 0x142a4ca70  shared/formulas/MenuGamesettings.cpp:418
// src: PC_PDB_2019 0x142a4ca70: sRSMBrowWidth. One definition, two functions: its dynamic initializer 0x142a4ca70 and its atexit
// destructor 0x142bb2cb0.
SettingT<GameSettingCollection> sRSMBrowWidth("sRSMBrowWidth", "Brow Width");

// @f4 0x142a4cad0  shared/formulas/MenuGamesettings.cpp:428
// src: PC_PDB_2019 0x142a4cad0: sRSMCheekColor. One definition, two functions: its dynamic initializer 0x142a4cad0 and its atexit
// destructor 0x142bb2cf0.
SettingT<GameSettingCollection> sRSMCheekColor("sRSMCheekColor", "Cheek Color");

// @f4 0x142a4cb30  shared/formulas/MenuGamesettings.cpp:434
// src: PC_PDB_2019 0x142a4cb30: sRSMCheekColorLower. One definition, two functions: its dynamic initializer 0x142a4cb30 and its atexit
// destructor 0x142bb2d30.
SettingT<GameSettingCollection> sRSMCheekColorLower("sRSMCheekColorLower", "Cheek Color Lower");

// @f4 0x142a4cb90  shared/formulas/MenuGamesettings.cpp:413
// src: PC_PDB_2019 0x142a4cb90: sRSMCheekboneHeight. One definition, two functions: its dynamic initializer 0x142a4cb90 and its atexit
// destructor 0x142bb2d70.
SettingT<GameSettingCollection> sRSMCheekboneHeight("sRSMCheekboneHeight", "Cheekbone Height");

// @f4 0x142a4cbf0  shared/formulas/MenuGamesettings.cpp:414
// src: PC_PDB_2019 0x142a4cbf0: sRSMCheekboneWidth. One definition, two functions: its dynamic initializer 0x142a4cbf0 and its atexit
// destructor 0x142bb2db0.
SettingT<GameSettingCollection> sRSMCheekboneWidth("sRSMCheekboneWidth", "Cheekbone Width");

// @f4 0x142a4cc50  shared/formulas/MenuGamesettings.cpp:436
// src: PC_PDB_2019 0x142a4cc50: sRSMChinColor. One definition, two functions: its dynamic initializer 0x142a4cc50 and its atexit
// destructor 0x142bb2df0.
SettingT<GameSettingCollection> sRSMChinColor("sRSMChinColor", "Chin Color");

// @f4 0x142a4ccb0  shared/formulas/MenuGamesettings.cpp:424
// src: PC_PDB_2019 0x142a4ccb0: sRSMChinForward. One definition, two functions: its dynamic initializer 0x142a4ccb0 and its atexit
// destructor 0x142bb2e30.
SettingT<GameSettingCollection> sRSMChinForward("sRSMChinForward", "Chin Forward");

// @f4 0x142a4cd10  shared/formulas/MenuGamesettings.cpp:423
// src: PC_PDB_2019 0x142a4cd10: sRSMChinLength. One definition, two functions: its dynamic initializer 0x142a4cd10 and its atexit
// destructor 0x142bb2e70.
SettingT<GameSettingCollection> sRSMChinLength("sRSMChinLength", "Chin Length");

// @f4 0x142a4cd70  shared/formulas/MenuGamesettings.cpp:422
// src: PC_PDB_2019 0x142a4cd70: sRSMChinWidth. One definition, two functions: its dynamic initializer 0x142a4cd70 and its atexit
// destructor 0x142bb2eb0.
SettingT<GameSettingCollection> sRSMChinWidth("sRSMChinWidth", "Chin Width");

// @f4 0x142a4cdd0  shared/formulas/MenuGamesettings.cpp:403
// src: PC_PDB_2019 0x142a4cdd0: sRSMComplexion. One definition, two functions: its dynamic initializer 0x142a4cdd0 and its atexit
// destructor 0x142bb2ef0.
SettingT<GameSettingCollection> sRSMComplexion("sRSMComplexion", "Complexion");

// @f4 0x142a4ce30  shared/formulas/MenuGamesettings.cpp:404
// src: PC_PDB_2019 0x142a4ce30: sRSMComplexionColor. One definition, two functions: its dynamic initializer 0x142a4ce30 and its atexit
// destructor 0x142bb2f30.
SettingT<GameSettingCollection> sRSMComplexionColor("sRSMComplexionColor", "Complexion Color");

// @f4 0x142a4ce90  shared/formulas/MenuGamesettings.cpp:383
// src: PC_PDB_2019 0x142a4ce90: sRSMConfirm. One definition, two functions: its dynamic initializer 0x142a4ce90 and its atexit
// destructor 0x142bb2f70.
SettingT<GameSettingCollection> sRSMConfirm("sRSMConfirm", "Are you sure you want to be this character?");

// @f4 0x142a4cef0  shared/formulas/MenuGamesettings.cpp:384
// src: PC_PDB_2019 0x142a4cef0: sRSMConfirmDestruction. One definition, two functions: its dynamic initializer 0x142a4cef0 and its atexit
// destructor 0x142bb2fb0.
SettingT<GameSettingCollection> sRSMConfirmDestruction("sRSMConfirmDestruction", "Change preset and lose your changes?");

// @f4 0x142a4cf50  shared/formulas/MenuGamesettings.cpp:405
// src: PC_PDB_2019 0x142a4cf50: sRSMDirt. One definition, two functions: its dynamic initializer 0x142a4cf50 and its atexit
// destructor 0x142bb2ff0.
SettingT<GameSettingCollection> sRSMDirt("sRSMDirt", "Dirt");

// @f4 0x142a4cfb0  shared/formulas/MenuGamesettings.cpp:406
// src: PC_PDB_2019 0x142a4cfb0: sRSMDirtColor. One definition, two functions: its dynamic initializer 0x142a4cfb0 and its atexit
// destructor 0x142bb3030.
SettingT<GameSettingCollection> sRSMDirtColor("sRSMDirtColor", "Dirt Color");

// @f4 0x142a4d010  shared/formulas/MenuGamesettings.cpp:393
// src: PC_PDB_2019 0x142a4d010: sRSMEyeColor. One definition, two functions: its dynamic initializer 0x142a4d010 and its atexit
// destructor 0x142bb3070.
SettingT<GameSettingCollection> sRSMEyeColor("sRSMEyeColor", "Eye Color");

// @f4 0x142a4d070  shared/formulas/MenuGamesettings.cpp:425
// src: PC_PDB_2019 0x142a4d070: sRSMEyeDepth. One definition, two functions: its dynamic initializer 0x142a4d070 and its atexit
// destructor 0x142bb30b0.
SettingT<GameSettingCollection> sRSMEyeDepth("sRSMEyeDepth", "Eye Depth");

// @f4 0x142a4d0d0  shared/formulas/MenuGamesettings.cpp:416
// src: PC_PDB_2019 0x142a4d0d0: sRSMEyeHeight. One definition, two functions: its dynamic initializer 0x142a4d0d0 and its atexit
// destructor 0x142bb30f0.
SettingT<GameSettingCollection> sRSMEyeHeight("sRSMEyeHeight", "Eye Height");

// @f4 0x142a4d130  shared/formulas/MenuGamesettings.cpp:431
// src: PC_PDB_2019 0x142a4d130: sRSMEyeSocketLowerColor. One definition, two functions: its dynamic initializer 0x142a4d130 and its atexit
// destructor 0x142bb3130.
SettingT<GameSettingCollection> sRSMEyeSocketLowerColor("sRSMEyeSocketLowerColor", "Eye Tint");

// @f4 0x142a4d190  shared/formulas/MenuGamesettings.cpp:430
// src: PC_PDB_2019 0x142a4d190: sRSMEyeSocketUpperColor. One definition, two functions: its dynamic initializer 0x142a4d190 and its atexit
// destructor 0x142bb3170.
SettingT<GameSettingCollection> sRSMEyeSocketUpperColor("sRSMEyeSocketUpperColor", "Eye Shadow");

// @f4 0x142a4d1f0  shared/formulas/MenuGamesettings.cpp:392
// src: PC_PDB_2019 0x142a4d1f0: sRSMEyeTypes. One definition, two functions: its dynamic initializer 0x142a4d1f0 and its atexit
// destructor 0x142bb31b0.
SettingT<GameSettingCollection> sRSMEyeTypes("sRSMEyeTypes", "Eye Shape");

// @f4 0x142a4d250  shared/formulas/MenuGamesettings.cpp:415
// src: PC_PDB_2019 0x142a4d250: sRSMEyeWidth. One definition, two functions: its dynamic initializer 0x142a4d250 and its atexit
// destructor 0x142bb31f0.
SettingT<GameSettingCollection> sRSMEyeWidth("sRSMEyeWidth", "Eye Width");

// @f4 0x142a4d2b0  shared/formulas/MenuGamesettings.cpp:429
// src: PC_PDB_2019 0x142a4d2b0: sRSMEyelinerColor. One definition, two functions: its dynamic initializer 0x142a4d2b0 and its atexit
// destructor 0x142bb3230.
SettingT<GameSettingCollection> sRSMEyelinerColor("sRSMEyelinerColor", "Eyeliner Color");

// @f4 0x142a4d310  shared/formulas/MenuGamesettings.cpp:445
// src: PC_PDB_2019 0x142a4d310: sRSMEyes. One definition, two functions: its dynamic initializer 0x142a4d310 and its atexit
// destructor 0x142bb3270.
SettingT<GameSettingCollection> sRSMEyes("sRSMEyes", "Eyes");

// @f4 0x142a4d370  shared/formulas/MenuGamesettings.cpp:444
// src: PC_PDB_2019 0x142a4d370: sRSMFace. One definition, two functions: its dynamic initializer 0x142a4d370 and its atexit
// destructor 0x142bb32b0.
SettingT<GameSettingCollection> sRSMFace("sRSMFace", "Face");

// @f4 0x142a4d3d0  shared/formulas/MenuGamesettings.cpp:399
// src: PC_PDB_2019 0x142a4d3d0: sRSMFacialHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d3d0 and its atexit
// destructor 0x142bb32f0.
SettingT<GameSettingCollection> sRSMFacialHairColorPresets("sRSMFacialHairColorPresets", "Facial Hair Color");

// @f4 0x142a4d430  shared/formulas/MenuGamesettings.cpp:398
// src: PC_PDB_2019 0x142a4d430: sRSMFacialHairPresets. One definition, two functions: its dynamic initializer 0x142a4d430 and its atexit
// destructor 0x142bb3330.
SettingT<GameSettingCollection> sRSMFacialHairPresets("sRSMFacialHairPresets", "Facial Hair");

// @f4 0x142a4d490  shared/formulas/MenuGamesettings.cpp:438
// src: PC_PDB_2019 0x142a4d490: sRSMForeheadColor. One definition, two functions: its dynamic initializer 0x142a4d490 and its atexit
// destructor 0x142bb3370.
SettingT<GameSettingCollection> sRSMForeheadColor("sRSMForeheadColor", "Forehead Color");

// @f4 0x142a4d4f0  shared/formulas/MenuGamesettings.cpp:448
// src: PC_PDB_2019 0x142a4d4f0: sRSMHair. One definition, two functions: its dynamic initializer 0x142a4d4f0 and its atexit
// destructor 0x142bb33b0.
SettingT<GameSettingCollection> sRSMHair("sRSMHair", "Hair");

// @f4 0x142a4d550  shared/formulas/MenuGamesettings.cpp:397
// src: PC_PDB_2019 0x142a4d550: sRSMHairColorPresets. One definition, two functions: its dynamic initializer 0x142a4d550 and its atexit
// destructor 0x142bb33f0.
SettingT<GameSettingCollection> sRSMHairColorPresets("sRSMHairColorPresets", "Hair Color");

// @f4 0x142a4d5b0  shared/formulas/MenuGamesettings.cpp:396
// src: PC_PDB_2019 0x142a4d5b0: sRSMHairPresets. One definition, two functions: its dynamic initializer 0x142a4d5b0 and its atexit
// destructor 0x142bb3430.
SettingT<GameSettingCollection> sRSMHairPresets("sRSMHairPresets", "Hair");

// @f4 0x142a4d610  shared/formulas/MenuGamesettings.cpp:443
// src: PC_PDB_2019 0x142a4d610: sRSMHead. One definition, two functions: its dynamic initializer 0x142a4d610 and its atexit
// destructor 0x142bb3470.
SettingT<GameSettingCollection> sRSMHead("sRSMHead", "Head");

// @f4 0x142a4d670  shared/formulas/MenuGamesettings.cpp:389
// src: PC_PDB_2019 0x142a4d670: sRSMHeadPresets. One definition, two functions: its dynamic initializer 0x142a4d670 and its atexit
// destructor 0x142bb34b0.
SettingT<GameSettingCollection> sRSMHeadPresets("sRSMHeadPresets", "Presets");

// @f4 0x142a4d6d0  shared/formulas/MenuGamesettings.cpp:412
// src: PC_PDB_2019 0x142a4d6d0: sRSMJawForward. One definition, two functions: its dynamic initializer 0x142a4d6d0 and its atexit
// destructor 0x142bb34f0.
SettingT<GameSettingCollection> sRSMJawForward("sRSMJawForward", "Jaw Forward");

// @f4 0x142a4d730  shared/formulas/MenuGamesettings.cpp:411
// src: PC_PDB_2019 0x142a4d730: sRSMJawHeight. One definition, two functions: its dynamic initializer 0x142a4d730 and its atexit
// destructor 0x142bb3530.
SettingT<GameSettingCollection> sRSMJawHeight("sRSMJawHeight", "Jaw Height");

// @f4 0x142a4d790  shared/formulas/MenuGamesettings.cpp:410
// src: PC_PDB_2019 0x142a4d790: sRSMJawWidth. One definition, two functions: its dynamic initializer 0x142a4d790 and its atexit
// destructor 0x142bb3570.
SettingT<GameSettingCollection> sRSMJawWidth("sRSMJawWidth", "Jaw Width");

// @f4 0x142a4d7f0  shared/formulas/MenuGamesettings.cpp:433
// src: PC_PDB_2019 0x142a4d7f0: sRSMLaughLines. One definition, two functions: its dynamic initializer 0x142a4d7f0 and its atexit
// destructor 0x142bb35b0.
SettingT<GameSettingCollection> sRSMLaughLines("sRSMLaughLines", "Laugh Lines");

// @f4 0x142a4d850  shared/formulas/MenuGamesettings.cpp:427
// src: PC_PDB_2019 0x142a4d850: sRSMLipColor. One definition, two functions: its dynamic initializer 0x142a4d850 and its atexit
// destructor 0x142bb35f0.
SettingT<GameSettingCollection> sRSMLipColor("sRSMLipColor", "Lip Color");

// @f4 0x142a4d8b0  shared/formulas/MenuGamesettings.cpp:447
// src: PC_PDB_2019 0x142a4d8b0: sRSMMouth. One definition, two functions: its dynamic initializer 0x142a4d8b0 and its atexit
// destructor 0x142bb3630.
SettingT<GameSettingCollection> sRSMMouth("sRSMMouth", "Mouth");

// @f4 0x142a4d910  shared/formulas/MenuGamesettings.cpp:421
// src: PC_PDB_2019 0x142a4d910: sRSMMouthForward. One definition, two functions: its dynamic initializer 0x142a4d910 and its atexit
// destructor 0x142bb3670.
SettingT<GameSettingCollection> sRSMMouthForward("sRSMMouthForward", "Mouth Forward");

// @f4 0x142a4d970  shared/formulas/MenuGamesettings.cpp:420
// src: PC_PDB_2019 0x142a4d970: sRSMMouthHeight. One definition, two functions: its dynamic initializer 0x142a4d970 and its atexit
// destructor 0x142bb36b0.
SettingT<GameSettingCollection> sRSMMouthHeight("sRSMMouthHeight", "Mouth Height");

// @f4 0x142a4d9d0  shared/formulas/MenuGamesettings.cpp:395
// src: PC_PDB_2019 0x142a4d9d0: sRSMMouthTypes. One definition, two functions: its dynamic initializer 0x142a4d9d0 and its atexit
// destructor 0x142bb36f0.
SettingT<GameSettingCollection> sRSMMouthTypes("sRSMMouthTypes", "Mouth Shape");

// @f4 0x142a4da30  shared/formulas/MenuGamesettings.cpp:440
// src: PC_PDB_2019 0x142a4da30: sRSMName. One definition, two functions: its dynamic initializer 0x142a4da30 and its atexit
// destructor 0x142bb3730.
SettingT<GameSettingCollection> sRSMName("sRSMName", "Name");

// @f4 0x142a4da90  shared/formulas/MenuGamesettings.cpp:385
// src: PC_PDB_2019 0x142a4da90: sRSMNameWarning. One definition, two functions: its dynamic initializer 0x142a4da90 and its atexit
// destructor 0x142bb3770.
SettingT<GameSettingCollection> sRSMNameWarning("sRSMNameWarning", "Rename character.");

// @f4 0x142a4daf0  shared/formulas/MenuGamesettings.cpp:437
// src: PC_PDB_2019 0x142a4daf0: sRSMNeckColor. One definition, two functions: its dynamic initializer 0x142a4daf0 and its atexit
// destructor 0x142bb37b0.
SettingT<GameSettingCollection> sRSMNeckColor("sRSMNeckColor", "Neck Color");

// @f4 0x142a4db50  shared/formulas/MenuGamesettings.cpp:435
// src: PC_PDB_2019 0x142a4db50: sRSMNoseColor. One definition, two functions: its dynamic initializer 0x142a4db50 and its atexit
// destructor 0x142bb37f0.
SettingT<GameSettingCollection> sRSMNoseColor("sRSMNoseColor", "Nose Color");

// @f4 0x142a4dbb0  shared/formulas/MenuGamesettings.cpp:409
// src: PC_PDB_2019 0x142a4dbb0: sRSMNoseHeight. One definition, two functions: its dynamic initializer 0x142a4dbb0 and its atexit
// destructor 0x142bb3830.
SettingT<GameSettingCollection> sRSMNoseHeight("sRSMNoseHeight", "Nose Height");

// @f4 0x142a4dc10  shared/formulas/MenuGamesettings.cpp:408
// src: PC_PDB_2019 0x142a4dc10: sRSMNoseLength. One definition, two functions: its dynamic initializer 0x142a4dc10 and its atexit
// destructor 0x142bb3870.
SettingT<GameSettingCollection> sRSMNoseLength("sRSMNoseLength", "Nose Length");

// @f4 0x142a4dc70  shared/formulas/MenuGamesettings.cpp:391
// src: PC_PDB_2019 0x142a4dc70: sRSMNoseTypes. One definition, two functions: its dynamic initializer 0x142a4dc70 and its atexit
// destructor 0x142bb38b0.
SettingT<GameSettingCollection> sRSMNoseTypes("sRSMNoseTypes", "Nose Type");

// @f4 0x142a4dcd0  shared/formulas/MenuGamesettings.cpp:401
// src: PC_PDB_2019 0x142a4dcd0: sRSMPaint. One definition, two functions: its dynamic initializer 0x142a4dcd0 and its atexit
// destructor 0x142bb38f0.
SettingT<GameSettingCollection> sRSMPaint("sRSMPaint", "War Paint");

// @f4 0x142a4dd30  shared/formulas/MenuGamesettings.cpp:402
// src: PC_PDB_2019 0x142a4dd30: sRSMPaintColor. One definition, two functions: its dynamic initializer 0x142a4dd30 and its atexit
// destructor 0x142bb3930.
SettingT<GameSettingCollection> sRSMPaintColor("sRSMPaintColor", "War Paint Color");

// @f4 0x142a4dd90  shared/formulas/MenuGamesettings.cpp:441
// src: PC_PDB_2019 0x142a4dd90: sRSMRace. One definition, two functions: its dynamic initializer 0x142a4dd90 and its atexit
// destructor 0x142bb3970.
SettingT<GameSettingCollection> sRSMRace("sRSMRace", "Race");

// @f4 0x142a4ddf0  shared/formulas/MenuGamesettings.cpp:400
// src: PC_PDB_2019 0x142a4ddf0: sRSMScars. One definition, two functions: its dynamic initializer 0x142a4ddf0 and its atexit
// destructor 0x142bb39b0.
SettingT<GameSettingCollection> sRSMScars("sRSMScars", "Scars");

// @f4 0x142a4de50  shared/formulas/MenuGamesettings.cpp:386
// src: PC_PDB_2019 0x142a4de50: sRSMSex. One definition, two functions: its dynamic initializer 0x142a4de50 and its atexit
// destructor 0x142bb39f0.
SettingT<GameSettingCollection> sRSMSex("sRSMSex", "Sex");

// @f4 0x142a4deb0  shared/formulas/MenuGamesettings.cpp:432
// src: PC_PDB_2019 0x142a4deb0: sRSMSkinColor. One definition, two functions: its dynamic initializer 0x142a4deb0 and its atexit
// destructor 0x142bb3a30.
SettingT<GameSettingCollection> sRSMSkinColor("sRSMSkinColor", "Skin Tone");

// @f4 0x142a4df10  shared/formulas/MenuGamesettings.cpp:390
// src: PC_PDB_2019 0x142a4df10: sRSMTone. One definition, two functions: its dynamic initializer 0x142a4df10 and its atexit
// destructor 0x142bb3a70.
SettingT<GameSettingCollection> sRSMTone("sRSMTone", "Skin Tone");

// @f4 0x142a4df70  shared/formulas/MenuGamesettings.cpp:387
// src: PC_PDB_2019 0x142a4df70: sRSMWeight. One definition, two functions: its dynamic initializer 0x142a4df70 and its atexit
// destructor 0x142bb3ab0.
SettingT<GameSettingCollection> sRSMWeight("sRSMWeight", "Weight");

// @f4 0x142a4dfd0  shared/formulas/MenuGamesettings.cpp:259
// src: PC_PDB_2019 0x142a4dfd0: sRadSoundTierThresholds. One definition, two functions: its dynamic initializer 0x142a4dfd0 and its atexit
// destructor 0x142bb3af0.
SettingT<GameSettingCollection> sRadSoundTierThresholds("sRadSoundTierThresholds", "1,5,10,17,25,35");

// @f4 0x142a4e030  shared/formulas/MenuGamesettings.cpp:802
// src: PC_PDB_2019 0x142a4e030: sRadioSignalLost. One definition, two functions: its dynamic initializer 0x142a4e030 and its atexit
// destructor 0x142bb3b30.
SettingT<GameSettingCollection> sRadioSignalLost("sRadioSignalLost", "%s signal lost.");

// @f4 0x142a4e090  shared/formulas/MenuGamesettings.cpp:804
// src: PC_PDB_2019 0x142a4e090: sRadioStationDefaultName. One definition, two functions: its dynamic initializer 0x142a4e090 and its atexit
// destructor 0x142bb3b70.
SettingT<GameSettingCollection> sRadioStationDefaultName("sRadioStationDefaultName", "Radio");

// @f4 0x142a4e0f0  shared/formulas/MenuGamesettings.cpp:803
// src: PC_PDB_2019 0x142a4e0f0: sRadioStationDiscovered. One definition, two functions: its dynamic initializer 0x142a4e0f0 and its atexit
// destructor 0x142bb3bb0.
SettingT<GameSettingCollection> sRadioStationDiscovered("sRadioStationDiscovered", "%s signal found.");

// @f4 0x142a4e150  shared/formulas/MenuGamesettings.cpp:739
// src: PC_PDB_2019 0x142a4e150: sRangeText. One definition, two functions: its dynamic initializer 0x142a4e150 and its atexit
// destructor 0x142bb3bf0.
SettingT<GameSettingCollection> sRangeText("sRangeText", "Range");

// @f4 0x142a4e1b0  shared/formulas/MenuGamesettings.cpp:371
// src: PC_PDB_2019 0x142a4e1b0: sRanksText. One definition, two functions: its dynamic initializer 0x142a4e1b0 and its atexit
// destructor 0x142bb3c30.
SettingT<GameSettingCollection> sRanksText("sRanksText", "Ranks");

// @f4 0x142a4e210  shared/formulas/MenuGamesettings.cpp:213
// src: PC_PDB_2019 0x142a4e210: sRead. One definition, two functions: its dynamic initializer 0x142a4e210 and its atexit
// destructor 0x142bb3c70.
SettingT<GameSettingCollection> sRead("sRead", "Read");

// @f4 0x142a4e270  shared/formulas/MenuGamesettings.cpp:106
// src: PC_PDB_2019 0x142a4e270: sRemoteActivation. One definition, two functions: its dynamic initializer 0x142a4e270 and its atexit
// destructor 0x142bb3cb0.
SettingT<GameSettingCollection> sRemoteActivation("sRemoteActivation", "This object is activated from somewhere else.");

// @f4 0x142a4e2d0  shared/formulas/MenuGamesettings.cpp:970
// src: PC_PDB_2019 0x142a4e2d0: sRemove. One definition, two functions: its dynamic initializer 0x142a4e2d0 and its atexit
// destructor 0x142bb3cf0.
SettingT<GameSettingCollection> sRemove("sRemove", "Remove");

// @f4 0x142a4e330  shared/formulas/MenuGamesettings.cpp:831
// src: PC_PDB_2019 0x142a4e330: sRemoveCrimeGold. One definition, two functions: its dynamic initializer 0x142a4e330 and its atexit
// destructor 0x142bb3d30.
SettingT<GameSettingCollection> sRemoveCrimeGold("sRemoveCrimeGold", "crimegold removed from");

// @f4 0x142a4e390  shared/formulas/MenuGamesettings.cpp:88
// src: PC_PDB_2019 0x142a4e390: sRemoveItemfromInventory. One definition, two functions: its dynamic initializer 0x142a4e390 and its atexit
// destructor 0x142bb3d70.
SettingT<GameSettingCollection> sRemoveItemfromInventory("sRemoveItemfromInventory", "Removed");

// @f4 0x142a4e3f0  shared/formulas/MenuGamesettings.cpp:947
// src: PC_PDB_2019 0x142a4e3f0: sRenameItem. One definition, two functions: its dynamic initializer 0x142a4e3f0 and its atexit
// destructor 0x142bb3db0.
SettingT<GameSettingCollection> sRenameItem("sRenameItem", "Rename Item");

// @f4 0x142a4e450  shared/formulas/MenuGamesettings.cpp:490
// src: PC_PDB_2019 0x142a4e450: sRepair. One definition, two functions: its dynamic initializer 0x142a4e450 and its atexit
// destructor 0x142bb3df0.
SettingT<GameSettingCollection> sRepair("sRepair", "REPAIR");

// @f4 0x142a4e4b0  shared/formulas/MenuGamesettings.cpp:495
// src: PC_PDB_2019 0x142a4e4b0: sRepairAllItems. One definition, two functions: its dynamic initializer 0x142a4e4b0 and its atexit
// destructor 0x142bb3e30.
SettingT<GameSettingCollection> sRepairAllItems("sRepairAllItems", "Repair All (%d)");

// @f4 0x142a4e510  shared/formulas/MenuGamesettings.cpp:493
// src: PC_PDB_2019 0x142a4e510: sRepairCost. One definition, two functions: its dynamic initializer 0x142a4e510 and its atexit
// destructor 0x142bb3e70.
SettingT<GameSettingCollection> sRepairCost("sRepairCost", "Cost: %d caps");

// @f4 0x142a4e570  shared/formulas/MenuGamesettings.cpp:494
// src: PC_PDB_2019 0x142a4e570: sRepairItem. One definition, two functions: its dynamic initializer 0x142a4e570 and its atexit
// destructor 0x142bb3eb0.
SettingT<GameSettingCollection> sRepairItem("sRepairItem", "Repair");

// @f4 0x142a4e5d0  shared/formulas/MenuGamesettings.cpp:491
// src: PC_PDB_2019 0x142a4e5d0: sRepairServicesTitle. One definition, two functions: its dynamic initializer 0x142a4e5d0 and its atexit
// destructor 0x142bb3ef0.
SettingT<GameSettingCollection> sRepairServicesTitle("sRepairServicesTitle", "Repair Services");

// @f4 0x142a4e630  shared/formulas/MenuGamesettings.cpp:492
// src: PC_PDB_2019 0x142a4e630: sRepairSkill. One definition, two functions: its dynamic initializer 0x142a4e630 and its atexit
// destructor 0x142bb3f30.
SettingT<GameSettingCollection> sRepairSkill("sRepairSkill", "Repair Skill");

// @f4 0x142a4e690  shared/formulas/MenuGamesettings.cpp:498
// src: PC_PDB_2019 0x142a4e690: sRepairSkillTooLow. One definition, two functions: its dynamic initializer 0x142a4e690 and its atexit
// destructor 0x142bb3f70.
SettingT<GameSettingCollection> sRepairSkillTooLow("sRepairSkillTooLow", "%d%s REPAIR SKILL NEEDED");

// @f4 0x142a4e6f0  shared/formulas/MenuGamesettings.cpp:893
// src: PC_PDB_2019 0x142a4e6f0: sRequiredComponents. One definition, two functions: its dynamic initializer 0x142a4e6f0 and its atexit
// destructor 0x142bb3fb0.
SettingT<GameSettingCollection> sRequiredComponents("sRequiredComponents", "Required Components");

// @f4 0x142a4e750  shared/formulas/MenuGamesettings.cpp:845
// src: PC_PDB_2019 0x142a4e750: sRequirements. One definition, two functions: its dynamic initializer 0x142a4e750 and its atexit
// destructor 0x142bb3ff0.
SettingT<GameSettingCollection> sRequirements("sRequirements", "Requirements");

// @f4 0x142a4e7b0  shared/formulas/MenuGamesettings.cpp:369
// src: PC_PDB_2019 0x142a4e7b0: sRequirementsNone. One definition, two functions: its dynamic initializer 0x142a4e7b0 and its atexit
// destructor 0x142bb4030.
SettingT<GameSettingCollection> sRequirementsNone("sRequirementsNone", "none");

// @f4 0x142a4e810  shared/formulas/MenuGamesettings.cpp:368
// src: PC_PDB_2019 0x142a4e810: sRequirementsText. One definition, two functions: its dynamic initializer 0x142a4e810 and its atexit
// destructor 0x142bb4070.
SettingT<GameSettingCollection> sRequirementsText("sRequirementsText", "Requires: ");

// @f4 0x142a4e870  shared/formulas/MenuGamesettings.cpp:707
// src: PC_PDB_2019 0x142a4e870: sRestartBecauseContentRemoved. One definition, two functions: its dynamic initializer 0x142a4e870 and its atexit
// destructor 0x142bb40b0.
SettingT<GameSettingCollection> sRestartBecauseContentRemoved("sRestartBecauseContentRemoved", "The game must restart now because downloaded content has been removed.");

// @f4 0x142a4e8d0  shared/formulas/MenuGamesettings.cpp:708
// src: PC_PDB_2019 0x142a4e8d0: sRestartSignedOut. One definition, two functions: its dynamic initializer 0x142a4e8d0 and its atexit
// destructor 0x142bb40f0.
SettingT<GameSettingCollection> sRestartSignedOut("sRestartSignedOut", "You have signed out of your profile and will now be returned to the main menu.");

// @f4 0x142a4e930  shared/formulas/MenuGamesettings.cpp:702
// src: PC_PDB_2019 0x142a4e930: sRestartToUseNewContent. One definition, two functions: its dynamic initializer 0x142a4e930 and its atexit
// destructor 0x142bb4130.
SettingT<GameSettingCollection> sRestartToUseNewContent("sRestartToUseNewContent", "New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.");

// @f4 0x142a4e990  shared/formulas/MenuGamesettings.cpp:706
// src: PC_PDB_2019 0x142a4e990: sRestartToUseProfileContent. One definition, two functions: its dynamic initializer 0x142a4e990 and its atexit
// destructor 0x142bb4170.
SettingT<GameSettingCollection> sRestartToUseProfileContent("sRestartToUseProfileContent", "In order to use the downloaded content associated with this profile, you will need to restart.");

// @f4 0x142a4e9f0  shared/formulas/MenuGamesettings.cpp:176
// src: PC_PDB_2019 0x142a4e9f0: sRestoration. One definition, two functions: its dynamic initializer 0x142a4e9f0 and its atexit
// destructor 0x142bb41b0.
SettingT<GameSettingCollection> sRestoration("sRestoration", "RESTORATION");

// @f4 0x142a4ea50  shared/formulas/MenuGamesettings.cpp:83
// src: PC_PDB_2019 0x142a4ea50: sReturn. One definition, two functions: its dynamic initializer 0x142a4ea50 and its atexit
// destructor 0x142bb41f0.
SettingT<GameSettingCollection> sReturn("sReturn", "Return");

// @f4 0x142a4eab0  shared/formulas/MenuGamesettings.cpp:818
// src: PC_PDB_2019 0x142a4eab0: sRewardXP. One definition, two functions: its dynamic initializer 0x142a4eab0 and its atexit
// destructor 0x142bb4230.
SettingT<GameSettingCollection> sRewardXP("sRewardXP", "Experience Points Earned");

// @f4 0x142a4eb10  shared/formulas/MenuGamesettings.cpp:819
// src: PC_PDB_2019 0x142a4eb10: sRewardXPIcon. One definition, two functions: its dynamic initializer 0x142a4eb10 and its atexit
// destructor 0x142bb4270.
SettingT<GameSettingCollection> sRewardXPIcon("sRewardXPIcon", "Interface\\Shared\\Messages\\glow_XP_Gain.dds");

// @f4 0x142a4eb70  shared/formulas/MenuGamesettings.cpp:221
// src: PC_PDB_2019 0x142a4eb70: sRide. One definition, two functions: its dynamic initializer 0x142a4eb70 and its atexit
// destructor 0x142bb42b0.
SettingT<GameSettingCollection> sRide("sRide", "Ride");

// @f4 0x142a4ebd0  shared/formulas/MenuGamesettings.cpp:699
// src: PC_PDB_2019 0x142a4ebd0: sSaveFailed. One definition, two functions: its dynamic initializer 0x142a4ebd0 and its atexit
// destructor 0x142bb42f0.
SettingT<GameSettingCollection> sSaveFailed("sSaveFailed", "Save failed.");

// @f4 0x142a4ec30  shared/formulas/MenuGamesettings.cpp:657
// src: PC_PDB_2019 0x142a4ec30: sSaveGameContentIsMissing. One definition, two functions: its dynamic initializer 0x142a4ec30 and its atexit
// destructor 0x142bb4330.
SettingT<GameSettingCollection> sSaveGameContentIsMissing("sSaveGameContentIsMissing", "This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?");

// @f4 0x142a4ec90  shared/formulas/MenuGamesettings.cpp:679
// src: PC_PDB_2019 0x142a4ec90: sSaveGameCorrupt. One definition, two functions: its dynamic initializer 0x142a4ec90 and its atexit
// destructor 0x142bb4370.
SettingT<GameSettingCollection> sSaveGameCorrupt("sSaveGameCorrupt", "SAVE CORRUPT");

// @f4 0x142a4ecf0  shared/formulas/MenuGamesettings.cpp:682
// src: PC_PDB_2019 0x142a4ecf0: sSaveGameCorruptMenuMessage. One definition, two functions: its dynamic initializer 0x142a4ecf0 and its atexit
// destructor 0x142bb43b0.
SettingT<GameSettingCollection> sSaveGameCorruptMenuMessage("sSaveGameCorruptMenuMessage", "The save game is corrupt and cannot be loaded.");

// @f4 0x142a4ed50  shared/formulas/MenuGamesettings.cpp:678
// src: PC_PDB_2019 0x142a4ed50: sSaveGameIsCorrupt. One definition, two functions: its dynamic initializer 0x142a4ed50 and its atexit
// destructor 0x142bb43f0.
SettingT<GameSettingCollection> sSaveGameIsCorrupt("sSaveGameIsCorrupt", "The save game is corrupt.  Returning to game.");

// @f4 0x142a4edb0  shared/formulas/MenuGamesettings.cpp:681
// src: PC_PDB_2019 0x142a4edb0: sSaveGameNoLongerAvailable. One definition, two functions: its dynamic initializer 0x142a4edb0 and its atexit
// destructor 0x142bb4430.
SettingT<GameSettingCollection> sSaveGameNoLongerAvailable("sSaveGameNoLongerAvailable", "The save game is no longer available.  Returning to game.");

// @f4 0x142a4ee10  shared/formulas/MenuGamesettings.cpp:677
// src: PC_PDB_2019 0x142a4ee10: sSaveGameNoMasterFilesFound. One definition, two functions: its dynamic initializer 0x142a4ee10 and its atexit
// destructor 0x142bb4470.
SettingT<GameSettingCollection> sSaveGameNoMasterFilesFound("sSaveGameNoMasterFilesFound", "None of the master files used in this save game are loaded.  Returning to game.");

// @f4 0x142a4ee70  shared/formulas/MenuGamesettings.cpp:680
// src: PC_PDB_2019 0x142a4ee70: sSaveGameOldVersion. One definition, two functions: its dynamic initializer 0x142a4ee70 and its atexit
// destructor 0x142bb44b0.
SettingT<GameSettingCollection> sSaveGameOldVersion("sSaveGameOldVersion", "SAVE OBSOLETE");

// @f4 0x142a4eed0  shared/formulas/MenuGamesettings.cpp:658
// src: PC_PDB_2019 0x142a4eed0: sSaveNotAvailable. One definition, two functions: its dynamic initializer 0x142a4eed0 and its atexit
// destructor 0x142bb44f0.
SettingT<GameSettingCollection> sSaveNotAvailable("sSaveNotAvailable", "No valid save game found.");

// @f4 0x142a4ef30  shared/formulas/MenuGamesettings.cpp:683
// src: PC_PDB_2019 0x142a4ef30: sSaveOverSaveGame. One definition, two functions: its dynamic initializer 0x142a4ef30 and its atexit
// destructor 0x142bb4530.
SettingT<GameSettingCollection> sSaveOverSaveGame("sSaveOverSaveGame", "Are you sure you want to overwrite this save game?");

// @f4 0x142a4ef90  shared/formulas/MenuGamesettings.cpp:698
// src: PC_PDB_2019 0x142a4ef90: sSaveSuccessful. One definition, two functions: its dynamic initializer 0x142a4ef90 and its atexit
// destructor 0x142bb4570.
SettingT<GameSettingCollection> sSaveSuccessful("sSaveSuccessful", "Save successful.");

// @f4 0x142a4eff0  shared/formulas/MenuGamesettings.cpp:791
// src: PC_PDB_2019 0x142a4eff0: sSceneBlockingActorActivation. One definition, two functions: its dynamic initializer 0x142a4eff0 and its atexit
// destructor 0x142bb45b0.
SettingT<GameSettingCollection> sSceneBlockingActorActivation("sSceneBlockingActorActivation", "This person is in a conversation.");

// @f4 0x142a4f050  shared/formulas/MenuGamesettings.cpp:1120
// src: PC_PDB_2019 0x142a4f050: sScrapItem. One definition, two functions: its dynamic initializer 0x142a4f050 and its atexit
// destructor 0x142bb45f0.
SettingT<GameSettingCollection> sScrapItem("sScrapItem", "Scrap item?");

// @f4 0x142a4f0b0  shared/formulas/MenuGamesettings.cpp:90
// src: PC_PDB_2019 0x142a4f0b0: sScrollEquipped. One definition, two functions: its dynamic initializer 0x142a4f0b0 and its atexit
// destructor 0x142bb4630.
SettingT<GameSettingCollection> sScrollEquipped("sScrollEquipped", " equipped.");

// @f4 0x142a4f110  shared/formulas/MenuGamesettings.cpp:166
// src: PC_PDB_2019 0x142a4f110: sScrolls. One definition, two functions: its dynamic initializer 0x142a4f110 and its atexit
// destructor 0x142bb4670.
SettingT<GameSettingCollection> sScrolls("sScrolls", "SCROLLS");

// @f4 0x142a4f170  shared/formulas/MenuGamesettings.cpp:220
// src: PC_PDB_2019 0x142a4f170: sSearch. One definition, two functions: its dynamic initializer 0x142a4f170 and its atexit
// destructor 0x142bb46b0.
SettingT<GameSettingCollection> sSearch("sSearch", "Search");

// @f4 0x142a4f1d0  shared/formulas/MenuGamesettings.cpp:151
// src: PC_PDB_2019 0x142a4f1d0: sSelect. One definition, two functions: its dynamic initializer 0x142a4f1d0 and its atexit
// destructor 0x142bb46f0.
SettingT<GameSettingCollection> sSelect("sSelect", "Select");

// @f4 0x142a4f230  shared/formulas/MenuGamesettings.cpp:1130
// src: PC_PDB_2019 0x142a4f230: sSelectBotToMod. One definition, two functions: its dynamic initializer 0x142a4f230 and its atexit
// destructor 0x142bb4730.
SettingT<GameSettingCollection> sSelectBotToMod("sSelectBotToMod", "Select Bot:");

// @f4 0x142a4f290  shared/formulas/MenuGamesettings.cpp:489
// src: PC_PDB_2019 0x142a4f290: sSelectItemToRepair. One definition, two functions: its dynamic initializer 0x142a4f290 and its atexit
// destructor 0x142bb4770.
SettingT<GameSettingCollection> sSelectItemToRepair("sSelectItemToRepair", "CHOOSE ITEM TO REPAIR WITH");

// @f4 0x142a4f2f0  shared/formulas/MenuGamesettings.cpp:740
// src: PC_PDB_2019 0x142a4f2f0: sSelfRange. One definition, two functions: its dynamic initializer 0x142a4f2f0 and its atexit
// destructor 0x142bb47b0.
SettingT<GameSettingCollection> sSelfRange("sSelfRange", "Self");

// @f4 0x142a4f350  shared/formulas/MenuGamesettings.cpp:523
// src: PC_PDB_2019 0x142a4f350: sServeSentenceQuestion. One definition, two functions: its dynamic initializer 0x142a4f350 and its atexit
// destructor 0x142bb47f0.
SettingT<GameSettingCollection> sServeSentenceQuestion("sServeSentenceQuestion", "Do you want to serve your time in jail?");

// @f4 0x142a4f3b0  shared/formulas/MenuGamesettings.cpp:761
// src: PC_PDB_2019 0x142a4f3b0: sServeTimeQuestion. One definition, two functions: its dynamic initializer 0x142a4f3b0 and its atexit
// destructor 0x142bb4830.
SettingT<GameSettingCollection> sServeTimeQuestion("sServeTimeQuestion", "Do you just want to serve your time?");

// @f4 0x142a4f410  shared/formulas/MenuGamesettings.cpp:42
// src: PC_PDB_2019 0x142a4f410: sSexFemale. One definition, two functions: its dynamic initializer 0x142a4f410 and its atexit
// destructor 0x142bb4870.
SettingT<GameSettingCollection> sSexFemale("sSexFemale", "female");

// @f4 0x142a4f470  shared/formulas/MenuGamesettings.cpp:49
// src: PC_PDB_2019 0x142a4f470: sSexFemalePossessive. One definition, two functions: its dynamic initializer 0x142a4f470 and its atexit
// destructor 0x142bb48b0.
SettingT<GameSettingCollection> sSexFemalePossessive("sSexFemalePossessive", "her");

// @f4 0x142a4f4d0  shared/formulas/MenuGamesettings.cpp:56
// src: PC_PDB_2019 0x142a4f4d0: sSexFemalePronoun. One definition, two functions: its dynamic initializer 0x142a4f4d0 and its atexit
// destructor 0x142bb48f0.
SettingT<GameSettingCollection> sSexFemalePronoun("sSexFemalePronoun", "she");

// @f4 0x142a4f530  shared/formulas/MenuGamesettings.cpp:41
// src: PC_PDB_2019 0x142a4f530: sSexMale. One definition, two functions: its dynamic initializer 0x142a4f530 and its atexit
// destructor 0x142bb4930.
SettingT<GameSettingCollection> sSexMale("sSexMale", "male");

// @f4 0x142a4f590  shared/formulas/MenuGamesettings.cpp:48
// src: PC_PDB_2019 0x142a4f590: sSexMalePossessive. One definition, two functions: its dynamic initializer 0x142a4f590 and its atexit
// destructor 0x142bb4970.
SettingT<GameSettingCollection> sSexMalePossessive("sSexMalePossessive", "his");

// @f4 0x142a4f5f0  shared/formulas/MenuGamesettings.cpp:55
// src: PC_PDB_2019 0x142a4f5f0: sSexMalePronoun. One definition, two functions: its dynamic initializer 0x142a4f5f0 and its atexit
// destructor 0x142bb49b0.
SettingT<GameSettingCollection> sSexMalePronoun("sSexMalePronoun", "he");

// @f4 0x142a4f650  shared/formulas/MenuGamesettings.cpp:536
// src: PC_PDB_2019 0x142a4f650: sShoutAdded. One definition, two functions: its dynamic initializer 0x142a4f650 and its atexit
// destructor 0x142bb49f0.
SettingT<GameSettingCollection> sShoutAdded("sShoutAdded", "Word of Power Learned");

// @f4 0x142a4f6b0  shared/formulas/MenuGamesettings.cpp:178
// src: PC_PDB_2019 0x142a4f6b0: sShouts. One definition, two functions: its dynamic initializer 0x142a4f6b0 and its atexit
// destructor 0x142bb4a30.
SettingT<GameSettingCollection> sShouts("sShouts", "SHOUTS");

// @f4 0x142a4f710  shared/formulas/MenuGamesettings.cpp:218
// src: PC_PDB_2019 0x142a4f710: sSit. One definition, two functions: its dynamic initializer 0x142a4f710 and its atexit
// destructor 0x142bb4a70.
SettingT<GameSettingCollection> sSit("sSit", "Sit");

// @f4 0x142a4f770  shared/formulas/MenuGamesettings.cpp:367
// src: PC_PDB_2019 0x142a4f770: sSkillIncreased. One definition, two functions: its dynamic initializer 0x142a4f770 and its atexit
// destructor 0x142bb4ab0.
SettingT<GameSettingCollection> sSkillIncreased("sSkillIncreased", "%s Increased to %i");

// @f4 0x142a4f7d0  shared/formulas/MenuGamesettings.cpp:77
// src: PC_PDB_2019 0x142a4f7d0: sSmall. One definition, two functions: its dynamic initializer 0x142a4f7d0 and its atexit
// destructor 0x142bb4af0.
SettingT<GameSettingCollection> sSmall("sSmall", "Small");

// @f4 0x142a4f830  shared/formulas/MenuGamesettings.cpp:932
// src: PC_PDB_2019 0x142a4f830: sSmithingConfirm. One definition, two functions: its dynamic initializer 0x142a4f830 and its atexit
// destructor 0x142bb4b30.
SettingT<GameSettingCollection> sSmithingConfirm("sSmithingConfirm", "Do you want to improve this item?");

// @f4 0x142a4f890  shared/formulas/MenuGamesettings.cpp:926
// src: PC_PDB_2019 0x142a4f890: sSmithingMenuDescription. One definition, two functions: its dynamic initializer 0x142a4f890 and its atexit
// destructor 0x142bb4b70.
SettingT<GameSettingCollection> sSmithingMenuDescription("sSmithingMenuDescription", "Choose an item to improve");

// @f4 0x142a4f8f0  shared/formulas/MenuGamesettings.cpp:730
// src: PC_PDB_2019 0x142a4f8f0: sSneakAttack. One definition, two functions: its dynamic initializer 0x142a4f8f0 and its atexit
// destructor 0x142bb4bb0.
SettingT<GameSettingCollection> sSneakAttack("sSneakAttack", "Sneak Attack on");

// @f4 0x142a4f950  shared/formulas/MenuGamesettings.cpp:287
// src: PC_PDB_2019 0x142a4f950: sSneakCaution. One definition, two functions: its dynamic initializer 0x142a4f950 and its atexit
// destructor 0x142bb4bf0.
SettingT<GameSettingCollection> sSneakCaution("sSneakCaution", "CAUTION");

// @f4 0x142a4f9b0  shared/formulas/MenuGamesettings.cpp:288
// src: PC_PDB_2019 0x142a4f9b0: sSneakDanger. One definition, two functions: its dynamic initializer 0x142a4f9b0 and its atexit
// destructor 0x142bb4c30.
SettingT<GameSettingCollection> sSneakDanger("sSneakDanger", "DANGER");

// @f4 0x142a4fa10  shared/formulas/MenuGamesettings.cpp:286
// src: PC_PDB_2019 0x142a4fa10: sSneakDetected. One definition, two functions: its dynamic initializer 0x142a4fa10 and its atexit
// destructor 0x142bb4c70.
SettingT<GameSettingCollection> sSneakDetected("sSneakDetected", "DETECTED");

// @f4 0x142a4fa70  shared/formulas/MenuGamesettings.cpp:285
// src: PC_PDB_2019 0x142a4fa70: sSneakHidden. One definition, two functions: its dynamic initializer 0x142a4fa70 and its atexit
// destructor 0x142bb4cb0.
SettingT<GameSettingCollection> sSneakHidden("sSneakHidden", "HIDDEN");

// @f4 0x142a4fad0  shared/formulas/MenuGamesettings.cpp:144
// src: PC_PDB_2019 0x142a4fad0: sSortMethod. One definition, two functions: its dynamic initializer 0x142a4fad0 and its atexit
// destructor 0x142bb4cf0.
SettingT<GameSettingCollection> sSortMethod("sSortMethod", "Sort");

// @f4 0x142a4fb30  shared/formulas/MenuGamesettings.cpp:753
// src: PC_PDB_2019 0x142a4fb30: sSoulCaptured. One definition, two functions: its dynamic initializer 0x142a4fb30 and its atexit
// destructor 0x142bb4d30.
SettingT<GameSettingCollection> sSoulCaptured("sSoulCaptured", "You have captured a soul!");

// @f4 0x142a4fb90  shared/formulas/MenuGamesettings.cpp:943
// src: PC_PDB_2019 0x142a4fb90: sSoulGem. One definition, two functions: its dynamic initializer 0x142a4fb90 and its atexit
// destructor 0x142bb4d70.
SettingT<GameSettingCollection> sSoulGem("sSoulGem", "Soul Gem");

// @f4 0x142a4fbf0  shared/formulas/MenuGamesettings.cpp:752
// src: PC_PDB_2019 0x142a4fbf0: sSoulGemTooSmall. One definition, two functions: its dynamic initializer 0x142a4fbf0 and its atexit
// destructor 0x142bb4db0.
SettingT<GameSettingCollection> sSoulGemTooSmall("sSoulGemTooSmall", "There is no Soul Gem large enough to capture the soul.");

// @f4 0x142a4fc50  shared/formulas/MenuGamesettings.cpp:937
// src: PC_PDB_2019 0x142a4fc50: sSoulGems. One definition, two functions: its dynamic initializer 0x142a4fc50 and its atexit
// destructor 0x142bb4df0.
SettingT<GameSettingCollection> sSoulGems("sSoulGems", "SOUL GEMS");

// @f4 0x142a4fcb0  shared/formulas/MenuGamesettings.cpp:65
// src: PC_PDB_2019 0x142a4fcb0: sSpace. One definition, two functions: its dynamic initializer 0x142a4fcb0 and its atexit
// destructor 0x142bb4e30.
SettingT<GameSettingCollection> sSpace("sSpace", " ");

// @f4 0x142a4fd10  shared/formulas/MenuGamesettings.cpp:197
// src: PC_PDB_2019 0x142a4fd10: sSpeechChallengeFailed. One definition, two functions: its dynamic initializer 0x142a4fd10 and its atexit
// destructor 0x142bb4e70.
SettingT<GameSettingCollection> sSpeechChallengeFailed("sSpeechChallengeFailed", "Persuasion Attempt Failed");

// @f4 0x142a4fd70  shared/formulas/MenuGamesettings.cpp:537
// src: PC_PDB_2019 0x142a4fd70: sSpellAdded. One definition, two functions: its dynamic initializer 0x142a4fd70 and its atexit
// destructor 0x142bb4eb0.
SettingT<GameSettingCollection> sSpellAdded("sSpellAdded", "New Spell Learned");

// @f4 0x142a4fdd0  shared/formulas/MenuGamesettings.cpp:337
// src: PC_PDB_2019 0x142a4fdd0: sStatsPlayerAP. One definition, two functions: its dynamic initializer 0x142a4fdd0 and its atexit
// destructor 0x142bb4ef0.
SettingT<GameSettingCollection> sStatsPlayerAP("sStatsPlayerAP", "AP");

// @f4 0x142a4fe30  shared/formulas/MenuGamesettings.cpp:336
// src: PC_PDB_2019 0x142a4fe30: sStatsPlayerHealth. One definition, two functions: its dynamic initializer 0x142a4fe30 and its atexit
// destructor 0x142bb4f30.
SettingT<GameSettingCollection> sStatsPlayerHealth("sStatsPlayerHealth", "HP");

// @f4 0x142a4fe90  shared/formulas/MenuGamesettings.cpp:338
// src: PC_PDB_2019 0x142a4fe90: sStatsPlayerLevel. One definition, two functions: its dynamic initializer 0x142a4fe90 and its atexit
// destructor 0x142bb4f70.
SettingT<GameSettingCollection> sStatsPlayerLevel("sStatsPlayerLevel", "Level");

// @f4 0x142a4fef0  shared/formulas/MenuGamesettings.cpp:339
// src: PC_PDB_2019 0x142a4fef0: sStatsPlayerXP. One definition, two functions: its dynamic initializer 0x142a4fef0 and its atexit
// destructor 0x142bb4fb0.
SettingT<GameSettingCollection> sStatsPlayerXP("sStatsPlayerXP", "XP");

// @f4 0x142a4ff50  shared/formulas/MenuGamesettings.cpp:769
// src: PC_PDB_2019 0x142a4ff50: sSteal. One definition, two functions: its dynamic initializer 0x142a4ff50 and its atexit
// destructor 0x142bb4ff0.
SettingT<GameSettingCollection> sSteal("sSteal", "Steal");

// @f4 0x142a4ffb0  shared/formulas/MenuGamesettings.cpp:833
// src: PC_PDB_2019 0x142a4ffb0: sStealAttack. One definition, two functions: its dynamic initializer 0x142a4ffb0 and its atexit
// destructor 0x142bb5030.
SettingT<GameSettingCollection> sStealAttack("sStealAttack", "You've been caught stealing. The owner is now hostile.");

// @f4 0x142a50010  shared/formulas/MenuGamesettings.cpp:225
// src: PC_PDB_2019 0x142a50010: sStealFrom. One definition, two functions: its dynamic initializer 0x142a50010 and its atexit
// destructor 0x142bb5070.
SettingT<GameSettingCollection> sStealFrom("sStealFrom", "Steal from");

// @f4 0x142a50070  shared/formulas/MenuGamesettings.cpp:764
// src: PC_PDB_2019 0x142a50070: sStealHorse. One definition, two functions: its dynamic initializer 0x142a50070 and its atexit
// destructor 0x142bb50b0.
SettingT<GameSettingCollection> sStealHorse("sStealHorse", "Do you want to steal this horse?");

// @f4 0x142a500d0  shared/formulas/MenuGamesettings.cpp:832
// src: PC_PDB_2019 0x142a500d0: sStealTakeBack. One definition, two functions: its dynamic initializer 0x142a500d0 and its atexit
// destructor 0x142bb50f0.
SettingT<GameSettingCollection> sStealTakeBack("sStealTakeBack", "You've been caught stealing. The owner will try to take the item back.");

// @f4 0x142a50130  shared/formulas/MenuGamesettings.cpp:912
// src: PC_PDB_2019 0x142a50130: sSteel. One definition, two functions: its dynamic initializer 0x142a50130 and its atexit
// destructor 0x142bb5130.
SettingT<GameSettingCollection> sSteel("sSteel", "STEEL");

// @f4 0x142a50190  shared/formulas/MenuGamesettings.cpp:641
// src: PC_PDB_2019 0x142a50190: sStopTape. One definition, two functions: its dynamic initializer 0x142a50190 and its atexit
// destructor 0x142bb5170.
SettingT<GameSettingCollection> sStopTape("sStopTape", "Stop Tape");

// @f4 0x142a501f0  shared/formulas/MenuGamesettings.cpp:914
// src: PC_PDB_2019 0x142a501f0: sStudded. One definition, two functions: its dynamic initializer 0x142a501f0 and its atexit
// destructor 0x142bb51b0.
SettingT<GameSettingCollection> sStudded("sStudded", "STUDDED");

// @f4 0x142a50250  shared/formulas/MenuGamesettings.cpp:728
// src: PC_PDB_2019 0x142a50250: sSuccessfulSneakAttackEnd. One definition, two functions: its dynamic initializer 0x142a50250 and its atexit
// destructor 0x142bb51f0.
SettingT<GameSettingCollection> sSuccessfulSneakAttackEnd("sSuccessfulSneakAttackEnd", "X damage!");

// @f4 0x142a502b0  shared/formulas/MenuGamesettings.cpp:727
// src: PC_PDB_2019 0x142a502b0: sSuccessfulSneakAttackMain. One definition, two functions: its dynamic initializer 0x142a502b0 and its atexit
// destructor 0x142bb5230.
SettingT<GameSettingCollection> sSuccessfulSneakAttackMain("sSuccessfulSneakAttackMain", "Sneak attack for ");

// @f4 0x142a50310  shared/formulas/MenuGamesettings.cpp:532
// src: PC_PDB_2019 0x142a50310: sSurvivalString. One definition, two functions: its dynamic initializer 0x142a50310 and its atexit
// destructor 0x142bb5270.
SettingT<GameSettingCollection> sSurvivalString("sSurvivalString", "Survival");

// @f4 0x142a50370  shared/formulas/MenuGamesettings.cpp:215
// src: PC_PDB_2019 0x142a50370: sTake. One definition, two functions: its dynamic initializer 0x142a50370 and its atexit
// destructor 0x142bb52b0.
SettingT<GameSettingCollection> sTake("sTake", "Take");

// @f4 0x142a503d0  shared/formulas/MenuGamesettings.cpp:150
// src: PC_PDB_2019 0x142a503d0: sTakeAll. One definition, two functions: its dynamic initializer 0x142a503d0 and its atexit
// destructor 0x142bb52f0.
SettingT<GameSettingCollection> sTakeAll("sTakeAll", "Take All");

// @f4 0x142a50430  shared/formulas/MenuGamesettings.cpp:219
// src: PC_PDB_2019 0x142a50430: sTalk. One definition, two functions: its dynamic initializer 0x142a50430 and its atexit
// destructor 0x142bb5330.
SettingT<GameSettingCollection> sTalk("sTalk", "Talk");

// @f4 0x142a50490  shared/formulas/MenuGamesettings.cpp:741
// src: PC_PDB_2019 0x142a50490: sTargetRange. One definition, two functions: its dynamic initializer 0x142a50490 and its atexit
// destructor 0x142bb5370.
SettingT<GameSettingCollection> sTargetRange("sTargetRange", "Target");

// @f4 0x142a504f0  shared/formulas/MenuGamesettings.cpp:158
// src: PC_PDB_2019 0x142a504f0: sTeammateCantGiveOutfit. One definition, two functions: its dynamic initializer 0x142a504f0 and its atexit
// destructor 0x142bb53b0.
SettingT<GameSettingCollection> sTeammateCantGiveOutfit("sTeammateCantGiveOutfit", "Your teammate already owns that armor.");

// @f4 0x142a50550  shared/formulas/MenuGamesettings.cpp:157
// src: PC_PDB_2019 0x142a50550: sTeammateCantTakeOutfit. One definition, two functions: its dynamic initializer 0x142a50550 and its atexit
// destructor 0x142bb53f0.
SettingT<GameSettingCollection> sTeammateCantTakeOutfit("sTeammateCantTakeOutfit", "You can't take your teammate's starting armor.");

// @f4 0x142a505b0  shared/formulas/MenuGamesettings.cpp:156
// src: PC_PDB_2019 0x142a505b0: sTeammateOverencumbered. One definition, two functions: its dynamic initializer 0x142a505b0 and its atexit
// destructor 0x142bb5430.
SettingT<GameSettingCollection> sTeammateOverencumbered("sTeammateOverencumbered", "can't carry any more.");

// @f4 0x142a50610  shared/formulas/MenuGamesettings.cpp:648
// src: PC_PDB_2019 0x142a50610: sTerminalChooseHolotape. One definition, two functions: its dynamic initializer 0x142a50610 and its atexit
// destructor 0x142bb5470.
SettingT<GameSettingCollection> sTerminalChooseHolotape("sTerminalChooseHolotape", "Choose Holotape To Load");

// @f4 0x142a50670  shared/formulas/MenuGamesettings.cpp:650
// src: PC_PDB_2019 0x142a50670: sTerminalLoadHolotape. One definition, two functions: its dynamic initializer 0x142a50670 and its atexit
// destructor 0x142bb54b0.
SettingT<GameSettingCollection> sTerminalLoadHolotape("sTerminalLoadHolotape", "Load Holotape");

// @f4 0x142a506d0  shared/formulas/MenuGamesettings.cpp:629
// src: PC_PDB_2019 0x142a506d0: sTerminalLockout. One definition, two functions: its dynamic initializer 0x142a506d0 and its atexit
// destructor 0x142bb54f0.
SettingT<GameSettingCollection> sTerminalLockout("sTerminalLockout", "This terminal has locked you out.");

// @f4 0x142a50730  shared/formulas/MenuGamesettings.cpp:645
// src: PC_PDB_2019 0x142a50730: sTerminalLogin. One definition, two functions: its dynamic initializer 0x142a50730 and its atexit
// destructor 0x142bb5530.
SettingT<GameSettingCollection> sTerminalLogin("sTerminalLogin", "LOGIN ADMIN");

// @f4 0x142a50790  shared/formulas/MenuGamesettings.cpp:649
// src: PC_PDB_2019 0x142a50790: sTerminalNoHolotapes. One definition, two functions: its dynamic initializer 0x142a50790 and its atexit
// destructor 0x142bb5570.
SettingT<GameSettingCollection> sTerminalNoHolotapes("sTerminalNoHolotapes", "You have no holotapes in your inventory.");

// @f4 0x142a507f0  shared/formulas/MenuGamesettings.cpp:639
// src: PC_PDB_2019 0x142a507f0: sTerminalPasswordRequired. One definition, two functions: its dynamic initializer 0x142a507f0 and its atexit
// destructor 0x142bb55b0.
SettingT<GameSettingCollection> sTerminalPasswordRequired("sTerminalPasswordRequired", "Password Required");

// @f4 0x142a50850  shared/formulas/MenuGamesettings.cpp:74
// src: PC_PDB_2019 0x142a50850: sTo. One definition, two functions: its dynamic initializer 0x142a50850 and its atexit
// destructor 0x142bb55f0.
SettingT<GameSettingCollection> sTo("sTo", "To");

// @f4 0x142a508b0  shared/formulas/MenuGamesettings.cpp:742
// src: PC_PDB_2019 0x142a508b0: sTouchRange. One definition, two functions: its dynamic initializer 0x142a508b0 and its atexit
// destructor 0x142bb5630.
SettingT<GameSettingCollection> sTouchRange("sTouchRange", "Strike");

// @f4 0x142a50910  shared/formulas/MenuGamesettings.cpp:834
// src: PC_PDB_2019 0x142a50910: sTrespassing. One definition, two functions: its dynamic initializer 0x142a50910 and its atexit
// destructor 0x142bb5670.
SettingT<GameSettingCollection> sTrespassing("sTrespassing", "You're currently trespassing. Owner will become hostile if you stay.");

// @f4 0x142a50970  shared/formulas/MenuGamesettings.cpp:91
// src: PC_PDB_2019 0x142a50970: sUnequipItemOnPlayer. One definition, two functions: its dynamic initializer 0x142a50970 and its atexit
// destructor 0x142bb56b0.
SettingT<GameSettingCollection> sUnequipItemOnPlayer("sUnequipItemOnPlayer", "was unequipped");

// @f4 0x142a509d0  shared/formulas/MenuGamesettings.cpp:210
// src: PC_PDB_2019 0x142a509d0: sUnlock. One definition, two functions: its dynamic initializer 0x142a509d0 and its atexit
// destructor 0x142bb56f0.
SettingT<GameSettingCollection> sUnlock("sUnlock", "Unlock");

// @f4 0x142a50a30  shared/formulas/MenuGamesettings.cpp:216
// src: PC_PDB_2019 0x142a50a30: sUse. One definition, two functions: its dynamic initializer 0x142a50a30 and its atexit
// destructor 0x142bb5730.
SettingT<GameSettingCollection> sUse("sUse", "Use");

// @f4 0x142a50a90  shared/formulas/MenuGamesettings.cpp:551
// src: PC_PDB_2019 0x142a50a90: sVATSMessageLowAP. One definition, two functions: its dynamic initializer 0x142a50a90 and its atexit
// destructor 0x142bb5770.
SettingT<GameSettingCollection> sVATSMessageLowAP("sVATSMessageLowAP", "Not enough AP.");

// @f4 0x142a50af0  shared/formulas/MenuGamesettings.cpp:554
// src: PC_PDB_2019 0x142a50af0: sVATSMessageNoAmmo. One definition, two functions: its dynamic initializer 0x142a50af0 and its atexit
// destructor 0x142bb57b0.
SettingT<GameSettingCollection> sVATSMessageNoAmmo("sVATSMessageNoAmmo", "You don't have enough ammo.");

// @f4 0x142a50b50  shared/formulas/MenuGamesettings.cpp:553
// src: PC_PDB_2019 0x142a50b50: sVATSMessageZeroChance. One definition, two functions: its dynamic initializer 0x142a50b50 and its atexit
// destructor 0x142bb57f0.
SettingT<GameSettingCollection> sVATSMessageZeroChance("sVATSMessageZeroChance", "You have zero chance to hit.");

// @f4 0x142a50bb0  shared/formulas/MenuGamesettings.cpp:552
// src: PC_PDB_2019 0x142a50bb0: sVATSMsgRemoveMeleeCommand. One definition, two functions: its dynamic initializer 0x142a50bb0 and its atexit
// destructor 0x142bb5830.
SettingT<GameSettingCollection> sVATSMsgRemoveMeleeCommand("sVATSMsgRemoveMeleeCommand", "Melee target out of range. Removing attack commands.");

// @f4 0x142a50c10  shared/formulas/MenuGamesettings.cpp:555
// src: PC_PDB_2019 0x142a50c10: sVATSRestrictedTarget. One definition, two functions: its dynamic initializer 0x142a50c10 and its atexit
// destructor 0x142bb5870.
SettingT<GameSettingCollection> sVATSRestrictedTarget("sVATSFollowerTarget", "Invalid Target.");

// @f4 0x142a50c70  shared/formulas/MenuGamesettings.cpp:323
// src: PC_PDB_2019 0x142a50c70: sVDSGManual. One definition, two functions: its dynamic initializer 0x142a50c70 and its atexit
// destructor 0x142bb58b0.
SettingT<GameSettingCollection> sVDSGManual("sVDSGManual", "VDSG MANUAL");

// @f4 0x142a50cd0  shared/formulas/MenuGamesettings.cpp:133
// src: PC_PDB_2019 0x142a50cd0: sVDSGPlate. One definition, two functions: its dynamic initializer 0x142a50cd0 and its atexit
// destructor 0x142bb58f0.
SettingT<GameSettingCollection> sVDSGPlate("sVDSGPlate", "VDSG Plate");

// @f4 0x142a50d30  shared/formulas/MenuGamesettings.cpp:149
// src: PC_PDB_2019 0x142a50d30: sValue. One definition, two functions: its dynamic initializer 0x142a50d30 and its atexit
// destructor 0x142bb5930.
SettingT<GameSettingCollection> sValue("sValue", "Value");

// @f4 0x142a50d90  shared/formulas/MenuGamesettings.cpp:542
// src: PC_PDB_2019 0x142a50d90: sVatsAimed. One definition, two functions: its dynamic initializer 0x142a50d90 and its atexit
// destructor 0x142bb5970.
SettingT<GameSettingCollection> sVatsAimed("sVatsAimed", "Aimed");

// @f4 0x142a50df0  shared/formulas/MenuGamesettings.cpp:541
// src: PC_PDB_2019 0x142a50df0: sVatsAiming. One definition, two functions: its dynamic initializer 0x142a50df0 and its atexit
// destructor 0x142bb59b0.
SettingT<GameSettingCollection> sVatsAiming("sVatsAiming", "Aiming");

// @f4 0x142a50e50  shared/formulas/MenuGamesettings.cpp:543
// src: PC_PDB_2019 0x142a50e50: sVatsBodyPart. One definition, two functions: its dynamic initializer 0x142a50e50 and its atexit
// destructor 0x142bb59f0.
SettingT<GameSettingCollection> sVatsBodyPart("sVatsBodyPart", "Body Part");

// @f4 0x142a50eb0  shared/formulas/MenuGamesettings.cpp:545
// src: PC_PDB_2019 0x142a50eb0: sVatsSelect. One definition, two functions: its dynamic initializer 0x142a50eb0 and its atexit
// destructor 0x142bb5a30.
SettingT<GameSettingCollection> sVatsSelect("sVatsSelect", "Select");

// @f4 0x142a50f10  shared/formulas/MenuGamesettings.cpp:544
// src: PC_PDB_2019 0x142a50f10: sVatsTarget. One definition, two functions: its dynamic initializer 0x142a50f10 and its atexit
// destructor 0x142bb5a70.
SettingT<GameSettingCollection> sVatsTarget("sVatsTarget", "Target");

// @f4 0x142a50f70  shared/formulas/MenuGamesettings.cpp:792
// src: PC_PDB_2019 0x142a50f70: sWNPCConfirmCaravan. One definition, two functions: its dynamic initializer 0x142a50f70 and its atexit
// destructor 0x142bb5ab0.
SettingT<GameSettingCollection> sWNPCConfirmCaravan("sWorkshopNPCConfirmCaravan", "Assign caravan to %s?");

// @f4 0x142a50fd0  shared/formulas/MenuGamesettings.cpp:795
// src: PC_PDB_2019 0x142a50fd0: sWNPCConfirmDefault. One definition, two functions: its dynamic initializer 0x142a50fd0 and its atexit
// destructor 0x142bb5af0.
SettingT<GameSettingCollection> sWNPCConfirmDefault("sWorkshopNPCConfirmDefault", "Confirm travel?");

// @f4 0x142a51030  shared/formulas/MenuGamesettings.cpp:793
// src: PC_PDB_2019 0x142a51030: sWNPCConfirmNewHome. One definition, two functions: its dynamic initializer 0x142a51030 and its atexit
// destructor 0x142bb5b30.
SettingT<GameSettingCollection> sWNPCConfirmNewHome("sWorkshopNPCConfirmNewHome", "Set %s as new home?");

// @f4 0x142a51090  shared/formulas/MenuGamesettings.cpp:794
// src: PC_PDB_2019 0x142a51090: sWNPCSendTo. One definition, two functions: its dynamic initializer 0x142a51090 and its atexit
// destructor 0x142bb5b70.
SettingT<GameSettingCollection> sWNPCSendTo("sWNPCSendTo", "SEND %s TO");

// @f4 0x142a510f0  shared/formulas/MenuGamesettings.cpp:224
// src: PC_PDB_2019 0x142a510f0: sWaitHere. One definition, two functions: its dynamic initializer 0x142a510f0 and its atexit
// destructor 0x142bb5bb0.
SettingT<GameSettingCollection> sWaitHere("sWaitHere", "Wait Here");

// @f4 0x142a51150  shared/formulas/MenuGamesettings.cpp:575
// src: PC_PDB_2019 0x142a51150: sWeaponBreak. One definition, two functions: its dynamic initializer 0x142a51150 and its atexit
// destructor 0x142bb5bf0.
SettingT<GameSettingCollection> sWeaponBreak("sWeaponBreak", "Your weapon has broken.");

// @f4 0x142a511b0  shared/formulas/MenuGamesettings.cpp:935
// src: PC_PDB_2019 0x142a511b0: sWeaponEnchantments. One definition, two functions: its dynamic initializer 0x142a511b0 and its atexit
// destructor 0x142bb5c30.
SettingT<GameSettingCollection> sWeaponEnchantments("sWeaponEnchantments", "WEAPON ENCHANTMENTS");

// @f4 0x142a51210  shared/formulas/MenuGamesettings.cpp:924
// src: PC_PDB_2019 0x142a51210: sWeaponSmithing. One definition, two functions: its dynamic initializer 0x142a51210 and its atexit
// destructor 0x142bb5c70.
SettingT<GameSettingCollection> sWeaponSmithing("sWeaponSmithing", "Weapon Smithing");

// @f4 0x142a51270  shared/formulas/MenuGamesettings.cpp:161
// src: PC_PDB_2019 0x142a51270: sWeapons. One definition, two functions: its dynamic initializer 0x142a51270 and its atexit
// destructor 0x142bb5cb0.
SettingT<GameSettingCollection> sWeapons("sWeapons", "WEAPONS");

// @f4 0x142a512d0  shared/formulas/MenuGamesettings.cpp:148
// src: PC_PDB_2019 0x142a512d0: sWeight. One definition, two functions: its dynamic initializer 0x142a512d0 and its atexit
// destructor 0x142bb5cf0.
SettingT<GameSettingCollection> sWeight("sWeight", "Weight");

// @f4 0x142a51330  shared/formulas/MenuGamesettings.cpp:830
// src: PC_PDB_2019 0x142a51330: sWitnessKilled. One definition, two functions: its dynamic initializer 0x142a51330 and its atexit
// destructor 0x142bb5d30.
SettingT<GameSettingCollection> sWitnessKilled("sWitnessKilled", "Last witness killed.");

// @f4 0x142a51390  shared/formulas/MenuGamesettings.cpp:918
// src: PC_PDB_2019 0x142a51390: sWood. One definition, two functions: its dynamic initializer 0x142a51390 and its atexit
// destructor 0x142bb5d70.
SettingT<GameSettingCollection> sWood("sWood", "WOOD");

// @f4 0x142a513f0  shared/formulas/MenuGamesettings.cpp:882
// src: PC_PDB_2019 0x142a513f0: sWorkshopAutExitCanceledMessage. One definition, two functions: its dynamic initializer 0x142a513f0 and its atexit
// destructor 0x142bb5db0.
SettingT<GameSettingCollection> sWorkshopAutExitCanceledMessage("sWorkshopAutExitCanceledMessage", "Workshop auto exit canceled.");

// @f4 0x142a51450  shared/formulas/MenuGamesettings.cpp:878
// src: PC_PDB_2019 0x142a51450: sWorkshopCanBuildNoMore. One definition, two functions: its dynamic initializer 0x142a51450 and its atexit
// destructor 0x142bb5df0.
SettingT<GameSettingCollection> sWorkshopCanBuildNoMore("sWorkshopCanBuildNoMore", "Nothing more can be built.");

// @f4 0x142a514b0  shared/formulas/MenuGamesettings.cpp:881
// src: PC_PDB_2019 0x142a514b0: sWorkshopLeaveWorkshopModeMessage. One definition, two functions: its dynamic initializer 0x142a514b0 and its atexit
// destructor 0x142bb5e30.
SettingT<GameSettingCollection> sWorkshopLeaveWorkshopModeMessage("sWorkshopLeaveWorkshopModeMessage", "Leaving Workshop mode.");

// @f4 0x142a51510  shared/formulas/MenuGamesettings.cpp:847
// src: PC_PDB_2019 0x142a51510: sWorkshopMenuPromptText. One definition, two functions: its dynamic initializer 0x142a51510 and its atexit
// destructor 0x142bb5e70.
SettingT<GameSettingCollection> sWorkshopMenuPromptText("sWorkshopMenuPromptText", "Hold [TogglePOV] to open Workshop menu.");

// @f4 0x142a51570  shared/formulas/MenuGamesettings.cpp:798
// src: PC_PDB_2019 0x142a51570: sWorkshopNPCCaravanFail. One definition, two functions: its dynamic initializer 0x142a51570 and its atexit
// destructor 0x142bb5eb0.
SettingT<GameSettingCollection> sWorkshopNPCCaravanFail("sWorkshopNPCCaravanFail", "This person cannot be assigned to a caravan.");

// @f4 0x142a515d0  shared/formulas/MenuGamesettings.cpp:797
// src: PC_PDB_2019 0x142a515d0: sWorkshopNPCCommandFail. One definition, two functions: its dynamic initializer 0x142a515d0 and its atexit
// destructor 0x142bb5ef0.
SettingT<GameSettingCollection> sWorkshopNPCCommandFail("sWorkshopNPCCommandFail", "This person cannot be commanded by you.");

// @f4 0x142a51630  shared/formulas/MenuGamesettings.cpp:796
// src: PC_PDB_2019 0x142a51630: sWorkshopNPCMoveFail. One definition, two functions: its dynamic initializer 0x142a51630 and its atexit
// destructor 0x142bb5f30.
SettingT<GameSettingCollection> sWorkshopNPCMoveFail("sWorkshopNPCMoveFail", "This person cannot be moved from this settlement.");

// @f4 0x142a51690  shared/formulas/MenuGamesettings.cpp:877
// src: PC_PDB_2019 0x142a51690: sWorkshopNotEnoughCopper. One definition, two functions: its dynamic initializer 0x142a51690 and its atexit
// destructor 0x142bb5f70.
SettingT<GameSettingCollection> sWorkshopNotEnoughCopper("sWorkshopNotEnoughCopper", "You lack the required copper to string wire.");

// @f4 0x142a516f0  shared/formulas/MenuGamesettings.cpp:880
// src: PC_PDB_2019 0x142a516f0: sWorkshopOutsideBuildableAreaMessage. One definition, two functions: its dynamic initializer 0x142a516f0 and its atexit
// destructor 0x142bb5fb0.
SettingT<GameSettingCollection> sWorkshopOutsideBuildableAreaMessage("sWorkshopOutsideBuildableAreaMessage", "Outside buildable area. Workshop Auto exit in %.0fs.");

// @f4 0x142a51750  shared/formulas/MenuGamesettings.cpp:876
// src: PC_PDB_2019 0x142a51750: sWorkshopThousandsAbbreviation. One definition, two functions: its dynamic initializer 0x142a51750 and its atexit
// destructor 0x142bb5ff0.
SettingT<GameSettingCollection> sWorkshopThousandsAbbreviation("sWorkshopThousandsAbbreviation", "K");

// @f4 0x142a517b0  shared/formulas/MenuGamesettings.cpp:67
// src: PC_PDB_2019 0x142a517b0: sYes. One definition, two functions: its dynamic initializer 0x142a517b0 and its atexit
// destructor 0x142bb6030.
SettingT<GameSettingCollection> sYes("sYes", "Yes");

// @f4 0x142a51810  shared/formulas/MenuGamesettings.cpp:703
// src: PC_PDB_2019 0x142a51810: sYesRestart. One definition, two functions: its dynamic initializer 0x142a51810 and its atexit
// destructor 0x142bb6070.
SettingT<GameSettingCollection> sYesRestart("sYesRestart", "Yes, restart the game.");

// @f4 0x142a51870  shared/formulas/MenuGamesettings.cpp:76
// src: PC_PDB_2019 0x142a51870: sYour. One definition, two functions: its dynamic initializer 0x142a51870 and its atexit
// destructor 0x142bb60b0.
SettingT<GameSettingCollection> sYour("sYour", "Your");

// @f4 0x142a518d0  shared/formulas/MenuGamesettings.cpp:262
// src: PC_PDB_2019 0x142a518d0: uPerkVaultBoyCooldownTimeMS. One definition, two functions: its dynamic initializer 0x142a518d0 and its atexit
// destructor 0x142bb60f0.
SettingT<GameSettingCollection> uPerkVaultBoyCooldownTimeMS("uPerkVaultBoyCooldownTimeMS:Interface", 1000u);

// @f4 0x142a51930  shared/formulas/MenuGamesettings.cpp:119
// src: PC_PDB_2019 0x142a51930: uSPECIALPoints. One definition, two functions: its dynamic initializer 0x142a51930 and its atexit
// destructor 0x142bb6130.
SettingT<GameSettingCollection> uSPECIALPoints("uSPECIALPoints", 35u);

// @f4 0x142ba9b30
// src: PC_PDB_2019 0x142a3ec20: bEnableConsoleMenuDuringSurvival. One definition, two functions: its dynamic initializer 0x142a3ec20 and its atexit
// destructor 0x142ba9b30.
SettingT<GameSettingCollection> bEnableConsoleMenuDuringSurvival("bEnableConsoleMenuDuringSurvival", false);

// @f4 0x142ba9b70
// src: PC_PDB_2019 0x142a3ec80: fArbUnits. One definition, two functions: its dynamic initializer 0x142a3ec80 and its atexit
// destructor 0x142ba9b70.
SettingT<GameSettingCollection> fArbUnits("fArbUnits", 100.0f);

// @f4 0x142ba9bb0
// src: PC_PDB_2019 0x142a3ecf0: fCookingExpBase. One definition, two functions: its dynamic initializer 0x142a3ecf0 and its atexit
// destructor 0x142ba9bb0.
SettingT<GameSettingCollection> fCookingExpBase("fCookingExpBase", 0.0f);

// @f4 0x142ba9bf0
// src: PC_PDB_2019 0x142a3ed60: fCookingExpMax. One definition, two functions: its dynamic initializer 0x142a3ed60 and its atexit
// destructor 0x142ba9bf0.
SettingT<GameSettingCollection> fCookingExpMax("fCookingExpMax", 200.0f);

// @f4 0x142ba9c30
// src: PC_PDB_2019 0x142a3edd0: fCookingExpMult. One definition, two functions: its dynamic initializer 0x142a3edd0 and its atexit
// destructor 0x142ba9c30.
SettingT<GameSettingCollection> fCookingExpMult("fCookingExpMult", 0.5f);

// @f4 0x142ba9c70
// src: PC_PDB_2019 0x142a3ee40: fCreditsScrollSpeed. One definition, two functions: its dynamic initializer 0x142a3ee40 and its atexit
// destructor 0x142ba9c70.
SettingT<GameSettingCollection> fCreditsScrollSpeed("fCreditsScrollSpeed", 1.0f);

// @f4 0x142ba9cb0
// src: PC_PDB_2019 0x142a3eeb0: fDialogFocalDepthRange. One definition, two functions: its dynamic initializer 0x142a3eeb0 and its atexit
// destructor 0x142ba9cb0.
SettingT<GameSettingCollection> fDialogFocalDepthRange("fDialogFocalDepthRange", 300.0f);

// @f4 0x142ba9cf0
// src: PC_PDB_2019 0x142a3ef20: fDialogFocalDepthStrength. One definition, two functions: its dynamic initializer 0x142a3ef20 and its atexit
// destructor 0x142ba9cf0.
SettingT<GameSettingCollection> fDialogFocalDepthStrength("fDialogFocalDepthStrength", 0.65f);

// @f4 0x142ba9d30
// src: PC_PDB_2019 0x142a3ef90: fDialogSpeechDelaySeconds. One definition, two functions: its dynamic initializer 0x142a3ef90 and its atexit
// destructor 0x142ba9d30.
SettingT<GameSettingCollection> fDialogSpeechDelaySeconds("fDialogSpeechDelaySeconds", 2.0f);

// @f4 0x142ba9d70
// src: PC_PDB_2019 0x142a3f000: fDialogZoomInSeconds. One definition, two functions: its dynamic initializer 0x142a3f000 and its atexit
// destructor 0x142ba9d70.
SettingT<GameSettingCollection> fDialogZoomInSeconds("fDialogZoomInSeconds", 1.5f);

// @f4 0x142ba9db0
// src: PC_PDB_2019 0x142a3f070: fDialogZoomOutSeconds. One definition, two functions: its dynamic initializer 0x142a3f070 and its atexit
// destructor 0x142ba9db0.
SettingT<GameSettingCollection> fDialogZoomOutSeconds("fDialogZoomOutSeconds", 0.5f);

// @f4 0x142ba9df0
// src: PC_PDB_2019 0x142a3f0e0: fDoorMarkerDisplayHeight. One definition, two functions: its dynamic initializer 0x142a3f0e0 and its atexit
// destructor 0x142ba9df0.
SettingT<GameSettingCollection> fDoorMarkerDisplayHeight("fDoorMarkerDisplayHeight:Interface", 64.0f);

// @f4 0x142ba9e30
// src: PC_PDB_2019 0x142a3f150: fDoorMarkerHeightDiffLimit. One definition, two functions: its dynamic initializer 0x142a3f150 and its atexit
// destructor 0x142ba9e30.
SettingT<GameSettingCollection> fDoorMarkerHeightDiffLimit("fDoorMarkerHeightDiffLimit:Interface", 1024.0f);

// @f4 0x142ba9e70
// src: PC_PDB_2019 0x142a3f1c0: fFloatQuestMarkerFloatHeight. One definition, two functions: its dynamic initializer 0x142a3f1c0 and its atexit
// destructor 0x142ba9e70.
SettingT<GameSettingCollection> fFloatQuestMarkerFloatHeight("fFloatQuestMarkerFloatHeight", 20.0f);

// @f4 0x142ba9eb0
// src: PC_PDB_2019 0x142a3f230: fFloatQuestMarkerMaxDistance. One definition, two functions: its dynamic initializer 0x142a3f230 and its atexit
// destructor 0x142ba9eb0.
SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance("fFloatQuestMarkerMaxDistance", 2000.0f);

// @f4 0x142ba9ef0
// src: PC_PDB_2019 0x142a3f2a0: fFloatQuestMarkerMinDistance. One definition, two functions: its dynamic initializer 0x142a3f2a0 and its atexit
// destructor 0x142ba9ef0.
SettingT<GameSettingCollection> fFloatQuestMarkerMinDistance("fFloatQuestMarkerMinDistance", 1000.0f);

// @f4 0x142ba9f30
// src: PC_PDB_2019 0x142a3f310: fHUDCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a3f310 and its atexit
// destructor 0x142ba9f30.
SettingT<GameSettingCollection> fHUDCompassLocationMaxDist("fHUDCompassLocationMaxDist", 8000.0f);

// @f4 0x142ba9f70
// src: PC_PDB_2019 0x142a3f380: fLoadingWheelScale. One definition, two functions: its dynamic initializer 0x142a3f380 and its atexit
// destructor 0x142ba9f70.
SettingT<GameSettingCollection> fLoadingWheelScale("fLoadingWheelScale", 2.0f);

// @f4 0x142ba9fb0
// src: PC_PDB_2019 0x142a3f3f0: fMapMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3f3f0 and its atexit
// destructor 0x142ba9fb0.
SettingT<GameSettingCollection> fMapMarkerMaxPercentSize("fMapMarkerMaxPercentSize", 130.0f);

// @f4 0x142ba9ff0
// src: PC_PDB_2019 0x142a3f460: fMapMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3f460 and its atexit
// destructor 0x142ba9ff0.
SettingT<GameSettingCollection> fMapMarkerMinFadeAlpha("fMapMarkerMinFadeAlpha", 40.0f);

// @f4 0x142baa030
// src: PC_PDB_2019 0x142a3f4d0: fMapMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3f4d0 and its atexit
// destructor 0x142baa030.
SettingT<GameSettingCollection> fMapMarkerMinPercentSize("fMapMarkerMinPercentSize", 90.0f);

// @f4 0x142baa070
// src: PC_PDB_2019 0x142a3f540: fMaxSellMult. One definition, two functions: its dynamic initializer 0x142a3f540 and its atexit
// destructor 0x142baa070.
SettingT<GameSettingCollection> fMaxSellMult("fMaxSellMult", 1.0f);

// @f4 0x142baa0b0
// src: PC_PDB_2019 0x142a3f5b0: fMinBuyMult. One definition, two functions: its dynamic initializer 0x142a3f5b0 and its atexit
// destructor 0x142baa0b0.
SettingT<GameSettingCollection> fMinBuyMult("fMinBuyMult", 1.0f);

// @f4 0x142baa0f0
// src: PC_PDB_2019 0x142a3f620: fPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a3f620 and its atexit
// destructor 0x142baa0f0.
SettingT<GameSettingCollection> fPerceptionCompassBase("fPerceptionCompassBase", 768.0f);

// @f4 0x142baa130
// src: PC_PDB_2019 0x142a3f690: fPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a3f690 and its atexit
// destructor 0x142baa130.
SettingT<GameSettingCollection> fPerceptionCompassMult("fPerceptionCompassMult", 128.0f);

// @f4 0x142baa170
// src: PC_PDB_2019 0x142a3f700: fPipboyRotationInputScalar. One definition, two functions: its dynamic initializer 0x142a3f700 and its atexit
// destructor 0x142baa170.
SettingT<GameSettingCollection> fPipboyRotationInputScalar("fPipboyRoationInputScalar", 2.5f);

// @f4 0x142baa1b0
// src: PC_PDB_2019 0x142a3f770: fPotentialVassalDistance. One definition, two functions: its dynamic initializer 0x142a3f770 and its atexit
// destructor 0x142baa1b0.
SettingT<GameSettingCollection> fPotentialVassalDistance("fPotentialVassalDistance", 50000.0f);

// @f4 0x142baa1f0
// src: PC_PDB_2019 0x142a3f7e0: fQuestCinematicCharacterFadeIn. One definition, two functions: its dynamic initializer 0x142a3f7e0 and its atexit
// destructor 0x142baa1f0.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeIn("fQuestCinematicCharacterFadeIn", 2.0f);

// @f4 0x142baa230
// src: PC_PDB_2019 0x142a3f850: fQuestCinematicCharacterFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3f850 and its atexit
// destructor 0x142baa230.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeInDelay("fQuestCinematicCharacterFadeInDelay", 0.1f);

// @f4 0x142baa270
// src: PC_PDB_2019 0x142a3f8c0: fQuestCinematicCharacterFadeOut. One definition, two functions: its dynamic initializer 0x142a3f8c0 and its atexit
// destructor 0x142baa270.
SettingT<GameSettingCollection> fQuestCinematicCharacterFadeOut("fQuestCinematicCharacterFadeOut", 2.0f);

// @f4 0x142baa2b0
// src: PC_PDB_2019 0x142a3f930: fQuestCinematicCharacterRemain. One definition, two functions: its dynamic initializer 0x142a3f930 and its atexit
// destructor 0x142baa2b0.
SettingT<GameSettingCollection> fQuestCinematicCharacterRemain("fQuestCinematicCharacterRemain", 4.0f);

// @f4 0x142baa2f0
// src: PC_PDB_2019 0x142a3f9a0: fQuestCinematicObjectiveFadeIn. One definition, two functions: its dynamic initializer 0x142a3f9a0 and its atexit
// destructor 0x142baa2f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeIn("fQuestCinematicObjectiveFadeIn", 0.5f);

// @f4 0x142baa330
// src: PC_PDB_2019 0x142a3fa10: fQuestCinematicObjectiveFadeInDelay. One definition, two functions: its dynamic initializer 0x142a3fa10 and its atexit
// destructor 0x142baa330.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeInDelay("fQuestCinematicObjectiveFadeInDelay", 1.0f);

// @f4 0x142baa370
// src: PC_PDB_2019 0x142a3fa80: fQuestCinematicObjectiveFadeOut. One definition, two functions: its dynamic initializer 0x142a3fa80 and its atexit
// destructor 0x142baa370.
SettingT<GameSettingCollection> fQuestCinematicObjectiveFadeOut("fQuestCinematicObjectiveFadeOut", 0.5f);

// @f4 0x142baa3b0
// src: PC_PDB_2019 0x142a3faf0: fQuestCinematicObjectivePauseTime. One definition, two functions: its dynamic initializer 0x142a3faf0 and its atexit
// destructor 0x142baa3b0.
SettingT<GameSettingCollection> fQuestCinematicObjectivePauseTime("fQuestCinematicObjectivePauseTime", 3.0f);

// @f4 0x142baa3f0
// src: PC_PDB_2019 0x142a3fb60: fQuestCinematicObjectiveScrollTime. One definition, two functions: its dynamic initializer 0x142a3fb60 and its atexit
// destructor 0x142baa3f0.
SettingT<GameSettingCollection> fQuestCinematicObjectiveScrollTime("fQuestCinematicObjectiveScrollTime", 0.5f);

// @f4 0x142baa430
// src: PC_PDB_2019 0x142a3fbd0: fQuestMarkerFullSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fbd0 and its atexit
// destructor 0x142baa430.
SettingT<GameSettingCollection> fQuestMarkerFullSizeDistance("fQuestMarkerFullSizeDistance", 100.0f);

// @f4 0x142baa470
// src: PC_PDB_2019 0x142a3fc40: fQuestMarkerMaxPercentSize. One definition, two functions: its dynamic initializer 0x142a3fc40 and its atexit
// destructor 0x142baa470.
SettingT<GameSettingCollection> fQuestMarkerMaxPercentSize("fMapQuestMarkerMaxPercentSize", 100.0f);

// @f4 0x142baa4b0
// src: PC_PDB_2019 0x142a3fcb0: fQuestMarkerMinFadeAlpha. One definition, two functions: its dynamic initializer 0x142a3fcb0 and its atexit
// destructor 0x142baa4b0.
SettingT<GameSettingCollection> fQuestMarkerMinFadeAlpha("fQuestMarkerMinFadeAlpha", 90.0f);

// @f4 0x142baa4f0
// src: PC_PDB_2019 0x142a3fd20: fQuestMarkerMinPercentSize. One definition, two functions: its dynamic initializer 0x142a3fd20 and its atexit
// destructor 0x142baa4f0.
SettingT<GameSettingCollection> fQuestMarkerMinPercentSize("fQuestMarkerMinPercentSize", 67.0f);

// @f4 0x142baa530
// src: PC_PDB_2019 0x142a3fd90: fQuestMarkerMinSizeDistance. One definition, two functions: its dynamic initializer 0x142a3fd90 and its atexit
// destructor 0x142baa530.
SettingT<GameSettingCollection> fQuestMarkerMinSizeDistance("fQuestMarkerMinSizeDistance", 150.0f);

// @f4 0x142baa570
// src: PC_PDB_2019 0x142a3fe00: fQuestMarkerZDiffThreshold. One definition, two functions: its dynamic initializer 0x142a3fe00 and its atexit
// destructor 0x142baa570.
SettingT<GameSettingCollection> fQuestMarkerZDiffThreshold("fQuestMarkerZDiffThreshold:Interface", 250.0f);

// @f4 0x142baa5b0
// src: PC_PDB_2019 0x142a3fe70: fRobotExpBase. One definition, two functions: its dynamic initializer 0x142a3fe70 and its atexit
// destructor 0x142baa5b0.
SettingT<GameSettingCollection> fRobotExpBase("fRobotExpBase", 0.0f);

// @f4 0x142baa5f0
// src: PC_PDB_2019 0x142a3fee0: fRobotExpMax. One definition, two functions: its dynamic initializer 0x142a3fee0 and its atexit
// destructor 0x142baa5f0.
SettingT<GameSettingCollection> fRobotExpMax("fRobotExpMax", 200.0f);

// @f4 0x142baa630
// src: PC_PDB_2019 0x142a3ff50: fRobotExpMult. One definition, two functions: its dynamic initializer 0x142a3ff50 and its atexit
// destructor 0x142baa630.
SettingT<GameSettingCollection> fRobotExpMult("fRobotExpMult", 0.5f);

// @f4 0x142baa670
// src: PC_PDB_2019 0x142a3ffc0: fScopeEnteringFadeInSec. One definition, two functions: its dynamic initializer 0x142a3ffc0 and its atexit
// destructor 0x142baa670.
SettingT<GameSettingCollection> fScopeEnteringFadeInSec("fScopeEnteringFadeInSec", 0.25f);

// @f4 0x142baa6b0
// src: PC_PDB_2019 0x142a40030: fScopeEnteringFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40030 and its atexit
// destructor 0x142baa6b0.
SettingT<GameSettingCollection> fScopeEnteringFadeOutSec("fScopeEnteringFadeOutSec", 0.75f);

// @f4 0x142baa6f0
// src: PC_PDB_2019 0x142a400a0: fScopeExitingFadeInSec. One definition, two functions: its dynamic initializer 0x142a400a0 and its atexit
// destructor 0x142baa6f0.
SettingT<GameSettingCollection> fScopeExitingFadeInSec("fScopeExitingFadeInSec", 0.25f);

// @f4 0x142baa730
// src: PC_PDB_2019 0x142a40110: fScopeExitingFadeOutSec. One definition, two functions: its dynamic initializer 0x142a40110 and its atexit
// destructor 0x142baa730.
SettingT<GameSettingCollection> fScopeExitingFadeOutSec("fScopeExitingFadeOutSec", 0.25f);

// @f4 0x142baa770
// src: PC_PDB_2019 0x142a40180: fSneakNoticeMin. One definition, two functions: its dynamic initializer 0x142a40180 and its atexit
// destructor 0x142baa770.
SettingT<GameSettingCollection> fSneakNoticeMin("fSneakNoticeMin", -20.0f);

// @f4 0x142baa7b0
// src: PC_PDB_2019 0x142a401f0: fSubtitleSpeechDelay. One definition, two functions: its dynamic initializer 0x142a401f0 and its atexit
// destructor 0x142baa7b0.
SettingT<GameSettingCollection> fSubtitleSpeechDelay("fSubtitleSpeechDelay", 1.5f);

// @f4 0x142baa7f0
// src: PC_PDB_2019 0x142a40260: fSurvivalCompassLocationMaxDist. One definition, two functions: its dynamic initializer 0x142a40260 and its atexit
// destructor 0x142baa7f0.
SettingT<GameSettingCollection> fSurvivalCompassLocationMaxDist("fSurvivalCompassLocationMaxDist", 5000.0f);

// @f4 0x142baa830
// src: PC_PDB_2019 0x142a402d0: fSurvivalPerceptionCompassBase. One definition, two functions: its dynamic initializer 0x142a402d0 and its atexit
// destructor 0x142baa830.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassBase("fSurvivalPerceptionCompassBase", 0.0f);

// @f4 0x142baa870
// src: PC_PDB_2019 0x142a40340: fSurvivalPerceptionCompassMult. One definition, two functions: its dynamic initializer 0x142a40340 and its atexit
// destructor 0x142baa870.
SettingT<GameSettingCollection> fSurvivalPerceptionCompassMult("fSurvivalPerceptionCompassMult", 0.0f);

// @f4 0x142baa8b0
// src: PC_PDB_2019 0x142a403b0: fTerminalHoldButtonClose. One definition, two functions: its dynamic initializer 0x142a403b0 and its atexit
// destructor 0x142baa8b0.
SettingT<GameSettingCollection> fTerminalHoldButtonClose("fTerminalHoldButtonClose", 0.5f);

// @f4 0x142baa8f0
// src: PC_PDB_2019 0x142a40420: fVATSCamZoomInTime. One definition, two functions: its dynamic initializer 0x142a40420 and its atexit
// destructor 0x142baa8f0.
SettingT<GameSettingCollection> fVATSCamZoomInTime("fVATSCamZoomInTime", 0.75f);

// @f4 0x142baa930
// src: PC_PDB_2019 0x142a40490: fVATSCriticalChargeLimit. One definition, two functions: its dynamic initializer 0x142a40490 and its atexit
// destructor 0x142baa930.
SettingT<GameSettingCollection> fVATSCriticalChargeLimit("fVATSCriticalChargeLimit", 100.0f);

// @f4 0x142baa970
// src: PC_PDB_2019 0x142a40500: fVATSLimbSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a40500 and its atexit
// destructor 0x142baa970.
SettingT<GameSettingCollection> fVATSLimbSelectCamPanTime("fVATSLimbSelectCamPanTime", 0.3f);

// @f4 0x142baa9b0
// src: PC_PDB_2019 0x142a40570: fVATSMaxEngageDistance. One definition, two functions: its dynamic initializer 0x142a40570 and its atexit
// destructor 0x142baa9b0.
SettingT<GameSettingCollection> fVATSMaxEngageDistance("fVATSMaxEngageDistance", 5000.0f);

// @f4 0x142baa9f0
// src: PC_PDB_2019 0x142a405e0: fVATSTargetSelectCamPanTime. One definition, two functions: its dynamic initializer 0x142a405e0 and its atexit
// destructor 0x142baa9f0.
SettingT<GameSettingCollection> fVATSTargetSelectCamPanTime("fVATSTargetSelectCamPanTime", 0.75f);

// @f4 0x142baaa30
// src: PC_PDB_2019 0x142a40650: fVATSTimeMultEnter. One definition, two functions: its dynamic initializer 0x142a40650 and its atexit
// destructor 0x142baaa30.
SettingT<GameSettingCollection> fVATSTimeMultEnter("fVATSTimeMultEnter", 1.0f);

// @f4 0x142baaa70
// src: PC_PDB_2019 0x142a406c0: fVATSTimeMultExit. One definition, two functions: its dynamic initializer 0x142a406c0 and its atexit
// destructor 0x142baaa70.
SettingT<GameSettingCollection> fVATSTimeMultExit("fVATSTimeMultExit", 1.0f);

// @f4 0x142baaab0
// src: PC_PDB_2019 0x142a40730: fVATSTimeMultTargetSelect. One definition, two functions: its dynamic initializer 0x142a40730 and its atexit
// destructor 0x142baaab0.
SettingT<GameSettingCollection> fVATSTimeMultTargetSelect("fVATSTimeMultTargetSelect", 0.08f);

// @f4 0x142baaaf0
// src: PC_PDB_2019 0x142a407a0: fWorkbenchExperienceBase. One definition, two functions: its dynamic initializer 0x142a407a0 and its atexit
// destructor 0x142baaaf0.
SettingT<GameSettingCollection> fWorkbenchExperienceBase("fWorkbenchExperienceBase", 0.0f);

// @f4 0x142baab30
// src: PC_PDB_2019 0x142a40810: fWorkbenchExperienceMax. One definition, two functions: its dynamic initializer 0x142a40810 and its atexit
// destructor 0x142baab30.
SettingT<GameSettingCollection> fWorkbenchExperienceMax("fWorkbenchExperienceMax", 200.0f);

// @f4 0x142baab70
// src: PC_PDB_2019 0x142a40880: fWorkbenchExperienceMult. One definition, two functions: its dynamic initializer 0x142a40880 and its atexit
// destructor 0x142baab70.
SettingT<GameSettingCollection> fWorkbenchExperienceMult("fWorkbenchExperienceMult", 0.5f);

// @f4 0x142baabb0
// src: PC_PDB_2019 0x142a408f0: iAllowAlchemyDuringCombat. One definition, two functions: its dynamic initializer 0x142a408f0 and its atexit
// destructor 0x142baabb0.
SettingT<GameSettingCollection> iAllowAlchemyDuringCombat("iAllowAlchemyDuringCombat", 0);

// @f4 0x142baabf0
// src: PC_PDB_2019 0x142a40950: iAllowRechargeDuringCombat. One definition, two functions: its dynamic initializer 0x142a40950 and its atexit
// destructor 0x142baabf0.
SettingT<GameSettingCollection> iAllowRechargeDuringCombat("iAllowRechargeDuringCombat", 1);

// @f4 0x142baac30
// src: PC_PDB_2019 0x142a409b0: iAllowRepairDuringCombat. One definition, two functions: its dynamic initializer 0x142a409b0 and its atexit
// destructor 0x142baac30.
SettingT<GameSettingCollection> iAllowRepairDuringCombat("iAllowRepairDuringCombat", 0);

// @f4 0x142baac70
// src: PC_PDB_2019 0x142a40a10: iFeaturedItemMessageWaitTime. One definition, two functions: its dynamic initializer 0x142a40a10 and its atexit
// destructor 0x142baac70.
SettingT<GameSettingCollection> iFeaturedItemMessageWaitTime("iFeaturedItemMessageWaitTime", 1500);
