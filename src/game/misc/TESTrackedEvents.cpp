// Functions of game/misc/TESTrackedEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSFixedString.h"
#include "TESFileContainer.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "types/BGSKeyword.h"
#include "types/BGSConstructibleObject.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"

// @f4 0x140d65af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrackedEvents_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TESTrackedEvents_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESTrackedEvents_lambda_3917b636_operator_call

// @f4 0x140d65b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TESTrackedEvents_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_4b841932_operator_call

// @f4 0x140d65b90  shared/tesforms/character/BGSBaseAlias.h:166
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// TESTrackedEvents_lambda_2fa34147_operator_call: notify the optional object, then report success.
int TESTrackedEvents_lambda_2fa34147_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}

// @f4 0x140d65bc0  shared/tesforms/character/BGSBaseAlias.h:166
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t TESTrackedEvents_lambda_2fa34147_helper_func_cdecl(char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(apAlias);
        (*reinterpret_cast<void (***)(char*)>(apAlias))[6](apAlias);
    }
    return 1;
}

// @f4 0x140d65bf0  game/misc/TESTrackedEvents.cpp:828
namespace ns_TESTrackedEvents_InitSDM {
struct MiscStatHandler;
struct Stat;
struct StatSource {
    uintptr_t unknown00[7];
    void* source;
};
struct EventManager {
    uintptr_t unknown00;
    uint8_t events[8];
};

extern __declspec(thread) uint32_t etMemContextS;
extern EventManager* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern MiscStatHandler InventoryMiscStatHandler;
extern Stat TESTrackedEvents_strMostCapsCarried;
extern void* pPlayer_2;
void TESTrackedEvents_InstallStats();
void BSTEventSource_InventoryInterface_CountChangedEvent_RegisterSink(void* events, MiscStatHandler* handler);
int MiscStatManager_ModVal(Stat* stat, int increment, bool update);
StatSource* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
int TESObjectREFR_GetInventoryObjectCount(void* manager, void* source);

extern MiscStatHandler LocationDiscoveryHandler;
void TravelMarkerStateChange_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DungeonClearedHandler;
void LocationCleared_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DaysPassedMiscHandler;
void DaysPassed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler HoursPassedHandler;
void HoursPassed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler JunkItemFoundHandler;
void JunkItemFound_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ChestLootedHandler;
void ChestLooted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler BookReadHandler;
void BooksRead_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ActorItemEquippedHandler;
void ActorItemEquipped_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler FusionCoreConsumedHandler;
void FusionCoreConsumed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler FusionCoreEjectedHandler;
void FusionCoreEjected_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler PlayerAddictedHandler;
void PlayerAddicted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler MineDisarmedMiscHandler;
void MineDisarmed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler InventoryKillHandler;
void InventoryKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler CorpseEatenMiscHandler;
void CorpseEaten_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler SpeechChallengeSucceededMiscHandler;
void SpeechChallengeSucceeded_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler BobbleheadCollectedMiscHandler;
void BobbleheadCollected_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler SandmanKillMiscHandler;
void SandmanKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler FatmanDeathsHandler;
void FatmanDeaths_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler InvestmentMadeHandler;
void InvestmentMade_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler LevelIncreaseMiscHandler;
void LevelIncrease_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler QuestStatusHandler;
void QuestStatus_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ObjectiveStateHandler;
void ObjectiveState_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ActorKillHandler;
void ActorKill_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler CriticalHitMiscHandler;
void CriticalHitEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler DisarmedMiscHandler;
void DisarmedEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler RicochetHandler;
void RicochetHit_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler MysteriousStrangerMiscHandler;
void MysteriousStrangerVisits_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ItemCraftedMiscHandler;
void ItemCrafted_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler HarvestHandler;
void TESHarvestEvent_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ItemScrappedMiscHandler;
void Workshop_RegisterForItemScrappedEvent(MiscStatHandler* handler);
extern MiscStatHandler ItemPlacedMiscHandler;
void Workshop_RegisterForItemPlaced(MiscStatHandler* handler);
extern MiscStatHandler LocksPickedMiscHandler;
void LocksPicked_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ItemsPickpocketedMiscHandler;
void ItemPickpocketed_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler TerminalsHackedMiscHandler;
void TerminalHacked_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler ItemsStolenMiscHandler;
void ItemSteal_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler AssaultsMiscHandler;
void AssaultCrime_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler MurdersMiscHandler;
void MurderCrime_RegisterSink(MiscStatHandler* handler);
extern MiscStatHandler TrespassHandler;
void Trespass_RegisterSink(MiscStatHandler* handler);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    void Restore() const { etMemContextS = previous; }
private:
    uint32_t previous;
};

// src: RTTI of the miscellaneous-stat event handlers registered here.
void RegisterMiscStatEventHandlers() {
    SavedThreadContext context(0x57);
    TESTrackedEvents_InstallStats();
    TravelMarkerStateChange_RegisterSink(&LocationDiscoveryHandler);  // LocationDiscoveryMiscStatHandler
    LocationCleared_RegisterSink(&DungeonClearedHandler);  // LocationCleared
    DaysPassed_RegisterSink(&DaysPassedMiscHandler);  // DaysPassedToMiscStatHandler
    HoursPassed_RegisterSink(&HoursPassedHandler);  // HoursPassedToMiscStatHandler
    BSTEventSource_InventoryInterface_CountChangedEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->events, &InventoryMiscStatHandler);

    const int recorded = MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, 0, true);
    const int current = TESObjectREFR_GetInventoryObjectCount(pPlayer_2, BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->source);
    if (current > recorded)
        MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, current - recorded, true);

    JunkItemFound_RegisterSink(&JunkItemFoundHandler);  // JunkItemFoundStatHandler
    ChestLooted_RegisterSink(&ChestLootedHandler);  // ChestLootedToMiscStatHandler
    BooksRead_RegisterSink(&BookReadHandler);  // BookReadToMiscStatHandler
    ActorItemEquipped_RegisterSink(&ActorItemEquippedHandler);  // ActorItemEquippedToMiscStatHandler
    FusionCoreConsumed_RegisterSink(&FusionCoreConsumedHandler);  // FusionCoreConsumedToMiscStatHandler
    FusionCoreEjected_RegisterSink(&FusionCoreEjectedHandler);  // FusionCoreEjectedToMiscStatHandler
    PlayerAddicted_RegisterSink(&PlayerAddictedHandler);  // PlayerAddictedToMiscStatHandler
    MineDisarmed_RegisterSink(&MineDisarmedMiscHandler);  // MineDisarmedToMiscStatHandler
    InventoryKill_RegisterSink(&InventoryKillHandler);  // InventoryKillStatHandler
    CorpseEaten_RegisterSink(&CorpseEatenMiscHandler);  // CorpseEaten
    SpeechChallengeSucceeded_RegisterSink(&SpeechChallengeSucceededMiscHandler);  // SpeechChallengeSucceededStatHandler
    BobbleheadCollected_RegisterSink(&BobbleheadCollectedMiscHandler);  // BobbleheadCollected
    SandmanKill_RegisterSink(&SandmanKillMiscHandler);  // SandmanKill
    FatmanDeaths_RegisterSink(&FatmanDeathsHandler);  // FatmanDeathsToMiscStatHandler
    InvestmentMade_RegisterSink(&InvestmentMadeHandler);  // InvestmentMade
    LevelIncrease_RegisterSink(&LevelIncreaseMiscHandler);  // LevelIncreaseToMiscStatHandler
    QuestStatus_RegisterSink(&QuestStatusHandler);  // QuestStatusToMiscStatHandler
    ObjectiveState_RegisterSink(&ObjectiveStateHandler);  // ObjectiveStateToMiscStatHandler
    ActorKill_RegisterSink(&ActorKillHandler);  // ActorKillToMiscStatHandler
    CriticalHitEvent_RegisterSink(&CriticalHitMiscHandler);  // CriticalHitToMiscStatHandler
    DisarmedEvent_RegisterSink(&DisarmedMiscHandler);  // DisarmedToMiscStatHandler
    RicochetHit_RegisterSink(&RicochetHandler);  // RicochetHit
    MysteriousStrangerVisits_RegisterSink(&MysteriousStrangerMiscHandler);  // MysteriousStrangerToMiscStatHandler
    ItemCrafted_RegisterSink(&ItemCraftedMiscHandler);  // ItemCraftedToMiscStatHandler
    TESHarvestEvent_RegisterSink(&HarvestHandler);  // HarvestToMiscStatHandler
    Workshop_RegisterForItemScrappedEvent(&ItemScrappedMiscHandler);  // ItemScrappedToMiscStatHandler
    Workshop_RegisterForItemPlaced(&ItemPlacedMiscHandler);  // ItemPlacedToMiscStatHandler
    LocksPicked_RegisterSink(&LocksPickedMiscHandler);  // LocksPicked
    ItemPickpocketed_RegisterSink(&ItemsPickpocketedMiscHandler);  // ItemsPickpocketedToMiscStatHandler
    TerminalHacked_RegisterSink(&TerminalsHackedMiscHandler);  // TerminalsHackedToMiscStatHandler
    ItemSteal_RegisterSink(&ItemsStolenMiscHandler);  // ItemsStolenToMiscStatHandler
    AssaultCrime_RegisterSink(&AssaultsMiscHandler);  // AssaultCrime
    MurderCrime_RegisterSink(&MurdersMiscHandler);  // MurderCrime
    Trespass_RegisterSink(&TrespassHandler);  // TrespassToMiscStatHandler
    context.Restore();
}
}   // namespace ns_TESTrackedEvents_InitSDM

// @f4 0x140d65e60  game/misc/TESTrackedEvents.cpp:971
namespace ns_TESTrackedEvents_KillSDM {
void TESHarvestEvent_UnregisterSink(char*);
void TravelMarkerStateChange_UnregisterSink(char*);
void LocationCleared_UnregisterSink(char*);
void DaysPassed_UnregisterSink(char*);
void HoursPassed_UnregisterSink(char*);
void BSTEventSource_InventoryInterface_CountChangedEvent_UnregisterSink(char*, char*);
void JunkItemFound_UnregisterSink(char*);
void ChestLooted_UnregisterSink(char*);
void BooksRead_UnregisterSink(char*);
void ActorItemEquipped_UnregisterSink(char*);
void FusionCoreConsumed_UnregisterSink(char*);
void FusionCoreEjected_UnregisterSink(char*);
void PlayerAddicted_UnregisterSink(char*);
void MineDisarmed_UnregisterSink(char*);
void InventoryKill_UnregisterSink(char*);
void CorpseEaten_UnregisterSink(char*);
void SpeechChallengeSucceeded_UnregisterSink(char*);
void BobbleheadCollected_UnregisterSink(char*);
void SandmanKill_UnregisterSink(char*);
void FatmanDeaths_UnregisterSink(char*);
void InvestmentMade_UnregisterSink(char*);
void LevelIncrease_UnregisterSink(char*);
void QuestStatus_UnregisterSink(char*);
void ObjectiveState_UnregisterSink(char*);
void ActorKill_UnregisterSink(char*);
void CriticalHitEvent_UnregisterSink(char*);
void DisarmedEvent_UnregisterSink(char*);
void RicochetHit_UnregisterSink(char*);
void MysteriousStrangerVisits_UnregisterSink(char*);
void Workshop_UnregisterForItemScrappedEvent(char*);
void Workshop_UnregisterForItemPlaced(char*);
void LocksPicked_UnregisterSink(char*);
void ItemPickpocketed_UnregisterSink(char*);
void TerminalHacked_UnregisterSink(char*);
void ItemSteal_UnregisterSink(char*);
void AssaultCrime_UnregisterSink(char*);
void MurderCrime_UnregisterSink(char*);
void Trespass_UnregisterSink(char*);
extern char HarvestHandler[];
extern char ActorKillHandler[];
extern char ActorItemEquippedHandler[];
extern char FusionCoreConsumedHandler[];
extern char FusionCoreEjectedHandler[];
extern char PlayerAddictedHandler[];
extern char BookReadHandler[];
extern char ChestLootedHandler[];
extern char InventoryMiscStatHandler[];
extern char JunkItemFoundHandler[];
extern char InventoryKillHandler[];
extern char QuestStatusHandler[];
extern char ObjectiveStateHandler[];
extern char TrespassHandler[];
extern char FatmanDeathsHandler[];
extern char HoursPassedHandler[];
extern char DaysPassedMiscHandler[];
extern char CriticalHitMiscHandler[];
extern char DisarmedMiscHandler[];
extern char SpeechChallengeSucceededMiscHandler[];
extern char ItemsPickpocketedMiscHandler[];
extern char TerminalsHackedMiscHandler[];
extern char ItemsStolenMiscHandler[];
extern char ItemScrappedMiscHandler[];
extern char ItemPlacedMiscHandler[];
extern char MineDisarmedMiscHandler[];
extern char MysteriousStrangerMiscHandler[];
extern char LevelIncreaseMiscHandler[];
extern char LocationDiscoveryHandler[];
extern char CorpseEatenMiscHandler[];
extern char SandmanKillMiscHandler[];
extern char BobbleheadCollectedMiscHandler[];
extern char AssaultsMiscHandler[];
extern char MurdersMiscHandler[];
extern char LocksPickedMiscHandler[];
extern char DungeonClearedHandler[];
extern char InvestmentMadeHandler[];
extern char RicochetHandler[];
extern char* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TESTrackedEvents_KillSDM()
{
    TESHarvestEvent_UnregisterSink(HarvestHandler);
    TravelMarkerStateChange_UnregisterSink(LocationDiscoveryHandler);
    LocationCleared_UnregisterSink(DungeonClearedHandler);
    DaysPassed_UnregisterSink(DaysPassedMiscHandler);
    HoursPassed_UnregisterSink(HoursPassedHandler);
    char* value6 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    BSTEventSource_InventoryInterface_CountChangedEvent_UnregisterSink((value6 + 0x8), InventoryMiscStatHandler);
    JunkItemFound_UnregisterSink(JunkItemFoundHandler);
    ChestLooted_UnregisterSink(ChestLootedHandler);
    BooksRead_UnregisterSink(BookReadHandler);
    ActorItemEquipped_UnregisterSink(ActorItemEquippedHandler);
    FusionCoreConsumed_UnregisterSink(FusionCoreConsumedHandler);
    FusionCoreEjected_UnregisterSink(FusionCoreEjectedHandler);
    PlayerAddicted_UnregisterSink(PlayerAddictedHandler);
    MineDisarmed_UnregisterSink(MineDisarmedMiscHandler);
    InventoryKill_UnregisterSink(InventoryKillHandler);
    CorpseEaten_UnregisterSink(CorpseEatenMiscHandler);
    SpeechChallengeSucceeded_UnregisterSink(SpeechChallengeSucceededMiscHandler);
    BobbleheadCollected_UnregisterSink(BobbleheadCollectedMiscHandler);
    SandmanKill_UnregisterSink(SandmanKillMiscHandler);
    FatmanDeaths_UnregisterSink(FatmanDeathsHandler);
    InvestmentMade_UnregisterSink(InvestmentMadeHandler);
    LevelIncrease_UnregisterSink(LevelIncreaseMiscHandler);
    QuestStatus_UnregisterSink(QuestStatusHandler);
    ObjectiveState_UnregisterSink(ObjectiveStateHandler);
    ActorKill_UnregisterSink(ActorKillHandler);
    CriticalHitEvent_UnregisterSink(CriticalHitMiscHandler);
    DisarmedEvent_UnregisterSink(DisarmedMiscHandler);
    RicochetHit_UnregisterSink(RicochetHandler);
    MysteriousStrangerVisits_UnregisterSink(MysteriousStrangerMiscHandler);
    ActorItemEquipped_UnregisterSink(ActorItemEquippedHandler);
    TESHarvestEvent_UnregisterSink(HarvestHandler);
    Workshop_UnregisterForItemScrappedEvent(ItemScrappedMiscHandler);
    Workshop_UnregisterForItemPlaced(ItemPlacedMiscHandler);
    LocksPicked_UnregisterSink(LocksPickedMiscHandler);
    ItemPickpocketed_UnregisterSink(ItemsPickpocketedMiscHandler);
    TerminalHacked_UnregisterSink(TerminalsHackedMiscHandler);
    ItemSteal_UnregisterSink(ItemsStolenMiscHandler);
    AssaultCrime_UnregisterSink(AssaultsMiscHandler);
    MurderCrime_UnregisterSink(MurdersMiscHandler);
    Trespass_UnregisterSink(TrespassHandler);
}
}   // namespace ns_TESTrackedEvents_KillSDM

// @f4 0x140d66070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrackedEvents_lambda_f3f2666a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TESTrackedEvents_lambda_f3f2666a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESTrackedEvents_lambda_f3f2666a_operator_call

// @f4 0x140d660f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrackedEvents_lambda_e706e7d1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TESTrackedEvents_lambda_e706e7d1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESTrackedEvents_lambda_e706e7d1_operator_call

// @f4 0x140d66170  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESTrackedEvents_lambda_5cb9db26_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TESTrackedEvents_lambda_5cb9db26_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESTrackedEvents_lambda_5cb9db26_operator_call

// @f4 0x140d66200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_cb55aac6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESTrackedEvents_lambda_cb55aac6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_cb55aac6_operator_call

// @f4 0x140d66220  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool TESTrackedEvents_lambda_cb55aac6_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140d66270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_ba76e8bf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTrackedEvents_lambda_ba76e8bf_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_ba76e8bf_operator_call

// @f4 0x140d662c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_ba76e8bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTrackedEvents_lambda_ba76e8bf_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_ba76e8bf_helper_func_cdecl

// @f4 0x140d66340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_3b3b6907_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTrackedEvents_lambda_3b3b6907_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_3b3b6907_operator_call

// @f4 0x140d66390  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESTrackedEvents_lambda_3b3b6907_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESTrackedEvents_lambda_3b3b6907_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESTrackedEvents_lambda_3b3b6907_helper_func_cdecl

// @f4 0x140d66430  shared/formcomponents/BGSKeywordForm.h:64
namespace ns_BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler {

class BGSDefaultObjectManager {
public:
    char pad0[0x840];
    BGSKeyword* pKillKeywordC;
    char pad1[0x850 - 0x848];
    BGSKeyword* pKillKeywordD;
};

BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
int MiscStatManager_Increment(const BSFixedString& arStat, bool abIncrement) throw();

extern "C" {
extern BGSKeyword* ActorTypeHuman_DO_pForm;
extern BGSKeyword* ActorTypeSynth_DO_pForm;
extern BGSKeyword* ActorTypeTurret_DO_pForm;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;
}

// The handler type lives in an anonymous namespace, so its name cannot be spelled here.
struct ActorKillToMiscStatHandler {
    void* pActor;
    bool bHandled;

    __forceinline void Handle(const BSFixedString& arStat) throw()
    {
        MiscStatManager_Increment(arStat, true);
        bHandled = true;
    }

    __forceinline void operator()(BGSKeyword* apKeyword) throw()
    {
        BGSKeyword* pKeywordB = ActorTypeHuman_DO_pForm;
        BGSKeyword* pKeywordC = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pKillKeywordC;
        BGSKeyword* pKeywordD = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().pKillKeywordD;
        if (apKeyword == ActorTypeSynth_DO_pForm)
            Handle(TESTrackedEvents_strSynthsKilled);
        else if (apKeyword == pKeywordB)
            Handle(TESTrackedEvents_strPeopleKilled);
        else if (apKeyword == pKeywordC)
            Handle(TESTrackedEvents_strAnimalsKilled);
        else if (apKeyword == pKeywordD)
            Handle(TESTrackedEvents_strRobotsKilled);
        else if (apKeyword == ActorTypeTurret_DO_pForm)
            Handle(TESTrackedEvents_strTurretsKilled);
    }
};

class BGSKeywordForm {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
    virtual BGSKeyword* GetDefaultKeyword() const throw();
    char pad[0x8];
    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
    void ForEachKeyword(ActorKillToMiscStatHandler& arFunc) const throw();
};

// BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler stands for BGSKeywordForm::ForEachKeyword<(anonymous namespace)::ActorKillToMiscStatHandler>; the handler type cannot be spelled.
void BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler(const BGSKeywordForm* apForm, ActorKillToMiscStatHandler& arFunc) throw()
{
    for (unsigned int i = 0; i < apForm->uiNumKeywords; ++i)
        arFunc(apForm->pKeywordsA[i]);
    BGSKeyword* pDefault = apForm->GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace ns_BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler

// @f4 0x140d66f90  game/misc/TESTrackedEvents.cpp:249
namespace ns_ActorKillToMiscStatHandler_operator_call {
class TESFile;



class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* objects[394]; // Default form table cleared by ClearAllData.
};


namespace MiscStatManager
{
    int Increment(const BSFixedString&, bool);
}
namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorKill { struct Event; }
enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

extern BGSKeyword* ActorTypeHuman_DO_pForm;
extern BGSKeyword* ActorTypeSynth_DO_pForm;
extern BGSKeyword* ActorTypeTurret_DO_pForm;
extern BSFixedString TESTrackedEvents_strSynthsKilled;
extern BSFixedString TESTrackedEvents_strPeopleKilled;
extern BSFixedString TESTrackedEvents_strAnimalsKilled;
extern BSFixedString TESTrackedEvents_strRobotsKilled;
extern BSFixedString TESTrackedEvents_strTurretsKilled;

namespace {
struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event>
{
    virtual ~ActorKillToMiscStatHandler();
    virtual BSEventNotifyControl ProcessEvent(const ActorKill::Event& arEvent, BSTEventSource<ActorKill::Event>* apSource);
    BSContainer::ForEachResult operator()(const BGSKeyword* apKeyword);
    // Reasoned name: ProcessEvent clears it, runs this functor over the keywords, and counts a fallback stat if it
    // stays false.
    bool bStatIncremented;
};

// src: PC_PDB_2019 0x140d66f90
BSContainer::ForEachResult ActorKillToMiscStatHandler::operator()(const BGSKeyword* apKeyword)
{
    const BGSKeyword* first = ActorTypeHuman_DO_pForm;
    const TESForm* second = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[260];
    const TESForm* third = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[262];

    if (apKeyword == ActorTypeSynth_DO_pForm)
    {
        MiscStatManager::Increment(TESTrackedEvents_strSynthsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == first)
    {
        MiscStatManager::Increment(TESTrackedEvents_strPeopleKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == second)
    {
        MiscStatManager::Increment(TESTrackedEvents_strAnimalsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == third)
    {
        MiscStatManager::Increment(TESTrackedEvents_strRobotsKilled, true);
        bStatIncremented = true;
    }
    else if (apKeyword == ActorTypeTurret_DO_pForm)
    {
        MiscStatManager::Increment(TESTrackedEvents_strTurretsKilled, true);
        bStatIncremented = true;
    }
    return BSContainer::kContinue;
}
}
}   // namespace ns_ActorKillToMiscStatHandler_operator_call

// @f4 0x140d67040
namespace ns_BSTEventSink_InventoryInterface_CountChangedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct CountChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UCountChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryInterface::CountChangedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryInterface::CountChangedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryInterface::CountChangedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_InventoryInterface_CountChangedEvent_scalar_deleting_dtor

// @f4 0x140d67090
namespace ns_BSTEventSink_ActorKill_Event_scalar_deleting_dtor {
extern void MemoryManager_UpdateInitState(void *cbuffer, void *initFence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);     // MemoryManager::Deallocate  // src: PDB 1.10.155

extern void *BSTEventSink_ActorKill_Event_vftable;       // BSTEventSink<ActorKill::Event> vtable
extern unsigned char MemoryManager_Instance_cbuffer[];   // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // MemoryManager initFence

// BSTEventSink<ActorKill::Event>::`scalar deleting destructor'  // src: PDB 1.10.155
void *BSTEventSink_ActorKill_Event_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<void **>(thisPtr) = &BSTEventSink_ActorKill_Event_vftable;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }

    return thisPtr;
}
}   // namespace ns_BSTEventSink_ActorKill_Event_scalar_deleting_dtor

// @f4 0x140d670e0
namespace ns_BSTEventSink_AssaultCrime_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace AssaultCrime {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@AssaultCrime@@@@)
template <>
class BSTEventSink<AssaultCrime::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<AssaultCrime::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<AssaultCrime::Event>* object, unsigned int flags)
{
    object->BSTEventSink<AssaultCrime::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_AssaultCrime_Event_scalar_deleting_dtor

// @f4 0x140d67130
namespace ns_BSTEventSink_BobbleheadCollected_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BobbleheadCollected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BobbleheadCollected@@@@)
template <>
class BSTEventSink<BobbleheadCollected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BobbleheadCollected::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BobbleheadCollected::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BobbleheadCollected::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BobbleheadCollected_Event_scalar_deleting_dtor

// @f4 0x140d67180
namespace ns_BSTEventSink_BooksRead_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BooksRead {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BooksRead@@@@)
template <>
class BSTEventSink<BooksRead::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BooksRead::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BooksRead::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BooksRead::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BooksRead_Event_scalar_deleting_dtor

// @f4 0x140d671d0
namespace ns_BSTEventSink_ChestLooted_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ChestLooted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ChestLooted@@@@)
template <>
class BSTEventSink<ChestLooted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ChestLooted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ChestLooted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ChestLooted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ChestLooted_Event_scalar_deleting_dtor

// @f4 0x140d67220
namespace ns_BSTEventSink_CorpseEaten_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CorpseEaten {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CorpseEaten@@@@)
template <>
class BSTEventSink<CorpseEaten::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CorpseEaten::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CorpseEaten::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CorpseEaten::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_CorpseEaten_Event_scalar_deleting_dtor

// @f4 0x140d67270
namespace ns_BSTEventSink_CriticalHitEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CriticalHitEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CriticalHitEvent@@@@)
template <>
class BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<CriticalHitEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<CriticalHitEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<CriticalHitEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_CriticalHitEvent_Event_scalar_deleting_dtor

// @f4 0x140d672c0
namespace ns_BSTEventSink_DaysPassed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace DaysPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DaysPassed@@@@)
template <>
class BSTEventSink<DaysPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DaysPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DaysPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DaysPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_DaysPassed_Event_scalar_deleting_dtor

// @f4 0x140d67310
namespace ns_BSTEventSink_DisarmedEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace DisarmedEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DisarmedEvent@@@@)
template <>
class BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DisarmedEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DisarmedEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DisarmedEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_DisarmedEvent_Event_scalar_deleting_dtor

// @f4 0x140d67360
namespace ns_BSTEventSink_FatmanDeaths_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FatmanDeaths {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FatmanDeaths@@@@)
template <>
class BSTEventSink<FatmanDeaths::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FatmanDeaths::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FatmanDeaths::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FatmanDeaths::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_FatmanDeaths_Event_scalar_deleting_dtor

// @f4 0x140d673b0
namespace ns_BSTEventSink_FusionCoreConsumed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FusionCoreConsumed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreConsumed@@@@)
template <>
class BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FusionCoreConsumed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FusionCoreConsumed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FusionCoreConsumed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_FusionCoreConsumed_Event_scalar_deleting_dtor

// @f4 0x140d67400
namespace ns_BSTEventSink_FusionCoreEjected_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FusionCoreEjected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreEjected@@@@)
template <>
class BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<FusionCoreEjected::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<FusionCoreEjected::Event>* object, unsigned int flags)
{
    object->BSTEventSink<FusionCoreEjected::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_FusionCoreEjected_Event_scalar_deleting_dtor

// @f4 0x140d67450
namespace ns_BSTEventSink_HoursPassed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace HoursPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HoursPassed@@@@)
template <>
class BSTEventSink<HoursPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<HoursPassed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<HoursPassed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<HoursPassed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_HoursPassed_Event_scalar_deleting_dtor

// @f4 0x140d674a0
namespace ns_BSTEventSink_InventoryKill_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InventoryKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InventoryKill@@@@)
template <>
class BSTEventSink<InventoryKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InventoryKill::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InventoryKill::Event>* object, unsigned int flags)
{
    object->BSTEventSink<InventoryKill::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_InventoryKill_Event_scalar_deleting_dtor

// @f4 0x140d674f0
namespace ns_BSTEventSink_InvestmentMade_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InvestmentMade {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InvestmentMade@@@@)
template <>
class BSTEventSink<InvestmentMade::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<InvestmentMade::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<InvestmentMade::Event>* object, unsigned int flags)
{
    object->BSTEventSink<InvestmentMade::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_InvestmentMade_Event_scalar_deleting_dtor

// @f4 0x140d67540
namespace ns_BSTEventSink_ItemCrafted_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemCrafted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemCrafted@@@@)
template <>
class BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemCrafted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemCrafted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemCrafted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ItemCrafted_Event_scalar_deleting_dtor

// @f4 0x140d67590
namespace ns_BSTEventSink_ItemPickpocketed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemPickpocketed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemPickpocketed@@@@)
template <>
class BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemPickpocketed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemPickpocketed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemPickpocketed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ItemPickpocketed_Event_scalar_deleting_dtor

// @f4 0x140d675e0
namespace ns_BSTEventSink_ItemSteal_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemSteal {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemSteal@@@@)
template <>
class BSTEventSink<ItemSteal::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ItemSteal::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ItemSteal::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ItemSteal::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ItemSteal_Event_scalar_deleting_dtor

// @f4 0x140d67630
namespace ns_BSTEventSink_JunkItemFound_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace JunkItemFound {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@JunkItemFound@@@@)
template <>
class BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<JunkItemFound::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<JunkItemFound::Event>* object, unsigned int flags)
{
    object->BSTEventSink<JunkItemFound::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_JunkItemFound_Event_scalar_deleting_dtor

// @f4 0x140d67680
namespace ns_BSTEventSink_LocationCleared_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LocationCleared {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocationCleared@@@@)
template <>
class BSTEventSink<LocationCleared::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocationCleared::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocationCleared::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocationCleared::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LocationCleared_Event_scalar_deleting_dtor

// @f4 0x140d676d0
namespace ns_BSTEventSink_LocksPicked_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LocksPicked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LocksPicked@@@@)
template <>
class BSTEventSink<LocksPicked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<LocksPicked::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<LocksPicked::Event>* object, unsigned int flags)
{
    object->BSTEventSink<LocksPicked::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_LocksPicked_Event_scalar_deleting_dtor

// @f4 0x140d67720
namespace ns_BSTEventSink_MineDisarmed_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MineDisarmed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MineDisarmed@@@@)
template <>
class BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MineDisarmed::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MineDisarmed::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MineDisarmed::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_MineDisarmed_Event_scalar_deleting_dtor

// @f4 0x140d67770
namespace ns_BSTEventSink_MurderCrime_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MurderCrime {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MurderCrime@@@@)
template <>
class BSTEventSink<MurderCrime::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MurderCrime::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MurderCrime::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MurderCrime::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_MurderCrime_Event_scalar_deleting_dtor

// @f4 0x140d677c0
namespace ns_BSTEventSink_MysteriousStrangerVisits_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MysteriousStrangerVisits {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MysteriousStrangerVisits@@@@)
template <>
class BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<MysteriousStrangerVisits::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<MysteriousStrangerVisits::Event>* object, unsigned int flags)
{
    object->BSTEventSink<MysteriousStrangerVisits::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_MysteriousStrangerVisits_Event_scalar_deleting_dtor

// @f4 0x140d67810
namespace ns_BSTEventSink_ObjectiveState_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ObjectiveState {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ObjectiveState@@@@)
template <>
class BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ObjectiveState::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ObjectiveState::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ObjectiveState::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ObjectiveState_Event_scalar_deleting_dtor

// @f4 0x140d67860
namespace ns_BSTEventSink_PlayerAddicted_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerAddicted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerAddicted@@@@)
template <>
class BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PlayerAddicted::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PlayerAddicted::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PlayerAddicted::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PlayerAddicted_Event_scalar_deleting_dtor

// @f4 0x140d678b0
namespace ns_BSTEventSink_QuestStatus_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace QuestStatus {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@QuestStatus@@@@)
template <>
class BSTEventSink<QuestStatus::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<QuestStatus::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<QuestStatus::Event>* object, unsigned int flags)
{
    object->BSTEventSink<QuestStatus::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_QuestStatus_Event_scalar_deleting_dtor

// @f4 0x140d67900
namespace ns_BSTEventSink_RicochetHit_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace RicochetHit {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@RicochetHit@@@@)
template <>
class BSTEventSink<RicochetHit::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<RicochetHit::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<RicochetHit::Event>* object, unsigned int flags)
{
    object->BSTEventSink<RicochetHit::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_RicochetHit_Event_scalar_deleting_dtor

// @f4 0x140d67950
namespace ns_BSTEventSink_SandmanKill_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace SandmanKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SandmanKill@@@@)
template <>
class BSTEventSink<SandmanKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SandmanKill::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SandmanKill::Event>* object, unsigned int flags)
{
    object->BSTEventSink<SandmanKill::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_SandmanKill_Event_scalar_deleting_dtor

// @f4 0x140d679a0
namespace ns_BSTEventSink_SpeechChallengeSucceeded_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace SpeechChallengeSucceeded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SpeechChallengeSucceeded@@@@)
template <>
class BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<SpeechChallengeSucceeded::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<SpeechChallengeSucceeded::Event>* object, unsigned int flags)
{
    object->BSTEventSink<SpeechChallengeSucceeded::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_SpeechChallengeSucceeded_Event_scalar_deleting_dtor

// @f4 0x140d679f0
namespace ns_BSTEventSink_TerminalHacked_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TerminalHacked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TerminalHacked@@@@)
template <>
class BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TerminalHacked::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TerminalHacked::Event>* object, unsigned int flags)
{
    object->BSTEventSink<TerminalHacked::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TerminalHacked_Event_scalar_deleting_dtor

// @f4 0x140d67a40
namespace ns_BSTEventSink_Trespass_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Trespass {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@Trespass@@@@)
template <>
class BSTEventSink<Trespass::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Trespass::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Trespass::Event>* object, unsigned int flags)
{
    object->BSTEventSink<Trespass::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Trespass_Event_scalar_deleting_dtor

// @f4 0x140d67a90
namespace ns_BSTEventSink_Workshop_ItemPlacedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemPlacedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemPlacedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemPlacedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemPlacedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemPlacedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemPlacedEvent_scalar_deleting_dtor

// @f4 0x140d67ae0
namespace ns_BSTEventSink_Workshop_ItemScrappedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemScrappedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemScrappedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemScrappedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemScrappedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemScrappedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemScrappedEvent_scalar_deleting_dtor

// @f4 0x140d67b30
namespace ns_MiscStatIncrementer_AssaultCrime_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_AssaultCrime_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_AssaultCrime_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_AssaultCrime_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_AssaultCrime_Event_scalar_deleting_dtor

// @f4 0x140d67b80
namespace ns_MiscStatIncrementer_BobbleheadCollected_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BobbleheadCollected_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_BobbleheadCollected_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_BobbleheadCollected_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_BobbleheadCollected_Event_scalar_deleting_dtor

// @f4 0x140d67bd0
namespace ns_MiscStatIncrementer_CorpseEaten_Event_scalar_deleting_dtor {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTEventSink_CorpseEaten_Event_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* MiscStatIncrementer_CorpseEaten_Event_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::MiscStatIncrementer_CorpseEaten_Event_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSTEventSink_CorpseEaten_Event_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_MiscStatIncrementer_CorpseEaten_Event_scalar_deleting_dtor

// @f4 0x140d67c20
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_InvestmentMade_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_InvestmentMade_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_InvestmentMade_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140d67c70
namespace ns_MiscStatIncrementer_LocationCleared_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocationCleared_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_LocationCleared_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocationCleared_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_LocationCleared_Event_scalar_deleting_dtor

// @f4 0x140d67cc0
namespace ns_MiscStatIncrementer_LocksPicked_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_LocksPicked_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_LocksPicked_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_LocksPicked_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_LocksPicked_Event_scalar_deleting_dtor

// @f4 0x140d67d10
namespace ns_MiscStatIncrementer_MurderCrime_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_MurderCrime_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_MurderCrime_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_MurderCrime_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_MurderCrime_Event_scalar_deleting_dtor

// @f4 0x140d67d60
namespace ns_MiscStatIncrementer_RicochetHit_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_RicochetHit_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_RicochetHit_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_RicochetHit_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_RicochetHit_Event_scalar_deleting_dtor

// @f4 0x140d67db0
namespace ns_MiscStatIncrementer_SandmanKill_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_SandmanKill_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MiscStatIncrementer_SandmanKill_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_SandmanKill_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MiscStatIncrementer_SandmanKill_Event_scalar_deleting_dtor

// @f4 0x140d67e00
namespace ns_ActorItemEquippedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorItemEquipped {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorItemEquipped@@@@)
template <>
class BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUActorItemEquippedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ActorItemEquippedToMiscStatHandler : public BSTEventSink<ActorItemEquipped::Event> {
public:
    virtual ~ActorItemEquippedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ActorItemEquippedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorItemEquippedToMiscStatHandler* object, unsigned int flags)
{
    object->ActorItemEquippedToMiscStatHandler::~ActorItemEquippedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorItemEquippedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67e50
namespace ns_ActorKillToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ActorKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ActorKill@@@@)
template <>
class BSTEventSink<ActorKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUActorKillToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ActorKillToMiscStatHandler : public BSTEventSink<ActorKill::Event> {
public:
    virtual ~ActorKillToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ActorKillToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorKillToMiscStatHandler* object, unsigned int flags)
{
    object->ActorKillToMiscStatHandler::~ActorKillToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActorKillToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67ea0
namespace ns_BookReadToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace BooksRead {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BooksRead@@@@)
template <>
class BSTEventSink<BooksRead::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUBookReadToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct BookReadToMiscStatHandler : public BSTEventSink<BooksRead::Event> {
public:
    virtual ~BookReadToMiscStatHandler() {}
};

// src: RTTI (slot 0 of BookReadToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BookReadToMiscStatHandler* object, unsigned int flags)
{
    object->BookReadToMiscStatHandler::~BookReadToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BookReadToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67ef0
namespace ns_ChestLootedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ChestLooted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ChestLooted@@@@)
template <>
class BSTEventSink<ChestLooted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUChestLootedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ChestLootedToMiscStatHandler : public BSTEventSink<ChestLooted::Event> {
public:
    virtual ~ChestLootedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ChestLootedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ChestLootedToMiscStatHandler* object, unsigned int flags)
{
    object->ChestLootedToMiscStatHandler::~ChestLootedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ChestLootedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67f40
namespace ns_CriticalHitToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace CriticalHitEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@CriticalHitEvent@@@@)
template <>
class BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUCriticalHitToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct CriticalHitToMiscStatHandler : public BSTEventSink<CriticalHitEvent::Event> {
public:
    virtual ~CriticalHitToMiscStatHandler() {}
};

// src: RTTI (slot 0 of CriticalHitToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CriticalHitToMiscStatHandler* object, unsigned int flags)
{
    object->CriticalHitToMiscStatHandler::~CriticalHitToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CriticalHitToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67f90
namespace ns_DaysPassedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace DaysPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DaysPassed@@@@)
template <>
class BSTEventSink<DaysPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUDaysPassedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct DaysPassedToMiscStatHandler : public BSTEventSink<DaysPassed::Event> {
public:
    virtual ~DaysPassedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of DaysPassedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DaysPassedToMiscStatHandler* object, unsigned int flags)
{
    object->DaysPassedToMiscStatHandler::~DaysPassedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DaysPassedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d67fe0
namespace ns_DisarmedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace DisarmedEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DisarmedEvent@@@@)
template <>
class BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUDisarmedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct DisarmedToMiscStatHandler : public BSTEventSink<DisarmedEvent::Event> {
public:
    virtual ~DisarmedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of DisarmedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DisarmedToMiscStatHandler* object, unsigned int flags)
{
    object->DisarmedToMiscStatHandler::~DisarmedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DisarmedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68030
namespace ns_FatmanDeathsToMiscStatHandler_scalar_deleting_dtor {
namespace FatmanDeaths
{
    struct Event;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* FatmanDeathsToMiscStatHandler_scalar_deleting_dtor(uint8_t deleteFlags)
    {
        this->BSTEventSink::~BSTEventSink();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class BSTEventSink<FatmanDeaths::Event>;
}   // namespace ns_FatmanDeathsToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68080
namespace ns_FusionCoreConsumedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FusionCoreConsumed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreConsumed@@@@)
template <>
class BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreConsumedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreConsumedToMiscStatHandler : public BSTEventSink<FusionCoreConsumed::Event> {
public:
    virtual ~FusionCoreConsumedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreConsumedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreConsumedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreConsumedToMiscStatHandler::~FusionCoreConsumedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FusionCoreConsumedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d680d0
namespace ns_FusionCoreEjectedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace FusionCoreEjected {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@FusionCoreEjected@@@@)
template <>
class BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUFusionCoreEjectedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct FusionCoreEjectedToMiscStatHandler : public BSTEventSink<FusionCoreEjected::Event> {
public:
    virtual ~FusionCoreEjectedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of FusionCoreEjectedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FusionCoreEjectedToMiscStatHandler* object, unsigned int flags)
{
    object->FusionCoreEjectedToMiscStatHandler::~FusionCoreEjectedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FusionCoreEjectedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68120
namespace ns_HarvestToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TESHarvestEvent {
    struct ItemHarvested;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemHarvested@TESHarvestEvent@@@@)
template <>
class BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHarvestToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HarvestToMiscStatHandler : public BSTEventSink<TESHarvestEvent::ItemHarvested> {
public:
    virtual ~HarvestToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HarvestToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HarvestToMiscStatHandler* object, unsigned int flags)
{
    object->HarvestToMiscStatHandler::~HarvestToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HarvestToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68170
namespace ns_HoursPassedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace HoursPassed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@HoursPassed@@@@)
template <>
class BSTEventSink<HoursPassed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUHoursPassedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct HoursPassedToMiscStatHandler : public BSTEventSink<HoursPassed::Event> {
public:
    virtual ~HoursPassedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of HoursPassedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HoursPassedToMiscStatHandler* object, unsigned int flags)
{
    object->HoursPassedToMiscStatHandler::~HoursPassedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HoursPassedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d681c0
namespace ns_InventoryKillStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InventoryKill {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@InventoryKill@@@@)
template <>
class BSTEventSink<InventoryKill::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryKillStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryKillStatHandler : public BSTEventSink<InventoryKill::Event> {
public:
    virtual ~InventoryKillStatHandler() {}
};

// src: RTTI (slot 0 of InventoryKillStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryKillStatHandler* object, unsigned int flags)
{
    object->InventoryKillStatHandler::~InventoryKillStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InventoryKillStatHandler_scalar_deleting_dtor

// @f4 0x140d68210
namespace ns_InventoryToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace InventoryInterface {
    struct CountChangedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UCountChangedEvent@InventoryInterface@@@@)
template <>
class BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUInventoryToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct InventoryToMiscStatHandler : public BSTEventSink<InventoryInterface::CountChangedEvent> {
public:
    virtual ~InventoryToMiscStatHandler() {}
};

// src: RTTI (slot 0 of InventoryToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(InventoryToMiscStatHandler* object, unsigned int flags)
{
    object->InventoryToMiscStatHandler::~InventoryToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_InventoryToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68260
namespace ns_ItemCraftedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemCrafted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemCrafted@@@@)
template <>
class BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemCraftedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemCraftedToMiscStatHandler : public BSTEventSink<ItemCrafted::Event> {
public:
    virtual ~ItemCraftedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemCraftedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemCraftedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemCraftedToMiscStatHandler::~ItemCraftedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ItemCraftedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d682b0
namespace ns_ItemPlacedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemPlacedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemPlacedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemPlacedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemPlacedToMiscStatHandler : public BSTEventSink<Workshop::ItemPlacedEvent> {
public:
    virtual ~ItemPlacedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemPlacedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemPlacedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemPlacedToMiscStatHandler::~ItemPlacedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ItemPlacedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68300
namespace ns_ItemScrappedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemScrappedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemScrappedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemScrappedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemScrappedToMiscStatHandler : public BSTEventSink<Workshop::ItemScrappedEvent> {
public:
    virtual ~ItemScrappedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemScrappedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemScrappedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemScrappedToMiscStatHandler::~ItemScrappedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ItemScrappedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68350
namespace ns_ItemsPickpocketedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemPickpocketed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemPickpocketed@@@@)
template <>
class BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsPickpocketedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsPickpocketedToMiscStatHandler : public BSTEventSink<ItemPickpocketed::Event> {
public:
    virtual ~ItemsPickpocketedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsPickpocketedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsPickpocketedToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsPickpocketedToMiscStatHandler::~ItemsPickpocketedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ItemsPickpocketedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d683a0
namespace ns_ItemsStolenToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ItemSteal {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ItemSteal@@@@)
template <>
class BSTEventSink<ItemSteal::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUItemsStolenToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ItemsStolenToMiscStatHandler : public BSTEventSink<ItemSteal::Event> {
public:
    virtual ~ItemsStolenToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ItemsStolenToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ItemsStolenToMiscStatHandler* object, unsigned int flags)
{
    object->ItemsStolenToMiscStatHandler::~ItemsStolenToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ItemsStolenToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d683f0
namespace ns_JunkItemFoundStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace JunkItemFound {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@JunkItemFound@@@@)
template <>
class BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUJunkItemFoundStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct JunkItemFoundStatHandler : public BSTEventSink<JunkItemFound::Event> {
public:
    virtual ~JunkItemFoundStatHandler() {}
};

// src: RTTI (slot 0 of JunkItemFoundStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(JunkItemFoundStatHandler* object, unsigned int flags)
{
    object->JunkItemFoundStatHandler::~JunkItemFoundStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_JunkItemFoundStatHandler_scalar_deleting_dtor

// @f4 0x140d68440
namespace ns_LevelIncreaseToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace LevelIncrease {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@LevelIncrease@@@@)
template <>
class BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULevelIncreaseToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LevelIncreaseToMiscStatHandler : public BSTEventSink<LevelIncrease::Event> {
public:
    virtual ~LevelIncreaseToMiscStatHandler() {}
};

// src: RTTI (slot 0 of LevelIncreaseToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LevelIncreaseToMiscStatHandler* object, unsigned int flags)
{
    object->LevelIncreaseToMiscStatHandler::~LevelIncreaseToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LevelIncreaseToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68490
namespace ns_LocationDiscoveryMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TravelMarkerStateChange {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TravelMarkerStateChange@@@@)
template <>
class BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AULocationDiscoveryMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct LocationDiscoveryMiscStatHandler : public BSTEventSink<TravelMarkerStateChange::Event> {
public:
    virtual ~LocationDiscoveryMiscStatHandler() {}
};

// src: RTTI (slot 0 of LocationDiscoveryMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(LocationDiscoveryMiscStatHandler* object, unsigned int flags)
{
    object->LocationDiscoveryMiscStatHandler::~LocationDiscoveryMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_LocationDiscoveryMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d684e0
namespace ns_MineDisarmedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MineDisarmed {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MineDisarmed@@@@)
template <>
class BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMineDisarmedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MineDisarmedToMiscStatHandler : public BSTEventSink<MineDisarmed::Event> {
public:
    virtual ~MineDisarmedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MineDisarmedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MineDisarmedToMiscStatHandler* object, unsigned int flags)
{
    object->MineDisarmedToMiscStatHandler::~MineDisarmedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MineDisarmedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68530
namespace ns_MysteriousStrangerToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace MysteriousStrangerVisits {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@MysteriousStrangerVisits@@@@)
template <>
class BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUMysteriousStrangerToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct MysteriousStrangerToMiscStatHandler : public BSTEventSink<MysteriousStrangerVisits::Event> {
public:
    virtual ~MysteriousStrangerToMiscStatHandler() {}
};

// src: RTTI (slot 0 of MysteriousStrangerToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MysteriousStrangerToMiscStatHandler* object, unsigned int flags)
{
    object->MysteriousStrangerToMiscStatHandler::~MysteriousStrangerToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MysteriousStrangerToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68580
namespace ns_ObjectiveStateToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ObjectiveState {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ObjectiveState@@@@)
template <>
class BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUObjectiveStateToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct ObjectiveStateToMiscStatHandler : public BSTEventSink<ObjectiveState::Event> {
public:
    virtual ~ObjectiveStateToMiscStatHandler() {}
};

// src: RTTI (slot 0 of ObjectiveStateToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ObjectiveStateToMiscStatHandler* object, unsigned int flags)
{
    object->ObjectiveStateToMiscStatHandler::~ObjectiveStateToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ObjectiveStateToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d685d0
namespace ns_PlayerAddictedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PlayerAddicted {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PlayerAddicted@@@@)
template <>
class BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUPlayerAddictedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct PlayerAddictedToMiscStatHandler : public BSTEventSink<PlayerAddicted::Event> {
public:
    virtual ~PlayerAddictedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of PlayerAddictedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerAddictedToMiscStatHandler* object, unsigned int flags)
{
    object->PlayerAddictedToMiscStatHandler::~PlayerAddictedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerAddictedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68620
namespace ns_QuestStatusToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace QuestStatus {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@QuestStatus@@@@)
template <>
class BSTEventSink<QuestStatus::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUQuestStatusToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct QuestStatusToMiscStatHandler : public BSTEventSink<QuestStatus::Event> {
public:
    virtual ~QuestStatusToMiscStatHandler() {}
};

// src: RTTI (slot 0 of QuestStatusToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(QuestStatusToMiscStatHandler* object, unsigned int flags)
{
    object->QuestStatusToMiscStatHandler::~QuestStatusToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_QuestStatusToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68670
namespace ns_SpeechChallengeSucceededStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace SpeechChallengeSucceeded {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@SpeechChallengeSucceeded@@@@)
template <>
class BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUSpeechChallengeSucceededStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct SpeechChallengeSucceededStatHandler : public BSTEventSink<SpeechChallengeSucceeded::Event> {
public:
    virtual ~SpeechChallengeSucceededStatHandler() {}
};

// src: RTTI (slot 0 of SpeechChallengeSucceededStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SpeechChallengeSucceededStatHandler* object, unsigned int flags)
{
    object->SpeechChallengeSucceededStatHandler::~SpeechChallengeSucceededStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SpeechChallengeSucceededStatHandler_scalar_deleting_dtor

// @f4 0x140d686c0
namespace ns_TerminalsHackedToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace TerminalHacked {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@TerminalHacked@@@@)
template <>
class BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTerminalsHackedToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TerminalsHackedToMiscStatHandler : public BSTEventSink<TerminalHacked::Event> {
public:
    virtual ~TerminalsHackedToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TerminalsHackedToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalsHackedToMiscStatHandler* object, unsigned int flags)
{
    object->TerminalsHackedToMiscStatHandler::~TerminalsHackedToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TerminalsHackedToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68710
namespace ns_TrespassToMiscStatHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Trespass {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@Trespass@@@@)
template <>
class BSTEventSink<Trespass::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AUTrespassToMiscStatHandler@?A0x41bb9023@@; in an anonymous namespace in the original)
struct TrespassToMiscStatHandler : public BSTEventSink<Trespass::Event> {
public:
    virtual ~TrespassToMiscStatHandler() {}
};

// src: RTTI (slot 0 of TrespassToMiscStatHandler's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TrespassToMiscStatHandler* object, unsigned int flags)
{
    object->TrespassToMiscStatHandler::~TrespassToMiscStatHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TrespassToMiscStatHandler_scalar_deleting_dtor

// @f4 0x140d68790  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_AssaultCrime_Event_ProcessEvent {
struct Stats;
void MiscStatManager_Increment(Stats* stats, uint32_t amount) throw();

struct Incrementer
{
    uint64_t pad;
    Stats* stats;     // 0x08
    uint8_t amount;             // 0x10
};

int MiscStatIncrementer_AssaultCrime_Event_ProcessEvent(Incrementer* self)
{
    MiscStatManager_Increment(self->stats, self->amount);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_AssaultCrime_Event_ProcessEvent

// @f4 0x140d687b0  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_BobbleheadCollected_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_BobbleheadCollected_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_BobbleheadCollected_Event_ProcessEvent

// @f4 0x140d687d0  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_CorpseEaten_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_CorpseEaten_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_CorpseEaten_Event_ProcessEvent

// @f4 0x140d687f0  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_InvestmentMade_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_InvestmentMade_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_InvestmentMade_Event_ProcessEvent

// @f4 0x140d68810  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_LocationCleared_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_LocationCleared_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_LocationCleared_Event_ProcessEvent

// @f4 0x140d68830  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_LocksPicked_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_LocksPicked_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_LocksPicked_Event_ProcessEvent

// @f4 0x140d68850  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_MurderCrime_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_MurderCrime_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_MurderCrime_Event_ProcessEvent

// @f4 0x140d68870  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_RicochetHit_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_RicochetHit_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_RicochetHit_Event_ProcessEvent

// @f4 0x140d68890  game/misc/TESTrackedEvents.cpp:174
namespace ns_MiscStatIncrementer_SandmanKill_Event_ProcessEvent {
struct Object {
    uint64_t field0;
    uint64_t field8;
    uint8_t field10;
};

void MiscStatManager_Increment(uint64_t, uint32_t);

int MiscStatIncrementer_SandmanKill_Event_ProcessEvent(Object* apObject)
{
    uint32_t value = apObject->field10;
    MiscStatManager_Increment(apObject->field8, value);
    return Continue;
}
}   // namespace ns_MiscStatIncrementer_SandmanKill_Event_ProcessEvent

// @f4 0x140d688b0  game/misc/TESTrackedEvents.cpp:290
namespace ns_ActorItemEquippedToMiscStatHandler_ProcessEvent {

namespace MiscStatManager
{
    // src: PC_PDB_2019 0x1401e1320
    int Increment(const BSFixedString& statName, bool notify);
}



// Keyword interface of a form.  src: modding community
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(TESForm* keyword, void* instanceData) const;
};

// Keyword component of a form.  src: modding community
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    TESForm** keywords;
    uint32_t keywordCount;
};

// Leading part of a consumable item form, up to its keyword component.  src: reasoned name
class IngredientItem
{
public:
    virtual ~IngredientItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk032();
    virtual void Unk033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk04E();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk052();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual void GetCastingType();
    virtual void SetDelivery();
    virtual void GetDelivery();
    virtual void IsValidDelivery();
    virtual void GetFixedCastDuration();
    virtual void GetRange();
    virtual void IgnoreResistance();
    virtual void IgnoreLOS();
    virtual bool IsFood() const;  // src: reasoned name

    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1B;
    uint32_t unk1C;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName;
};

// Consumable item form (AlchemyItem or IngredientItem).  src: reasoned name
class ConsumableItemForm : public IngredientItem, public BGSKeywordForm
{
};

// src: modding community
class BGSDefaultObjectManager
{
public:
    TESForm* objects[400];
};



// Event sent when an actor consumes an item.  src: reasoned name
struct Event
{
    ConsumableItemForm* pItem;
    Actor* pEquipper;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern TESForm* KeywordStimpakObject_pForm;
extern ConsumableItemForm* RadAwayObject_pForm;
extern ConsumableItemForm* RadXObject_pForm;
extern BSFixedString TESTrackedEvents_strFoodEaten;
extern BSFixedString TESTrackedEvents_strStimpaksTaken;
extern BSFixedString TESTrackedEvents_strRadXTaken;
extern BSFixedString TESTrackedEvents_strRadAwayTaken;
extern BSFixedString TESTrackedEvents_strChemsTaken;

// Counts consumed items in the player's statistics.  src: reasoned name
class ActorItemEquippedToMiscStatHandler
{
public:
    int ActorItemEquippedToMiscStatHandler_ProcessEvent(const Event& event, void* source);
};

int ActorItemEquippedToMiscStatHandler::ActorItemEquippedToMiscStatHandler_ProcessEvent(const Event& arEvt, void* source)
{
    ConsumableItemForm* item = arEvt.pItem;
    if (item && arEvt.pEquipper && arEvt.pEquipper == TESObjectREFR_pPlayerRefr) {
        if (item->cFormType == 0x30) {
            TESForm* firstKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[392];
            if (item->HasKeyword(firstKeyword, 0)) {
                MiscStatManager::Increment(TESTrackedEvents_strFoodEaten, true);
            } else {
                TESForm* secondKeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().objects[390];
                if (item->HasKeyword(secondKeyword, 0)) {
                    MiscStatManager::Increment(TESTrackedEvents_strChemsTaken, true);
                }
            }
            if (item->HasKeyword(KeywordStimpakObject_pForm, 0)) {
                MiscStatManager::Increment(TESTrackedEvents_strStimpaksTaken, true);
            } else if (item == RadAwayObject_pForm) {
                MiscStatManager::Increment(TESTrackedEvents_strRadAwayTaken, true);
            } else if (item == RadXObject_pForm) {
                MiscStatManager::Increment(TESTrackedEvents_strRadXTaken, true);
            }
        } else if (item->cFormType == 0x21 && item->IsFood()) {
            MiscStatManager::Increment(TESTrackedEvents_strFoodEaten, true);
        }
    }
    return Continue;
}
}   // namespace ns_ActorItemEquippedToMiscStatHandler_ProcessEvent

// @f4 0x140d689e0  game/misc/TESTrackedEvents.cpp:212
namespace ns_ActorKillToMiscStatHandler_ProcessEvent {
// src: PC_PDB_2019 0x140d689e0 (declaration types; members are read and written at byte offsets)

extern uint64_t NukaColaSpell_DO_pForm;
extern uint64_t TESObjectREFR_pPlayerRefr;
extern uint64_t ActorTypeCreatureDLC03_DO_pForm;
extern uint64_t ActorTypeCreatureNukaWorld_DO_pForm;
extern uint64_t pPlayer_2;
extern uint8_t TESTrackedEvents_strCreaturesKilled[];
extern uint8_t TESTrackedEvents_strCreaturesKilledDLC03[];
extern uint8_t TESTrackedEvents_strLegendaryEnemiesKilled[];
extern uint8_t TESTrackedEvents_strCreaturesKilledNukaWorld[];
bool MagicTarget_IsSpellTarget(uint8_t*, uint8_t*);
bool ActorUtils_IsLegendaryNPC(uint8_t*);
int32_t MiscStatManager_Increment(uint8_t*, bool);
void BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler(uint64_t, uint64_t);

uint32_t ActorKillToMiscStatHandler_ProcessEvent(uint64_t self, uint8_t* arEvt)
{
    uint64_t v0;
    uint32_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint32_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint64_t r7;
    int32_t increment;
    uint64_t t9;
    uint64_t t10;
    uint64_t r11;
    uint8_t* t12;
    uint64_t t13;
    uint64_t t14;
    bool spellTarget;
    int32_t increment2;
    uint64_t t17;
    bool legendaryNPC;
    int32_t increment3;
    t0 = *(uint64_t*)(arEvt + 0x8);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)(arEvt);
        if ((t1 != (uint64_t)0)) {
            if ((t1 == TESObjectREFR_pPlayerRefr)) {
                t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x418);
                if ((t2 != (uint64_t)0)) {
                    *(uint8_t*)((uint8_t*)(uint8_t*)self + 0x8) = (uint8_t)0x0;
                    BGSKeywordForm_ForEachKeyword_ActorKillToMiscStatHandler((t2 + (uint64_t)0x78), self);
                    if ((*(uint8_t*)((uint8_t*)(uint8_t*)self + 0x8) == (uint8_t)0x0)) {
                        MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilled, true);
                    }
                    t3 = *(uint64_t*)(arEvt + 0x8);
                    t4 = ActorTypeCreatureDLC03_DO_pForm;
                    t5 = ActorTypeCreatureNukaWorld_DO_pForm;
                    t6 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x50);
                    r7 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t6 + 0x8))((t3 + (uint64_t)0x50), t4, 0);
                    if (((uint8_t)r7 != (uint8_t)0x0)) {
                        increment = MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilledDLC03, true);
                        v0 = (uint64_t)increment;
                    } else {
                        v0 = (uint64_t)0;
                    }
                    t9 = *(uint64_t*)(arEvt + 0x8);
                    t10 = *(uint64_t*)((uint8_t*)(uint8_t*)t9 + 0x50);
                    r11 = ((uint64_t (*)(uint64_t, uint64_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8))((t9 + (uint64_t)0x50), t5, 0);
                    t12 = *(uint8_t**)((uint8_t*)(uint8_t*)t10 + 0x8);
                    if (((uint8_t)r11 != (uint8_t)0x0)) {
                        t13 = NukaColaSpell_DO_pForm;
                        if ((t13 != (uint64_t)0)) {
                            t14 = pPlayer_2;
                            spellTarget = MagicTarget_IsSpellTarget((uint8_t*)(t14 + (uint64_t)0x110), (uint8_t*)t13);
                            if (((uint8_t)spellTarget != (uint8_t)0x0)) {
                                increment2 = MiscStatManager_Increment(TESTrackedEvents_strCreaturesKilledNukaWorld, true);
                                v1 = (uint32_t)increment2;
                            } else {
                                v1 = 0;
                            }
                            v2 = (uint64_t)v1;
                        } else {
                            v2 = r11;
                        }
                        v3 = v2;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    v4 = v3;
                    v5 = t5;
                } else {
                    v4 = t1;
                    v5 = self;
                }
                t17 = *(uint64_t*)(arEvt + 0x8);
                legendaryNPC = ActorUtils_IsLegendaryNPC((uint8_t*)t17);
                if (((uint8_t)legendaryNPC != (uint8_t)0x0)) {
                    increment3 = MiscStatManager_Increment(TESTrackedEvents_strLegendaryEnemiesKilled, true);
                    v6 = (uint32_t)increment3;
                } else {
                    v6 = 0;
                }
                v7 = (uint64_t)v6;
                v8 = v5;
            } else {
                v7 = t1;
                v8 = self;
            }
            v9 = v7;
            v10 = v8;
        } else {
            v9 = (uint64_t)0;
            v10 = self;
        }
        v11 = v10;
    } else {
        v11 = self;
    }
    return Continue;
}
}   // namespace ns_ActorKillToMiscStatHandler_ProcessEvent

// @f4 0x140d68af0  game/misc/TESTrackedEvents.cpp:363
namespace ns_BookReadToMiscStatHandler_ProcessEvent {
extern "C" unsigned char TESTrackedEvents_strSkillBooksRead[];
extern "C" unsigned __int64 FeaturedItem_DO_pForm;

// src: PDB 1.10.155  MiscStatManager::Increment
void MiscStatManager_Increment(__int64, char);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1.
struct IKeywordFormBase  // src: PDB 1.10.155
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The book shown to the player; its keyword interface lives at 0x148.
struct TESObjectBOOK  // src: PDB 1.10.155
{
    char reserved[0x148];
    IKeywordFormBase keywordFormBase;
};

// BooksRead event: the book the player read.
struct Event  // src: PDB 1.10.155
{
    TESObjectBOOK* pBook;
};

// src: PDB 1.10.155  `anonymous namespace'::BookReadToMiscStatHandler::ProcessEvent
__int64 BookReadToMiscStatHandler_ProcessEvent(void* self, const Event* arEvt, void* source)
{
    TESObjectBOOK* book = arEvt->pBook;
    if (book != nullptr)
    {
        const void* keyword = (const void*)FeaturedItem_DO_pForm;
        if (book->keywordFormBase.HasKeyword(keyword, nullptr))
            MiscStatManager_Increment((__int64)TESTrackedEvents_strSkillBooksRead, 1);
    }
    return Continue;
}
}   // namespace ns_BookReadToMiscStatHandler_ProcessEvent

// @f4 0x140d68c00  game/misc/TESTrackedEvents.cpp:585
namespace ns_CriticalHitToMiscStatHandler_ProcessEvent {
extern "C" void MiscStatManager_Increment(void* self, bool flag);
extern "C" char TESTrackedEvents_strCriticalStrikes;
extern "C" char TESTrackedEvents_strSneakAttacks;
extern "C" char TESTrackedEvents_strBackstabs;

struct Cls {
    void* unk00;
    uint8_t* unk08;
    uint8_t unk10;
};

extern "C" int CriticalHitToMiscStatHandler_ProcessEvent(Cls* self, Cls* arEvt)
{
    MiscStatManager_Increment(&TESTrackedEvents_strCriticalStrikes, true);
    if (arEvt->unk10 != 0) {
        MiscStatManager_Increment(&TESTrackedEvents_strSneakAttacks, true);
        if (arEvt->unk00 != nullptr && arEvt->unk08 != nullptr) {
            uint32_t eax = static_cast<uint32_t>(static_cast<signed char>(arEvt->unk08[0x2cf]));
            if (eax <= 4 || eax == 8) {
                ++eax;
                if (eax <= 7) {
                    MiscStatManager_Increment(&TESTrackedEvents_strBackstabs, true);
                }
            }
        }
    }
    return Continue;
}
}   // namespace ns_CriticalHitToMiscStatHandler_ProcessEvent

// @f4 0x140d68c70  game/misc/TESTrackedEvents.cpp:568
namespace ns_DaysPassedToMiscStatHandler_ProcessEvent {
uint64_t MiscStatManager_ModVal(uint64_t, uint32_t, uint8_t);
uint64_t PlayerCharacter_GetDifficultyLevel(uint64_t);

extern unsigned char TESTrackedEvents_strDaysPassed[];
extern uint64_t pPlayer_2;
extern unsigned char TESTrackedEvents_strDaysSurvived[];

uint32_t DaysPassedToMiscStatHandler_ProcessEvent(uint64_t self, uint64_t arEvt)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvt);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strDaysPassed), value1, 1);
    const uint64_t value3 = pPlayer_2;
    const uint64_t callResult2 = PlayerCharacter_GetDifficultyLevel(value3);
    if (static_cast<uint32_t>(callResult2) != 6) {
        return Continue;
    }
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arEvt);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strDaysSurvived), value5, 1);
    return Continue;
}
}   // namespace ns_DaysPassedToMiscStatHandler_ProcessEvent

// @f4 0x140d68cc0  game/misc/TESTrackedEvents.cpp:606
namespace ns_DisarmedToMiscStatHandler_ProcessEvent {
class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;

struct MiscStat;
extern MiscStat TESTrackedEvents_strWeaponsDisarmed;
void MiscStatManager_Increment(MiscStat* stat, bool increment);

struct Event {
    Actor* pAttacker;
};

// Counts "disarmed" misc stat events for the player.  src: RTTI
class DisarmedToMiscStatHandler {
public:
    uint32_t ProcessEvent(const Event* event);
};

// Bumps the misc stat when the player was the one disarmed; always continues.
uint32_t DisarmedToMiscStatHandler::ProcessEvent(const Event* arEvt) {
    if (arEvt->pAttacker && arEvt->pAttacker == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strWeaponsDisarmed, true);
    }
    return Continue;
}
}   // namespace ns_DisarmedToMiscStatHandler_ProcessEvent

// @f4 0x140d68cf0  game/misc/TESTrackedEvents.cpp:536
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strFatmanDeaths;

extern "C" int32_t FatmanDeathsToMiscStatHandler_ProcessEvent(void* self, void* obj)
{
    void* p = *reinterpret_cast<void**>(obj);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strFatmanDeaths, 1);
    }
    return 0;
}

// @f4 0x140d68d20  game/misc/TESTrackedEvents.cpp:323
namespace ns_FusionCoreConsumedToMiscStatHandler_ProcessEvent {
struct ResourceRegistration;
extern ResourceRegistration TESTrackedEvents_strFusionCoresConsumed;

int32_t MiscStatManager_Increment(ResourceRegistration* registration, bool notify);

int32_t FusionCoreConsumedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(&TESTrackedEvents_strFusionCoresConsumed, true);
    return Continue;
}
}   // namespace ns_FusionCoreConsumedToMiscStatHandler_ProcessEvent

// @f4 0x140d68d40  game/misc/TESTrackedEvents.cpp:336
namespace ns_FusionCoreEjectedToMiscStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strCoresEjected[];
void MiscStatManager_Increment(void*, unsigned char);

int FusionCoreEjectedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strCoresEjected, 1);
    return Continue;
}
}   // namespace ns_FusionCoreEjectedToMiscStatHandler_ProcessEvent

// @f4 0x140d68d60  game/misc/TESTrackedEvents.cpp:194
namespace ns_HarvestToMiscStatHandler_ProcessEvent {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strPlantsHarvested;
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);

extern "C" int32_t HarvestToMiscStatHandler_ProcessEvent(void* self, uint8_t* arEvt)
{
    void* p = *reinterpret_cast<void**>(arEvt + 0x10);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr && *reinterpret_cast<void**>(arEvt) != nullptr) {
        MiscStatManager_Increment(&TESTrackedEvents_strPlantsHarvested, 1);
    }
    return Continue;
}
}   // namespace ns_HarvestToMiscStatHandler_ProcessEvent

// @f4 0x140d68da0  game/misc/TESTrackedEvents.cpp:552
namespace ns_HoursPassedToMiscStatHandler_ProcessEvent {
struct MiscStat
{
    void* data;
};

extern MiscStat TESTrackedEvents_strHoursSlept;
extern MiscStat TESTrackedEvents_strHoursWaiting;

void MiscStatManager_Increment(MiscStat* stat, bool increment);

struct Event
{
    bool bSleeping;
};

// Adds the passed hours to the sleeping or waiting statistic.
struct HoursPassedToMiscStatHandler
{
    int HoursPassedToMiscStatHandler_ProcessEvent(const Event* event, void* source);
};

int HoursPassedToMiscStatHandler::HoursPassedToMiscStatHandler_ProcessEvent(const Event* arEvt, void* source)
{
    if (arEvt->bSleeping)
        MiscStatManager_Increment(&TESTrackedEvents_strHoursSlept, true);
    else
        MiscStatManager_Increment(&TESTrackedEvents_strHoursWaiting, true);
    return Continue;
}
}   // namespace ns_HoursPassedToMiscStatHandler_ProcessEvent

// @f4 0x140d68dd0  game/misc/TESTrackedEvents.cpp:450
namespace ns_InventoryKillStatHandler_ProcessEvent {
struct EventSink;
struct EventSource;
struct EventHandler;

struct SourceEvent
{
    void* payload;
    EventSource* source;
};

extern EventSource* pPlayer_2;
extern EventHandler TESTrackedEvents_strPantsExploded;

void MiscStatManager_ModVal(EventHandler* handler, uint32_t event, bool active);

uint32_t InventoryKillStatHandler_ProcessEvent(EventSink*, const SourceEvent& arEvent)
{
    if (arEvent.source == pPlayer_2)
        MiscStatManager_ModVal(&TESTrackedEvents_strPantsExploded, 1, true);
    return Continue;
}
}   // namespace ns_InventoryKillStatHandler_ProcessEvent

// @f4 0x140d68e00  game/misc/TESTrackedEvents.cpp:408
namespace ns_InventoryToMiscStatHandler_ProcessEvent {
struct PlayerRef {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct CombatSingleton {
    uint8_t unk00[0x38];
    void* combatTarget;
};

struct CountChangedEvent {
    uint32_t uiInventoryOwnerID;
    uint32_t uiItemID;
    int32_t iNewCount;
    int32_t iOldCount;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern PlayerRef* pPlayer_2;
extern uint8_t TESTrackedEvents_strCapsFound[];
void* BGSInventoryInterface_GetObjectA(void* lookup, const uint32_t* source);
CombatSingleton* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
class DamageSink;
void InventoryToMiscStatHandler_UpdateMaxGold(DamageSink* sink);
void MiscStatManager_ModVal(void* counter, int32_t amount, bool notify);

// Handles damage the player took from the current combat target: notifies and records the amount lost.
uint32_t InventoryToMiscStatHandler_ProcessEvent(DamageSink* sink, const CountChangedEvent* arEvt) {
    void* source = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, &arEvt->uiItemID);
    if (arEvt->uiInventoryOwnerID == pPlayer_2->formID && source && source == BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->combatTarget) {
        InventoryToMiscStatHandler_UpdateMaxGold(sink);
        if (arEvt->iNewCount > arEvt->iOldCount) {
            MiscStatManager_ModVal(TESTrackedEvents_strCapsFound, arEvt->iNewCount - arEvt->iOldCount, true);
        }
    }
    return Continue;
}
}   // namespace ns_InventoryToMiscStatHandler_ProcessEvent

// @f4 0x140d68e80  game/misc/TESTrackedEvents.cpp:678
namespace ns_ItemCraftedToMiscStatHandler_ProcessEvent {
extern "C" unsigned char TESTrackedEvents_strWeaponsImproved[];
extern "C" unsigned char TESTrackedEvents_strArmorImproved[];
extern "C" unsigned char TESTrackedEvents_strChemsCrafted[];
extern "C" unsigned char TESTrackedEvents_strFoodCooked[];
extern "C" unsigned char TESTrackedEvents_strRobotsImproved[];
extern "C" unsigned char TESTrackedEvents_strItemsCraftedDLC03[];
extern "C" unsigned char TESTrackedEvents_strNukaColaFlavorsCreated[];
extern "C" unsigned __int64 CraftedItemDLC03_DO_pForm;
extern "C" unsigned __int64 NukaColaRecipe_DO_pForm;
extern "C" unsigned __int64 WorkbenchCookingKeyword_DO_pForm;
extern "C" unsigned __int64 WorkbenchChemlabKeyword_DO_pForm;

// src: PDB 1.10.155  MiscStatManager::Increment
void MiscStatManager_Increment(const void* statName, bool increment);
// src: PDB 1.10.155  BGSKeywordForm::GetFormAsKeywordForm
void* BGSKeywordForm_GetFormAsKeywordForm(void* form);

// Keyword interface of a TESForm; HasKeyword is virtual slot 1 (index 1, offset 8).
// src: PDB 1.10.155
struct IKeywordFormBase
{
    virtual void firstSlot();
    virtual bool HasKeyword(const void* keyword, const void* extra);
};

// The workbench (TESFurniture) has its keyword form base at offset 0xD8.
// src: PDB 1.10.155
struct TESFurniture
{
    char reserved[0xD8];
    IKeywordFormBase keywordFormBase;
    char reserved2[0x98];
    signed char cType; // WBData.cType at offset 0x178
};

// BGSConstructibleObject recipe with created item at offset 0x60.
// src: PDB 1.10.155

// BGSKeywordForm has its keyword form base at offset 0x08.
// src: PDB 1.10.155
struct BGSKeywordForm
{
    char reserved[0x08];
    IKeywordFormBase keywordFormBase;
};

// ItemCrafted event data.
// src: PDB 1.10.155
struct Event
{
    TESFurniture* pWorkbench;
    BGSConstructibleObject* pRecipe;
};

// src: PDB 1.10.155  `anonymous namespace'::ItemCraftedToMiscStatHandler::ProcessEvent
__int64 ItemCraftedToMiscStatHandler_ProcessEvent(void* self, const Event* arEvt, void* source)
{
    TESFurniture* pWorkbench = arEvt->pWorkbench;
    if (pWorkbench != nullptr)
    {
        const void* statName;
        int cType = pWorkbench->cType;
        switch (cType)
        {
        case 2:
            statName = TESTrackedEvents_strWeaponsImproved; // strWeaponsImproved
            goto LABEL_13;
        case 5:
            // WorkbenchCookingKeyword
            if (pWorkbench->keywordFormBase.HasKeyword((const void*)WorkbenchCookingKeyword_DO_pForm, nullptr))
            {
                statName = TESTrackedEvents_strFoodCooked; // strFoodCooked
                goto LABEL_13;
            }
            // WorkbenchChemlabKeyword
            if (arEvt->pWorkbench->keywordFormBase.HasKeyword((const void*)WorkbenchChemlabKeyword_DO_pForm, nullptr))
            {
                statName = TESTrackedEvents_strChemsCrafted; // strChemsCrafted
                goto LABEL_13;
            }
            break;
        case 7:
            statName = TESTrackedEvents_strArmorImproved; // strArmorImproved
            goto LABEL_13;
        case 9:
            statName = TESTrackedEvents_strRobotsImproved; // strRobotsImproved
            goto LABEL_13;
        default:
            break;
        LABEL_13:
            MiscStatManager_Increment(statName, true);
            break;
        }
    }

    BGSConstructibleObject* pRecipe = arEvt->pRecipe;
    if (pRecipe != nullptr)
    {
        void* pCreatedItem = pRecipe->pCreatedItem;
        if (pCreatedItem != nullptr)
        {
            BGSKeywordForm* formAsKeywordForm = reinterpret_cast<BGSKeywordForm*>(BGSKeywordForm_GetFormAsKeywordForm(pCreatedItem));
            if (formAsKeywordForm != nullptr)
            {
                // CraftedItemDLC03
                const void* keyword = (const void*)CraftedItemDLC03_DO_pForm;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    MiscStatManager_Increment(TESTrackedEvents_strItemsCraftedDLC03, true); // strItemsCraftedDLC03
                    return Continue;
                }

                // NukaColaRecipe
                keyword = (const void*)NukaColaRecipe_DO_pForm;
                if (formAsKeywordForm->keywordFormBase.HasKeyword(keyword, nullptr))
                {
                    MiscStatManager_Increment(TESTrackedEvents_strNukaColaFlavorsCreated, true); // strNukaColaFlavorsCreated
                }
            }
        }
    }

    return Continue;
}
}   // namespace ns_ItemCraftedToMiscStatHandler_ProcessEvent

// @f4 0x140d68fa0  game/misc/TESTrackedEvents.cpp:746
namespace ns_ItemPlacedToMiscStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strObjectsBuilt[];
void MiscStatManager_Increment(void*, unsigned char);

int ItemPlacedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strObjectsBuilt, 1);
    return Continue;
}
}   // namespace ns_ItemPlacedToMiscStatHandler_ProcessEvent

// @f4 0x140d68fc0  game/misc/TESTrackedEvents.cpp:733
namespace ns_ItemScrappedToMiscStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strItemsScrapped[];
void MiscStatManager_Increment(void*, unsigned char);

int ItemScrappedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strItemsScrapped, 1);
    return Continue;
}
}   // namespace ns_ItemScrappedToMiscStatHandler_ProcessEvent

// @f4 0x140d68fe0  game/misc/TESTrackedEvents.cpp:633
namespace ns_ItemsPickpocketedToMiscStatHandler_ProcessEvent {
uint64_t MiscStatManager_Increment(uint64_t, uint8_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern unsigned char TESTrackedEvents_strItemsStolen[];
extern unsigned char TESTrackedEvents_strPocketsPicked[];

uint32_t ItemsPickpocketedToMiscStatHandler_ProcessEvent(uint64_t self, uint64_t arEvt)
{
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arEvt + 0x8);
    if (!(value41 == 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arEvt);
        if (!(value111 == 0)) {
            const uint64_t value191 = TESObjectREFR_pPlayerRefr;
            if (!(value111 != value191)) {
                const uint8_t value281 = *reinterpret_cast<const uint8_t*>(arEvt + 0x10);
                if (!(value281 == 0)) {
                    MiscStatManager_Increment(reinterpret_cast<uintptr_t>(TESTrackedEvents_strPocketsPicked), 1);
                }
                MiscStatManager_Increment(reinterpret_cast<uintptr_t>(TESTrackedEvents_strItemsStolen), 1);
            }
        }
    }
    return Continue;
}
}   // namespace ns_ItemsPickpocketedToMiscStatHandler_ProcessEvent

// @f4 0x140d69030  game/misc/TESTrackedEvents.cpp:665
namespace ns_ItemsStolenToMiscStatHandler_ProcessEvent {
// Event sink: forwards the event's 32-bit ID to the manager at TESTrackedEvents_strItemsStolen (with the flag set) and keeps the event
// going (returns 0, continue).

struct Manager
{
	void MiscStatManager_ModVal(uint32_t a_id, bool a_flag);
};

extern Manager TESTrackedEvents_strItemsStolen;

struct Event
{
	uint32_t uiNumStolen;  // 00
};

struct ItemsStolenToMiscStatHandler
{
	uint32_t ItemsStolenToMiscStatHandler_ProcessEvent(const Event& a_event, void* a_source);
};

uint32_t ItemsStolenToMiscStatHandler::ItemsStolenToMiscStatHandler_ProcessEvent(const Event& arEvt, void* a_source)
{
	TESTrackedEvents_strItemsStolen.MiscStatManager_ModVal(arEvt.uiNumStolen, true);
	return Continue;
}
}   // namespace ns_ItemsStolenToMiscStatHandler_ProcessEvent

// @f4 0x140d69050  game/misc/TESTrackedEvents.cpp:438
namespace ns_JunkItemFoundStatHandler_ProcessEvent {
uint64_t MiscStatManager_ModVal(uint64_t, uint32_t, uint8_t);

extern unsigned char TESTrackedEvents_strJunkCollected[];

uint32_t JunkItemFoundStatHandler_ProcessEvent(uint64_t self, uint64_t arEvent)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arEvent);
    MiscStatManager_ModVal(reinterpret_cast<uintptr_t>(TESTrackedEvents_strJunkCollected), value1, 1);
    return Continue;
}
}   // namespace ns_JunkItemFoundStatHandler_ProcessEvent

// @f4 0x140d69070  game/misc/TESTrackedEvents.cpp:785
extern unsigned char TESTrackedEvents_strSurvivalLevelUps[];
extern void* pPlayer_2;

void MiscStatManager_Increment(void*, bool);
uint32_t PlayerCharacter_GetDifficultyLevel(void*);

int LevelIncreaseToMiscStatHandler_ProcessEvent()
{
    if (PlayerCharacter_GetDifficultyLevel(pPlayer_2) == 6) {
        MiscStatManager_Increment(TESTrackedEvents_strSurvivalLevelUps, true);
    }
    return 0;
}

// @f4 0x140d690a0  game/misc/TESTrackedEvents.cpp:798
namespace ns_LocationDiscoveryMiscStatHandler_ProcessEvent {
struct Object;
struct Object2;
struct Event;
struct Object4;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0xb8];
    void* mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x87];
    void* mc8; // +0xc8
};

struct Event
{
    uint8_t pad0[0x14];
    unsigned char Discovered; // +0x14
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char TESTrackedEvents_strLocationsDiscovered[];
extern unsigned char TESTrackedEvents_strLocationsDiscoveredDLC03[];
extern void* WorldSpaceDLC03_DO_pForm;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* MiscStatManager_Increment(void*, unsigned char);

int LocationDiscoveryMiscStatHandler_ProcessEvent(void* apArg1, Event* apArg2)
{
    Object* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(apArg2, &tmp);
    Object2* value2;
    if (tmp != 0)
    {
        value2 = (Object2*)tmp->mb8;
    }
    else
    {
        value2 = 0;
    }
    void* value3 = 0;
    if (value2 != 0 && (value2->m40 & 1) == 0)
    {
        value3 = value2->mc8;
    }
    Object4* value8 = (Object4*)tmp;
    if (apArg2->Discovered != 0)
    {
        void* value6 = tmp;
        if (value3 != 0 && value3 == WorldSpaceDLC03_DO_pForm)
        {
            void* value4 = tmp;
            MiscStatManager_Increment(TESTrackedEvents_strLocationsDiscoveredDLC03, 1);
            value6 = value4;
        }
        MiscStatManager_Increment(TESTrackedEvents_strLocationsDiscovered, 1);
        value8 = (Object4*)value6;
    }
    if (value8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value8->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    return Continue;
}
}   // namespace ns_LocationDiscoveryMiscStatHandler_ProcessEvent

// @f4 0x140d69150  game/misc/TESTrackedEvents.cpp:759
namespace ns_MineDisarmedToMiscStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strMinesDisarmed[];
void MiscStatManager_Increment(void*, unsigned char);

int MineDisarmedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strMinesDisarmed, 1);
    return Continue;
}
}   // namespace ns_MineDisarmedToMiscStatHandler_ProcessEvent

// @f4 0x140d69170  game/misc/TESTrackedEvents.cpp:772
namespace ns_MysteriousStrangerToMiscStatHandler_ProcessEvent {
struct MiscStat;
struct MysteriousStrangerEvent;
struct MysteriousStrangerEventSource;
struct MysteriousStrangerToMiscStatHandler;

extern MiscStat TESTrackedEvents_strMysteriousStrangerVisits;
void MiscStatManager_Increment(MiscStat* stat, uint8_t increment);

enum EventResult
{
    ContinueEvent = 0
};

EventResult MysteriousStrangerToMiscStatHandler_ProcessEvent(MysteriousStrangerToMiscStatHandler* handler,
                         const MysteriousStrangerEvent& event,
                         MysteriousStrangerEventSource* source)
{
    MiscStatManager_Increment(&TESTrackedEvents_strMysteriousStrangerVisits, 1);
    return ContinueEvent;
}
}   // namespace ns_MysteriousStrangerToMiscStatHandler_ProcessEvent

// @f4 0x140d69190  game/misc/TESTrackedEvents.cpp:504
namespace ns_ObjectiveStateToMiscStatHandler_ProcessEvent {
// The subject the objective refers to.  src: reasoned name
class TESQuest;
struct BGSQuestObjective {
    char pad00[0x08];
    TESQuest* pOwnerQuest;     // +0x08
    char pad10[0x10];
    uint8_t flags;  // +0x20
};

// The form behind the subject.  src: reasoned name
struct SubjectForm {
    char pad00[0xf7];
    uint8_t type;   // +0xf7
};

// One objective state change.  src: reasoned name
struct Event {
    uint32_t ePrevState;     // +0x00
    uint32_t eNewState;  // +0x04
    BGSQuestObjective* pObj;  // +0x08
};

extern "C" char TESTrackedEvents_strMiscObjectivesCompleted[];
void MiscStatManager_Increment(void* name, bool flag);

// Reports an objective state change as a miscellaneous statistic event.  src: reasoned name
int ObjectiveStateToMiscStatHandler_ProcessEvent(void* self, Event* arEvt)
{
    BGSQuestObjective* who = arEvt->pObj;
    if ((who->flags & 2) > 0)
        return Continue;
    if (arEvt->ePrevState == arEvt->eNewState)
        return Continue;
    if (arEvt->eNewState != QOS_COMPLETED_DISPLAYED)
        return Continue;
    if (((SubjectForm*)who->pOwnerQuest)->type != 6)
        return Continue;

    MiscStatManager_Increment(TESTrackedEvents_strMiscObjectivesCompleted, true);
    return Continue;
}
}   // namespace ns_ObjectiveStateToMiscStatHandler_ProcessEvent

// @f4 0x140d691d0  game/misc/TESTrackedEvents.cpp:349
namespace ns_PlayerAddictedToMiscStatHandler_ProcessEvent {
extern "C" void* TESTrackedEvents_strTimesAddicted;
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);

extern "C" int32_t PlayerAddictedToMiscStatHandler_ProcessEvent(void* self, void* arEvt)
{
    if (*reinterpret_cast<void**>(arEvt) != nullptr) {
        MiscStatManager_Increment(&TESTrackedEvents_strTimesAddicted, 1);
    }
    return Continue;
}
}   // namespace ns_PlayerAddictedToMiscStatHandler_ProcessEvent

// @f4 0x140d691f0  game/misc/TESTrackedEvents.cpp:466
namespace ns_QuestStatusToMiscStatHandler_ProcessEvent {
// A counted string; src: RTTI (BSFixedString).
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* data;
};

// src: RTTI (QuestStatusToMiscStatHandler)

struct TESQuest {
    char pad[0xf7];
    uint8_t data_ucQuestType;
};

struct Event {
    uint32_t eStatus;
    char pad04[4];
    TESQuest* pQuest;
};

class QuestStatusToMiscStatHandler {
public:
    int ProcessEvent(Event* arg);
};

extern "C" {
void BSFixedString_ctor(BSFixedString* self);
void BSFixedString_operator_assign(BSFixedString* self, const BSFixedString& source);
int BSFixedString_QLength(const BSFixedString* name);
void MiscStatManager_Increment(const BSFixedString* name, bool enabled);

extern BSFixedString TESTrackedEvents_strQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMainQuestsCompleted;
extern BSFixedString TESTrackedEvents_strSideQuestsCompleted;
extern BSFixedString TESTrackedEvents_strBoSQuestsCompleted;
extern BSFixedString TESTrackedEvents_strInstQuestsCompleted;
extern BSFixedString TESTrackedEvents_strMMQuestsCompleted;
extern BSFixedString TESTrackedEvents_strRRQuestsCompleted;
extern BSFixedString TESTrackedEvents_strDLC01QuestsCompleted;
}

int QuestStatusToMiscStatHandler::ProcessEvent(Event* arg)
{
    BSFixedString name;
    BSFixedString_ctor(&name);

    switch (arg->pQuest->data_ucQuestType) {
    case 2:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strBoSQuestsCompleted);
        break;
    case 3:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strInstQuestsCompleted);
        break;
    case 4:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strMMQuestsCompleted);
        break;
    case 5:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strRRQuestsCompleted);
        break;
    case 1:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strMainQuestsCompleted);
        break;
    case 7:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strSideQuestsCompleted);
        break;
    case 8:
        BSFixedString_operator_assign(&name, TESTrackedEvents_strDLC01QuestsCompleted);
        break;
    }

    if (arg->pQuest->data_ucQuestType != 6 && arg->eStatus == 0) {
        if (BSFixedString_QLength(&name))
            MiscStatManager_Increment(&name, true);
        MiscStatManager_Increment(&TESTrackedEvents_strQuestsCompleted, true);
    }
    return Continue;
}
}   // namespace ns_QuestStatusToMiscStatHandler_ProcessEvent

// @f4 0x140d692e0  game/misc/TESTrackedEvents.cpp:620
namespace ns_SpeechChallengeSucceededStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strSpeechSuccesses[];
void MiscStatManager_Increment(void*, unsigned char);

int SpeechChallengeSucceededStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strSpeechSuccesses, 1);
    return Continue;
}
}   // namespace ns_SpeechChallengeSucceededStatHandler_ProcessEvent

// @f4 0x140d69300  game/misc/TESTrackedEvents.cpp:652
namespace ns_TerminalsHackedToMiscStatHandler_ProcessEvent {
extern unsigned char TESTrackedEvents_strComputersHacked[];
void MiscStatManager_Increment(void*, unsigned char);

int TerminalsHackedToMiscStatHandler_ProcessEvent()
{
    MiscStatManager_Increment(TESTrackedEvents_strComputersHacked, 1);
    return Continue;
}
}   // namespace ns_TerminalsHackedToMiscStatHandler_ProcessEvent

// @f4 0x140d69320  game/misc/TESTrackedEvents.cpp:520
namespace ns_TrespassToMiscStatHandler_ProcessEvent {
extern "C" void MiscStatManager_Increment(void* self, uint8_t flag);
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* TESTrackedEvents_strTrespasses;

extern "C" int32_t TrespassToMiscStatHandler_ProcessEvent(void* self, void* arEvt)
{
    void* p = *reinterpret_cast<void**>(arEvt);
    if (p != nullptr && p == TESObjectREFR_pPlayerRefr) {
        MiscStatManager_Increment(&TESTrackedEvents_strTrespasses, 1);
    }
    return Continue;
}
}   // namespace ns_TrespassToMiscStatHandler_ProcessEvent

// @f4 0x140d69360  bscore/bstevent.h:131
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_InventoryInterface_CountChangedEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_RegisterSink

// @f4 0x140d69510  bscore/bstevent.h:166
namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_CountChangedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_CountChangedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_InventoryInterface_CountChangedEvent_UnregisterSink

// @f4 0x140d696b0  game/misc/TESTrackedEvents.cpp:421
namespace ns_InventoryToMiscStatHandler_UpdateMaxGold {
extern "C" int MiscStatManager_ModVal(void* self, int count, bool flag);
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern "C" int TESObjectREFR_GetInventoryObjectCount(void* a, void* b);
extern "C" char TESTrackedEvents_strMostCapsCarried;
extern "C" void* pPlayer_2;

extern "C" int InventoryToMiscStatHandler_UpdateMaxGold()
{
    int ebx = MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, 0, true);
    void* rax = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    int eax = TESObjectREFR_GetInventoryObjectCount(pPlayer_2, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x38));
    if (eax > ebx) {
        return MiscStatManager_ModVal(&TESTrackedEvents_strMostCapsCarried, eax - ebx, true);
    }
    return eax;
}
}   // namespace ns_InventoryToMiscStatHandler_UpdateMaxGold

// @f4 0x142aa4090  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESTrackedEvents

// @f4 0x142aa40c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESTrackedEvents()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa40d0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa4120  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents

// @f4 0x142aa4130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents

// @f4 0x142aa4140  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents

// @f4 0x142aa4150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents

// @f4 0x142aa4160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents

// @f4 0x142aa4170  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents

// @f4 0x142aa4180  game/misc/TESTrackedEvents.cpp:315
void atexit_ActorItemEquippedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ActorItemEquippedHandler is statically initialised with the `anonymous namespace'::ActorItemEquippedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorItemEquippedToMiscStatHandler object.
int RegisterExitDestructor_ActorItemEquippedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ActorItemEquippedHandler);
}

// @f4 0x142aa4190  game/misc/TESTrackedEvents.cpp:282
namespace ns_init_ActorKillHandler {
void atexit_ActorKillHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ActorKillHandler is statically initialised with the `anonymous namespace'::ActorKillToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ActorKillToMiscStatHandler object.
int RegisterExitDestructor_ActorKillToMiscStatHandler()
{
    return atexit_atonexit(atexit_ActorKillHandler);
}
}   // namespace ns_init_ActorKillHandler

// @f4 0x142aa41a0  game/misc/TESTrackedEvents.cpp:818
namespace ns_init_AssaultsMiscHandler {
void atexit_AssaultsMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object AssaultsMiscHandler is statically initialised with the MiscStatIncrementer<AssaultCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<AssaultCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_AssaultCrimeEvent()
{
    return atexit_atonexit(atexit_AssaultsMiscHandler);
}
}   // namespace ns_init_AssaultsMiscHandler

// @f4 0x142aa41b0  game/misc/TESTrackedEvents.cpp:817
namespace ns_init_BobbleheadCollectedMiscHandler {
void atexit_BobbleheadCollectedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BobbleheadCollectedMiscHandler is statically initialised with the MiscStatIncrementer<BobbleheadCollected::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<BobbleheadCollected::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_BobbleheadCollectedEvent()
{
    return atexit_atonexit(atexit_BobbleheadCollectedMiscHandler);
}
}   // namespace ns_init_BobbleheadCollectedMiscHandler

// @f4 0x142aa41c0  game/misc/TESTrackedEvents.cpp:374
namespace ns_init_BookReadHandler {
void atexit_BookReadHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object BookReadHandler is statically initialised with the `anonymous namespace'::BookReadToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::BookReadToMiscStatHandler object.
int RegisterExitDestructor_BookReadToMiscStatHandler()
{
    return atexit_atonexit(atexit_BookReadHandler);
}
}   // namespace ns_init_BookReadHandler

// @f4 0x142aa41d0  game/misc/TESTrackedEvents.cpp:400
namespace ns_init_ChestLootedHandler {
void atexit_ChestLootedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ChestLootedHandler is statically initialised with the `anonymous namespace'::ChestLootedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ChestLootedToMiscStatHandler object.
int RegisterExitDestructor_ChestLootedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ChestLootedHandler);
}
}   // namespace ns_init_ChestLootedHandler

// @f4 0x142aa41e0  game/misc/TESTrackedEvents.cpp:815
namespace ns_init_CorpseEatenMiscHandler {
void atexit_CorpseEatenMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CorpseEatenMiscHandler is statically initialised with the MiscStatIncrementer<CorpseEaten::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<CorpseEaten::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_CorpseEatenEvent()
{
    return atexit_atonexit(atexit_CorpseEatenMiscHandler);
}
}   // namespace ns_init_CorpseEatenMiscHandler

// @f4 0x142aa41f0  game/misc/TESTrackedEvents.cpp:598
namespace ns_init_CriticalHitMiscHandler {
void atexit_CriticalHitMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CriticalHitMiscHandler is statically initialised with the `anonymous namespace'::CriticalHitToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::CriticalHitToMiscStatHandler object.
int RegisterExitDestructor_CriticalHitToMiscStatHandler()
{
    return atexit_atonexit(atexit_CriticalHitMiscHandler);
}
}   // namespace ns_init_CriticalHitMiscHandler

// @f4 0x142aa4200  bscore/bscoremath.h:47
extern float DEG_1_TESTrackedEvents;
extern float real_41700000;
extern float DEG_15_TESTrackedEvents;

void init_DEG_15_TESTrackedEvents()
{
	DEG_15_TESTrackedEvents = real_41700000 * DEG_1_TESTrackedEvents;
}

// @f4 0x142aa4220  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESTrackedEvents {
extern float DEG_TO_RAD_TESTrackedEvents;
extern float DEG_1_TESTrackedEvents;

void init_DEG_1_TESTrackedEvents()
{
    DEG_1_TESTrackedEvents = DEG_TO_RAD_TESTrackedEvents;
}
}   // namespace ns_init_DEG_1_TESTrackedEvents

// @f4 0x142aa4240  game/misc/TESTrackedEvents.cpp:577
namespace ns_init_DaysPassedMiscHandler {
void atexit_DaysPassedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DaysPassedMiscHandler is statically initialised with the `anonymous namespace'::DaysPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DaysPassedToMiscStatHandler object.
int RegisterExitDestructor_DaysPassedToMiscStatHandler()
{
    return atexit_atonexit(atexit_DaysPassedMiscHandler);
}
}   // namespace ns_init_DaysPassedMiscHandler

// @f4 0x142aa4250  game/misc/TESTrackedEvents.cpp:612
namespace ns_init_DisarmedMiscHandler {
void atexit_DisarmedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DisarmedMiscHandler is statically initialised with the `anonymous namespace'::DisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::DisarmedToMiscStatHandler object.
int RegisterExitDestructor_DisarmedToMiscStatHandler()
{
    return atexit_atonexit(atexit_DisarmedMiscHandler);
}
}   // namespace ns_init_DisarmedMiscHandler

// @f4 0x142aa4260  game/misc/TESTrackedEvents.cpp:821
namespace ns_init_DungeonClearedHandler {
void atexit_DungeonClearedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object DungeonClearedHandler is statically initialised with the MiscStatIncrementer<LocationCleared::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocationCleared::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocationClearedEvent()
{
    return atexit_atonexit(atexit_DungeonClearedHandler);
}
}   // namespace ns_init_DungeonClearedHandler

// @f4 0x142aa4270  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESTrackedEvents[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESTrackedEvents()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESTrackedEvents, 0);
}

// @f4 0x142aa4280  game/misc/TESTrackedEvents.cpp:544
namespace ns_init_FatmanDeathsHandler {
void atexit_FatmanDeathsHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FatmanDeathsHandler is statically initialised with the `anonymous namespace'::FatmanDeathsToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FatmanDeathsToMiscStatHandler object.
int RegisterExitDestructor_FatmanDeathsToMiscStatHandler()
{
    return atexit_atonexit(atexit_FatmanDeathsHandler);
}
}   // namespace ns_init_FatmanDeathsHandler

// @f4 0x142aa4290  game/misc/TESTrackedEvents.cpp:328
namespace ns_init_FusionCoreConsumedHandler {
void atexit_FusionCoreConsumedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FusionCoreConsumedHandler is statically initialised with the `anonymous namespace'::FusionCoreConsumedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreConsumedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreConsumedToMiscStatHandler()
{
    return atexit_atonexit(atexit_FusionCoreConsumedHandler);
}
}   // namespace ns_init_FusionCoreConsumedHandler

// @f4 0x142aa42a0  game/misc/TESTrackedEvents.cpp:341
void atexit_FusionCoreEjectedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object FusionCoreEjectedHandler is statically initialised with the `anonymous namespace'::FusionCoreEjectedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::FusionCoreEjectedToMiscStatHandler object.
int RegisterExitDestructor_FusionCoreEjectedToMiscStatHandler()
{
    return atexit_atonexit(atexit_FusionCoreEjectedHandler);
}

// @f4 0x142aa42b0  game/misc/TESTrackedEvents.cpp:201
namespace ns_init_HarvestHandler {
void atexit_HarvestHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object HarvestHandler is statically initialised with the `anonymous namespace'::HarvestToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HarvestToMiscStatHandler object.
int RegisterExitDestructor_HarvestToMiscStatHandler()
{
    return atexit_atonexit(atexit_HarvestHandler);
}
}   // namespace ns_init_HarvestHandler

// @f4 0x142aa42c0  game/misc/TESTrackedEvents.cpp:560
namespace ns_init_HoursPassedHandler {
void atexit_HoursPassedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object HoursPassedHandler is statically initialised with the `anonymous namespace'::HoursPassedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::HoursPassedToMiscStatHandler object.
int RegisterExitDestructor_HoursPassedToMiscStatHandler()
{
    return atexit_atonexit(atexit_HoursPassedHandler);
}
}   // namespace ns_init_HoursPassedHandler

// @f4 0x142aa42d0  game/misc/TESTrackedEvents.cpp:458
namespace ns_init_InventoryKillHandler {
void atexit_InventoryKillHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InventoryKillHandler is statically initialised with the `anonymous namespace'::InventoryKillStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryKillStatHandler object.
int RegisterExitDestructor_InventoryKillStatHandler()
{
    return atexit_atonexit(atexit_InventoryKillHandler);
}
}   // namespace ns_init_InventoryKillHandler

// @f4 0x142aa42e0  game/misc/TESTrackedEvents.cpp:430
namespace ns_init_InventoryMiscStatHandler {
void atexit_InventoryMiscStatHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InventoryMiscStatHandler is statically initialised with the `anonymous namespace'::InventoryToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::InventoryToMiscStatHandler object.
int RegisterExitDestructor_InventoryToMiscStatHandler()
{
    return atexit_atonexit(atexit_InventoryMiscStatHandler);
}
}   // namespace ns_init_InventoryMiscStatHandler

// @f4 0x142aa42f0  game/misc/TESTrackedEvents.cpp:822
namespace ns_init_InvestmentMadeHandler {
void atexit_InvestmentMadeHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object InvestmentMadeHandler is statically initialised with the MiscStatIncrementer<InvestmentMade::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<InvestmentMade::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_InvestmentMadeEvent()
{
    return atexit_atonexit(atexit_InvestmentMadeHandler);
}
}   // namespace ns_init_InvestmentMadeHandler

// @f4 0x142aa4300  game/misc/TESTrackedEvents.cpp:725
namespace ns_init_ItemCraftedMiscHandler {
void atexit_ItemCraftedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemCraftedMiscHandler is statically initialised with the `anonymous namespace'::ItemCraftedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemCraftedToMiscStatHandler object.
int RegisterExitDestructor_ItemCraftedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemCraftedMiscHandler);
}
}   // namespace ns_init_ItemCraftedMiscHandler

// @f4 0x142aa4310  game/misc/TESTrackedEvents.cpp:751
namespace ns_init_ItemPlacedMiscHandler {
void atexit_ItemPlacedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemPlacedMiscHandler is statically initialised with the `anonymous namespace'::ItemPlacedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemPlacedToMiscStatHandler object.
int RegisterExitDestructor_ItemPlacedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemPlacedMiscHandler);
}
}   // namespace ns_init_ItemPlacedMiscHandler

// @f4 0x142aa4320  game/misc/TESTrackedEvents.cpp:738
void atexit_ItemScrappedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemScrappedMiscHandler is statically initialised with the `anonymous namespace'::ItemScrappedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemScrappedToMiscStatHandler object.
int RegisterExitDestructor_ItemScrappedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemScrappedMiscHandler);
}

// @f4 0x142aa4330  game/misc/TESTrackedEvents.cpp:644
namespace ns_init_ItemsPickpocketedMiscHandler {
void atexit_ItemsPickpocketedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemsPickpocketedMiscHandler is statically initialised with the `anonymous namespace'::ItemsPickpocketedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsPickpocketedToMiscStatHandler object.
int RegisterExitDestructor_ItemsPickpocketedToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemsPickpocketedMiscHandler);
}
}   // namespace ns_init_ItemsPickpocketedMiscHandler

// @f4 0x142aa4340  game/misc/TESTrackedEvents.cpp:670
namespace ns_init_ItemsStolenMiscHandler {
void atexit_ItemsStolenMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ItemsStolenMiscHandler is statically initialised with the `anonymous namespace'::ItemsStolenToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ItemsStolenToMiscStatHandler object.
int RegisterExitDestructor_ItemsStolenToMiscStatHandler()
{
    return atexit_atonexit(atexit_ItemsStolenMiscHandler);
}
}   // namespace ns_init_ItemsStolenMiscHandler

// @f4 0x142aa4350  game/misc/TESTrackedEvents.cpp:443
namespace ns_init_JunkItemFoundHandler {
void atexit_JunkItemFoundHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object JunkItemFoundHandler is statically initialised with the `anonymous namespace'::JunkItemFoundStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::JunkItemFoundStatHandler object.
int RegisterExitDestructor_JunkItemFoundStatHandler()
{
    return atexit_atonexit(atexit_JunkItemFoundHandler);
}
}   // namespace ns_init_JunkItemFoundHandler

// @f4 0x142aa4360  game/misc/TESTrackedEvents.cpp:791
namespace ns_init_LevelIncreaseMiscHandler {
void atexit_LevelIncreaseMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LevelIncreaseMiscHandler is statically initialised with the `anonymous namespace'::LevelIncreaseToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LevelIncreaseToMiscStatHandler object.
int RegisterExitDestructor_LevelIncreaseToMiscStatHandler()
{
    return atexit_atonexit(atexit_LevelIncreaseMiscHandler);
}
}   // namespace ns_init_LevelIncreaseMiscHandler

// @f4 0x142aa4370  game/misc/TESTrackedEvents.cpp:813
namespace ns_init_LocationDiscoveryHandler {
void atexit_LocationDiscoveryHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LocationDiscoveryHandler is statically initialised with the `anonymous namespace'::LocationDiscoveryMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::LocationDiscoveryMiscStatHandler object.
int RegisterExitDestructor_LocationDiscoveryMiscStatHandler()
{
    return atexit_atonexit(atexit_LocationDiscoveryHandler);
}
}   // namespace ns_init_LocationDiscoveryHandler

// @f4 0x142aa4380  game/misc/TESTrackedEvents.cpp:820
namespace ns_init_LocksPickedMiscHandler {
void atexit_LocksPickedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object LocksPickedMiscHandler is statically initialised with the MiscStatIncrementer<LocksPicked::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<LocksPicked::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_LocksPickedEvent()
{
    return atexit_atonexit(atexit_LocksPickedMiscHandler);
}
}   // namespace ns_init_LocksPickedMiscHandler

// @f4 0x142aa4390  game/misc/TESTrackedEvents.cpp:764
namespace ns_init_MineDisarmedMiscHandler {
void atexit_MineDisarmedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MineDisarmedMiscHandler is statically initialised with the `anonymous namespace'::MineDisarmedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MineDisarmedToMiscStatHandler object.
int RegisterExitDestructor_MineDisarmedToMiscStatHandler()
{
    return atexit_atonexit(atexit_MineDisarmedMiscHandler);
}
}   // namespace ns_init_MineDisarmedMiscHandler

// @f4 0x142aa43a0  game/misc/TESTrackedEvents.cpp:819
void atexit_MurdersMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MurdersMiscHandler is statically initialised with the MiscStatIncrementer<MurderCrime::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<MurderCrime::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_MurderCrimeEvent()
{
    return atexit_atonexit(atexit_MurdersMiscHandler);
}

// @f4 0x142aa43b0  game/misc/TESTrackedEvents.cpp:777
namespace ns_init_MysteriousStrangerMiscHandler {
void atexit_MysteriousStrangerMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MysteriousStrangerMiscHandler is statically initialised with the `anonymous namespace'::MysteriousStrangerToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MysteriousStrangerToMiscStatHandler object.
int RegisterExitDestructor_MysteriousStrangerToMiscStatHandler()
{
    return atexit_atonexit(atexit_MysteriousStrangerMiscHandler);
}
}   // namespace ns_init_MysteriousStrangerMiscHandler

// @f4 0x142aa43c0  game/misc/TESTrackedEvents.cpp:512
namespace ns_init_ObjectiveStateHandler {
void atexit_ObjectiveStateHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ObjectiveStateHandler is statically initialised with the `anonymous namespace'::ObjectiveStateToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::ObjectiveStateToMiscStatHandler object.
int RegisterExitDestructor_ObjectiveStateToMiscStatHandler()
{
    return atexit_atonexit(atexit_ObjectiveStateHandler);
}
}   // namespace ns_init_ObjectiveStateHandler

// @f4 0x142aa43d0  game/misc/TESTrackedEvents.cpp:355
namespace ns_init_PlayerAddictedHandler {
void atexit_PlayerAddictedHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object PlayerAddictedHandler is statically initialised with the `anonymous namespace'::PlayerAddictedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::PlayerAddictedToMiscStatHandler object.
int RegisterExitDestructor_PlayerAddictedToMiscStatHandler()
{
    return atexit_atonexit(atexit_PlayerAddictedHandler);
}
}   // namespace ns_init_PlayerAddictedHandler

// @f4 0x142aa43e0  game/misc/TESTrackedEvents.cpp:496
namespace ns_init_QuestStatusHandler {
void atexit_QuestStatusHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object QuestStatusHandler is statically initialised with the `anonymous namespace'::QuestStatusToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::QuestStatusToMiscStatHandler object.
int RegisterExitDestructor_QuestStatusToMiscStatHandler()
{
    return atexit_atonexit(atexit_QuestStatusHandler);
}
}   // namespace ns_init_QuestStatusHandler

// @f4 0x142aa43f0  game/misc/TESTrackedEvents.cpp:823
namespace ns_init_RicochetHandler {
void atexit_RicochetHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object RicochetHandler is statically initialised with the MiscStatIncrementer<RicochetHit::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<RicochetHit::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_RicochetHitEvent()
{
    return atexit_atonexit(atexit_RicochetHandler);
}
}   // namespace ns_init_RicochetHandler

// @f4 0x142aa4400  game/misc/TESTrackedEvents.cpp:816
namespace ns_init_SandmanKillMiscHandler {
void atexit_SandmanKillMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object SandmanKillMiscHandler is statically initialised with the MiscStatIncrementer<SandmanKill::Event> vtable)
// Registers the exit-time destructor of that MiscStatIncrementer<SandmanKill::Event> object.
int RegisterExitDestructor_MiscStatIncrementer_SandmanKillEvent()
{
    return atexit_atonexit(atexit_SandmanKillMiscHandler);
}
}   // namespace ns_init_SandmanKillMiscHandler

// @f4 0x142aa4410  game/misc/TESTrackedEvents.cpp:625
namespace ns_init_SpeechChallengeSucceededMiscHandler {
void atexit_SpeechChallengeSucceededMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object SpeechChallengeSucceededMiscHandler is statically initialised with the `anonymous namespace'::SpeechChallengeSucceededStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::SpeechChallengeSucceededStatHandler object.
int RegisterExitDestructor_SpeechChallengeSucceededStatHandler()
{
    return atexit_atonexit(atexit_SpeechChallengeSucceededMiscHandler);
}
}   // namespace ns_init_SpeechChallengeSucceededMiscHandler

// @f4 0x142aa4420  game/misc/TESTrackedEvents.cpp:657
void atexit_TerminalsHackedMiscHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TerminalsHackedMiscHandler is statically initialised with the `anonymous namespace'::TerminalsHackedToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TerminalsHackedToMiscStatHandler object.
int RegisterExitDestructor_TerminalsHackedToMiscStatHandler()
{
    return atexit_atonexit(atexit_TerminalsHackedMiscHandler);
}

// @f4 0x142aa4430  game/misc/TESTrackedEvents.cpp:528
namespace ns_init_TrespassHandler {
void atexit_TrespassHandler();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object TrespassHandler is statically initialised with the `anonymous namespace'::TrespassToMiscStatHandler vtable)
// Registers the exit-time destructor of that `anonymous namespace'::TrespassToMiscStatHandler object.
int RegisterExitDestructor_TrespassToMiscStatHandler()
{
    return atexit_atonexit(atexit_TrespassHandler);
}
}   // namespace ns_init_TrespassHandler

// @f4 0x142aa4440  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents {
extern float fHk2BSScaleSC_TESTrackedEvents;
extern float fBS2HkScaleSC_TESTrackedEvents;

float init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents()
{
    fBS2HkScaleSC_TESTrackedEvents = 1.0f / fHk2BSScaleSC_TESTrackedEvents;
    return 1.0f / fHk2BSScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESTrackedEvents

// @f4 0x142aa4460  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents {
extern float DEG_15_TESTrackedEvents;
extern float fMaxAngleToConsiderForwardC_TESTrackedEvents;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents()
{
    fMaxAngleToConsiderForwardC_TESTrackedEvents = DEG_15_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESTrackedEvents

// @f4 0x142aa4480  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESTrackedEvents {
extern float DEG_1_TESTrackedEvents;
extern float fSmallAngleS_TESTrackedEvents;

void init_Movement_Constants_fSmallAngleS_TESTrackedEvents()
{
    fSmallAngleS_TESTrackedEvents = DEG_1_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESTrackedEvents

// @f4 0x142aa44a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents {
extern float DEG_1_TESTrackedEvents;
extern float fSmallAngleSpeedS_TESTrackedEvents;

void init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents()
{
    fSmallAngleSpeedS_TESTrackedEvents = DEG_1_TESTrackedEvents;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESTrackedEvents

// @f4 0x142aa44c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents {
extern float fBS2HkScaleSC_TESTrackedEvents;
extern float vBS2HkScaleSC_TESTrackedEvents;
extern float vBS2HkScaleSC_m128_f32_1_TESTrackedEvents;
extern float vBS2HkScaleSC_m128_f32_2_TESTrackedEvents;

void init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents()
{
	vBS2HkScaleSC_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
	vBS2HkScaleSC_m128_f32_1_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
	vBS2HkScaleSC_m128_f32_2_TESTrackedEvents = fBS2HkScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESTrackedEvents

// @f4 0x142aa44f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents {
extern float fHk2BSScaleSC_TESTrackedEvents;
extern float vHk2BSScaleSC_TESTrackedEvents;
extern float vHk2BSScaleSC_m128_f32_1_TESTrackedEvents;
extern float vHk2BSScaleSC_m128_f32_2_TESTrackedEvents;

void init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents()
{
	vHk2BSScaleSC_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
	vHk2BSScaleSC_m128_f32_1_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
	vHk2BSScaleSC_m128_f32_2_TESTrackedEvents = fHk2BSScaleSC_TESTrackedEvents;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESTrackedEvents

// @f4 0x142bdc7f0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bdc850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESTrackedEvents

// @f4 0x142bdc860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESTrackedEvents

// @f4 0x142bdc870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESTrackedEvents

// @f4 0x142bdc880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESTrackedEvents

// @f4 0x142bdc890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESTrackedEvents

// @f4 0x142bdc8a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESTrackedEvents

// @f4 0x142bdc8b0
namespace ns_atexit_ActorItemEquippedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ActorItemEquipped_Event_vftable;
extern void* ActorItemEquippedHandler;

void atexit_ActorItemEquippedHandler()
{
    ActorItemEquippedHandler = &BSTEventSink_ActorItemEquipped_Event_vftable;
}
}   // namespace ns_atexit_ActorItemEquippedHandler

// @f4 0x142bdc8c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ActorKill_Event_vftable;
extern void* ActorKillHandler;

void atexit_ActorKillHandler()
{
    ActorKillHandler = &BSTEventSink_ActorKill_Event_vftable;
}

// @f4 0x142bdc8d0
namespace ns_atexit_AssaultsMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_AssaultCrime_Event_vftable;
extern void* AssaultsMiscHandler;

void atexit_AssaultsMiscHandler()
{
    AssaultsMiscHandler = &BSTEventSink_AssaultCrime_Event_vftable;
}
}   // namespace ns_atexit_AssaultsMiscHandler

// @f4 0x142bdc8e0
namespace ns_atexit_BobbleheadCollectedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BobbleheadCollected_Event_vftable;
extern void* BobbleheadCollectedMiscHandler;

void atexit_BobbleheadCollectedMiscHandler()
{
    BobbleheadCollectedMiscHandler = &BSTEventSink_BobbleheadCollected_Event_vftable;
}
}   // namespace ns_atexit_BobbleheadCollectedMiscHandler

// @f4 0x142bdc8f0
namespace ns_atexit_BookReadHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BooksRead_Event_vftable;
extern void* BookReadHandler;

void atexit_BookReadHandler()
{
    BookReadHandler = &BSTEventSink_BooksRead_Event_vftable;
}
}   // namespace ns_atexit_BookReadHandler

// @f4 0x142bdc900
namespace ns_atexit_ChestLootedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ChestLooted_Event_vftable;
extern void* ChestLootedHandler;

void atexit_ChestLootedHandler()
{
    ChestLootedHandler = &BSTEventSink_ChestLooted_Event_vftable;
}
}   // namespace ns_atexit_ChestLootedHandler

// @f4 0x142bdc910
namespace ns_atexit_CorpseEatenMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_CorpseEaten_Event_vftable;
extern void* CorpseEatenMiscHandler;

void atexit_CorpseEatenMiscHandler()
{
    CorpseEatenMiscHandler = &BSTEventSink_CorpseEaten_Event_vftable;
}
}   // namespace ns_atexit_CorpseEatenMiscHandler

// @f4 0x142bdc920
namespace ns_atexit_CriticalHitMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_CriticalHitEvent_Event_vftable;
extern void* CriticalHitMiscHandler;

void atexit_CriticalHitMiscHandler()
{
    CriticalHitMiscHandler = &BSTEventSink_CriticalHitEvent_Event_vftable;
}
}   // namespace ns_atexit_CriticalHitMiscHandler

// @f4 0x142bdc930
namespace ns_atexit_DaysPassedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_DaysPassed_Event_vftable;
extern void* DaysPassedMiscHandler;

void atexit_DaysPassedMiscHandler()
{
    DaysPassedMiscHandler = &BSTEventSink_DaysPassed_Event_vftable;
}
}   // namespace ns_atexit_DaysPassedMiscHandler

// @f4 0x142bdc940
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_DisarmedEvent_Event_vftable;
extern void* DisarmedMiscHandler;

void atexit_DisarmedMiscHandler()
{
    DisarmedMiscHandler = &BSTEventSink_DisarmedEvent_Event_vftable;
}

// @f4 0x142bdc950
namespace ns_atexit_DungeonClearedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_LocationCleared_Event_vftable;
extern void* DungeonClearedHandler;

void atexit_DungeonClearedHandler()
{
    DungeonClearedHandler = &BSTEventSink_LocationCleared_Event_vftable;
}
}   // namespace ns_atexit_DungeonClearedHandler

// @f4 0x142bdc960
namespace ns_atexit_FatmanDeathsHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_FatmanDeaths_Event_vftable;
extern void* FatmanDeathsHandler;

void atexit_FatmanDeathsHandler()
{
    FatmanDeathsHandler = &BSTEventSink_FatmanDeaths_Event_vftable;
}
}   // namespace ns_atexit_FatmanDeathsHandler

// @f4 0x142bdc970
namespace ns_atexit_FusionCoreConsumedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_FusionCoreConsumed_Event_vftable;
extern void* FusionCoreConsumedHandler;

void atexit_FusionCoreConsumedHandler()
{
    FusionCoreConsumedHandler = &BSTEventSink_FusionCoreConsumed_Event_vftable;
}
}   // namespace ns_atexit_FusionCoreConsumedHandler

// @f4 0x142bdc980
namespace ns_atexit_FusionCoreEjectedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_FusionCoreEjected_Event_vftable;
extern void* FusionCoreEjectedHandler;

void atexit_FusionCoreEjectedHandler()
{
    FusionCoreEjectedHandler = &BSTEventSink_FusionCoreEjected_Event_vftable;
}
}   // namespace ns_atexit_FusionCoreEjectedHandler

// @f4 0x142bdc990
namespace ns_atexit_HarvestHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;
extern void* HarvestHandler;

void atexit_HarvestHandler()
{
    HarvestHandler = &BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;
}
}   // namespace ns_atexit_HarvestHandler

// @f4 0x142bdc9a0
namespace ns_atexit_HoursPassedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_HoursPassed_Event_vftable;
extern void* HoursPassedHandler;

void atexit_HoursPassedHandler()
{
    HoursPassedHandler = &BSTEventSink_HoursPassed_Event_vftable;
}
}   // namespace ns_atexit_HoursPassedHandler

// @f4 0x142bdc9b0
namespace ns_atexit_InventoryKillHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_InventoryKill_Event_vftable;
extern void* InventoryKillHandler;

void atexit_InventoryKillHandler()
{
    InventoryKillHandler = &BSTEventSink_InventoryKill_Event_vftable;
}
}   // namespace ns_atexit_InventoryKillHandler

// @f4 0x142bdc9c0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_InventoryInterface_CountChangedEvent_vftable;
extern void* InventoryMiscStatHandler;

void atexit_InventoryMiscStatHandler()
{
    InventoryMiscStatHandler = &BSTEventSink_InventoryInterface_CountChangedEvent_vftable;
}

// @f4 0x142bdc9d0
namespace ns_atexit_InvestmentMadeHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_InvestmentMade_Event_vftable;
extern void* InvestmentMadeHandler;

void atexit_InvestmentMadeHandler()
{
    InvestmentMadeHandler = &BSTEventSink_InvestmentMade_Event_vftable;
}
}   // namespace ns_atexit_InvestmentMadeHandler

// @f4 0x142bdc9e0
namespace ns_atexit_ItemCraftedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ItemCrafted_Event_vftable;
extern void* ItemCraftedMiscHandler;

void atexit_ItemCraftedMiscHandler()
{
    ItemCraftedMiscHandler = &BSTEventSink_ItemCrafted_Event_vftable;
}
}   // namespace ns_atexit_ItemCraftedMiscHandler

// @f4 0x142bdc9f0
namespace ns_atexit_ItemPlacedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_Workshop_ItemPlacedEvent_vftable;
extern void* ItemPlacedMiscHandler;

void atexit_ItemPlacedMiscHandler()
{
    ItemPlacedMiscHandler = &BSTEventSink_Workshop_ItemPlacedEvent_vftable;
}
}   // namespace ns_atexit_ItemPlacedMiscHandler

// @f4 0x142bdca00
namespace ns_atexit_ItemScrappedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_Workshop_ItemScrappedEvent_vftable;
extern void* ItemScrappedMiscHandler;

void atexit_ItemScrappedMiscHandler()
{
    ItemScrappedMiscHandler = &BSTEventSink_Workshop_ItemScrappedEvent_vftable;
}
}   // namespace ns_atexit_ItemScrappedMiscHandler

// @f4 0x142bdca10
namespace ns_atexit_ItemsPickpocketedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ItemPickpocketed_Event_vftable;
extern void* ItemsPickpocketedMiscHandler;

void atexit_ItemsPickpocketedMiscHandler()
{
    ItemsPickpocketedMiscHandler = &BSTEventSink_ItemPickpocketed_Event_vftable;
}
}   // namespace ns_atexit_ItemsPickpocketedMiscHandler

// @f4 0x142bdca20
namespace ns_atexit_ItemsStolenMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ItemSteal_Event_vftable;
extern void* ItemsStolenMiscHandler;

void atexit_ItemsStolenMiscHandler()
{
    ItemsStolenMiscHandler = &BSTEventSink_ItemSteal_Event_vftable;
}
}   // namespace ns_atexit_ItemsStolenMiscHandler

// @f4 0x142bdca30
namespace ns_atexit_JunkItemFoundHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_JunkItemFound_Event_vftable;
extern void* JunkItemFoundHandler;

void atexit_JunkItemFoundHandler()
{
    JunkItemFoundHandler = &BSTEventSink_JunkItemFound_Event_vftable;
}
}   // namespace ns_atexit_JunkItemFoundHandler

// @f4 0x142bdca40
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_LevelIncrease_Event_vftable;
extern void* LevelIncreaseMiscHandler;

void atexit_LevelIncreaseMiscHandler()
{
    LevelIncreaseMiscHandler = &BSTEventSink_LevelIncrease_Event_vftable;
}

// @f4 0x142bdca50
namespace ns_atexit_LocationDiscoveryHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TravelMarkerStateChange_Event_vftable;
extern void* LocationDiscoveryHandler;

void atexit_LocationDiscoveryHandler()
{
    LocationDiscoveryHandler = &BSTEventSink_TravelMarkerStateChange_Event_vftable;
}
}   // namespace ns_atexit_LocationDiscoveryHandler

// @f4 0x142bdca60
namespace ns_atexit_LocksPickedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_LocksPicked_Event_vftable;
extern void* LocksPickedMiscHandler;

void atexit_LocksPickedMiscHandler()
{
    LocksPickedMiscHandler = &BSTEventSink_LocksPicked_Event_vftable;
}
}   // namespace ns_atexit_LocksPickedMiscHandler

// @f4 0x142bdca70
namespace ns_atexit_MineDisarmedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MineDisarmed_Event_vftable;
extern void* MineDisarmedMiscHandler;

void atexit_MineDisarmedMiscHandler()
{
    MineDisarmedMiscHandler = &BSTEventSink_MineDisarmed_Event_vftable;
}
}   // namespace ns_atexit_MineDisarmedMiscHandler

// @f4 0x142bdca80
namespace ns_atexit_MurdersMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MurderCrime_Event_vftable;
extern void* MurdersMiscHandler;

void atexit_MurdersMiscHandler()
{
    MurdersMiscHandler = &BSTEventSink_MurderCrime_Event_vftable;
}
}   // namespace ns_atexit_MurdersMiscHandler

// @f4 0x142bdca90
namespace ns_atexit_MysteriousStrangerMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_MysteriousStrangerVisits_Event_vftable;
extern void* MysteriousStrangerMiscHandler;

void atexit_MysteriousStrangerMiscHandler()
{
    MysteriousStrangerMiscHandler = &BSTEventSink_MysteriousStrangerVisits_Event_vftable;
}
}   // namespace ns_atexit_MysteriousStrangerMiscHandler

// @f4 0x142bdcaa0
namespace ns_atexit_ObjectiveStateHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_ObjectiveState_Event_vftable;
extern void* ObjectiveStateHandler;

void atexit_ObjectiveStateHandler()
{
    ObjectiveStateHandler = &BSTEventSink_ObjectiveState_Event_vftable;
}
}   // namespace ns_atexit_ObjectiveStateHandler

// @f4 0x142bdcab0
namespace ns_atexit_PlayerAddictedHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_PlayerAddicted_Event_vftable;
extern void* PlayerAddictedHandler;

void atexit_PlayerAddictedHandler()
{
    PlayerAddictedHandler = &BSTEventSink_PlayerAddicted_Event_vftable;
}
}   // namespace ns_atexit_PlayerAddictedHandler

// @f4 0x142bdcac0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_QuestStatus_Event_vftable;
extern void* QuestStatusHandler;

void atexit_QuestStatusHandler()
{
    QuestStatusHandler = &BSTEventSink_QuestStatus_Event_vftable;
}

// @f4 0x142bdcad0
namespace ns_atexit_RicochetHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_RicochetHit_Event_vftable;
extern void* RicochetHandler;

void atexit_RicochetHandler()
{
    RicochetHandler = &BSTEventSink_RicochetHit_Event_vftable;
}
}   // namespace ns_atexit_RicochetHandler

// @f4 0x142bdcae0
namespace ns_atexit_SandmanKillMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_SandmanKill_Event_vftable;
extern void* SandmanKillMiscHandler;

void atexit_SandmanKillMiscHandler()
{
    SandmanKillMiscHandler = &BSTEventSink_SandmanKill_Event_vftable;
}
}   // namespace ns_atexit_SandmanKillMiscHandler

// @f4 0x142bdcaf0
namespace ns_atexit_SpeechChallengeSucceededMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_SpeechChallengeSucceeded_Event_vftable;
extern void* SpeechChallengeSucceededMiscHandler;

void atexit_SpeechChallengeSucceededMiscHandler()
{
    SpeechChallengeSucceededMiscHandler = &BSTEventSink_SpeechChallengeSucceeded_Event_vftable;
}
}   // namespace ns_atexit_SpeechChallengeSucceededMiscHandler

// @f4 0x142bdcb00
namespace ns_atexit_TerminalsHackedMiscHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_TerminalHacked_Event_vftable;
extern void* TerminalsHackedMiscHandler;

void atexit_TerminalsHackedMiscHandler()
{
    TerminalsHackedMiscHandler = &BSTEventSink_TerminalHacked_Event_vftable;
}
}   // namespace ns_atexit_TerminalsHackedMiscHandler

// @f4 0x142bdcb10
namespace ns_atexit_TrespassHandler {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_Trespass_Event_vftable;
extern void* TrespassHandler;

void atexit_TrespassHandler()
{
    TrespassHandler = &BSTEventSink_Trespass_Event_vftable;
}
}   // namespace ns_atexit_TrespassHandler
