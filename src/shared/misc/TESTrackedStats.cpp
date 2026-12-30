// Functions of shared/misc/TESTrackedStats in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include "enums/MiscStatManager.h"

// @f4 0x1401e70e0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESTrackedStats_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1401e7140  bsmain/Setting.h:728
// TESTrackedStats_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESTrackedStats_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESTrackedStats_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1401e7180  shared/misc/TESTrackedStats.cpp:234
namespace ns_TESTrackedEvents_InstallStats {
struct BSFixedString;
extern void MiscStatManager_AddStat(unsigned category, const BSFixedString& statistic, const char* displayName, unsigned value, bool enabled);

extern BSFixedString TESTrackedEvents_strLocationsDiscovered;
extern BSFixedString TESTrackedEvents_strDungeonsCleared;
extern BSFixedString TESTrackedEvents_strDaysPassed;
extern BSFixedString TESTrackedEvents_strHoursSlept;
extern BSFixedString TESTrackedEvents_strHoursWaiting;
extern BSFixedString TESTrackedEvents_strCapsFound;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;
extern BSFixedString TESTrackedEvents_strJunkCollected;
extern BSFixedString TESTrackedEvents_strChestsLooted;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;
extern BSFixedString TESTrackedEvents_strFoodEaten;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
extern BSFixedString TESTrackedEvents_strRadXTaken;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
extern BSFixedString TESTrackedEvents_strChemsTaken;
extern BSFixedString TESTrackedEvents_strFusionCoresConsumed;
extern BSFixedString TESTrackedEvents_strTimesAddicted;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;
extern BSFixedString TESTrackedEvents_strPantsExploded;
extern BSFixedString TESTrackedEvents_strCorpsesEaten;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;
extern BSFixedString TESTrackedEvents_strBobbleheadsCollected;
extern BSFixedString TESTrackedEvents_strSandmanKills;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;
extern BSFixedString TESTrackedEvents_strAnimalsFriended;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;
extern BSFixedString TESTrackedEvents_strIntimidations;
extern BSFixedString TESTrackedEvents_strCoresEjected;
extern BSFixedString TESTrackedEvents_strBrightIdeas;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;
extern BSFixedString TESTrackedEvents_strDaysSurvived;
extern BSFixedString TESTrackedEvents_strFatmanDeaths;
extern BSFixedString TESTrackedEvents_strGameDifficulty;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strCreaturesKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;
extern BSFixedString TESTrackedEvents_strCriticalStrikes;
extern BSFixedString TESTrackedEvents_strSneakAttacks;
extern BSFixedString TESTrackedEvents_strBackstabs;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;
extern BSFixedString TESTrackedEvents_strGrandSlams;
extern BSFixedString TESTrackedEvents_strFitsOfRage;
extern BSFixedString TESTrackedEvents_strMoneyShots;
extern BSFixedString TESTrackedEvents_strGrimReaperSprints;
extern BSFixedString TESTrackedEvents_strFourLeafClovers;
extern BSFixedString TESTrackedEvents_strRicochets;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;
extern BSFixedString TESTrackedEvents_strArmorImproved;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;
extern BSFixedString TESTrackedEvents_strChemsCrafted;
extern BSFixedString TESTrackedEvents_strFoodCooked;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;
extern BSFixedString TESTrackedEvents_strItemsScrapped;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;
extern BSFixedString TESTrackedEvents_strLocksPicked;
extern BSFixedString TESTrackedEvents_strComputersHacked;
extern BSFixedString TESTrackedEvents_strPocketsPicked;
extern BSFixedString TESTrackedEvents_strItemsStolen;
extern BSFixedString TESTrackedEvents_strAssaults;
extern BSFixedString TESTrackedEvents_strMurders;
extern BSFixedString TESTrackedEvents_strTrespasses;
extern BSFixedString TESTrackedEvents_strPeople;
extern BSFixedString TESTrackedEvents_strBuildings;
extern BSFixedString TESTrackedEvents_strPower;
extern BSFixedString TESTrackedEvents_strFood;
extern BSFixedString TESTrackedEvents_strWater;
extern BSFixedString TESTrackedEvents_strHappiness;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;
extern BSFixedString TESTrackedEvents_strMinigameJangles;
extern BSFixedString TESTrackedEvents_strMinigameGrognak;
extern BSFixedString TESTrackedEvents_strMinigameAutomatron;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;
extern BSFixedString TESTrackedEvents_strRobotsImproved;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;
extern BSFixedString TESTrackedEvents_strCreaturesKilledDLC03;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;
extern BSFixedString TESTrackedEvents_strNukaColaFlavorsCreated;
extern BSFixedString TESTrackedEvents_strCreaturesKilledNukaWorld;

extern const char* TESTrackedEvents_sMiscStatLocationsDiscovered_uValue_str;
extern const char* TESTrackedEvents_sMiscStatDungeonsCleared_uValue_str;
extern const char* TESTrackedEvents_sMiscStatDaysPassed_uValue_str;
extern const char* TESTrackedEvents_sMiscStatHoursSlept_uValue_str;
extern const char* TESTrackedEvents_sMiscStatHoursWaiting_uValue_str;
extern const char* TESTrackedEvents_sMiscStatCapsFound_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMostCapsCarried_uValue_str;
extern const char* TESTrackedEvents_sMiscStatJunkCollected_uValue_str;
extern const char* TESTrackedEvents_sMiscStatChestsLooted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSkillBooksRead_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFoodEaten_uValue_str;
extern const char* TESTrackedEvents_sMiscStatStimpaksTaken_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRadXTaken_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRadAwayTaken_uValue_str;
extern const char* TESTrackedEvents_sMiscStatChemsTaken_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFusionCoresConsumed_uValue_str;
extern const char* TESTrackedEvents_sMiscStatTimesAddicted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinesDisarmed_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPantsExploded_uValue_str;
extern const char* TESTrackedEvents_sMiscStatCorpsesEaten_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSpeechSuccesses_uValue_str;
extern const char* TESTrackedEvents_sMiscStatBobbleheadsCollected_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSandmanKills_uValue_str;
extern const char* TESTrackedEvents_sMiscStatParalyzingPunches_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRobotsDisabled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMysteriousStrangerVisits_uValue_str;
extern const char* TESTrackedEvents_sMiscStatInvestmentsMade_uValue_str;
extern const char* TESTrackedEvents_sMiscStatAnimalsFriended_uValue_str;
extern const char* TESTrackedEvents_sMiscStatWastelandWhispers_uValue_str;
extern const char* TESTrackedEvents_sMiscStatIntimidations_uValue_str;
extern const char* TESTrackedEvents_sMiscStatCoresEjected_uValue_str;
extern const char* TESTrackedEvents_sMiscStatBrightIdeas_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSurvivalLevelUps_uValue_str;
extern const char* TESTrackedEvents_sMiscStatDaysSurvived_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFatmanDeaths_uValue_str;
extern const char* TESTrackedEvents_sMiscStatQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMiscObjectivesCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMainQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSideQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatBoSQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatInstQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMMQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRRQuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatDLC01QuestsCompleted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPeopleKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatAnimalsKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatCreaturesKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRobotsKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSynthsKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatTurretsKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatLegendaryEnemiesKilled_uValue_str;
extern const char* TESTrackedEvents_sMiscStatCriticalStrikes_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSneakAttacks_uValue_str;
extern const char* TESTrackedEvents_sMiscStatBackstabs_uValue_str;
extern const char* TESTrackedEvents_sMiscStatWeaponsDisarmed_uValue_str;
extern const char* TESTrackedEvents_sMiscStatGrandSlams_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFitsOfRage_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMoneyShots_uValue_str;
extern const char* TESTrackedEvents_sMiscStatGrimReaperSprints_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFourLeafClovers_uValue_str;
extern const char* TESTrackedEvents_sMiscStatRicochets_uValue_str;
extern const char* TESTrackedEvents_sMiscStatWeaponsImproved_uValue_str;
extern const char* TESTrackedEvents_sMiscStatArmorImproved_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPlantsHarvested_uValue_str;
extern const char* TESTrackedEvents_sMiscStatChemsCrafted_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFoodCooked_uValue_str;
extern const char* TESTrackedEvents_sMiscStatWorkshopsUnlocked_uValue_str;
extern const char* TESTrackedEvents_sMiscStatItemsScrapped_uValue_str;
extern const char* TESTrackedEvents_sMiscStatObjectsBuilt_uValue_str;
extern const char* TESTrackedEvents_sMiscStatSupplyLinesCreated_uValue_str;
extern const char* TESTrackedEvents_sMiscStatLocksPicked_uValue_str;
extern const char* TESTrackedEvents_sMiscStatComputersHacked_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPocketsPicked_uValue_str;
extern const char* TESTrackedEvents_sMiscStatItemsStolen_uValue_str;
extern const char* TESTrackedEvents_sMiscStatAssaults_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMurders_uValue_str;
extern const char* TESTrackedEvents_sMiscStatTrespasses_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPeople_uValue_str;
extern const char* TESTrackedEvents_sMiscStatBuildings_uValue_str;
extern const char* TESTrackedEvents_sMiscStatPower_uValue_str;
extern const char* TESTrackedEvents_sMiscStatFood_uValue_str;
extern const char* TESTrackedEvents_sMiscStatWater_uValue_str;
extern const char* TESTrackedEvents_sMiscStatHappiness_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameRedMenace_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameAtomicCommand_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameZetaInvaders_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigamePipfall_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameJangles_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameGrognak_uValue_str;
extern const char* TESTrackedEvents_sMiscStatMinigameAutomatron_uValue_str;
extern const char* TESTrackedEvents_sPlayedFutureRetroHolotape_uValue_str;

void TESTrackedEvents_InstallStats() {
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strLocationsDiscovered, TESTrackedEvents_sMiscStatLocationsDiscovered_uValue_str, 0, true);  // Locations Discovered
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strDungeonsCleared, TESTrackedEvents_sMiscStatDungeonsCleared_uValue_str, 0, true);  // Locations Cleared
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strDaysPassed, TESTrackedEvents_sMiscStatDaysPassed_uValue_str, 0, true);  // Days Passed
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strHoursSlept, TESTrackedEvents_sMiscStatHoursSlept_uValue_str, 0, true);  // Hours Slept
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strHoursWaiting, TESTrackedEvents_sMiscStatHoursWaiting_uValue_str, 0, true);  // Hours Waiting
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strCapsFound, TESTrackedEvents_sMiscStatCapsFound_uValue_str, 0, true);  // Caps Found
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strMostCapsCarried, TESTrackedEvents_sMiscStatMostCapsCarried_uValue_str, 0, true);  // Most Caps Carried
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strJunkCollected, TESTrackedEvents_sMiscStatJunkCollected_uValue_str, 0, true);  // Junk Collected
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strChestsLooted, TESTrackedEvents_sMiscStatChestsLooted_uValue_str, 0, true);  // Chests Looted
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strSkillBooksRead, TESTrackedEvents_sMiscStatSkillBooksRead_uValue_str, 0, true);  // Magazines Found
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strFoodEaten, TESTrackedEvents_sMiscStatFoodEaten_uValue_str, 0, true);  // Food Eaten
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strStimpaksTaken, TESTrackedEvents_sMiscStatStimpaksTaken_uValue_str, 0, true);  // Stimpaks Taken
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strRadXTaken, TESTrackedEvents_sMiscStatRadXTaken_uValue_str, 0, true);  // Rad-X Taken
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strRadAwayTaken, TESTrackedEvents_sMiscStatRadAwayTaken_uValue_str, 0, true);  // RadAway Taken
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strChemsTaken, TESTrackedEvents_sMiscStatChemsTaken_uValue_str, 0, true);  // Chems Taken
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strFusionCoresConsumed, TESTrackedEvents_sMiscStatFusionCoresConsumed_uValue_str, 0, true);  // Fusion Cores Used
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strTimesAddicted, TESTrackedEvents_sMiscStatTimesAddicted_uValue_str, 0, true);  // Times Addicted
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strMinesDisarmed, TESTrackedEvents_sMiscStatMinesDisarmed_uValue_str, 0, true);  // Mines Disarmed
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strPantsExploded, TESTrackedEvents_sMiscStatPantsExploded_uValue_str, 0, true);  // Pants Exploded
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strCorpsesEaten, TESTrackedEvents_sMiscStatCorpsesEaten_uValue_str, 0, true);  // Corpses Eaten
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strSpeechSuccesses, TESTrackedEvents_sMiscStatSpeechSuccesses_uValue_str, 0, true);  // Persuasion Successes
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strBobbleheadsCollected, TESTrackedEvents_sMiscStatBobbleheadsCollected_uValue_str, 0, true);  // Bobbleheads Collected
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strSandmanKills, TESTrackedEvents_sMiscStatSandmanKills_uValue_str, 0, true);  // Sandman Kills
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strParalyzingPunches, TESTrackedEvents_sMiscStatParalyzingPunches_uValue_str, 0, true);  // Paralyzing Punches
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strRobotsDisabled, TESTrackedEvents_sMiscStatRobotsDisabled_uValue_str, 0, true);  // Robots Hacked
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strMysteriousStrangerVisits, TESTrackedEvents_sMiscStatMysteriousStrangerVisits_uValue_str, 0, true);  // Mysterious Stranger Visits
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strInvestmentsMade, TESTrackedEvents_sMiscStatInvestmentsMade_uValue_str, 0, true);  // Investments Made
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strAnimalsFriended, TESTrackedEvents_sMiscStatAnimalsFriended_uValue_str, 0, true);  // Animals Friended
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strWastelandWhispers, TESTrackedEvents_sMiscStatWastelandWhispers_uValue_str, 0, true);  // Wasteland Whispers
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strIntimidations, TESTrackedEvents_sMiscStatIntimidations_uValue_str, 0, true);  // Intimidations
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strCoresEjected, TESTrackedEvents_sMiscStatCoresEjected_uValue_str, 0, true);  // Cores Ejected
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strBrightIdeas, TESTrackedEvents_sMiscStatBrightIdeas_uValue_str, 0, true);  // Bright Ideas
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strSurvivalLevelUps, TESTrackedEvents_sMiscStatSurvivalLevelUps_uValue_str, 0, true);  // Levels Survived
    MiscStatManager_AddStat(MiscStatManager::MST_GENERAL, TESTrackedEvents_strDaysSurvived, TESTrackedEvents_sMiscStatDaysSurvived_uValue_str, 0, true);  // Days Survived
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strFatmanDeaths, TESTrackedEvents_sMiscStatFatmanDeaths_uValue_str, 0, true);  // Fatman Deaths
    MiscStatManager_AddStat(7, TESTrackedEvents_strGameDifficulty, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strSurvivalDenied, "", 0, true);
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strQuestsCompleted, TESTrackedEvents_sMiscStatQuestsCompleted_uValue_str, 0, true);  // Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strMiscObjectivesCompleted, TESTrackedEvents_sMiscStatMiscObjectivesCompleted_uValue_str, 0, true);  // Misc Objectives Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strMainQuestsCompleted, TESTrackedEvents_sMiscStatMainQuestsCompleted_uValue_str, 0, true);  // Main Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strSideQuestsCompleted, TESTrackedEvents_sMiscStatSideQuestsCompleted_uValue_str, 0, true);  // Side Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strBoSQuestsCompleted, TESTrackedEvents_sMiscStatBoSQuestsCompleted_uValue_str, 0, false);  // Brotherhood of Steel Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strInstQuestsCompleted, TESTrackedEvents_sMiscStatInstQuestsCompleted_uValue_str, 0, false);  // Institute Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strMMQuestsCompleted, TESTrackedEvents_sMiscStatMMQuestsCompleted_uValue_str, 0, false);  // Minutemen Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strRRQuestsCompleted, TESTrackedEvents_sMiscStatRRQuestsCompleted_uValue_str, 0, false);  // Railroad Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_QUEST, TESTrackedEvents_strDLC01QuestsCompleted, TESTrackedEvents_sMiscStatDLC01QuestsCompleted_uValue_str, 0, false);  // Automatron Quests Completed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strPeopleKilled, TESTrackedEvents_sMiscStatPeopleKilled_uValue_str, 0, true);  // People Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strAnimalsKilled, TESTrackedEvents_sMiscStatAnimalsKilled_uValue_str, 0, true);  // Animals Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strCreaturesKilled, TESTrackedEvents_sMiscStatCreaturesKilled_uValue_str, 0, true);  // Creatures Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strRobotsKilled, TESTrackedEvents_sMiscStatRobotsKilled_uValue_str, 0, true);  // Robots Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strSynthsKilled, TESTrackedEvents_sMiscStatSynthsKilled_uValue_str, 0, true);  // Synths Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strTurretsKilled, TESTrackedEvents_sMiscStatTurretsKilled_uValue_str, 0, true);  // Turrets Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strLegendaryEnemiesKilled, TESTrackedEvents_sMiscStatLegendaryEnemiesKilled_uValue_str, 0, true);  // Legendary Enemies Killed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strCriticalStrikes, TESTrackedEvents_sMiscStatCriticalStrikes_uValue_str, 0, true);  // Critical Strikes
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strSneakAttacks, TESTrackedEvents_sMiscStatSneakAttacks_uValue_str, 0, true);  // Sneak Attacks
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strBackstabs, TESTrackedEvents_sMiscStatBackstabs_uValue_str, 0, true);  // Backstabs
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strWeaponsDisarmed, TESTrackedEvents_sMiscStatWeaponsDisarmed_uValue_str, 0, true);  // Weapons Disarmed
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strGrandSlams, TESTrackedEvents_sMiscStatGrandSlams_uValue_str, 0, true);  // Grand Slams
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strFitsOfRage, TESTrackedEvents_sMiscStatFitsOfRage_uValue_str, 0, true);  // Fits of Rage
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strMoneyShots, TESTrackedEvents_sMiscStatMoneyShots_uValue_str, 0, true);  // Money Shots
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strGrimReaperSprints, TESTrackedEvents_sMiscStatGrimReaperSprints_uValue_str, 0, true);  // Grim Reaper Sprints
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strFourLeafClovers, TESTrackedEvents_sMiscStatFourLeafClovers_uValue_str, 0, true);  // Four Leaf Clovers
    MiscStatManager_AddStat(MiscStatManager::MST_COMBAT, TESTrackedEvents_strRicochets, TESTrackedEvents_sMiscStatRicochets_uValue_str, 0, true);  // Ricochets
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strWeaponsImproved, TESTrackedEvents_sMiscStatWeaponsImproved_uValue_str, 0, true);  // Weapon Mods Created
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strArmorImproved, TESTrackedEvents_sMiscStatArmorImproved_uValue_str, 0, true);  // Armor Mods Created
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strPlantsHarvested, TESTrackedEvents_sMiscStatPlantsHarvested_uValue_str, 0, true);  // Plants Harvested
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strChemsCrafted, TESTrackedEvents_sMiscStatChemsCrafted_uValue_str, 0, true);  // Chems Crafted
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strFoodCooked, TESTrackedEvents_sMiscStatFoodCooked_uValue_str, 0, true);  // Food Cooked
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strWorkshopsUnlocked, TESTrackedEvents_sMiscStatWorkshopsUnlocked_uValue_str, 0, true);  // Workshops Unlocked
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strItemsScrapped, TESTrackedEvents_sMiscStatItemsScrapped_uValue_str, 0, true);  // Items Scrapped
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strObjectsBuilt, TESTrackedEvents_sMiscStatObjectsBuilt_uValue_str, 0, true);  // Objects Built
    MiscStatManager_AddStat(MiscStatManager::MST_CRAFTING, TESTrackedEvents_strSupplyLinesCreated, TESTrackedEvents_sMiscStatSupplyLinesCreated_uValue_str, 0, true);  // Supply Lines Created
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strLocksPicked, TESTrackedEvents_sMiscStatLocksPicked_uValue_str, 0, true);  // Locks Picked
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strComputersHacked, TESTrackedEvents_sMiscStatComputersHacked_uValue_str, 0, true);  // Computers Hacked
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strPocketsPicked, TESTrackedEvents_sMiscStatPocketsPicked_uValue_str, 0, true);  // Pockets Picked
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strItemsStolen, TESTrackedEvents_sMiscStatItemsStolen_uValue_str, 0, true);  // Items Stolen
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strAssaults, TESTrackedEvents_sMiscStatAssaults_uValue_str, 0, true);  // Assaults
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strMurders, TESTrackedEvents_sMiscStatMurders_uValue_str, 0, true);  // Murders
    MiscStatManager_AddStat(MiscStatManager::MST_CRIME, TESTrackedEvents_strTrespasses, TESTrackedEvents_sMiscStatTrespasses_uValue_str, 0, true);  // Trespasses
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strPeople, TESTrackedEvents_sMiscStatPeople_uValue_str, 0, true);  // People
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strBuildings, TESTrackedEvents_sMiscStatBuildings_uValue_str, 0, true);  // Buildings
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strPower, TESTrackedEvents_sMiscStatPower_uValue_str, 0, true);  // Power
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strFood, TESTrackedEvents_sMiscStatFood_uValue_str, 0, true);  // Food
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strWater, TESTrackedEvents_sMiscStatWater_uValue_str, 0, true);  // Water
    MiscStatManager_AddStat(MiscStatManager::MST_SANCTUARY, TESTrackedEvents_strHappiness, TESTrackedEvents_sMiscStatHappiness_uValue_str, 0, true);  // Happiness
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameRedMenace, TESTrackedEvents_sMiscStatMinigameRedMenace_uValue_str, 0, true);  // HSRedMenace
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameAtomicCommand, TESTrackedEvents_sMiscStatMinigameAtomicCommand_uValue_str, 0, true);  // HSAtomicCommand
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameZetaInvaders, TESTrackedEvents_sMiscStatMinigameZetaInvaders_uValue_str, 0, true);  // HSZetaInvaders
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigamePipfall, TESTrackedEvents_sMiscStatMinigamePipfall_uValue_str, 0, true);  // HSPipfall
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameJangles, TESTrackedEvents_sMiscStatMinigameJangles_uValue_str, 0, true);  // HSJangles
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameGrognak, TESTrackedEvents_sMiscStatMinigameGrognak_uValue_str, 0, true);  // HSGrognak
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strMinigameAutomatron, TESTrackedEvents_sMiscStatMinigameAutomatron_uValue_str, 0, true);  // HSAutomatron
    MiscStatManager_AddStat(MiscStatManager::MST_NOT_SHOWN, TESTrackedEvents_strPlayedFutureRetroHolotape, TESTrackedEvents_sPlayedFutureRetroHolotape_uValue_str, 0, true);  // PlayedFutureRetroHolotape
    MiscStatManager_AddStat(7, TESTrackedEvents_strRobotsImproved, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strLocationsDiscoveredDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strCreaturesKilledDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strItemsCraftedDLC03, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strNukaColaFlavorsCreated, "", 0, true);
    MiscStatManager_AddStat(7, TESTrackedEvents_strCreaturesKilledNukaWorld, "", 0, true);
}
}   // namespace ns_TESTrackedEvents_InstallStats

// @f4 0x1429b5610  shared/misc/TESTrackedStats.cpp:152
namespace ns_init_TESTrackedEvents_sMiscStatAnimalsFriended {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatAnimalsFriended[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatAnimalsFriended();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatAnimalsFriended; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsFriended() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatAnimalsFriended);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatAnimalsFriended);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatAnimalsFriended

// @f4 0x1429b5670  shared/misc/TESTrackedStats.cpp:171
namespace ns_init_TESTrackedEvents_sMiscStatAnimalsKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatAnimalsKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatAnimalsKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatAnimalsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatAnimalsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatAnimalsKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatAnimalsKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatAnimalsKilled

// @f4 0x1429b56d0  shared/misc/TESTrackedStats.cpp:189
namespace ns_init_TESTrackedEvents_sMiscStatArmorImproved {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatArmorImproved[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatArmorImproved();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatArmorImproved; registers the game setting and its exit handler.
int RegisterSMiscStatArmorImproved() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatArmorImproved);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatArmorImproved);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatArmorImproved

// @f4 0x1429b5730  shared/misc/TESTrackedStats.cpp:202
namespace ns_init_TESTrackedEvents_sMiscStatAssaults {
struct GameSetting;

struct GameSettings
{
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_GameSettingCollection_pCollection;
extern GameSetting TESTrackedEvents_sMiscStatAssaults;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatAssaults();
int atexit_atonexit(void (*cleanup)());

int init_TESTrackedEvents_sMiscStatAssaults()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESTrackedEvents_sMiscStatAssaults);
    *context = previous;

    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatAssaults);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatAssaults

// @f4 0x1429b5790  shared/misc/TESTrackedStats.cpp:179
namespace ns_init_TESTrackedEvents_sMiscStatBackstabs {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBackstabs[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatBackstabs();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatBackstabs; registers the game setting and its exit handler.
int RegisterSMiscStatBackstabs() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatBackstabs);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatBackstabs);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatBackstabs

// @f4 0x1429b57f0  shared/misc/TESTrackedStats.cpp:164
namespace ns_init_TESTrackedEvents_sMiscStatBoSQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBoSQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatBoSQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatBoSQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatBoSQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatBoSQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatBoSQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatBoSQuestsCompleted

// @f4 0x1429b5850  shared/misc/TESTrackedStats.cpp:146
namespace ns_init_TESTrackedEvents_sMiscStatBobbleheadsCollected {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBobbleheadsCollected[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatBobbleheadsCollected();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatBobbleheadsCollected; registers the game setting and its exit handler.
int RegisterSMiscStatBobbleheadsCollected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatBobbleheadsCollected);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatBobbleheadsCollected);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatBobbleheadsCollected

// @f4 0x1429b58b0  shared/misc/TESTrackedStats.cpp:156
namespace ns_init_TESTrackedEvents_sMiscStatBrightIdeas {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBrightIdeas[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatBrightIdeas();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatBrightIdeas; registers the game setting and its exit handler.
int RegisterSMiscStatBrightIdeas() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatBrightIdeas);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatBrightIdeas);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatBrightIdeas

// @f4 0x1429b5910  shared/misc/TESTrackedStats.cpp:209
namespace ns_init_TESTrackedEvents_sMiscStatBuildings {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatBuildings[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatBuildings();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatBuildings; registers the game setting and its exit handler.
int RegisterSMiscStatBuildings() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatBuildings);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatBuildings);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatBuildings

// @f4 0x1429b5970  shared/misc/TESTrackedStats.cpp:130
namespace ns_init_TESTrackedEvents_sMiscStatCapsFound {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCapsFound[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatCapsFound();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatCapsFound; registers the game setting and its exit handler.
int RegisterSMiscStatCapsFound() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatCapsFound);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatCapsFound);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatCapsFound

// @f4 0x1429b59d0  shared/misc/TESTrackedStats.cpp:191
namespace ns_init_TESTrackedEvents_sMiscStatChemsCrafted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChemsCrafted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatChemsCrafted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatChemsCrafted; registers the game setting and its exit handler.
int RegisterSMiscStatChemsCrafted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatChemsCrafted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatChemsCrafted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatChemsCrafted

// @f4 0x1429b5a30  shared/misc/TESTrackedStats.cpp:139
namespace ns_init_TESTrackedEvents_sMiscStatChemsTaken {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChemsTaken[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatChemsTaken();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatChemsTaken; registers the game setting and its exit handler.
int RegisterSMiscStatChemsTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatChemsTaken);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatChemsTaken);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatChemsTaken

// @f4 0x1429b5a90  shared/misc/TESTrackedStats.cpp:133
namespace ns_init_TESTrackedEvents_sMiscStatChestsLooted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatChestsLooted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatChestsLooted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatChestsLooted; registers the game setting and its exit handler.
int RegisterSMiscStatChestsLooted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatChestsLooted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatChestsLooted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatChestsLooted

// @f4 0x1429b5af0  shared/misc/TESTrackedStats.cpp:200
namespace ns_init_TESTrackedEvents_sMiscStatComputersHacked {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatComputersHacked[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatComputersHacked();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatComputersHacked; registers the game setting and its exit handler.
int RegisterSMiscStatComputersHacked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatComputersHacked);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatComputersHacked);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatComputersHacked

// @f4 0x1429b5b50  shared/misc/TESTrackedStats.cpp:155
namespace ns_init_TESTrackedEvents_sMiscStatCoresEjected {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCoresEjected[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatCoresEjected();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatCoresEjected; registers the game setting and its exit handler.
int RegisterSMiscStatCoresEjected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatCoresEjected);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatCoresEjected);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatCoresEjected

// @f4 0x1429b5bb0  shared/misc/TESTrackedStats.cpp:144
namespace ns_init_TESTrackedEvents_sMiscStatCorpsesEaten {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCorpsesEaten[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatCorpsesEaten();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatCorpsesEaten; registers the game setting and its exit handler.
int RegisterSMiscStatCorpsesEaten() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatCorpsesEaten);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatCorpsesEaten);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatCorpsesEaten

// @f4 0x1429b5c10  shared/misc/TESTrackedStats.cpp:172
namespace ns_init_TESTrackedEvents_sMiscStatCreaturesKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatCreaturesKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatCreaturesKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatCreaturesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatCreaturesKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatCreaturesKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatCreaturesKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatCreaturesKilled

// @f4 0x1429b5c70  shared/misc/TESTrackedStats.cpp:177
namespace ns_init_TESTrackedEvents_sMiscStatCriticalStrikes {
struct GameSetting;

struct GameSettings {
    virtual void Destroy();
    virtual void Add(GameSetting* setting);
};

extern __declspec(thread) int32_t etMemContextS;
extern GameSettings* SettingT_GameSettingCollection_pCollection;
extern GameSetting TESTrackedEvents_sMiscStatCriticalStrikes;

extern void SettingT_GameSettingCollection_InitCollection();
extern void atexit_TESTrackedEvents_sMiscStatCriticalStrikes();
extern int atexit_atonexit(void (*cleanup)());

int init_TESTrackedEvents_sMiscStatCriticalStrikes() {
    int32_t* context = &etMemContextS;
    const int32_t previous = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESTrackedEvents_sMiscStatCriticalStrikes);
    *context = previous;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatCriticalStrikes);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatCriticalStrikes

// @f4 0x1429b5cd0  shared/misc/TESTrackedStats.cpp:168
namespace ns_init_TESTrackedEvents_sMiscStatDLC01QuestsCompleted {
struct RegistrationEntry;

struct RegistrationList
{
    virtual void Clear();
    virtual void Add(RegistrationEntry* entry);
};

extern RegistrationList* SettingT_GameSettingCollection_pCollection;
extern RegistrationEntry TESTrackedEvents_sMiscStatDLC01QuestsCompleted;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatDLC01QuestsCompleted();
int atexit_atonexit(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

int init_TESTrackedEvents_sMiscStatDLC01QuestsCompleted()
{
    AllocationContextScope scope;
    scope.Enter(0x63);
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
    scope.Leave();
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatDLC01QuestsCompleted

// @f4 0x1429b5d30  shared/misc/TESTrackedStats.cpp:127
namespace ns_init_TESTrackedEvents_sMiscStatDaysPassed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatDaysPassed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatDaysPassed();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatDaysPassed; registers the game setting and its exit handler.
int RegisterSMiscStatDaysPassed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatDaysPassed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatDaysPassed);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatDaysPassed

// @f4 0x1429b5d90  shared/misc/TESTrackedStats.cpp:158
namespace ns_init_TESTrackedEvents_sMiscStatDaysSurvived {
extern __declspec(thread) uint32_t etMemContextS;

class StaticRegistry
{
public:
    virtual void Unknown0();
    virtual void Register(void* entry);
};

extern StaticRegistry* SettingT_GameSettingCollection_pCollection;
extern char TESTrackedEvents_sMiscStatDaysSurvived[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatDaysSurvived();
int atexit_atonexit(void (*func)());

// src: reasoned name (static initializer: registers an entry under a scoped thread context, then queues its cleanup)
void RegisterStaticEntry()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatDaysSurvived);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_TESTrackedEvents_sMiscStatDaysSurvived);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatDaysSurvived

// @f4 0x1429b5df0  shared/misc/TESTrackedStats.cpp:126
namespace ns_init_TESTrackedEvents_sMiscStatDungeonsCleared {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatDungeonsCleared[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatDungeonsCleared();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatDungeonsCleared; registers the game setting and its exit handler.
int RegisterSMiscStatDungeonsCleared() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatDungeonsCleared);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatDungeonsCleared);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatDungeonsCleared

// @f4 0x1429b5e50  shared/misc/TESTrackedStats.cpp:206
namespace ns_init_TESTrackedEvents_sMiscStatFatmanDeaths {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFatmanDeaths[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFatmanDeaths();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFatmanDeaths; registers the game setting and its exit handler.
int RegisterSMiscStatFatmanDeaths() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFatmanDeaths);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFatmanDeaths);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFatmanDeaths

// @f4 0x1429b5eb0  shared/misc/TESTrackedStats.cpp:182
namespace ns_init_TESTrackedEvents_sMiscStatFitsOfRage {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFitsOfRage[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFitsOfRage();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFitsOfRage; registers the game setting and its exit handler.
int RegisterSMiscStatFitsOfRage() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFitsOfRage);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFitsOfRage);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFitsOfRage

// @f4 0x1429b5f10  shared/misc/TESTrackedStats.cpp:211
namespace ns_init_TESTrackedEvents_sMiscStatFood {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFood[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFood();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFood; registers the game setting and its exit handler.
int RegisterSMiscStatFood() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFood);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFood);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFood

// @f4 0x1429b5f70  shared/misc/TESTrackedStats.cpp:192
namespace ns_init_TESTrackedEvents_sMiscStatFoodCooked {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFoodCooked[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFoodCooked();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFoodCooked; registers the game setting and its exit handler.
int RegisterSMiscStatFoodCooked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFoodCooked);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFoodCooked);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFoodCooked

// @f4 0x1429b5fd0  shared/misc/TESTrackedStats.cpp:135
namespace ns_init_TESTrackedEvents_sMiscStatFoodEaten {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFoodEaten[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFoodEaten();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFoodEaten; registers the game setting and its exit handler.
int RegisterSMiscStatFoodEaten() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFoodEaten);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFoodEaten);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFoodEaten

// @f4 0x1429b6030  shared/misc/TESTrackedStats.cpp:185
namespace ns_init_TESTrackedEvents_sMiscStatFourLeafClovers {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFourLeafClovers[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFourLeafClovers();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFourLeafClovers; registers the game setting and its exit handler.
int RegisterSMiscStatFourLeafClovers() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFourLeafClovers);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFourLeafClovers);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFourLeafClovers

// @f4 0x1429b6090  shared/misc/TESTrackedStats.cpp:140
namespace ns_init_TESTrackedEvents_sMiscStatFusionCoresConsumed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatFusionCoresConsumed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatFusionCoresConsumed();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatFusionCoresConsumed; registers the game setting and its exit handler.
int RegisterSMiscStatFusionCoresConsumed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatFusionCoresConsumed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatFusionCoresConsumed);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatFusionCoresConsumed

// @f4 0x1429b60f0  shared/misc/TESTrackedStats.cpp:181
namespace ns_init_TESTrackedEvents_sMiscStatGrandSlams {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatGrandSlams[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatGrandSlams();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatGrandSlams; registers the game setting and its exit handler.
int RegisterSMiscStatGrandSlams() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatGrandSlams);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatGrandSlams);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatGrandSlams

// @f4 0x1429b6150  shared/misc/TESTrackedStats.cpp:184
namespace ns_init_TESTrackedEvents_sMiscStatGrimReaperSprints {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatGrimReaperSprints[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatGrimReaperSprints();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatGrimReaperSprints; registers the game setting and its exit handler.
int RegisterSMiscStatGrimReaperSprints() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatGrimReaperSprints);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatGrimReaperSprints);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatGrimReaperSprints

// @f4 0x1429b61b0  shared/misc/TESTrackedStats.cpp:213
namespace ns_init_TESTrackedEvents_sMiscStatHappiness {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHappiness[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatHappiness();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatHappiness; registers the game setting and its exit handler.
int RegisterSMiscStatHappiness() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatHappiness);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatHappiness);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatHappiness

// @f4 0x1429b6210  shared/misc/TESTrackedStats.cpp:128
namespace ns_init_TESTrackedEvents_sMiscStatHoursSlept {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHoursSlept[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatHoursSlept();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatHoursSlept; registers the game setting and its exit handler.
int RegisterSMiscStatHoursSlept() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatHoursSlept);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatHoursSlept);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatHoursSlept

// @f4 0x1429b6270  shared/misc/TESTrackedStats.cpp:129
namespace ns_init_TESTrackedEvents_sMiscStatHoursWaiting {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatHoursWaiting[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatHoursWaiting();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatHoursWaiting; registers the game setting and its exit handler.
int RegisterSMiscStatHoursWaiting() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatHoursWaiting);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatHoursWaiting);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatHoursWaiting

// @f4 0x1429b62d0  shared/misc/TESTrackedStats.cpp:165
namespace ns_init_TESTrackedEvents_sMiscStatInstQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatInstQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatInstQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatInstQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatInstQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatInstQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatInstQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatInstQuestsCompleted

// @f4 0x1429b6330  shared/misc/TESTrackedStats.cpp:154
namespace ns_init_TESTrackedEvents_sMiscStatIntimidations {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatIntimidations[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatIntimidations();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatIntimidations; registers the game setting and its exit handler.
int RegisterSMiscStatIntimidations() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatIntimidations);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatIntimidations);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatIntimidations

// @f4 0x1429b6390  shared/misc/TESTrackedStats.cpp:151
namespace ns_init_TESTrackedEvents_sMiscStatInvestmentsMade {
struct Registry;
struct Registration;
struct Registry
{
    virtual ~Registry();
    virtual void Add(Registration* registration);
};

extern __declspec(thread) int32_t etMemContextS;
extern Registry* SettingT_GameSettingCollection_pCollection;
extern Registration TESTrackedEvents_sMiscStatInvestmentsMade;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatInvestmentsMade();
int atexit_atonexit(void (*cleanup)());

int init_TESTrackedEvents_sMiscStatInvestmentsMade()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESTrackedEvents_sMiscStatInvestmentsMade);
    etMemContextS = previousContext;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatInvestmentsMade);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatInvestmentsMade

// @f4 0x1429b63f0  shared/misc/TESTrackedStats.cpp:194
namespace ns_init_TESTrackedEvents_sMiscStatItemsScrapped {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatItemsScrapped[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatItemsScrapped();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatItemsScrapped; registers the game setting and its exit handler.
int RegisterSMiscStatItemsScrapped() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatItemsScrapped);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatItemsScrapped);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatItemsScrapped

// @f4 0x1429b6450  shared/misc/TESTrackedStats.cpp:201
namespace ns_init_TESTrackedEvents_sMiscStatItemsStolen {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatItemsStolen[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatItemsStolen();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatItemsStolen; registers the game setting and its exit handler.
int RegisterSMiscStatItemsStolen() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatItemsStolen);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatItemsStolen);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatItemsStolen

// @f4 0x1429b64b0  shared/misc/TESTrackedStats.cpp:132
namespace ns_init_TESTrackedEvents_sMiscStatJunkCollected {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatJunkCollected[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatJunkCollected();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatJunkCollected; registers the game setting and its exit handler.
int RegisterSMiscStatJunkCollected() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatJunkCollected);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatJunkCollected);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatJunkCollected

// @f4 0x1429b6510  shared/misc/TESTrackedStats.cpp:176
namespace ns_init_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLegendaryEnemiesKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatLegendaryEnemiesKilled; registers the game setting and its exit handler.
int RegisterSMiscStatLegendaryEnemiesKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled

// @f4 0x1429b6570  shared/misc/TESTrackedStats.cpp:125
namespace ns_init_TESTrackedEvents_sMiscStatLocationsDiscovered {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLocationsDiscovered[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatLocationsDiscovered();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatLocationsDiscovered; registers the game setting and its exit handler.
int RegisterSMiscStatLocationsDiscovered() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatLocationsDiscovered);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatLocationsDiscovered);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatLocationsDiscovered

// @f4 0x1429b65d0  shared/misc/TESTrackedStats.cpp:198
namespace ns_init_TESTrackedEvents_sMiscStatLocksPicked {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatLocksPicked[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatLocksPicked();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatLocksPicked; registers the game setting and its exit handler.
int RegisterSMiscStatLocksPicked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatLocksPicked);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatLocksPicked);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatLocksPicked

// @f4 0x1429b6630  shared/misc/TESTrackedStats.cpp:166
namespace ns_init_TESTrackedEvents_sMiscStatMMQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMMQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMMQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMMQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMMQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMMQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMMQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMMQuestsCompleted

// @f4 0x1429b6690  shared/misc/TESTrackedStats.cpp:162
namespace ns_init_TESTrackedEvents_sMiscStatMainQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMainQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMainQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMainQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMainQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMainQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMainQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMainQuestsCompleted

// @f4 0x1429b66f0  shared/misc/TESTrackedStats.cpp:142
namespace ns_init_TESTrackedEvents_sMiscStatMinesDisarmed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinesDisarmed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinesDisarmed();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinesDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatMinesDisarmed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinesDisarmed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinesDisarmed);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinesDisarmed

// @f4 0x1429b6750  shared/misc/TESTrackedStats.cpp:216
namespace ns_init_TESTrackedEvents_sMiscStatMinigameAtomicCommand {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameAtomicCommand[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameAtomicCommand();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigameAtomicCommand; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameAtomicCommand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigameAtomicCommand);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameAtomicCommand);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameAtomicCommand

// @f4 0x1429b67b0  shared/misc/TESTrackedStats.cpp:221
namespace ns_init_TESTrackedEvents_sMiscStatMinigameAutomatron {
struct Registration;
extern Registration TESTrackedEvents_sMiscStatMinigameAutomatron;

struct RegistrationList
{
    virtual ~RegistrationList();
    virtual void Add(Registration* entry);
};

extern RegistrationList* SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameAutomatron();
int atexit_atonexit(void (*cleanup)());

struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void init_TESTrackedEvents_sMiscStatMinigameAutomatron()
{
    AllocationContext context;
    context.Enter(0x63);
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&TESTrackedEvents_sMiscStatMinigameAutomatron);
    context.Leave();
    atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameAutomatron);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameAutomatron

// @f4 0x1429b6810  shared/misc/TESTrackedStats.cpp:220
namespace ns_init_TESTrackedEvents_sMiscStatMinigameGrognak {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameGrognak[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameGrognak();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigameGrognak; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameGrognak() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigameGrognak);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameGrognak);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameGrognak

// @f4 0x1429b6870  shared/misc/TESTrackedStats.cpp:219
namespace ns_init_TESTrackedEvents_sMiscStatMinigameJangles {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameJangles[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameJangles();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigameJangles; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameJangles() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigameJangles);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameJangles);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameJangles

// @f4 0x1429b68d0  shared/misc/TESTrackedStats.cpp:218
namespace ns_init_TESTrackedEvents_sMiscStatMinigamePipfall {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigamePipfall[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigamePipfall();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigamePipfall; registers the game setting and its exit handler.
int RegisterSMiscStatMinigamePipfall() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigamePipfall);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigamePipfall);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigamePipfall

// @f4 0x1429b6930  shared/misc/TESTrackedStats.cpp:215
namespace ns_init_TESTrackedEvents_sMiscStatMinigameRedMenace {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameRedMenace[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameRedMenace();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigameRedMenace; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameRedMenace() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigameRedMenace);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameRedMenace);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameRedMenace

// @f4 0x1429b6990  shared/misc/TESTrackedStats.cpp:217
namespace ns_init_TESTrackedEvents_sMiscStatMinigameZetaInvaders {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMinigameZetaInvaders[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMinigameZetaInvaders();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMinigameZetaInvaders; registers the game setting and its exit handler.
int RegisterSMiscStatMinigameZetaInvaders() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMinigameZetaInvaders);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMinigameZetaInvaders);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMinigameZetaInvaders

// @f4 0x1429b69f0  shared/misc/TESTrackedStats.cpp:161
namespace ns_init_TESTrackedEvents_sMiscStatMiscObjectivesCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMiscObjectivesCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMiscObjectivesCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMiscObjectivesCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatMiscObjectivesCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMiscObjectivesCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMiscObjectivesCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMiscObjectivesCompleted

// @f4 0x1429b6a50  shared/misc/TESTrackedStats.cpp:183
namespace ns_init_TESTrackedEvents_sMiscStatMoneyShots {
struct GameSetting;
struct GameSettingCollection
{
    virtual void Destroy();
    virtual void Register(GameSetting* setting);
};

extern GameSetting TESTrackedEvents_sMiscStatMoneyShots;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMoneyShots();
void atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_sMiscStatMoneyShots()
{
    int32_t* context = &etMemContextS;
    int32_t previous = etMemContextS;
    *context = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&TESTrackedEvents_sMiscStatMoneyShots);
    *context = previous;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMoneyShots);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMoneyShots

// @f4 0x1429b6ab0  shared/misc/TESTrackedStats.cpp:131
namespace ns_init_TESTrackedEvents_sMiscStatMostCapsCarried {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMostCapsCarried[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMostCapsCarried();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMostCapsCarried; registers the game setting and its exit handler.
int RegisterSMiscStatMostCapsCarried() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMostCapsCarried);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMostCapsCarried);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMostCapsCarried

// @f4 0x1429b6b10  shared/misc/TESTrackedStats.cpp:203
namespace ns_init_TESTrackedEvents_sMiscStatMurders {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMurders[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMurders();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMurders; registers the game setting and its exit handler.
int RegisterSMiscStatMurders() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMurders);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMurders);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMurders

// @f4 0x1429b6b70  shared/misc/TESTrackedStats.cpp:150
namespace ns_init_TESTrackedEvents_sMiscStatMysteriousStrangerVisits {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatMysteriousStrangerVisits[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatMysteriousStrangerVisits();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatMysteriousStrangerVisits; registers the game setting and its exit handler.
int RegisterSMiscStatMysteriousStrangerVisits() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatMysteriousStrangerVisits);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatMysteriousStrangerVisits);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatMysteriousStrangerVisits

// @f4 0x1429b6bd0  shared/misc/TESTrackedStats.cpp:195
namespace ns_init_TESTrackedEvents_sMiscStatObjectsBuilt {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatObjectsBuilt[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatObjectsBuilt();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatObjectsBuilt; registers the game setting and its exit handler.
int RegisterSMiscStatObjectsBuilt() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatObjectsBuilt);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatObjectsBuilt);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatObjectsBuilt

// @f4 0x1429b6c30  shared/misc/TESTrackedStats.cpp:143
namespace ns_init_TESTrackedEvents_sMiscStatPantsExploded {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPantsExploded[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPantsExploded();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPantsExploded; registers the game setting and its exit handler.
int RegisterSMiscStatPantsExploded() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPantsExploded);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPantsExploded);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPantsExploded

// @f4 0x1429b6c90  shared/misc/TESTrackedStats.cpp:148
namespace ns_init_TESTrackedEvents_sMiscStatParalyzingPunches {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatParalyzingPunches[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatParalyzingPunches();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatParalyzingPunches; registers the game setting and its exit handler.
int RegisterSMiscStatParalyzingPunches() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatParalyzingPunches);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatParalyzingPunches);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatParalyzingPunches

// @f4 0x1429b6cf0  shared/misc/TESTrackedStats.cpp:208
namespace ns_init_TESTrackedEvents_sMiscStatPeople {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPeople[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPeople();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPeople; registers the game setting and its exit handler.
int RegisterSMiscStatPeople() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPeople);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPeople);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPeople

// @f4 0x1429b6d50  shared/misc/TESTrackedStats.cpp:170
namespace ns_init_TESTrackedEvents_sMiscStatPeopleKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPeopleKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPeopleKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPeopleKilled; registers the game setting and its exit handler.
int RegisterSMiscStatPeopleKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPeopleKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPeopleKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPeopleKilled

// @f4 0x1429b6db0  shared/misc/TESTrackedStats.cpp:190
namespace ns_init_TESTrackedEvents_sMiscStatPlantsHarvested {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPlantsHarvested[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPlantsHarvested();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPlantsHarvested; registers the game setting and its exit handler.
int RegisterSMiscStatPlantsHarvested() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPlantsHarvested);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPlantsHarvested);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPlantsHarvested

// @f4 0x1429b6e10  shared/misc/TESTrackedStats.cpp:199
namespace ns_init_TESTrackedEvents_sMiscStatPocketsPicked {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPocketsPicked[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPocketsPicked();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPocketsPicked; registers the game setting and its exit handler.
int RegisterSMiscStatPocketsPicked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPocketsPicked);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPocketsPicked);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPocketsPicked

// @f4 0x1429b6e70  shared/misc/TESTrackedStats.cpp:210
namespace ns_init_TESTrackedEvents_sMiscStatPower {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatPower[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatPower();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatPower; registers the game setting and its exit handler.
int RegisterSMiscStatPower() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatPower);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatPower);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatPower

// @f4 0x1429b6ed0  shared/misc/TESTrackedStats.cpp:160
namespace ns_init_TESTrackedEvents_sMiscStatQuestsCompleted {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_GameSettingCollection_pCollection;
extern Registration TESTrackedEvents_sMiscStatQuestsCompleted;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatQuestsCompleted();
void atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_sMiscStatQuestsCompleted()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&TESTrackedEvents_sMiscStatQuestsCompleted);
    etMemContextS = previousContext;
    atexit_atonexit(atexit_TESTrackedEvents_sMiscStatQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatQuestsCompleted

// @f4 0x1429b6f30  shared/misc/TESTrackedStats.cpp:167
namespace ns_init_TESTrackedEvents_sMiscStatRRQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRRQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRRQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRRQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatRRQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRRQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRRQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRRQuestsCompleted

// @f4 0x1429b6f90  shared/misc/TESTrackedStats.cpp:138
namespace ns_init_TESTrackedEvents_sMiscStatRadAwayTaken {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRadAwayTaken[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRadAwayTaken();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRadAwayTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadAwayTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRadAwayTaken);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRadAwayTaken);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRadAwayTaken

// @f4 0x1429b6ff0  shared/misc/TESTrackedStats.cpp:137
namespace ns_init_TESTrackedEvents_sMiscStatRadXTaken {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRadXTaken[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRadXTaken();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRadXTaken; registers the game setting and its exit handler.
int RegisterSMiscStatRadXTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRadXTaken);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRadXTaken);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRadXTaken

// @f4 0x1429b7050  shared/misc/TESTrackedStats.cpp:186
namespace ns_init_TESTrackedEvents_sMiscStatRicochets {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRicochets[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRicochets();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRicochets; registers the game setting and its exit handler.
int RegisterSMiscStatRicochets() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRicochets);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRicochets);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRicochets

// @f4 0x1429b70b0  shared/misc/TESTrackedStats.cpp:149
namespace ns_init_TESTrackedEvents_sMiscStatRobotsDisabled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRobotsDisabled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRobotsDisabled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRobotsDisabled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsDisabled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRobotsDisabled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRobotsDisabled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRobotsDisabled

// @f4 0x1429b7110  shared/misc/TESTrackedStats.cpp:173
namespace ns_init_TESTrackedEvents_sMiscStatRobotsKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatRobotsKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatRobotsKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatRobotsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatRobotsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatRobotsKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatRobotsKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatRobotsKilled

// @f4 0x1429b7170  shared/misc/TESTrackedStats.cpp:147
namespace ns_init_TESTrackedEvents_sMiscStatSandmanKills {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSandmanKills[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSandmanKills();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSandmanKills; registers the game setting and its exit handler.
int RegisterSMiscStatSandmanKills() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSandmanKills);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSandmanKills);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSandmanKills

// @f4 0x1429b71d0  shared/misc/TESTrackedStats.cpp:163
namespace ns_init_TESTrackedEvents_sMiscStatSideQuestsCompleted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSideQuestsCompleted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSideQuestsCompleted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSideQuestsCompleted; registers the game setting and its exit handler.
int RegisterSMiscStatSideQuestsCompleted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSideQuestsCompleted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSideQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSideQuestsCompleted

// @f4 0x1429b7230  shared/misc/TESTrackedStats.cpp:134
namespace ns_init_TESTrackedEvents_sMiscStatSkillBooksRead {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSkillBooksRead[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSkillBooksRead();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSkillBooksRead; registers the game setting and its exit handler.
int RegisterSMiscStatSkillBooksRead() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSkillBooksRead);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSkillBooksRead);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSkillBooksRead

// @f4 0x1429b7290  shared/misc/TESTrackedStats.cpp:178
namespace ns_init_TESTrackedEvents_sMiscStatSneakAttacks {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSneakAttacks[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSneakAttacks();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSneakAttacks; registers the game setting and its exit handler.
int RegisterSMiscStatSneakAttacks() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSneakAttacks);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSneakAttacks);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSneakAttacks

// @f4 0x1429b72f0  shared/misc/TESTrackedStats.cpp:145
namespace ns_init_TESTrackedEvents_sMiscStatSpeechSuccesses {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSpeechSuccesses[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSpeechSuccesses();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSpeechSuccesses; registers the game setting and its exit handler.
int RegisterSMiscStatSpeechSuccesses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSpeechSuccesses);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSpeechSuccesses);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSpeechSuccesses

// @f4 0x1429b7350  shared/misc/TESTrackedStats.cpp:136
namespace ns_init_TESTrackedEvents_sMiscStatStimpaksTaken {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatStimpaksTaken[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatStimpaksTaken();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatStimpaksTaken; registers the game setting and its exit handler.
int RegisterSMiscStatStimpaksTaken() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatStimpaksTaken);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatStimpaksTaken);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatStimpaksTaken

// @f4 0x1429b73b0  shared/misc/TESTrackedStats.cpp:196
namespace ns_init_TESTrackedEvents_sMiscStatSupplyLinesCreated {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSupplyLinesCreated[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSupplyLinesCreated();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSuppyLinesCreated; registers the game setting and its exit handler.
int RegisterSMiscStatSuppyLinesCreated() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSupplyLinesCreated);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSupplyLinesCreated);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSupplyLinesCreated

// @f4 0x1429b7410  shared/misc/TESTrackedStats.cpp:157
namespace ns_init_TESTrackedEvents_sMiscStatSurvivalLevelUps {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSurvivalLevelUps[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSurvivalLevelUps();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSurvivalLevelUps; registers the game setting and its exit handler.
int RegisterSMiscStatSurvivalLevelUps() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSurvivalLevelUps);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSurvivalLevelUps);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSurvivalLevelUps

// @f4 0x1429b7470  shared/misc/TESTrackedStats.cpp:174
namespace ns_init_TESTrackedEvents_sMiscStatSynthsKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatSynthsKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatSynthsKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatSynthsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatSynthsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatSynthsKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatSynthsKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatSynthsKilled

// @f4 0x1429b74d0  shared/misc/TESTrackedStats.cpp:141
namespace ns_init_TESTrackedEvents_sMiscStatTimesAddicted {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTimesAddicted[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatTimesAddicted();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatTimesAddicted; registers the game setting and its exit handler.
int RegisterSMiscStatTimesAddicted() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatTimesAddicted);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatTimesAddicted);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatTimesAddicted

// @f4 0x1429b7530  shared/misc/TESTrackedStats.cpp:204
namespace ns_init_TESTrackedEvents_sMiscStatTrespasses {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTrespasses[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatTrespasses();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatTrespasses; registers the game setting and its exit handler.
int RegisterSMiscStatTrespasses() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatTrespasses);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatTrespasses);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatTrespasses

// @f4 0x1429b7590  shared/misc/TESTrackedStats.cpp:175
namespace ns_init_TESTrackedEvents_sMiscStatTurretsKilled {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatTurretsKilled[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatTurretsKilled();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatTurretsKilled; registers the game setting and its exit handler.
int RegisterSMiscStatTurretsKilled() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatTurretsKilled);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatTurretsKilled);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatTurretsKilled

// @f4 0x1429b75f0  shared/misc/TESTrackedStats.cpp:153
namespace ns_init_TESTrackedEvents_sMiscStatWastelandWhispers {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWastelandWhispers[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatWastelandWhispers();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatWastelandWhispers; registers the game setting and its exit handler.
int RegisterSMiscStatWastelandWhispers() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatWastelandWhispers);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatWastelandWhispers);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatWastelandWhispers

// @f4 0x1429b7650  shared/misc/TESTrackedStats.cpp:212
namespace ns_init_TESTrackedEvents_sMiscStatWater {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWater[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatWater();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatWater; registers the game setting and its exit handler.
int RegisterSMiscStatWater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatWater);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatWater);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatWater

// @f4 0x1429b76b0  shared/misc/TESTrackedStats.cpp:180
namespace ns_init_TESTrackedEvents_sMiscStatWeaponsDisarmed {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWeaponsDisarmed[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatWeaponsDisarmed();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatWeaponsDisarmed; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsDisarmed() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatWeaponsDisarmed);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatWeaponsDisarmed);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatWeaponsDisarmed

// @f4 0x1429b7710  shared/misc/TESTrackedStats.cpp:188
namespace ns_init_TESTrackedEvents_sMiscStatWeaponsImproved {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWeaponsImproved[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatWeaponsImproved();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatWeaponsImproved; registers the game setting and its exit handler.
int RegisterSMiscStatWeaponsImproved() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatWeaponsImproved);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatWeaponsImproved);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatWeaponsImproved

// @f4 0x1429b7770  shared/misc/TESTrackedStats.cpp:193
namespace ns_init_TESTrackedEvents_sMiscStatWorkshopsUnlocked {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sMiscStatWorkshopsUnlocked[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sMiscStatWorkshopsUnlocked();
int atexit_atonexit(void (*callback)());

// src: string sMiscStatWorkshopsUnlocked; registers the game setting and its exit handler.
int RegisterSMiscStatWorkshopsUnlocked() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sMiscStatWorkshopsUnlocked);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sMiscStatWorkshopsUnlocked);
}
}   // namespace ns_init_TESTrackedEvents_sMiscStatWorkshopsUnlocked

// @f4 0x1429b77d0  shared/misc/TESTrackedStats.cpp:222
namespace ns_init_TESTrackedEvents_sPlayedFutureRetroHolotape {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESTrackedEvents_sPlayedFutureRetroHolotape[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESTrackedEvents_sPlayedFutureRetroHolotape();
int atexit_atonexit(void (*callback)());

// src: string sPlayedFutureRetroHolotape; registers the game setting and its exit handler.
int RegisterSPlayedFutureRetroHolotape() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESTrackedEvents_sPlayedFutureRetroHolotape);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESTrackedEvents_sPlayedFutureRetroHolotape);
}
}   // namespace ns_init_TESTrackedEvents_sPlayedFutureRetroHolotape

// @f4 0x1429b7830  shared/misc/TESTrackedStats.cpp:46
namespace ns_init_TESTrackedEvents_strAnimalsFriended {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAnimalsFriended;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strAnimalsFriended();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strAnimalsFriended()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strAnimalsFriended, "Animals Friended");
    atexit_atonexit(atexit_TESTrackedEvents_strAnimalsFriended);
}
}   // namespace ns_init_TESTrackedEvents_strAnimalsFriended

// @f4 0x1429b7860  shared/misc/TESTrackedStats.cpp:65
namespace ns_init_TESTrackedEvents_strAnimalsKilled {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strAnimalsKilled();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strAnimalsKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strAnimalsKilled, "Animals Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strAnimalsKilled);
}
}   // namespace ns_init_TESTrackedEvents_strAnimalsKilled

// @f4 0x1429b7890  shared/misc/TESTrackedStats.cpp:85
namespace ns_init_TESTrackedEvents_strArmorImproved {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strArmorImproved;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strArmorImproved();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strArmorImproved()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strArmorImproved, "Armor Improved");
    atexit_atonexit(atexit_TESTrackedEvents_strArmorImproved);
}
}   // namespace ns_init_TESTrackedEvents_strArmorImproved

// @f4 0x1429b78c0  shared/misc/TESTrackedStats.cpp:101
namespace ns_init_TESTrackedEvents_strAssaults {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strAssaults;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strAssaults();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strAssaults()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strAssaults, "Assaults");
    atexit_atonexit(atexit_TESTrackedEvents_strAssaults);
}
}   // namespace ns_init_TESTrackedEvents_strAssaults

// @f4 0x1429b78f0  shared/misc/TESTrackedStats.cpp:74
namespace ns_init_TESTrackedEvents_strBackstabs {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBackstabs;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strBackstabs();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strBackstabs()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strBackstabs, "Backstabs");
    atexit_atonexit(atexit_TESTrackedEvents_strBackstabs);
}
}   // namespace ns_init_TESTrackedEvents_strBackstabs

// @f4 0x1429b7920  shared/misc/TESTrackedStats.cpp:58
namespace ns_init_TESTrackedEvents_strBoSQuestsCompleted {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strBoSQuestsCompleted();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strBoSQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strBoSQuestsCompleted, "Brotherhood of Steel Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strBoSQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strBoSQuestsCompleted

// @f4 0x1429b7950  shared/misc/TESTrackedStats.cpp:40
namespace ns_init_TESTrackedEvents_strBobbleheadsCollected {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBobbleheadsCollected;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strBobbleheadsCollected();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strBobbleheadsCollected()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strBobbleheadsCollected, "Bobbleheads Collected");
    atexit_atonexit(atexit_TESTrackedEvents_strBobbleheadsCollected);
}
}   // namespace ns_init_TESTrackedEvents_strBobbleheadsCollected

// @f4 0x1429b7980  shared/misc/TESTrackedStats.cpp:50
namespace ns_init_TESTrackedEvents_strBrightIdeas {
// Mangled ctor ??0BSFixedString@@QEAA@PEBD@Z binds from this exact name/signature.
struct BSFixedString {
    BSFixedString(const char* s) throw();
};

extern BSFixedString TESTrackedEvents_strBrightIdeas;
extern char atexit_TESTrackedEvents_strBrightIdeas;
extern void atexit_atonexit(void*);

void init_TESTrackedEvents_strBrightIdeas()
{
    new (&TESTrackedEvents_strBrightIdeas) BSFixedString("Bright Ideas");
    atexit_atonexit(&atexit_TESTrackedEvents_strBrightIdeas);
}
}   // namespace ns_init_TESTrackedEvents_strBrightIdeas

// @f4 0x1429b79b0  shared/misc/TESTrackedStats.cpp:110
namespace ns_init_TESTrackedEvents_strBuildings {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strBuildings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strBuildings();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strBuildings()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strBuildings, "Buildings");
    atexit_atonexit(atexit_TESTrackedEvents_strBuildings);
}
}   // namespace ns_init_TESTrackedEvents_strBuildings

// @f4 0x1429b79e0  shared/misc/TESTrackedStats.cpp:24
namespace ns_init_TESTrackedEvents_strCapsFound {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCapsFound;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCapsFound();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCapsFound()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCapsFound, "Caps Found");
    atexit_atonexit(atexit_TESTrackedEvents_strCapsFound);
}
}   // namespace ns_init_TESTrackedEvents_strCapsFound

// @f4 0x1429b7a10  shared/misc/TESTrackedStats.cpp:87
namespace ns_init_TESTrackedEvents_strChemsCrafted {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChemsCrafted;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strChemsCrafted();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strChemsCrafted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strChemsCrafted, "Chems Crafted");
    atexit_atonexit(atexit_TESTrackedEvents_strChemsCrafted);
}
}   // namespace ns_init_TESTrackedEvents_strChemsCrafted

// @f4 0x1429b7a40  shared/misc/TESTrackedStats.cpp:33
namespace ns_init_TESTrackedEvents_strChemsTaken {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChemsTaken;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strChemsTaken();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strChemsTaken()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strChemsTaken, "Chems Taken");
    atexit_atonexit(atexit_TESTrackedEvents_strChemsTaken);
}
}   // namespace ns_init_TESTrackedEvents_strChemsTaken

// @f4 0x1429b7a70  shared/misc/TESTrackedStats.cpp:27
namespace ns_init_TESTrackedEvents_strChestsLooted {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strChestsLooted;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strChestsLooted();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strChestsLooted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strChestsLooted, "Chests Looted");
    atexit_atonexit(atexit_TESTrackedEvents_strChestsLooted);
}
}   // namespace ns_init_TESTrackedEvents_strChestsLooted

// @f4 0x1429b7aa0  shared/misc/TESTrackedStats.cpp:226
namespace ns_init_TESTrackedEvents_strCombat {
class BSFixedString;

extern BSFixedString strCombat;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCombat();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCombat()
{
    BSFixedStringCS_ctor_char(&strCombat, "$Combat");
    atexit_atonexit(atexit_TESTrackedEvents_strCombat);
}
}   // namespace ns_init_TESTrackedEvents_strCombat

// @f4 0x1429b7ad0  shared/misc/TESTrackedStats.cpp:99
namespace ns_init_TESTrackedEvents_strComputersHacked {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strComputersHacked;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strComputersHacked();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strComputersHacked()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strComputersHacked, "Computers Hacked");
    atexit_atonexit(atexit_TESTrackedEvents_strComputersHacked);
}
}   // namespace ns_init_TESTrackedEvents_strComputersHacked

// @f4 0x1429b7b00  shared/misc/TESTrackedStats.cpp:49
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCoresEjected;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCoresEjected();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCoresEjected()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCoresEjected, "Cores Ejected");
    atexit_atonexit(atexit_TESTrackedEvents_strCoresEjected);
}

// @f4 0x1429b7b30  shared/misc/TESTrackedStats.cpp:38
namespace ns_init_TESTrackedEvents_strCorpsesEaten {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCorpsesEaten;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCorpsesEaten();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCorpsesEaten()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCorpsesEaten, "Corpses Eaten");
    atexit_atonexit(atexit_TESTrackedEvents_strCorpsesEaten);
}
}   // namespace ns_init_TESTrackedEvents_strCorpsesEaten

// @f4 0x1429b7b60  shared/misc/TESTrackedStats.cpp:227
namespace ns_init_TESTrackedEvents_strCraftingCS {
class BSFixedString;

extern BSFixedString strCraftingCS;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCraftingCS();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCraftingCS()
{
    BSFixedStringCS_ctor_char(&strCraftingCS, "$Crafting");
    atexit_atonexit(atexit_TESTrackedEvents_strCraftingCS);
}
}   // namespace ns_init_TESTrackedEvents_strCraftingCS

// @f4 0x1429b7b90  shared/misc/TESTrackedStats.cpp:66
namespace ns_init_TESTrackedEvents_strCreaturesKilled {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilled;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCreaturesKilled();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCreaturesKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCreaturesKilled, "Creatures Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strCreaturesKilled);
}
}   // namespace ns_init_TESTrackedEvents_strCreaturesKilled

// @f4 0x1429b7bc0  shared/misc/TESTrackedStats.cpp:67
namespace ns_init_TESTrackedEvents_strCreaturesKilledDLC03 {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilledDLC03;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCreaturesKilledDLC03();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCreaturesKilledDLC03()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCreaturesKilledDLC03, "Creatures Killed DLC03");
    atexit_atonexit(atexit_TESTrackedEvents_strCreaturesKilledDLC03);
}
}   // namespace ns_init_TESTrackedEvents_strCreaturesKilledDLC03

// @f4 0x1429b7bf0  shared/misc/TESTrackedStats.cpp:82
namespace ns_init_TESTrackedEvents_strCreaturesKilledNukaWorld {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCreaturesKilledNukaWorld;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCreaturesKilledNukaWorld();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCreaturesKilledNukaWorld()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCreaturesKilledNukaWorld, "Nuka World Creatures Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strCreaturesKilledNukaWorld);
}
}   // namespace ns_init_TESTrackedEvents_strCreaturesKilledNukaWorld

// @f4 0x1429b7c20  shared/misc/TESTrackedStats.cpp:228
namespace ns_init_TESTrackedEvents_strCrime {
class BSFixedString;

extern BSFixedString strCrime;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCrime();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCrime()
{
    BSFixedStringCS_ctor_char(&strCrime, "$Crime");
    atexit_atonexit(atexit_TESTrackedEvents_strCrime);
}
}   // namespace ns_init_TESTrackedEvents_strCrime

// @f4 0x1429b7c50  shared/misc/TESTrackedStats.cpp:72
namespace ns_init_TESTrackedEvents_strCriticalStrikes {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strCriticalStrikes;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strCriticalStrikes();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strCriticalStrikes()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strCriticalStrikes, "Critical Strikes");
    atexit_atonexit(atexit_TESTrackedEvents_strCriticalStrikes);
}
}   // namespace ns_init_TESTrackedEvents_strCriticalStrikes

// @f4 0x1429b7c80  shared/misc/TESTrackedStats.cpp:62
namespace ns_init_TESTrackedEvents_strDLC01QuestsCompleted {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strDLC01QuestsCompleted();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strDLC01QuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strDLC01QuestsCompleted, "DLC01 Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strDLC01QuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strDLC01QuestsCompleted

// @f4 0x1429b7cb0  shared/misc/TESTrackedStats.cpp:21
namespace ns_init_TESTrackedEvents_strDaysPassed {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDaysPassed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strDaysPassed();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strDaysPassed()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strDaysPassed, "Days Passed");
    atexit_atonexit(atexit_TESTrackedEvents_strDaysPassed);
}
}   // namespace ns_init_TESTrackedEvents_strDaysPassed

// @f4 0x1429b7ce0  shared/misc/TESTrackedStats.cpp:52
namespace ns_init_TESTrackedEvents_strDaysSurvived {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDaysSurvived;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strDaysSurvived();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strDaysSurvived()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strDaysSurvived, "Days Survived");
    atexit_atonexit(atexit_TESTrackedEvents_strDaysSurvived);
}
}   // namespace ns_init_TESTrackedEvents_strDaysSurvived

// @f4 0x1429b7d10  shared/misc/TESTrackedStats.cpp:20
namespace ns_init_TESTrackedEvents_strDungeonsCleared {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strDungeonsCleared;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strDungeonsCleared();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strDungeonsCleared()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strDungeonsCleared, "Dungeons Cleared");
    atexit_atonexit(atexit_TESTrackedEvents_strDungeonsCleared);
}
}   // namespace ns_init_TESTrackedEvents_strDungeonsCleared

// @f4 0x1429b7d40  shared/misc/TESTrackedStats.cpp:105
namespace ns_init_TESTrackedEvents_strFatmanDeaths {
// src: symbol map — BSFixedString::BSFixedString(char const *) at 0x141b41d40.
extern "C" void BSFixedString_ctor_char(void* self, const char* text);

// src: symbol map — atexit registration wrapper at 0x142936bcc.
extern "C" bool atexit_atonexit(const void* callback);

// src: data addresses named by the claim's placeholders.
extern char TESTrackedEvents_strFatmanDeaths[];
extern char atexit_TESTrackedEvents_strFatmanDeaths[];

// src: reasoned name — dynamic initializer for the "Fatman Deaths" fixed string;
// it constructs the global name and hands its destructor to the atexit wrapper.
void InitFatmanDeathsName()
{
    BSFixedString_ctor_char(TESTrackedEvents_strFatmanDeaths, "Fatman Deaths");
    atexit_atonexit(atexit_TESTrackedEvents_strFatmanDeaths);
}
}   // namespace ns_init_TESTrackedEvents_strFatmanDeaths

// @f4 0x1429b7d70  shared/misc/TESTrackedStats.cpp:77
namespace ns_init_TESTrackedEvents_strFitsOfRage {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFitsOfRage;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFitsOfRage();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFitsOfRage()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFitsOfRage, "Fits of Rage");
    atexit_atonexit(atexit_TESTrackedEvents_strFitsOfRage);
}
}   // namespace ns_init_TESTrackedEvents_strFitsOfRage

// @f4 0x1429b7da0  shared/misc/TESTrackedStats.cpp:112
namespace ns_init_TESTrackedEvents_strFood {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFood;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFood();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFood()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFood, "Food");
    atexit_atonexit(atexit_TESTrackedEvents_strFood);
}
}   // namespace ns_init_TESTrackedEvents_strFood

// @f4 0x1429b7dd0  shared/misc/TESTrackedStats.cpp:88
namespace ns_init_TESTrackedEvents_strFoodCooked {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFoodCooked;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFoodCooked();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFoodCooked()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFoodCooked, "Food Cooked");
    atexit_atonexit(atexit_TESTrackedEvents_strFoodCooked);
}
}   // namespace ns_init_TESTrackedEvents_strFoodCooked

// @f4 0x1429b7e00  shared/misc/TESTrackedStats.cpp:29
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFoodEaten;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFoodEaten();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFoodEaten()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFoodEaten, "Food Eaten");
    atexit_atonexit(atexit_TESTrackedEvents_strFoodEaten);
}

// @f4 0x1429b7e30  shared/misc/TESTrackedStats.cpp:80
namespace ns_init_TESTrackedEvents_strFourLeafClovers {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFourLeafClovers;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFourLeafClovers();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFourLeafClovers()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFourLeafClovers, "Four Leaf Clovers");
    atexit_atonexit(atexit_TESTrackedEvents_strFourLeafClovers);
}
}   // namespace ns_init_TESTrackedEvents_strFourLeafClovers

// @f4 0x1429b7e60  shared/misc/TESTrackedStats.cpp:34
namespace ns_init_TESTrackedEvents_strFusionCoresConsumed {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strFusionCoresConsumed;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strFusionCoresConsumed();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strFusionCoresConsumed()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strFusionCoresConsumed, "Fusion Cores Consumed");
    atexit_atonexit(atexit_TESTrackedEvents_strFusionCoresConsumed);
}
}   // namespace ns_init_TESTrackedEvents_strFusionCoresConsumed

// @f4 0x1429b7e90  shared/misc/TESTrackedStats.cpp:106
namespace ns_init_TESTrackedEvents_strGameDifficulty {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGameDifficulty;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strGameDifficulty();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strGameDifficulty()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strGameDifficulty, "Game Difficulty");
    atexit_atonexit(atexit_TESTrackedEvents_strGameDifficulty);
}
}   // namespace ns_init_TESTrackedEvents_strGameDifficulty

// @f4 0x1429b7ec0  shared/misc/TESTrackedStats.cpp:224
namespace ns_init_TESTrackedEvents_strGeneral {
class BSFixedString;

extern BSFixedString strGeneral;
extern void BSFixedStringCS_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strGeneral();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strGeneral()
{
    BSFixedStringCS_ctor_char(&strGeneral, "$General");
    atexit_atonexit(atexit_TESTrackedEvents_strGeneral);
}
}   // namespace ns_init_TESTrackedEvents_strGeneral

// @f4 0x1429b7ef0  shared/misc/TESTrackedStats.cpp:76
namespace ns_init_TESTrackedEvents_strGrandSlams {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGrandSlams;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strGrandSlams();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strGrandSlams()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strGrandSlams, "Grand Slams");
    atexit_atonexit(atexit_TESTrackedEvents_strGrandSlams);
}
}   // namespace ns_init_TESTrackedEvents_strGrandSlams

// @f4 0x1429b7f20  shared/misc/TESTrackedStats.cpp:79
namespace ns_init_TESTrackedEvents_strGrimReaperSprints {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strGrimReaperSprints;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strGrimReaperSprints();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strGrimReaperSprints()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strGrimReaperSprints, "Grim Reaper Sprints");
    atexit_atonexit(atexit_TESTrackedEvents_strGrimReaperSprints);
}
}   // namespace ns_init_TESTrackedEvents_strGrimReaperSprints

// @f4 0x1429b7f50  shared/misc/TESTrackedStats.cpp:114
namespace ns_init_TESTrackedEvents_strHappiness {
extern unsigned char TESTrackedEvents_strHappiness[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_TESTrackedEvents_strHappiness();

void init_TESTrackedEvents_strHappiness()
{
    BSFixedString_ctor_char(TESTrackedEvents_strHappiness, "Happiness");
    atexit_atonexit(atexit_TESTrackedEvents_strHappiness);
}
}   // namespace ns_init_TESTrackedEvents_strHappiness

// @f4 0x1429b7f80  shared/misc/TESTrackedStats.cpp:22
namespace ns_init_TESTrackedEvents_strHoursSlept {
class BSFixedString;

extern BSFixedString TESTrackedEvents_strHoursSlept;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_TESTrackedEvents_strHoursSlept();
extern int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strHoursSlept()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strHoursSlept, "Hours Slept");
    atexit_atonexit(atexit_TESTrackedEvents_strHoursSlept);
}
}   // namespace ns_init_TESTrackedEvents_strHoursSlept

// @f4 0x1429b7fb0  shared/misc/TESTrackedStats.cpp:23
namespace ns_init_TESTrackedEvents_strHoursWaiting {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strHoursWaiting;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strHoursWaiting();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strHoursWaiting()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strHoursWaiting, "Hours Waiting");
    atexit_atonexit(atexit_TESTrackedEvents_strHoursWaiting);
}
}   // namespace ns_init_TESTrackedEvents_strHoursWaiting

// @f4 0x1429b7fe0  shared/misc/TESTrackedStats.cpp:59
namespace ns_init_TESTrackedEvents_strInstQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strInstQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strInstQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strInstQuestsCompleted, "Institute Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strInstQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strInstQuestsCompleted

// @f4 0x1429b8010  shared/misc/TESTrackedStats.cpp:48
namespace ns_init_TESTrackedEvents_strIntimidations {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strIntimidations;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strIntimidations();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strIntimidations()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strIntimidations, "Intimidations");
    atexit_atonexit(atexit_TESTrackedEvents_strIntimidations);
}
}   // namespace ns_init_TESTrackedEvents_strIntimidations

// @f4 0x1429b8040  shared/misc/TESTrackedStats.cpp:45
namespace ns_init_TESTrackedEvents_strInvestmentsMade {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strInvestmentsMade();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strInvestmentsMade()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strInvestmentsMade, "Investments Made");
    atexit_atonexit(atexit_TESTrackedEvents_strInvestmentsMade);
}
}   // namespace ns_init_TESTrackedEvents_strInvestmentsMade

// @f4 0x1429b8070  shared/misc/TESTrackedStats.cpp:94
namespace ns_init_TESTrackedEvents_strItemsCraftedDLC03 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strItemsCraftedDLC03();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strItemsCraftedDLC03()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strItemsCraftedDLC03, "Items Crafted DLC03");
    atexit_atonexit(atexit_TESTrackedEvents_strItemsCraftedDLC03);
}
}   // namespace ns_init_TESTrackedEvents_strItemsCraftedDLC03

// @f4 0x1429b80a0  shared/misc/TESTrackedStats.cpp:90
namespace ns_init_TESTrackedEvents_strItemsScrapped {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsScrapped;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strItemsScrapped();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strItemsScrapped()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strItemsScrapped, "Items Scrapped");
    atexit_atonexit(atexit_TESTrackedEvents_strItemsScrapped);
}
}   // namespace ns_init_TESTrackedEvents_strItemsScrapped

// @f4 0x1429b80d0  shared/misc/TESTrackedStats.cpp:100
namespace ns_init_TESTrackedEvents_strItemsStolen {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsStolen;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strItemsStolen();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strItemsStolen()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strItemsStolen, "Items Stolen");
    atexit_atonexit(atexit_TESTrackedEvents_strItemsStolen);
}
}   // namespace ns_init_TESTrackedEvents_strItemsStolen

// @f4 0x1429b8100  shared/misc/TESTrackedStats.cpp:26
class BSFixedString;
extern BSFixedString TESTrackedEvents_strJunkCollected;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strJunkCollected();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strJunkCollected()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strJunkCollected, "Junk Collected");
    atexit_atonexit(atexit_TESTrackedEvents_strJunkCollected);
}

// @f4 0x1429b8130  shared/misc/TESTrackedStats.cpp:71
namespace ns_init_TESTrackedEvents_strLegendaryEnemiesKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strLegendaryEnemiesKilled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strLegendaryEnemiesKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strLegendaryEnemiesKilled, "Legendary Enemies Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strLegendaryEnemiesKilled);
}
}   // namespace ns_init_TESTrackedEvents_strLegendaryEnemiesKilled

// @f4 0x1429b8160  shared/misc/TESTrackedStats.cpp:18
namespace ns_init_TESTrackedEvents_strLocationsDiscovered {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscovered;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strLocationsDiscovered();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strLocationsDiscovered()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strLocationsDiscovered, "Locations Discovered");
    atexit_atonexit(atexit_TESTrackedEvents_strLocationsDiscovered);
}
}   // namespace ns_init_TESTrackedEvents_strLocationsDiscovered

// @f4 0x1429b8190  shared/misc/TESTrackedStats.cpp:19
namespace ns_init_TESTrackedEvents_strLocationsDiscoveredDLC03 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strLocationsDiscoveredDLC03();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strLocationsDiscoveredDLC03()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strLocationsDiscoveredDLC03, "DLC03 Locations Discovered");
    atexit_atonexit(atexit_TESTrackedEvents_strLocationsDiscoveredDLC03);
}
}   // namespace ns_init_TESTrackedEvents_strLocationsDiscoveredDLC03

// @f4 0x1429b81c0  shared/misc/TESTrackedStats.cpp:97
namespace ns_init_TESTrackedEvents_strLocksPicked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocksPicked;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strLocksPicked();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strLocksPicked()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strLocksPicked, "Locks Picked");
    atexit_atonexit(atexit_TESTrackedEvents_strLocksPicked);
}
}   // namespace ns_init_TESTrackedEvents_strLocksPicked

// @f4 0x1429b81f0  shared/misc/TESTrackedStats.cpp:230
namespace ns_init_TESTrackedEvents_strLog {
extern unsigned char strLog[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_TESTrackedEvents_strLog();

void init_TESTrackedEvents_strLog()
{
    BSFixedStringCS_ctor_char(strLog, "$Log");
    atexit_atonexit(atexit_TESTrackedEvents_strLog);
}
}   // namespace ns_init_TESTrackedEvents_strLog

// @f4 0x1429b8220  shared/misc/TESTrackedStats.cpp:60
namespace ns_init_TESTrackedEvents_strMMQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMMQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMMQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMMQuestsCompleted, "Minutemen Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strMMQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strMMQuestsCompleted

// @f4 0x1429b8250  shared/misc/TESTrackedStats.cpp:56
namespace ns_init_TESTrackedEvents_strMainQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMainQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMainQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMainQuestsCompleted, "Main Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strMainQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strMainQuestsCompleted

// @f4 0x1429b8280  shared/misc/TESTrackedStats.cpp:36
namespace ns_init_TESTrackedEvents_strMinesDisarmed {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinesDisarmed();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinesDisarmed()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinesDisarmed, "Mines Disarmed");
    atexit_atonexit(atexit_TESTrackedEvents_strMinesDisarmed);
}
}   // namespace ns_init_TESTrackedEvents_strMinesDisarmed

// @f4 0x1429b82b0  shared/misc/TESTrackedStats.cpp:117
namespace ns_init_TESTrackedEvents_strMinigameAtomicCommand {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinigameAtomicCommand();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinigameAtomicCommand()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameAtomicCommand, "HSAtomicCommand");
    atexit_atonexit(atexit_TESTrackedEvents_strMinigameAtomicCommand);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameAtomicCommand

// @f4 0x1429b82e0  shared/misc/TESTrackedStats.cpp:122
namespace ns_init_TESTrackedEvents_strMinigameAutomatron {
struct FixedString;
extern FixedString TESTrackedEvents_strMinigameAutomatron;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_TESTrackedEvents_strMinigameAutomatron();
int atexit_atonexit(void (*cleanup)());

int init_TESTrackedEvents_strMinigameAutomatron()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameAutomatron, "HSAutomatron");
    return atexit_atonexit(atexit_TESTrackedEvents_strMinigameAutomatron);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameAutomatron

// @f4 0x1429b8310  shared/misc/TESTrackedStats.cpp:121
namespace ns_init_TESTrackedEvents_strMinigameGrognak {
extern void* TESTrackedEvents_strMinigameGrognak;                         // the cached "HSGrognak" string
void BSFixedString_ctor_char(void** str, const char* text);   // constructs the cached string
void atexit_TESTrackedEvents_strMinigameGrognak();                               // releases it at exit
int atexit_atonexit(void (*func)());

// src: STRING "HSGrognak" (dynamic initializer of the cached string)
int InitHSGrognakString()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameGrognak, "HSGrognak");
    return atexit_atonexit(atexit_TESTrackedEvents_strMinigameGrognak);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameGrognak

// @f4 0x1429b8340  shared/misc/TESTrackedStats.cpp:120
namespace ns_init_TESTrackedEvents_strMinigameJangles {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameJangles;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinigameJangles();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinigameJangles()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameJangles, "HSJangles");
    atexit_atonexit(atexit_TESTrackedEvents_strMinigameJangles);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameJangles

// @f4 0x1429b8370  shared/misc/TESTrackedStats.cpp:119
namespace ns_init_TESTrackedEvents_strMinigamePipfall {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinigamePipfall();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinigamePipfall()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigamePipfall, "HSPipfall");
    atexit_atonexit(atexit_TESTrackedEvents_strMinigamePipfall);
}
}   // namespace ns_init_TESTrackedEvents_strMinigamePipfall

// @f4 0x1429b83a0  shared/misc/TESTrackedStats.cpp:116
namespace ns_init_TESTrackedEvents_strMinigameRedMenace {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinigameRedMenace();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinigameRedMenace()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameRedMenace, "HSRedMenace");
    atexit_atonexit(atexit_TESTrackedEvents_strMinigameRedMenace);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameRedMenace

// @f4 0x1429b83d0  shared/misc/TESTrackedStats.cpp:118
namespace ns_init_TESTrackedEvents_strMinigameZetaInvaders {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMinigameZetaInvaders();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMinigameZetaInvaders()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMinigameZetaInvaders, "HSZetaInvaders");
    atexit_atonexit(atexit_TESTrackedEvents_strMinigameZetaInvaders);
}
}   // namespace ns_init_TESTrackedEvents_strMinigameZetaInvaders

// @f4 0x1429b8400  shared/misc/TESTrackedStats.cpp:55
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMiscObjectivesCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMiscObjectivesCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMiscObjectivesCompleted, "Misc Objectives Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strMiscObjectivesCompleted);
}

// @f4 0x1429b8430  shared/misc/TESTrackedStats.cpp:78
namespace ns_init_TESTrackedEvents_strMoneyShots {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMoneyShots;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMoneyShots();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMoneyShots()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMoneyShots, "Money Shots");
    atexit_atonexit(atexit_TESTrackedEvents_strMoneyShots);
}
}   // namespace ns_init_TESTrackedEvents_strMoneyShots

// @f4 0x1429b8460  shared/misc/TESTrackedStats.cpp:25
namespace ns_init_TESTrackedEvents_strMostCapsCarried {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMostCapsCarried();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMostCapsCarried()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMostCapsCarried, "Most Caps Carried");
    atexit_atonexit(atexit_TESTrackedEvents_strMostCapsCarried);
}
}   // namespace ns_init_TESTrackedEvents_strMostCapsCarried

// @f4 0x1429b8490  shared/misc/TESTrackedStats.cpp:102
namespace ns_init_TESTrackedEvents_strMurders {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMurders;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMurders();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMurders()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMurders, "Murders");
    atexit_atonexit(atexit_TESTrackedEvents_strMurders);
}
}   // namespace ns_init_TESTrackedEvents_strMurders

// @f4 0x1429b84c0  shared/misc/TESTrackedStats.cpp:44
namespace ns_init_TESTrackedEvents_strMysteriousStrangerVisits {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strMysteriousStrangerVisits();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strMysteriousStrangerVisits()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strMysteriousStrangerVisits, "Mysterious Stranger Visits");
    atexit_atonexit(atexit_TESTrackedEvents_strMysteriousStrangerVisits);
}
}   // namespace ns_init_TESTrackedEvents_strMysteriousStrangerVisits

// @f4 0x1429b84f0  shared/misc/TESTrackedStats.cpp:95
namespace ns_init_TESTrackedEvents_strNukaColaFlavorsCreated {
extern const char* TESTrackedEvents_strNukaColaFlavorsCreated;

void BSFixedString_ctor_char(const char** storage, const char* text);
void atexit_TESTrackedEvents_strNukaColaFlavorsCreated();
int atexit_atonexit(void (*cleanup)());

int init_TESTrackedEvents_strNukaColaFlavorsCreated()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strNukaColaFlavorsCreated, "Nuka Cola Flavors Created");
    return atexit_atonexit(atexit_TESTrackedEvents_strNukaColaFlavorsCreated);
}
}   // namespace ns_init_TESTrackedEvents_strNukaColaFlavorsCreated

// @f4 0x1429b8520  shared/misc/TESTrackedStats.cpp:91
namespace ns_init_TESTrackedEvents_strObjectsBuilt {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strObjectsBuilt();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strObjectsBuilt()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strObjectsBuilt, "Objects Built");
    atexit_atonexit(atexit_TESTrackedEvents_strObjectsBuilt);
}
}   // namespace ns_init_TESTrackedEvents_strObjectsBuilt

// @f4 0x1429b8550  shared/misc/TESTrackedStats.cpp:37
namespace ns_init_TESTrackedEvents_strPantsExploded {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPantsExploded;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPantsExploded();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPantsExploded()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPantsExploded, "Pants Exploded");
    atexit_atonexit(atexit_TESTrackedEvents_strPantsExploded);
}
}   // namespace ns_init_TESTrackedEvents_strPantsExploded

// @f4 0x1429b8580  shared/misc/TESTrackedStats.cpp:42
namespace ns_init_TESTrackedEvents_strParalyzingPunches {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strParalyzingPunches();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strParalyzingPunches()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strParalyzingPunches, "Paralyzing Punches");
    atexit_atonexit(atexit_TESTrackedEvents_strParalyzingPunches);
}
}   // namespace ns_init_TESTrackedEvents_strParalyzingPunches

// @f4 0x1429b85b0  shared/misc/TESTrackedStats.cpp:109
namespace ns_init_TESTrackedEvents_strPeople {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeople;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPeople();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPeople()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPeople, "People");
    atexit_atonexit(atexit_TESTrackedEvents_strPeople);
}
}   // namespace ns_init_TESTrackedEvents_strPeople

// @f4 0x1429b85e0  shared/misc/TESTrackedStats.cpp:64
namespace ns_init_TESTrackedEvents_strPeopleKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeopleKilled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPeopleKilled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPeopleKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPeopleKilled, "People Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strPeopleKilled);
}
}   // namespace ns_init_TESTrackedEvents_strPeopleKilled

// @f4 0x1429b8610  shared/misc/TESTrackedStats.cpp:86
namespace ns_init_TESTrackedEvents_strPlantsHarvested {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPlantsHarvested();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPlantsHarvested()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPlantsHarvested, "Plants Harvested");
    atexit_atonexit(atexit_TESTrackedEvents_strPlantsHarvested);
}
}   // namespace ns_init_TESTrackedEvents_strPlantsHarvested

// @f4 0x1429b8640  shared/misc/TESTrackedStats.cpp:123
namespace ns_init_TESTrackedEvents_strPlayedFutureRetroHolotape {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPlayedFutureRetroHolotape();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPlayedFutureRetroHolotape()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPlayedFutureRetroHolotape, "PlayedFutureRetroHolotape");
    atexit_atonexit(atexit_TESTrackedEvents_strPlayedFutureRetroHolotape);
}
}   // namespace ns_init_TESTrackedEvents_strPlayedFutureRetroHolotape

// @f4 0x1429b8670  shared/misc/TESTrackedStats.cpp:98
namespace ns_init_TESTrackedEvents_strPocketsPicked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPocketsPicked;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPocketsPicked();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPocketsPicked()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPocketsPicked, "Pockets Picked");
    atexit_atonexit(atexit_TESTrackedEvents_strPocketsPicked);
}
}   // namespace ns_init_TESTrackedEvents_strPocketsPicked

// @f4 0x1429b86a0  shared/misc/TESTrackedStats.cpp:111
namespace ns_init_TESTrackedEvents_strPower {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPower;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strPower();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strPower()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strPower, "Power");
    atexit_atonexit(atexit_TESTrackedEvents_strPower);
}
}   // namespace ns_init_TESTrackedEvents_strPower

// @f4 0x1429b86d0  shared/misc/TESTrackedStats.cpp:225
namespace ns_init_TESTrackedEvents_strQuest {
extern unsigned char strQuest[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_TESTrackedEvents_strQuest();

void init_TESTrackedEvents_strQuest()
{
    BSFixedStringCS_ctor_char(strQuest, "$Quest");
    atexit_atonexit(atexit_TESTrackedEvents_strQuest);
}
}   // namespace ns_init_TESTrackedEvents_strQuest

// @f4 0x1429b8700  shared/misc/TESTrackedStats.cpp:54
class BSFixedString;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strQuestsCompleted, "Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strQuestsCompleted);
}

// @f4 0x1429b8730  shared/misc/TESTrackedStats.cpp:61
namespace ns_init_TESTrackedEvents_strRRQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRRQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRRQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRRQuestsCompleted, "Railroad Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strRRQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strRRQuestsCompleted

// @f4 0x1429b8760  shared/misc/TESTrackedStats.cpp:32
namespace ns_init_TESTrackedEvents_strRadAwayTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRadAwayTaken();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRadAwayTaken()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRadAwayTaken, "RadAway Taken");
    atexit_atonexit(atexit_TESTrackedEvents_strRadAwayTaken);
}
}   // namespace ns_init_TESTrackedEvents_strRadAwayTaken

// @f4 0x1429b8790  shared/misc/TESTrackedStats.cpp:31
namespace ns_init_TESTrackedEvents_strRadXTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadXTaken;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRadXTaken();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRadXTaken()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRadXTaken, "Rad-X Taken");
    atexit_atonexit(atexit_TESTrackedEvents_strRadXTaken);
}
}   // namespace ns_init_TESTrackedEvents_strRadXTaken

// @f4 0x1429b87c0  shared/misc/TESTrackedStats.cpp:81
namespace ns_init_TESTrackedEvents_strRicochets {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRicochets;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRicochets();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRicochets()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRicochets, "Ricochets");
    atexit_atonexit(atexit_TESTrackedEvents_strRicochets);
}
}   // namespace ns_init_TESTrackedEvents_strRicochets

// @f4 0x1429b87f0  shared/misc/TESTrackedStats.cpp:43
namespace ns_init_TESTrackedEvents_strRobotsDisabled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRobotsDisabled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRobotsDisabled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRobotsDisabled, "Robots Disabled");
    atexit_atonexit(atexit_TESTrackedEvents_strRobotsDisabled);
}
}   // namespace ns_init_TESTrackedEvents_strRobotsDisabled

// @f4 0x1429b8820  shared/misc/TESTrackedStats.cpp:93
namespace ns_init_TESTrackedEvents_strRobotsImproved {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsImproved;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRobotsImproved();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRobotsImproved()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRobotsImproved, "Robots Improved");
    atexit_atonexit(atexit_TESTrackedEvents_strRobotsImproved);
}
}   // namespace ns_init_TESTrackedEvents_strRobotsImproved

// @f4 0x1429b8850  shared/misc/TESTrackedStats.cpp:68
namespace ns_init_TESTrackedEvents_strRobotsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsKilled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strRobotsKilled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strRobotsKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strRobotsKilled, "Robots Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strRobotsKilled);
}
}   // namespace ns_init_TESTrackedEvents_strRobotsKilled

// @f4 0x1429b8880  shared/misc/TESTrackedStats.cpp:229
namespace ns_init_TESTrackedEvents_strSanctuary {
extern unsigned char strSanctuary[];
void BSFixedStringCS_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_TESTrackedEvents_strSanctuary();

void init_TESTrackedEvents_strSanctuary()
{
    BSFixedStringCS_ctor_char(strSanctuary, "$Sanctuary");
    atexit_atonexit(atexit_TESTrackedEvents_strSanctuary);
}
}   // namespace ns_init_TESTrackedEvents_strSanctuary

// @f4 0x1429b88b0  shared/misc/TESTrackedStats.cpp:41
namespace ns_init_TESTrackedEvents_strSandmanKills {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSandmanKills;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSandmanKills();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSandmanKills()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSandmanKills, "Sandman Kills");
    atexit_atonexit(atexit_TESTrackedEvents_strSandmanKills);
}
}   // namespace ns_init_TESTrackedEvents_strSandmanKills

// @f4 0x1429b88e0  shared/misc/TESTrackedStats.cpp:57
namespace ns_init_TESTrackedEvents_strSideQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSideQuestsCompleted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSideQuestsCompleted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSideQuestsCompleted, "Side Quests Completed");
    atexit_atonexit(atexit_TESTrackedEvents_strSideQuestsCompleted);
}
}   // namespace ns_init_TESTrackedEvents_strSideQuestsCompleted

// @f4 0x1429b8910  shared/misc/TESTrackedStats.cpp:28
namespace ns_init_TESTrackedEvents_strSkillBooksRead {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSkillBooksRead();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSkillBooksRead()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSkillBooksRead, "Skill Books Read");
    atexit_atonexit(atexit_TESTrackedEvents_strSkillBooksRead);
}
}   // namespace ns_init_TESTrackedEvents_strSkillBooksRead

// @f4 0x1429b8940  shared/misc/TESTrackedStats.cpp:73
namespace ns_init_TESTrackedEvents_strSneakAttacks {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSneakAttacks;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSneakAttacks();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSneakAttacks()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSneakAttacks, "Sneak Attacks");
    atexit_atonexit(atexit_TESTrackedEvents_strSneakAttacks);
}
}   // namespace ns_init_TESTrackedEvents_strSneakAttacks

// @f4 0x1429b8970  shared/misc/TESTrackedStats.cpp:39
namespace ns_init_TESTrackedEvents_strSpeechSuccesses {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSpeechSuccesses();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSpeechSuccesses()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSpeechSuccesses, "Speech Successes");
    atexit_atonexit(atexit_TESTrackedEvents_strSpeechSuccesses);
}
}   // namespace ns_init_TESTrackedEvents_strSpeechSuccesses

// @f4 0x1429b89a0  shared/misc/TESTrackedStats.cpp:30
namespace ns_init_TESTrackedEvents_strStimpaksTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strStimpaksTaken();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strStimpaksTaken()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strStimpaksTaken, "Stimpaks Taken");
    atexit_atonexit(atexit_TESTrackedEvents_strStimpaksTaken);
}
}   // namespace ns_init_TESTrackedEvents_strStimpaksTaken

// @f4 0x1429b89d0  shared/misc/TESTrackedStats.cpp:92
namespace ns_init_TESTrackedEvents_strSupplyLinesCreated {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSupplyLinesCreated();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSupplyLinesCreated()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSupplyLinesCreated, "Supply Lines Created");
    atexit_atonexit(atexit_TESTrackedEvents_strSupplyLinesCreated);
}
}   // namespace ns_init_TESTrackedEvents_strSupplyLinesCreated

// @f4 0x1429b8a00  shared/misc/TESTrackedStats.cpp:107
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSurvivalDenied();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSurvivalDenied()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSurvivalDenied, "Survival Denied");
    atexit_atonexit(atexit_TESTrackedEvents_strSurvivalDenied);
}

// @f4 0x1429b8a30  shared/misc/TESTrackedStats.cpp:51
namespace ns_init_TESTrackedEvents_strSurvivalLevelUps {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSurvivalLevelUps();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSurvivalLevelUps()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSurvivalLevelUps, "Survival Level-Ups");
    atexit_atonexit(atexit_TESTrackedEvents_strSurvivalLevelUps);
}
}   // namespace ns_init_TESTrackedEvents_strSurvivalLevelUps

// @f4 0x1429b8a60  shared/misc/TESTrackedStats.cpp:69
namespace ns_init_TESTrackedEvents_strSynthsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSynthsKilled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strSynthsKilled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strSynthsKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strSynthsKilled, "Synths Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strSynthsKilled);
}
}   // namespace ns_init_TESTrackedEvents_strSynthsKilled

// @f4 0x1429b8a90  shared/misc/TESTrackedStats.cpp:35
namespace ns_init_TESTrackedEvents_strTimesAddicted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTimesAddicted;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strTimesAddicted();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strTimesAddicted()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strTimesAddicted, "Times Addicted");
    atexit_atonexit(atexit_TESTrackedEvents_strTimesAddicted);
}
}   // namespace ns_init_TESTrackedEvents_strTimesAddicted

// @f4 0x1429b8ac0  shared/misc/TESTrackedStats.cpp:103
namespace ns_init_TESTrackedEvents_strTrespasses {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTrespasses;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strTrespasses();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strTrespasses()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strTrespasses, "Trespasses");
    atexit_atonexit(atexit_TESTrackedEvents_strTrespasses);
}
}   // namespace ns_init_TESTrackedEvents_strTrespasses

// @f4 0x1429b8af0  shared/misc/TESTrackedStats.cpp:70
namespace ns_init_TESTrackedEvents_strTurretsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTurretsKilled;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strTurretsKilled();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strTurretsKilled()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strTurretsKilled, "Turrets Killed");
    atexit_atonexit(atexit_TESTrackedEvents_strTurretsKilled);
}
}   // namespace ns_init_TESTrackedEvents_strTurretsKilled

// @f4 0x1429b8b20  shared/misc/TESTrackedStats.cpp:47
namespace ns_init_TESTrackedEvents_strWastelandWhispers {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strWastelandWhispers();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strWastelandWhispers()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strWastelandWhispers, "Wasteland Whispers");
    atexit_atonexit(atexit_TESTrackedEvents_strWastelandWhispers);
}
}   // namespace ns_init_TESTrackedEvents_strWastelandWhispers

// @f4 0x1429b8b50  shared/misc/TESTrackedStats.cpp:113
namespace ns_init_TESTrackedEvents_strWater {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWater;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strWater();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strWater()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strWater, "Water");
    atexit_atonexit(atexit_TESTrackedEvents_strWater);
}
}   // namespace ns_init_TESTrackedEvents_strWater

// @f4 0x1429b8b80  shared/misc/TESTrackedStats.cpp:75
namespace ns_init_TESTrackedEvents_strWeaponsDisarmed {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strWeaponsDisarmed();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strWeaponsDisarmed()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strWeaponsDisarmed, "Weapons Disarmed");
    atexit_atonexit(atexit_TESTrackedEvents_strWeaponsDisarmed);
}
}   // namespace ns_init_TESTrackedEvents_strWeaponsDisarmed

// @f4 0x1429b8bb0  shared/misc/TESTrackedStats.cpp:84
namespace ns_init_TESTrackedEvents_strWeaponsImproved {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strWeaponsImproved();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strWeaponsImproved()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strWeaponsImproved, "Weapons Improved");
    atexit_atonexit(atexit_TESTrackedEvents_strWeaponsImproved);
}
}   // namespace ns_init_TESTrackedEvents_strWeaponsImproved

// @f4 0x1429b8be0  shared/misc/TESTrackedStats.cpp:89
namespace ns_init_TESTrackedEvents_strWorkshopsUnlocked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_TESTrackedEvents_strWorkshopsUnlocked();
int atexit_atonexit(void (*cleanup)());

void init_TESTrackedEvents_strWorkshopsUnlocked()
{
    BSFixedString_ctor_char(&TESTrackedEvents_strWorkshopsUnlocked, "Workshops Unlocked");
    atexit_atonexit(atexit_TESTrackedEvents_strWorkshopsUnlocked);
}
}   // namespace ns_init_TESTrackedEvents_strWorkshopsUnlocked

// @f4 0x142b5c560
namespace ns_atexit_TESTrackedEvents_sMiscStatAnimalsFriended {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAnimalsFriended;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatAnimalsFriended()
{
    TESTrackedEvents_sMiscStatAnimalsFriended.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatAnimalsFriended);
    Setting_dtor(&TESTrackedEvents_sMiscStatAnimalsFriended);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatAnimalsFriended

// @f4 0x142b5c5a0
namespace ns_atexit_TESTrackedEvents_sMiscStatAnimalsKilled {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAnimalsKilled;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatAnimalsKilled()
{
    TESTrackedEvents_sMiscStatAnimalsKilled.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatAnimalsKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatAnimalsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatAnimalsKilled

// @f4 0x142b5c5e0
namespace ns_atexit_TESTrackedEvents_sMiscStatArmorImproved {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatArmorImproved;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatArmorImproved()
{
    TESTrackedEvents_sMiscStatArmorImproved.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatArmorImproved);
    Setting_dtor(&TESTrackedEvents_sMiscStatArmorImproved);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatArmorImproved

// @f4 0x142b5c620
namespace ns_atexit_TESTrackedEvents_sMiscStatAssaults {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatAssaults;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatAssaults()
{
    TESTrackedEvents_sMiscStatAssaults.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatAssaults);
    Setting_dtor(&TESTrackedEvents_sMiscStatAssaults);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatAssaults

// @f4 0x142b5c660
namespace ns_atexit_TESTrackedEvents_sMiscStatBackstabs {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBackstabs;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatBackstabs()
{
    TESTrackedEvents_sMiscStatBackstabs.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatBackstabs);
    Setting_dtor(&TESTrackedEvents_sMiscStatBackstabs);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatBackstabs

// @f4 0x142b5c6a0
namespace ns_atexit_TESTrackedEvents_sMiscStatBoSQuestsCompleted {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBoSQuestsCompleted;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatBoSQuestsCompleted()
{
    TESTrackedEvents_sMiscStatBoSQuestsCompleted.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatBoSQuestsCompleted);
    Setting_dtor(&TESTrackedEvents_sMiscStatBoSQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatBoSQuestsCompleted

// @f4 0x142b5c6e0
namespace ns_atexit_TESTrackedEvents_sMiscStatBobbleheadsCollected {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBobbleheadsCollected;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatBobbleheadsCollected()
{
    TESTrackedEvents_sMiscStatBobbleheadsCollected.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatBobbleheadsCollected);
    Setting_dtor(&TESTrackedEvents_sMiscStatBobbleheadsCollected);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatBobbleheadsCollected

// @f4 0x142b5c720
namespace ns_atexit_TESTrackedEvents_sMiscStatBrightIdeas {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatBrightIdeas;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatBrightIdeas()
{
    TESTrackedEvents_sMiscStatBrightIdeas.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatBrightIdeas);
    Setting_dtor(&TESTrackedEvents_sMiscStatBrightIdeas);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatBrightIdeas

// @f4 0x142b5c760
namespace ns_atexit_TESTrackedEvents_sMiscStatBuildings {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection
{
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* SettingT_GameSettingCollection_vftable;
extern GameSetting TESTrackedEvents_sMiscStatBuildings;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_TESTrackedEvents_sMiscStatBuildings()
{
    TESTrackedEvents_sMiscStatBuildings.dispatch = &SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatBuildings);
    return Setting_dtor(&TESTrackedEvents_sMiscStatBuildings);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatBuildings

// @f4 0x142b5c7a0
namespace ns_atexit_TESTrackedEvents_sMiscStatCapsFound {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCapsFound;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatCapsFound()
{
    TESTrackedEvents_sMiscStatCapsFound.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatCapsFound);
    Setting_dtor(&TESTrackedEvents_sMiscStatCapsFound);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatCapsFound

// @f4 0x142b5c7e0
namespace ns_atexit_TESTrackedEvents_sMiscStatChemsCrafted {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChemsCrafted;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatChemsCrafted()
{
    TESTrackedEvents_sMiscStatChemsCrafted.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatChemsCrafted);
    Setting_dtor(&TESTrackedEvents_sMiscStatChemsCrafted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatChemsCrafted

// @f4 0x142b5c820
namespace ns_atexit_TESTrackedEvents_sMiscStatChemsTaken {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChemsTaken;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatChemsTaken()
{
    TESTrackedEvents_sMiscStatChemsTaken.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatChemsTaken);
    Setting_dtor(&TESTrackedEvents_sMiscStatChemsTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatChemsTaken

// @f4 0x142b5c860
namespace ns_atexit_TESTrackedEvents_sMiscStatChestsLooted {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatChestsLooted;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatChestsLooted()
{
    TESTrackedEvents_sMiscStatChestsLooted.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatChestsLooted);
    Setting_dtor(&TESTrackedEvents_sMiscStatChestsLooted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatChestsLooted

// @f4 0x142b5c8a0
namespace ns_atexit_TESTrackedEvents_sMiscStatComputersHacked {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatComputersHacked;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatComputersHacked()
{
    TESTrackedEvents_sMiscStatComputersHacked.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatComputersHacked);
    Setting_dtor(&TESTrackedEvents_sMiscStatComputersHacked);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatComputersHacked

// @f4 0x142b5c8e0
namespace ns_atexit_TESTrackedEvents_sMiscStatCoresEjected {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCoresEjected;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatCoresEjected()
{
    TESTrackedEvents_sMiscStatCoresEjected.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatCoresEjected);
    Setting_dtor(&TESTrackedEvents_sMiscStatCoresEjected);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatCoresEjected

// @f4 0x142b5c920
namespace ns_atexit_TESTrackedEvents_sMiscStatCorpsesEaten {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCorpsesEaten;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatCorpsesEaten()
{
    TESTrackedEvents_sMiscStatCorpsesEaten.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatCorpsesEaten);
    Setting_dtor(&TESTrackedEvents_sMiscStatCorpsesEaten);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatCorpsesEaten

// @f4 0x142b5c960
namespace ns_atexit_TESTrackedEvents_sMiscStatCreaturesKilled {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatCreaturesKilled;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatCreaturesKilled()
{
    TESTrackedEvents_sMiscStatCreaturesKilled.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatCreaturesKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatCreaturesKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatCreaturesKilled

// @f4 0x142b5c9a0
namespace ns_atexit_TESTrackedEvents_sMiscStatCriticalStrikes {
struct GameSetting
{
    const void* const* dispatch;
    uint64_t value;
    const char* name;
};

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern const void* const SettingT_GameSettingCollection_vftable[];
extern GameSetting TESTrackedEvents_sMiscStatCriticalStrikes;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_TESTrackedEvents_sMiscStatCriticalStrikes()
{
    TESTrackedEvents_sMiscStatCriticalStrikes.dispatch = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatCriticalStrikes);
    Setting_dtor(&TESTrackedEvents_sMiscStatCriticalStrikes);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatCriticalStrikes

// @f4 0x142b5c9e0
namespace ns_atexit_TESTrackedEvents_sMiscStatDLC01QuestsCompleted {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDLC01QuestsCompleted;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatDLC01QuestsCompleted()
{
    TESTrackedEvents_sMiscStatDLC01QuestsCompleted.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
    Setting_dtor(&TESTrackedEvents_sMiscStatDLC01QuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatDLC01QuestsCompleted

// @f4 0x142b5ca20
namespace ns_atexit_TESTrackedEvents_sMiscStatDaysPassed {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDaysPassed;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatDaysPassed()
{
    TESTrackedEvents_sMiscStatDaysPassed.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatDaysPassed);
    Setting_dtor(&TESTrackedEvents_sMiscStatDaysPassed);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatDaysPassed

// @f4 0x142b5ca60
namespace ns_atexit_TESTrackedEvents_sMiscStatDaysSurvived {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDaysSurvived;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatDaysSurvived()
{
    TESTrackedEvents_sMiscStatDaysSurvived.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatDaysSurvived);
    Setting_dtor(&TESTrackedEvents_sMiscStatDaysSurvived);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatDaysSurvived

// @f4 0x142b5caa0
namespace ns_atexit_TESTrackedEvents_sMiscStatDungeonsCleared {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatDungeonsCleared;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatDungeonsCleared()
{
    TESTrackedEvents_sMiscStatDungeonsCleared.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatDungeonsCleared);
    Setting_dtor(&TESTrackedEvents_sMiscStatDungeonsCleared);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatDungeonsCleared

// @f4 0x142b5cae0
namespace ns_atexit_TESTrackedEvents_sMiscStatFatmanDeaths {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFatmanDeaths;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFatmanDeaths()
{
    TESTrackedEvents_sMiscStatFatmanDeaths.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFatmanDeaths);
    Setting_dtor(&TESTrackedEvents_sMiscStatFatmanDeaths);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFatmanDeaths

// @f4 0x142b5cb20
namespace ns_atexit_TESTrackedEvents_sMiscStatFitsOfRage {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFitsOfRage;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFitsOfRage()
{
    TESTrackedEvents_sMiscStatFitsOfRage.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFitsOfRage);
    Setting_dtor(&TESTrackedEvents_sMiscStatFitsOfRage);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFitsOfRage

// @f4 0x142b5cb60
namespace ns_atexit_TESTrackedEvents_sMiscStatFood {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFood;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFood()
{
    TESTrackedEvents_sMiscStatFood.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFood);
    Setting_dtor(&TESTrackedEvents_sMiscStatFood);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFood

// @f4 0x142b5cba0
namespace ns_atexit_TESTrackedEvents_sMiscStatFoodCooked {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFoodCooked;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFoodCooked()
{
    TESTrackedEvents_sMiscStatFoodCooked.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFoodCooked);
    Setting_dtor(&TESTrackedEvents_sMiscStatFoodCooked);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFoodCooked

// @f4 0x142b5cbe0
namespace ns_atexit_TESTrackedEvents_sMiscStatFoodEaten {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFoodEaten;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFoodEaten()
{
    TESTrackedEvents_sMiscStatFoodEaten.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFoodEaten);
    Setting_dtor(&TESTrackedEvents_sMiscStatFoodEaten);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFoodEaten

// @f4 0x142b5cc20
namespace ns_atexit_TESTrackedEvents_sMiscStatFourLeafClovers {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFourLeafClovers;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFourLeafClovers()
{
    TESTrackedEvents_sMiscStatFourLeafClovers.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFourLeafClovers);
    Setting_dtor(&TESTrackedEvents_sMiscStatFourLeafClovers);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFourLeafClovers

// @f4 0x142b5cc60
namespace ns_atexit_TESTrackedEvents_sMiscStatFusionCoresConsumed {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatFusionCoresConsumed;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatFusionCoresConsumed()
{
    TESTrackedEvents_sMiscStatFusionCoresConsumed.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatFusionCoresConsumed);
    Setting_dtor(&TESTrackedEvents_sMiscStatFusionCoresConsumed);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatFusionCoresConsumed

// @f4 0x142b5cca0
namespace ns_atexit_TESTrackedEvents_sMiscStatGrandSlams {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatGrandSlams;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatGrandSlams()
{
    TESTrackedEvents_sMiscStatGrandSlams.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatGrandSlams);
    Setting_dtor(&TESTrackedEvents_sMiscStatGrandSlams);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatGrandSlams

// @f4 0x142b5cce0
namespace ns_atexit_TESTrackedEvents_sMiscStatGrimReaperSprints {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatGrimReaperSprints;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatGrimReaperSprints()
{
    TESTrackedEvents_sMiscStatGrimReaperSprints.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatGrimReaperSprints);
    Setting_dtor(&TESTrackedEvents_sMiscStatGrimReaperSprints);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatGrimReaperSprints

// @f4 0x142b5cd20
namespace ns_atexit_TESTrackedEvents_sMiscStatHappiness {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatHappiness;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatHappiness()
{
    TESTrackedEvents_sMiscStatHappiness.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatHappiness);
    Setting_dtor(&TESTrackedEvents_sMiscStatHappiness);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatHappiness

// @f4 0x142b5cd60
namespace ns_atexit_TESTrackedEvents_sMiscStatHoursSlept {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatHoursSlept" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatHoursSlept;

void SettingDestructor_sMiscStatHoursSlept()
{
    TESTrackedEvents_sMiscStatHoursSlept = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatHoursSlept);

    Setting_dtor(&TESTrackedEvents_sMiscStatHoursSlept);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatHoursSlept

// @f4 0x142b5cda0
namespace ns_atexit_TESTrackedEvents_sMiscStatHoursWaiting {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatHoursWaiting" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatHoursWaiting;

void SettingDestructor_sMiscStatHoursWaiting()
{
    TESTrackedEvents_sMiscStatHoursWaiting = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatHoursWaiting);

    Setting_dtor(&TESTrackedEvents_sMiscStatHoursWaiting);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatHoursWaiting

// @f4 0x142b5cde0
namespace ns_atexit_TESTrackedEvents_sMiscStatInstQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatInstQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatInstQuestsCompleted;

void SettingDestructor_sMiscStatInstQuestsCompleted()
{
    TESTrackedEvents_sMiscStatInstQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatInstQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatInstQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatInstQuestsCompleted

// @f4 0x142b5ce20
namespace ns_atexit_TESTrackedEvents_sMiscStatIntimidations {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatIntimidations" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatIntimidations;

void SettingDestructor_sMiscStatIntimidations()
{
    TESTrackedEvents_sMiscStatIntimidations = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatIntimidations);

    Setting_dtor(&TESTrackedEvents_sMiscStatIntimidations);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatIntimidations

// @f4 0x142b5ce60
namespace ns_atexit_TESTrackedEvents_sMiscStatInvestmentsMade {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatInvestmentsMade" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatInvestmentsMade;

void SettingDestructor_sMiscStatInvestmentsMade()
{
    TESTrackedEvents_sMiscStatInvestmentsMade = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatInvestmentsMade);

    Setting_dtor(&TESTrackedEvents_sMiscStatInvestmentsMade);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatInvestmentsMade

// @f4 0x142b5cea0
namespace ns_atexit_TESTrackedEvents_sMiscStatItemsScrapped {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatItemsScrapped" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatItemsScrapped;

void SettingDestructor_sMiscStatItemsScrapped()
{
    TESTrackedEvents_sMiscStatItemsScrapped = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatItemsScrapped);

    Setting_dtor(&TESTrackedEvents_sMiscStatItemsScrapped);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatItemsScrapped

// @f4 0x142b5cee0
namespace ns_atexit_TESTrackedEvents_sMiscStatItemsStolen {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatItemsStolen" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatItemsStolen;

void SettingDestructor_sMiscStatItemsStolen()
{
    TESTrackedEvents_sMiscStatItemsStolen = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatItemsStolen);

    Setting_dtor(&TESTrackedEvents_sMiscStatItemsStolen);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatItemsStolen

// @f4 0x142b5cf20
namespace ns_atexit_TESTrackedEvents_sMiscStatJunkCollected {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatJunkCollected;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatJunkCollected()
{
    TESTrackedEvents_sMiscStatJunkCollected.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatJunkCollected);
    Setting_dtor(&TESTrackedEvents_sMiscStatJunkCollected);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatJunkCollected

// @f4 0x142b5cf60
namespace ns_atexit_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatLegendaryEnemiesKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLegendaryEnemiesKilled;

void SettingDestructor_sMiscStatLegendaryEnemiesKilled()
{
    TESTrackedEvents_sMiscStatLegendaryEnemiesKilled = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatLegendaryEnemiesKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatLegendaryEnemiesKilled

// @f4 0x142b5cfa0
namespace ns_atexit_TESTrackedEvents_sMiscStatLocationsDiscovered {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatLocationsDiscovered" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLocationsDiscovered;

void SettingDestructor_sMiscStatLocationsDiscovered()
{
    TESTrackedEvents_sMiscStatLocationsDiscovered = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatLocationsDiscovered);

    Setting_dtor(&TESTrackedEvents_sMiscStatLocationsDiscovered);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatLocationsDiscovered

// @f4 0x142b5cfe0
namespace ns_atexit_TESTrackedEvents_sMiscStatLocksPicked {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatLocksPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatLocksPicked;

void SettingDestructor_sMiscStatLocksPicked()
{
    TESTrackedEvents_sMiscStatLocksPicked = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatLocksPicked);

    Setting_dtor(&TESTrackedEvents_sMiscStatLocksPicked);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatLocksPicked

// @f4 0x142b5d020
namespace ns_atexit_TESTrackedEvents_sMiscStatMMQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMMQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMMQuestsCompleted;

void SettingDestructor_sMiscStatMMQuestsCompleted()
{
    TESTrackedEvents_sMiscStatMMQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMMQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMMQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMMQuestsCompleted

// @f4 0x142b5d060
namespace ns_atexit_TESTrackedEvents_sMiscStatMainQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMainQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMainQuestsCompleted;

void SettingDestructor_sMiscStatMainQuestsCompleted()
{
    TESTrackedEvents_sMiscStatMainQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMainQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMainQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMainQuestsCompleted

// @f4 0x142b5d0a0
namespace ns_atexit_TESTrackedEvents_sMiscStatMinesDisarmed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinesDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinesDisarmed;

void SettingDestructor_sMiscStatMinesDisarmed()
{
    TESTrackedEvents_sMiscStatMinesDisarmed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinesDisarmed);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinesDisarmed);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinesDisarmed

// @f4 0x142b5d0e0
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameAtomicCommand {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameAtomicCommand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameAtomicCommand;

void SettingDestructor_sMiscStatMinigameAtomicCommand()
{
    TESTrackedEvents_sMiscStatMinigameAtomicCommand = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameAtomicCommand);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameAtomicCommand);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameAtomicCommand

// @f4 0x142b5d120
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameAutomatron {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameAutomatron" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameAutomatron;

void SettingDestructor_sMiscStatMinigameAutomatron()
{
    TESTrackedEvents_sMiscStatMinigameAutomatron = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameAutomatron);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameAutomatron);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameAutomatron

// @f4 0x142b5d160
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameGrognak {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameGrognak" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameGrognak;

void SettingDestructor_sMiscStatMinigameGrognak()
{
    TESTrackedEvents_sMiscStatMinigameGrognak = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameGrognak);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameGrognak);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameGrognak

// @f4 0x142b5d1a0
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameJangles {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameJangles" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameJangles;

void SettingDestructor_sMiscStatMinigameJangles()
{
    TESTrackedEvents_sMiscStatMinigameJangles = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameJangles);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameJangles);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameJangles

// @f4 0x142b5d1e0
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigamePipfall {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigamePipfall" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigamePipfall;

void SettingDestructor_sMiscStatMinigamePipfall()
{
    TESTrackedEvents_sMiscStatMinigamePipfall = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigamePipfall);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigamePipfall);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigamePipfall

// @f4 0x142b5d220
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameRedMenace {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameRedMenace" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameRedMenace;

void SettingDestructor_sMiscStatMinigameRedMenace()
{
    TESTrackedEvents_sMiscStatMinigameRedMenace = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameRedMenace);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameRedMenace);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameRedMenace

// @f4 0x142b5d260
namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameZetaInvaders {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMinigameZetaInvaders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMinigameZetaInvaders;

void SettingDestructor_sMiscStatMinigameZetaInvaders()
{
    TESTrackedEvents_sMiscStatMinigameZetaInvaders = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMinigameZetaInvaders);

    Setting_dtor(&TESTrackedEvents_sMiscStatMinigameZetaInvaders);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMinigameZetaInvaders

// @f4 0x142b5d2a0
namespace ns_atexit_TESTrackedEvents_sMiscStatMiscObjectivesCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMiscObjectivesCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMiscObjectivesCompleted;

void SettingDestructor_sMiscStatMiscObjectivesCompleted()
{
    TESTrackedEvents_sMiscStatMiscObjectivesCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMiscObjectivesCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatMiscObjectivesCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMiscObjectivesCompleted

// @f4 0x142b5d2e0
namespace ns_atexit_TESTrackedEvents_sMiscStatMoneyShots {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMoneyShots" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMoneyShots;

void SettingDestructor_sMiscStatMoneyShots()
{
    TESTrackedEvents_sMiscStatMoneyShots = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMoneyShots);

    Setting_dtor(&TESTrackedEvents_sMiscStatMoneyShots);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMoneyShots

// @f4 0x142b5d320
namespace ns_atexit_TESTrackedEvents_sMiscStatMostCapsCarried {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMostCapsCarried" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMostCapsCarried;

void SettingDestructor_sMiscStatMostCapsCarried()
{
    TESTrackedEvents_sMiscStatMostCapsCarried = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMostCapsCarried);

    Setting_dtor(&TESTrackedEvents_sMiscStatMostCapsCarried);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMostCapsCarried

// @f4 0x142b5d360
namespace ns_atexit_TESTrackedEvents_sMiscStatMurders {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMurders" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMurders;

void SettingDestructor_sMiscStatMurders()
{
    TESTrackedEvents_sMiscStatMurders = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMurders);

    Setting_dtor(&TESTrackedEvents_sMiscStatMurders);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMurders

// @f4 0x142b5d3a0
namespace ns_atexit_TESTrackedEvents_sMiscStatMysteriousStrangerVisits {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatMysteriousStrangerVisits" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatMysteriousStrangerVisits;

void SettingDestructor_sMiscStatMysteriousStrangerVisits()
{
    TESTrackedEvents_sMiscStatMysteriousStrangerVisits = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatMysteriousStrangerVisits);

    Setting_dtor(&TESTrackedEvents_sMiscStatMysteriousStrangerVisits);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatMysteriousStrangerVisits

// @f4 0x142b5d3e0
namespace ns_atexit_TESTrackedEvents_sMiscStatObjectsBuilt {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatObjectsBuilt" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatObjectsBuilt;

void SettingDestructor_sMiscStatObjectsBuilt()
{
    TESTrackedEvents_sMiscStatObjectsBuilt = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatObjectsBuilt);

    Setting_dtor(&TESTrackedEvents_sMiscStatObjectsBuilt);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatObjectsBuilt

// @f4 0x142b5d420
namespace ns_atexit_TESTrackedEvents_sMiscStatPantsExploded {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPantsExploded" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPantsExploded;

void SettingDestructor_sMiscStatPantsExploded()
{
    TESTrackedEvents_sMiscStatPantsExploded = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPantsExploded);

    Setting_dtor(&TESTrackedEvents_sMiscStatPantsExploded);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPantsExploded

// @f4 0x142b5d460
namespace ns_atexit_TESTrackedEvents_sMiscStatParalyzingPunches {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatParalyzingPunches" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatParalyzingPunches;

void SettingDestructor_sMiscStatParalyzingPunches()
{
    TESTrackedEvents_sMiscStatParalyzingPunches = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatParalyzingPunches);

    Setting_dtor(&TESTrackedEvents_sMiscStatParalyzingPunches);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatParalyzingPunches

// @f4 0x142b5d4a0
namespace ns_atexit_TESTrackedEvents_sMiscStatPeople {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPeople" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPeople;

void SettingDestructor_sMiscStatPeople()
{
    TESTrackedEvents_sMiscStatPeople = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPeople);

    Setting_dtor(&TESTrackedEvents_sMiscStatPeople);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPeople

// @f4 0x142b5d4e0
namespace ns_atexit_TESTrackedEvents_sMiscStatPeopleKilled {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPeopleKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPeopleKilled;

void SettingDestructor_sMiscStatPeopleKilled()
{
    TESTrackedEvents_sMiscStatPeopleKilled = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPeopleKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatPeopleKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPeopleKilled

// @f4 0x142b5d520
namespace ns_atexit_TESTrackedEvents_sMiscStatPlantsHarvested {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPlantsHarvested" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPlantsHarvested;

void SettingDestructor_sMiscStatPlantsHarvested()
{
    TESTrackedEvents_sMiscStatPlantsHarvested = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPlantsHarvested);

    Setting_dtor(&TESTrackedEvents_sMiscStatPlantsHarvested);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPlantsHarvested

// @f4 0x142b5d560
namespace ns_atexit_TESTrackedEvents_sMiscStatPocketsPicked {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPocketsPicked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPocketsPicked;

void SettingDestructor_sMiscStatPocketsPicked()
{
    TESTrackedEvents_sMiscStatPocketsPicked = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPocketsPicked);

    Setting_dtor(&TESTrackedEvents_sMiscStatPocketsPicked);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPocketsPicked

// @f4 0x142b5d5a0
namespace ns_atexit_TESTrackedEvents_sMiscStatPower {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatPower" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatPower;

void SettingDestructor_sMiscStatPower()
{
    TESTrackedEvents_sMiscStatPower = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatPower);

    Setting_dtor(&TESTrackedEvents_sMiscStatPower);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatPower

// @f4 0x142b5d5e0
namespace ns_atexit_TESTrackedEvents_sMiscStatQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatQuestsCompleted;

void SettingDestructor_sMiscStatQuestsCompleted()
{
    TESTrackedEvents_sMiscStatQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatQuestsCompleted

// @f4 0x142b5d620
namespace ns_atexit_TESTrackedEvents_sMiscStatRRQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatRRQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRRQuestsCompleted;

void SettingDestructor_sMiscStatRRQuestsCompleted()
{
    TESTrackedEvents_sMiscStatRRQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRRQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatRRQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRRQuestsCompleted

// @f4 0x142b5d660
namespace ns_atexit_TESTrackedEvents_sMiscStatRadAwayTaken {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatRadAwayTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRadAwayTaken;

void SettingDestructor_sMiscStatRadAwayTaken()
{
    TESTrackedEvents_sMiscStatRadAwayTaken = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRadAwayTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatRadAwayTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRadAwayTaken

// @f4 0x142b5d6a0
namespace ns_atexit_TESTrackedEvents_sMiscStatRadXTaken {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatRadXTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRadXTaken;

void SettingDestructor_sMiscStatRadXTaken()
{
    TESTrackedEvents_sMiscStatRadXTaken = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRadXTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatRadXTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRadXTaken

// @f4 0x142b5d6e0
namespace ns_atexit_TESTrackedEvents_sMiscStatRicochets {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatRicochets" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRicochets;

void SettingDestructor_sMiscStatRicochets()
{
    TESTrackedEvents_sMiscStatRicochets = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRicochets);

    Setting_dtor(&TESTrackedEvents_sMiscStatRicochets);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRicochets

// @f4 0x142b5d720
namespace ns_atexit_TESTrackedEvents_sMiscStatRobotsDisabled {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatRobotsDisabled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatRobotsDisabled;

void SettingDestructor_sMiscStatRobotsDisabled()
{
    TESTrackedEvents_sMiscStatRobotsDisabled = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRobotsDisabled);

    Setting_dtor(&TESTrackedEvents_sMiscStatRobotsDisabled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRobotsDisabled

// @f4 0x142b5d760
namespace ns_atexit_TESTrackedEvents_sMiscStatRobotsKilled {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatRobotsKilled;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatRobotsKilled()
{
    TESTrackedEvents_sMiscStatRobotsKilled.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatRobotsKilled);
    Setting_dtor(&TESTrackedEvents_sMiscStatRobotsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatRobotsKilled

// @f4 0x142b5d7a0
namespace ns_atexit_TESTrackedEvents_sMiscStatSandmanKills {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSandmanKills" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSandmanKills;

void SettingDestructor_sMiscStatSandmanKills()
{
    TESTrackedEvents_sMiscStatSandmanKills = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSandmanKills);

    Setting_dtor(&TESTrackedEvents_sMiscStatSandmanKills);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSandmanKills

// @f4 0x142b5d7e0
namespace ns_atexit_TESTrackedEvents_sMiscStatSideQuestsCompleted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSideQuestsCompleted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSideQuestsCompleted;

void SettingDestructor_sMiscStatSideQuestsCompleted()
{
    TESTrackedEvents_sMiscStatSideQuestsCompleted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSideQuestsCompleted);

    Setting_dtor(&TESTrackedEvents_sMiscStatSideQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSideQuestsCompleted

// @f4 0x142b5d820
namespace ns_atexit_TESTrackedEvents_sMiscStatSkillBooksRead {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSkillBooksRead" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSkillBooksRead;

void SettingDestructor_sMiscStatSkillBooksRead()
{
    TESTrackedEvents_sMiscStatSkillBooksRead = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSkillBooksRead);

    Setting_dtor(&TESTrackedEvents_sMiscStatSkillBooksRead);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSkillBooksRead

// @f4 0x142b5d860
namespace ns_atexit_TESTrackedEvents_sMiscStatSneakAttacks {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSneakAttacks" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSneakAttacks;

void SettingDestructor_sMiscStatSneakAttacks()
{
    TESTrackedEvents_sMiscStatSneakAttacks = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSneakAttacks);

    Setting_dtor(&TESTrackedEvents_sMiscStatSneakAttacks);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSneakAttacks

// @f4 0x142b5d8a0
namespace ns_atexit_TESTrackedEvents_sMiscStatSpeechSuccesses {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSpeechSuccesses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSpeechSuccesses;

void SettingDestructor_sMiscStatSpeechSuccesses()
{
    TESTrackedEvents_sMiscStatSpeechSuccesses = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSpeechSuccesses);

    Setting_dtor(&TESTrackedEvents_sMiscStatSpeechSuccesses);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSpeechSuccesses

// @f4 0x142b5d8e0
namespace ns_atexit_TESTrackedEvents_sMiscStatStimpaksTaken {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatStimpaksTaken" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatStimpaksTaken;

void SettingDestructor_sMiscStatStimpaksTaken()
{
    TESTrackedEvents_sMiscStatStimpaksTaken = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatStimpaksTaken);

    Setting_dtor(&TESTrackedEvents_sMiscStatStimpaksTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatStimpaksTaken

// @f4 0x142b5d920
namespace ns_atexit_TESTrackedEvents_sMiscStatSupplyLinesCreated {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSuppyLinesCreated" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSupplyLinesCreated;

void SettingDestructor_sMiscStatSuppyLinesCreated()
{
    TESTrackedEvents_sMiscStatSupplyLinesCreated = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSupplyLinesCreated);

    Setting_dtor(&TESTrackedEvents_sMiscStatSupplyLinesCreated);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSupplyLinesCreated

// @f4 0x142b5d960
namespace ns_atexit_TESTrackedEvents_sMiscStatSurvivalLevelUps {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSurvivalLevelUps" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSurvivalLevelUps;

void SettingDestructor_sMiscStatSurvivalLevelUps()
{
    TESTrackedEvents_sMiscStatSurvivalLevelUps = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSurvivalLevelUps);

    Setting_dtor(&TESTrackedEvents_sMiscStatSurvivalLevelUps);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSurvivalLevelUps

// @f4 0x142b5d9a0
namespace ns_atexit_TESTrackedEvents_sMiscStatSynthsKilled {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatSynthsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatSynthsKilled;

void SettingDestructor_sMiscStatSynthsKilled()
{
    TESTrackedEvents_sMiscStatSynthsKilled = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatSynthsKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatSynthsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatSynthsKilled

// @f4 0x142b5d9e0
namespace ns_atexit_TESTrackedEvents_sMiscStatTimesAddicted {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatTimesAddicted" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTimesAddicted;

void SettingDestructor_sMiscStatTimesAddicted()
{
    TESTrackedEvents_sMiscStatTimesAddicted = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatTimesAddicted);

    Setting_dtor(&TESTrackedEvents_sMiscStatTimesAddicted);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatTimesAddicted

// @f4 0x142b5da20
namespace ns_atexit_TESTrackedEvents_sMiscStatTrespasses {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatTrespasses" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTrespasses;

void SettingDestructor_sMiscStatTrespasses()
{
    TESTrackedEvents_sMiscStatTrespasses = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatTrespasses);

    Setting_dtor(&TESTrackedEvents_sMiscStatTrespasses);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatTrespasses

// @f4 0x142b5da60
namespace ns_atexit_TESTrackedEvents_sMiscStatTurretsKilled {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatTurretsKilled" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatTurretsKilled;

void SettingDestructor_sMiscStatTurretsKilled()
{
    TESTrackedEvents_sMiscStatTurretsKilled = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatTurretsKilled);

    Setting_dtor(&TESTrackedEvents_sMiscStatTurretsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatTurretsKilled

// @f4 0x142b5daa0
namespace ns_atexit_TESTrackedEvents_sMiscStatWastelandWhispers {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatWastelandWhispers" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWastelandWhispers;

void SettingDestructor_sMiscStatWastelandWhispers()
{
    TESTrackedEvents_sMiscStatWastelandWhispers = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatWastelandWhispers);

    Setting_dtor(&TESTrackedEvents_sMiscStatWastelandWhispers);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatWastelandWhispers

// @f4 0x142b5dae0
namespace ns_atexit_TESTrackedEvents_sMiscStatWater {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatWater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWater;

void SettingDestructor_sMiscStatWater()
{
    TESTrackedEvents_sMiscStatWater = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatWater);

    Setting_dtor(&TESTrackedEvents_sMiscStatWater);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatWater

// @f4 0x142b5db20
namespace ns_atexit_TESTrackedEvents_sMiscStatWeaponsDisarmed {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatWeaponsDisarmed" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWeaponsDisarmed;

void SettingDestructor_sMiscStatWeaponsDisarmed()
{
    TESTrackedEvents_sMiscStatWeaponsDisarmed = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatWeaponsDisarmed);

    Setting_dtor(&TESTrackedEvents_sMiscStatWeaponsDisarmed);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatWeaponsDisarmed

// @f4 0x142b5db60
namespace ns_atexit_TESTrackedEvents_sMiscStatWeaponsImproved {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESTrackedEvents_sMiscStatWeaponsImproved;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESTrackedEvents_sMiscStatWeaponsImproved()
{
    TESTrackedEvents_sMiscStatWeaponsImproved.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatWeaponsImproved);
    Setting_dtor(&TESTrackedEvents_sMiscStatWeaponsImproved);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatWeaponsImproved

// @f4 0x142b5dba0
namespace ns_atexit_TESTrackedEvents_sMiscStatWorkshopsUnlocked {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sMiscStatWorkshopsUnlocked" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sMiscStatWorkshopsUnlocked;

void SettingDestructor_sMiscStatWorkshopsUnlocked()
{
    TESTrackedEvents_sMiscStatWorkshopsUnlocked = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sMiscStatWorkshopsUnlocked);

    Setting_dtor(&TESTrackedEvents_sMiscStatWorkshopsUnlocked);
}
}   // namespace ns_atexit_TESTrackedEvents_sMiscStatWorkshopsUnlocked

// @f4 0x142b5dbe0
namespace ns_atexit_TESTrackedEvents_sPlayedFutureRetroHolotape {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sPlayedFutureRetroHolotape" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESTrackedEvents_sPlayedFutureRetroHolotape;

void SettingDestructor_sPlayedFutureRetroHolotape()
{
    TESTrackedEvents_sPlayedFutureRetroHolotape = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESTrackedEvents_sPlayedFutureRetroHolotape);

    Setting_dtor(&TESTrackedEvents_sPlayedFutureRetroHolotape);
}
}   // namespace ns_atexit_TESTrackedEvents_sPlayedFutureRetroHolotape

// @f4 0x142b5dc20
namespace ns_atexit_TESTrackedEvents_strAnimalsFriended {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAnimalsFriended;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strAnimalsFriended() { BSFixedString_dtor(&TESTrackedEvents_strAnimalsFriended); }
}   // namespace ns_atexit_TESTrackedEvents_strAnimalsFriended

// @f4 0x142b5dc30
namespace ns_atexit_TESTrackedEvents_strAnimalsKilled {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAnimalsKilled;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strAnimalsKilled() { BSFixedString_dtor(&TESTrackedEvents_strAnimalsKilled); }
}   // namespace ns_atexit_TESTrackedEvents_strAnimalsKilled

// @f4 0x142b5dc40
namespace ns_atexit_TESTrackedEvents_strArmorImproved {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strArmorImproved;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strArmorImproved() { BSFixedString_dtor(&TESTrackedEvents_strArmorImproved); }
}   // namespace ns_atexit_TESTrackedEvents_strArmorImproved

// @f4 0x142b5dc50
namespace ns_atexit_TESTrackedEvents_strAssaults {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strAssaults;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strAssaults() { BSFixedString_dtor(&TESTrackedEvents_strAssaults); }
}   // namespace ns_atexit_TESTrackedEvents_strAssaults

// @f4 0x142b5dc60
namespace ns_atexit_TESTrackedEvents_strBackstabs {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBackstabs;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strBackstabs() { BSFixedString_dtor(&TESTrackedEvents_strBackstabs); }
}   // namespace ns_atexit_TESTrackedEvents_strBackstabs

// @f4 0x142b5dc70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBoSQuestsCompleted;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strBoSQuestsCompleted() { BSFixedString_dtor(&TESTrackedEvents_strBoSQuestsCompleted); }

// @f4 0x142b5dc80
namespace ns_atexit_TESTrackedEvents_strBobbleheadsCollected {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBobbleheadsCollected;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strBobbleheadsCollected() { BSFixedString_dtor(&TESTrackedEvents_strBobbleheadsCollected); }
}   // namespace ns_atexit_TESTrackedEvents_strBobbleheadsCollected

// @f4 0x142b5dc90
namespace ns_atexit_TESTrackedEvents_strBrightIdeas {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBrightIdeas;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strBrightIdeas() { BSFixedString_dtor(&TESTrackedEvents_strBrightIdeas); }
}   // namespace ns_atexit_TESTrackedEvents_strBrightIdeas

// @f4 0x142b5dca0
namespace ns_atexit_TESTrackedEvents_strBuildings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strBuildings;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strBuildings() { BSFixedString_dtor(&TESTrackedEvents_strBuildings); }
}   // namespace ns_atexit_TESTrackedEvents_strBuildings

// @f4 0x142b5dcb0
namespace ns_atexit_TESTrackedEvents_strCapsFound {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCapsFound;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCapsFound() { BSFixedString_dtor(&TESTrackedEvents_strCapsFound); }
}   // namespace ns_atexit_TESTrackedEvents_strCapsFound

// @f4 0x142b5dcc0
namespace ns_atexit_TESTrackedEvents_strChemsCrafted {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChemsCrafted;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strChemsCrafted() { BSFixedString_dtor(&TESTrackedEvents_strChemsCrafted); }
}   // namespace ns_atexit_TESTrackedEvents_strChemsCrafted

// @f4 0x142b5dcd0
namespace ns_atexit_TESTrackedEvents_strChemsTaken {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChemsTaken;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strChemsTaken() { BSFixedString_dtor(&TESTrackedEvents_strChemsTaken); }
}   // namespace ns_atexit_TESTrackedEvents_strChemsTaken

// @f4 0x142b5dce0
namespace ns_atexit_TESTrackedEvents_strChestsLooted {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strChestsLooted;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strChestsLooted() { BSFixedString_dtor(&TESTrackedEvents_strChestsLooted); }
}   // namespace ns_atexit_TESTrackedEvents_strChestsLooted

// @f4 0x142b5dcf0
namespace ns_atexit_TESTrackedEvents_strCombat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCombat;
void BSFixedStringCS_dtor(void *object);

void atexit_TESTrackedEvents_strCombat() { BSFixedStringCS_dtor(&strCombat); }
}   // namespace ns_atexit_TESTrackedEvents_strCombat

// @f4 0x142b5dd00
namespace ns_atexit_TESTrackedEvents_strComputersHacked {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strComputersHacked;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strComputersHacked() { BSFixedString_dtor(&TESTrackedEvents_strComputersHacked); }
}   // namespace ns_atexit_TESTrackedEvents_strComputersHacked

// @f4 0x142b5dd10
namespace ns_atexit_TESTrackedEvents_strCoresEjected {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCoresEjected;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCoresEjected() { BSFixedString_dtor(&TESTrackedEvents_strCoresEjected); }
}   // namespace ns_atexit_TESTrackedEvents_strCoresEjected

// @f4 0x142b5dd20
namespace ns_atexit_TESTrackedEvents_strCorpsesEaten {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCorpsesEaten;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCorpsesEaten() { BSFixedString_dtor(&TESTrackedEvents_strCorpsesEaten); }
}   // namespace ns_atexit_TESTrackedEvents_strCorpsesEaten

// @f4 0x142b5dd30
namespace ns_atexit_TESTrackedEvents_strCraftingCS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCraftingCS;
void BSFixedStringCS_dtor(void *object);

void atexit_TESTrackedEvents_strCraftingCS() { BSFixedStringCS_dtor(&strCraftingCS); }
}   // namespace ns_atexit_TESTrackedEvents_strCraftingCS

// @f4 0x142b5dd40
namespace ns_atexit_TESTrackedEvents_strCreaturesKilled {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilled;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCreaturesKilled() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilled); }
}   // namespace ns_atexit_TESTrackedEvents_strCreaturesKilled

// @f4 0x142b5dd50
namespace ns_atexit_TESTrackedEvents_strCreaturesKilledDLC03 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilledDLC03;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCreaturesKilledDLC03() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilledDLC03); }
}   // namespace ns_atexit_TESTrackedEvents_strCreaturesKilledDLC03

// @f4 0x142b5dd60
namespace ns_atexit_TESTrackedEvents_strCreaturesKilledNukaWorld {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCreaturesKilledNukaWorld;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCreaturesKilledNukaWorld() { BSFixedString_dtor(&TESTrackedEvents_strCreaturesKilledNukaWorld); }
}   // namespace ns_atexit_TESTrackedEvents_strCreaturesKilledNukaWorld

// @f4 0x142b5dd70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCrime;
void BSFixedStringCS_dtor(void *object);

void atexit_TESTrackedEvents_strCrime() { BSFixedStringCS_dtor(&strCrime); }

// @f4 0x142b5dd80
namespace ns_atexit_TESTrackedEvents_strCriticalStrikes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strCriticalStrikes;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strCriticalStrikes() { BSFixedString_dtor(&TESTrackedEvents_strCriticalStrikes); }
}   // namespace ns_atexit_TESTrackedEvents_strCriticalStrikes

// @f4 0x142b5dd90
namespace ns_atexit_TESTrackedEvents_strDLC01QuestsCompleted {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDLC01QuestsCompleted;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strDLC01QuestsCompleted() { BSFixedString_dtor(&TESTrackedEvents_strDLC01QuestsCompleted); }
}   // namespace ns_atexit_TESTrackedEvents_strDLC01QuestsCompleted

// @f4 0x142b5dda0
namespace ns_atexit_TESTrackedEvents_strDaysPassed {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDaysPassed;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strDaysPassed() { BSFixedString_dtor(&TESTrackedEvents_strDaysPassed); }
}   // namespace ns_atexit_TESTrackedEvents_strDaysPassed

// @f4 0x142b5ddb0
namespace ns_atexit_TESTrackedEvents_strDaysSurvived {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDaysSurvived;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strDaysSurvived() { BSFixedString_dtor(&TESTrackedEvents_strDaysSurvived); }
}   // namespace ns_atexit_TESTrackedEvents_strDaysSurvived

// @f4 0x142b5ddc0
namespace ns_atexit_TESTrackedEvents_strDungeonsCleared {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strDungeonsCleared;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strDungeonsCleared() { BSFixedString_dtor(&TESTrackedEvents_strDungeonsCleared); }
}   // namespace ns_atexit_TESTrackedEvents_strDungeonsCleared

// @f4 0x142b5ddd0
namespace ns_atexit_TESTrackedEvents_strFatmanDeaths {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFatmanDeaths;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFatmanDeaths() { BSFixedString_dtor(&TESTrackedEvents_strFatmanDeaths); }
}   // namespace ns_atexit_TESTrackedEvents_strFatmanDeaths

// @f4 0x142b5dde0
namespace ns_atexit_TESTrackedEvents_strFitsOfRage {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFitsOfRage;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFitsOfRage() { BSFixedString_dtor(&TESTrackedEvents_strFitsOfRage); }
}   // namespace ns_atexit_TESTrackedEvents_strFitsOfRage

// @f4 0x142b5ddf0
namespace ns_atexit_TESTrackedEvents_strFood {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFood;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFood() { BSFixedString_dtor(&TESTrackedEvents_strFood); }
}   // namespace ns_atexit_TESTrackedEvents_strFood

// @f4 0x142b5de00
namespace ns_atexit_TESTrackedEvents_strFoodCooked {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFoodCooked;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFoodCooked() { BSFixedString_dtor(&TESTrackedEvents_strFoodCooked); }
}   // namespace ns_atexit_TESTrackedEvents_strFoodCooked

// @f4 0x142b5de10
namespace ns_atexit_TESTrackedEvents_strFoodEaten {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFoodEaten;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFoodEaten() { BSFixedString_dtor(&TESTrackedEvents_strFoodEaten); }
}   // namespace ns_atexit_TESTrackedEvents_strFoodEaten

// @f4 0x142b5de20
namespace ns_atexit_TESTrackedEvents_strFourLeafClovers {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFourLeafClovers;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFourLeafClovers() { BSFixedString_dtor(&TESTrackedEvents_strFourLeafClovers); }
}   // namespace ns_atexit_TESTrackedEvents_strFourLeafClovers

// @f4 0x142b5de30
namespace ns_atexit_TESTrackedEvents_strFusionCoresConsumed {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strFusionCoresConsumed;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strFusionCoresConsumed() { BSFixedString_dtor(&TESTrackedEvents_strFusionCoresConsumed); }
}   // namespace ns_atexit_TESTrackedEvents_strFusionCoresConsumed

// @f4 0x142b5de40
namespace ns_atexit_TESTrackedEvents_strGameDifficulty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGameDifficulty;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strGameDifficulty() { BSFixedString_dtor(&TESTrackedEvents_strGameDifficulty); }
}   // namespace ns_atexit_TESTrackedEvents_strGameDifficulty

// @f4 0x142b5de50
namespace ns_atexit_TESTrackedEvents_strGeneral {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strGeneral;
void BSFixedStringCS_dtor(void *object);

void atexit_TESTrackedEvents_strGeneral() { BSFixedStringCS_dtor(&strGeneral); }
}   // namespace ns_atexit_TESTrackedEvents_strGeneral

// @f4 0x142b5de60
namespace ns_atexit_TESTrackedEvents_strGrandSlams {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGrandSlams;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strGrandSlams() { BSFixedString_dtor(&TESTrackedEvents_strGrandSlams); }
}   // namespace ns_atexit_TESTrackedEvents_strGrandSlams

// @f4 0x142b5de70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strGrimReaperSprints;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strGrimReaperSprints() { BSFixedString_dtor(&TESTrackedEvents_strGrimReaperSprints); }

// @f4 0x142b5de80
namespace ns_atexit_TESTrackedEvents_strHappiness {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strHappiness;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strHappiness() { BSFixedString_dtor(&TESTrackedEvents_strHappiness); }
}   // namespace ns_atexit_TESTrackedEvents_strHappiness

// @f4 0x142b5de90
namespace ns_atexit_TESTrackedEvents_strHoursSlept {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESTrackedEvents_strHoursSlept;
void BSFixedString_dtor(void *object);

void atexit_TESTrackedEvents_strHoursSlept() { BSFixedString_dtor(&TESTrackedEvents_strHoursSlept); }
}   // namespace ns_atexit_TESTrackedEvents_strHoursSlept

// @f4 0x142b5dea0
namespace ns_atexit_TESTrackedEvents_strHoursWaiting {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strHoursWaiting;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Hours Waiting" identifies the static released by atexit_TESTrackedEvents_strHoursWaiting.
void DestroyHoursWaitingString()
{
    BSFixedString_dtor(&TESTrackedEvents_strHoursWaiting);
}
}   // namespace ns_atexit_TESTrackedEvents_strHoursWaiting

// @f4 0x142b5deb0
namespace ns_atexit_TESTrackedEvents_strInstQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Institute Quests Completed" identifies the static released by atexit_TESTrackedEvents_strInstQuestsCompleted.
void DestroyInstituteQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strInstQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strInstQuestsCompleted

// @f4 0x142b5dec0
namespace ns_atexit_TESTrackedEvents_strIntimidations {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strIntimidations;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strIntimidations destroys the static string. The paired initializer constructs the "Intimidations" fixed string.
void DestroyIntimidationsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strIntimidations);
}
}   // namespace ns_atexit_TESTrackedEvents_strIntimidations

// @f4 0x142b5ded0
namespace ns_atexit_TESTrackedEvents_strInvestmentsMade {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strInvestmentsMade;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Investments Made" identifies the static released by atexit_TESTrackedEvents_strInvestmentsMade.
void DestroyInvestmentsMadeString()
{
    BSFixedString_dtor(&TESTrackedEvents_strInvestmentsMade);
}
}   // namespace ns_atexit_TESTrackedEvents_strInvestmentsMade

// @f4 0x142b5dee0
namespace ns_atexit_TESTrackedEvents_strItemsCraftedDLC03 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsCraftedDLC03;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Crafted DLC03" identifies the static released by atexit_TESTrackedEvents_strItemsCraftedDLC03.
void DestroyItemsCraftedDLC03String()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsCraftedDLC03);
}
}   // namespace ns_atexit_TESTrackedEvents_strItemsCraftedDLC03

// @f4 0x142b5def0
namespace ns_atexit_TESTrackedEvents_strItemsScrapped {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsScrapped;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Scrapped" identifies the static released by atexit_TESTrackedEvents_strItemsScrapped.
void DestroyItemsScrappedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsScrapped);
}
}   // namespace ns_atexit_TESTrackedEvents_strItemsScrapped

// @f4 0x142b5df00
namespace ns_atexit_TESTrackedEvents_strItemsStolen {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strItemsStolen;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Items Stolen" identifies the static released by atexit_TESTrackedEvents_strItemsStolen.
void DestroyItemsStolenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strItemsStolen);
}
}   // namespace ns_atexit_TESTrackedEvents_strItemsStolen

// @f4 0x142b5df10
namespace ns_atexit_TESTrackedEvents_strJunkCollected {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strJunkCollected;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Junk Collected" identifies the static released by atexit_TESTrackedEvents_strJunkCollected.
void DestroyJunkCollectedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strJunkCollected);
}
}   // namespace ns_atexit_TESTrackedEvents_strJunkCollected

// @f4 0x142b5df20
namespace ns_atexit_TESTrackedEvents_strLegendaryEnemiesKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLegendaryEnemiesKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Legendary Enemies Killed" identifies the static released by atexit_TESTrackedEvents_strLegendaryEnemiesKilled.
void DestroyLegendaryEnemiesKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLegendaryEnemiesKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_strLegendaryEnemiesKilled

// @f4 0x142b5df30
namespace ns_atexit_TESTrackedEvents_strLocationsDiscovered {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscovered;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Locations Discovered" identifies the static released by atexit_TESTrackedEvents_strLocationsDiscovered.
void DestroyLocationsDiscoveredString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocationsDiscovered);
}
}   // namespace ns_atexit_TESTrackedEvents_strLocationsDiscovered

// @f4 0x142b5df40
namespace ns_atexit_TESTrackedEvents_strLocationsDiscoveredDLC03 {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocationsDiscoveredDLC03;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "DLC03 Locations Discovered" identifies the static released by atexit_TESTrackedEvents_strLocationsDiscoveredDLC03.
void DestroyDLC03LocationsDiscoveredString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocationsDiscoveredDLC03);
}
}   // namespace ns_atexit_TESTrackedEvents_strLocationsDiscoveredDLC03

// @f4 0x142b5df50
namespace ns_atexit_TESTrackedEvents_strLocksPicked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strLocksPicked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Locks Picked" identifies the static released by atexit_TESTrackedEvents_strLocksPicked.
void DestroyLocksPickedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strLocksPicked);
}
}   // namespace ns_atexit_TESTrackedEvents_strLocksPicked

// @f4 0x142b5df60
namespace ns_atexit_TESTrackedEvents_strLog {
void BSFixedStringCS_dtor(void* object);
extern char strLog;

void atexit_TESTrackedEvents_strLog()
{
    BSFixedStringCS_dtor(&strLog);
}
}   // namespace ns_atexit_TESTrackedEvents_strLog

// @f4 0x142b5df70
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Minutemen Quests Completed" identifies the static released by atexit_TESTrackedEvents_strMMQuestsCompleted.
void DestroyMinutemenQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMMQuestsCompleted);
}

// @f4 0x142b5df80
namespace ns_atexit_TESTrackedEvents_strMainQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Main Quests Completed" identifies the static released by atexit_TESTrackedEvents_strMainQuestsCompleted.
void DestroyMainQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMainQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strMainQuestsCompleted

// @f4 0x142b5df90
namespace ns_atexit_TESTrackedEvents_strMinesDisarmed {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinesDisarmed;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Mines Disarmed" identifies the static released by atexit_TESTrackedEvents_strMinesDisarmed.
void DestroyMinesDisarmedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinesDisarmed);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinesDisarmed

// @f4 0x142b5dfa0
namespace ns_atexit_TESTrackedEvents_strMinigameAtomicCommand {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAtomicCommand;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameAtomicCommand destroys the static string. The paired initializer constructs the "HSAtomicCommand" fixed string.
void DestroyHSAtomicCommandString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameAtomicCommand);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameAtomicCommand

// @f4 0x142b5dfb0
namespace ns_atexit_TESTrackedEvents_strMinigameAutomatron {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameAutomatron;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameAutomatron destroys the static string. The paired initializer constructs the "HSAutomatron" fixed string.
void DestroyHSAutomatronString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameAutomatron);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameAutomatron

// @f4 0x142b5dfc0
namespace ns_atexit_TESTrackedEvents_strMinigameGrognak {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameGrognak;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameGrognak destroys the static string. The paired initializer constructs the "HSGrognak" fixed string.
void DestroyHSGrognakString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameGrognak);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameGrognak

// @f4 0x142b5dfd0
namespace ns_atexit_TESTrackedEvents_strMinigameJangles {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameJangles;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameJangles destroys the static string. The paired initializer constructs the "HSJangles" fixed string.
void DestroyHSJanglesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameJangles);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameJangles

// @f4 0x142b5dfe0
namespace ns_atexit_TESTrackedEvents_strMinigamePipfall {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigamePipfall;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigamePipfall destroys the static string. The paired initializer constructs the "HSPipfall" fixed string.
void DestroyHSPipfallString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigamePipfall);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigamePipfall

// @f4 0x142b5dff0
namespace ns_atexit_TESTrackedEvents_strMinigameRedMenace {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameRedMenace;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameRedMenace destroys the static string. The paired initializer constructs the "HSRedMenace" fixed string.
void DestroyHSRedMenaceString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameRedMenace);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameRedMenace

// @f4 0x142b5e000
namespace ns_atexit_TESTrackedEvents_strMinigameZetaInvaders {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMinigameZetaInvaders;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMinigameZetaInvaders destroys the static string. The paired initializer constructs the "HSZetaInvaders" fixed string.
void DestroyHSZetaInvadersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMinigameZetaInvaders);
}
}   // namespace ns_atexit_TESTrackedEvents_strMinigameZetaInvaders

// @f4 0x142b5e010
namespace ns_atexit_TESTrackedEvents_strMiscObjectivesCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMiscObjectivesCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Misc Objectives Completed" identifies the static released by atexit_TESTrackedEvents_strMiscObjectivesCompleted.
void DestroyMiscObjectivesCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMiscObjectivesCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strMiscObjectivesCompleted

// @f4 0x142b5e020
namespace ns_atexit_TESTrackedEvents_strMoneyShots {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMoneyShots;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Money Shots" identifies the static released by atexit_TESTrackedEvents_strMoneyShots.
void DestroyMoneyShotsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMoneyShots);
}
}   // namespace ns_atexit_TESTrackedEvents_strMoneyShots

// @f4 0x142b5e030
namespace ns_atexit_TESTrackedEvents_strMostCapsCarried {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMostCapsCarried;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Most Caps Carried" identifies the static released by atexit_TESTrackedEvents_strMostCapsCarried.
void DestroyMostCapsCarriedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMostCapsCarried);
}
}   // namespace ns_atexit_TESTrackedEvents_strMostCapsCarried

// @f4 0x142b5e040
namespace ns_atexit_TESTrackedEvents_strMurders {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMurders;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strMurders destroys the static string. The paired initializer constructs the "Murders" fixed string.
void DestroyMurdersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMurders);
}
}   // namespace ns_atexit_TESTrackedEvents_strMurders

// @f4 0x142b5e050
namespace ns_atexit_TESTrackedEvents_strMysteriousStrangerVisits {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strMysteriousStrangerVisits;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Mysterious Stranger Visits" identifies the static released by atexit_TESTrackedEvents_strMysteriousStrangerVisits.
void DestroyMysteriousStrangerVisitsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strMysteriousStrangerVisits);
}
}   // namespace ns_atexit_TESTrackedEvents_strMysteriousStrangerVisits

// @f4 0x142b5e060
namespace ns_atexit_TESTrackedEvents_strNukaColaFlavorsCreated {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strNukaColaFlavorsCreated;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Nuka Cola Flavors Created" identifies the static released by atexit_TESTrackedEvents_strNukaColaFlavorsCreated.
void DestroyNukaColaFlavorsCreatedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strNukaColaFlavorsCreated);
}
}   // namespace ns_atexit_TESTrackedEvents_strNukaColaFlavorsCreated

// @f4 0x142b5e070
class BSFixedString;
extern BSFixedString TESTrackedEvents_strObjectsBuilt;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Objects Built" identifies the static released by atexit_TESTrackedEvents_strObjectsBuilt.
void DestroyObjectsBuiltString()
{
    BSFixedString_dtor(&TESTrackedEvents_strObjectsBuilt);
}

// @f4 0x142b5e080
namespace ns_atexit_TESTrackedEvents_strPantsExploded {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPantsExploded;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Pants Exploded" identifies the static released by atexit_TESTrackedEvents_strPantsExploded.
void DestroyPantsExplodedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPantsExploded);
}
}   // namespace ns_atexit_TESTrackedEvents_strPantsExploded

// @f4 0x142b5e090
namespace ns_atexit_TESTrackedEvents_strParalyzingPunches {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strParalyzingPunches;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Paralyzing Punches" identifies the static released by atexit_TESTrackedEvents_strParalyzingPunches.
void DestroyParalyzingPunchesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strParalyzingPunches);
}
}   // namespace ns_atexit_TESTrackedEvents_strParalyzingPunches

// @f4 0x142b5e0a0
namespace ns_atexit_TESTrackedEvents_strPeople {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeople;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strPeople destroys the static string. The paired initializer constructs the "People" fixed string.
void DestroyPeopleString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPeople);
}
}   // namespace ns_atexit_TESTrackedEvents_strPeople

// @f4 0x142b5e0b0
namespace ns_atexit_TESTrackedEvents_strPeopleKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "People Killed" identifies the static released by atexit_TESTrackedEvents_strPeopleKilled.
void DestroyPeopleKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPeopleKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_strPeopleKilled

// @f4 0x142b5e0c0
namespace ns_atexit_TESTrackedEvents_strPlantsHarvested {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlantsHarvested;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Plants Harvested" identifies the static released by atexit_TESTrackedEvents_strPlantsHarvested.
void DestroyPlantsHarvestedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPlantsHarvested);
}
}   // namespace ns_atexit_TESTrackedEvents_strPlantsHarvested

// @f4 0x142b5e0d0
namespace ns_atexit_TESTrackedEvents_strPlayedFutureRetroHolotape {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strPlayedFutureRetroHolotape destroys the static string. The paired initializer constructs the "PlayedFutureRetroHolotape" fixed string.
void DestroyPlayedFutureRetroHolotapeString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPlayedFutureRetroHolotape);
}
}   // namespace ns_atexit_TESTrackedEvents_strPlayedFutureRetroHolotape

// @f4 0x142b5e0e0
namespace ns_atexit_TESTrackedEvents_strPocketsPicked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPocketsPicked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Pockets Picked" identifies the static released by atexit_TESTrackedEvents_strPocketsPicked.
void DestroyPocketsPickedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPocketsPicked);
}
}   // namespace ns_atexit_TESTrackedEvents_strPocketsPicked

// @f4 0x142b5e0f0
namespace ns_atexit_TESTrackedEvents_strPower {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strPower;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strPower destroys the static string. The paired initializer constructs the "Power" fixed string.
void DestroyPowerString()
{
    BSFixedString_dtor(&TESTrackedEvents_strPower);
}
}   // namespace ns_atexit_TESTrackedEvents_strPower

// @f4 0x142b5e100
namespace ns_atexit_TESTrackedEvents_strQuest {
extern unsigned char strQuest[];
void BSFixedStringCS_dtor(void*);

void atexit_TESTrackedEvents_strQuest()
{
    BSFixedStringCS_dtor(strQuest);
}
}   // namespace ns_atexit_TESTrackedEvents_strQuest

// @f4 0x142b5e110
namespace ns_atexit_TESTrackedEvents_strQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Quests Completed" identifies the static released by atexit_TESTrackedEvents_strQuestsCompleted.
void DestroyQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strQuestsCompleted

// @f4 0x142b5e120
namespace ns_atexit_TESTrackedEvents_strRRQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Railroad Quests Completed" identifies the static released by atexit_TESTrackedEvents_strRRQuestsCompleted.
void DestroyRailroadQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRRQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strRRQuestsCompleted

// @f4 0x142b5e130
namespace ns_atexit_TESTrackedEvents_strRadAwayTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "RadAway Taken" identifies the static released by atexit_TESTrackedEvents_strRadAwayTaken.
void DestroyRadAwayTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRadAwayTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_strRadAwayTaken

// @f4 0x142b5e140
namespace ns_atexit_TESTrackedEvents_strRadXTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRadXTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Rad-X Taken" is the initial value of the static released by atexit_TESTrackedEvents_strRadXTaken.
void DestroyRadXTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRadXTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_strRadXTaken

// @f4 0x142b5e150
namespace ns_atexit_TESTrackedEvents_strRicochets {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRicochets;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strRicochets destroys the static string. The paired initializer constructs the "Ricochets" fixed string.
void DestroyRicochetsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRicochets);
}
}   // namespace ns_atexit_TESTrackedEvents_strRicochets

// @f4 0x142b5e160
namespace ns_atexit_TESTrackedEvents_strRobotsDisabled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsDisabled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Disabled" identifies the static released by atexit_TESTrackedEvents_strRobotsDisabled.
void DestroyRobotsDisabledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsDisabled);
}
}   // namespace ns_atexit_TESTrackedEvents_strRobotsDisabled

// @f4 0x142b5e170
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsImproved;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Improved" identifies the static released by atexit_TESTrackedEvents_strRobotsImproved.
void DestroyRobotsImprovedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsImproved);
}

// @f4 0x142b5e180
namespace ns_atexit_TESTrackedEvents_strRobotsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Robots Killed" identifies the static released by atexit_TESTrackedEvents_strRobotsKilled.
void DestroyRobotsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strRobotsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_strRobotsKilled

// @f4 0x142b5e190
namespace ns_atexit_TESTrackedEvents_strSanctuary {
extern unsigned char strSanctuary[];
void BSFixedStringCS_dtor(void*);

void atexit_TESTrackedEvents_strSanctuary()
{
    BSFixedStringCS_dtor(strSanctuary);
}
}   // namespace ns_atexit_TESTrackedEvents_strSanctuary

// @f4 0x142b5e1a0
namespace ns_atexit_TESTrackedEvents_strSandmanKills {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSandmanKills;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Sandman Kills" identifies the static released by atexit_TESTrackedEvents_strSandmanKills.
void DestroySandmanKillsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSandmanKills);
}
}   // namespace ns_atexit_TESTrackedEvents_strSandmanKills

// @f4 0x142b5e1b0
namespace ns_atexit_TESTrackedEvents_strSideQuestsCompleted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Side Quests Completed" identifies the static released by atexit_TESTrackedEvents_strSideQuestsCompleted.
void DestroySideQuestsCompletedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSideQuestsCompleted);
}
}   // namespace ns_atexit_TESTrackedEvents_strSideQuestsCompleted

// @f4 0x142b5e1c0
namespace ns_atexit_TESTrackedEvents_strSkillBooksRead {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSkillBooksRead;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Skill Books Read" identifies the static released by atexit_TESTrackedEvents_strSkillBooksRead.
void DestroySkillBooksReadString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSkillBooksRead);
}
}   // namespace ns_atexit_TESTrackedEvents_strSkillBooksRead

// @f4 0x142b5e1d0
namespace ns_atexit_TESTrackedEvents_strSneakAttacks {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSneakAttacks;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Sneak Attacks" identifies the static released by atexit_TESTrackedEvents_strSneakAttacks.
void DestroySneakAttacksString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSneakAttacks);
}
}   // namespace ns_atexit_TESTrackedEvents_strSneakAttacks

// @f4 0x142b5e1e0
namespace ns_atexit_TESTrackedEvents_strSpeechSuccesses {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSpeechSuccesses;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Speech Successes" identifies the static released by atexit_TESTrackedEvents_strSpeechSuccesses.
void DestroySpeechSuccessesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSpeechSuccesses);
}
}   // namespace ns_atexit_TESTrackedEvents_strSpeechSuccesses

// @f4 0x142b5e1f0
namespace ns_atexit_TESTrackedEvents_strStimpaksTaken {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Stimpaks Taken" identifies the static released by atexit_TESTrackedEvents_strStimpaksTaken.
void DestroyStimpaksTakenString()
{
    BSFixedString_dtor(&TESTrackedEvents_strStimpaksTaken);
}
}   // namespace ns_atexit_TESTrackedEvents_strStimpaksTaken

// @f4 0x142b5e200
namespace ns_atexit_TESTrackedEvents_strSupplyLinesCreated {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSupplyLinesCreated;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Supply Lines Created" identifies the static released by atexit_TESTrackedEvents_strSupplyLinesCreated.
void DestroySupplyLinesCreatedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSupplyLinesCreated);
}
}   // namespace ns_atexit_TESTrackedEvents_strSupplyLinesCreated

// @f4 0x142b5e210
namespace ns_atexit_TESTrackedEvents_strSurvivalDenied {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalDenied;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Survival Denied" identifies the static released by atexit_TESTrackedEvents_strSurvivalDenied.
void DestroySurvivalDeniedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSurvivalDenied);
}
}   // namespace ns_atexit_TESTrackedEvents_strSurvivalDenied

// @f4 0x142b5e220
namespace ns_atexit_TESTrackedEvents_strSurvivalLevelUps {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSurvivalLevelUps;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Survival Level-Ups" is the initial value of the static released by atexit_TESTrackedEvents_strSurvivalLevelUps.
void DestroySurvivalLevelUpsString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSurvivalLevelUps);
}
}   // namespace ns_atexit_TESTrackedEvents_strSurvivalLevelUps

// @f4 0x142b5e230
namespace ns_atexit_TESTrackedEvents_strSynthsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Synths Killed" identifies the static released by atexit_TESTrackedEvents_strSynthsKilled.
void DestroySynthsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strSynthsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_strSynthsKilled

// @f4 0x142b5e240
namespace ns_atexit_TESTrackedEvents_strTimesAddicted {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTimesAddicted;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Times Addicted" identifies the static released by atexit_TESTrackedEvents_strTimesAddicted.
void DestroyTimesAddictedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTimesAddicted);
}
}   // namespace ns_atexit_TESTrackedEvents_strTimesAddicted

// @f4 0x142b5e250
namespace ns_atexit_TESTrackedEvents_strTrespasses {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTrespasses;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_TESTrackedEvents_strTrespasses destroys the static string. The paired initializer constructs the "Trespasses" fixed string.
void DestroyTrespassesString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTrespasses);
}
}   // namespace ns_atexit_TESTrackedEvents_strTrespasses

// @f4 0x142b5e260
namespace ns_atexit_TESTrackedEvents_strTurretsKilled {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Turrets Killed" identifies the static released by atexit_TESTrackedEvents_strTurretsKilled.
void DestroyTurretsKilledString()
{
    BSFixedString_dtor(&TESTrackedEvents_strTurretsKilled);
}
}   // namespace ns_atexit_TESTrackedEvents_strTurretsKilled

// @f4 0x142b5e270
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWastelandWhispers;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Wasteland Whispers" identifies the static released by atexit_TESTrackedEvents_strWastelandWhispers.
void DestroyWastelandWhispersString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWastelandWhispers);
}

// @f4 0x142b5e280
namespace ns_atexit_TESTrackedEvents_strWater {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWater;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Water" is the initial value of the static released by atexit_TESTrackedEvents_strWater.
void atexit_TESTrackedEvents_strWater()
{
    BSFixedString_dtor(&TESTrackedEvents_strWater);
}
}   // namespace ns_atexit_TESTrackedEvents_strWater

// @f4 0x142b5e290
namespace ns_atexit_TESTrackedEvents_strWeaponsDisarmed {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsDisarmed;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Weapons Disarmed" identifies the static released by atexit_TESTrackedEvents_strWeaponsDisarmed.
void DestroyWeaponsDisarmedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWeaponsDisarmed);
}
}   // namespace ns_atexit_TESTrackedEvents_strWeaponsDisarmed

// @f4 0x142b5e2a0
namespace ns_atexit_TESTrackedEvents_strWeaponsImproved {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWeaponsImproved;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Weapons Improved" identifies the static released by atexit_TESTrackedEvents_strWeaponsImproved.
void DestroyWeaponsImprovedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWeaponsImproved);
}
}   // namespace ns_atexit_TESTrackedEvents_strWeaponsImproved

// @f4 0x142b5e2b0
namespace ns_atexit_TESTrackedEvents_strWorkshopsUnlocked {
class BSFixedString;
extern BSFixedString TESTrackedEvents_strWorkshopsUnlocked;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "Workshops Unlocked" identifies the static released by atexit_TESTrackedEvents_strWorkshopsUnlocked.
void DestroyWorkshopsUnlockedString()
{
    BSFixedString_dtor(&TESTrackedEvents_strWorkshopsUnlocked);
}
}   // namespace ns_atexit_TESTrackedEvents_strWorkshopsUnlocked
