// Functions of game/script/eventhandlers/BGSGameScriptBasicEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include <functional>
#include <stdint.h>
#include "BSScrapArray.h"
#include <utility>
#include "Setting.h"
#include <string.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <cstdint>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/SavedContext.h"
#include "shared/ScriptArrayCallbackFunction.h"
#include "shared/ThreadScrapAllocatorCopy.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "shared/FixedString.h"
#include "Actor.h"
#include "types/TESDeathEvent.h"
#include "types/TESLoadGameEvent.h"
#include "types/BGSStoryEvent.h"
#include "types/CombatGroup.h"
#include "types/BGSWorldLocation.h"
#include "types/TESFurnitureEvent.h"
#include "types/TESOpenCloseEvent.h"
#include "types/TESTriggerEnterEvent.h"
#include "types/TESTriggerLeaveEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x141457220  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSGameScriptBasicEventHandler_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141457240  bsmain/BSModelDB.h:365
namespace ns_BGSGameScriptBasicEventHandler_lambda_3763db3e_operator_call {
extern char BSTSmartPointerPrivate_IfHelperDummy;

struct Node { void* ptr; };

struct Ptr
{
    void* ptr;
    char* Bool() const { return ptr ? &BSTSmartPointerPrivate_IfHelperDummy : 0; }
    bool operator!() const { return ptr == 0; }
};

struct Holder
{
    Ptr* first;      // 0x00
    Ptr** second;    // 0x08

    bool BGSGameScriptBasicEventHandler_lambda_3763db3e_operator_call(Ptr* other);
};

bool Holder::BGSGameScriptBasicEventHandler_lambda_3763db3e_operator_call(Ptr* arEntry)
{
    char* a = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!first->ptr) a = 0;
    char* b = &BSTSmartPointerPrivate_IfHelperDummy;
    if (!arEntry->ptr) b = 0;
    if (b == a)
        *second = arEntry;
    return *second == 0;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_3763db3e_operator_call

// @f4 0x141457280  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSGameScriptBasicEventHandler_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141457290  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptBasicEventHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptBasicEventHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_3917b636_operator_call

// @f4 0x1414572e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptBasicEventHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_4b841932_operator_call

// @f4 0x141457330  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptBasicEventHandler_lambda_80556829_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x141457360  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptBasicEventHandler_lambda_80556829_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1414573c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:122
namespace ns_GameScript_BasicEventHandler_ctor {
// src: GameScript::BasicEventHandler base classes from RTTI.
// GameVM and handler member names follow the public CommonLibF4 GameScript layout.
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }

enum BSEventNotifyControl { kContinue, kStop };

namespace GameScript {
    class BasicEventHandler;
    struct FragmentSystem { uint8_t data[1]; };
    struct HandlePolicy { uint8_t data[0xa8]; };
    struct ObjectBindPolicy { uint8_t data[0xe0]; };
}

extern GameScript::BasicEventHandler* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;
template<class T, class Buffer> struct BSTSDMTraits { typedef T value_type; };
template<class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::value_type> {};
template<class T, template<class> class Buffer = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer<T> > > {
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BasicEventHandler = static_cast<T*>(this); }
};

namespace BSScript {
    class IVirtualMachine {
    public:
        virtual ~IVirtualMachine();
        long refCount;
    };
}

template<class T>
struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

class GameVM {
public:
    uint8_t beforeImpl[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> impl;
    uint8_t beforePolicies[0x1e0 - 0xb8];
    GameScript::HandlePolicy handlePolicy;
    GameScript::ObjectBindPolicy objectBindPolicy;
    GameScript::FragmentSystem fragmentSystem;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {
class BasicEventHandler :
    public BSTSingletonSDM<BasicEventHandler>,
    public BSTEventSink<BGSLocationLoadedEvent>,
    public BSTEventSink<BGSOnPlayerCompanionDismiss>,
    public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    public BSTEventSink<BGSOnPlayerFallLongDistances>,
    public BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    public BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    public BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    public BSTEventSink<BGSOnPlayerModRobotEvent>,
    public BSTEventSink<BGSOnPlayerSwimmingEvent>,
    public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    public BSTEventSink<BGSOnSpeechChallengeAvailable>,
    public BSTEventSink<PlayerDifficultySettingChanged::Event>,
    public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    public BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    public BSTEventSink<TESActivateEvent>,
    public BSTEventSink<TESActorLocationChangeEvent>,
    public BSTEventSink<TESBookReadEvent>,
    public BSTEventSink<TESCellAttachDetachEvent>,
    public BSTEventSink<TESCellFullyLoadedEvent>,
    public BSTEventSink<TESCombatEvent>,
    public BSTEventSink<TESCommandModeCompleteCommandEvent>,
    public BSTEventSink<TESCommandModeEnterEvent>,
    public BSTEventSink<TESCommandModeExitEvent>,
    public BSTEventSink<TESCommandModeGiveCommandEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTEventSink<TESDeferredKillEvent>,
    public BSTEventSink<TESDestructionStageChangedEvent>,
    public BSTEventSink<TESEnterBleedoutEvent>,
    public BSTEventSink<TESEnterSneakingEvent>,
    public BSTEventSink<TESEscortWaitStartEvent>,
    public BSTEventSink<TESEscortWaitStopEvent>,
    public BSTEventSink<TESExitFurnitureEvent>,
    public BSTEventSink<TESFurnitureEvent>,
    public BSTEventSink<TESGrabReleaseEvent>,
    public BSTEventSink<TESConsciousnessEvent>,
    public BSTEventSink<TESLimbCrippleEvent>,
    public BSTEventSink<TESLoadGameEvent>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<TESLockChangedEvent>,
    public BSTEventSink<TESObjectLoadedEvent>,
    public BSTEventSink<TESObjectREFRTranslationEvent>,
    public BSTEventSink<TESOnPCDialogueTargetEvent>,
    public BSTEventSink<TESOpenCloseEvent>,
    public BSTEventSink<TESPickpocketFailedEvent>,
    public BSTEventSink<TESQuestInitEvent>,
    public BSTEventSink<TESResetEvent>,
    public BSTEventSink<TESSellEvent>,
    public BSTEventSink<TESSpellCastEvent>,
    public BSTEventSink<TESSwitchRaceCompleteEvent>,
    public BSTEventSink<TESTrapHitEvent>,
    public BSTEventSink<TESTriggerEnterEvent>,
    public BSTEventSink<TESTriggerLeaveEvent>,
    public BSTEventSink<Workshop::ItemDestroyedEvent>,
    public BSTEventSink<Workshop::ItemMovedEvent>,
    public BSTEventSink<Workshop::ItemPlacedEvent>,
    public BSTEventSink<Workshop::ItemRepairedEvent>,
    public BSTEventSink<Workshop::ItemGrabbedEvent>,
    public BSTEventSink<Workshop::PowerOffEvent>,
    public BSTEventSink<Workshop::PowerOnEvent>,
    public BSTEventSink<WorkshopNPCTransferEvent>,
    public BSTEventSink<Workshop::WorkshopModeEvent>
{
public:
    BasicEventHandler(GameVM& owner);
    virtual ~BasicEventHandler();
    virtual BSEventNotifyControl ProcessEvent(const BGSLocationLoadedEvent&, BSTEventSource<BGSLocationLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCompanionDismiss&, BSTEventSource<BGSOnPlayerCompanionDismiss>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerEnterVertibirdEvent&, BSTEventSource<BGSOnPlayerEnterVertibirdEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFallLongDistances&, BSTEventSource<BGSOnPlayerFallLongDistances>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerFireWeaponEvent&, BSTEventSource<BGSOnPlayerFireWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerHealTeammateEvent&, BSTEventSource<BGSOnPlayerHealTeammateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModArmorWeaponEvent&, BSTEventSource<BGSOnPlayerModArmorWeaponEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerCreateRobotEvent&, BSTEventSource<BGSOnPlayerCreateRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerModRobotEvent&, BSTEventSource<BGSOnPlayerModRobotEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerSwimmingEvent&, BSTEventSource<BGSOnPlayerSwimmingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnPlayerUseWorkBenchEvent&, BSTEventSource<BGSOnPlayerUseWorkBenchEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const BGSOnSpeechChallengeAvailable&, BSTEventSource<BGSOnSpeechChallengeAvailable>*);
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event&, BSTEventSource<PlayerDifficultySettingChanged::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const RadioManager::PipboyTransmitterDetectionEvent&, BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent&, BSTEventSource<TESActiveEffectApplyRemoveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActivateEvent&, BSTEventSource<TESActivateEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESActorLocationChangeEvent&, BSTEventSource<TESActorLocationChangeEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESBookReadEvent&, BSTEventSource<TESBookReadEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellAttachDetachEvent&, BSTEventSource<TESCellAttachDetachEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCellFullyLoadedEvent&, BSTEventSource<TESCellFullyLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCombatEvent&, BSTEventSource<TESCombatEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeCompleteCommandEvent&, BSTEventSource<TESCommandModeCompleteCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeEnterEvent&, BSTEventSource<TESCommandModeEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeExitEvent&, BSTEventSource<TESCommandModeExitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESCommandModeGiveCommandEvent&, BSTEventSource<TESCommandModeGiveCommandEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeathEvent&, BSTEventSource<TESDeathEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDeferredKillEvent&, BSTEventSource<TESDeferredKillEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESDestructionStageChangedEvent&, BSTEventSource<TESDestructionStageChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterBleedoutEvent&, BSTEventSource<TESEnterBleedoutEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEnterSneakingEvent&, BSTEventSource<TESEnterSneakingEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStartEvent&, BSTEventSource<TESEscortWaitStartEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESEscortWaitStopEvent&, BSTEventSource<TESEscortWaitStopEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESExitFurnitureEvent&, BSTEventSource<TESExitFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESFurnitureEvent&, BSTEventSource<TESFurnitureEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESGrabReleaseEvent&, BSTEventSource<TESGrabReleaseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESConsciousnessEvent&, BSTEventSource<TESConsciousnessEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLimbCrippleEvent&, BSTEventSource<TESLimbCrippleEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLoadGameEvent&, BSTEventSource<TESLoadGameEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLocationClearedEvent&, BSTEventSource<TESLocationClearedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESLockChangedEvent&, BSTEventSource<TESLockChangedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectLoadedEvent&, BSTEventSource<TESObjectLoadedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESObjectREFRTranslationEvent&, BSTEventSource<TESObjectREFRTranslationEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOnPCDialogueTargetEvent&, BSTEventSource<TESOnPCDialogueTargetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESOpenCloseEvent&, BSTEventSource<TESOpenCloseEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESPickpocketFailedEvent&, BSTEventSource<TESPickpocketFailedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESQuestInitEvent&, BSTEventSource<TESQuestInitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESResetEvent&, BSTEventSource<TESResetEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSellEvent&, BSTEventSource<TESSellEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSpellCastEvent&, BSTEventSource<TESSpellCastEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESSwitchRaceCompleteEvent&, BSTEventSource<TESSwitchRaceCompleteEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTrapHitEvent&, BSTEventSource<TESTrapHitEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerEnterEvent&, BSTEventSource<TESTriggerEnterEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent&, BSTEventSource<TESTriggerLeaveEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemDestroyedEvent&, BSTEventSource<Workshop::ItemDestroyedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemMovedEvent&, BSTEventSource<Workshop::ItemMovedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemPlacedEvent&, BSTEventSource<Workshop::ItemPlacedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemRepairedEvent&, BSTEventSource<Workshop::ItemRepairedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::ItemGrabbedEvent&, BSTEventSource<Workshop::ItemGrabbedEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOffEvent&, BSTEventSource<Workshop::PowerOffEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::PowerOnEvent&, BSTEventSource<Workshop::PowerOnEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const WorkshopNPCTransferEvent&, BSTEventSource<WorkshopNPCTransferEvent>*);
    virtual BSEventNotifyControl ProcessEvent(const Workshop::WorkshopModeEvent&, BSTEventSource<Workshop::WorkshopModeEvent>*);

    GameVM* gameVM;
    FragmentSystem* fragmentSystem;
    HandlePolicy* handlePolicy;
    ObjectBindPolicy* objectBindPolicy;
    BSTSmartPointer<BSScript::IVirtualMachine> vm;
};

static_assert(sizeof(BasicEventHandler) == 0x220, "event handler layout");

BasicEventHandler::BasicEventHandler(GameVM& apGameVM) :
    gameVM(&apGameVM),
    fragmentSystem(&apGameVM.fragmentSystem),
    handlePolicy(&apGameVM.handlePolicy),
    objectBindPolicy(&apGameVM.objectBindPolicy),
    vm()
{
    BSScript::IVirtualMachine* implementation = BSTSingletonSDMBase_pinstanceS_GameVM->impl.ptr;
    if (implementation) {
        _InterlockedIncrement(&implementation->refCount);
        vm.ptr = implementation;
    }
}
}
}   // namespace ns_GameScript_BasicEventHandler_ctor

// @f4 0x141457780  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:128
namespace ns_GameScript_BasicEventHandler_dtor {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    volatile long referenceCount;
};

extern const void* const GameScript_BasicEventHandler_vftable_BGSLocationLoadedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerCompanionDismiss[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerEnterVertibirdEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerFallLongDistances[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerFireWeaponEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerHealTeammateEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerModArmorWeaponEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerCreateRobotEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerModRobotEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerSwimmingEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnPlayerUseWorkBenchEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_BGSOnSpeechChallengeAvailable[];
extern const void* const GameScript_BasicEventHandler_vftable_PlayerDifficultySettingChanged[];
extern const void* const GameScript_BasicEventHandler_vftable_RadioManager[];
extern const void* const GameScript_BasicEventHandler_vftable_TESActiveEffectApplyRemoveEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESActivateEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESActorLocationChangeEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESBookReadEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCellAttachDetachEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCellFullyLoadedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCombatEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCommandModeCompleteCommandEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCommandModeEnterEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCommandModeExitEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESCommandModeGiveCommandEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESDeathEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESDeferredKillEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESDestructionStageChangedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESEnterBleedoutEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESEnterSneakingEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESEscortWaitStartEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESEscortWaitStopEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESExitFurnitureEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESFurnitureEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESGrabReleaseEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESConsciousnessEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESLimbCrippleEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESLoadGameEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESLocationClearedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESLockChangedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESObjectLoadedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESObjectREFRTranslationEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESOnPCDialogueTargetEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESOpenCloseEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESPickpocketFailedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESQuestInitEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESResetEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESSellEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESSpellCastEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESSwitchRaceCompleteEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESTrapHitEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESTriggerEnterEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_TESTriggerLeaveEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_ItemDestroyedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_ItemMovedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_ItemPlacedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_ItemRepairedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_ItemGrabbedEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_PowerOffEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_PowerOnEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_WorkshopNPCTransferEvent[];
extern const void* const GameScript_BasicEventHandler_vftable_WorkshopModeEvent[];
extern const void* const BSTEventSink_Workshop_WorkshopModeEvent_vftable[];
extern const void* const BSTEventSink_WorkshopNPCTransferEvent_vftable[];
extern const void* const BSTEventSink_Workshop_PowerOnEvent_vftable[];
extern const void* const BSTEventSink_Workshop_PowerOffEvent_vftable[];
extern const void* const BSTEventSink_Workshop_ItemGrabbedEvent_vftable[];
extern const void* const BSTEventSink_Workshop_ItemRepairedEvent_vftable[];
extern const void* const BSTEventSink_Workshop_ItemPlacedEvent_vftable[];
extern const void* const BSTEventSink_Workshop_ItemMovedEvent_vftable[];
extern const void* const BSTEventSink_Workshop_ItemDestroyedEvent_vftable[];
extern const void* const BSTEventSink_TESTriggerLeaveEvent_vftable[];
extern const void* const BSTEventSink_TESTriggerEnterEvent_vftable[];
extern const void* const BSTEventSink_TESTrapHitEvent_vftable[];
extern const void* const BSTEventSink_TESSwitchRaceCompleteEvent_vftable[];
extern const void* const BSTEventSink_TESSpellCastEvent_vftable[];
extern const void* const BSTEventSink_TESSellEvent_vftable[];
extern const void* const BSTEventSink_TESResetEvent_vftable[];
extern const void* const BSTEventSink_TESQuestInitEvent_vftable[];
extern const void* const BSTEventSink_TESPickpocketFailedEvent_vftable[];
extern const void* const BSTEventSink_TESOpenCloseEvent_vftable[];
extern const void* const BSTEventSink_TESOnPCDialogueTargetEvent_vftable[];
extern const void* const BSTEventSink_TESObjectREFRTranslationEvent_vftable[];
extern const void* const BSTEventSink_TESObjectLoadedEvent_vftable[];
extern const void* const BSTEventSink_TESLockChangedEvent_vftable[];
extern const void* const BSTEventSink_TESLocationClearedEvent_vftable[];
extern const void* const BSTEventSink_TESLoadGameEvent_vftable[];
extern const void* const BSTEventSink_TESLimbCrippleEvent_vftable[];
extern const void* const BSTEventSink_TESConsciousnessEvent_vftable[];
extern const void* const BSTEventSink_TESGrabReleaseEvent_vftable[];
extern const void* const BSTEventSink_TESFurnitureEvent_vftable[];
extern const void* const BSTEventSink_TESExitFurnitureEvent_vftable[];
extern const void* const BSTEventSink_TESEscortWaitStopEvent_vftable[];
extern const void* const BSTEventSink_TESEscortWaitStartEvent_vftable[];
extern const void* const BSTEventSink_TESEnterSneakingEvent_vftable[];
extern const void* const BSTEventSink_TESEnterBleedoutEvent_vftable[];
extern const void* const BSTEventSink_TESDestructionStageChangedEvent_vftable[];
extern const void* const BSTEventSink_TESDeferredKillEvent_vftable[];
extern const void* const BSTEventSink_TESDeathEvent_vftable[];
extern const void* const BSTEventSink_TESCommandModeGiveCommandEvent_vftable[];
extern const void* const BSTEventSink_TESCommandModeExitEvent_vftable[];
extern const void* const BSTEventSink_TESCommandModeEnterEvent_vftable[];
extern const void* const BSTEventSink_TESCommandModeCompleteCommandEvent_vftable[];
extern const void* const BSTEventSink_TESCombatEvent_vftable[];
extern const void* const BSTEventSink_TESCellFullyLoadedEvent_vftable[];
extern const void* const BSTEventSink_TESCellAttachDetachEvent_vftable[];
extern const void* const BSTEventSink_TESBookReadEvent_vftable[];
extern const void* const BSTEventSink_TESActorLocationChangeEvent_vftable[];
extern const void* const BSTEventSink_TESActivateEvent_vftable[];
extern const void* const BSTEventSink_TESActiveEffectApplyRemoveEvent_vftable[];
extern const void* const BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent_vftable[];
extern const void* const BSTEventSink_PlayerDifficultySettingChanged_Event_vftable[];
extern const void* const BSTEventSink_BGSOnSpeechChallengeAvailable_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerUseWorkBenchEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerSwimmingEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerModRobotEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerCreateRobotEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerModArmorWeaponEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerHealTeammateEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerFireWeaponEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerFallLongDistances_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerEnterVertibirdEvent_vftable[];
extern const void* const BSTEventSink_BGSOnPlayerCompanionDismiss_vftable[];
extern const void* const BSTEventSink_BGSLocationLoadedEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BasicEventHandler;

// src: RTTI GameScript::BasicEventHandler; resets event interfaces and releases the owned reference.
void DestroyBasicEventHandler(void* object) {
    auto vtables = static_cast<const void* const**>(object);
    vtables[0] = GameScript_BasicEventHandler_vftable_BGSLocationLoadedEvent;
    vtables[1] = GameScript_BasicEventHandler_vftable_BGSOnPlayerCompanionDismiss;
    vtables[2] = GameScript_BasicEventHandler_vftable_BGSOnPlayerEnterVertibirdEvent;
    vtables[3] = GameScript_BasicEventHandler_vftable_BGSOnPlayerFallLongDistances;
    vtables[4] = GameScript_BasicEventHandler_vftable_BGSOnPlayerFireWeaponEvent;
    vtables[5] = GameScript_BasicEventHandler_vftable_BGSOnPlayerHealTeammateEvent;
    vtables[6] = GameScript_BasicEventHandler_vftable_BGSOnPlayerModArmorWeaponEvent;
    vtables[7] = GameScript_BasicEventHandler_vftable_BGSOnPlayerCreateRobotEvent;
    vtables[8] = GameScript_BasicEventHandler_vftable_BGSOnPlayerModRobotEvent;
    vtables[9] = GameScript_BasicEventHandler_vftable_BGSOnPlayerSwimmingEvent;
    vtables[10] = GameScript_BasicEventHandler_vftable_BGSOnPlayerUseWorkBenchEvent;
    vtables[11] = GameScript_BasicEventHandler_vftable_BGSOnSpeechChallengeAvailable;
    vtables[12] = GameScript_BasicEventHandler_vftable_PlayerDifficultySettingChanged;
    vtables[13] = GameScript_BasicEventHandler_vftable_RadioManager;
    vtables[14] = GameScript_BasicEventHandler_vftable_TESActiveEffectApplyRemoveEvent;
    vtables[15] = GameScript_BasicEventHandler_vftable_TESActivateEvent;
    vtables[16] = GameScript_BasicEventHandler_vftable_TESActorLocationChangeEvent;
    vtables[17] = GameScript_BasicEventHandler_vftable_TESBookReadEvent;
    vtables[18] = GameScript_BasicEventHandler_vftable_TESCellAttachDetachEvent;
    vtables[19] = GameScript_BasicEventHandler_vftable_TESCellFullyLoadedEvent;
    vtables[20] = GameScript_BasicEventHandler_vftable_TESCombatEvent;
    vtables[21] = GameScript_BasicEventHandler_vftable_TESCommandModeCompleteCommandEvent;
    vtables[22] = GameScript_BasicEventHandler_vftable_TESCommandModeEnterEvent;
    vtables[23] = GameScript_BasicEventHandler_vftable_TESCommandModeExitEvent;
    vtables[24] = GameScript_BasicEventHandler_vftable_TESCommandModeGiveCommandEvent;
    vtables[25] = GameScript_BasicEventHandler_vftable_TESDeathEvent;
    vtables[26] = GameScript_BasicEventHandler_vftable_TESDeferredKillEvent;
    vtables[27] = GameScript_BasicEventHandler_vftable_TESDestructionStageChangedEvent;
    vtables[28] = GameScript_BasicEventHandler_vftable_TESEnterBleedoutEvent;
    vtables[29] = GameScript_BasicEventHandler_vftable_TESEnterSneakingEvent;
    vtables[30] = GameScript_BasicEventHandler_vftable_TESEscortWaitStartEvent;
    vtables[31] = GameScript_BasicEventHandler_vftable_TESEscortWaitStopEvent;
    vtables[32] = GameScript_BasicEventHandler_vftable_TESExitFurnitureEvent;
    vtables[33] = GameScript_BasicEventHandler_vftable_TESFurnitureEvent;
    vtables[34] = GameScript_BasicEventHandler_vftable_TESGrabReleaseEvent;
    vtables[35] = GameScript_BasicEventHandler_vftable_TESConsciousnessEvent;
    vtables[36] = GameScript_BasicEventHandler_vftable_TESLimbCrippleEvent;
    vtables[37] = GameScript_BasicEventHandler_vftable_TESLoadGameEvent;
    vtables[38] = GameScript_BasicEventHandler_vftable_TESLocationClearedEvent;
    vtables[39] = GameScript_BasicEventHandler_vftable_TESLockChangedEvent;
    vtables[40] = GameScript_BasicEventHandler_vftable_TESObjectLoadedEvent;
    vtables[41] = GameScript_BasicEventHandler_vftable_TESObjectREFRTranslationEvent;
    vtables[42] = GameScript_BasicEventHandler_vftable_TESOnPCDialogueTargetEvent;
    vtables[43] = GameScript_BasicEventHandler_vftable_TESOpenCloseEvent;
    vtables[44] = GameScript_BasicEventHandler_vftable_TESPickpocketFailedEvent;
    vtables[45] = GameScript_BasicEventHandler_vftable_TESQuestInitEvent;
    vtables[46] = GameScript_BasicEventHandler_vftable_TESResetEvent;
    vtables[47] = GameScript_BasicEventHandler_vftable_TESSellEvent;
    vtables[48] = GameScript_BasicEventHandler_vftable_TESSpellCastEvent;
    vtables[49] = GameScript_BasicEventHandler_vftable_TESSwitchRaceCompleteEvent;
    vtables[50] = GameScript_BasicEventHandler_vftable_TESTrapHitEvent;
    vtables[51] = GameScript_BasicEventHandler_vftable_TESTriggerEnterEvent;
    vtables[52] = GameScript_BasicEventHandler_vftable_TESTriggerLeaveEvent;
    vtables[53] = GameScript_BasicEventHandler_vftable_ItemDestroyedEvent;
    vtables[54] = GameScript_BasicEventHandler_vftable_ItemMovedEvent;
    vtables[55] = GameScript_BasicEventHandler_vftable_ItemPlacedEvent;
    vtables[56] = GameScript_BasicEventHandler_vftable_ItemRepairedEvent;
    vtables[57] = GameScript_BasicEventHandler_vftable_ItemGrabbedEvent;
    vtables[58] = GameScript_BasicEventHandler_vftable_PowerOffEvent;
    vtables[59] = GameScript_BasicEventHandler_vftable_PowerOnEvent;
    vtables[60] = GameScript_BasicEventHandler_vftable_WorkshopNPCTransferEvent;
    vtables[61] = GameScript_BasicEventHandler_vftable_WorkshopModeEvent;
    auto ref = *reinterpret_cast<IVirtualMachine**>(static_cast<unsigned char*>(object) + 0x218);
    if (ref && _InterlockedDecrement(&ref->referenceCount) == 0) {
        delete ref;
    }
    vtables[61] = BSTEventSink_Workshop_WorkshopModeEvent_vftable;
    vtables[60] = BSTEventSink_WorkshopNPCTransferEvent_vftable;
    vtables[59] = BSTEventSink_Workshop_PowerOnEvent_vftable;
    vtables[58] = BSTEventSink_Workshop_PowerOffEvent_vftable;
    vtables[57] = BSTEventSink_Workshop_ItemGrabbedEvent_vftable;
    vtables[56] = BSTEventSink_Workshop_ItemRepairedEvent_vftable;
    vtables[55] = BSTEventSink_Workshop_ItemPlacedEvent_vftable;
    vtables[54] = BSTEventSink_Workshop_ItemMovedEvent_vftable;
    vtables[53] = BSTEventSink_Workshop_ItemDestroyedEvent_vftable;
    vtables[52] = BSTEventSink_TESTriggerLeaveEvent_vftable;
    vtables[51] = BSTEventSink_TESTriggerEnterEvent_vftable;
    vtables[50] = BSTEventSink_TESTrapHitEvent_vftable;
    vtables[49] = BSTEventSink_TESSwitchRaceCompleteEvent_vftable;
    vtables[48] = BSTEventSink_TESSpellCastEvent_vftable;
    vtables[47] = BSTEventSink_TESSellEvent_vftable;
    vtables[46] = BSTEventSink_TESResetEvent_vftable;
    vtables[45] = BSTEventSink_TESQuestInitEvent_vftable;
    vtables[44] = BSTEventSink_TESPickpocketFailedEvent_vftable;
    vtables[43] = BSTEventSink_TESOpenCloseEvent_vftable;
    vtables[42] = BSTEventSink_TESOnPCDialogueTargetEvent_vftable;
    vtables[41] = BSTEventSink_TESObjectREFRTranslationEvent_vftable;
    vtables[40] = BSTEventSink_TESObjectLoadedEvent_vftable;
    vtables[39] = BSTEventSink_TESLockChangedEvent_vftable;
    vtables[38] = BSTEventSink_TESLocationClearedEvent_vftable;
    vtables[37] = BSTEventSink_TESLoadGameEvent_vftable;
    vtables[36] = BSTEventSink_TESLimbCrippleEvent_vftable;
    vtables[35] = BSTEventSink_TESConsciousnessEvent_vftable;
    vtables[34] = BSTEventSink_TESGrabReleaseEvent_vftable;
    vtables[33] = BSTEventSink_TESFurnitureEvent_vftable;
    vtables[32] = BSTEventSink_TESExitFurnitureEvent_vftable;
    vtables[31] = BSTEventSink_TESEscortWaitStopEvent_vftable;
    vtables[30] = BSTEventSink_TESEscortWaitStartEvent_vftable;
    vtables[29] = BSTEventSink_TESEnterSneakingEvent_vftable;
    vtables[28] = BSTEventSink_TESEnterBleedoutEvent_vftable;
    vtables[27] = BSTEventSink_TESDestructionStageChangedEvent_vftable;
    vtables[26] = BSTEventSink_TESDeferredKillEvent_vftable;
    vtables[25] = BSTEventSink_TESDeathEvent_vftable;
    vtables[24] = BSTEventSink_TESCommandModeGiveCommandEvent_vftable;
    vtables[23] = BSTEventSink_TESCommandModeExitEvent_vftable;
    vtables[22] = BSTEventSink_TESCommandModeEnterEvent_vftable;
    vtables[21] = BSTEventSink_TESCommandModeCompleteCommandEvent_vftable;
    vtables[20] = BSTEventSink_TESCombatEvent_vftable;
    vtables[19] = BSTEventSink_TESCellFullyLoadedEvent_vftable;
    vtables[18] = BSTEventSink_TESCellAttachDetachEvent_vftable;
    vtables[17] = BSTEventSink_TESBookReadEvent_vftable;
    vtables[16] = BSTEventSink_TESActorLocationChangeEvent_vftable;
    vtables[15] = BSTEventSink_TESActivateEvent_vftable;
    vtables[14] = BSTEventSink_TESActiveEffectApplyRemoveEvent_vftable;
    vtables[13] = BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent_vftable;
    vtables[12] = BSTEventSink_PlayerDifficultySettingChanged_Event_vftable;
    vtables[11] = BSTEventSink_BGSOnSpeechChallengeAvailable_vftable;
    vtables[10] = BSTEventSink_BGSOnPlayerUseWorkBenchEvent_vftable;
    vtables[9] = BSTEventSink_BGSOnPlayerSwimmingEvent_vftable;
    vtables[8] = BSTEventSink_BGSOnPlayerModRobotEvent_vftable;
    vtables[7] = BSTEventSink_BGSOnPlayerCreateRobotEvent_vftable;
    vtables[6] = BSTEventSink_BGSOnPlayerModArmorWeaponEvent_vftable;
    vtables[5] = BSTEventSink_BGSOnPlayerHealTeammateEvent_vftable;
    vtables[4] = BSTEventSink_BGSOnPlayerFireWeaponEvent_vftable;
    vtables[3] = BSTEventSink_BGSOnPlayerFallLongDistances_vftable;
    vtables[2] = BSTEventSink_BGSOnPlayerEnterVertibirdEvent_vftable;
    vtables[1] = BSTEventSink_BGSOnPlayerCompanionDismiss_vftable;
    vtables[0] = BSTEventSink_BGSLocationLoadedEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BasicEventHandler = nullptr;
}
}   // namespace ns_GameScript_BasicEventHandler_dtor

// @f4 0x141457e30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:134
namespace ns_GameScript_BasicEventHandler_RegisterForAllGameEvents {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }


namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void RadioManager_RegisterPipboyTransmitterDetectionSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void PlayerDifficultySettingChanged_RegisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void TESObjectREFR_Events_RegisterForActivate(BSTEventSink<TESActivateEvent>* sink);
void TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void TESObjectREFR_Events_RegisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent>* sink);
void TESObjectREFR_Events_RegisterForBookRead(BSTEventSink<TESBookReadEvent>* sink);
void TESObjectREFR_Events_RegisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* sink);
void TESObjectREFR_Events_RegisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForCombat(BSTEventSink<TESCombatEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
void TESObjectREFR_Events_RegisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void TESObjectREFR_Events_RegisterForDeath(BSTEventSink<TESDeathEvent>* sink);
void TESObjectREFR_Events_RegisterForDeferredKill(BSTEventSink<TESDeferredKillEvent>* sink);
void TESObjectREFR_Events_RegisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void TESObjectREFR_Events_RegisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent>* sink);
void TESObjectREFR_Events_RegisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent>* sink);
void TESObjectREFR_Events_RegisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent>* sink);
void TESObjectREFR_Events_RegisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent>* sink);
void TESObjectREFR_Events_RegisterForFurniture(BSTEventSink<TESFurnitureEvent>* sink);
void TESObjectREFR_Events_RegisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent>* sink);
void TESObjectREFR_Events_RegisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent>* sink);
void TESObjectREFR_Events_RegisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent>* sink);
void TESObjectREFR_Events_RegisterForLoadGame(BSTEventSink<TESLoadGameEvent>* sink);
void TESObjectREFR_Events_RegisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* sink);
void TESObjectREFR_Events_RegisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForLockChanged(BSTEventSink<TESLockChangedEvent>* sink);
void TESObjectREFR_Events_RegisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void TESObjectREFR_Events_RegisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent>* sink);
void TESObjectREFR_Events_RegisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent>* sink);
void TESObjectREFR_Events_RegisterForQuestInit(BSTEventSink<TESQuestInitEvent>* sink);
void TESObjectREFR_Events_RegisterForReset(BSTEventSink<TESResetEvent>* sink);
void TESObjectREFR_Events_RegisterForSellEvent(BSTEventSink<TESSellEvent>* sink);
void TESObjectREFR_Events_RegisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
void TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void TESObjectREFR_Events_RegisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void TESObjectREFR_Events_RegisterForTrapHit(BSTEventSink<TESTrapHitEvent>* sink);
void TESObjectREFR_Events_RegisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent>* sink);
void TESObjectREFR_Events_RegisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent>* sink);
void Workshop_RegisterForItemDestroyed(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void Workshop_RegisterForItemMoved(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void Workshop_RegisterForItemPlaced(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void Workshop_RegisterForItemRepaired(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void Workshop_RegisterForItemGrabbed(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void Workshop_RegisterForPowerOff(BSTEventSink<Workshop::PowerOffEvent>* sink);
void Workshop_RegisterForPowerOn(BSTEventSink<Workshop::PowerOnEvent>* sink);
void Workshop_RegisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void TESObjectREFR_Events_RegisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void TESObjectREFR_Events_RegisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent>* sink);

// Registers the script handler with the individual game event sources.
void GameScript_BasicEventHandler_RegisterForAllGameEvents(GameScript::BasicEventHandler* handler)
{
    RadioManager_RegisterPipboyTransmitterDetectionSink(handler); // RadioManager::PipboyTransmitterDetectionEvent
    PlayerDifficultySettingChanged_RegisterSink(handler); // PlayerDifficultySettingChanged::Event
    TESObjectREFR_Events_RegisterForActivate(handler); // TESActivateEvent
    TESObjectREFR_Events_RegisterForActiveEffectApplyRemoveEvent(handler); // TESActiveEffectApplyRemoveEvent
    TESObjectREFR_Events_RegisterForActorLocationChange(handler); // TESActorLocationChangeEvent
    TESObjectREFR_Events_RegisterForBookRead(handler); // TESBookReadEvent
    TESObjectREFR_Events_RegisterForCellAttachDetach(handler); // TESCellAttachDetachEvent
    TESObjectREFR_Events_RegisterForCellFullyLoaded(handler); // TESCellFullyLoadedEvent
    TESObjectREFR_Events_RegisterForCombat(handler); // TESCombatEvent
    TESObjectREFR_Events_RegisterForCommandModeCompleteCommand(handler); // TESCommandModeCompleteCommandEvent
    TESObjectREFR_Events_RegisterForCommandModeEnter(handler); // TESCommandModeEnterEvent
    TESObjectREFR_Events_RegisterForCommandModeExit(handler); // TESCommandModeExitEvent
    TESObjectREFR_Events_RegisterForCommandModeGiveCommand(handler); // TESCommandModeGiveCommandEvent
    TESObjectREFR_Events_RegisterForDeath(handler); // TESDeathEvent
    TESObjectREFR_Events_RegisterForDeferredKill(handler); // TESDeferredKillEvent
    TESObjectREFR_Events_RegisterForDestructionStageChanged(handler); // TESDestructionStageChangedEvent
    TESObjectREFR_Events_RegisterForEnterBleedout(handler); // TESEnterBleedoutEvent
    TESObjectREFR_Events_RegisterForEnterSneaking(handler); // TESEnterSneakingEvent
    TESObjectREFR_Events_RegisterForEscortWaitStart(handler); // TESEscortWaitStartEvent
    TESObjectREFR_Events_RegisterForEscortWaitStop(handler); // TESEscortWaitStopEvent
    TESObjectREFR_Events_RegisterForFurniture(handler); // TESFurnitureEvent
    TESObjectREFR_Events_RegisterForGrabReleaseEvent(handler); // TESGrabReleaseEvent
    TESObjectREFR_Events_RegisterForConsciousnessEvent(handler); // TESConsciousnessEvent
    TESObjectREFR_Events_RegisterForLimbCrippleEvent(handler); // TESLimbCrippleEvent
    TESObjectREFR_Events_RegisterForLoadGame(handler); // TESLoadGameEvent
    TESObjectREFR_Events_RegisterForLocationCleared(handler); // TESLocationClearedEvent
    TESObjectREFR_Events_RegisterForLocationLoaded(handler); // BGSLocationLoadedEvent
    TESObjectREFR_Events_RegisterForLockChanged(handler); // TESLockChangedEvent
    TESObjectREFR_Events_RegisterForObjectLoaded(handler); // TESObjectLoadedEvent
    TESObjectREFR_Events_RegisterForOnPCDialogueTarget(handler); // TESOnPCDialogueTargetEvent
    TESObjectREFR_Events_RegisterForOnPlayerCompanionDismiss(handler); // BGSOnPlayerCompanionDismiss
    TESObjectREFR_Events_RegisterForOnPlayerCreateRobot(handler); // BGSOnPlayerCreateRobotEvent
    TESObjectREFR_Events_RegisterForOnPlayerEnterVertibird(handler); // BGSOnPlayerEnterVertibirdEvent
    TESObjectREFR_Events_RegisterForOnPlayerFallLongDistance(handler); // BGSOnPlayerFallLongDistances
    TESObjectREFR_Events_RegisterForOnPlayerFireWeapon(handler); // BGSOnPlayerFireWeaponEvent
    TESObjectREFR_Events_RegisterForOnPlayerHealTeammate(handler); // BGSOnPlayerHealTeammateEvent
    TESObjectREFR_Events_RegisterForOnPlayerModArmorWeapon(handler); // BGSOnPlayerModArmorWeaponEvent
    TESObjectREFR_Events_RegisterForOnPlayerModRobot(handler); // BGSOnPlayerModRobotEvent
    TESObjectREFR_Events_RegisterForOnPlayerSwimming(handler); // BGSOnPlayerSwimmingEvent
    TESObjectREFR_Events_RegisterForOnPlayerUseWorkBench(handler); // BGSOnPlayerUseWorkBenchEvent
    TESObjectREFR_Events_RegisterForOnSpeechChallengeAvailable(handler); // BGSOnSpeechChallengeAvailable
    TESObjectREFR_Events_RegisterForOpenCloseEvent(handler); // TESOpenCloseEvent
    TESObjectREFR_Events_RegisterForPickpocketFailed(handler); // TESPickpocketFailedEvent
    TESObjectREFR_Events_RegisterForQuestInit(handler); // TESQuestInitEvent
    TESObjectREFR_Events_RegisterForReset(handler); // TESResetEvent
    TESObjectREFR_Events_RegisterForSellEvent(handler); // TESSellEvent
    TESObjectREFR_Events_RegisterForSpellCast(handler); // TESSpellCastEvent
    TESObjectREFR_Events_RegisterForSwitchRaceCompleteEvent(handler); // TESSwitchRaceCompleteEvent
    TESObjectREFR_Events_RegisterForTranslationEvent(handler); // TESObjectREFRTranslationEvent
    TESObjectREFR_Events_RegisterForTrapHit(handler); // TESTrapHitEvent
    TESObjectREFR_Events_RegisterForTriggerEnter(handler); // TESTriggerEnterEvent
    TESObjectREFR_Events_RegisterForTriggerLeave(handler); // TESTriggerLeaveEvent
    Workshop_RegisterForItemDestroyed(handler); // Workshop::ItemDestroyedEvent
    Workshop_RegisterForItemMoved(handler); // Workshop::ItemMovedEvent
    Workshop_RegisterForItemPlaced(handler); // Workshop::ItemPlacedEvent
    Workshop_RegisterForItemRepaired(handler); // Workshop::ItemRepairedEvent
    Workshop_RegisterForItemGrabbed(handler); // Workshop::ItemGrabbedEvent
    Workshop_RegisterForPowerOff(handler); // Workshop::PowerOffEvent
    Workshop_RegisterForPowerOn(handler); // Workshop::PowerOnEvent
    Workshop_RegisterForWorkshopModeEvent(handler); // Workshop::WorkshopModeEvent
    TESObjectREFR_Events_RegisterForWNPCTransfer(handler); // WorkshopNPCTransferEvent
    TESObjectREFR_Events_RegisterForExitFurniture(handler); // TESExitFurnitureEvent
}
}   // namespace ns_GameScript_BasicEventHandler_RegisterForAllGameEvents

// @f4 0x1414582f0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:201
namespace ns_GameScript_BasicEventHandler_UnregisterForAllGameEvents {
struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
namespace PlayerDifficultySettingChanged { struct Event; }
namespace RadioManager { struct PipboyTransmitterDetectionEvent; }
struct TESActiveEffectApplyRemoveEvent;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTrapHitEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
namespace Workshop { struct ItemDestroyedEvent; }
namespace Workshop { struct ItemMovedEvent; }
namespace Workshop { struct ItemPlacedEvent; }
namespace Workshop { struct ItemRepairedEvent; }
namespace Workshop { struct ItemGrabbedEvent; }
namespace Workshop { struct PowerOffEvent; }
namespace Workshop { struct PowerOnEvent; }
struct WorkshopNPCTransferEvent;
namespace Workshop { struct WorkshopModeEvent; }


namespace GameScript {
// src: RTTI for BasicEventHandler and its event sink base classes.
struct BasicEventHandler :
    BSTEventSink<BGSLocationLoadedEvent>,
    BSTEventSink<BGSOnPlayerCompanionDismiss>,
    BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
    BSTEventSink<BGSOnPlayerFallLongDistances>,
    BSTEventSink<BGSOnPlayerFireWeaponEvent>,
    BSTEventSink<BGSOnPlayerHealTeammateEvent>,
    BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
    BSTEventSink<BGSOnPlayerCreateRobotEvent>,
    BSTEventSink<BGSOnPlayerModRobotEvent>,
    BSTEventSink<BGSOnPlayerSwimmingEvent>,
    BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
    BSTEventSink<BGSOnSpeechChallengeAvailable>,
    BSTEventSink<PlayerDifficultySettingChanged::Event>,
    BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
    BSTEventSink<TESActiveEffectApplyRemoveEvent>,
    BSTEventSink<TESActivateEvent>,
    BSTEventSink<TESActorLocationChangeEvent>,
    BSTEventSink<TESBookReadEvent>,
    BSTEventSink<TESCellAttachDetachEvent>,
    BSTEventSink<TESCellFullyLoadedEvent>,
    BSTEventSink<TESCombatEvent>,
    BSTEventSink<TESCommandModeCompleteCommandEvent>,
    BSTEventSink<TESCommandModeEnterEvent>,
    BSTEventSink<TESCommandModeExitEvent>,
    BSTEventSink<TESCommandModeGiveCommandEvent>,
    BSTEventSink<TESDeathEvent>,
    BSTEventSink<TESDeferredKillEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESEnterBleedoutEvent>,
    BSTEventSink<TESEnterSneakingEvent>,
    BSTEventSink<TESEscortWaitStartEvent>,
    BSTEventSink<TESEscortWaitStopEvent>,
    BSTEventSink<TESExitFurnitureEvent>,
    BSTEventSink<TESFurnitureEvent>,
    BSTEventSink<TESGrabReleaseEvent>,
    BSTEventSink<TESConsciousnessEvent>,
    BSTEventSink<TESLimbCrippleEvent>,
    BSTEventSink<TESLoadGameEvent>,
    BSTEventSink<TESLocationClearedEvent>,
    BSTEventSink<TESLockChangedEvent>,
    BSTEventSink<TESObjectLoadedEvent>,
    BSTEventSink<TESObjectREFRTranslationEvent>,
    BSTEventSink<TESOnPCDialogueTargetEvent>,
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESPickpocketFailedEvent>,
    BSTEventSink<TESQuestInitEvent>,
    BSTEventSink<TESResetEvent>,
    BSTEventSink<TESSellEvent>,
    BSTEventSink<TESSpellCastEvent>,
    BSTEventSink<TESSwitchRaceCompleteEvent>,
    BSTEventSink<TESTrapHitEvent>,
    BSTEventSink<TESTriggerEnterEvent>,
    BSTEventSink<TESTriggerLeaveEvent>,
    BSTEventSink<Workshop::ItemDestroyedEvent>,
    BSTEventSink<Workshop::ItemMovedEvent>,
    BSTEventSink<Workshop::ItemPlacedEvent>,
    BSTEventSink<Workshop::ItemRepairedEvent>,
    BSTEventSink<Workshop::ItemGrabbedEvent>,
    BSTEventSink<Workshop::PowerOffEvent>,
    BSTEventSink<Workshop::PowerOnEvent>,
    BSTEventSink<WorkshopNPCTransferEvent>,
    BSTEventSink<Workshop::WorkshopModeEvent>
{};
}

void RadioManager_UnregisterPipboyTransmitterDetectionSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>* sink);
void PlayerDifficultySettingChanged_UnregisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);
void TESObjectREFR_Events_UnregisterForActivate(BSTEventSink<TESActivateEvent>* sink);
void TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(BSTEventSink<TESActiveEffectApplyRemoveEvent>* sink);
void TESObjectREFR_Events_UnregisterForActorLocationChange(BSTEventSink<TESActorLocationChangeEvent>* sink);
void TESObjectREFR_Events_UnregisterForBookRead(BSTEventSink<TESBookReadEvent>* sink);
void TESObjectREFR_Events_UnregisterForCellAttachDetach(BSTEventSink<TESCellAttachDetachEvent>* sink);
void TESObjectREFR_Events_UnregisterForCellFullyLoaded(BSTEventSink<TESCellFullyLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForCombat(BSTEventSink<TESCombatEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(BSTEventSink<TESCommandModeCompleteCommandEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
void TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(BSTEventSink<TESCommandModeGiveCommandEvent>* sink);
void TESObjectREFR_Events_UnregisterForDeath(BSTEventSink<TESDeathEvent>* sink);
void TESObjectREFR_Events_UnregisterForDeferredKill(BSTEventSink<TESDeferredKillEvent>* sink);
void TESObjectREFR_Events_UnregisterForDestructionStageChanged(BSTEventSink<TESDestructionStageChangedEvent>* sink);
void TESObjectREFR_Events_UnregisterForEnterBleedout(BSTEventSink<TESEnterBleedoutEvent>* sink);
void TESObjectREFR_Events_UnregisterForEnterSneaking(BSTEventSink<TESEnterSneakingEvent>* sink);
void TESObjectREFR_Events_UnregisterForEscortWaitStart(BSTEventSink<TESEscortWaitStartEvent>* sink);
void TESObjectREFR_Events_UnregisterForEscortWaitStop(BSTEventSink<TESEscortWaitStopEvent>* sink);
void TESObjectREFR_Events_UnregisterForFurniture(BSTEventSink<TESFurnitureEvent>* sink);
void TESObjectREFR_Events_UnregisterForGrabReleaseEvent(BSTEventSink<TESGrabReleaseEvent>* sink);
void TESObjectREFR_Events_UnregisterForConsciousnessEvent(BSTEventSink<TESConsciousnessEvent>* sink);
void TESObjectREFR_Events_UnregisterForLimbCrippleEvent(BSTEventSink<TESLimbCrippleEvent>* sink);
void TESObjectREFR_Events_UnregisterForLoadGame(BSTEventSink<TESLoadGameEvent>* sink);
void TESObjectREFR_Events_UnregisterForLocationCleared(BSTEventSink<TESLocationClearedEvent>* sink);
void TESObjectREFR_Events_UnregisterForLocationLoaded(BSTEventSink<BGSLocationLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForLockChanged(BSTEventSink<TESLockChangedEvent>* sink);
void TESObjectREFR_Events_UnregisterForObjectLoaded(BSTEventSink<TESObjectLoadedEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(BSTEventSink<TESOnPCDialogueTargetEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(BSTEventSink<BGSOnPlayerCompanionDismiss>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(BSTEventSink<BGSOnPlayerCreateRobotEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(BSTEventSink<BGSOnPlayerEnterVertibirdEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(BSTEventSink<BGSOnPlayerFallLongDistances>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(BSTEventSink<BGSOnPlayerFireWeaponEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(BSTEventSink<BGSOnPlayerHealTeammateEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(BSTEventSink<BGSOnPlayerModArmorWeaponEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerModRobot(BSTEventSink<BGSOnPlayerModRobotEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerSwimming(BSTEventSink<BGSOnPlayerSwimmingEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(BSTEventSink<BGSOnPlayerUseWorkBenchEvent>* sink);
void TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(BSTEventSink<BGSOnSpeechChallengeAvailable>* sink);
void TESObjectREFR_Events_UnregisterForOpenCloseEvent(BSTEventSink<TESOpenCloseEvent>* sink);
void TESObjectREFR_Events_UnregisterForPickpocketFailed(BSTEventSink<TESPickpocketFailedEvent>* sink);
void TESObjectREFR_Events_UnregisterForQuestInit(BSTEventSink<TESQuestInitEvent>* sink);
void TESObjectREFR_Events_UnregisterForReset(BSTEventSink<TESResetEvent>* sink);
void TESObjectREFR_Events_UnregisterForSellEvent(BSTEventSink<TESSellEvent>* sink);
void TESObjectREFR_Events_UnregisterForSpellCast(BSTEventSink<TESSpellCastEvent>* sink);
void TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(BSTEventSink<TESSwitchRaceCompleteEvent>* sink);
void TESObjectREFR_Events_UnregisterForTranslationEvent(BSTEventSink<TESObjectREFRTranslationEvent>* sink);
void TESObjectREFR_Events_UnregisterForTrapHit(BSTEventSink<TESTrapHitEvent>* sink);
void TESObjectREFR_Events_UnregisterForTriggerEnter(BSTEventSink<TESTriggerEnterEvent>* sink);
void TESObjectREFR_Events_UnregisterForTriggerLeave(BSTEventSink<TESTriggerLeaveEvent>* sink);
void Workshop_UnregisterForItemDestroyed(BSTEventSink<Workshop::ItemDestroyedEvent>* sink);
void Workshop_UnregisterForItemMoved(BSTEventSink<Workshop::ItemMovedEvent>* sink);
void Workshop_UnregisterForItemPlaced(BSTEventSink<Workshop::ItemPlacedEvent>* sink);
void Workshop_UnregisterForItemRepaired(BSTEventSink<Workshop::ItemRepairedEvent>* sink);
void Workshop_UnregisterForItemGrabbed(BSTEventSink<Workshop::ItemGrabbedEvent>* sink);
void Workshop_UnregisterForPowerOff(BSTEventSink<Workshop::PowerOffEvent>* sink);
void Workshop_UnregisterForPowerOn(BSTEventSink<Workshop::PowerOnEvent>* sink);
void Workshop_UnregisterForWorkshopModeEvent(BSTEventSink<Workshop::WorkshopModeEvent>* sink);
void TESObjectREFR_Events_UnregisterForWNPCTransfer(BSTEventSink<WorkshopNPCTransferEvent>* sink);
void TESObjectREFR_Events_UnregisterForExitFurniture(BSTEventSink<TESExitFurnitureEvent>* sink);

// Unregisters the script handler with the individual game event sources.
void GameScript_BasicEventHandler_UnregisterForAllGameEvents(GameScript::BasicEventHandler* handler)
{
    RadioManager_UnregisterPipboyTransmitterDetectionSink(handler); // RadioManager::PipboyTransmitterDetectionEvent
    PlayerDifficultySettingChanged_UnregisterSink(handler); // PlayerDifficultySettingChanged::Event
    TESObjectREFR_Events_UnregisterForActivate(handler); // TESActivateEvent
    TESObjectREFR_Events_UnregisterForActiveEffectApplyRemoveEvent(handler); // TESActiveEffectApplyRemoveEvent
    TESObjectREFR_Events_UnregisterForActorLocationChange(handler); // TESActorLocationChangeEvent
    TESObjectREFR_Events_UnregisterForBookRead(handler); // TESBookReadEvent
    TESObjectREFR_Events_UnregisterForCellAttachDetach(handler); // TESCellAttachDetachEvent
    TESObjectREFR_Events_UnregisterForCellFullyLoaded(handler); // TESCellFullyLoadedEvent
    TESObjectREFR_Events_UnregisterForCombat(handler); // TESCombatEvent
    TESObjectREFR_Events_UnregisterForCommandModeCompleteCommand(handler); // TESCommandModeCompleteCommandEvent
    TESObjectREFR_Events_UnregisterForCommandModeEnter(handler); // TESCommandModeEnterEvent
    TESObjectREFR_Events_UnregisterForCommandModeExit(handler); // TESCommandModeExitEvent
    TESObjectREFR_Events_UnregisterForCommandModeGiveCommand(handler); // TESCommandModeGiveCommandEvent
    TESObjectREFR_Events_UnregisterForDeath(handler); // TESDeathEvent
    TESObjectREFR_Events_UnregisterForDeferredKill(handler); // TESDeferredKillEvent
    TESObjectREFR_Events_UnregisterForDestructionStageChanged(handler); // TESDestructionStageChangedEvent
    TESObjectREFR_Events_UnregisterForEnterBleedout(handler); // TESEnterBleedoutEvent
    TESObjectREFR_Events_UnregisterForEnterSneaking(handler); // TESEnterSneakingEvent
    TESObjectREFR_Events_UnregisterForEscortWaitStart(handler); // TESEscortWaitStartEvent
    TESObjectREFR_Events_UnregisterForEscortWaitStop(handler); // TESEscortWaitStopEvent
    TESObjectREFR_Events_UnregisterForFurniture(handler); // TESFurnitureEvent
    TESObjectREFR_Events_UnregisterForGrabReleaseEvent(handler); // TESGrabReleaseEvent
    TESObjectREFR_Events_UnregisterForConsciousnessEvent(handler); // TESConsciousnessEvent
    TESObjectREFR_Events_UnregisterForLimbCrippleEvent(handler); // TESLimbCrippleEvent
    TESObjectREFR_Events_UnregisterForLoadGame(handler); // TESLoadGameEvent
    TESObjectREFR_Events_UnregisterForLocationCleared(handler); // TESLocationClearedEvent
    TESObjectREFR_Events_UnregisterForLocationLoaded(handler); // BGSLocationLoadedEvent
    TESObjectREFR_Events_UnregisterForLockChanged(handler); // TESLockChangedEvent
    TESObjectREFR_Events_UnregisterForObjectLoaded(handler); // TESObjectLoadedEvent
    TESObjectREFR_Events_UnregisterForOnPCDialogueTarget(handler); // TESOnPCDialogueTargetEvent
    TESObjectREFR_Events_UnregisterForOnPlayerCompanionDismiss(handler); // BGSOnPlayerCompanionDismiss
    TESObjectREFR_Events_UnregisterForOnPlayerCreateRobot(handler); // BGSOnPlayerCreateRobotEvent
    TESObjectREFR_Events_UnregisterForOnPlayerEnterVertibird(handler); // BGSOnPlayerEnterVertibirdEvent
    TESObjectREFR_Events_UnregisterForOnPlayerFallLongDistance(handler); // BGSOnPlayerFallLongDistances
    TESObjectREFR_Events_UnregisterForOnPlayerFireWeapon(handler); // BGSOnPlayerFireWeaponEvent
    TESObjectREFR_Events_UnregisterForOnPlayerHealTeammate(handler); // BGSOnPlayerHealTeammateEvent
    TESObjectREFR_Events_UnregisterForOnPlayerModArmorWeapon(handler); // BGSOnPlayerModArmorWeaponEvent
    TESObjectREFR_Events_UnregisterForOnPlayerModRobot(handler); // BGSOnPlayerModRobotEvent
    TESObjectREFR_Events_UnregisterForOnPlayerSwimming(handler); // BGSOnPlayerSwimmingEvent
    TESObjectREFR_Events_UnregisterForOnPlayerUseWorkBench(handler); // BGSOnPlayerUseWorkBenchEvent
    TESObjectREFR_Events_UnregisterForOnSpeechChallengeAvailable(handler); // BGSOnSpeechChallengeAvailable
    TESObjectREFR_Events_UnregisterForOpenCloseEvent(handler); // TESOpenCloseEvent
    TESObjectREFR_Events_UnregisterForPickpocketFailed(handler); // TESPickpocketFailedEvent
    TESObjectREFR_Events_UnregisterForQuestInit(handler); // TESQuestInitEvent
    TESObjectREFR_Events_UnregisterForReset(handler); // TESResetEvent
    TESObjectREFR_Events_UnregisterForSellEvent(handler); // TESSellEvent
    TESObjectREFR_Events_UnregisterForSpellCast(handler); // TESSpellCastEvent
    TESObjectREFR_Events_UnregisterForSwitchRaceCompleteEvent(handler); // TESSwitchRaceCompleteEvent
    TESObjectREFR_Events_UnregisterForTranslationEvent(handler); // TESObjectREFRTranslationEvent
    TESObjectREFR_Events_UnregisterForTrapHit(handler); // TESTrapHitEvent
    TESObjectREFR_Events_UnregisterForTriggerEnter(handler); // TESTriggerEnterEvent
    TESObjectREFR_Events_UnregisterForTriggerLeave(handler); // TESTriggerLeaveEvent
    Workshop_UnregisterForItemDestroyed(handler); // Workshop::ItemDestroyedEvent
    Workshop_UnregisterForItemMoved(handler); // Workshop::ItemMovedEvent
    Workshop_UnregisterForItemPlaced(handler); // Workshop::ItemPlacedEvent
    Workshop_UnregisterForItemRepaired(handler); // Workshop::ItemRepairedEvent
    Workshop_UnregisterForItemGrabbed(handler); // Workshop::ItemGrabbedEvent
    Workshop_UnregisterForPowerOff(handler); // Workshop::PowerOffEvent
    Workshop_UnregisterForPowerOn(handler); // Workshop::PowerOnEvent
    Workshop_UnregisterForWorkshopModeEvent(handler); // Workshop::WorkshopModeEvent
    TESObjectREFR_Events_UnregisterForWNPCTransfer(handler); // WorkshopNPCTransferEvent
    TESObjectREFR_Events_UnregisterForExitFurniture(handler); // TESExitFurnitureEvent
}
}   // namespace ns_GameScript_BasicEventHandler_UnregisterForAllGameEvents

// @f4 0x14145a540  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:637
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCellFullyLoadedEvent {
extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct ScopedAllocatorContext {
    ScopedAllocatorContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedAllocatorContext() { etMemContextS = saved; }
    uint32_t saved;
};

struct NotifiedItem;

struct TESObjectCELL {
    char pad0[0x70];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;
    char pad84[0x3c];
    BSSpinLock lock;
};

struct TESCellFullyLoadedEvent {
    TESObjectCELL* pCell;
};

struct HandlerPrimary {
    virtual ~HandlerPrimary();
    char data[0x90];
};

struct HandlerSink {
    virtual int GameScript_BasicEventHandler_ProcessEvent_TESCellFullyLoadedEvent(const TESCellFullyLoadedEvent& event) = 0;
};

struct BasicEventHandler : HandlerPrimary, HandlerSink {
    int GameScript_BasicEventHandler_ProcessEvent_TESCellFullyLoadedEvent(const TESCellFullyLoadedEvent& event);
};

struct HandlerVisitor {
    BasicEventHandler* handler;
};

int BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call(HandlerVisitor* visitor, NotifiedItem* item) throw();

// Visits the container's items from last to first while the visitor asks to continue
// src: placeholder name (an event sink override of an unidentified class)
int BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_TESCellFullyLoadedEvent(const TESCellFullyLoadedEvent& event)
{
    ScopedAllocatorContext context(0x12);
    TESObjectCELL* container = event.pCell;
    if (container) {
        HandlerVisitor visitor = {this};
        BSAutoLock guard(&container->lock);
        int result = 1;
        for (int64_t i = static_cast<int>(container->itemCount.size - 1); i >= 0 && result == 1; --i) {
            NotifiedItem* item = static_cast<NotifiedItem**>(container->items.data)[i];
            result = BGSGameScriptBasicEventHandler_lambda_cf63525a_operator_call(&visitor, item);
        }
    }
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCellFullyLoadedEvent

// @f4 0x14145ab70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:740
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeGiveCommandEvent {
class HeapManager;
class ScrapHeap;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment);

// Thread-local memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// BSTThreadScrapSTLAllocator: allocates from the calling thread's scrap heap.
struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
    template <class T>
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * sizeof(T), 8);
    }
};

class TESForm
{
public:
    const void* const* vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
    uint8_t GetFormType() const { return formType; }
};

struct TESCommandModeGiveCommandEvent
{
    TESForm* reference;
};

class HandlePolicy
{
public:
    virtual ~HandlePolicy();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint8_t type, const TESForm* object);
};

// Type-erased callable behind a std::function.
class FunctionImpl
{
public:
    virtual void* Copy(void* where);
    virtual void* Move(void* where);
    virtual bool Call(void* arguments);
    virtual const void* TargetType() const;
    virtual void DeleteThis(bool deallocate);
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)>: small-object storage and the implementation pointer.
struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    // Stores a copy of the callable, in place when it fits, otherwise on the allocator's heap.
    template <class Impl, class Callable>
    void Assign(const Callable& value, ScrapAllocator allocator)
    {
        void* where = 0;
        Impl* created = 0;
        if (sizeof(Impl) <= sizeof(space))
        {
            where = space;
            created = ::new (where) Impl(value);
        }
        else
        {
            ScrapAllocator implAllocator = allocator;
            where = implAllocator.allocate<Impl>(1);
            created = ::new (where) Impl(value, implAllocator);
        }
        impl = reinterpret_cast<FunctionImpl*>(created);
    }

    void Tidy()
    {
        if (impl)
        {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(space));
            impl = 0;
        }
    }
};

class BasicEventHandler;

// std::_Func_impl<lambda, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* std_Func_impl_vftable_lambda_ebeec7fc[];

struct FunctionBase
{
    const void* const* vtable;
    FunctionBase(const void* const* table) : vtable(table) {}
};

// Lambda that fills the script arguments: captures the event and the handler.
struct SendArguments
{
    const TESCommandModeGiveCommandEvent* event;
    BasicEventHandler* handler;
    SendArguments(const TESCommandModeGiveCommandEvent* e, BasicEventHandler* h) : event(e), handler(h) {}
};

template <class T>
struct CallableObject
{
    T object;
    CallableObject(const T& value) : object(value) {}
};

// Function implementation holding the lambda and its allocator.
struct SendArgumentsImpl : FunctionBase
{
    CallableObject<SendArguments> callee;
    ScrapAllocator allocator;
    SendArgumentsImpl(const SendArguments& value, const ScrapAllocator& a = ScrapAllocator())
        : FunctionBase(std_Func_impl_vftable_lambda_ebeec7fc), callee(value), allocator(a)
    {
    }
};

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();
    long refCount;
};

// BSTSmartPointer<IStackCallbackFunctor>.
struct CallbackPointer
{
    IStackCallbackFunctor* object;
    void Release()
    {
        IStackCallbackFunctor* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

// Script event name sent to the handle's scripts.
extern BSFixedString sOnCommandModeGiveCommandEventC;

class VirtualMachine;
void GameVM_SendEventToObjectAndRelated(VirtualMachine* vm, uint64_t handle, const BSFixedString& eventName, const ArgumentFunction& arguments,
                   const ArgumentFunction& filter, const CallbackPointer& callback);

// BSTEventSink<TESCommandModeGiveCommandEvent>, the base at +0xC0 of GameScript::BasicEventHandler.
struct BasicEventHandler
{
    const void* const* vtable;
    uint32_t GameScript_BasicEventHandler_ProcessEvent_TESCommandModeGiveCommandEvent(const TESCommandModeGiveCommandEvent& event, void* source);
};

// Sends the event to the scripts of the event's reference: the handler's virtual machine (+0x1F8 of the handler)
// and handle policy (+0x208) sit 0x138 and 0x148 bytes past this sink.
uint32_t BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_TESCommandModeGiveCommandEvent(const TESCommandModeGiveCommandEvent& arEvt, void* source)
{
    SavedContext saved = {etMemContextS};
    etMemContextS = 0x12;
    HandlePolicy* policy = *reinterpret_cast<HandlePolicy**>(reinterpret_cast<char*>(this) + 0x148);
    uint64_t handle = policy->GetHandleForObject(arEvt.reference->GetFormType(), arEvt.reference);
    ArgumentFunction filter;
    filter.impl = 0;
    BasicEventHandler* handler = reinterpret_cast<BasicEventHandler*>(reinterpret_cast<char*>(this) - 0xc0);
    ArgumentFunction arguments;
    arguments.Assign<SendArgumentsImpl>(SendArguments(&arEvt, handler), ScrapAllocator());
    CallbackPointer callback;
    callback.object = 0;
    VirtualMachine* vm = *reinterpret_cast<VirtualMachine**>(reinterpret_cast<char*>(this) + 0x138);
    GameVM_SendEventToObjectAndRelated(vm, handle, sOnCommandModeGiveCommandEventC, arguments, filter, callback);
    callback.Release();
    arguments.Tidy();
    filter.Tidy();
    etMemContextS = saved.value;
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESCommandModeGiveCommandEvent

// @f4 0x14145acf0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:761
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeathEvent {
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void deleteThis() throw();
  volatile long references;
};
struct Actor : TESForm, NiRefObject {};
struct ActorPtr {
  Actor *ptr;
};
struct TESDeathEvent {
  ActorPtr dying, killer;
  bool dead;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct DeathEventSink {
  void *eventSinks[38];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
  void *bindPolicy;
  struct VirtualMachine *vm;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
extern FixedString sOnDeathEventC, sOnDyingEventC, sOnKillEventC;
typedef std::function<bool(Arguments &)> BuilderFunction;
struct EventFilter : std::function<bool(const ScriptObjectPtr &)> {
  EventFilter() throw() {}
};
struct SingleActorArgument {
  Actor *actor;
  VirtualMachine *vm;
  ~SingleActorArgument() throw() {
    if (actor) {
      NiRefObject *ref = actor;
      if ((_InterlockedDecrement(&ref->references) & 0x3ff) == 0)
        ref->deleteThis();
    }
  }
};
extern SingleActorArgument GameScript_SingleActorArgument_ctor_NiPointer(const ActorPtr &,
                                         VirtualMachine *) throw();
extern BuilderFunction BSCore_CreateThreadScrapFunction_SingleActorArgument(const SingleActorArgument &) throw();
struct ArgumentBuilder {
  BuilderFunction function;
  ArgumentBuilder(const SingleActorArgument &actor) throw()
      : function(BSCore_CreateThreadScrapFunction_SingleActorArgument(actor)) {}
};
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor() throw();
  volatile long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *ptr;
  CallbackPtr() throw() : ptr(0) {}
  ~CallbackPtr() throw() {
    IStackCallbackFunctor *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
enum BSEventNotifyControl { Continue, Stop };

inline void sendEvent(DeathEventSink *sink, uint64_t handle,
                      const FixedString &name, const ArgumentBuilder &arg,
                      const EventFilter &filter) throw() {
  GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, name, arg, filter, CallbackPtr());
}
// src: RTTI GameScript::BasicEventHandler and event names OnDeath, OnDying and
// OnKill
BSEventNotifyControl GameScript_BasicEventHandler_ProcessEvent_TESDeathEvent(DeathEventSink *sink,
                                   const TESDeathEvent &arEvt,
                                   BSTEventSource<TESDeathEvent> *) {
  MemoryContext context(18);
  if (arEvt.dying.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, arEvt.dying.ptr->cFormType, arEvt.dying.ptr);
    if (arEvt.dead) {
      EventFilter filter;
      sendEvent(sink, handle, sOnDeathEventC,
                ArgumentBuilder(GameScript_SingleActorArgument_ctor_NiPointer(arEvt.killer, sink->vm)), filter);
    } else {
      EventFilter filter;
      sendEvent(sink, handle, sOnDyingEventC,
                ArgumentBuilder(GameScript_SingleActorArgument_ctor_NiPointer(arEvt.killer, sink->vm)), filter);
    }
  }
  if (arEvt.dead && arEvt.killer.ptr) {
    uint64_t handle = sink->handles->methods->getHandle(
        sink->handles, arEvt.killer.ptr->cFormType, arEvt.killer.ptr);
    EventFilter filter;
    sendEvent(sink, handle, sOnKillEventC,
              ArgumentBuilder(GameScript_SingleActorArgument_ctor_NiPointer(arEvt.dying, sink->vm)), filter);
  }
  context.restore();
  return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESDeathEvent

// @f4 0x14145c2f0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:989
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESObjectLoadedEvent {
class BSFixedString;
class ArgumentArray;
class EventSource;

extern __declspec(thread) uint32_t etMemContextS;
extern const void* std_Func_impl_vftable_Callable_fun_BSScrapArray[];
extern BSFixedString sOnLoadEventC;
extern BSFixedString sOnUnloadEventC;

typedef bool (*ArgumentFiller)(ArgumentArray& arguments);
bool BSScript_ZeroFunctionArguments(ArgumentArray& arguments);
uint64_t GameScript_HandlePolicy_GetHandleForFormID(uint32_t formId);

// Base of an in-place stored callable (std::function implementation object).
struct FunctionImpl
{
    virtual void* Copy(void* where) const = 0;
    virtual void* Move(void* where) = 0;
    virtual bool Call(ArgumentArray& arguments) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool deallocate) = 0;
};

struct ScrapAllocator
{
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}
};

struct FillerImpl
{
    const void* const* vtable;
    ArgumentFiller filler;
    ScrapAllocator allocator;

    FillerImpl(ArgumentFiller f, const ScrapAllocator& a = ScrapAllocator()) :
        vtable(std_Func_impl_vftable_Callable_fun_BSScrapArray), filler(f), allocator(a)
    {
    }
};

struct ArgumentFunction
{
    void* space[3];
    FunctionImpl* impl;

    void Destroy()
    {
        if (impl) {
            impl->DeleteThis(impl != reinterpret_cast<FunctionImpl*>(this));
            impl = 0;
        }
    }
};

struct IStackCallbackFunctor
{
    virtual ~IStackCallbackFunctor();
    long refCount;
};

struct CallbackPointer
{
    IStackCallbackFunctor* object;

    void Release()
    {
        IStackCallbackFunctor* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

struct ScriptDispatcher
{
    void GameVM_SendEventToObjectAndRelated(uint64_t handle, const BSFixedString& name, const ArgumentFunction& arguments,
        const ArgumentFunction& filter, CallbackPointer& result);
};

struct Updater
{
    void GameScript_HandlePolicy_UpdatePersistence();
};

struct TESObjectLoadedEvent
{
    uint32_t uiFormID;
    bool bLoaded;
};

struct BasicEventHandler
{
    uint8_t pad00[0xb8];
    ScriptDispatcher* dispatcher;
    void* unkc0;
    Updater* updater;

    int GameScript_BasicEventHandler_ProcessEvent_TESObjectLoadedEvent(const TESObjectLoadedEvent& event, EventSource* source);
};

// Sends one of two script events for the form under the script memory context; the second one also
// triggers an update.
int BasicEventHandler::GameScript_BasicEventHandler_ProcessEvent_TESObjectLoadedEvent(const TESObjectLoadedEvent& event, EventSource* source)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x12;
    uint64_t handle = GameScript_HandlePolicy_GetHandleForFormID(event.uiFormID);
    if (event.bLoaded) {
        ArgumentFunction arguments;
        ::new (&arguments) FillerImpl(BSScript_ZeroFunctionArguments);
        arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
        ArgumentFunction filter;
        filter.impl = 0;
        CallbackPointer result;
        result.object = 0;
        dispatcher->GameVM_SendEventToObjectAndRelated(handle, sOnLoadEventC, arguments, filter, result);
        result.Release();
        arguments.Destroy();
        filter.Destroy();
    } else {
        {
            ArgumentFunction arguments;
            ::new (&arguments) FillerImpl(BSScript_ZeroFunctionArguments);
            arguments.impl = reinterpret_cast<FunctionImpl*>(&arguments);
            ArgumentFunction filter;
            filter.impl = 0;
            CallbackPointer result;
            result.object = 0;
            dispatcher->GameVM_SendEventToObjectAndRelated(handle, sOnUnloadEventC, arguments, filter, result);
            result.Release();
            arguments.Destroy();
            filter.Destroy();
        }
        updater->GameScript_HandlePolicy_UpdatePersistence();
    }
    etMemContextS = saved.value;
    return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESObjectLoadedEvent

// @f4 0x14145c4c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1009
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESObjectREFRTranslationEvent {
class TESFileArray;
struct TESForm {
  void *methods;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct TESObjectREFRTranslationEvent {
  TESForm *reference;
  enum State { Failed, Complete, AlmostComplete } state;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const TESForm *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
// Secondary event-sink subobject in GameScript::BasicEventHandler.
struct TranslationEventSink {
  void *eventSinks[22];
  GameVM *gameVM;
  void *fragmentSystem;
  HandlePolicy *handles;
};
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
extern FixedString sOnTranslationFailedEventC, sOnTranslationCompleteEventC, sOnTranslationAlmostCompleteEventC;
extern bool BSScript_ZeroFunctionArguments(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
inline ScrapHeap *currentScrapHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  volatile long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    IStackCallbackFunctor *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
enum BSEventNotifyControl { Continue, Stop };

// src: RTTI GameScript::BasicEventHandler, OnTranslationFailed and
// OnTranslationComplete
BSEventNotifyControl
GameScript_BasicEventHandler_ProcessEvent_TESObjectREFRTranslationEvent(TranslationEventSink *sink,
              const TESObjectREFRTranslationEvent &arEvt,
              BSTEventSource<TESObjectREFRTranslationEvent> *) {
  MemoryContext context(18);
  const uint64_t handle = sink->handles->methods->getHandle(
      sink->handles, arEvt.reference->formType, arEvt.reference);
  switch (arEvt.state) {
  case TESObjectREFRTranslationEvent::Failed: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationFailedEventC, BSScript_ZeroFunctionArguments, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::Complete: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationCompleteEventC, BSScript_ZeroFunctionArguments, filter,
                  CallbackPtr());
    break;
  }
  case TESObjectREFRTranslationEvent::AlmostComplete: {
    EventFilter filter;
    GameVM_SendEventToObjectAndRelated(sink->gameVM, handle, sOnTranslationAlmostCompleteEventC, BSScript_ZeroFunctionArguments, filter,
                  CallbackPtr());
    break;
  }
  }
  context.restore();
  return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESObjectREFRTranslationEvent

// @f4 0x14145cb30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1073
namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESQuestInitEvent {
class TESFileArray;
struct TESForm {
  void *methods;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
struct HandlePolicy;
struct HandleMethods {
  void (*precedingMethods[7])();
  uint64_t (*getHandle)(const HandlePolicy *, unsigned, const void *);
};
struct HandlePolicy {
  const HandleMethods *methods;
};
struct GameVM;
namespace BSScript {
class Variable;
}
template <class T> class BSScrapArray;
typedef BSScrapArray<BSScript::Variable> Arguments;
namespace BSScript {
class Object;
}
struct ScriptObjectPtr {
  BSScript::Object *ptr;
};
extern FixedString sOnQuestInitEventC, sOnResetEventC;
extern bool BSScript_ZeroFunctionArguments(Arguments &);

struct ScrapHeap {
  void *ScrapHeap_Allocate(size_t, size_t);
  void ScrapHeap_Deallocate(void *);
};
struct MemoryManager {
  void MemoryManager_UpdateInitState(int *);
  ScrapHeap *MemoryManager_GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
inline ScrapHeap *currentScrapHeap() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(
        currentScrapHeap()->ScrapHeap_Allocate(count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *ptr, size_t) { currentScrapHeap()->ScrapHeap_Deallocate(ptr); }
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};
template <class F> class ScrapFunction : public std::function<F> {
public:
  ScrapFunction() throw() {}
  ScrapFunction(F *fn) throw()
      : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(),
                         fn) {}
};
typedef ScrapFunction<bool(Arguments &)> ArgumentBuilder;
typedef ScrapFunction<bool(const ScriptObjectPtr &)> EventFilter;
struct IStackCallbackFunctor {
  virtual ~IStackCallbackFunctor();
  volatile long references;
};
struct CallbackPtr {
  IStackCallbackFunctor *ptr;
  CallbackPtr() : ptr(0) {}
  ~CallbackPtr() throw() {
    IStackCallbackFunctor *callback = ptr;
    if (callback && !_InterlockedDecrement(&callback->references))
      delete callback;
  }
};
extern void GameVM_SendEventToObjectAndRelated(GameVM *, uint64_t, const FixedString &,
                          const ArgumentBuilder &, const EventFilter &,
                          const CallbackPtr &) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  void restore() const { etMemContextS = previous; }
};
enum BSEventNotifyControl { Continue, Stop };

struct TESQuestInitEvent {
  unsigned questID;
};
struct TESQuest;
extern TESForm *TESForm_GetFormByNumericID(unsigned);
struct QuestAlias;
template <class T> struct AliasIterator {
  T *current;
  AliasIterator(T *value) : current(value) {}

  AliasIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const AliasIterator &other) const {
    return current != other.current;
  }
  T &operator*() const { return *current; }
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef AliasIterator<T> iterator;
  T *entries() const { return static_cast<T *>(data); }
  bool empty() const { return size == 0; }
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
};

struct TESQuest : TESForm {
  char questData[0x50];
  AliasArray<QuestAlias *> pAliasesA;
  char journalData[0x6d];
  unsigned char initFlags;
  char storyData[0x1d2];
  BGSStoryEvent* pStartEventData;
};
struct VirtualMachine;
struct VirtualMethods {
  void (*other[33])();
  void (*reset)(VirtualMachine *, uint64_t);
};
struct VirtualMachine {
  VirtualMethods *methods;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(E const &, BSTEventSource<E> *) = 0;
};
struct EarlierQuestSinks {
  virtual ~EarlierQuestSinks();
  char sinks[352];
};
namespace GameScript {
class BasicEventHandler : public EarlierQuestSinks,
                          public BSTEventSink<TESQuestInitEvent> {
public:
  void *otherSinks[17];
  GameVM *rGameVM;
  void *rFragmentSystem;
  HandlePolicy *rHandlePolicy;
  void *rObjectBindPolicy;
  VirtualMachine *pVM;
  virtual BSEventNotifyControl
  ProcessEvent(TESQuestInitEvent const &, BSTEventSource<TESQuestInitEvent> *);
};
} // namespace GameScript
struct AliasCallback {
  GameScript::BasicEventHandler *handler;
  bool &reset;
};
extern int BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(const AliasCallback *, QuestAlias *);
extern void GameScript_TranslateAndDispatchStoryEvent(uint64_t, void *, VirtualMachine *);
// src: PC_PDB_2019 0x14145cb30
BSEventNotifyControl GameScript::BasicEventHandler::ProcessEvent(
    TESQuestInitEvent const &arEvt, BSTEventSource<TESQuestInitEvent> *) {
  MemoryContext context(18);
  TESForm *form = TESForm_GetFormByNumericID(arEvt.questID);
  if (form && form->formType == 80) {
    TESQuest *quest = static_cast<TESQuest *>(form);
    uint64_t handle =
        rHandlePolicy->methods->getHandle(rHandlePolicy, 80, quest);
    bool breset = !(quest->initFlags & 1);
    if (breset) {
      pVM->methods->reset(pVM, handle);
      for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
           iter != last; ++iter) {
        uint64_t alias =
            rHandlePolicy->methods->getHandle(rHandlePolicy, 160, *iter);
        pVM->methods->reset(pVM, alias);
      }
    }
    {
      EventFilter filter;
      ArgumentBuilder builder(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToObjectAndRelated(rGameVM, handle, sOnQuestInitEventC, builder, filter,
                    CallbackPtr());
    }
    if (breset) {
      EventFilter filter;
      ArgumentBuilder builder(BSScript_ZeroFunctionArguments);
      GameVM_SendEventToObjectAndRelated(rGameVM, handle, sOnResetEventC, builder, filter,
                    CallbackPtr());
    }
    AliasCallback callback = {this, breset};
    for (auto iter = quest->pAliasesA.begin(), last = quest->pAliasesA.end();
         iter != last; ++iter)
      if (BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(&callback, *iter) != 1)
        break;
    if (quest->pStartEventData)
      GameScript_TranslateAndDispatchStoryEvent(handle, quest->pStartEventData, pVM);
  }
  context.restore();
  return Continue;
}
}   // namespace ns_GameScript_BasicEventHandler_ProcessEvent_TESQuestInitEvent

// @f4 0x14145ea50  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:299
namespace ns_BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call {
extern __declspec(thread) int32_t etMemContextS;


namespace BSScript
{
    struct TypeInfo
    {
        uint64_t raw;
    };

    union VariableValue
    {
        uint64_t raw;
        void* ptr;
    };

    class Variable
    {
    public:
        ~Variable() { Cleanup(); }
        void InitNone()
        {
            varType.raw = 0;
            value.raw = 0;
            *reinterpret_cast<uint32_t*>(&varType) = 0;
        }
        void CopyFrom(const Variable& other) { Assign(other); }
        void Swap(Variable& other)
        {
            TypeInfo tmpType = varType;
            varType = other.varType;
            other.varType = tmpType;

            uint64_t tmpVal = value.raw;
            value.raw = other.value.raw;
            other.value.raw = tmpVal;
        }

        TypeInfo varType;
        VariableValue value;

    private:
        void Cleanup();
        void Assign(const Variable& other);
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct EventHandlerInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    void* vmHandle;
};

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

BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Actor* actor, void* vmHandle);
extern "C" int atexit(void (*fn)(void));
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(void);
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

struct EventCallback
{
    TESForm** formRef;
    EventHandlerInfo* handlerInfo;

    bool BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x14145ea50
bool EventCallback::BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    arArgs.SetSize(1);

    TESForm* form = *formRef;
    Actor* actor = 0;
    if (form != 0)
    {
        actor = (form->cFormType == 0x41) ? static_cast<Actor*>(form) : 0;
    }
    if (actor != 0)
    {
        BSScript::Variable createdVar = BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(static_cast<Actor*>(form), handlerInfo->vmHandle);
        createdVar.Swap(arArgs[0]);
    }
    else
    {
        if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.InitNone();
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            atexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        arArgs[0].CopyFrom(BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call

// @f4 0x14145ec90  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:359
namespace ns_BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call {
struct TypeInfo
{
    uint64_t v;
};

struct Variable
{
    TypeInfo m0;
    void* m8;

    ~Variable()
    {
        void BSScript_Variable_Cleanup(Variable*) throw();
        BSScript_Variable_Cleanup(this);
    }
};

struct Object3
{
    void* m0;
};

struct Object2
{
    uint8_t pad0[0x218];
    void* m218;
};

struct Object4
{
    uint8_t pad0[0x8];
    Variable* m8;
};

extern "C" __declspec(thread) int etMemContextS;
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void*, uint32_t) throw();
Variable* BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(Variable*, void*, void*) throw();
void BSScript_Variable_Cleanup(Variable*) throw();

struct Guard
{
    int oldValue;

    Guard(int val)
    {
        oldValue = etMemContextS;
        etMemContextS = val;
    }

    ~Guard()
    {
        etMemContextS = oldValue;
    }
};

struct Object
{
    Object3* m0;
    Object2* m8;

    bool BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call(Object4* apArg2);
};

bool Object::BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call(Object4* arArgs)
{
    Guard guard(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 1);
    Variable tmp;
    BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(&tmp, m0->m0, m8->m218);
    Variable* value2 = arArgs->m8;
    std::swap(tmp.m0, value2->m0);
    std::swap(tmp.m8, value2->m8);
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call

// @f4 0x14145ed70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:391
namespace ns_BGSGameScriptBasicEventHandler_lambda_1a447c76_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(void* var, const void* a1, const void* a2);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *&raw = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    const void* f0;
    const void* f8;
};
struct Inner1 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src {
    const Inner0* p0;
    const Inner1* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145ed70
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptBasicEventHandler(&tmp, src.p0->f0, src.p1->vm);
        tmp.Swap(arArgs.data[0]);
    }
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_1a447c76_operator_call

// @f4 0x14145f480  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:664
namespace ns_BGSGameScriptBasicEventHandler_lambda_1e19f6a5_operator_call {
extern __declspec(thread) int32_t etMemContextS;

struct Actor;


struct VTable {
    uint8_t unk00[0x790];
    CombatGroup* (*unk790)(void* actor);
};

struct Actor {
    VTable* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
    BGSWorldLocation TESObjectREFR_GetWorldLocation();
    Actor* AsActor() { return formType == 0x41 ? this : 0; }
};

struct Source {
    Actor* second;
    Actor* first;
    uint32_t unk10;
};

struct Script {
    uint8_t unk00[0x218];
    void* unk218;
};

struct Context {
    Source* source;
    Script* script;
};

struct TypeInfo {
    union {
        uint32_t rawType;
        void* complexType;
    };
    TypeInfo() {}
    explicit TypeInfo(uint32_t aeType) { complexType = 0; rawType = aeType; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
};

struct VariableArray {
    uint64_t unk00;
    Variable* data;
};

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool CombatGroup_IsEmpty(CombatGroup* group);
Actor* CombatGroup_FindClosestTargetToLocation(CombatGroup* group, const BGSWorldLocation& location, void* preferred, bool usePreferred);
void BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(Variable* variable, Actor* actor, void* scriptData);
void BSScript_Variable_Cleanup(Variable* variable);
uint32_t BSScript_TypeInfo_GetRawType(TypeInfo* info);
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);

static inline void AssignVariable(Variable* data, int index, Variable& variable)
{
    TypeInfo type = variable.type;
    variable.type = data[index].type;
    data[index].type = type;
    uint64_t value = variable.value;
    variable.value = data[index].value;
    data[index].value = value;
    BSScript_Variable_Cleanup(&variable);
}

bool BGSGameScriptBasicEventHandler_lambda_1e19f6a5_operator_call(Context* context, VariableArray* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 2);

    Variable variable;
    Source* source = context->source;
    Actor* target = source->first ? source->first->AsActor() : 0;

    if (target == 0)
    {
        if (source->unk10 != 0)
        {
            Actor* second = source->second;
            Actor* chosen = second->AsActor();
            if (chosen != 0)
            {
                VTable* vtable = chosen->vtable;
                CombatGroup* group = vtable->unk790(chosen);
                if (group != 0 && !CombatGroup_IsEmpty(group))
                    target = CombatGroup_FindClosestTargetToLocation(group, chosen->TESObjectREFR_GetWorldLocation(), 0, false);
            }
        }
    }

    BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(&variable, target, context->script->unk218);
    AssignVariable(arArgs->data, 0, variable);

    uint32_t extra = context->source->unk10;
    variable.type = TypeInfo(3);
    variable.value = 0;
    if (BSScript_TypeInfo_GetRawType(&variable.type) == 3)
        variable.value = extra;
    AssignVariable(arArgs->data, 1, variable);

    scope.Leave();
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_1e19f6a5_operator_call

// @f4 0x14145f660  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:699
namespace ns_BGSGameScriptBasicEventHandler_lambda_c442c15a_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(void* var, const void* a1, const void* a2);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src {
    const Inner0* p0;
    const Inner1* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f660
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        uint32_t f102 = src.p0->f10;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = f102;
        }
        tmp.Swap(arArgs.data[0]);
    }
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_c442c15a_operator_call

// @f4 0x14145f7a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:744
namespace ns_BGSGameScriptBasicEventHandler_lambda_ebeec7fc_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(void* var, const void* a1, const void* a2);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint64_t f0;
    const void* f8;
    uint32_t f10;
};
struct Inner1 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src {
    const Inner0* p0;
    const Inner1* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145f7a0
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        uint32_t f102 = src.p0->f10;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = f102;
        }
        tmp.Swap(arArgs.data[0]);
    }
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_ebeec7fc_operator_call

// @f4 0x14145f8e0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:808
namespace ns_BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call {
extern __declspec(thread) int32_t etMemContextS;

struct ThreadAllocContext {
    int32_t previous;
    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() {
        etMemContextS = previous;
    }
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kType_None = 0,
        kType_Object = 1,
        kType_String = 2,
        kType_Int = 3,
        kType_Float = 4,
        kType_Bool = 5
    };

    union {
        uint64_t raw;
        RawType type;
    };

    TypeInfo() {}
    TypeInfo(RawType aType) : raw(0) { type = aType; }
    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    uint64_t value;

    Variable() {}
    void SetUInt(uint32_t aVal) {
        TypeInfo t(TypeInfo::kType_Int);
        value = 0;
        varType = t;
        if (varType.GetRawType() == TypeInfo::kType_Int) {
            value = aVal;
        }
    }

    void Swap(Variable& arOther) {
        TypeInfo tmpType = varType;
        varType = arOther.varType;
        arOther.varType = tmpType;
        uint64_t tmpVal = value;
        value = arOther.value;
        arOther.value = tmpVal;
    }

    void Destroy() { Cleanup(); }

private:
    void Cleanup();
};

} // namespace BSScript

template <typename T, typename Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) {
        return static_cast<T*>(this->data)[auiIndex];
    }
};

struct EventData {
    uint64_t unk00;
    uint32_t field08;
    uint32_t field0c;
};

struct LambdaCapture {
    EventData* pEvent;
    bool BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

bool LambdaCapture::BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const {
    ThreadAllocContext allocContext;
    allocContext.Enter(0x12);

    arArgs.SetSize(2);

    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field08);
        temp.Swap(arArgs[0]);
        temp.Destroy();
    }
    {
        BSScript::Variable temp;
        temp.SetUInt(pEvent->field0c);
        temp.Swap(arArgs[1]);
        temp.Destroy();
    }

    allocContext.Leave();
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call

// @f4 0x14145fa30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:908
namespace ns_BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call {
namespace BSScript
{
	class TypeInfo
	{
	public:
		enum RawType { kNone = 0, kBool = 5 };

		TypeInfo(RawType a_type) { data.complexType = 0; data.rawType = a_type; }
		RawType GetRawType() const throw();

		union Data
		{
			RawType rawType;
			uint64_t complexType;
		} data;
	};

	class Variable
	{
	public:
		Variable(const TypeInfo& a_type) : varType(a_type) { value.u = 0; }
		~Variable() { Cleanup(); }

		void SetBool(bool a_value)
		{
			if (varType.GetRawType() == TypeInfo::kBool)
				value.u = a_value;
		}

		Variable& operator=(Variable& a_rhs)
		{
			TypeInfo type = a_rhs.varType;
			a_rhs.varType = varType;
			varType = type;
			uint64_t v = a_rhs.value.u;
			a_rhs.value.u = value.u;
			value.u = v;
			return *this;
		}

		TypeInfo varType;
		union Value
		{
			bool b;
			uint64_t u;
		} value;

	private:
		void Cleanup() throw();
	};
}


template <class T, class Allocator>
class BSTArray
{
public:
	bool SetSize(uint32_t a_size) throw();

	uint64_t unk00;
	T* data;
	uint32_t capacity;
	uint32_t size;
};

struct AllocContext
{
	AllocContext(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = saved; }
	uint32_t saved;
};

struct Source
{
	uint64_t unk00;
	uint8_t value;  // 08
};

struct Lambda
{
	Source& source;

	bool BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& a_args) const;
};

// src: PC_PDB_2019 0x14145fa30
bool Lambda::BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
	AllocContext context(0x12);
	arArgs.SetSize(1);
	{
		uint8_t value = source.value;
		BSScript::Variable var((BSScript::TypeInfo(BSScript::TypeInfo::kBool)));
		var.SetBool(value != 0);
		arArgs.data[0] = var;
	}
	context.Restore();
	return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call

// @f4 0x14145fb30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:928
namespace ns_BGSGameScriptBasicEventHandler_lambda_00842126_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler(void* var, const void* a1, const void* a2);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint64_t f0;
    const void* f8;
    bool f10;
};
struct Inner1 {
    uint8_t pad[0x218];
    const void* vm;
};
struct Src {
    const Inner0* p0;
    const Inner1* p1;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x14145fb30
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_ActorValueInfo_BGSGameScriptBasicEventHandler(&tmp, src.p0->f8, src.p1->vm);
        tmp.Swap(arArgs.data[0]);
    }
    {
        bool b1 = src.p0->f10;
        Variable tmp(TypeInfo(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_00842126_operator_call

// @f4 0x14145fc70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1088
namespace ns_BGSGameScriptBasicEventHandler_lambda_f84effd3_operator_call {
struct HandlePolicy
{
    virtual void unknown000();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void* GetHandleForObject(uint64_t size, void* value);
};

struct IVirtualMachine
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108(void* value);
};

struct Inner
{
    uint8_t unknown000[0x208];
    HandlePolicy* allocator;
    uint8_t unknown210[0x8];
    IVirtualMachine* target;
};

struct Object
{
    Inner* inner;
};

int BGSGameScriptBasicEventHandler_lambda_f84effd3_operator_call(Object* object, void* apAlias)
{
    HandlePolicy* allocator = object->inner->allocator;
    void* allocated = allocator->GetHandleForObject(0xa0, apAlias);
    IVirtualMachine* target = object->inner->target;
    target->unknown108(allocated);
    return BSContainer::Continue;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_f84effd3_operator_call

// @f4 0x14145fce0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1102
namespace ns_BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call {
class BSFixedString;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class Fx>
    BSTThreadScrapFunction(Fx f) : std::function<F>(f, BSTThreadScrapSTLAllocator<void>()) {}
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern const BSFixedString sOnAliasInitEventC;    // sOnAliasInitEventC
extern const BSFixedString sOnAliasResetEventC;    // sOnAliasResetEventC

class BGSBaseAlias;

class GameVM
{
public:
    void SendEventToObjectAndRelated(uint64_t aHandle, const BSFixedString& arEventName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                                     const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& arFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };
}

namespace GameScript
{
    class BasicEventHandler;
}

// the alias lambda of BasicEventHandler: sends the alias init (and reset) events
struct AliasInitLambda
{
    BSContainer::ForEachResult BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(BGSBaseAlias* apAlias) const throw();

    GameScript::BasicEventHandler* pThis;
    const bool& rbReset;
};

namespace GameScript
{
    class BasicEventHandler
    {
    public:
        void* pUnk000;    // +0x000
        void* pUnk008;    // +0x008
        void* pUnk010;    // +0x010
        void* pUnk018;    // +0x018
        void* pUnk020;    // +0x020
        void* pUnk028;    // +0x028
        void* pUnk030;    // +0x030
        void* pUnk038;    // +0x038
        void* pUnk040;    // +0x040
        void* pUnk048;    // +0x048
        void* pUnk050;    // +0x050
        void* pUnk058;    // +0x058
        void* pUnk060;    // +0x060
        void* pUnk068;    // +0x068
        void* pUnk070;    // +0x070
        void* pUnk078;    // +0x078
        void* pUnk080;    // +0x080
        void* pUnk088;    // +0x088
        void* pUnk090;    // +0x090
        void* pUnk098;    // +0x098
        void* pUnk0A0;    // +0x0a0
        void* pUnk0A8;    // +0x0a8
        void* pUnk0B0;    // +0x0b0
        void* pUnk0B8;    // +0x0b8
        void* pUnk0C0;    // +0x0c0
        void* pUnk0C8;    // +0x0c8
        void* pUnk0D0;    // +0x0d0
        void* pUnk0D8;    // +0x0d8
        void* pUnk0E0;    // +0x0e0
        void* pUnk0E8;    // +0x0e8
        void* pUnk0F0;    // +0x0f0
        void* pUnk0F8;    // +0x0f8
        void* pUnk100;    // +0x100
        void* pUnk108;    // +0x108
        void* pUnk110;    // +0x110
        void* pUnk118;    // +0x118
        void* pUnk120;    // +0x120
        void* pUnk128;    // +0x128
        void* pUnk130;    // +0x130
        void* pUnk138;    // +0x138
        void* pUnk140;    // +0x140
        void* pUnk148;    // +0x148
        void* pUnk150;    // +0x150
        void* pUnk158;    // +0x158
        void* pUnk160;    // +0x160
        void* pUnk168;    // +0x168
        void* pUnk170;    // +0x170
        void* pUnk178;    // +0x178
        void* pUnk180;    // +0x180
        void* pUnk188;    // +0x188
        void* pUnk190;    // +0x190
        void* pUnk198;    // +0x198
        void* pUnk1A0;    // +0x1a0
        void* pUnk1A8;    // +0x1a8
        void* pUnk1B0;    // +0x1b0
        void* pUnk1B8;    // +0x1b8
        void* pUnk1C0;    // +0x1c0
        void* pUnk1C8;    // +0x1c8
        void* pUnk1D0;    // +0x1d0
        void* pUnk1D8;    // +0x1d8
        void* pUnk1E0;    // +0x1e0
        void* pUnk1E8;    // +0x1e8
        void* pUnk1F0;    // +0x1f0
        const GameVM* pGameVM;                              // +0x1f8
        void* pUnk200;                                      // +0x200
        BSScript::IObjectHandlePolicy* pHandlePolicy;       // +0x208
    };
}

// src: PC_PDB_2019 0x14145fce0
BSContainer::ForEachResult AliasInitLambda::BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(BGSBaseAlias* apAlias) const throw()
{
    uint64_t hAlias = pThis->pHandlePolicy->GetHandleForObject(0xa0, apAlias);
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, sOnAliasInitEventC, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    if (rbReset)
    {
        BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> kNoFilter;
        BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> kArgs(&BSScript::ZeroFunctionArguments);
        pThis->pGameVM->SendEventToObjectAndRelated(hAlias, sOnAliasResetEventC, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call

// @f4 0x14145ffd0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1212
namespace ns_BGSGameScriptBasicEventHandler_lambda_184a234d_operator_call {
union TypeInfo {
    unsigned long long encoding;
    unsigned kind;
    TypeInfo() {}
    explicit TypeInfo(unsigned raw) { encoding = 0; kind = raw; }
};
struct Variable { TypeInfo type; unsigned long long payload; };
struct Arguments { void* owner; Variable* values; };
struct Registry {
    void* GetVM() const {
        const char* base = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<void* const*>(base + 0x218);
    }
};
struct EventData {
    void* sender;
    void* reference;
    void* source;
    void* target;
    float position[4];
    float normal[4];
    unsigned material;
    unsigned index;
    bool active;
};
struct Event { Registry* registry; EventData* data; };
extern __declspec(thread) int etMemContextS;
extern void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Arguments*, unsigned);
extern void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(Variable*, void*, void*);
extern unsigned BSScript_TypeInfo_GetRawType(const TypeInfo*);
extern void BSScript_Variable_Cleanup(Variable*);

struct AllocationContext {
    int previous;
    void Enter() { previous = etMemContextS; etMemContextS = 18; }
    void Leave() { etMemContextS = previous; }
};

// Move the new value into the argument array and release the displaced value.
inline void Replace(Variable& dest, Variable& temporary) {
    TypeInfo incoming = temporary.type;
    temporary.type = dest.type;
    dest.type = incoming;
    unsigned long long payload = temporary.payload;
    temporary.payload = dest.payload;
    dest.payload = payload;
    BSScript_Variable_Cleanup(&temporary);
}
inline void MakeFloat(Variable& v, float input) {
    v.type = TypeInfo(4);
    v.payload = 0;
    float number = input;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 4) {
        unsigned bits;
        memcpy(&bits, &number, sizeof(bits));
        v.payload = bits;
    }
}
inline void MakeUnsigned(Variable& v, unsigned number) {
    v.type = TypeInfo(3);
    v.payload = 0;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 3) v.payload = number;
}
inline void MakeBool(Variable& v, bool enabled) {
    v.type = TypeInfo(5);
    v.payload = 0;
    if (BSScript_TypeInfo_GetRawType(&v.type) == 5) v.payload = enabled?1u:0u;
}

// Pack the event reference, position, normal and three scalar fields as script arguments.
bool BGSGameScriptBasicEventHandler_lambda_184a234d_operator_call(Event* event, Arguments* arArgs) {
    AllocationContext context;
    context.Enter();
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, 10);
    {
        Variable reference;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptBasicEventHandler(&reference, event->data->reference, event->registry->GetVM());
        Replace(arArgs->values[0], reference);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[0]);
        Replace(arArgs->values[1], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[1]);
        Replace(arArgs->values[2], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->position[2]);
        Replace(arArgs->values[3], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[0]);
        Replace(arArgs->values[4], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[1]);
        Replace(arArgs->values[5], value);
    }
    {
        Variable value;
        MakeFloat(value, event->data->normal[2]);
        Replace(arArgs->values[6], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->material);
        Replace(arArgs->values[7], value);
    }
    {
        Variable value;
        MakeBool(value, event->data->active);
        Replace(arArgs->values[8], value);
    }
    {
        Variable value;
        MakeUnsigned(value, event->data->index);
        Replace(arArgs->values[9], value);
    }
    context.Leave();
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_184a234d_operator_call

// @f4 0x141460590  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:1458
namespace ns_BGSGameScriptBasicEventHandler_lambda_de53ae05_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint32_t f0;
    uint32_t f4;
};
struct Src {
    const Inner0* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141460590
bool PackStruct(const Src& src, VarArray& arArgs) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, 2);
    {
        uint32_t v0 = src.p0->f0;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(arArgs.data[0]);
    }
    {
        uint32_t v1 = src.p0->f4;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(arArgs.data[1]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_de53ae05_operator_call

// @f4 0x1414606d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptBasicEventHandler_lambda_5e0556e4_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptBasicEventHandler_lambda_5e0556e4_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_5e0556e4_operator_call

// @f4 0x141460750  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptBasicEventHandler_lambda_5afbf860_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptBasicEventHandler_lambda_5afbf860_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_5afbf860_operator_call

// @f4 0x1414607d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptBasicEventHandler_lambda_97933dc8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptBasicEventHandler_lambda_97933dc8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_97933dc8_operator_call

// @f4 0x141460840  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void CreateStruct();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void BindNativeMethod();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk128();
    virtual void Unk130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk168();
    virtual void Unk170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_Actor_BGSGameScriptBasicEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x41: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x41, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x41, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_Actor_BGSGameScriptBasicEventHandler(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_Actor_BGSGameScriptBasicEventHandler

// @f4 0x141460ca0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod {

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_BGSMod_Attachment_Mod(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x90: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(const void* form, IVirtualMachine* arVM)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (arVM->GetScriptObjectType(0x90, typeInfo))
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer pnewObj;
        pnewObj.pointer = NULL;
        uint64_t handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x90, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!arVM->FindBoundObject(handle, className, false, pnewObj, false)
            && arVM->CreateObject(typeInfo->name, pnewObj) && pnewObj.pointer)
        {
            BSScript_Internal_BindCObject_BGSMod_Attachment_Mod(&pnewObj, form, arVM->GetObjectHandlePolicy(), arVM);
        }

        if (pnewObj.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        pnewObj.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod

// @f4 0x141460ed0  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeDesc() {}

    explicit TypeDesc(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        raw = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeDesc type;
    uint64_t data;

    Variable() : type(0) { data = 0; }
};

struct VariableValue {
    TypeDesc type;
    uint64_t data;
};

struct Info {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void* slot_07(uint32_t code, void* name);
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual bool slot_09(uint32_t code, ObjectTypeInfo** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual bool slot_17(void* key, ObjectTypeInfo** out);
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual bool slot_1f(void* handle, void* key, void* arg, ObjectTypeInfo** out, bool flag);
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual IObjectHandlePolicy* slot_33();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeDesc* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeDesc* result, ObjectTypeInfo** object, int flag);
Info* BSScript_TypeInfo_GetObjectTypeInfo(TypeDesc* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptBasicEventHandler(ObjectTypeInfo** object, void* name, IObjectHandlePolicy* factory, IVirtualMachine* context);
TypeDesc* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeDesc* result, Info* info, int flag);
void BSScript_Variable_Cleanup(VariableValue* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, ObjectTypeInfo** object);
int BSScript_Object_DecRef(ObjectTypeInfo* object);
void BSScript_Object_dtor(ObjectTypeInfo* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(ObjectTypeInfo* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler(void* name, IVirtualMachine* arVM)
{
    Variable result;
    if (name != 0) {
        ObjectTypeInfo* owner = 0;
        TypeDesc buffer;
        TypeDesc one;
        TypeDesc* source;
        if (arVM->slot_09(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeDesc type = *source;
        if (owner != 0)
            owner->DecRef();
        Info* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectTypeInfo* pnewObj = 0;
        void* handle = arVM->slot_33()->slot_07(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!arVM->slot_1f(handle, key, 0, &pnewObj, false)) {
            if (arVM->slot_17(&info->field_10, &pnewObj)) {
                if (pnewObj != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptBasicEventHandler(&pnewObj, name, arVM->slot_33(), arVM);
            }
        }
        if (pnewObj != 0) {
            TypeDesc other;
            TypeDesc newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            VariableValue old;
            old.type = result.type;
            result.type = newType;
            old.data = result.data;
            result.data = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        ReleaseObject(pnewObj);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptBasicEventHandler

// @f4 0x1414617b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_49f26e00_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptBasicEventHandler_lambda_49f26e00_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_49f26e00_operator_call

// @f4 0x1414617d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_49f26e00_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptBasicEventHandler_lambda_49f26e00_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_49f26e00_helper_func_cdecl

// @f4 0x141461800  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_680ea244_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptBasicEventHandler_lambda_680ea244_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_680ea244_operator_call

// @f4 0x141461850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_680ea244_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptBasicEventHandler_lambda_680ea244_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_680ea244_helper_func_cdecl

// @f4 0x141461910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_d6da2aba_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptBasicEventHandler_lambda_d6da2aba_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_d6da2aba_operator_call

// @f4 0x141461960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptBasicEventHandler_lambda_d6da2aba_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptBasicEventHandler_lambda_d6da2aba_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSGameScriptBasicEventHandler_lambda_d6da2aba_helper_func_cdecl

// @f4 0x1414619c0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
    void* payload;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* shared;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSGameScriptBasicEventHandler(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->uiRefCount));
    }
    if (arVM->vtable->probe(arVM, &held->payload, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptBasicEventHandler

// @f4 0x141461a90  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler {

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct Object {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    Object* data;  // 00
};

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct IVirtualMachine : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler(Owner* owner, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (arVM->Lookup(&object->name, &index)) {
        void* item = akHandlePolicy->Find(0, akCObj);
        if (akHandlePolicy->IsValidIndex(index, item) || item == akHandlePolicy->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptBasicEventHandler

// @f4 0x141461b60  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSMod_Attachment_Mod {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSMod_Attachment_Mod(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->value, &id)) {
        void* handle = akHandlePolicy->vm07(0x90, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSMod_Attachment_Mod

// @f4 0x141461c30  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptBasicEventHandler {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* akCObj, BSScript::IObjectHandlePolicy* akHandlePolicy,
                              BSScript::IVirtualMachine* arVM)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (arVM->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = akHandlePolicy->GetHandleForObject(0x6b, akCObj);
        if (akHandlePolicy->HandleIsType(typeId, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptBasicEventHandler

// @f4 0x141461d00  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler {
struct ObjectTypeInfo
{
    virtual void* destroy(uint32_t flags);
    uint32_t uiRefCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Object
{
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Wrapper
{
    Object* node;
};

struct IObjectHandlePolicy
{
    virtual void slot_00();
    virtual bool HandleIsType(uint32_t value, void* item);
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void* EmptyHandle();
    virtual void* GetHandleForObject(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct IVirtualMachine
{
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool GetTypeIDForScriptObject(void* key, uint32_t* result);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void CreateStruct();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void BindNativeMethod();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_128();
    virtual void slot_130();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_168();
    virtual void slot_170();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler(Wrapper* wrapper, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->pType) {
        shared = wrapper->node->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->uiRefCount));
    }
    if (arVM->GetTypeIDForScriptObject(&shared->field_10, &value)) {
        void* item = akHandlePolicy->GetHandleForObject(0x40, akCObj);
        if (akHandlePolicy->HandleIsType(value, item) || item == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptBasicEventHandler

// @f4 0x141461dd0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x62, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_ActorValueInfo_BGSGameScriptBasicEventHandler

// @f4 0x141461ea0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;   // +0x08
    int pad0c;
    void* sName;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    ObjectTypeInfo* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct IObjectHandlePolicy {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct IVirtualMachine {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler(PayloadLink** self, void* akCObj, IObjectHandlePolicy* akHandlePolicy,
                   IVirtualMachine* arVM)
{
    int id = 0;
    ObjectTypeInfo* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (arVM->vm12(&held->sName, &id)) {
        void* handle = akHandlePolicy->vm07(0x4, akCObj);
        if (akHandlePolicy->vm01(id, handle) || handle == akHandlePolicy->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptBasicEventHandler

// @f4 0x141463d10  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638 {
// The stored callable (std::_Func_impl for the captured lambda) lives on the
// thread's scrap heap.  src: RTTI (the lambda's _Func_impl vtable).
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_ebb41638[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, unsigned int bytes, unsigned int align);
}

// The two words captured by the lambda.  src: RTTI
struct CapturedState {
    void* first;
    void* second;
};

// The empty per-thread scrap allocator.  src: RTTI
struct ScrapAllocator {
    ScrapAllocator() {}
    ~ScrapAllocator() {}
};

// One allocated callable: vptr, captured state and the empty allocator.
struct StoredCallback {
    StoredCallback(const CapturedState& value, const ScrapAllocator& alloc)
        : vtable(std_Func_impl_vftable_lambda_ebb41638), captured(value), allocator(alloc)
    {
    }
    void* vtable;
    CapturedState captured;
    ScrapAllocator allocator;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638_target {
    void* field0;
    void* field8;
    void* field10;
    StoredCallback* callback;
};

BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638_target* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638_target* self, const CapturedState* aFunc)
{
    __declspec(align(16)) CapturedState value = *aFunc;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0x20, 8);
    if (memory)
        self->callback = new (memory) StoredCallback(value, ScrapAllocator());
    else
        self->callback = 0;
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_ebb41638

// @f4 0x141464100  bscore/bstscrapfunction.h:74
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptBasicEventHandler {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_GameScript_SingleSimpleArgument[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_GameScript_SingleSimpleArgument), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& aFunc)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(aFunc);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptBasicEventHandler

// @f4 0x141464d20  bscore/bstscrapfunction.h:51
namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleSimpleArgument {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_GameScript_SingleSimpleArgument[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint8_t field00;
    uint8_t unknown01[0x7];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_GameScript_SingleSimpleArgument), callable(source) {}
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& arFunctor)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(arFunctor);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleSimpleArgument

// @f4 0x141464dd0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_2311f1ee {
struct Item;
struct Visitor;

uint32_t BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(Visitor* visitor, Item* item);

struct ItemArray
{
    Item** entries;
    uint8_t reserved[8];
    uint32_t count;

    Item** GetIterator(uint32_t index)
    {
        Item** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_2311f1ee(Visitor* visitor);
};

// Calls the visitor on each item; stops at the first result other than 1 and returns it.
uint32_t ItemArray::BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_2311f1ee(Visitor* functor)
{
    Item** begin = GetIterator(0);
    Item** end = GetIterator(count);
    Item** current = begin;
    uint32_t result = 1;
    while (current != end)
    {
        result = BGSGameScriptBasicEventHandler_lambda_2311f1ee_operator_call(functor, *current);
        if (result != 1)
        {
            break;
        }
        ++current;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_2311f1ee

// @f4 0x141464e40  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_f84effd3 {
struct Item;
struct Record;

struct HandlePolicy
{
    typedef Record* (*CreateRecord)(HandlePolicy*, uint32_t, Item*);
    CreateRecord* dispatch;
};

struct IVirtualMachine
{
    typedef void (*StoreRecord)(IVirtualMachine*, Record*);
    StoreRecord* dispatch;
};

struct BasicEventHandler
{
    unsigned char state[0x208];
    HandlePolicy* rHandlePolicy;
    void* rObjectBindPolicy;
    IVirtualMachine* pVM;
};

struct RecordVisitor
{
    BasicEventHandler* services;

    void Visit(Item* item)
    {
        HandlePolicy* factory = services->rHandlePolicy;
        Record* record = factory->dispatch[7](factory, 0xa0, item);
        IVirtualMachine* sink = services->pVM;
        sink->dispatch[33](sink, record);
    }
};

struct ItemArray
{
    Item** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Item** GetIterator(uint32_t index) const
    {
        Item** position = 0;
        if (count)
        {
            position = entries + index;
        }
        return position;
    }
};

uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_f84effd3(const ItemArray* items, RecordVisitor* functor)
{
    Item** begin = items->GetIterator(0);
    Item** end = items->GetIterator(items->count);
    for (; begin != end; ++begin)
    {
        functor->Visit(*begin);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_f84effd3

// @f4 0x141465ef0  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_20bd48cc {
// Installs a cached callback by allocating a _Func_impl-style wrapper for a
// lambda closure.  src: RTTI (vtable of std::_Func_impl over
// <lambda_20bd48cc4695620b1b9bf55287c67586>)
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_20bd48cc[];
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* allocator, uint32_t bytes, uint32_t alignment);
}

typedef volatile uint32_t shared_word;

struct CallableObj {
    uint64_t callable0;
    uint64_t callable1;
};

struct FuncImplStorage {
    void* vftable;
    CallableObj callable;
    void* allocator;
};

struct CallbackHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImplStorage* callback;
};

void std_Func_class_Reset_alloc_lambda_20bd48cc(CallbackHolder* self, CallableObj* _Val)
{
    CallbackHolder* holder = self;
    CallableObj* captured = _Val;
    uint32_t scratch = 0;
    *(shared_word*)&scratch = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    const uint32_t bytes = sizeof(FuncImplStorage);
    FuncImplStorage* stored = static_cast<FuncImplStorage*>(ScrapHeap_Allocate(heap, bytes, bytes - 0x18));
    if (stored) {
        stored->vftable = &std_Func_impl_vftable_lambda_20bd48cc;
        stored->callable = *captured;
        holder->callback = stored;
    } else {
        holder->callback = nullptr;
    }
    (void)scratch;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_20bd48cc

// @f4 0x141466030  VC/functional:515
namespace ns_std_Func_class_Reset_alloc_lambda_2f5dbdab {
// The stored callback target for a std::function<bool(BSScrapArray<BSScript::Variable>&)>
// keeps its callable and allocator in a heap block taken from the engine's per-thread
// scrap memory.  src: RTTI (the target's vtable is std::_Func_impl with
// BSTThreadScrapSTLAllocator and the BSScrapArray argument).

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" char std_Func_impl_vftable_lambda_2f5dbdab;

extern "C" void MemoryManager_UpdateInitState(void* memory, uint32_t* state);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* memory);
extern "C" void* ScrapHeap_Allocate(void* memory, uint64_t size, uint64_t align);

// Returns this thread's scrap memory, creating the shared one on first use.
inline void* GetScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

// Allocator for the stored callback target: the block comes from the scrap heap.
template <class T>
class ScrapFunctionAllocator {
public:
    ScrapFunctionAllocator() {}
    ~ScrapFunctionAllocator() {}
    template <class U>
    ScrapFunctionAllocator(const ScrapFunctionAllocator<U>&)
    {
    }
    T* allocate(uint64_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate(GetScrapHeap(), count * sizeof(T), 8));
    }
    void deallocate(T*, uint64_t) {}
};

// The two words a callback captures.
struct ScrapFunctionTarget {
    void* first;
    void* second;
};

// One allocated callback target: its vtable, the captured words and its allocator.
struct ScrapFunctionImpl {
    ScrapFunctionImpl(const ScrapFunctionTarget& value, const ScrapFunctionAllocator<ScrapFunctionImpl>& alloc)
        : vtable(&std_Func_impl_vftable_lambda_2f5dbdab), target(value), allocator(alloc)
    {
    }
    void* vtable;
    ScrapFunctionTarget target;
    ScrapFunctionAllocator<ScrapFunctionImpl> allocator;
};

// The function object: inline storage first, the allocated target at 0x18.
struct ScrapFunctionHolder {
    void* inlineStorage[3];
    ScrapFunctionImpl* impl;
};

void std_Func_class_Reset_alloc_lambda_2f5dbdab(ScrapFunctionHolder* holder, const ScrapFunctionTarget* _Val, ScrapFunctionAllocator<void> _Ax)
{
    void* memory = 0;
    ScrapFunctionImpl* impl = 0;
    if (sizeof(ScrapFunctionImpl) <= sizeof(holder->inlineStorage)) {
        memory = holder->inlineStorage;
        impl = ::new (memory) ScrapFunctionImpl(*_Val, _Ax);
    } else {
        ScrapFunctionAllocator<ScrapFunctionImpl> allocator = _Ax;
        memory = allocator.allocate(1);
        impl = ::new (memory) ScrapFunctionImpl(*_Val, allocator);
    }
    holder->impl = impl;
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_2f5dbdab

// @f4 0x141468000
namespace ns_BSTEventSink_BGSLocationLoadedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSLocationLoadedEvent;

// src: RTTI (BSTEventSink<BGSLocationLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSLocationLoadedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSLocationLoadedEvent>::BSTEventSink_BGSLocationLoadedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSLocationLoadedEvent_scalar_deleting_dtor

// @f4 0x141468050
namespace ns_BSTEventSink_BGSOnPlayerCompanionDismiss_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCompanionDismiss;

// src: RTTI (BSTEventSink<BGSOnPlayerCompanionDismiss>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerCompanionDismiss_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCompanionDismiss>::BSTEventSink_BGSOnPlayerCompanionDismiss_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerCompanionDismiss_scalar_deleting_dtor

// @f4 0x1414680a0
namespace ns_BSTEventSink_BGSOnPlayerCreateRobotEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerCreateRobotEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerCreateRobotEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerCreateRobotEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerCreateRobotEvent>::BSTEventSink_BGSOnPlayerCreateRobotEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerCreateRobotEvent_scalar_deleting_dtor

// @f4 0x1414680f0
namespace ns_BSTEventSink_BGSOnPlayerEnterVertibirdEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerEnterVertibirdEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerEnterVertibirdEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerEnterVertibirdEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerEnterVertibirdEvent>::BSTEventSink_BGSOnPlayerEnterVertibirdEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerEnterVertibirdEvent_scalar_deleting_dtor

// @f4 0x141468140
namespace ns_BSTEventSink_BGSOnPlayerFallLongDistances_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerFallLongDistances;

// src: RTTI (BSTEventSink<BGSOnPlayerFallLongDistances>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerFallLongDistances_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerFallLongDistances>::BSTEventSink_BGSOnPlayerFallLongDistances_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerFallLongDistances_scalar_deleting_dtor

// @f4 0x141468190
namespace ns_BSTEventSink_BGSOnPlayerFireWeaponEvent_scalar_deleting_dtor {
struct BGSOnPlayerFireWeaponEvent;

template <class Event>
struct BSTEventSink {
    const void* const* dispatch;
};

typedef BSTEventSink<BGSOnPlayerFireWeaponEvent> PlayerFireEventSink;

extern const void* const BSTEventSink_BGSOnPlayerFireWeaponEvent_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: RTTI (the player fire event sink) and the optional storage release in its deleting destructor.
PlayerFireEventSink* DestroyPlayerFireEventSink(PlayerFireEventSink* sink, uint32_t flags)
{
    sink->dispatch = BSTEventSink_BGSOnPlayerFireWeaponEvent_vftable;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerFireWeaponEvent_scalar_deleting_dtor

// @f4 0x1414681e0
namespace ns_BSTEventSink_BGSOnPlayerHealTeammateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerHealTeammateEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerHealTeammateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerHealTeammateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerHealTeammateEvent>::BSTEventSink_BGSOnPlayerHealTeammateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerHealTeammateEvent_scalar_deleting_dtor

// @f4 0x141468230
namespace ns_BSTEventSink_BGSOnPlayerModArmorWeaponEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerModArmorWeaponEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerModArmorWeaponEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerModArmorWeaponEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerModArmorWeaponEvent>::BSTEventSink_BGSOnPlayerModArmorWeaponEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerModArmorWeaponEvent_scalar_deleting_dtor

// @f4 0x141468280
namespace ns_BSTEventSink_BGSOnPlayerModRobotEvent_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct BGSOnPlayerModRobotEvent;

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Deleting destructor of the robot-mod event sink: destroys it and frees it when asked to.
BSTEventSink<BGSOnPlayerModRobotEvent>* BSTEventSink_BGSOnPlayerModRobotEvent_scalar_deleting_dtor(BSTEventSink<BGSOnPlayerModRobotEvent>* sink, uint32_t flags)
{
    sink->BSTEventSink<BGSOnPlayerModRobotEvent>::~BSTEventSink();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), sink, false);
    return sink;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerModRobotEvent_scalar_deleting_dtor

// @f4 0x1414682d0
namespace ns_BSTEventSink_BGSOnPlayerSwimmingEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerSwimmingEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerSwimmingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerSwimmingEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerSwimmingEvent>::BSTEventSink_BGSOnPlayerSwimmingEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerSwimmingEvent_scalar_deleting_dtor

// @f4 0x141468320
namespace ns_BSTEventSink_BGSOnPlayerUseWorkBenchEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnPlayerUseWorkBenchEvent;

// src: RTTI (BSTEventSink<BGSOnPlayerUseWorkBenchEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnPlayerUseWorkBenchEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnPlayerUseWorkBenchEvent>::BSTEventSink_BGSOnPlayerUseWorkBenchEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnPlayerUseWorkBenchEvent_scalar_deleting_dtor

// @f4 0x141468370
namespace ns_BSTEventSink_BGSOnSpeechChallengeAvailable_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSOnSpeechChallengeAvailable;

// src: RTTI (BSTEventSink<BGSOnSpeechChallengeAvailable>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSOnSpeechChallengeAvailable_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSOnSpeechChallengeAvailable>::BSTEventSink_BGSOnSpeechChallengeAvailable_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSOnSpeechChallengeAvailable_scalar_deleting_dtor

// @f4 0x1414683c0
namespace ns_BSTEventSink_Workshop_ItemGrabbedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemGrabbedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemGrabbedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemGrabbedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemGrabbedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemGrabbedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemGrabbedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemGrabbedEvent_scalar_deleting_dtor

// @f4 0x141468410
namespace ns_BSTEventSink_Workshop_ItemMovedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemMovedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemMovedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemMovedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemMovedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemMovedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemMovedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemMovedEvent_scalar_deleting_dtor

// @f4 0x141468460
namespace ns_BSTEventSink_Workshop_ItemRepairedEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace Workshop {
    struct ItemRepairedEvent;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UItemRepairedEvent@Workshop@@@@)
template <>
class BSTEventSink<Workshop::ItemRepairedEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<Workshop::ItemRepairedEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<Workshop::ItemRepairedEvent>* object, unsigned int flags)
{
    object->BSTEventSink<Workshop::ItemRepairedEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_Workshop_ItemRepairedEvent_scalar_deleting_dtor

// @f4 0x1414684b0
namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyTransmitterDetectionEvent {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct PipboyTransmitterDetectionSink
{
    const void* const* dispatch;
    PipboyTransmitterDetectionSink* BSTEventSink_scalar_deleting_dtor_RadioManager(uint32_t flags);
};

extern const void* const BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent_vftable[];

PipboyTransmitterDetectionSink* PipboyTransmitterDetectionSink::BSTEventSink_scalar_deleting_dtor_RadioManager(uint32_t flags)
{
    dispatch = BSTEventSink_RadioManager_PipboyTransmitterDetectionEvent_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PipboyTransmitterDetectionEvent

// @f4 0x141468500
namespace ns_BSTEventSink_Workshop_PowerOffEvent_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_Workshop_PowerOffEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_Workshop_PowerOffEvent_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_Workshop_PowerOffEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_Workshop_PowerOffEvent_scalar_deleting_dtor

// @f4 0x141468550
namespace ns_BSTEventSink_Workshop_PowerOnEvent_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_Workshop_PowerOnEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_Workshop_PowerOnEvent_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_Workshop_PowerOnEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_Workshop_PowerOnEvent_scalar_deleting_dtor

// @f4 0x1414685a0
namespace ns_BSTEventSink_TESActivateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActivateEvent;

// src: RTTI (BSTEventSink<TESActivateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESActivateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESActivateEvent>::BSTEventSink_TESActivateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESActivateEvent_scalar_deleting_dtor

// @f4 0x1414685f0
namespace ns_BSTEventSink_TESActiveEffectApplyRemoveEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActiveEffectApplyRemoveEvent;

// src: RTTI (BSTEventSink<TESActiveEffectApplyRemoveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESActiveEffectApplyRemoveEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESActiveEffectApplyRemoveEvent>::BSTEventSink_TESActiveEffectApplyRemoveEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESActiveEffectApplyRemoveEvent_scalar_deleting_dtor

// @f4 0x141468640
namespace ns_BSTEventSink_TESActorLocationChangeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESActorLocationChangeEvent;

// src: RTTI (BSTEventSink<TESActorLocationChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESActorLocationChangeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESActorLocationChangeEvent>::BSTEventSink_TESActorLocationChangeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESActorLocationChangeEvent_scalar_deleting_dtor

// @f4 0x141468690
namespace ns_BSTEventSink_TESBookReadEvent_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESBookReadEvent;

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ReceiveEvent(const Event& event, void* source);
};

struct BookReadSink : BSTEventSink<TESBookReadEvent>
{
    BookReadSink* BSTEventSink_TESBookReadEvent_scalar_deleting_dtor(uint32_t flags);
};

BookReadSink* BookReadSink::BSTEventSink_TESBookReadEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<TESBookReadEvent>::~BSTEventSink();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }

    return this;
}
}   // namespace ns_BSTEventSink_TESBookReadEvent_scalar_deleting_dtor

// @f4 0x1414686e0
namespace ns_BSTEventSink_TESCellAttachDetachEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCellAttachDetachEvent;

// src: RTTI (BSTEventSink<TESCellAttachDetachEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCellAttachDetachEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCellAttachDetachEvent>::BSTEventSink_TESCellAttachDetachEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCellAttachDetachEvent_scalar_deleting_dtor

// @f4 0x141468730
namespace ns_BSTEventSink_TESCellFullyLoadedEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<TESCellFullyLoadedEvent>.  src: RTTI
extern const void* const BSTEventSink_TESCellFullyLoadedEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for BSTEventSink<TESCellFullyLoadedEvent>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTEventSink_TESCellFullyLoadedEvent_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - BSTEventSink<TESCellFullyLoadedEvent>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTEventSink_TESCellFullyLoadedEvent_scalar_deleting_dtor(uint32_t flags)
{
    vftable = BSTEventSink_TESCellFullyLoadedEvent_vftable;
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
}   // namespace ns_BSTEventSink_TESCellFullyLoadedEvent_scalar_deleting_dtor

// @f4 0x141468780
namespace ns_BSTEventSink_TESCombatEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCombatEvent;

// src: RTTI (BSTEventSink<TESCombatEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCombatEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCombatEvent>::BSTEventSink_TESCombatEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCombatEvent_scalar_deleting_dtor

// @f4 0x1414687d0
namespace ns_BSTEventSink_TESCommandModeCompleteCommandEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeCompleteCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeCompleteCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCommandModeCompleteCommandEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeCompleteCommandEvent>::BSTEventSink_TESCommandModeCompleteCommandEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCommandModeCompleteCommandEvent_scalar_deleting_dtor

// @f4 0x141468820
namespace ns_BSTEventSink_TESCommandModeGiveCommandEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESCommandModeGiveCommandEvent;

// src: RTTI (BSTEventSink<TESCommandModeGiveCommandEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESCommandModeGiveCommandEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESCommandModeGiveCommandEvent>::BSTEventSink_TESCommandModeGiveCommandEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESCommandModeGiveCommandEvent_scalar_deleting_dtor

// @f4 0x141468870
namespace ns_BSTEventSink_TESConsciousnessEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* BSTEventSink_TESConsciousnessEvent_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ConsciousnessEventSink
{
    const void** vtable;

    ConsciousnessEventSink* BSTEventSink_TESConsciousnessEvent_scalar_deleting_dtor(uint8_t deleteFlags);
};

ConsciousnessEventSink* ConsciousnessEventSink::BSTEventSink_TESConsciousnessEvent_scalar_deleting_dtor(uint8_t deleteFlags)
{
    vtable = BSTEventSink_TESConsciousnessEvent_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_TESConsciousnessEvent_scalar_deleting_dtor

// @f4 0x1414688c0
namespace ns_BSTEventSink_TESDeferredKillEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESDeferredKillEvent;

// src: RTTI (BSTEventSink<TESDeferredKillEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESDeferredKillEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESDeferredKillEvent>::BSTEventSink_TESDeferredKillEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESDeferredKillEvent_scalar_deleting_dtor

// @f4 0x141468910
namespace ns_BSTEventSink_TESEnterBleedoutEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterBleedoutEvent;

// src: RTTI (BSTEventSink<TESEnterBleedoutEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESEnterBleedoutEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterBleedoutEvent>::BSTEventSink_TESEnterBleedoutEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESEnterBleedoutEvent_scalar_deleting_dtor

// @f4 0x141468960
namespace ns_BSTEventSink_TESEnterSneakingEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEnterSneakingEvent;

// src: RTTI (BSTEventSink<TESEnterSneakingEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESEnterSneakingEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESEnterSneakingEvent>::BSTEventSink_TESEnterSneakingEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESEnterSneakingEvent_scalar_deleting_dtor

// @f4 0x1414689b0
namespace ns_BSTEventSink_TESEscortWaitStartEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStartEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStartEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESEscortWaitStartEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStartEvent>::BSTEventSink_TESEscortWaitStartEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESEscortWaitStartEvent_scalar_deleting_dtor

// @f4 0x141468a00
namespace ns_BSTEventSink_TESEscortWaitStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESEscortWaitStopEvent;

// src: RTTI (BSTEventSink<TESEscortWaitStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESEscortWaitStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESEscortWaitStopEvent>::BSTEventSink_TESEscortWaitStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESEscortWaitStopEvent_scalar_deleting_dtor

// @f4 0x141468a50
namespace ns_BSTEventSink_TESExitFurnitureEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESExitFurnitureEvent;

// src: RTTI (BSTEventSink<TESExitFurnitureEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESExitFurnitureEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESExitFurnitureEvent>::BSTEventSink_TESExitFurnitureEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESExitFurnitureEvent_scalar_deleting_dtor

// @f4 0x141468aa0
namespace ns_BSTEventSink_TESGrabReleaseEvent_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct TESGrabReleaseEvent;


// Receiver of one event type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// A sink for grab/release events.
class GrabReleaseSink : public BSTEventSink<TESGrabReleaseEvent>
{
public:
    int ProcessEvent(const TESGrabReleaseEvent& event, BSTEventSource<TESGrabReleaseEvent>* source);

    GrabReleaseSink* BSTEventSink_TESGrabReleaseEvent_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: tears down to the sink interface and frees the object when asked to.
GrabReleaseSink* GrabReleaseSink::BSTEventSink_TESGrabReleaseEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<TESGrabReleaseEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTEventSink_TESGrabReleaseEvent_scalar_deleting_dtor

// @f4 0x141468af0
namespace ns_BSTEventSink_TESLimbCrippleEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLimbCrippleEvent;

// src: RTTI (BSTEventSink<TESLimbCrippleEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESLimbCrippleEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESLimbCrippleEvent>::BSTEventSink_TESLimbCrippleEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESLimbCrippleEvent_scalar_deleting_dtor

// @f4 0x141468b40
namespace ns_BSTEventSink_TESLockChangedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESLockChangedEvent;

// src: RTTI (BSTEventSink<TESLockChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESLockChangedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESLockChangedEvent>::BSTEventSink_TESLockChangedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESLockChangedEvent_scalar_deleting_dtor

// @f4 0x141468b90
namespace ns_BSTEventSink_TESObjectLoadedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectLoadedEvent;

// src: RTTI (BSTEventSink<TESObjectLoadedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESObjectLoadedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectLoadedEvent>::BSTEventSink_TESObjectLoadedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESObjectLoadedEvent_scalar_deleting_dtor

// @f4 0x141468be0
namespace ns_BSTEventSink_TESObjectREFRTranslationEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESObjectREFRTranslationEvent;

// src: RTTI (BSTEventSink<TESObjectREFRTranslationEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESObjectREFRTranslationEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESObjectREFRTranslationEvent>::BSTEventSink_TESObjectREFRTranslationEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESObjectREFRTranslationEvent_scalar_deleting_dtor

// @f4 0x141468c30
namespace ns_BSTEventSink_TESOnPCDialogueTargetEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESOnPCDialogueTargetEvent;

// src: RTTI (BSTEventSink<TESOnPCDialogueTargetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESOnPCDialogueTargetEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESOnPCDialogueTargetEvent>::BSTEventSink_TESOnPCDialogueTargetEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESOnPCDialogueTargetEvent_scalar_deleting_dtor

// @f4 0x141468c80
namespace ns_BSTEventSink_TESPickpocketFailedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPickpocketFailedEvent;

// src: RTTI (BSTEventSink<TESPickpocketFailedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESPickpocketFailedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPickpocketFailedEvent>::BSTEventSink_TESPickpocketFailedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESPickpocketFailedEvent_scalar_deleting_dtor

// @f4 0x141468cd0
namespace ns_BSTEventSink_TESQuestInitEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestInitEvent;

// src: RTTI (BSTEventSink<TESQuestInitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESQuestInitEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestInitEvent>::BSTEventSink_TESQuestInitEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESQuestInitEvent_scalar_deleting_dtor

// @f4 0x141468d20
namespace ns_BSTEventSink_TESResetEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESResetEvent;

// src: RTTI (BSTEventSink<TESResetEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESResetEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESResetEvent>::BSTEventSink_TESResetEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESResetEvent_scalar_deleting_dtor

// @f4 0x141468d70
namespace ns_BSTEventSink_TESSellEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSellEvent;

// src: RTTI (BSTEventSink<TESSellEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSellEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSellEvent>::BSTEventSink_TESSellEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSellEvent_scalar_deleting_dtor

// @f4 0x141468dc0
namespace ns_BSTEventSink_TESSwitchRaceCompleteEvent_scalar_deleting_dtor {
struct TESSwitchRaceCompleteEvent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event& event) = 0;

    BSTEventSink* BSTEventSink_TESSwitchRaceCompleteEvent_scalar_deleting_dtor(uint32_t flags);
};

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Scalar deleting destructor: destroys the sink and frees it when bit 0 of the flags is set.
template <class Event>
BSTEventSink<Event>* BSTEventSink<Event>::BSTEventSink_TESSwitchRaceCompleteEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<Event>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(this);
    }
    return this;
}

template class BSTEventSink<TESSwitchRaceCompleteEvent>;
}   // namespace ns_BSTEventSink_TESSwitchRaceCompleteEvent_scalar_deleting_dtor

// @f4 0x141468e10
namespace ns_BSTEventSink_TESTrapHitEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTrapHitEvent;

// src: RTTI (BSTEventSink<TESTrapHitEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESTrapHitEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESTrapHitEvent>::BSTEventSink_TESTrapHitEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESTrapHitEvent_scalar_deleting_dtor

// @f4 0x141468e60
namespace ns_BSTEventSink_WorkshopNPCTransferEvent_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct WorkshopNPCTransferEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* BSTEventSink_WorkshopNPCTransferEvent_scalar_deleting_dtor(uint32_t deletionFlags);
};

template <>
BSTEventSink<WorkshopNPCTransferEvent>*
BSTEventSink<WorkshopNPCTransferEvent>::BSTEventSink_WorkshopNPCTransferEvent_scalar_deleting_dtor(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_WorkshopNPCTransferEvent_scalar_deleting_dtor

// @f4 0x141468eb0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_00842126 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_00842126(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_00842126

// @f4 0x141468f00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bc91e0e {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_0bc91e0e(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0bc91e0e

// @f4 0x141468f50
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_184a234d {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_184a234d(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_184a234d

// @f4 0x141468fa0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1a447c76 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_1a447c76(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1a447c76

// @f4 0x141468ff0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1e19f6a5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_1e19f6a5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1e19f6a5

// @f4 0x141469040
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_20bd48cc {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_20bd48cc(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_20bd48cc

// @f4 0x141469090
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2111e863 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSScrapArray[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_lambda_2111e863(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_lambda_2111e863(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSScrapArray;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2111e863

// @f4 0x1414690e0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2f5dbdab {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_2f5dbdab(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_2f5dbdab

// @f4 0x141469130
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_88f19725 {
// Deleting destructor (vtable slot 5) of the std::function implementation that holds a script-variable callback
// lambda with the thread scrap allocator: resets the object to std::_Func_base and frees it to the game heap when
// asked to.  The derived class is a stand-in for the std::_Func_impl specialisation (the lambda type is unnamed).

template <class T>
class BSScrapArray;  // src: RTTI

namespace BSScript
{
	class Variable;  // src: RTTI
}

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> VariableCallbackBase;

template <class Callable>
class ScrapFuncImpl : public VariableCallbackBase
{
public:
	ScrapFuncImpl() {}

	virtual VariableCallbackBase* _Copy(void* a_where);
	virtual VariableCallbackBase* _Move(void* a_where);
	virtual bool _Do_call(BSScrapArray<BSScript::Variable>& a_args);
	virtual const std::type_info& _Target_type() const;
	virtual void _Delete_this(bool a_dealloc);
	virtual const void* _Get() const;

	static void operator delete(void* a_memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(a_memory, false);
	}
};

// Instantiating the constructor emits the vtable and with it the deleting destructor.
template ScrapFuncImpl<void>::ScrapFuncImpl();
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_88f19725

// @f4 0x141469180
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_92df1e71 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_92df1e71(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_92df1e71

// @f4 0x1414691d0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a7f34831 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_a7f34831(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a7f34831

// @f4 0x141469220
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba86ef1f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ba86ef1f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ba86ef1f

// @f4 0x141469270
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c442c15a {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c442c15a(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c442c15a

// @f4 0x1414692c0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_de53ae05 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_de53ae05(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_de53ae05

// @f4 0x141469310
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ebb41638 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ebb41638(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ebb41638

// @f4 0x141469360
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ebeec7fc {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_ebeec7fc(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ebeec7fc

// @f4 0x1414693b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eccc8916 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_eccc8916(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_eccc8916

// @f4 0x141469400
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_bool {
struct MemoryManager;
struct ScriptArgumentResolverOperations;

struct ScriptArgumentResolver
{
    const ScriptArgumentResolverOperations* operations;
};

extern const ScriptArgumentResolverOperations std_Func_base_vftable_BSScrapArray;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ScriptArgumentResolver* std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_bool(ScriptArgumentResolver* resolver, unsigned int flags)
{
    resolver->operations = &std_Func_base_vftable_BSScrapArray;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resolver, false);
    }
    return resolver;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_obj_GameScript_SingleSimpleArgument_bool

// @f4 0x141469450
namespace ns_GameScript_BasicEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_BasicEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_BasicEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_BasicEventHandler_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_BasicEventHandler_scalar_deleting_dtor

// @f4 0x1414694b0  bsscript/bsscripttypetraitsobject.inl:349
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(void* apThis);

void* BSScript_TypeTraits_BGSMod_Attachment_Mod_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSMod_Attachment_Mod(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_CreateVarFromValue

// @f4 0x1414694d0  bsscript/bsscripttypetraitsobject.inl:371
namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSGameScriptBasicEventHandler {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSGameScriptBasicEventHandler(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 144, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSMod_Attachment_Mod_QTypeInfo_BGSGameScriptBasicEventHandler

// @f4 0x141469550  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_00842126 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_00842126;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_00842126f1bbffa3508825ec58c727d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_00842126_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_00842126;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_00842126

// @f4 0x1414695d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0bc91e0e {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_lambda_0bc91e0e[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	void* f0;
	void* f8;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_lambda_0bc91e0e), kCallable(a) {}
};

void* std_Func_impl_Copy_lambda_0bc91e0e(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0bc91e0e

// @f4 0x141469650  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_184a234d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_184a234d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_184a234d8f4f5896e118ec502d1c0a8a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_184a234d_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_184a234d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_184a234d

// @f4 0x1414696d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_1a447c76 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1a447c76;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1a447c76d8c737033622fe11b6950011>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1a447c76_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1a447c76;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_1a447c76

// @f4 0x141469750  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_1e19f6a5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1e19f6a5;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1e19f6a5_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1e19f6a5;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_1e19f6a5

// @f4 0x1414697d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_20bd48cc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_20bd48cc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_20bd48cc4695620b1b9bf55287c67586>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_20bd48cc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_20bd48cc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_20bd48cc

// @f4 0x141469850  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2111e863 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2111e863;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2111e863258cf77e7ca2cbf1665b88c4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2111e863_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2111e863;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2111e863

// @f4 0x1414698d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_2f5dbdab {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2f5dbdab;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5dbdab527b375862b772755a0f8758>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5dbdab_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2f5dbdab;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_2f5dbdab

// @f4 0x141469950  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_88f19725 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_88f19725;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_88f19725b3d7fe760b64ee2fd2821de0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_88f19725_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_88f19725;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_88f19725

// @f4 0x1414699d0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_92df1e71 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_92df1e71;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_92df1e715e43ea341101b09934dbe1ee>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_92df1e71_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_92df1e71;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_92df1e71

// @f4 0x141469a50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a7f34831 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_a7f34831;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a7f34831f1a4f8719fb3c49ce8627133>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_a7f34831_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_a7f34831;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a7f34831

// @f4 0x141469ad0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ba86ef1f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ba86ef1f;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ba86ef1f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ba86ef1f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ba86ef1f

// @f4 0x141469b50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c442c15a {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_c442c15a;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c442c15a60c255d7a2bd9f9d1c05158d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_c442c15a_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_c442c15a;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c442c15a

// @f4 0x141469bd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_de53ae05 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_de53ae05;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de53ae0526549b9b00c33bdb878e18ca>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_de53ae05_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_de53ae05;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_de53ae05

// @f4 0x141469c50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ebb41638 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ebb41638;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ebb4163806b7c3891829b7867c6fae15>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ebb41638_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ebb41638;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ebb41638

// @f4 0x141469cd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ebeec7fc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ebeec7fc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ebeec7fc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ebeec7fc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ebeec7fc

// @f4 0x141469d50  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_eccc8916 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_eccc8916;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eccc8916bf1950f378565b7cb531f575>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eccc8916_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_eccc8916;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_eccc8916

// @f4 0x141469dd0  VC/functional:239
namespace ns_std_Func_impl_Copy_GameScript_SingleSimpleArgument {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_GameScript_SingleSimpleArgument[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	char f0;
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_GameScript_SingleSimpleArgument), kCallable(a) {}
};

void* std_Func_impl_Copy_GameScript_SingleSimpleArgument(FuncImpl* apThis, void* _Where)
{
	if (!_Where)
		_Where = ScrapHeap_Allocate(Heap(), sizeof(FuncImpl), 8);
	new (_Where) FuncImpl(apThis->kCallable, Allocator());
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_GameScript_SingleSimpleArgument

// @f4 0x141469e50  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_00842126 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_00842126...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda00842126FuncImpl
{
    virtual Lambda00842126FuncImpl* _Copy(void* where) = 0;
    virtual Lambda00842126FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda00842126FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda00842126FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_00842126

// @f4 0x141469eb0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0bc91e0e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc91e0e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda0bc91e0eFuncImpl
{
    virtual Lambda0bc91e0eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc91e0eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc91e0eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc91e0eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0bc91e0e

// @f4 0x141469f10  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_184a234d {
extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(int*, int*);

// Stand-in for the RTTI owner of virtual slot 4 (Q5 flagged until include/ has the class).
class FuncImpl {
public:
    virtual ~FuncImpl();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void _Delete_this();
    virtual void v3(int);

    void std_Func_impl_Delete_this_lambda_184a234d(bool flag);
};

void* MemoryManager_GetThreadScrapHeap(int*);
void ScrapHeap_Deallocate(void*, FuncImpl*);

void FuncImpl::std_Func_impl_Delete_this_lambda_184a234d(bool _Deallocate)
{
    v3(0);
    if (!_Deallocate)
        return;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* result = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(result, this);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_184a234d

// @f4 0x141469f70  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_1a447c76 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1a447c76...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda1a447c76FuncImpl
{
    virtual Lambda1a447c76FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1a447c76FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1a447c76FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda1a447c76FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_1a447c76

// @f4 0x141469fd0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_1e19f6a5 {
struct MemoryManager;
struct ThreadScrapHeap;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ThreadScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void ScrapHeap_Deallocate(ThreadScrapHeap* heap, void* storage);

struct ScriptCallable
{
    enum { kDestroySlot = 5 };
    void** dispatch;

    void Destroy()
    {
        typedef void (*DestroyFunction)(ScriptCallable*, unsigned);
        reinterpret_cast<DestroyFunction>(dispatch[kDestroySlot])(this, 0);
    }

    void std_Func_impl_Delete_this_lambda_1e19f6a5(bool releaseStorage);
};

void ScriptCallable::std_Func_impl_Delete_this_lambda_1e19f6a5(bool _Deallocate)
{
    Destroy();
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ThreadScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        ScrapHeap_Deallocate(heap, this);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_1e19f6a5

// @f4 0x14146a030  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_20bd48cc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_20bd48cc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda20bd48ccFuncImpl
{
    virtual Lambda20bd48ccFuncImpl* _Copy(void* where) = 0;
    virtual Lambda20bd48ccFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda20bd48ccFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda20bd48ccFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_20bd48cc

// @f4 0x14146a090  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2111e863 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2111e863...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2111e863FuncImpl
{
    virtual Lambda2111e863FuncImpl* _Copy(void* where) = 0;
    virtual Lambda2111e863FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2111e863FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2111e863FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2111e863

// @f4 0x14146a0f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_2f5dbdab {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_2f5dbdab...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda2f5dbdabFuncImpl
{
    virtual Lambda2f5dbdabFuncImpl* _Copy(void* where) = 0;
    virtual Lambda2f5dbdabFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda2f5dbdabFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda2f5dbdabFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_2f5dbdab

// @f4 0x14146a150  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_88f19725 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_88f19725...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda88f19725FuncImpl
{
    virtual Lambda88f19725FuncImpl* _Copy(void* where) = 0;
    virtual Lambda88f19725FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda88f19725FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda88f19725FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_88f19725

// @f4 0x14146a1b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_92df1e71 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_92df1e71...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda92df1e71FuncImpl
{
    virtual Lambda92df1e71FuncImpl* _Copy(void* where) = 0;
    virtual Lambda92df1e71FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda92df1e71FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda92df1e71FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_92df1e71

// @f4 0x14146a210  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a7f34831 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a7f34831...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa7f34831FuncImpl
{
    virtual Lambdaa7f34831FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa7f34831FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa7f34831FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa7f34831FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a7f34831

// @f4 0x14146a270  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ba86ef1f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ba86ef1f...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaba86ef1fFuncImpl
{
    virtual Lambdaba86ef1fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaba86ef1fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaba86ef1fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaba86ef1fFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ba86ef1f

// @f4 0x14146a2d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c442c15a {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c442c15a...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac442c15aFuncImpl
{
    virtual Lambdac442c15aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac442c15aFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac442c15aFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac442c15aFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c442c15a

// @f4 0x14146a330  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_de53ae05 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_de53ae05...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdade53ae05FuncImpl
{
    virtual Lambdade53ae05FuncImpl* _Copy(void* where) = 0;
    virtual Lambdade53ae05FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdade53ae05FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdade53ae05FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_de53ae05

// @f4 0x14146a390  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ebb41638 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ebb41638...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaebb41638FuncImpl
{
    virtual Lambdaebb41638FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaebb41638FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaebb41638FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaebb41638FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ebb41638

// @f4 0x14146a3f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ebeec7fc {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ebeec7fc...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaebeec7fcFuncImpl
{
    virtual Lambdaebeec7fcFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaebeec7fcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaebeec7fcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaebeec7fcFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ebeec7fc

// @f4 0x14146a450  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_eccc8916 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eccc8916...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaeccc8916FuncImpl
{
    virtual Lambdaeccc8916FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeccc8916FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeccc8916FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeccc8916FuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_eccc8916

// @f4 0x14146a4b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_GameScript_SingleSimpleArgument {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<bool>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct SingleSimpleArgumentBoolFuncImpl
{
    virtual SingleSimpleArgumentBoolFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentBoolFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentBoolFuncImpl() {}

    bool argument;           // the wrapped SingleSimpleArgument<bool>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentBoolFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_GameScript_SingleSimpleArgument

// @f4 0x14146a510  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_00842126 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_00842126_operator_call(void*);

void std_Func_impl_Do_call_lambda_00842126(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_00842126_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_00842126

// @f4 0x14146a520  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0bc91e0e {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call(void*);

void std_Func_impl_Do_call_lambda_0bc91e0e(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_0bc91e0e_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0bc91e0e

// @f4 0x14146a530  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_184a234d {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_184a234d_operator_call(void*);

void std_Func_impl_Do_call_lambda_184a234d(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_184a234d_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_184a234d

// @f4 0x14146a540  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_1a447c76 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_1a447c76_operator_call(void*);

void std_Func_impl_Do_call_lambda_1a447c76(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_1a447c76_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_1a447c76

// @f4 0x14146a550  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_1e19f6a5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_1e19f6a5_operator_call(void*);

void std_Func_impl_Do_call_lambda_1e19f6a5(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_1e19f6a5_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_1e19f6a5

// @f4 0x14146a560  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_20bd48cc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call(void*);

void std_Func_impl_Do_call_lambda_20bd48cc(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_20bd48cc_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_20bd48cc

// @f4 0x14146a570  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_2111e863 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_2111e863_operator_call(void*);

void std_Func_impl_Do_call_lambda_2111e863(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_2111e863_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_2111e863

// @f4 0x14146a580  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_2f5dbdab {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call(void*);

void std_Func_impl_Do_call_lambda_2f5dbdab(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_2f5dbdab_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_2f5dbdab

// @f4 0x14146a590  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_88f19725 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_88f19725_operator_call(void*);

void std_Func_impl_Do_call_lambda_88f19725(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_88f19725_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_88f19725

// @f4 0x14146a5a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_92df1e71 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call(void*);

void std_Func_impl_Do_call_lambda_92df1e71(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_92df1e71_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_92df1e71

// @f4 0x14146a5b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a7f34831 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_a7f34831_operator_call(void*);

void std_Func_impl_Do_call_lambda_a7f34831(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_a7f34831_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a7f34831

// @f4 0x14146a5c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ba86ef1f {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call(void*);

void std_Func_impl_Do_call_lambda_ba86ef1f(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_ba86ef1f_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ba86ef1f

// @f4 0x14146a5d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c442c15a {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_c442c15a_operator_call(void*);

void std_Func_impl_Do_call_lambda_c442c15a(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_c442c15a_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c442c15a

// @f4 0x14146a5e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_de53ae05 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_de53ae05_operator_call(void*);

void std_Func_impl_Do_call_lambda_de53ae05(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_de53ae05_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_de53ae05

// @f4 0x14146a5f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ebb41638 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_ebb41638_operator_call(void*);

void std_Func_impl_Do_call_lambda_ebb41638(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_ebb41638_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ebb41638

// @f4 0x14146a600  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ebeec7fc {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_ebeec7fc_operator_call(void*);

void std_Func_impl_Do_call_lambda_ebeec7fc(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_ebeec7fc_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ebeec7fc

// @f4 0x14146a610  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_eccc8916 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call(void*);

void std_Func_impl_Do_call_lambda_eccc8916(Object* apArg1)
{
    BGSGameScriptBasicEventHandler_lambda_eccc8916_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_eccc8916

// @f4 0x14146a620  VC/functional:239
namespace ns_std_Func_impl_Do_call_GameScript_SingleSimpleArgument {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_bool_operator_call(void*);

void std_Func_impl_Do_call_GameScript_SingleSimpleArgument(Object* apArg1)
{
    GameScript_SingleSimpleArgument_bool_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_GameScript_SingleSimpleArgument

// @f4 0x14146a630  VC/xrefwrap:326
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_lambda_00842126_0_Get_BGSGameScriptBasicEventHandler(void* self)
{
    return self;
}

// @f4 0x14146a640  VC/xrefwrap:321
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_lambda_00842126_0_Get_BGSGameScriptBasicEventHandler_2(void* self)
{
    return self;
}

// @f4 0x14146a650  VC/xrefwrap:326
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_lambda_0bc91e0e_0_Get_BGSGameScriptBasicEventHandler(void* self)
{
    return self;
}

// @f4 0x14146a660  VC/xrefwrap:321
void* std_Callable_base_lambda_0bc91e0e_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a670  VC/xrefwrap:326
void* std_Callable_base_lambda_184a234d_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a680  VC/xrefwrap:321
void* std_Callable_base_lambda_184a234d_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a690  VC/xrefwrap:326
void* std_Callable_base_lambda_1a447c76_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a6a0  VC/xrefwrap:321
void* std_Callable_base_lambda_1a447c76_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a6b0  VC/xrefwrap:326
void* std_Callable_base_lambda_1e19f6a5_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a6c0  VC/xrefwrap:321
void* std_Callable_base_lambda_1e19f6a5_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a6d0  VC/xrefwrap:326
void* std_Callable_base_lambda_20bd48cc_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a6e0  VC/xrefwrap:321
void* std_Callable_base_lambda_20bd48cc_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a6f0  VC/xrefwrap:326
void* std_Callable_base_lambda_2111e863_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a700  VC/xrefwrap:321
void* std_Callable_base_lambda_2111e863_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a710  VC/xrefwrap:326
void* std_Callable_base_lambda_2f5dbdab_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a720  VC/xrefwrap:321
void* std_Callable_base_lambda_2f5dbdab_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a730  VC/xrefwrap:326
void* std_Callable_base_lambda_88f19725_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a740  VC/xrefwrap:321
void* std_Callable_base_lambda_88f19725_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a750  VC/xrefwrap:326
void* std_Callable_base_lambda_92df1e71_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a760  VC/xrefwrap:321
void* std_Callable_base_lambda_92df1e71_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a770  VC/xrefwrap:326
void* std_Callable_base_lambda_a7f34831_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a780  VC/xrefwrap:321
void* std_Callable_base_lambda_a7f34831_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a790  VC/xrefwrap:326
void* std_Callable_base_lambda_ba86ef1f_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a7a0  VC/xrefwrap:321
void* std_Callable_base_lambda_ba86ef1f_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a7b0  VC/xrefwrap:326
void* std_Callable_base_lambda_c442c15a_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a7c0  VC/xrefwrap:321
void* std_Callable_base_lambda_c442c15a_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a7d0  VC/xrefwrap:326
void* std_Callable_base_lambda_de53ae05_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a7e0  VC/xrefwrap:321
void* std_Callable_base_lambda_de53ae05_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a7f0  VC/xrefwrap:326
void* std_Callable_base_lambda_ebb41638_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a800  VC/xrefwrap:321
void* std_Callable_base_lambda_ebb41638_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a810  VC/xrefwrap:326
void* std_Callable_base_lambda_ebeec7fc_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a820  VC/xrefwrap:321
void* std_Callable_base_lambda_ebeec7fc_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a830  VC/xrefwrap:326
void* std_Callable_base_lambda_eccc8916_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a840  VC/xrefwrap:321
void* std_Callable_base_lambda_eccc8916_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a850  VC/xrefwrap:326
void* std_Callable_base_GameScript_SingleSimpleArgument_bool_0_Get_BGSGameScriptBasicEventHandler(void* value)
{
    return value;
}

// @f4 0x14146a860  VC/xrefwrap:321
void* std_Callable_base_GameScript_SingleSimpleArgument_bool_0_Get_BGSGameScriptBasicEventHandler_2(void* value)
{
    return value;
}

// @f4 0x14146a870  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_00842126 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_00842126(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_00842126

// @f4 0x14146a880  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0bc91e0e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0bc91e0e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0bc91e0e

// @f4 0x14146a890  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_184a234d {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_184a234d(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_184a234d

// @f4 0x14146a8a0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_1a447c76 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_1a447c76(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_1a447c76

// @f4 0x14146a8b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_1e19f6a5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_1e19f6a5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_1e19f6a5

// @f4 0x14146a8c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_20bd48cc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_20bd48cc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_20bd48cc

// @f4 0x14146a8d0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2111e863 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2111e863(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2111e863

// @f4 0x14146a8e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_2f5dbdab {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_2f5dbdab(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_2f5dbdab

// @f4 0x14146a8f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_88f19725 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_88f19725(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_88f19725

// @f4 0x14146a900  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_92df1e71 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_92df1e71(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_92df1e71

// @f4 0x14146a910  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a7f34831 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a7f34831(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a7f34831

// @f4 0x14146a920  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ba86ef1f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ba86ef1f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ba86ef1f

// @f4 0x14146a930  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c442c15a {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c442c15a(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c442c15a

// @f4 0x14146a940  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_de53ae05 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_de53ae05(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_de53ae05

// @f4 0x14146a950  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ebb41638 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ebb41638(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ebb41638

// @f4 0x14146a960  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ebeec7fc {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ebeec7fc(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ebeec7fc

// @f4 0x14146a970  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_eccc8916 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_eccc8916(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_eccc8916

// @f4 0x14146a980  VC/functional:239
namespace ns_std_Func_impl_Get_GameScript_SingleSimpleArgument {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_GameScript_SingleSimpleArgument(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_GameScript_SingleSimpleArgument

// @f4 0x14146a990  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_00842126 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_00842126;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_00842126f1bbffa3508825ec58c727d1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_00842126_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_00842126;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_00842126

// @f4 0x14146aa10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0bc91e0e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_0bc91e0e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc91e0ed7f0805edf36c7aa85993e84>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_0bc91e0e_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_0bc91e0e;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_0bc91e0e

// @f4 0x14146aa90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_184a234d {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_184a234d;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_184a234d8f4f5896e118ec502d1c0a8a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_184a234d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_184a234d;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_184a234d

// @f4 0x14146ab10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_1a447c76 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1a447c76;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1a447c76d8c737033622fe11b6950011>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1a447c76_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1a447c76;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_1a447c76

// @f4 0x14146ab90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_1e19f6a5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_1e19f6a5;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_1e19f6a5dec586b6dd5a59f75ceb0d67>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_1e19f6a5_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_1e19f6a5;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_1e19f6a5

// @f4 0x14146ac10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_20bd48cc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_20bd48cc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_20bd48cc4695620b1b9bf55287c67586>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_20bd48cc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_20bd48cc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_20bd48cc

// @f4 0x14146ac90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2111e863 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2111e863;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2111e863258cf77e7ca2cbf1665b88c4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2111e863_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2111e863;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_2111e863

// @f4 0x14146ad10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_2f5dbdab {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_2f5dbdab;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_2f5dbdab527b375862b772755a0f8758>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_2f5dbdab_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_2f5dbdab;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_2f5dbdab

// @f4 0x14146ad90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_88f19725 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_88f19725;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_88f19725b3d7fe760b64ee2fd2821de0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_88f19725_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_88f19725;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_88f19725

// @f4 0x14146ae10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_92df1e71 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_92df1e71;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_92df1e715e43ea341101b09934dbe1ee>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_92df1e71_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_92df1e71;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_92df1e71

// @f4 0x14146ae90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a7f34831 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_a7f34831;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_a7f34831f1a4f8719fb3c49ce8627133>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_a7f34831_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_a7f34831;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_a7f34831

// @f4 0x14146af10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ba86ef1f {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ba86ef1f;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ba86ef1f92ecd3d9fd739fbaa19fede0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ba86ef1f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ba86ef1f;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ba86ef1f

// @f4 0x14146af90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c442c15a {
// FuncImpl_Copy: copy thunk (virtual slot 1) of the std::_Func_impl holding the
// lambda that walks a BSScript::BSScrapArray<Variable>.  src: RTTI (the owner type
// and this implementation's vftable name).
extern "C" {
    void  MemoryManager_UpdateInitState(void*, void*);
    void* MemoryManager_GetThreadScrapHeap(void*);
    void* ScrapHeap_Allocate(void*, unsigned int, unsigned int);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char         MemoryManager_Instance_cbuffer[];
    extern char         std_Func_impl_vftable_lambda_c442c15a[]; // this _Func_impl's vftable, src: RTTI
}

struct FuncImplStorage {
    void* vftable;
    void* callable0;
    void* callable1;
};

FuncImplStorage* FuncImpl_Copy(FuncImplStorage* self, void* where)
{
    // Zero-initialize the allocator's state word before the lazy setup below.
    unsigned int allocState;
    ((std::atomic<unsigned int>*)&allocState)->store(0, std::memory_order_relaxed);

    if (!where) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* alloc = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
        const unsigned int bytes = 0x20;
        where = ScrapHeap_Allocate(alloc, bytes, bytes - 0x18);
    }
    if (where) {
        FuncImplStorage* copy = (FuncImplStorage*)where;
        copy->vftable = &std_Func_impl_vftable_lambda_c442c15a;
        copy->callable0 = self->callable0;
        copy->callable1 = self->callable1;
    }
    return (FuncImplStorage*)where;
}
}   // namespace ns_std_Func_impl_Move_lambda_c442c15a

// @f4 0x14146b010  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_de53ae05 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_de53ae05;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_de53ae0526549b9b00c33bdb878e18ca>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_de53ae05_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_de53ae05;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_de53ae05

// @f4 0x14146b090  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ebb41638 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ebb41638;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ebb4163806b7c3891829b7867c6fae15>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ebb41638_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ebb41638;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ebb41638

// @f4 0x14146b110  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ebeec7fc {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_ebeec7fc;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ebeec7fcb09a1d6d16a3aa7dfd103a48>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ebeec7fc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_ebeec7fc;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_ebeec7fc

// @f4 0x14146b190  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_eccc8916 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_eccc8916;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eccc8916bf1950f378565b7cb531f575>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eccc8916_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_eccc8916;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_eccc8916

// @f4 0x14146b290  VC/functional:239
// src: reasoned name

extern unsigned char lambda_00842126_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_00842126()
{
    return lambda_00842126_RTTI_Type_Descriptor;
}

// @f4 0x14146b2a0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0bc91e0e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0bc91e0e()
{
    return lambda_0bc91e0e_RTTI_Type_Descriptor;
}

// @f4 0x14146b2b0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_184a234d_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_184a234d()
{
    return lambda_184a234d_RTTI_Type_Descriptor;
}

// @f4 0x14146b2c0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_1a447c76_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_1a447c76()
{
    return lambda_1a447c76_RTTI_Type_Descriptor;
}

// @f4 0x14146b2d0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_1e19f6a5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_1e19f6a5()
{
    return lambda_1e19f6a5_RTTI_Type_Descriptor;
}

// @f4 0x14146b2e0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_20bd48cc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_20bd48cc()
{
    return lambda_20bd48cc_RTTI_Type_Descriptor;
}

// @f4 0x14146b2f0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_2111e863_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_2111e863()
{
    return lambda_2111e863_RTTI_Type_Descriptor;
}

// @f4 0x14146b300  VC/functional:239
// src: reasoned name

extern unsigned char lambda_2f5dbdab_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_2f5dbdab()
{
    return lambda_2f5dbdab_RTTI_Type_Descriptor;
}

// @f4 0x14146b310  VC/functional:239
// src: reasoned name

extern unsigned char lambda_88f19725_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_88f19725()
{
    return lambda_88f19725_RTTI_Type_Descriptor;
}

// @f4 0x14146b320  VC/functional:239
// src: reasoned name

extern unsigned char lambda_92df1e71_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_92df1e71()
{
    return lambda_92df1e71_RTTI_Type_Descriptor;
}

// @f4 0x14146b330  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a7f34831_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a7f34831()
{
    return lambda_a7f34831_RTTI_Type_Descriptor;
}

// @f4 0x14146b340  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ba86ef1f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ba86ef1f()
{
    return lambda_ba86ef1f_RTTI_Type_Descriptor;
}

// @f4 0x14146b350  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c442c15a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c442c15a()
{
    return lambda_c442c15a_RTTI_Type_Descriptor;
}

// @f4 0x14146b360  VC/functional:239
// src: reasoned name

extern unsigned char lambda_de53ae05_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_de53ae05()
{
    return lambda_de53ae05_RTTI_Type_Descriptor;
}

// @f4 0x14146b370  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ebb41638_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ebb41638()
{
    return lambda_ebb41638_RTTI_Type_Descriptor;
}

// @f4 0x14146b380  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ebeec7fc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ebeec7fc()
{
    return lambda_ebeec7fc_RTTI_Type_Descriptor;
}

// @f4 0x14146b390  VC/functional:239
// src: reasoned name

extern unsigned char lambda_eccc8916_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_eccc8916()
{
    return lambda_eccc8916_RTTI_Type_Descriptor;
}

// @f4 0x14146b3a0  VC/functional:239
// src: reasoned name

extern unsigned char GameScript_SingleSimpleArgument_bool_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_GameScript_SingleSimpleArgument()
{
    return GameScript_SingleSimpleArgument_bool_RTTI_Type_Descriptor;
}

// @f4 0x14146b3b0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_00842126 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_00842126(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_00842126

// @f4 0x14146b400  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0bc91e0e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_0bc91e0e(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_0bc91e0e

// @f4 0x14146b450  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_184a234d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_184a234d(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_184a234d

// @f4 0x14146b4a0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1a447c76 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_1a447c76(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1a447c76

// @f4 0x14146b4f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1e19f6a5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_1e19f6a5(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_1e19f6a5

// @f4 0x14146b540  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_20bd48cc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_20bd48cc(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_20bd48cc

// @f4 0x14146b590  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2111e863 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_2111e863(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2111e863

// @f4 0x14146b5e0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2f5dbdab {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_2f5dbdab(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_2f5dbdab

// @f4 0x14146b630  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_88f19725 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_88f19725(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_88f19725

// @f4 0x14146b680  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_92df1e71 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_92df1e71(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_92df1e71

// @f4 0x14146b6d0  bscore/bstscrapstlallocator.h:105
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_a7f34831(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}

// @f4 0x14146b720  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ba86ef1f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ba86ef1f(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ba86ef1f

// @f4 0x14146b770  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c442c15a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_c442c15a(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_c442c15a

// @f4 0x14146b7c0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_de53ae05 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_de53ae05(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_de53ae05

// @f4 0x14146b810  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ebb41638 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ebb41638(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ebb41638

// @f4 0x14146b860  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ebeec7fc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_ebeec7fc(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_ebeec7fc

// @f4 0x14146b8b0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eccc8916 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_eccc8916(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_eccc8916

// @f4 0x14146b900  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_GameScript_SingleSimpleArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_GameScript_SingleSimpleArgument(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_GameScript_SingleSimpleArgument

// @f4 0x14146b950  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_00842126 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_00842126(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_00842126

// @f4 0x14146b9a0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0bc91e0e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_0bc91e0e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_0bc91e0e

// @f4 0x14146b9f0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_184a234d {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_184a234d(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_184a234d

// @f4 0x14146ba40  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1a447c76 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_1a447c76(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1a447c76

// @f4 0x14146ba90  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1e19f6a5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_1e19f6a5(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_1e19f6a5

// @f4 0x14146bae0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_20bd48cc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_20bd48cc(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_20bd48cc

// @f4 0x14146bb30  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2111e863 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_2111e863(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2111e863

// @f4 0x14146bb80  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2f5dbdab {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_2f5dbdab(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_2f5dbdab

// @f4 0x14146bbd0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_88f19725 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_88f19725(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_88f19725

// @f4 0x14146bc20  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_92df1e71 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_92df1e71(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_92df1e71

// @f4 0x14146bc70  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a7f34831 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_a7f34831(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_a7f34831

// @f4 0x14146bcc0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ba86ef1f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ba86ef1f(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ba86ef1f

// @f4 0x14146bd10  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c442c15a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_c442c15a(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_c442c15a

// @f4 0x14146bd60  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_de53ae05 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_de53ae05(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_de53ae05

// @f4 0x14146bdb0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ebb41638 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ebb41638(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ebb41638

// @f4 0x14146be00  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ebeec7fc {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_ebeec7fc(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_ebeec7fc

// @f4 0x14146be50  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eccc8916 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_eccc8916(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_eccc8916

// @f4 0x14146bea0  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_GameScript_SingleSimpleArgument {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_GameScript_SingleSimpleArgument(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_GameScript_SingleSimpleArgument

// @f4 0x142add8d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameScriptBasicEventHandler {
extern float DEG_1_BGSGameScriptBasicEventHandler;
extern float DEG_15_BGSGameScriptBasicEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptBasicEventHandler()
{
    DEG_15_BGSGameScriptBasicEventHandler = DEG_1_BGSGameScriptBasicEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptBasicEventHandler

// @f4 0x142add8f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameScriptBasicEventHandler {
extern float DEG_TO_RAD_BGSGameScriptBasicEventHandler;
extern float DEG_1_BGSGameScriptBasicEventHandler;

void init_DEG_1_BGSGameScriptBasicEventHandler()
{
    DEG_1_BGSGameScriptBasicEventHandler = DEG_TO_RAD_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptBasicEventHandler

// @f4 0x142add910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptBasicEventHandler[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptBasicEventHandler()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptBasicEventHandler, 0);
}

// @f4 0x142add920  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:71
namespace ns_init_PickPocketFailedEventC {
class BSFixedString;
extern BSFixedString PickPocketFailedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_PickPocketFailedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPickpocketFailed" event literal.
void InitializeOnPickpocketFailedFixedString()
{
    BSFixedString_ctor_char(&PickPocketFailedEventC, "OnPickpocketFailed");
    atexit_atonexit(atexit_PickPocketFailedEventC);
}
}   // namespace ns_init_PickPocketFailedEventC

// @f4 0x142add950  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptBasicEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptBasicEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptBasicEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptBasicEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptBasicEventHandler

// @f4 0x142add970  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptBasicEventHandler {
extern float DEG_15_BGSGameScriptBasicEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptBasicEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptBasicEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptBasicEventHandler = DEG_15_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptBasicEventHandler

// @f4 0x142add990  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSGameScriptBasicEventHandler;
extern float fSmallAngleS_BGSGameScriptBasicEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptBasicEventHandler()
{
    fSmallAngleS_BGSGameScriptBasicEventHandler = DEG_1_BGSGameScriptBasicEventHandler;
}

// @f4 0x142add9b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptBasicEventHandler {
extern float DEG_1_BGSGameScriptBasicEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptBasicEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptBasicEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptBasicEventHandler = DEG_1_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptBasicEventHandler

// @f4 0x142add9d0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler {
struct Obj { uint8_t unknown0[8]; };
extern Obj sBaseObjectNameC_BGSGameScriptBasicEventHandler;
extern void* atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_ctor_char(Obj* obj, const char* name);
void atexit_atonexit(void* reg);
// Registers the ScriptObject singleton.
void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptBasicEventHandler, "ScriptObject");
    atexit_atonexit(&atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler

// @f4 0x142adda00  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptBasicEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptBasicEventHandler, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler

// @f4 0x142adda30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:35
namespace ns_init_sOnActivateEventC {
class BSFixedString;
extern BSFixedString sOnActivateEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnActivateEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnActivate" event literal.
void InitializeOnActivateFixedString()
{
    BSFixedString_ctor_char(&sOnActivateEventC, "OnActivate");
    atexit_atonexit(atexit_sOnActivateEventC);
}
}   // namespace ns_init_sOnActivateEventC

// @f4 0x142adda60  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:36
namespace ns_init_sOnAliasInitEventC {
class BSFixedString;
extern BSFixedString sOnAliasInitEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnAliasInitEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnAliasInit" event literal.
void InitializeOnAliasInitFixedString()
{
    BSFixedString_ctor_char(&sOnAliasInitEventC, "OnAliasInit");
    atexit_atonexit(atexit_sOnAliasInitEventC);
}
}   // namespace ns_init_sOnAliasInitEventC

// @f4 0x142adda90  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:37
namespace ns_init_sOnAliasResetEventC {
class BSFixedString;
extern BSFixedString sOnAliasResetEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnAliasResetEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnAliasReset" event literal.
void InitializeOnAliasResetFixedString()
{
    BSFixedString_ctor_char(&sOnAliasResetEventC, "OnAliasReset");
    atexit_atonexit(atexit_sOnAliasResetEventC);
}
}   // namespace ns_init_sOnAliasResetEventC

// @f4 0x142addac0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:38
namespace ns_init_sOnCellAttachEventC {
class BSFixedString;
extern BSFixedString sOnCellAttachEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCellAttachEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCellAttach" event literal.
void InitializeOnCellAttachFixedString()
{
    BSFixedString_ctor_char(&sOnCellAttachEventC, "OnCellAttach");
    atexit_atonexit(atexit_sOnCellAttachEventC);
}
}   // namespace ns_init_sOnCellAttachEventC

// @f4 0x142addaf0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:39
namespace ns_init_sOnCellDetachEventC {
class BSFixedString;
extern BSFixedString sOnCellDetachEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCellDetachEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCellDetach" event literal.
void InitializeOnCellDetachFixedString()
{
    BSFixedString_ctor_char(&sOnCellDetachEventC, "OnCellDetach");
    atexit_atonexit(atexit_sOnCellDetachEventC);
}
}   // namespace ns_init_sOnCellDetachEventC

// @f4 0x142addb20  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:40
namespace ns_init_sOnCellLoadEventC {
class BSFixedString;
extern BSFixedString sOnCellLoadEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCellLoadEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCellLoad" event literal.
void InitializeOnCellLoadFixedString()
{
    BSFixedString_ctor_char(&sOnCellLoadEventC, "OnCellLoad");
    atexit_atonexit(atexit_sOnCellLoadEventC);
}
}   // namespace ns_init_sOnCellLoadEventC

// @f4 0x142addb50  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:41
namespace ns_init_sOnCloseEventC {
class BSFixedString;
extern BSFixedString sOnCloseEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCloseEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnClose" event literal.
void InitializeOnCloseFixedString()
{
    BSFixedString_ctor_char(&sOnCloseEventC, "OnClose");
    atexit_atonexit(atexit_sOnCloseEventC);
}
}   // namespace ns_init_sOnCloseEventC

// @f4 0x142addb80  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:42
namespace ns_init_sOnCombatStateChangedEventC {
class BSFixedString;
extern BSFixedString sOnCombatStateChangedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCombatStateChangedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCombatStateChanged" event literal.
void InitializeOnCombatStateChangedFixedString()
{
    BSFixedString_ctor_char(&sOnCombatStateChangedEventC, "OnCombatStateChanged");
    atexit_atonexit(atexit_sOnCombatStateChangedEventC);
}
}   // namespace ns_init_sOnCombatStateChangedEventC

// @f4 0x142addbb0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:43
namespace ns_init_sOnCommandModeCompleteCommandEventC {
class BSFixedString;
extern BSFixedString sOnCommandModeCompleteCommandEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCommandModeCompleteCommandEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCommandModeCompleteCommand" event literal.
void InitializeOnCommandModeCompleteCommandFixedString()
{
    BSFixedString_ctor_char(&sOnCommandModeCompleteCommandEventC, "OnCommandModeCompleteCommand");
    atexit_atonexit(atexit_sOnCommandModeCompleteCommandEventC);
}
}   // namespace ns_init_sOnCommandModeCompleteCommandEventC

// @f4 0x142addbe0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:44
namespace ns_init_sOnCommandModeEnterEventC {
class BSFixedString;
extern BSFixedString sOnCommandModeEnterEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCommandModeEnterEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCommandModeEnter" event literal.
void InitializeOnCommandModeEnterFixedString()
{
    BSFixedString_ctor_char(&sOnCommandModeEnterEventC, "OnCommandModeEnter");
    atexit_atonexit(atexit_sOnCommandModeEnterEventC);
}
}   // namespace ns_init_sOnCommandModeEnterEventC

// @f4 0x142addc10  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:45
namespace ns_init_sOnCommandModeExitEventC {
class BSFixedString;
extern BSFixedString sOnCommandModeExitEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCommandModeExitEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCommandModeExit" event literal.
void InitializeOnCommandModeExitFixedString()
{
    BSFixedString_ctor_char(&sOnCommandModeExitEventC, "OnCommandModeExit");
    atexit_atonexit(atexit_sOnCommandModeExitEventC);
}
}   // namespace ns_init_sOnCommandModeExitEventC

// @f4 0x142addc40  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:46
namespace ns_init_sOnCommandModeGiveCommandEventC {
class BSFixedString;
extern BSFixedString sOnCommandModeGiveCommandEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCommandModeGiveCommandEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCommandModeGiveCommand" event literal.
void InitializeOnCommandModeGiveCommandFixedString()
{
    BSFixedString_ctor_char(&sOnCommandModeGiveCommandEventC, "OnCommandModeGiveCommand");
    atexit_atonexit(atexit_sOnCommandModeGiveCommandEventC);
}
}   // namespace ns_init_sOnCommandModeGiveCommandEventC

// @f4 0x142addc70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:75
namespace ns_init_sOnCompanionDismissEventC {
class BSFixedString;
extern BSFixedString sOnCompanionDismissEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCompanionDismissEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCompanionDismiss" event literal.
void InitializeOnCompanionDismissFixedString()
{
    BSFixedString_ctor_char(&sOnCompanionDismissEventC, "OnCompanionDismiss");
    atexit_atonexit(atexit_sOnCompanionDismissEventC);
}
}   // namespace ns_init_sOnCompanionDismissEventC

// @f4 0x142addca0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:47
namespace ns_init_sOnConsciousnessStateChangedC {
class BSFixedString;
extern BSFixedString sOnConsciousnessStateChangedC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnConsciousnessStateChangedC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnConsciousnessStateChanged" event literal.
void InitializeOnConsciousnessStateChangedFixedString()
{
    BSFixedString_ctor_char(&sOnConsciousnessStateChangedC, "OnConsciousnessStateChanged");
    atexit_atonexit(atexit_sOnConsciousnessStateChangedC);
}
}   // namespace ns_init_sOnConsciousnessStateChangedC

// @f4 0x142addcd0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:48
namespace ns_init_sOnCrippleEventC {
class BSFixedString;
extern BSFixedString sOnCrippleEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnCrippleEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnCripple" event literal.
void InitializeOnCrippleFixedString()
{
    BSFixedString_ctor_char(&sOnCrippleEventC, "OnCripple");
    atexit_atonexit(atexit_sOnCrippleEventC);
}
}   // namespace ns_init_sOnCrippleEventC

// @f4 0x142addd00  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:49
namespace ns_init_sOnDeathEventC {
class BSFixedString;
extern BSFixedString sOnDeathEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDeathEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDeath" event literal.
void InitializeOnDeathFixedString()
{
    BSFixedString_ctor_char(&sOnDeathEventC, "OnDeath");
    atexit_atonexit(atexit_sOnDeathEventC);
}
}   // namespace ns_init_sOnDeathEventC

// @f4 0x142addd30  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:50
namespace ns_init_sOnDeferredKill {
class BSFixedString;
extern BSFixedString sOnDeferredKill;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDeferredKill();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDeferredKill" event literal.
void InitializeOnDeferredKillFixedString()
{
    BSFixedString_ctor_char(&sOnDeferredKill, "OnDeferredKill");
    atexit_atonexit(atexit_sOnDeferredKill);
}
}   // namespace ns_init_sOnDeferredKill

// @f4 0x142addd60  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:51
namespace ns_init_sOnDestructionStageChangedEventC {
class BSFixedString;
extern BSFixedString sOnDestructionStageChangedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDestructionStageChangedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDestructionStageChanged" event literal.
void InitializeOnDestructionStageChangedFixedString()
{
    BSFixedString_ctor_char(&sOnDestructionStageChangedEventC, "OnDestructionStageChanged");
    atexit_atonexit(atexit_sOnDestructionStageChangedEventC);
}
}   // namespace ns_init_sOnDestructionStageChangedEventC

// @f4 0x142addd90  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:52
namespace ns_init_sOnDifficultyChangedEventC {
class BSFixedString;
extern BSFixedString sOnDifficultyChangedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDifficultyChangedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDifficultyChanged" event literal.
void InitializeOnDifficultyChangedFixedString()
{
    BSFixedString_ctor_char(&sOnDifficultyChangedEventC, "OnDifficultyChanged");
    atexit_atonexit(atexit_sOnDifficultyChangedEventC);
}
}   // namespace ns_init_sOnDifficultyChangedEventC

// @f4 0x142adddc0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:53
namespace ns_init_sOnDyingEventC {
class BSFixedString;
extern BSFixedString sOnDyingEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnDyingEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnDying" event literal.
void InitializeOnDyingFixedString()
{
    BSFixedString_ctor_char(&sOnDyingEventC, "OnDying");
    atexit_atonexit(atexit_sOnDyingEventC);
}
}   // namespace ns_init_sOnDyingEventC

// @f4 0x142adddf0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:55
namespace ns_init_sOnEffectFinishEventNameC {
class BSFixedString;
extern BSFixedString sOnEffectFinishEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEffectFinishEventNameC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEffectFinish" event literal.
void InitializeOnEffectFinishFixedString()
{
    BSFixedString_ctor_char(&sOnEffectFinishEventNameC, "OnEffectFinish");
    atexit_atonexit(atexit_sOnEffectFinishEventNameC);
}
}   // namespace ns_init_sOnEffectFinishEventNameC

// @f4 0x142adde20  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:54
namespace ns_init_sOnEffectStartEventNameC {
class BSFixedString;
extern BSFixedString sOnEffectStartEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEffectStartEventNameC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEffectStart" event literal.
void InitializeOnEffectStartFixedString()
{
    BSFixedString_ctor_char(&sOnEffectStartEventNameC, "OnEffectStart");
    atexit_atonexit(atexit_sOnEffectStartEventNameC);
}
}   // namespace ns_init_sOnEffectStartEventNameC

// @f4 0x142adde50  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:56
namespace ns_init_sOnEnterBleedoutEventC {
class BSFixedString;
extern BSFixedString sOnEnterBleedoutEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEnterBleedoutEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEnterBleedout" event literal.
void InitializeOnEnterBleedoutFixedString()
{
    BSFixedString_ctor_char(&sOnEnterBleedoutEventC, "OnEnterBleedout");
    atexit_atonexit(atexit_sOnEnterBleedoutEventC);
}
}   // namespace ns_init_sOnEnterBleedoutEventC

// @f4 0x142adde80  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:57
namespace ns_init_sOnEnterSneakingEventC {
class BSFixedString;
extern BSFixedString sOnEnterSneakingEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEnterSneakingEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEnterSneaking" event literal.
void InitializeOnEnterSneakingFixedString()
{
    BSFixedString_ctor_char(&sOnEnterSneakingEventC, "OnEnterSneaking");
    atexit_atonexit(atexit_sOnEnterSneakingEventC);
}
}   // namespace ns_init_sOnEnterSneakingEventC

// @f4 0x142addeb0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:58
namespace ns_init_sOnEscortWaitStartEventC {
class BSFixedString;
extern BSFixedString sOnEscortWaitStartEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEscortWaitStartEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEscortWaitStart" event literal.
void InitializeOnEscortWaitStartFixedString()
{
    BSFixedString_ctor_char(&sOnEscortWaitStartEventC, "OnEscortWaitStart");
    atexit_atonexit(atexit_sOnEscortWaitStartEventC);
}
}   // namespace ns_init_sOnEscortWaitStartEventC

// @f4 0x142addee0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:59
namespace ns_init_sOnEscortWaitStopEventC {
class BSFixedString;
extern BSFixedString sOnEscortWaitStopEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnEscortWaitStopEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnEscortWaitStop" event literal.
void InitializeOnEscortWaitStopFixedString()
{
    BSFixedString_ctor_char(&sOnEscortWaitStopEventC, "OnEscortWaitStop");
    atexit_atonexit(atexit_sOnEscortWaitStopEventC);
}
}   // namespace ns_init_sOnEscortWaitStopEventC

// @f4 0x142addf10  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:60
namespace ns_init_sOnExitFurnitureEventC {
class BSFixedString;
extern BSFixedString sOnExitFurnitureEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnExitFurnitureEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnExitFurniture" event literal.
void InitializeOnExitFurnitureFixedString()
{
    BSFixedString_ctor_char(&sOnExitFurnitureEventC, "OnExitFurniture");
    atexit_atonexit(atexit_sOnExitFurnitureEventC);
}
}   // namespace ns_init_sOnExitFurnitureEventC

// @f4 0x142addf40  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:61
namespace ns_init_sOnGetUpEventC {
class BSFixedString;
extern BSFixedString sOnGetUpEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnGetUpEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnGetUp" event literal.
void InitializeOnGetUpFixedString()
{
    BSFixedString_ctor_char(&sOnGetUpEventC, "OnGetUp");
    atexit_atonexit(atexit_sOnGetUpEventC);
}
}   // namespace ns_init_sOnGetUpEventC

// @f4 0x142addf70  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:62
namespace ns_init_sOnGrabEventC {
class BSFixedString;
extern BSFixedString sOnGrabEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnGrabEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnGrab" event literal.
void InitializeOnGrabFixedString()
{
    BSFixedString_ctor_char(&sOnGrabEventC, "OnGrab");
    atexit_atonexit(atexit_sOnGrabEventC);
}
}   // namespace ns_init_sOnGrabEventC

// @f4 0x142addfa0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:63
class BSFixedString;
extern BSFixedString sOnKillEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnKillEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnKill" event literal.
void InitializeOnKillFixedString()
{
    BSFixedString_ctor_char(&sOnKillEventC, "OnKill");
    atexit_atonexit(atexit_sOnKillEventC);
}

// @f4 0x142addfd0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:64
namespace ns_init_sOnLoadEventC {
class BSFixedString;
extern BSFixedString sOnLoadEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLoadEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnLoad" event literal.
void InitializeOnLoadFixedString()
{
    BSFixedString_ctor_char(&sOnLoadEventC, "OnLoad");
    atexit_atonexit(atexit_sOnLoadEventC);
}
}   // namespace ns_init_sOnLoadEventC

// @f4 0x142ade000  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:65
namespace ns_init_sOnLocationChangeEventC {
class BSFixedString;
extern BSFixedString sOnLocationChangeEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLocationChangeEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnLocationChange" event literal.
void InitializeOnLocationChangeFixedString()
{
    BSFixedString_ctor_char(&sOnLocationChangeEventC, "OnLocationChange");
    atexit_atonexit(atexit_sOnLocationChangeEventC);
}
}   // namespace ns_init_sOnLocationChangeEventC

// @f4 0x142ade030  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:66
namespace ns_init_sOnLocationClearedEventC {
class BSFixedString;
extern BSFixedString sOnLocationClearedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLocationClearedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnLocationCleared" event literal.
void InitializeOnLocationClearedFixedString()
{
    BSFixedString_ctor_char(&sOnLocationClearedEventC, "OnLocationCleared");
    atexit_atonexit(atexit_sOnLocationClearedEventC);
}
}   // namespace ns_init_sOnLocationClearedEventC

// @f4 0x142ade060  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:67
namespace ns_init_sOnLocationLoadedEventC {
class BSFixedString;
extern BSFixedString sOnLocationLoadedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLocationLoadedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnLocationLoaded" event literal.
void InitializeOnLocationLoadedFixedString()
{
    BSFixedString_ctor_char(&sOnLocationLoadedEventC, "OnLocationLoaded");
    atexit_atonexit(atexit_sOnLocationLoadedEventC);
}
}   // namespace ns_init_sOnLocationLoadedEventC

// @f4 0x142ade090  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:68
namespace ns_init_sOnLockStateChangedEventC {
class BSFixedString;
extern BSFixedString sOnLockStateChangedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnLockStateChangedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnLockStateChanged" event literal.
void InitializeOnLockStateChangedFixedString()
{
    BSFixedString_ctor_char(&sOnLockStateChangedEventC, "OnLockStateChanged");
    atexit_atonexit(atexit_sOnLockStateChangedEventC);
}
}   // namespace ns_init_sOnLockStateChangedEventC

// @f4 0x142ade0c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:69
namespace ns_init_sOnOpenEventC {
class BSFixedString;
extern BSFixedString sOnOpenEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnOpenEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnOpen" event literal.
void InitializeOnOpenFixedString()
{
    BSFixedString_ctor_char(&sOnOpenEventC, "OnOpen");
    atexit_atonexit(atexit_sOnOpenEventC);
}
}   // namespace ns_init_sOnOpenEventC

// @f4 0x142ade0f0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:70
namespace ns_init_sOnPartialCrippleEventC {
class BSFixedString;
extern BSFixedString sOnPartialCrippleEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPartialCrippleEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPartialCripple" event literal.
void InitializeOnPartialCrippleFixedString()
{
    BSFixedString_ctor_char(&sOnPartialCrippleEventC, "OnPartialCripple");
    atexit_atonexit(atexit_sOnPartialCrippleEventC);
}
}   // namespace ns_init_sOnPartialCrippleEventC

// @f4 0x142ade120  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:72
namespace ns_init_sOnPipboyRadioDetectionEventC {
class BSFixedString;
extern BSFixedString sOnPipboyRadioDetectionEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPipboyRadioDetectionEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPipboyRadioDetection" event literal.
void InitializeOnPipboyRadioDetectionFixedString()
{
    BSFixedString_ctor_char(&sOnPipboyRadioDetectionEventC, "OnPipboyRadioDetection");
    atexit_atonexit(atexit_sOnPipboyRadioDetectionEventC);
}
}   // namespace ns_init_sOnPipboyRadioDetectionEventC

// @f4 0x142ade150  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:73
namespace ns_init_sOnPlayerCreateRobotEventC {
class BSFixedString;
extern BSFixedString sOnPlayerCreateRobotEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerCreateRobotEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerCreateRobot" event literal.
void InitializeOnPlayerCreateRobotFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerCreateRobotEventC, "OnPlayerCreateRobot");
    atexit_atonexit(atexit_sOnPlayerCreateRobotEventC);
}
}   // namespace ns_init_sOnPlayerCreateRobotEventC

// @f4 0x142ade180  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:74
namespace ns_init_sOnPlayerDialogueTargetEventC {
class BSFixedString;
extern BSFixedString sOnPlayerDialogueTargetEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerDialogueTargetEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerDialogueTarget" event literal.
void InitializeOnPlayerDialogueTargetFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerDialogueTargetEventC, "OnPlayerDialogueTarget");
    atexit_atonexit(atexit_sOnPlayerDialogueTargetEventC);
}
}   // namespace ns_init_sOnPlayerDialogueTargetEventC

// @f4 0x142ade1b0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:76
namespace ns_init_sOnPlayerEnterVertibirdEventC {
extern void* sOnPlayerEnterVertibirdEventC;
extern void atexit_sOnPlayerEnterVertibirdEventC();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "OnPlayerEnterVertibird": static initializer for the cached event name string.
int InitOnPlayerEnterVertibirdString()
{
    BSFixedString_ctor_char(&sOnPlayerEnterVertibirdEventC, "OnPlayerEnterVertibird");
    return atexit_atonexit(atexit_sOnPlayerEnterVertibirdEventC);
}
}   // namespace ns_init_sOnPlayerEnterVertibirdEventC

// @f4 0x142ade1e0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:77
namespace ns_init_sOnPlayerFallLongDistanceEventC {
class BSFixedString;
extern BSFixedString sOnPlayerFallLongDistanceEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerFallLongDistanceEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerFallLongDistance" event literal.
void InitializeOnPlayerFallLongDistanceFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerFallLongDistanceEventC, "OnPlayerFallLongDistance");
    atexit_atonexit(atexit_sOnPlayerFallLongDistanceEventC);
}
}   // namespace ns_init_sOnPlayerFallLongDistanceEventC

// @f4 0x142ade210  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:78
namespace ns_init_sOnPlayerFireWeaponEventC {
class BSFixedString;
extern BSFixedString sOnPlayerFireWeaponEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerFireWeaponEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerFireWeapon" event literal.
void InitializeOnPlayerFireWeaponFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerFireWeaponEventC, "OnPlayerFireWeapon");
    atexit_atonexit(atexit_sOnPlayerFireWeaponEventC);
}
}   // namespace ns_init_sOnPlayerFireWeaponEventC

// @f4 0x142ade240  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:79
namespace ns_init_sOnPlayerHealTeammateEventC {
class BSFixedString;
extern BSFixedString sOnPlayerHealTeammateEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerHealTeammateEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerHealTeammate" event literal.
void InitializeOnPlayerHealTeammateFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerHealTeammateEventC, "OnPlayerHealTeammate");
    atexit_atonexit(atexit_sOnPlayerHealTeammateEventC);
}
}   // namespace ns_init_sOnPlayerHealTeammateEventC

// @f4 0x142ade270  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:80
namespace ns_init_sOnPlayerLoadGameEventC {
struct FixedString;
extern FixedString sOnPlayerLoadGameEventC;
void BSFixedString_ctor_char(FixedString* eventName, const char* text);
void atexit_sOnPlayerLoadGameEventC();
int atexit_atonexit(void (*cleanup)());

int init_sOnPlayerLoadGameEventC()
{
    BSFixedString_ctor_char(&sOnPlayerLoadGameEventC, "OnPlayerLoadGame");
    return atexit_atonexit(atexit_sOnPlayerLoadGameEventC);
}
}   // namespace ns_init_sOnPlayerLoadGameEventC

// @f4 0x142ade2a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:81
namespace ns_init_sOnPlayerModArmorWeaponEventC {
class BSFixedString;
extern BSFixedString sOnPlayerModArmorWeaponEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerModArmorWeaponEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerModArmorWeapon" event literal.
void InitializeOnPlayerModArmorWeaponFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerModArmorWeaponEventC, "OnPlayerModArmorWeapon");
    atexit_atonexit(atexit_sOnPlayerModArmorWeaponEventC);
}
}   // namespace ns_init_sOnPlayerModArmorWeaponEventC

// @f4 0x142ade2d0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:82
namespace ns_init_sOnPlayerModRobotEventC {
class BSFixedString;
extern BSFixedString sOnPlayerModRobotEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerModRobotEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerModRobot" event literal.
void InitializeOnPlayerModRobotFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerModRobotEventC, "OnPlayerModRobot");
    atexit_atonexit(atexit_sOnPlayerModRobotEventC);
}
}   // namespace ns_init_sOnPlayerModRobotEventC

// @f4 0x142ade300  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:83
namespace ns_init_sOnPlayerSwimmingEventC {
class BSFixedString;
extern BSFixedString sOnPlayerSwimmingEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerSwimmingEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerSwimming" event literal.
void InitializeOnPlayerSwimmingFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerSwimmingEventC, "OnPlayerSwimming");
    atexit_atonexit(atexit_sOnPlayerSwimmingEventC);
}
}   // namespace ns_init_sOnPlayerSwimmingEventC

// @f4 0x142ade330  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:84
namespace ns_init_sOnPlayerUseWorkBenchEventC {
class BSFixedString;
extern BSFixedString sOnPlayerUseWorkBenchEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPlayerUseWorkBenchEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPlayerUseWorkBench" event literal.
void InitializeOnPlayerUseWorkBenchFixedString()
{
    BSFixedString_ctor_char(&sOnPlayerUseWorkBenchEventC, "OnPlayerUseWorkBench");
    atexit_atonexit(atexit_sOnPlayerUseWorkBenchEventC);
}
}   // namespace ns_init_sOnPlayerUseWorkBenchEventC

// @f4 0x142ade360  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:85
namespace ns_init_sOnPowerOffEventC {
class BSFixedString;
extern BSFixedString sOnPowerOffEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPowerOffEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPowerOff" event literal.
void InitializeOnPowerOffFixedString()
{
    BSFixedString_ctor_char(&sOnPowerOffEventC, "OnPowerOff");
    atexit_atonexit(atexit_sOnPowerOffEventC);
}
}   // namespace ns_init_sOnPowerOffEventC

// @f4 0x142ade390  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:86
namespace ns_init_sOnPowerOnEventC {
class BSFixedString;
extern BSFixedString sOnPowerOnEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnPowerOnEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnPowerOn" event literal.
void InitializeOnPowerOnFixedString()
{
    BSFixedString_ctor_char(&sOnPowerOnEventC, "OnPowerOn");
    atexit_atonexit(atexit_sOnPowerOnEventC);
}
}   // namespace ns_init_sOnPowerOnEventC

// @f4 0x142ade3c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:87
namespace ns_init_sOnQuestInitEventC {
class BSFixedString;
extern BSFixedString sOnQuestInitEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnQuestInitEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnQuestInit" event literal.
void InitializeOnQuestInitFixedString()
{
    BSFixedString_ctor_char(&sOnQuestInitEventC, "OnQuestInit");
    atexit_atonexit(atexit_sOnQuestInitEventC);
}
}   // namespace ns_init_sOnQuestInitEventC

// @f4 0x142ade3f0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:88
namespace ns_init_sOnRaceSwitchCompleteEventC {
class BSFixedString;
extern BSFixedString sOnRaceSwitchCompleteEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnRaceSwitchCompleteEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnRaceSwitchComplete" event literal.
void InitializeOnRaceSwitchCompleteFixedString()
{
    BSFixedString_ctor_char(&sOnRaceSwitchCompleteEventC, "OnRaceSwitchComplete");
    atexit_atonexit(atexit_sOnRaceSwitchCompleteEventC);
}
}   // namespace ns_init_sOnRaceSwitchCompleteEventC

// @f4 0x142ade420  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:89
namespace ns_init_sOnReadEventC {
class BSFixedString;
extern BSFixedString sOnReadEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnReadEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnRead" event literal.
void InitializeOnReadFixedString()
{
    BSFixedString_ctor_char(&sOnReadEventC, "OnRead");
    atexit_atonexit(atexit_sOnReadEventC);
}
}   // namespace ns_init_sOnReadEventC

// @f4 0x142ade450  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:90
namespace ns_init_sOnReleaseEventC {
class BSFixedString;
extern BSFixedString sOnReleaseEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnReleaseEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnRelease" event literal.
void InitializeOnReleaseFixedString()
{
    BSFixedString_ctor_char(&sOnReleaseEventC, "OnRelease");
    atexit_atonexit(atexit_sOnReleaseEventC);
}
}   // namespace ns_init_sOnReleaseEventC

// @f4 0x142ade480  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:91
namespace ns_init_sOnResetEventC {
class BSFixedString;
extern BSFixedString sOnResetEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnResetEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnReset" event literal.
void InitializeOnResetFixedString()
{
    BSFixedString_ctor_char(&sOnResetEventC, "OnReset");
    atexit_atonexit(atexit_sOnResetEventC);
}
}   // namespace ns_init_sOnResetEventC

// @f4 0x142ade4b0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:92
namespace ns_init_sOnSellEventC {
class BSFixedString;
extern BSFixedString sOnSellEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnSellEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnSell" event literal.
void InitializeOnSellFixedString()
{
    BSFixedString_ctor_char(&sOnSellEventC, "OnSell");
    atexit_atonexit(atexit_sOnSellEventC);
}
}   // namespace ns_init_sOnSellEventC

// @f4 0x142ade4e0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:93
namespace ns_init_sOnSitEventC {
class BSFixedString;
extern BSFixedString sOnSitEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnSitEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnSit" event literal.
void InitializeOnSitFixedString()
{
    BSFixedString_ctor_char(&sOnSitEventC, "OnSit");
    atexit_atonexit(atexit_sOnSitEventC);
}
}   // namespace ns_init_sOnSitEventC

// @f4 0x142ade510  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:94
namespace ns_init_sOnSpeechChallengeAvailableC {
class BSFixedString;
extern BSFixedString sOnSpeechChallengeAvailableC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnSpeechChallengeAvailableC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnSpeechChallengeAvailable" event literal.
void InitializeOnSpeechChallengeAvailableFixedString()
{
    BSFixedString_ctor_char(&sOnSpeechChallengeAvailableC, "OnSpeechChallengeAvailable");
    atexit_atonexit(atexit_sOnSpeechChallengeAvailableC);
}
}   // namespace ns_init_sOnSpeechChallengeAvailableC

// @f4 0x142ade540  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:95
namespace ns_init_sOnSpellCastEventC {
class BSFixedString;
extern BSFixedString sOnSpellCastEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnSpellCastEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnSpellCast" event literal.
void InitializeOnSpellCastFixedString()
{
    BSFixedString_ctor_char(&sOnSpellCastEventC, "OnSpellCast");
    atexit_atonexit(atexit_sOnSpellCastEventC);
}
}   // namespace ns_init_sOnSpellCastEventC

// @f4 0x142ade570  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:96
namespace ns_init_sOnTranslationAlmostCompleteEventC {
class BSFixedString;
extern BSFixedString sOnTranslationAlmostCompleteEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTranslationAlmostCompleteEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTranslationAlmostComplete" event literal.
void InitializeOnTranslationAlmostCompleteFixedString()
{
    BSFixedString_ctor_char(&sOnTranslationAlmostCompleteEventC, "OnTranslationAlmostComplete");
    atexit_atonexit(atexit_sOnTranslationAlmostCompleteEventC);
}
}   // namespace ns_init_sOnTranslationAlmostCompleteEventC

// @f4 0x142ade5a0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:97
class BSFixedString;
extern BSFixedString sOnTranslationCompleteEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTranslationCompleteEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTranslationComplete" event literal.
void InitializeOnTranslationCompleteFixedString()
{
    BSFixedString_ctor_char(&sOnTranslationCompleteEventC, "OnTranslationComplete");
    atexit_atonexit(atexit_sOnTranslationCompleteEventC);
}

// @f4 0x142ade5d0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:98
namespace ns_init_sOnTranslationFailedEventC {
class BSFixedString;
extern BSFixedString sOnTranslationFailedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTranslationFailedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTranslationFailed" event literal.
void InitializeOnTranslationFailedFixedString()
{
    BSFixedString_ctor_char(&sOnTranslationFailedEventC, "OnTranslationFailed");
    atexit_atonexit(atexit_sOnTranslationFailedEventC);
}
}   // namespace ns_init_sOnTranslationFailedEventC

// @f4 0x142ade600  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:99
namespace ns_init_sOnTrapHitStartEventC {
class BSFixedString;
extern BSFixedString sOnTrapHitStartEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTrapHitStartEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTrapHitStart" event literal.
void InitializeOnTrapHitStartFixedString()
{
    BSFixedString_ctor_char(&sOnTrapHitStartEventC, "OnTrapHitStart");
    atexit_atonexit(atexit_sOnTrapHitStartEventC);
}
}   // namespace ns_init_sOnTrapHitStartEventC

// @f4 0x142ade630  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:100
namespace ns_init_sOnTrapHitStopEventC {
class BSFixedString;
extern BSFixedString sOnTrapHitStopEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTrapHitStopEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTrapHitStop" event literal.
void InitializeOnTrapHitStopFixedString()
{
    BSFixedString_ctor_char(&sOnTrapHitStopEventC, "OnTrapHitStop");
    atexit_atonexit(atexit_sOnTrapHitStopEventC);
}
}   // namespace ns_init_sOnTrapHitStopEventC

// @f4 0x142ade660  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:101
namespace ns_init_sOnTriggerEnterEventC {
class BSFixedString;
extern BSFixedString sOnTriggerEnterEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTriggerEnterEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTriggerEnter" event literal.
void InitializeOnTriggerEnterFixedString()
{
    BSFixedString_ctor_char(&sOnTriggerEnterEventC, "OnTriggerEnter");
    atexit_atonexit(atexit_sOnTriggerEnterEventC);
}
}   // namespace ns_init_sOnTriggerEnterEventC

// @f4 0x142ade690  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:102
namespace ns_init_sOnTriggerLeaveEventC {
class BSFixedString;
extern BSFixedString sOnTriggerLeaveEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnTriggerLeaveEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnTriggerLeave" event literal.
void InitializeOnTriggerLeaveFixedString()
{
    BSFixedString_ctor_char(&sOnTriggerLeaveEventC, "OnTriggerLeave");
    atexit_atonexit(atexit_sOnTriggerLeaveEventC);
}
}   // namespace ns_init_sOnTriggerLeaveEventC

// @f4 0x142ade6c0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:103
namespace ns_init_sOnUnloadEventC {
class BSFixedString;
extern BSFixedString sOnUnloadEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnUnloadEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnUnload" event literal.
void InitializeOnUnloadFixedString()
{
    BSFixedString_ctor_char(&sOnUnloadEventC, "OnUnload");
    atexit_atonexit(atexit_sOnUnloadEventC);
}
}   // namespace ns_init_sOnUnloadEventC

// @f4 0x142ade6f0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:110
namespace ns_init_sOnWorkshopModeEvent {
class BSFixedString;
extern BSFixedString sOnWorkshopModeEvent;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopModeEvent();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopMode" event literal.
void InitializeOnWorkshopModeFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopModeEvent, "OnWorkshopMode");
    atexit_atonexit(atexit_sOnWorkshopModeEvent);
}
}   // namespace ns_init_sOnWorkshopModeEvent

// @f4 0x142ade720  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:109
namespace ns_init_sOnWorkshopNPCTransferC {
class BSFixedString;
extern BSFixedString sOnWorkshopNPCTransferC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopNPCTransferC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopNPCTransfer" event literal.
void InitializeOnWorkshopNPCTransferFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopNPCTransferC, "OnWorkshopNPCTransfer");
    atexit_atonexit(atexit_sOnWorkshopNPCTransferC);
}
}   // namespace ns_init_sOnWorkshopNPCTransferC

// @f4 0x142ade750  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:104
namespace ns_init_sOnWorkshopObjectDestroyedEventC {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectDestroyedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopObjectDestroyedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectDestroyed" event literal.
void InitializeOnWorkshopObjectDestroyedFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopObjectDestroyedEventC, "OnWorkshopObjectDestroyed");
    atexit_atonexit(atexit_sOnWorkshopObjectDestroyedEventC);
}
}   // namespace ns_init_sOnWorkshopObjectDestroyedEventC

// @f4 0x142ade780  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:108
namespace ns_init_sOnWorkshopObjectGrabbedEventC {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectGrabbedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopObjectGrabbedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectGrabbed" event literal.
void InitializeOnWorkshopObjectGrabbedFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopObjectGrabbedEventC, "OnWorkshopObjectGrabbed");
    atexit_atonexit(atexit_sOnWorkshopObjectGrabbedEventC);
}
}   // namespace ns_init_sOnWorkshopObjectGrabbedEventC

// @f4 0x142ade7b0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:105
namespace ns_init_sOnWorkshopObjectMovedEventC {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectMovedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopObjectMovedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectMoved" event literal.
void InitializeOnWorkshopObjectMovedFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopObjectMovedEventC, "OnWorkshopObjectMoved");
    atexit_atonexit(atexit_sOnWorkshopObjectMovedEventC);
}
}   // namespace ns_init_sOnWorkshopObjectMovedEventC

// @f4 0x142ade7e0  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:106
namespace ns_init_sOnWorkshopObjectPlacedEventC {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectPlacedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopObjectPlacedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectPlaced" event literal.
void InitializeOnWorkshopObjectPlacedFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopObjectPlacedEventC, "OnWorkshopObjectPlaced");
    atexit_atonexit(atexit_sOnWorkshopObjectPlacedEventC);
}
}   // namespace ns_init_sOnWorkshopObjectPlacedEventC

// @f4 0x142ade810  game/script/eventhandlers/BGSGameScriptBasicEventHandler.cpp:107
namespace ns_init_sOnWorkshopObjectRepairedEventC {
class BSFixedString;
extern BSFixedString sOnWorkshopObjectRepairedEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sOnWorkshopObjectRepairedEventC();
int atexit_atonexit(void (*cleanup)());

// src: reasoned from the "OnWorkshopObjectRepaired" event literal.
void InitializeOnWorkshopObjectRepairedFixedString()
{
    BSFixedString_ctor_char(&sOnWorkshopObjectRepairedEventC, "OnWorkshopObjectRepaired");
    atexit_atonexit(atexit_sOnWorkshopObjectRepairedEventC);
}
}   // namespace ns_init_sOnWorkshopObjectRepairedEventC

// @f4 0x142ade840  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptBasicEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptBasicEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptBasicEventHandler

// @f4 0x142ade870  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptBasicEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptBasicEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptBasicEventHandler

// @f4 0x142ade8a0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler {
// A string handle held by a global: one pointer into the string pool.
struct PooledString
{
    const char* data;
};

extern PooledString sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler;

PooledString* BSFixedString_ctor_char(PooledString* string, const char* text);
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler();
int atexit_atonexit(void (*function)());

// Sets the global string to the empty string and registers its release at exit.
void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptBasicEventHandler

// @f4 0x142ade8d0  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptBasicEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptBasicEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptBasicEventHandler

// @f4 0x142ade900  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptBasicEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptBasicEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptBasicEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptBasicEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptBasicEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptBasicEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptBasicEventHandler = fBS2HkScaleSC_BGSGameScriptBasicEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptBasicEventHandler = fBS2HkScaleSC_BGSGameScriptBasicEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptBasicEventHandler = fBS2HkScaleSC_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptBasicEventHandler

// @f4 0x142ade930  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptBasicEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptBasicEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptBasicEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptBasicEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptBasicEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptBasicEventHandler = fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptBasicEventHandler = fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptBasicEventHandler = fHk2BSScaleSC_BGSGameScriptBasicEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb430
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptBasicEventHandler()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bfb4e0
namespace ns_atexit_PickPocketFailedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PickPocketFailedEventC;
void BSFixedString_dtor(void *object);

void atexit_PickPocketFailedEventC() { BSFixedString_dtor(&PickPocketFailedEventC); }
}   // namespace ns_atexit_PickPocketFailedEventC

// @f4 0x142bfb4f0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb500
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptBasicEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptBasicEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptBasicEventHandler

// @f4 0x142bfb510
namespace ns_atexit_sOnActivateEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnActivateEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnActivateEventC() { BSFixedString_dtor(&sOnActivateEventC); }
}   // namespace ns_atexit_sOnActivateEventC

// @f4 0x142bfb520
namespace ns_atexit_sOnAliasInitEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnAliasInitEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnAliasInitEventC() { BSFixedString_dtor(&sOnAliasInitEventC); }
}   // namespace ns_atexit_sOnAliasInitEventC
