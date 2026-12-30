// Functions of game/interface/PipboyStatsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <functional>
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/PipboyDataGroup.h"
#include "types/PipboyThrottleManager.h"

// @f4 0x140c40690  game/interface/PipboyStatsData.cpp:161
namespace ns_PipboyStatsData_Populate {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* apManager, int32_t* apInitState);
void* MemoryManager_Allocate(void* apManager, size_t auiSize, uint32_t auiAlignment, bool abAligned);

// Allocates from the engine's memory manager.
inline void* HeapAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiSize, 0, false);
}


namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
class ConditionBoyEvent;
namespace ActorItemEquipped
{
    struct Event;
}
namespace BGSInventoryItemEvent
{
    struct Event;
}


void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(BSTEventSource<ActorValueEvents::ActorValueChangedEvent>* apSource,
                   BSTEventSink<ActorValueEvents::ActorValueChangedEvent>* apSink);
void BSTEventSource_ConditionBoyEvent_RegisterSink(BSTEventSource<ConditionBoyEvent>* apSource, BSTEventSink<ConditionBoyEvent>* apSink);
void PlayerActiveEffectChanged_RegisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* apSink);
void ActorItemEquipped_RegisterSink(BSTEventSink<ActorItemEquipped::Event>* apSink);
void BGSInventoryItemEvent_RegisterSink(BSTEventSink<BGSInventoryItemEvent::Event>* apSink);

class TESBoundObject;

// The player reference, as far as this needs it.
class TESFileArray;
class PlayerCharacter
{
public:
    virtual ~PlayerCharacter();

    TESFileArray* pSourceFiles;                    // 08
    uint32_t uiFormFlags;                  // 10
    uint32_t uiFormID;                     // 14
    uint16_t sInGameFormFlags;             // 18
    uint8_t cFormType;                     // 1a
    void* pHandleRefObjectVtable;          // 20
    uint32_t uiHandleRefCount;             // 28
    void* pAnimationEventSinkVtable;       // 30
    void* pGraphManagerHolderVtable;       // 38
    void* pKeywordFormBaseVtable;          // 40
    void* pActorValueOwnerVtable;          // 48
    void* pActorValueStorage;              // 50
    void* pActorValueInfoTable;            // 58
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;  // 60
};

extern PlayerCharacter* pPlayer_2;
void TESObjectREFR_RegisterInventoryEventSink(PlayerCharacter* apRef, BSTEventSink<BGSInventoryListEvent::Event>* apSink);
uint32_t TESObjectREFR_GetInventoryObjectCount(const PlayerCharacter* apRef, const TESBoundObject* apObject);
extern TESBoundObject* StimpakObject_pForm;
extern TESBoundObject* RadAwayObject_pForm;

// The global source of condition-boy events, created on first use.
struct ConditionBoyEventSource
{
    void* pVtable;                                 // 00
    void* pGlobalEventList;                        // 08
    BSTEventSource<ConditionBoyEvent> Source;      // 10
};

struct GlobalEventManager
{
    void* pVtable;            // 00
    void* pReserved;          // 08
    void* pEventSourceList;   // 10
};

extern ConditionBoyEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
extern ConditionBoyEventSource BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent;
extern GlobalEventManager* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
ConditionBoyEventSource* BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor(ConditionBoyEventSource* apStorage, void* apEventSourceList);

inline ConditionBoyEventSource* GetConditionBoyEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->pEventSourceList);
    }
    return BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
}

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 auiParent);
    virtual ~PipboyValue();

    static void* operator new(size_t auiSize) { return HeapAllocate(auiSize); }
    static void operator delete(void* apMemory);

    uint32_t uiSerializationID;   // 08
    bool bNew;                    // 0c
    PipboyValue* pParentValue;    // 10
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent)
        : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
    {
    }
    virtual ~PipboyPrimitiveValue();

    T Value;   // 18
};

class PipboyObject : public PipboyValue
{
    friend class PipboyStatsData;

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

extern BSFixedString PipboyStatsData_BodyFlagKeySC;
extern BSFixedString PipboyStatsData_HeadFlagKeySC;
extern BSFixedString PipboyStatsData_StimpakCountKeySC;
extern BSFixedString PipboyStatsData_RadawayCountKeySC;

class ActorValueInfo;

struct ActorValue
{
    ActorValueInfo* pIndexedAVs[78];   // 000
};

ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

template <class T>
struct PipboyThrottleSettings
{
    PipboyThrottleSettings(T aThreshold) : Threshold(aThreshold) {}

    T Threshold;                                         // 00
    std::function<bool(const T&, const T&)> Compare;     // 08
};

namespace nsStatsMenuUtils
{
    class ConditionBoyFunctor
    {
    public:
        ConditionBoyFunctor();

        uint32_t uiHeadCondition;   // 00
        uint32_t uiBodyCondition;   // 04
    };
}


class PipboyArray;
class PipboyStatsData : public PipboyDataGroup,
                        public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                        public BSTEventSink<BGSInventoryListEvent::Event>,
                        public BSTEventSink<PlayerActiveEffectChanged::Event>,
                        public BSTEventSink<ConditionBoyEvent>,
                        public BSTEventSink<ActorItemEquipped::Event>,
                        public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    virtual void Populate(bool abUpdateUI);

private:
    void CreateEntry(const ActorValueInfo& arInfo, PipboyThrottleSettings<float>& arThrottleSettings);
    void PopulateActiveEffects();

public:
    PipboyObject& rPlayerStatsObject;   // c8
    PipboyArray* pActiveEffectsArray;          // d0
};

// src: PC_PDB_2019 0x140c40690
void PipboyStatsData::Populate(bool abUpdateUI)
{
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_RegisterSink(&pPlayer_2->ActorValueChangedSource, this);
    TESObjectREFR_RegisterInventoryEventSink(pPlayer_2, this);
    PlayerActiveEffectChanged_RegisterSink(this);
    BSTEventSink<ConditionBoyEvent>* pConditionBoySink = this;
    BSTEventSource_ConditionBoyEvent_RegisterSink(&GetConditionBoyEventSource()->Source, pConditionBoySink);
    ActorItemEquipped_RegisterSink(this);
    BGSInventoryItemEvent_RegisterSink(this);

    PipboyThrottleSettings<float> conditionThrottleSettings(500.0f);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0x178 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0xc8 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0x118 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0x1f8 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0x128 / 8], conditionThrottleSettings);
    CreateEntry(*BSTSingletonImplicit_ActorValue_QInstance().pIndexedAVs[0x208 / 8], conditionThrottleSettings);

    nsStatsMenuUtils::ConditionBoyFunctor conditionBoy;
    {
        const uint32_t uiValue = conditionBoy.uiHeadCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_BodyFlagKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = conditionBoy.uiBodyCondition;
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_HeadFlagKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = TESObjectREFR_GetInventoryObjectCount(pPlayer_2, StimpakObject_pForm);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_StimpakCountKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    {
        const uint32_t uiValue = TESObjectREFR_GetInventoryObjectCount(pPlayer_2, RadAwayObject_pForm);
        PipboyObject& rStats = rPlayerStatsObject;
        rStats.AddMember(PipboyStatsData_RadawayCountKeySC, new PipboyPrimitiveValue<uint32_t>(uiValue, &rStats));
    }
    PopulateActiveEffects();
}
}   // namespace ns_PipboyStatsData_Populate

// @f4 0x140c41220  game/interface/PipboyStatsData.cpp:358
namespace ns_PipboyStatsData_CreateEntry {
// MemoryManager::GetSingleton's storage and its initialization fence.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(uint64_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

// The player: only its actor value owner, which sits 0x58 bytes into the object.
class PlayerCharacterBase {
public:
    virtual ~PlayerCharacterBase();

    uint64_t uiData[10];
};

class PlayerCharacter : public PlayerCharacterBase, public ActorValueOwner {};

extern PlayerCharacter* pPlayer_2;


class PipboyValue {
public:
    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    virtual ~PipboyValue();

    uint64_t uiValueData[3];
};

class PipboyObject : public PipboyValue {
    friend class PipboyStatsData;

    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

template <class T>
struct PipboyThrottleSettings {
    float DelayMs;
    uint64_t Predicate[4];
};

template <class T>
class PipboyPrimitiveThrottledValue : public PipboyValue {
public:
    PipboyPrimitiveThrottledValue(PipboyThrottleManager& arManager, T aValue, PipboyValue* apParent,
                                  const PipboyThrottleSettings<T>& arSettings);

    uint64_t uiThrottleData[10];
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();

    uint64_t uiGroupData[16];
    PipboyThrottleManager& rThrottleManager;
    uint64_t uiGroupData90;
};

class PipboyStatsData : public PipboyDataGroup {
    void CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings);
    const BSFixedString& GetKeyByActorValue(const ActorValueInfo& arActorValue);

    void* pEventSinks[6];
    PipboyObject& rPlayerStatsObject;
};

// Adds a throttled member for one of the player's actor values to the stats object.
// src: PC_PDB_2019 0x140c41220
void PipboyStatsData::CreateEntry(const ActorValueInfo& arActorValue, PipboyThrottleSettings<float>& arThrottleSettings) {
    float fValue = pPlayer_2->GetActorValue(arActorValue);
    PipboyThrottleManager& rManager = rThrottleManager;
    const BSFixedString& rKey = GetKeyByActorValue(arActorValue);
    PipboyObject& rObject = rPlayerStatsObject;
    rObject.AddMember(rKey, new PipboyPrimitiveThrottledValue<float>(rManager, fValue, &rObject, arThrottleSettings));
}
}   // namespace ns_PipboyStatsData_CreateEntry
