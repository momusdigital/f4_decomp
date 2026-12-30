#include "Actor.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "types/FACTION_CRIME_DATA.h"
#include "types/TESFaction.h"
#include "types/BGSLocation.h"
#include "types/BGSStoryEventManager.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
enum INTERACTION_EXIT { INTERACTION_EXIT_2 = 2 };
extern void Actor_SetCommandState(Actor *, bool abFlag, bool abWorkShopCommandMode);
extern void AIProcess_SetArrested(AIProcess *, bool);
extern bool Actor_IsOnMount(const Actor *);
extern bool Actor_Dismount(Actor *, INTERACTION_EXIT);
extern void Actor_StopInteractingQuick(Actor *, bool abInstant, bool abMoveActor, bool abUpdate3d);
extern void Actor_StopSneaking(Actor *);

class ProcessLists {
  public:
    void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm);
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct PrisonGuardOwner {
    char dialogueState[0x14];
    RefHandle hRef;
};
extern PrisonGuardOwner *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class PlayerCharacter : public Actor {
  public:
    char playerState[0xa28 - 0x490];
    // The previous faction is read after clearing the arrest even when the result is unused.
    TESFaction *volatile pCurrentPrisonFaction;
    unsigned iJailSentence;
    char prisonData[0xb1c - 0xa34];
    ActorHandle hActorDoingPlayerCommand;
    char commandState[0xcf8 - 0xb20];
    class Crime *pResistArrestCrime;
    char playerData[0xdfc - 0xd00];
    bool bInsideMemoryHUDMode : 1; // 0xdfc
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1; // 0xdfd
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1; // 0xdfe
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1; // 0xdff
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1; // 0xe00
    bool bGoToJailQueued : 1;
    void ClearPrison();
    bool HasActorFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    // The inherited crime query dispatches through virtual slot 217.
    unsigned GetCrimeGoldValue(const TESFaction *faction) {
        struct ActorMethods {
            void *precedingMethods[217];
            unsigned (*GetCrimeGoldValue)(PlayerCharacter *, const TESFaction *);
        };
        return (*reinterpret_cast<ActorMethods **>(this))->GetCrimeGoldValue(this, faction);
    }

    virtual void GoToPrison(TESFaction *apFaction, bool abRemoveItems, bool abRealJail);
};


class DoorTeleportData {
  public:
    TESObjectCELL *pTransitionCell;
    RefHandle hLinkedDoor;
};
extern void ExtraDataList_RemoveTrespassPackage(ExtraDataList *);
extern void MagicTarget_DispelAllSpells(MagicTarget *, bool);
extern BGSLocation *TESObjectREFR_GetCurrentLocation(const TESObjectREFR *);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *, unsigned, const void *);
extern unsigned BGSJailEvent_uiIndex, iCrimeDaysInPrisonMod_uValue_str;
extern int iCrimeMaxNumberofDaysinJail_uValue_str;
extern PlayerCharacter *pPlayer_2;
class JailStoryEvent {
  public:
    RefHandle hGuard;
    TESFaction *faction;
    BGSLocation *location;
    unsigned bounty;
};
// The event constructor takes the resolved guard and bounty before the faction and location.
extern JailStoryEvent *BGSJailEvent_ctor(JailStoryEvent *, TESObjectREFR *, unsigned, TESFaction *,
                                     BGSLocation *);
namespace Jailing {
struct Event {};
} // namespace Jailing
extern BSTEventSource<Jailing::Event> &Jailing_QEventSource();
extern void BSTEventSource_Jailing_Event_Notify(BSTEventSource<Jailing::Event> *, const Jailing::Event &);

struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(spSmartPointerOut->m_uiRefCount) >> 11) != index) {
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
}

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (static_cast<unsigned>(spSmartPointerOut->m_uiRefCount) >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else
        spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
}

// src: PC_PDB_2019 0x140eb4f80
void PlayerCharacter::GoToPrison(TESFaction *apFaction, bool abRemoveItems, bool abRealJail) {
    if (!apFaction)
        return;

    // Command state changes after the temporary handle reference is released.
    Actor *commanded;
    {
        NiPointer<Actor> actor;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActorDoingPlayerCommand, actor);
        commanded = actor;
    }
    if (commanded)
        Actor_SetCommandState(commanded, false, false);

    bAttemptedYieldInCurrentCombat = false;
    pResistArrestCrime = 0;
    AIProcess_SetArrested(pCurrentProcess, false);
    (void)pCurrentPrisonFaction;
    bEscaping = false;
    if (Actor_IsOnMount(this))
        Actor_Dismount(this, INTERACTION_EXIT_2);
    Actor_StopInteractingQuick(this, true, true, true);
    BSTSingletonSDMBase_pinstanceS_ProcessLists->StopCombatandAlarmonActor(pPlayer_2, false);

    pCurrentPrisonFaction = apFaction;
    const bool removeTrespassPackage = HasActorFlag(12);
    bShowQuestItemsInInventory = true;
    if (removeTrespassPackage)
        ExtraDataList_RemoveTrespassPackage(spExtraList.pPtr);
    MagicTarget_DispelAllSpells(this, true);

    TESObjectREFR *prison = pCurrentPrisonFaction->CrimeData.pFactionJailMarker;
    BGSLocation *location = 0;
    if (prison)
        location = TESObjectREFR_GetCurrentLocation(prison);
    JailStoryEvent jailevent;
    {
        NiPointer<TESObjectREFR> guard;
        RefHandle speaker = BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hRef;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(speaker, guard);
        unsigned bounty = GetCrimeGoldValue(apFaction);
        TESObjectREFR *speakerRef = guard;
        BGSJailEvent_ctor(&jailevent, speakerRef, bounty, pCurrentPrisonFaction, location);
    }
    BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSJailEvent_uiIndex, &jailevent);
    Jailing::Event event;
    BSTEventSource_Jailing_Event_Notify(&Jailing_QEventSource(), event);

    if (prison) {
        RefHandle destination = TESObjectREFR_GetTeleport(prison)->hLinkedDoor;
        NiPointer<TESObjectREFR> spinsideprison;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(destination, spinsideprison);
        TESObjectREFR *inside = spinsideprison;
        if (inside) {
            Actor_StopSneaking(this);
            const unsigned divisor = iCrimeDaysInPrisonMod_uValue_str;
            const int days = static_cast<int>(GetCrimeGoldValue(apFaction) / divisor);
            const int sentence = days > iCrimeMaxNumberofDaysinJail_uValue_str ? iCrimeMaxNumberofDaysinJail_uValue_str : days < 1 ? 1 : days;
            iJailSentence = static_cast<unsigned>(sentence) < 1 ? 1 : sentence;
            bGoToJailQueued = true;
        }
    }

    bTransporting = false;
    if (!abRealJail)
        ClearPrison();
}
