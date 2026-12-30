// Functions of game/interface/hud/HUDDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/BSTOptional.h"
#include "BSTEventSink.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "NiPointer.h"
#include "BSTEventSource.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "BSTSingletonSDM.h"
#include "types/ColorUpdateEvent.h"
#include "types/BSInputEventReceiver.h"
#include "types/TeleportPath.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDEnemyHealthDisplayEvent.h"

// @f4 0x140a50d30  game/interface/hud/HUDDataModel.cpp:49
namespace ns_GameUIModel_ctor {
// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};
// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct RevertPlayerCharacterEvent;
struct DoBeforeNewOrLoadCompletedEvent;
class SaveLoadMessageTypeEvent;
struct QueueSurvivalBumpDownMessage;

// The source of the ColorUpdateEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<ColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent[];
__forceinline BSTGlobalEvent::EventSource<ColorUpdateEvent>* GetEventSource(ColorUpdateEvent*)
{
    if (!BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent) BSTGlobalEvent::EventSource<ColorUpdateEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
}
// The source of the RevertPlayerCharacterEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent[];
__forceinline BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* GetEventSource(RevertPlayerCharacterEvent*)
{
    if (!BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent) {
        BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_RevertPlayerCharacterEvent) BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;
}
// The source of the DoBeforeNewOrLoadCompletedEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent[];
__forceinline BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* GetEventSource(DoBeforeNewOrLoadCompletedEvent*)
{
    if (!BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent) {
        BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_DoBeforeNewOrLoadCompletedEvent) BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;
}
// The source of the SaveLoadMessageTypeEvent events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent[];
__forceinline BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* GetEventSource(SaveLoadMessageTypeEvent*)
{
    if (!BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent) {
        BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_SaveLoadMessageTypeEvent) BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;
}
// The source of the QueueSurvivalBumpDownMessage events, made in place on first use, and its storage.  src: reasoned
extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage[];
__forceinline BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* GetEventSource(QueueSurvivalBumpDownMessage*)
{
    if (!BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage) {
        BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = new (BSTSingletonSDMOpStaticBuffer_cBuffer_QueueSurvivalBumpDownMessage) BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;
}

// The singleton base that keeps its instance in a static.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_GameUIModel = static_cast<T*>(this); }
    // src: reasoned
    bool bUnk00;
    // The instance.  src: reasoned
    static T* BSTSingletonSDMBase_pinstanceS_GameUIModel;
};

// The save and load message source, BSTValueEventSource<SaveLoadMessageStringEvent> (src: PC_PDB_2019), under the
// name the symbols bind its constructor to.
class LocalEventSource {
public:
    LocalEventSource();
    uint64_t pad00[5];
};
// The fader menu state sink, BSTValueEventSink<FaderMenuDisplayState> (src: PC_PDB_2019), under the name the symbols
// bind its constructor to.
class BSTValueEventSink_FaderMenuDisplayState {
public:
    BSTValueEventSink_FaderMenuDisplayState();
    uint64_t pad00[5];
};
// A value that may be absent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
struct BSTOptional {
    BSTOptional() : bHasValue(false) {}
    T value;
    bool bHasValue;
};
// The kinds of save and load message.  src: PC_PDB_2019 (enum name)
enum SaveLoadMessageType {
};

// The game's UI data: colors and the save and load state.  src: PC_PDB_2019 (class name, bases, field names and
// types)
class GameUIModel : public BSTSingletonSDM<GameUIModel>, public BSTEventSink<ColorUpdateEvent>,
    public BSTEventSink<RevertPlayerCharacterEvent>, public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>,
    public BSTEventSink<SaveLoadMessageTypeEvent>, public BSTEventSink<QueueSurvivalBumpDownMessage> {
public:
    // A timer counted down by the UI.  src: PC_PDB_2019 (class name); layout src: reasoned
    class UICountdownTimer {
    public:
        UICountdownTimer() : pCallback(0), pUserData(0), bRunning(false) {}
        void* pCallback;
        void* pUserData;
        bool bRunning;
    };

    // src: PC_PDB_2019 (bound name)
    GameUIModel();
private:
    // src: PC_PDB_2019 (bound name)
    void SetGameColors() const;
public:
    LocalEventSource SaveLoadMessage;                        // +30
    BSTValueEventSink_FaderMenuDisplayState FaderDisplayState;    // +58
    BSTOptional<SaveLoadMessageType> eSaveLoadMessageType;        // +80
    UICountdownTimer SaveLoadMessageDisplayTimer;                 // +88
    int SurvivalBumpDownMessageDelayCount;                        // +A0
};

// Starts the model and registers it for its five global events, then sets the colors.  src: PC_PDB_2019 0x140a50d30
GameUIModel::GameUIModel() : SurvivalBumpDownMessageDelayCount(0)
{
    GetEventSource(static_cast<SaveLoadMessageTypeEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<SaveLoadMessageTypeEvent>*>(this));
    GetEventSource(static_cast<DoBeforeNewOrLoadCompletedEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<DoBeforeNewOrLoadCompletedEvent>*>(this));
    GetEventSource(static_cast<RevertPlayerCharacterEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<RevertPlayerCharacterEvent>*>(this));
    GetEventSource(static_cast<ColorUpdateEvent*>(0))->source.RegisterSink(static_cast<BSTEventSink<ColorUpdateEvent>*>(this));
    GetEventSource(static_cast<QueueSurvivalBumpDownMessage*>(0))->source.RegisterSink(static_cast<BSTEventSink<QueueSurvivalBumpDownMessage>*>(this));
    SetGameColors();
}
}   // namespace ns_GameUIModel_ctor

// @f4 0x140a51a60  game/interface/hud/HUDDataModel.cpp:272
namespace ns_HUDDataModel_dtor {
// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}
};

class HUDMarkerData;

template <class T, class Alloc, unsigned int N> class BSTObjectArena
{
public:
	~BSTObjectArena();

	char pad00[0x38];
};

struct HUDCompassMarker;

struct CalculateCompassMarkersFunctor
{
	BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> MarkerArena;
	BSTArray<HUDCompassMarker*, BSTArrayHeapAllocator> MarkersA;
};


extern void* BSTSingletonSDMBase_pinstanceS_HUDDataModel; // HUDDataModel's singleton pointer

template <class T, class Op> struct BSTSingletonSDM
{
	~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_HUDDataModel = 0; }
};

struct BSTSingletonSDMOpStaticBuffer;

class HUDRolloverModel
{
public:
	virtual ~HUDRolloverModel();
	char pad08[0x5c0 - 0x18 - 0x8];
};

class HUDTargetHealthModel
{
public:
	~HUDTargetHealthModel();
	char pad00[0x698 - 0x5c0];
};

class HUDRadiationModel
{
public:
	virtual ~HUDRadiationModel();
	char pad08[0x910 - 0x698 - 0x8];
};

class HUDExplosivesDataModel
{
public:
	virtual ~HUDExplosivesDataModel();
	char pad08[0x968 - 0x910 - 0x8];
};

class HUDDirectionalHitIndicatorDataModel
{
public:
	virtual ~HUDDirectionalHitIndicatorDataModel();
	char pad08[0x9e0 - 0x968 - 0x8];
};

// HUDAmmoCountModel (its destructor is bound under this name)
class HUDAmmoCountModel
{
public:
	~HUDAmmoCountModel();
	char pad00[0xa08 - 0x9e0];
};

class HUDMessagesModel
{
public:
	virtual ~HUDMessagesModel();
	char pad08[0xb68 - 0xa08 - 0x8];
};

class HUDPerkVaultBoyModel
{
public:
	virtual ~HUDPerkVaultBoyModel();
	char pad08[0xc40 - 0xb68 - 0x8];
};

class HUDNotificationsModel
{
public:
	virtual ~HUDNotificationsModel();
	char pad08[0xec0 - 0xc40 - 0x8];
};

class HUDActiveEffectsModel
{
public:
	virtual ~HUDActiveEffectsModel();
	char pad08[0x1320 - 0xec0 - 0x8];
};

// BSTValueEventSource<ConditionBoyEvent> (its destructor is bound under this name)
class EventSource
{
public:
	~EventSource();
	char pad00[0x1340 - 0x1320];
};

class HUDDataModel : public BSInputEventReceiver, public BSTSingletonSDM<HUDDataModel, BSTSingletonSDMOpStaticBuffer>
{
public:
	virtual ~HUDDataModel();

	char pad10[0x18 - 0x10];
	HUDRolloverModel RolloverModel;
	HUDTargetHealthModel TargetHealthModel;
	HUDRadiationModel RadiationModel;
	HUDExplosivesDataModel ExplosivesDataModel;
	HUDDirectionalHitIndicatorDataModel DirectionalHitIndicatorDataModel;
	HUDAmmoCountModel AmmoCountModel;
	HUDMessagesModel MessagesModel;
	HUDPerkVaultBoyModel PerkVaultBoyModel;
	HUDNotificationsModel NotificationsModel;
	HUDActiveEffectsModel ActiveEffectsModel;
	EventSource ConditionBoy;
	CalculateCompassMarkersFunctor CompassMarkerFunctor;
};

// src: PC_PDB_2019 0x140a51a60 (Game/Interface/HUD/HUDDataModel.cpp)
HUDDataModel::~HUDDataModel()
{
}
}   // namespace ns_HUDDataModel_dtor

// @f4 0x140a51c40  game/interface/hud/HUDDataModel.cpp:309
namespace ns_HUDDataModel_UpdateCompassModel {
// src: PC_PDB_2019 0x140a51c40 (function name and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method, parameter and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

class TESObjectREFR;

// src: PDB 1.10.155 (the class, its base and the copy constructor it declares)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

// src: PDB 1.10.155 (enumeration, the enumerators)
enum MarkerIconTypes
{
    MIT_MARKER_INVALID = 0,
    MIT_MARKER_QUEST = 1,
    MIT_MARKER_QUEST_DOOR = 2,
    MIT_MARKER_PLAYERSET = 3,
    MIT_MARKER_ENEMY = 4,
    MIT_MARKER_LOCATIONS = 5,
    MIT_MARKER_ENEMY_TARGETED = 6,
    MIT_MARKER_POWER_ARMOR = 7,
    MIT_MARKER_DOGMEAT = 8,
    MIT_MARKER_TEAMMATE = 9,
    MIT_MARKER_RECON = 10
};

// src: PDB 1.10.155 (class, enumeration, the enumerators, member)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget, const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope, bool abValidatePath);
};

// src: PDB 1.10.155 (class, members; the size, 0x58)
class CalculateCompassMarkersFunctor
{
public:
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahCompassRef,
                               MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile);
    void UpdateLocationMarkers();
    void UpdateEnemyMarkers();
    void ClearParamList();

    uint8_t unknown000[0x38];
    uint8_t unknown038[0x18];
    unsigned int uiLocationUpdateIndex;  // 0x50
    uint8_t unknown054[4];
};

namespace InterfaceStrings
{
    // src: PC_PDB_2019 0x14204ca50
    const BSFixedString& QWorkshopMenu();
}

class UI;

// pinstanceS (src: PDB 1.10.155), QInstancePtr's function-local static of the UI singleton base: the UI instance pointer, read through its placeholder.
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: PDB 1.10.155 (class, member; the singleton accessor of its base)
class UI
{
public:
    static UI* QInstance() { return BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer; }

    bool GetMenuOpen(const BSFixedString& arMenuName);
};

// the INI setting bShowPowerArmorCompassMarker (src: PDB 1.10.155, named in the shared map)
extern SettingT<INISettingCollection> bShowPowerArmorCompassMarker;

// src: PDB 1.10.155 (class, member)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();

    bool GetInterior() const;
};

// src: PDB 1.10.155 (class, base, members, the member template, the method)
class PlayerCharacter : public TESObjectREFR
{
public:
    void RefreshQuestTargets();

    template <class TFunctor>
    void ForEachQuestTarget(TFunctor& arFunctor);

    uint8_t unknown008[0xbbc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // bc4
    TeleportPath* pPlayerMarkerPath;                                                   // bc8
    uint8_t unknownbd0[0x1c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    uint8_t unknownd94[4];
    TeleportPath* pLastUsedPowerArmorMarkerPath;  // d98

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker()
    {
        return hPlayerMapMarker;
    }
    TeleportPath* QPlayerMarkerPath() { return pPlayerMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor()
    {
        return hLastUsedPowerArmor;
    }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
};


// pPlayer (src: PDB 1.10.155): the player, a .data global the shared map does not name, read through its placeholder
extern NiPointer<PlayerCharacter> pPlayer_2;

// src: PDB 1.10.155 (class, members; the size, 0x13a0)
class HUDDataModel
{
private:
    void UpdateCompassModel();

public:
    uint8_t unknown000[0x1340];
    CalculateCompassMarkersFunctor CompassMarkerFunctor;  // 1340
    BSSpinLock CompassMarkerArrayLock;                    // 1398
};

// src: PC_PDB_2019 0x140a51c40
void HUDDataModel::UpdateCompassModel()
{
    BSAutoLock<BSSpinLock> lock(CompassMarkerArrayLock);
    CompassMarkerFunctor.ClearParamList();
    pPlayer_2->RefreshQuestTargets();
    pPlayer_2->ForEachQuestTarget(CompassMarkerFunctor);
    if (!UI::QInstance()->GetMenuOpen(InterfaceStrings::QWorkshopMenu()))
    {
        if (!pPlayer_2->GetInterior()) CompassMarkerFunctor.UpdateLocationMarkers();
        CompassMarkerFunctor.UpdateEnemyMarkers();
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerSetMarker = MapMarker::GetTrackingRef(
        pPlayer_2->QPlayerMapMarker(), pPlayer_2->QPlayerMarkerPath(), MapMarker::MS_LOCAL, false);
    CompassMarkerFunctor.CalculateCompassAngle(hplayerSetMarker, MIT_MARKER_PLAYERSET, false, false);

    if (bShowPowerArmorCompassMarker.uValue.b)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hpowerArmorMarker = MapMarker::GetTrackingRef(
            pPlayer_2->QLastUsedPowerArmor(), pPlayer_2->QLastUsedPowerArmorMarkerPath(), MapMarker::MS_LOCAL, false);
        CompassMarkerFunctor.CalculateCompassAngle(hpowerArmorMarker, MIT_MARKER_POWER_ARMOR, false, false);
    }
}
}   // namespace ns_HUDDataModel_UpdateCompassModel

// @f4 0x140a56d50  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ColorUpdateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ColorUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ColorUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = static_cast<BSTGlobalEvent::EventSource<ColorUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ColorUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor

// @f4 0x140a56e00  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct DoBeforeNewOrLoadCompletedEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<DoBeforeNewOrLoadCompletedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<DoBeforeNewOrLoadCompletedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_DoBeforeNewOrLoadCompletedEvent = static_cast<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor

// @f4 0x140a56eb0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct QueueSurvivalBumpDownMessage;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>* BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<QueueSurvivalBumpDownMessage> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<QueueSurvivalBumpDownMessage> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_QueueSurvivalBumpDownMessage = static_cast<BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<QueueSurvivalBumpDownMessage>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_QueueSurvivalBumpDownMessage_ctor

// @f4 0x140a56f60  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct RevertPlayerCharacterEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>* BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<RevertPlayerCharacterEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<RevertPlayerCharacterEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_RevertPlayerCharacterEvent = static_cast<BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<RevertPlayerCharacterEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_RevertPlayerCharacterEvent_ctor

// @f4 0x140a57010  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ConditionBoyEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<ConditionBoyEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<ConditionBoyEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<ConditionBoyEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor

// @f4 0x140a570c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_FaderMenuDisplayState {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class FaderMenuDisplayState;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<FaderMenuDisplayState> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<FaderMenuDisplayState> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<FaderMenuDisplayState> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_FaderMenuDisplayState

// @f4 0x140a57170  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerActivatePickRefEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerActivatePickRefEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActivatePickRefEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerActivatePickRefEvent

// @f4 0x140a57220  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAutoAimActorEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerAutoAimActorEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent

// @f4 0x140a572d0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class SaveLoadMessageStringEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_SaveLoadMessageStringEvent

// @f4 0x140a57380  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_VATSCommandTargetEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class VATSCommandTargetEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<VATSCommandTargetEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<VATSCommandTargetEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSCommandTargetEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSCommandTargetEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_VATSCommandTargetEvent

// @f4 0x140a57430  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ctor_VATSForcedEnemyHealthPercentEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class VATSForcedEnemyHealthPercentEvent;
template <class T> class BSTValueRequestEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_VATSForcedEnemyHealthPercentEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<VATSForcedEnemyHealthPercentEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_VATSForcedEnemyHealthPercentEvent

// @f4 0x140a574e0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class ConditionBoyEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ConditionBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ConditionBoyEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ConditionBoyEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = static_cast<BSTGlobalEvent::EventSource<ConditionBoyEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ConditionBoyEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor

// @f4 0x140a57590  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_FaderMenuDisplayState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class FaderMenuDisplayState;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<FaderMenuDisplayState>* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<FaderMenuDisplayState> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<FaderMenuDisplayState> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = static_cast<BSTGlobalEvent::EventSource<FaderMenuDisplayState>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<FaderMenuDisplayState>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_FaderMenuDisplayState_ctor

// @f4 0x140a57640  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerActivatePickRefEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerActivatePickRefEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerActivatePickRefEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = static_cast<BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor

// @f4 0x140a576f0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerAutoAimActorEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerAutoAimActorEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerAutoAimActorEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent = static_cast<BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerAutoAimActorEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerAutoAimActorEvent_ctor

// @f4 0x140a577a0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class SaveLoadMessageStringEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<SaveLoadMessageStringEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<SaveLoadMessageStringEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = static_cast<BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<SaveLoadMessageStringEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor

// @f4 0x140a57850  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class SaveLoadMessageTypeEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>* BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<SaveLoadMessageTypeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<SaveLoadMessageTypeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_SaveLoadMessageTypeEvent = static_cast<BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<SaveLoadMessageTypeEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_SaveLoadMessageTypeEvent_ctor

// @f4 0x140a57900  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class VATSCommandTargetEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<VATSCommandTargetEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<VATSCommandTargetEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<VATSCommandTargetEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent = static_cast<BSTGlobalEvent::EventSource<VATSCommandTargetEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<VATSCommandTargetEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_VATSCommandTargetEvent_ctor

// @f4 0x140a579b0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_VATSForcedEnemyHealthPercentEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class VATSForcedEnemyHealthPercentEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<VATSForcedEnemyHealthPercentEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<VATSForcedEnemyHealthPercentEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent = static_cast<BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<VATSForcedEnemyHealthPercentEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_VATSForcedEnemyHealthPercentEvent_ctor

// @f4 0x140a59670  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);



// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};

// The value of HUDEnemyHealthDisplayEvent: a string and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (one BSFixedString destroyed, 24 bytes before the flag)
struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    uint32_t pad08;
    uint32_t pad0C;
    uint32_t pad10;
    uint32_t pad14;
};
template <>
struct BSTValueEventValue<HUDEnemyHealthDisplayEvent> {
    typedef HUDEnemyHealthDisplayData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};


// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<HUDEnemyHealthDisplayEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValue();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDEnemyHealthDisplayEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDEnemyHealthDisplayEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent->source.BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent(this);
    }
    BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValue();
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_dtor

// @f4 0x140a59760  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_dtor {
// BSFixedString: a pooled engine string, one pointer wide (the game's own destructor is called).
class BSFixedString
{
public:
	~BSFixedString();

	const char* m_data;
};

void BSFixedStringCS_dtor(void* a_string);

// The other one-pointer string kind the value holds; its destructor is the routine at 0x141b427e0.
struct PooledStringB
{
	~PooledStringB() { BSFixedStringCS_dtor(this); }

	const char* m_data;
};

// The value this source holds: two one-pointer strings (layout from this destructor).
class SaveLoadMessageStringEvent
{
public:
	PooledStringB m_first;
	BSFixedString m_second;
};


template <class Event>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}
	virtual int ProcessEvent(const Event* a_event, void* a_source);
};


// The global source of value requests; value event sources register with its sink list at +0x10.
struct ValueRequestEventSourceLayout
{
	void* m_unk00;
	void* m_unk08;
	void* m_sinks;
};

extern ValueRequestEventSourceLayout* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent;

void BSTEventSource_UnregisterSink_SaveLoadMessageStringEvent(void* a_sinks, void* a_sink);
void BSTValueEventSource_SaveLoadMessageStringEvent_ClearValue(void* a_source);

// A value event source: answers value requests for T with the value it holds (the lock after the value).
template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
	virtual ~BSTValueEventSource();

	BSTOptional<T> m_value;
	void* m_lock;
};

// src: RTTI (the vtable ??_7?$BSTValueEventSource@VSaveLoadMessageStringEvent@@@@6B@ this destructor installs)
// Unregisters from the global source of value requests, clears the held value through BSTValueEventSource_SaveLoadMessageStringEvent_ClearValue, then the
// members and the base are destroyed.
template <>
BSTValueEventSource<SaveLoadMessageStringEvent>::~BSTValueEventSource()
{
	if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent)
		BSTEventSource_UnregisterSink_SaveLoadMessageStringEvent(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_SaveLoadMessageStringEvent->m_sinks, this);
	BSTValueEventSource_SaveLoadMessageStringEvent_ClearValue(this);
}
}   // namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_dtor

// @f4 0x140a59bb0
namespace ns_CalculateCompassMarkersFunctor_dtor {
// src: PC_PDB_2019 0x140a59bb0
// CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor() (Game/Interface/HUD/HUDDataModel.cpp): frees the
// compass location indices, then the marker arena.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>; its destructor is out of line)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    ~BSTObjectArena();

    void* pHead;          // 00
    void** ppTail;        // 08
    void* pCurr;          // 10
    void* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
};

class HUDMarkerData;

// src: PC_PDB_2019 (CalculateCompassMarkersFunctor)
class CalculateCompassMarkersFunctor
{
public:
    ~CalculateCompassMarkersFunctor();

    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;   // 00
    BSTArray<unsigned int, BSTArrayHeapAllocator> CompassLocationIndices;       // 38
    unsigned int uiLocationUpdateIndex;                                          // 50
};

CalculateCompassMarkersFunctor::~CalculateCompassMarkersFunctor()
{
}
}   // namespace ns_CalculateCompassMarkersFunctor_dtor

// @f4 0x140a59c40
namespace ns_HUDTargetHealthModel_dtor {
struct BSFixedString
{
    const char* data;
    ~BSFixedString();
};

class HUDEnemyHealthDisplayEvent
{
public:
    BSFixedString name;
    char pad[16];
};

template <class T>
struct BSTOptional
{
    char storage[sizeof(T)];
    bool hasValue;
    T* GetPtr() { return reinterpret_cast<T*>(storage); }
    ~BSTOptional()
    {
        if (hasValue)
        {
            GetPtr()->~T();
            hasValue = false;
        }
    }
};
class VATSCommandTargetEvent;
class PlayerAutoAimActorEvent;
class PlayerActivatePickRefEvent;
class VATSForcedEnemyHealthPercentEvent;


template <class T>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& a_event) {}
};

typedef BSTOptional<unsigned int> BSTOptionalHandle;

struct GlobalSource { char pad[0x10]; char source[1]; };

void BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValue(void* source);
void BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent(void* source, void* sink);
void BSTEventSource_PlayerActivatePickRefEvent_UnregisterSink(void* source, void* sink);
void BSTEventSource_PlayerAutoAimActorEvent_UnregisterSink(void* source, void* sink);
void BSTEventSource_VATSCommandTargetEvent_UnregisterSink(void* source, void* sink);
void BSTEventSource_VATSForcedEnemyHealthPercentEvent_UnregisterSink(void* source, void* sink);

extern GlobalSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
extern GlobalSource* BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent;
extern GlobalSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent;
extern GlobalSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;
extern GlobalSource* BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent;

template <class T> struct BSTValueEventSink : BSTEventSink<T>
{
    BSTOptional<unsigned int> optionalValue;
    char pad[0x10];
    ~BSTValueEventSink();
};

template <> inline BSTValueEventSink<VATSCommandTargetEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent) BSTEventSource_VATSCommandTargetEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_VATSCommandTargetEvent->source, this);
}
template <> inline BSTValueEventSink<PlayerAutoAimActorEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent) BSTEventSource_PlayerAutoAimActorEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAutoAimActorEvent->source, this);
}
template <> inline BSTValueEventSink<PlayerActivatePickRefEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent) BSTEventSource_PlayerActivatePickRefEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent->source, this);
}
template <> inline BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent) BSTEventSource_VATSForcedEnemyHealthPercentEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_VATSForcedEnemyHealthPercentEvent->source, this);
}

template <class T>
struct BSTValueEventSource : BSTEventSink<BSTValueRequestEvent<T> >
{
    BSTOptional<T> optionalValue;
    char pad[0x08];
    ~BSTValueEventSource()
    {
        if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent) BSTEventSource_UnregisterSink_HUDEnemyHealthDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent->source, this);
        BSTValueEventSource_HUDEnemyHealthDisplayEvent_ClearValue(this);
    }
};

struct HUDTargetHealthModel
{
    BSTValueEventSink<VATSCommandTargetEvent> VatsTargetEvent;
    BSTValueEventSink<PlayerAutoAimActorEvent> PlayerAutoAimActor;
    BSTValueEventSink<PlayerActivatePickRefEvent> PlayerActivatePickRef;
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> ForcedEnemyHealthPercent;
    char HealthDisplayTimer[24];
    BSTOptionalHandle hCurrentHealthTarget;
    int eCurrentTargetType;
    int padTarget;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;
    ~HUDTargetHealthModel();
};

// src: PC_PDB_2019 0x140a59c40
HUDTargetHealthModel::~HUDTargetHealthModel()
{
}
}   // namespace ns_HUDTargetHealthModel_dtor

// @f4 0x140a5aab0
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor {
// src: PC_PDB_2019 0x140a5aab0
// Game/Interface/HUD/HUDDataModel.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSFixedString
{
public:
    ~BSFixedString();

    const char* pString;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Layout from BSTGlobalEvent::EventSource<HUDObjectiveDisplayEvent>'s constructor (0x140a6bd20).  src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* pSink);

    struct SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase
    {
    };

    BSSpinLock kLock;
    SinkArray SinksA;
    SinkArray PendingRegisterA;
    SinkArray PendingUnregisterA;
    bool bNotifying;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};


template <class Traits>
struct BSTSingletonSDMBase : public Traits
{
};

template <class T, class Policy>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Policy> >, public Policy
{
};

namespace BSTGlobalEvent
{
    struct KillSDMEvent;

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent>,
                        public BSTSingletonSDM<EventSource<Event>, BSTSingletonSDMOpStaticBuffer<EventSource<Event> > >
    {
    public:
        static EventSource* GetInstance();

        BSTEventSource<Event> kSource;
    };

    template <class Event>
    inline void UnregisterSink(BSTEventSink<Event>* pSink)
    {
        if (EventSource<Event>* pSource = EventSource<Event>::GetInstance())
            pSource->kSource.UnregisterSink(pSink);
    }
}

// The value type's layout is from BSTValueEventSink<HUDEnemyHealthDisplayEvent>::BSTEventValueData's copy constructor
// (0x140a2c770): a string, two 4-byte values and three bytes.  Its member names are placeholders (the real ones are not known).
struct HUDEnemyHealthDisplayData
{
    BSFixedString strName;
    unsigned int uiLevel;
    float fHealthPercent;
    bool bLegendary;
    bool bEssential;
    bool bShow;
};

class HUDEnemyHealthDisplayEvent
{
public:
    typedef HUDEnemyHealthDisplayData ValueType;
};

template <class Event>
class BSTValueRequestEvent
{
};

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >'s singleton pointer
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >::GetInstance()
{
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDEnemyHealthDisplayEvent;
}

template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> >
{
public:
    virtual ~BSTValueEventSource()
    {
        BSTGlobalEvent::UnregisterSink<BSTValueRequestEvent<Event> >(this);
        ClearValue();
    }

    void ClearValue();

    BSTOptional<typename Event::ValueType> OptionalValue;
    BSSpinLock DataLock;
};

// BSTValueEventSource<HUDEnemyHealthDisplayEvent>::`scalar deleting destructor'
void* BSTValueEventSource_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor(BSTValueEventSource<HUDEnemyHealthDisplayEvent>* p, unsigned int uiFlags)
{
    p->BSTValueEventSource<HUDEnemyHealthDisplayEvent>::~BSTValueEventSource();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_scalar_deleting_dtor

// @f4 0x140a5c180  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ConditionBoyEvent_BroadcastEvent {
struct ConditionBoyData {
    uint32_t current;
    uint32_t total;
};

class ConditionBoyEvent {
public:
    ConditionBoyEvent() : hasValue(false) {}
    explicit ConditionBoyEvent(const ConditionBoyData& a_count) : count(a_count), hasValue(true) {}

    ConditionBoyData count;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<ConditionBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

inline BSTEventSource<ConditionBoyEvent>* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent) BSTGlobalEvent::EventSource<ConditionBoyEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    ConditionBoyData value;   // +0x08
    bool hasValue;               // +0x10
    uint8_t pad11[3];
    BSSpinLock lock;             // +0x14
};

// src: PC_PDB_2019 0x140a5c180
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<ConditionBoyEvent>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource()->Notify(ConditionBoyEvent(value));
    } else {
        GetEventSource()->Notify(ConditionBoyEvent());
    }
}
}   // namespace ns_BSTValueEventSource_ConditionBoyEvent_BroadcastEvent

// @f4 0x140a5c390  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct SDMName;
SDMName* BSFixedStringCS_ctor_2(SDMName* name, const SDMName& other);
void BSFixedStringCS_dtor(SDMName* name);

// Counted name string with its own copy and release.
struct SDMName
{
    void* data;

    SDMName(const SDMName& other) { BSFixedStringCS_ctor_2(this, other); }
    ~SDMName() { BSFixedStringCS_dtor(this); }
};

struct KillSDMEventData
{
    SDMName name;
    BSFixedString text;

    KillSDMEventData(const SDMName& sourceName, const BSFixedString& sourceText) : name(sourceName), text(sourceText) {}
};

// Event payload that is either empty or holds the name and text.
struct KillSDMEvent
{
    union
    {
        uint64_t align;
        char storage[sizeof(KillSDMEventData)];
    };
    bool valid;

    KillSDMEvent() : valid(false) {}

    KillSDMEvent(const SDMName& name, const BSFixedString& text) : valid(false)
    {
        new (storage) KillSDMEventData(name, text);
        valid = true;
    }

    ~KillSDMEvent()
    {
        if (valid)
            reinterpret_cast<KillSDMEventData*>(storage)->~KillSDMEventData();
    }
};

struct KillSDMEventSource
{
    void BSTEventSource_SaveLoadMessageStringEvent_Notify(const KillSDMEvent* event);
};

struct KillSDMEventHolder
{
    const void* const* vtable;
    void* unk08;
    KillSDMEventSource source;
};

struct EventSourceOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern KillSDMEventHolder* BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;
extern KillSDMEventHolder BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_SaveLoadMessageStringEvent;
extern EventSourceOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
KillSDMEventHolder* BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor(KillSDMEventHolder* holder, uint64_t* owner);

inline KillSDMEventHolder* GetKillSDMEventHolder()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent = BSTGlobalEvent_EventSource_SaveLoadMessageStringEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_SaveLoadMessageStringEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
    return BSTSingletonSDMBase_pinstanceS_EventSource_SaveLoadMessageStringEvent;
}

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }

    ~SpinLockGuard()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
};

struct SDMTracker
{
    uint64_t unk00;
    SDMName name;
    BSFixedString text;
    bool active;
    uint32_t unk1c;
    BSSpinLock lock;

    void BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent();
};

void SDMTracker::BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent()
{
    SpinLockGuard guard(&lock);
    if (active)
    {
        KillSDMEvent event(name, text);
        GetKillSDMEventHolder()->source.BSTEventSource_SaveLoadMessageStringEvent_Notify(&event);
    }
    else
    {
        KillSDMEvent event;
        GetKillSDMEventHolder()->source.BSTEventSource_SaveLoadMessageStringEvent_Notify(&event);
    }
}
}   // namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent

// @f4 0x140a5c9c0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<SaveLoadMessageStringEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<SaveLoadMessageStringEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_ClearValue

// @f4 0x140a5cb00  bscore/BSTOptional.h:348
namespace ns_BSTOptional_SaveLoadMessageStringData_Create {
// src: symbol map - BSFixedString (its copy constructor is in the map).
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    const char* data;
};

struct BSFixedStringCS;
// Copy constructor of the first name's string type.
void BSFixedStringCS_ctor_2(BSFixedStringCS* name, const BSFixedStringCS* source);

struct BSFixedStringCS {
    const char* pData;
    BSFixedStringCS(const BSFixedStringCS& other) { BSFixedStringCS_ctor_2(this, &other); }
};

// A pair of names.
struct SaveLoadMessageStringData {
    BSFixedStringCS first;    // 00
    BSFixedString second;   // 08
    SaveLoadMessageStringData(const SaveLoadMessageStringData& other) : first(other.first), second(other.second) {}
};

// An optional pair: storage and a "set" flag.
struct OptionalPair {
    SaveLoadMessageStringData value;   // 00
    bool set;                  // 10
};

// Copy-construct the pair into the optional's storage and mark it set.
void BSTOptional_SaveLoadMessageStringData_Create(OptionalPair* optional, const SaveLoadMessageStringData* arValue)
{
    new (&optional->value) SaveLoadMessageStringData(*arValue);
    optional->set = true;
}
}   // namespace ns_BSTOptional_SaveLoadMessageStringData_Create

// @f4 0x140a5f760  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    __forceinline BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};

// The value of HUDEnemyHealthDisplayEvent: a string, two floats and three bytes.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (copied as a BSFixedString, two floats and three bytes)
struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    float value08;
    float value0C;
    bool pad10;
    bool pad11;
    bool pad12;
};
template <>
struct BSTValueEventValue<HUDEnemyHealthDisplayEvent> {
    typedef HUDEnemyHealthDisplayData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<HUDEnemyHealthDisplayEvent>::ProcessEvent(const BSTValueRequestEvent<HUDEnemyHealthDisplayEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDEnemyHealthDisplayEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<HUDEnemyHealthDisplayEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<HUDEnemyHealthDisplayEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<HUDEnemyHealthDisplayEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_HUDEnemyHealthDisplayEvent_ProcessEvent

// @f4 0x140a5f900  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    // BSTValueEventSource<SaveLoadMessageStringEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_SaveLoadMessageStringEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<SaveLoadMessageStringEvent>::ProcessEvent(const BSTValueRequestEvent<SaveLoadMessageStringEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<SaveLoadMessageStringEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<SaveLoadMessageStringEvent> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<SaveLoadMessageStringEvent>(optionalValue.GetValue()), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<SaveLoadMessageStringEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_ProcessEvent

// @f4 0x140a627d0  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_SetValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *storage; }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class SaveLoadMessageStringEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of SaveLoadMessageStringEvent: two strings.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (a
// BSFixedStringCS, then a BSFixedString)
struct SaveLoadMessageStringData {
    BSFixedStringCS first;
    BSFixedString second;
};
template <>
struct BSTValueEventValue<SaveLoadMessageStringEvent> {
    typedef SaveLoadMessageStringData Type;
};


// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};




// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void SetValue(ValueType& value);
    // BSTValueEventSource<SaveLoadMessageStringEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<SaveLoadMessageStringEvent>::SetValue(ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    optionalValue = arValue;
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_SaveLoadMessageStringEvent_SetValue

// @f4 0x140a628e0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_ConditionBoyEvent_SetValueIfDifferent {
template <class T>
struct BSTValueOptional {
    bool operator==(const T& a_value) const { return hasValue && value == a_value; }
    BSTValueOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

class ConditionBoyEvent;

namespace nsStatsMenuUtils {
class ConditionBoyFunctor {
public:
    bool operator==(const ConditionBoyFunctor& a_rhs) const;

    uint32_t BodyFlags;   // +0x00
    uint32_t HeadFlags;   // +0x04
};
}

template <class E>
class BSTValueEventSource {
public:
    void BroadcastEvent();
    bool SetValueIfDifferent(const nsStatsMenuUtils::ConditionBoyFunctor& arValue);

    uint64_t unk00;
    BSTValueOptional<nsStatsMenuUtils::ConditionBoyFunctor> value;   // +0x08
    BSSpinLock lock;                            // +0x14
};

// src: PC_PDB_2019 0x140a628e0
// Stores the new value and broadcasts it when it differs from the current one; returns whether it changed.
template <>
bool BSTValueEventSource<ConditionBoyEvent>::SetValueIfDifferent(const nsStatsMenuUtils::ConditionBoyFunctor& arValue)
{
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(value == arValue);
    if (changed & changed) {
        value = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_ConditionBoyEvent_SetValueIfDifferent

// @f4 0x142a7fa40  game/interface/hud/HUDDataModel.cpp:41
namespace ns_init_bShowPowerArmorCompassMarker {
// src: PC_PDB_2019 0x142a7fa40: bShowPowerArmorCompassMarker. One definition, two functions: its dynamic initializer 0x142a7fa40 and its atexit
// destructor 0x142bca170.
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);
}   // namespace ns_init_bShowPowerArmorCompassMarker

// @f4 0x142a7faa0  game/interface/hud/HUDDataModel.cpp:31
namespace ns_init_bShowQuickLoadingMessage {
// src: PC_PDB_2019 0x142a7faa0: bShowQuickLoadingMessage. One definition, two functions: its dynamic initializer 0x142a7faa0 and its atexit
// destructor 0x142bca1b0.
SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
}   // namespace ns_init_bShowQuickLoadingMessage

// @f4 0x142a7fb80  game/interface/hud/HUDDataModel.cpp:33
namespace ns_init_iSurvivalBumpDownMessageDelayCount {
// src: PC_PDB_2019 0x142a7fb80: iSurvivalBumpDownMessageDelayCount. One definition, two functions: its dynamic initializer 0x142a7fb80 and its atexit
// destructor 0x142bca1f0.
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
}   // namespace ns_init_iSurvivalBumpDownMessageDelayCount

// @f4 0x142a7fbe0  game/interface/hud/HUDDataModel.cpp:32
namespace ns_init_uSaveLoadMessageMinDuration {
// src: PC_PDB_2019 0x142a7fbe0: uSaveLoadMessageMinDuration. One definition, two functions: its dynamic initializer 0x142a7fbe0 and its atexit
// destructor 0x142bca230.
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
}   // namespace ns_init_uSaveLoadMessageMinDuration

// @f4 0x142bca170
namespace ns_atexit_bShowPowerArmorCompassMarker {
// src: PC_PDB_2019 0x142a7fa40: bShowPowerArmorCompassMarker. One definition, two functions: its dynamic initializer 0x142a7fa40 and its atexit
// destructor 0x142bca170.
SettingT<INISettingCollection> bShowPowerArmorCompassMarker("bShowPowerArmorCompassMarker:Interface", false);
}   // namespace ns_atexit_bShowPowerArmorCompassMarker

// @f4 0x142bca1b0
namespace ns_atexit_bShowQuickLoadingMessage {
// src: PC_PDB_2019 0x142a7faa0: bShowQuickLoadingMessage. One definition, two functions: its dynamic initializer 0x142a7faa0 and its atexit
// destructor 0x142bca1b0.
SettingT<INISettingCollection> bShowQuickLoadingMessage("bShowQuickLoadingMessage:Interface", false);
}   // namespace ns_atexit_bShowQuickLoadingMessage

// @f4 0x142bca1f0
namespace ns_atexit_iSurvivalBumpDownMessageDelayCount {
// src: PC_PDB_2019 0x142a7fb80: iSurvivalBumpDownMessageDelayCount. One definition, two functions: its dynamic initializer 0x142a7fb80 and its atexit
// destructor 0x142bca1f0.
SettingT<INISettingCollection> iSurvivalBumpDownMessageDelayCount("iSurvivalBumpDownMessageDelayCount:Interface", 5);
}   // namespace ns_atexit_iSurvivalBumpDownMessageDelayCount

// @f4 0x142bca230
// src: PC_PDB_2019 0x142a7fbe0: uSaveLoadMessageMinDuration. One definition, two functions: its dynamic initializer 0x142a7fbe0 and its atexit
// destructor 0x142bca230.
SettingT<INISettingCollection> uSaveLoadMessageMinDuration("uSaveLoadMessageMinDuration:Interface", 1500u);
