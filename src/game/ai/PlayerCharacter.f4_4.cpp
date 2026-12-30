// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <windows.h>
#include <time.h>
#include <float.h>
#include <type_traits>
#include "shared/DFALL.h"
#include "BSHandleRefObject.h"
#include "ActorValueOwner.h"
#include "ActorState.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BGSActorCellEvent.h"
#include "AIProcess.h"
#include "types/DoorTeleportData.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/BSPathingSolution.h"
#include "types/DialoguePackage.h"
#include "types/CombatGroup.h"
#include "types/BGSLocation.h"
#include "types/Crime.h"
#include "types/EffectSetting.h"
#include "types/BGSScene.h"
#include "types/MenuModeChangeEvent.h"
#include "types/MemoryManager.h"

// @f4 0x140e97440  game/ai/PlayerCharacter.cpp:963
namespace ns_PlayerCharacter_ctor {
// The player's constructor. The base classes below are declared only as far as this constructor needs them:
// their own constructors live in other units, so they are declared novtable and Actor forwards to its constructor.

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MenuOpenCloseEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;
class PlayerCommandTypeEvent;
class PlayerAutoAimActorEvent;
class Actor;
class PlayerCharacter;
struct GlobalValueEventSource;
struct UserInterface;
struct InputEnableManager;
struct PerkEventSource;
struct WorldManager;
struct AuxiliaryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);   // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);                        // src: symbol map (MemoryManager::Deallocate)
void* NiMalloc_uint64(size_t size);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

static inline void* AllocateGameMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

static inline void FreeGameMemory(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// A spin lock as its constructor leaves it.
struct InitializedSpinLock : BSSpinLock {
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void Clear()
    {
        if (allocator.data)
            base.size = 0;
    }

    __forceinline void SetSize(uint32_t count)
    {
        if (count == 0) {
            Clear();
        } else {
            const uint32_t oldSize = base.size;
            if (count != oldSize) {
                const uint32_t capacity = allocator.capacity;
                if (count > capacity) {
                    bool allocated;
                    if (capacity == 0)
                        allocated = BSTArrayHeapAllocator_Allocate(&allocator, count, sizeof(T));
                    else
                        allocated = BSTArrayHeapAllocator_Reallocate(&allocator, count, oldSize, 0, 0, sizeof(T));
                    if (!allocated)
                        return;
                }
            }
        }
        base.size = count;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class Event>
class BSTEventSink {
public:
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

// src: PC_PDB_2019 PlayerCharacter
template <class Event>
struct BSTEventSource {
    InitializedSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    BSTEventSource() : lock(InitializedSpinLock()), notifying(false) {}
};

// src: symbol map (the vtable names of PlayerCharacter)
class TESFileArray;
class __declspec(novtable) TESForm {
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004(); virtual void Unk005(); virtual void Unk006(); virtual void Unk007();
    virtual void Unk008(); virtual void Unk009(); virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014(); virtual void Unk015();
    virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019(); virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023();
    virtual void Unk024(); virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029(); virtual void Unk030(); virtual void Unk031();
    virtual void Unk032(); virtual void Unk033(); virtual void Unk034(); virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044(); virtual void Unk045(); virtual void Unk046(); virtual void Unk047();
    virtual void Unk048(); virtual void Unk049(); virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054(); virtual void Unk055();
    virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059(); virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063();
    virtual void Unk064(); virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069(); virtual void Unk070(); virtual void Unk071();
    virtual void Unk072(); virtual void Unk073(); virtual void Unk074(); virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084(); virtual void Unk085(); virtual void Unk086(); virtual void Unk087();
    virtual void Unk088(); virtual void Unk089(); virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094(); virtual void Unk095();
    virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099(); virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103();
    virtual void Unk104(); virtual void Unk105(); virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109(); virtual void Unk110(); virtual void Unk111();
    virtual void Unk112(); virtual void Unk113(); virtual void Unk114(); virtual void Unk115(); virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123(); virtual void Unk124(); virtual void Unk125(); virtual void Unk126(); virtual void Unk127();
    virtual void Unk128(); virtual void Unk129(); virtual void Unk130(); virtual void Unk131(); virtual void Unk132(); virtual void Unk133(); virtual void Unk134(); virtual void Unk135();
    virtual void Unk136(); virtual void Unk137(); virtual void Unk138(); virtual void Unk139(); virtual void Unk140(); virtual void Unk141(); virtual void Unk142(); virtual void Unk143();
    virtual void Unk144(); virtual void Unk145(); virtual void Unk146(); virtual void Unk147(); virtual void Unk148(); virtual void Unk149(); virtual void Unk150(); virtual void Unk151();
    virtual void Unk152(); virtual void Unk153(); virtual void Unk154(); virtual void Unk155(); virtual void Unk156(); virtual void Unk157(); virtual void Unk158(); virtual void Unk159();
    virtual void Unk160(); virtual void Unk161(); virtual void Unk162(); virtual void Unk163(); virtual void Unk164(); virtual void Unk165(); virtual void Unk166(); virtual void Unk167();
    virtual void Unk168(); virtual void Unk169(); virtual void Unk170(); virtual void Unk171(); virtual void Unk172(); virtual void Unk173(); virtual void Unk174(); virtual void Unk175();
    virtual void Unk176(); virtual void Unk177(); virtual void Unk178(); virtual void Unk179(); virtual void Unk180(); virtual void Unk181(); virtual void Unk182(); virtual void Unk183();
    virtual void Unk184(); virtual void Unk185(); virtual void Unk186(); virtual void Unk187(); virtual void Unk188(); virtual void Unk189(); virtual void Unk190(); virtual void Unk191();
    virtual void Unk192(); virtual void Unk193(); virtual void Unk194(); virtual void Unk195(); virtual void Unk196(); virtual void Unk197(); virtual void Unk198(); virtual void Unk199();
    virtual void SetAIControlled(bool controlled);

    TESFileArray* unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18;
};


// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IAnimationGraphManagerHolder {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IKeywordFormBase {
public:
    virtual void Unk0();
};


// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) MagicTarget {
public:
    virtual void Unk0();
    void* unk08;
    void* unk10;
};


// src: symbol map (the vtable names of PlayerCharacter)
class __declspec(novtable) IPostAnimationChannelUpdateFunctor {
public:
    virtual void Unk0();
};

// src: symbol map (the vtable names of PlayerCharacter)
class IMovementPlayerControlsFilter {
public:
    virtual void Unk0() = 0;
};

// src: PC_PDB_2019 PlayerCharacter
struct BSPointerHandle {
    uint32_t handle;

    BSPointerHandle() : handle(0) {}
    explicit BSPointerHandle(uint32_t h) : handle(h) {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        handle = other.handle;
        return *this;
    }
};

// src: reasoned name (the reference class between TESForm and Actor)
class __declspec(novtable) TESObjectREFR : public TESForm,
                                           public BSHandleRefObject,
                                           public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                                           public BSTEventSink<BSAnimationGraphEvent>,
                                           public BSTEventSink<BGSInventoryListEvent::Event>,
                                           public IAnimationGraphManagerHolder,
                                           public IKeywordFormBase,
                                           public ActorValueOwner {
public:
    std::aligned_storage<0xb0, 8>::type unk060;
};

void Actor_ctor(Actor* actor, bool backgroundActor);

struct ProcessLists;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

struct ProcessLists {
    static ProcessLists* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_ProcessLists; }

    void RemoveReference(const BSPointerHandle& handle, uint32_t level);
};

// src: PC_PDB_2019 PlayerCharacter
class __declspec(novtable) Actor : public TESObjectREFR,
                                   public MagicTarget,
                                   public ActorState,
                                   public BSTEventSink<BSMovementDataChangedEvent>,
                                   public BSTEventSink<BSTransformDeltaEvent>,
                                   public BSTEventSink<BSSubGraphActivationUpdate>,
                                   public BSTEventSink<bhkCharacterMoveFinishEvent>,
                                   public BSTEventSink<bhkNonSupportContactEvent>,
                                   public BSTEventSink<bhkCharacterStateChangeEvent>,
                                   public IPostAnimationChannelUpdateFunctor {
public:
    explicit Actor(bool backgroundActor);

    BSPointerHandle GetActorHandle();
    uint32_t GetCurrentProcessType();

    std::aligned_storage<0xb0, 8>::type unk170;
    PerkEventSource* unk220Storage[22];
    uint32_t unk2d0;
    std::aligned_storage<0x28, 8>::type unk2d8;
    AIProcess* unk300;
    std::aligned_storage<0x130, 8>::type unk308;
    uint32_t unk438;
    uint32_t unk43c;
    std::aligned_storage<0x50, 8>::type unk440;
};

// src: PC_PDB_2019 PlayerCharacter
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

// src: PC_PDB_2019 PlayerCharacter
struct NiPoint3A : NiPoint3 {
    float pad;

    NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}
};

extern const NiPoint3 NiPoint3_ZERO;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

extern const BSPointerHandle BSUntypedPointerHandle_21_5_hNull;
BSPointerHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* reference);

// src: PC_PDB_2019 PlayerCharacter
struct AITimeStamp {
    float time;

    AITimeStamp() : time(-FLT_MAX) {}
};

// src: PC_PDB_2019 PlayerCharacter
struct BSSoundHandle {
    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;

    BSSoundHandle() : soundID(0xFFFFFFFF), assumeSuccess(false), state(0) {}
};

extern const BSSoundHandle BSSoundHandle_NullHandle;

// src: PC_PDB_2019 PlayerCharacter
struct BSTHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const uint32_t* sentinel;
    uint64_t unk20;
    void* entries;

    explicit BSTHashMap(const uint32_t* endSentinel) : capacity(0), freeCount(0), freeIndex(0), sentinel(endSentinel), entries(nullptr) {}
};

extern const uint32_t BSTScatterTableKernel_deadbeef_CrimeGoldStruct;
extern const uint32_t BSTScatterTableKernel_deadbeef_StolenItemValueStruct;
extern const uint32_t BSTScatterTableKernel_deadbeef_FriendshipFactionsStruct;
extern const uint32_t BSTScatterTableKernel_deadbeef_QuestTargetArray;
extern const uint32_t BSTScatterTableKernel_deadbeef_SayOnceTimeStampStruct;

// src: PC_PDB_2019 PlayerCharacter
struct PlayerCoverData {
    NiPoint3 coverLocation;
    NiPoint3 peekLocation;
    AITimeStamp peekTime;
    float unk1c;
    float unk20;
    uint32_t unk24;
    bool unk28;

    PlayerCoverData() : coverLocation(NiPoint3_ZERO), peekLocation(NiPoint3_ZERO), unk1c(0.0f), unk20(0.0f), unk24(0), unk28(false) {}
};

// A list head as its constructor leaves it.
template <class T>
struct InitializedList : BSSimpleList<T> {
    InitializedList()
    {
        this->m_item = T();
        this->m_pkNext = nullptr;
    }
};

// src: PC_PDB_2019 PlayerCharacter
template <class TKey, class TVal>
class NiTMapItem {
public:
    NiTMapItem* m_pkNext;
    TKey m_key;
    TVal m_val;
};

// src: symbol map (the map's vtable name)
template <class TAlloc, class TKey, class TVal>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize = 37)
    {
        m_uiHashSize = hashSize;
        m_uiCount = 0;
        const size_t size = sizeof(NiTMapItem<TKey, TVal>*) * hashSize;
        m_ppkHashTable = static_cast<NiTMapItem<TKey, TVal>**>(NiMalloc_uint64(size));
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(NiTMapItem<TKey, TVal>*));
    }

    virtual void Unk0();

    uint32_t m_uiHashSize;
    NiTMapItem<TKey, TVal>** m_ppkHashTable;
    uint32_t m_uiCount;
};

// src: PC_PDB_2019 PlayerCharacter
template <class TKey, class TVal>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<TKey, TVal> >, TKey, TVal> {
public:
    NiTMap() {}
};

// src: PC_PDB_2019 PlayerCharacter
struct BSTSmallArray {
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint64_t inlineItems[2];
    BSTArrayBase base;

    BSTSmallArray() : capacity(0), local(1) { BSTArrayBase_ctor(&base); }
};

// src: PC_PDB_2019 PlayerCharacter
class TESWorldSpace;
class TESObjectCELL;
class TESObjectREFR;
struct PLAYER_TARGET_LOC {
    TESWorldSpace* unk00;
    TESObjectCELL* unk08;
    DoorTeleportData* unk10;
    NiPoint3 location;
    NiPoint3 angle;
    TESObjectREFR* unk30;
    void* unk38;
    void* unk40;
    BSPointerHandle unk48;
    BSPointerHandle unk4c;
    uint32_t unk50;
    bool unk54;
    bool unk55;
    bool unk56;
    bool unk57;
    bool unk58;

    PLAYER_TARGET_LOC()
        : unk00(nullptr), unk08(nullptr), unk10(nullptr), location(NiPoint3_ZERO), angle(NiPoint3_ZERO), unk30(nullptr),
          unk38(nullptr), unk40(nullptr), unk48(BSUntypedPointerHandle_21_5_hNull), unk4c(BSUntypedPointerHandle_21_5_hNull), unk50(0), unk54(false),
          unk55(true), unk56(false), unk57(false), unk58(true)
    {
    }
};

// src: reasoned name (reference-counted scene object)
class NiAVObject {
public:
    virtual void Unk0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 PlayerCharacter
template <class T>
struct NiPointer {
    T* object;

    NiPointer() : object(nullptr) {}

    void Reset()
    {
        T* const released = object;
        if (released) {
            object = nullptr;
            if (_InterlockedDecrement(&released->m_uiRefCount) == 0)
                released->DeleteThis();
        }
    }
};

// src: PC_PDB_2019 PlayerCharacter
struct PlayerActionObject {
    float timer;
    BSPointerHandle reference;
    uint32_t action;

    PlayerActionObject() : timer(-1.0f), reference(BSUntypedPointerHandle_21_5_hNull), action(16) {}
};

struct GlobalEventOwner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern GlobalEventOwner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

struct GlobalValueEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// src: symbol map (the vtable names of both instantiations)
template <class Event>
class BSTValueEventSource;


extern GlobalValueEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
extern GlobalValueEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent;
GlobalValueEventSource* BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(GlobalValueEventSource* source, void* owner);
void BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(void* registrations, BSTValueEventSource<PlayerCommandTypeEvent>* sink);
void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(BSTValueEventSource<PlayerCommandTypeEvent>* source);

template <>
class BSTValueEventSource<PlayerCommandTypeEvent> : public BSTEventSink<BSTValueRequestEvent<PlayerCommandTypeEvent> > {
public:
    __forceinline BSTValueEventSource() : value(0), valid(true), lock(InitializedSpinLock())
    {
        GlobalValueEventSource* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;
        if (!source) {
            source = BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCommandTypeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
            BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = source;
        }
        BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink(&source->unk10, this);
        BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(this);
    }

    virtual int ProcessEvent(const BSTValueRequestEvent<PlayerCommandTypeEvent>&, void*);

    uint32_t value;
    bool valid;
    InitializedSpinLock lock;
};

extern GlobalValueEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;
extern GlobalValueEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAutoAimActorEvent;
GlobalValueEventSource* BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent(GlobalValueEventSource* source, void* owner);
void BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink(void* registrations, BSTValueEventSource<PlayerAutoAimActorEvent>* sink);
void BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(BSTValueEventSource<PlayerAutoAimActorEvent>* source);

template <>
class BSTValueEventSource<PlayerAutoAimActorEvent> : public BSTEventSink<BSTValueRequestEvent<PlayerAutoAimActorEvent> > {
public:
    __forceinline explicit BSTValueEventSource(uint32_t initialValue) : value(initialValue), valid(true), lock(InitializedSpinLock())
    {
        GlobalValueEventSource* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent;
        if (!source) {
            source = BSTGlobalEvent_EventSource_ctor_PlayerAutoAimActorEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerAutoAimActorEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
            BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerAutoAimActorEvent = source;
        }
        BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink(&source->unk10, this);
        BSTValueEventSource_PlayerAutoAimActorEvent_BroadcastEvent(this);
    }

    virtual int ProcessEvent(const BSTValueRequestEvent<PlayerAutoAimActorEvent>&, void*);

    BSPointerHandle value;
    bool valid;
    InitializedSpinLock lock;
};

// src: PC_PDB_2019 PlayerCharacter
struct BSTOptional {
    uint32_t value[4];
    bool hasValue;

    BSTOptional() : hasValue(false) {}
};

// src: symbol map
class TeleportPath {
public:
    TeleportPath();

    static void* operator new(size_t size) { return AllocateGameMemory(size); }

    std::aligned_storage<0x50, 8>::type unk00;
};

// src: PC_PDB_2019 PlayerCharacter
struct Entries {
    BSTArray<void*> entries;

    Entries()
    {
        entries.Clear();
        entries.base.size = 0;
    }

    static void* operator new(size_t size) { return AllocateGameMemory(size); }
};

struct DroppedReferenceNode;
void BSSimpleList_dtor(BSSimpleList<BSPointerHandle>* node);

struct UserInterface {
    std::aligned_storage<0x18, 8>::type unk00;
    std::aligned_storage<0x58, 8>::type menuOpenCloseSource;
    std::aligned_storage<0x58, 8>::type menuModeChangeSource;
};

extern float fAiControlTimer;
extern AuxiliaryManager* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern AuxiliaryManager BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer;
AuxiliaryManager* PlayerCamera_ctor(AuxiliaryManager* manager);
void PlayerCamera_SetCameraTarget(AuxiliaryManager* manager, PlayerCharacter* player);
extern WorldManager* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern WorldManager BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer;
WorldManager* ViewCaster_ctor(WorldManager* manager);
void AIProcess_MoveToHigh(void* process, Actor* actor);
void TESObjectREFR_Events_RegisterForHit(BSTEventSink<TESHitEvent>* sink);
void TESForm_SetInitialized(TESForm* form, bool set);
void PlayerCharacter_ClearLastOneHandItems(PlayerCharacter* player);
void SettingHandlerMap_SettingUpdated(Setting* setting);
void Actor_CreateActorMover(PlayerCharacter* player);
void TESObjectREFR_SetEncounterZone(PlayerCharacter* player, void* group);
extern void* BGSEncounterZone_pNoZone;
extern UserInterface* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* source, BSTEventSink<MenuOpenCloseEvent>* sink);
void BSTEventSource_MenuModeChangeEvent_RegisterSink(void* source, BSTEventSink<MenuModeChangeEvent>* sink);
void BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(void* source, BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>* sink);
extern InputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void BSInputEnableManager_RegisterForUserEventEnabled(InputEnableManager* manager, BSTEventSink<UserEventEnabledEvent>* sink);     // src: symbol map (BSInputEnableManager::RegisterForUserEventEnabled)
void BSInputEnableManager_RegisterForOtherEventEnabled(InputEnableManager* manager, BSTEventSink<OtherEventEnabledEvent>* sink);    // src: symbol map (BSInputEnableManager::RegisterForOtherEventEnabled)
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;
extern SettingT<GameSettingCollection> fSortActorDistanceListTimer;   // src: symbol map (fSortActorDistanceListTimer)
extern SettingT<GameSettingCollection> fDialogueChangeRateFOV;   // src: symbol map (fDialogueChangeRateFOV)
extern SettingT<INISettingCollection> iPlayerCharacterImagespaceModifierAnimCount;    // src: symbol map (iPlayerCharacterImagespaceModifierAnimCount)

// src: PC_PDB_2019 PlayerCharacter
class TESFaction;
class BGSNote;
class TESClass;
class AlchemyItem;
class TESForm;
class BGSTextureSet;
class TESRace;
class ActorValueInfo;
class TESObjectWEAP;
class PlayerCharacter : public Actor,
                        public BSTEventSource<BGSActorCellEvent>,
                        public BSTEventSource<BGSActorDeathEvent>,
                        public BSTEventSource<PositionPlayerEvent>,
                        public BSTEventSource<PickRefUpdateEvent>,
                        public BSTEventSink<MenuOpenCloseEvent>,
                        public BSTEventSink<MenuModeChangeEvent>,
                        public BSTEventSink<UserEventEnabledEvent>,
                        public BSTEventSink<OtherEventEnabledEvent>,
                        public BSTEventSink<TESHitEvent>,
                        public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                        public IMovementPlayerControlsFilter {
public:
    PlayerCharacter();
    virtual int ProcessEvent(const BSActiveGraphIfInactiveEvent&, void*);
    virtual int ProcessEvent(const BSAnimationGraphEvent&, void*);
    virtual int ProcessEvent(const BGSInventoryListEvent::Event&, void*);
    virtual int ProcessEvent(const BSMovementDataChangedEvent&, void*);
    virtual int ProcessEvent(const BSTransformDeltaEvent&, void*);
    virtual int ProcessEvent(const BSSubGraphActivationUpdate&, void*);
    virtual int ProcessEvent(const bhkCharacterMoveFinishEvent&, void*);
    virtual int ProcessEvent(const bhkNonSupportContactEvent&, void*);
    virtual int ProcessEvent(const bhkCharacterStateChangeEvent&, void*);
    virtual int ProcessEvent(const MenuOpenCloseEvent&, void*);
    virtual int ProcessEvent(const MenuModeChangeEvent&, void*);
    virtual int ProcessEvent(const UserEventEnabledEvent&, void*);
    virtual int ProcessEvent(const OtherEventEnabledEvent&, void*);
    virtual int ProcessEvent(const TESHitEvent&, void*);
    virtual int ProcessEvent(const PerkValueEvents::PerkEntryUpdatedEvent&, void*);
    virtual void Unk0();

    void SetAIControlledToPos(bool controlled)
    {
        if (bAiControlledToPos)
            fAiControlTimer = 0.0f;
        bAiControlledToPos = controlled;
        SetAIControlled(!bAiControlledFromPos && !bAiControlledToPos && !bAiControlledPackage);
    }

    void SetAIControlledFromPos(bool controlled)
    {
        if (bAiControlledFromPos)
            fAiControlTimer = 0.0f;
        bAiControlledFromPos = controlled;
        SetAIControlled(!bAiControlledFromPos && !bAiControlledToPos && !bAiControlledPackage);
    }

    InitializedSpinLock ActorToDisplayOnHUDLock;
    InitializedSpinLock QuestTargetLock;
    BSTHashMap CrimeGoldMap;
    BSTHashMap StolenItemValueMap;
    PlayerCoverData CoverData;
    BSPointerHandle hCommandWaitMarker;
    BSTHashMap FactionOwnerFriendsMap;
    uint64_t pad6f8;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    BSTArray<BSPointerHandle> CurrentMapMarkers;
    BSTArray<void*> VelocityArray;
    BSTArray<BSPointerHandle> RunesCast;
    BSTArray<void*> pAnimationImageSpaceModifierA;
    BSTArray<void*> pAnimationImageSpaceInstanceA;
    BSTArray<void*> PlayerLights;
    InitializedList<void*> listQuestLog;
    BSTArray<void*> listObjectives;
    BSTHashMap QuestTargets;
    BSTHashMap CurrentSayOnceInfosMap;
    BSTHashMap CurrentSpeechRepeatMap;
    InitializedList<BSPointerHandle> DroppedRefList;
    NiTMap<uint32_t, uint8_t> RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    BSTSmallArray PipboyAnimSubGraph;
    PLAYER_TARGET_LOC kQueuedTargetLoc;
    PLAYER_TARGET_LOC QueuedFlightLoc;
    uint64_t pad9a8;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    BSTArray<uint32_t> RumorTopicInfoList;
    uint32_t TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int32_t iNumberofStealWarnings;
    float fStealWarningTimer;
    int32_t iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    AITimeStamp WarnToLeaveTimeStamp;
    AITimeStamp UsingTeleportDoorTimeStamp;
    NiPointer<NiAVObject> spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    uint32_t iJailSentence;
    NiPointer<NiAVObject> spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int32_t iVampireFeedDetection;
    uint32_t uiMapMarkerIterator;
    BSPointerHandle hForceActivateRef;
    BSPointerHandle hLoopingActivateRef;
    uint32_t uiDialogueCameraLastSceneID;
    PlayerActionObject PlayerActionObjectsA[15];
    uint32_t eMostRecentAction;
    BSPointerHandle hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTArray<void*> GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    uint32_t uiSecondsToSleepPerUpdate;
    uint32_t uiSleepSeconds;
    NiPointer<NiAVObject> sp1stPersonBipedAnim;
    NiPointer<NiAVObject> sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int32_t ihourstosleep;
    int32_t iAmountStolenSold;
    uint32_t uiValueStolen;
    BSPointerHandle hLastRiddenMount;
    BSPointerHandle hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    uint32_t uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    uint32_t pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint32_t iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    NiPointer<NiAVObject> sp1stPersonLight;
    NiPointer<NiAVObject> sp3rdPersonLight;
    NiPointer<NiAVObject> spPipboyLight;
    NiPointer<NiAVObject> spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
    BSPointerHandle hHomingTarget;
    float fHomingTargetTimer;
    NiPointer<NiAVObject> spTargeted3D;
    CombatGroup* pCombatGroup;
    BSTArray<BSPointerHandle> ActorsToDisplayOnTheHUDArray;
    BSTArray<void*> LastOneHandItemArray;
    uint32_t iTeammateCount;
    float fCombatTimer;
    float fYieldTimer;
    float fChaseTimer;
    float fDrawSheatheSafetyTimer;
    uint32_t uiActiveCombatantCount;
    BGSLocation* pCurrentLocation;
    AITimeStamp fCachedVelocityTimeStamp;
    float fTelekinesisDistance;
    float fCommandTimer;
    float fDialogueCameraChangeRate;
    float fFireWeaponEventTimer;
    uint32_t aeAnimationObjectAction;
    uint32_t eGrabType;
    BSPointerHandle hAssumedIdentity;
    char cMurder;
    uint8_t _PerkCount;
    uint8_t byCharGenFlag;
    Crime* pResistArrestCrime;
    Entries* pTintingData;
    BGSTextureSet* pComplexion;
    TESRace* pCharGenRace;
    EffectSetting* pCurrentAlchemyEffect;
    void* pCurrentTemperingInventoryItem;
    TESObjectREFR* pCommandTarget;
    TESObjectREFR* pWalkThroughDoor;
    uint32_t eCurrentCommand;
    uint32_t ePlayerDialogueInput;
    const ActorValueInfo* pStimpakTarget;
    float fVATSCriticalCharge;
    uint32_t uiVATSCriticalCount;
    uint32_t uiMaxVATSCriticalCount;
    float fTimeBlendingOutFirstPersonOffset;
    BSPointerHandle hLastMagnetismActor;
    NiPoint3 MagnetismActorPos;
    BSPointerHandle hWorkstationBeingLeft;
    BSPointerHandle hActorLeavingWorkstation;
    BGSScene* pAllowDialogueCameraScene;
    BSPointerHandle hHelloActor;
    TESObjectREFR* pWeaponAmmoRef;
    int32_t EquippingAmmoCount;
    float fDialogueCameraResumeTimer;
    BSPointerHandle hLastUsedPowerArmor;
    TeleportPath* pLastUsedPowerArmorMarkerPath;
    TESObjectWEAP* pLastUsedThrownWeapon;
    BSSoundHandle hPowerArmorInteriorSoundHandle;
    BSTArray<void*> LockedTerminalsA;
    BSTArray<void*> BoneMapping1stTo3rdA;
    BSTOptional SyncedXPChange;
    uint8_t eQueuedSwitch;
    uint32_t CharGenHUDMode;
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
    bool bOverAutoAimTarget : 1;
    bool bShowQuestItemsInInventory : 1;
    bool bHostileDetection : 1;
    bool bEscaping : 1;
    bool bForceQuestTargetRepath : 1;
    bool bSpeaking : 1;
    bool bIsSleeping : 1;
    bool bActorinSneakRange : 1;
    bool bGreetingPlayer : 1;
    bool bBeenAttacked : 1;
    bool bAllowEGMCacheClear : 1;
    bool bAiControlledToPos : 1;
    bool bAiControlledFromPos : 1;
    bool bAiControlledPackage : 1;
    bool bReturnToLastKnownGoodPosition : 1;
    bool bBeingChased : 1;
    bool bIs3rdPersonModelShown : 1;
    bool bHideFirstPersonGeometry : 1;
    bool bInsufficientChargeMessageShownL : 1;
    bool bInsufficientChargeMessageShownR : 1;
    bool bTarget3DDistant : 1;
    bool bPlayerInCombat : 1;
    bool bAttemptedYieldInCurrentCombat : 1;
    bool bCurrentAlchemyIsPoison : 1;
    bool bPositioning : 1;
    bool bCrimeReporting : 1;
    bool bHealthTutorialShown : 1;
    bool bMagickaTutorialShown : 1;
    bool bStaminaTutorialShown : 1;
    bool bGoToJailQueued : 1;
    bool bDoorAutosaveQueued : 1;
    bool bSprintToggled : 1;
    bool bUseHighSpeedLoading : 1;
    bool bSceneActionActive : 1;
    bool bSayingHello : 1;
    bool bDisabledRadio : 1;
    bool bUpdateAutoAimActor : 1;
    bool bAutoReload : 1;
    bool bUsingScopeWithOverlay : 1;
    bool bSteadyingWeapon : 1;
    bool bSpeechChallengeReward : 1;
    bool bBlendOutFirstPersonOffset : 1;
    bool bDialogueCameraConsiderResume : 1;
    bool bShouldFollowerSupressIdleChatter : 1;
    bool bIdleChatter : 1;
    bool bSwitchingPerspectives : 1;
    bool bOnElevator : 1;
    bool bSayCommandResponse : 1;
    bool bInLooksMenu : 1;
    bool bPlayingTimeFrozen : 1;
    bool bEverModded : 1;
};

// src: PC_PDB_2019 0x140e97440
PlayerCharacter::PlayerCharacter()
    : Actor(false),
      ActorToDisplayOnHUDLock(InitializedSpinLock()),
      QuestTargetLock(InitializedSpinLock()),
      CrimeGoldMap(&BSTScatterTableKernel_deadbeef_CrimeGoldStruct),
      StolenItemValueMap(&BSTScatterTableKernel_deadbeef_StolenItemValueStruct),
      hCommandWaitMarker(),
      FactionOwnerFriendsMap(&BSTScatterTableKernel_deadbeef_FriendshipFactionsStruct),
      LastKnownGoodPosition(NiPoint3_ZERO),
      LastKnownGoodNavmeshPosition(NiPoint3_ZERO),
      BulletAutoAim(NiPoint3_ZERO),
      QuestTargets(&BSTScatterTableKernel_deadbeef_QuestTargetArray),
      CurrentSayOnceInfosMap(&BSTScatterTableKernel_deadbeef_SayOnceTimeStampStruct),
      CurrentSpeechRepeatMap(&BSTScatterTableKernel_deadbeef_SayOnceTimeStampStruct),
      pCachedWorldspace(nullptr),
      ExteriorPosition(NiPoint3_INFINITY_POINT3),
      FlightGridCenter(NiPoint3_ZERO),
      pFlightMountPathingSolution(nullptr),
      pFlightMountPreloadCell(nullptr),
      TestChallangeInfoID(0),
      pClosestConversation(nullptr),
      pCurrentPrisonFaction(nullptr),
      iJailSentence(0),
      pCurrHolotape(nullptr),
      uiMapMarkerIterator(0),
      hForceActivateRef(),
      hLoopingActivateRef(),
      uiDialogueCameraLastSceneID(0),
      eMostRecentAction(15),
      hActorDoingPlayerCommand(),
      GrabUserRotation(NiPoint3_ZERO),
      hGrabbedObject(BSUntypedPointerHandle_21_5_hNull),
      fGrabObjectWeight(0.0f),
      fGrabDistance(0.0f),
      uiSleepSeconds(0),
      p1stPersonTorso(nullptr),
      p1stPersonEye(nullptr),
      fEyeHeight(118.0f),
      fEncumberedTimer(0.0f),
      fPowerAttackTimer(0.0f),
      fAutoReloadTimer(-1.0f),
      fPivotToFaceCamera(0.0f),
      ihourstosleep(0),
      iAmountStolenSold(0),
      uiValueStolen(0),
      hLastRiddenMount(),
      hLightTarget(),
      fSortActorDistanceTimer(0.0f),
      fSitHeadingDelta(0.0f),
      hPlayerMapMarker(),
      uiSkillTrainingsThisLevel(0),
      pDefaultClass(nullptr),
      pPendingPoison(nullptr),
      iTotalPlayingTime(0),
      pLastKnownGoodLocation(nullptr),
      hAutoAimActor(BSUntypedPointerHandle_21_5_hNull.handle),
      hHomingTarget(BSUntypedPointerHandle_21_5_hNull),
      fHomingTargetTimer(0.0f),
      fDrawSheatheSafetyTimer(-FLT_MAX),
      fTelekinesisDistance(0.0f),
      fDialogueCameraChangeRate(fDialogueChangeRateFOV.uValue.f),
      fFireWeaponEventTimer(0.0f),
      eGrabType(0),
      hAssumedIdentity(),
      cMurder(0),
      _PerkCount(0),
      byCharGenFlag(0),
      pComplexion(nullptr),
      pCharGenRace(nullptr),
      pCurrentAlchemyEffect(nullptr),
      pCurrentTemperingInventoryItem(nullptr),
      pCommandTarget(nullptr),
      pWalkThroughDoor(nullptr),
      ePlayerDialogueInput(4),
      pStimpakTarget(nullptr),
      fVATSCriticalCharge(0.0f),
      uiVATSCriticalCount(0),
      uiMaxVATSCriticalCount(0),
      fTimeBlendingOutFirstPersonOffset(0.0f),
      hLastMagnetismActor(BSUntypedPointerHandle_21_5_hNull),
      MagnetismActorPos(NiPoint3_ZERO),
      hWorkstationBeingLeft(),
      hActorLeavingWorkstation(),
      pAllowDialogueCameraScene(nullptr),
      hHelloActor(BSUntypedPointerHandle_21_5_hNull),
      EquippingAmmoCount(-1),
      fDialogueCameraResumeTimer(0.0f),
      hLastUsedPowerArmor(),
      pLastUsedThrownWeapon(nullptr)
{
    bForceQuestTargetRepath = false;
    bIsSleeping = false;
    bGreetingPlayer = false;
    bBeenAttacked = false;
    bInsideMemoryHUDMode = false;
    bXPSyncedWithHUDNotification = false;
    bTravelUseDoor = false;
    bTransporting = false;
    bAiControlledPackage = false;
    bReturnToLastKnownGoodPosition = false;
    bIs3rdPersonModelShown = false;
    bHideFirstPersonGeometry = false;
    bAllowEGMCacheClear = true;
    bCrimeReporting = true;
    bAttemptedYieldInCurrentCombat = false;
    bCurrentAlchemyIsPoison = false;
    bPositioning = false;
    bHealthTutorialShown = false;
    bMagickaTutorialShown = false;
    eQueuedSwitch = 0;
    CharGenHUDMode = 0;
    bStaminaTutorialShown = false;
    bGoToJailQueued = false;
    bDoorAutosaveQueued = false;
    bSprintToggled = false;
    bUseHighSpeedLoading = false;
    bSceneActionActive = false;
    bSayingHello = false;
    bDisabledRadio = false;
    bUpdateAutoAimActor = true;
    bAutoReload = true;
    bUsingScopeWithOverlay = false;
    bSteadyingWeapon = false;
    bBlendOutFirstPersonOffset = false;
    bDialogueCameraConsiderResume = false;
    bShouldFollowerSupressIdleChatter = false;
    bIdleChatter = false;
    bSwitchingPerspectives = false;
    bOnElevator = false;
    bSayCommandResponse = false;
    bInLooksMenu = false;
    bPlayingTimeFrozen = false;
    bEverModded = false;

    TESObjectREFR_Events_RegisterForHit(this);
    TESForm_SetInitialized(this, false);

    AuxiliaryManager* auxiliaryManager = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    if (!auxiliaryManager) {
        auxiliaryManager = PlayerCamera_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerCamera_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera = auxiliaryManager;
    }
    PlayerCamera_SetCameraTarget(auxiliaryManager, this);

    if (!BSTSingletonSDMBase_pinstanceS_ViewCaster)
        BSTSingletonSDMBase_pinstanceS_ViewCaster = ViewCaster_ctor(&BSTSingletonSDMOpStaticBuffer_ViewCaster_QBuffer_cBuffer);

    ProcessLists::GetSingleton()->RemoveReference(GetActorHandle(), GetCurrentProcessType());
    AIProcess_MoveToHigh(unk300, this);
    ProcessLists::GetSingleton()->RemoveReference(GetActorHandle(), GetCurrentProcessType());
    BSPointerHandle emptyHandle = BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(nullptr);
    hForceActivateRef = emptyHandle;

    if (!bPlayingTimeFrozen)
        iLastPlayingTimeUpdate = GetTickCount64();
    for (int i = 0; i < 7; ++i)
        pCrimeCounts[i] = 0;
    iCharacterSeed = static_cast<uint32_t>(_time64(nullptr));

    PlayerCharacter* __restrict self = this;
    self->SetAIControlledToPos(false);
    self->SetAIControlledFromPos(false);
    unk2d0 &= ~0x400000u;
    PlayerCharacter_ClearLastOneHandItems(this);

    bShowQuestItemsInInventory = true;
    bBeingChased = false;
    bEscaping = false;
    MagicFailureSound = BSSoundHandle_NullHandle;

    while (DroppedRefList.m_pkNext) {
        BSSimpleList<BSPointerHandle>* const next = DroppedRefList.m_pkNext->m_pkNext;
        DroppedRefList.m_pkNext->m_pkNext = nullptr;
        BSSimpleList<BSPointerHandle>* const node = DroppedRefList.m_pkNext;
        if (node) {
            BSSimpleList_dtor(node);
            FreeGameMemory(node);
        }
        DroppedRefList.m_pkNext = next;
    }
    DroppedRefList.m_item = BSPointerHandle();

    bInsufficientChargeMessageShownL = false;
    bInsufficientChargeMessageShownR = false;
    fSortActorDistanceListTimer.uValue.f = 0.0f;
    SettingHandlerMap_SettingUpdated(&fSortActorDistanceListTimer);
    formFlags |= 0x400;
    fDropAngleMod = 0.0f;
    fLastDropAngleMod = 0.0f;
    Actor_CreateActorMover(this);

    iNumberofStealWarnings = 0;
    fStealWarningTimer = -1.0f;
    iNumberofPickpocketWarnings = 0;
    fPickPocketWarningTimer = -1.0f;
    WarnToLeaveTimeStamp.time = -FLT_MAX;
    UsingTeleportDoorTimeStamp.time = -FLT_MAX;

    pAnimationImageSpaceModifierA.SetSize(iPlayerCharacterImagespaceModifierAnimCount.uValue.u);
    pAnimationImageSpaceInstanceA.SetSize(iPlayerCharacterImagespaceModifierAnimCount.uValue.u);
    for (int index = 0; index < iPlayerCharacterImagespaceModifierAnimCount.uValue.i; ++index) {
        pAnimationImageSpaceModifierA[index] = nullptr;
        pAnimationImageSpaceInstanceA[index] = nullptr;
    }

    bSpeaking = false;
    kQueuedTargetLoc.unk58 = false;
    QueuedFlightLoc.unk58 = false;
    pCombatGroup = nullptr;
    iTeammateCount = 0;
    fCombatTimer = 0.0f;
    bPlayerInCombat = false;
    uiActiveCombatantCount = 0;
    fYieldTimer = 0.0f;
    fChaseTimer = 0.0f;
    TESObjectREFR_SetEncounterZone(this, BGSEncounterZone_pNoZone);
    pAIConversationRunning = nullptr;
    bHostileDetection = false;
    iVampireFeedDetection = 0;
    spTargeted3D.Reset();
    bTarget3DDistant = false;
    pCurrentLocation = nullptr;

    pPlayerMarkerPath = new TeleportPath;
    pLastUsedPowerArmorMarkerPath = new TeleportPath;

    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuOpenCloseSource, this);
    BSTEventSource_MenuModeChangeEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->menuModeChangeSource, this);
    BSTEventSource_PerkValueEvents_PerkEntryUpdatedEvent_RegisterSink(&unk220Storage, this);
    BSInputEnableManager_RegisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);
    BSInputEnableManager_RegisterForOtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);

    hActorDoingPlayerCommand = BSUntypedPointerHandle_21_5_hNull;
    aeAnimationObjectAction = 0x35;
    CachedVelocity = NiPoint3_ZERO;
    hLastRiddenMount = BSUntypedPointerHandle_21_5_hNull;
    hLightTarget = BSUntypedPointerHandle_21_5_hNull;
    pResistArrestCrime = nullptr;
    fCommandTimer = 0.0f;
    hCommandWaitMarker = BSUntypedPointerHandle_21_5_hNull;
    unk43c |= 0x2000;
    TESObjectREFR_pPlayerRefr = this;
    pTintingData = new Entries;
}
}   // namespace ns_PlayerCharacter_ctor
