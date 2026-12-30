// Functions of game/interface/PipboyStatsData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <intrin.h>
#include <stddef.h>
#include <atomic>
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSTEventSink.h"
#include <type_traits>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/EntryManager.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/PipboyValue.h"
#include "BSTEventSource.h"
#include "shared/SmartPtr.h"
#include "shared/BSTArrayIterator.h"
#include "types/PipboyThrottleManager.h"
#include "types/EffectItem.h"
#include "shared/RefObj.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/MagicSystem.h"
#include "enums/PlayerActiveEffectChanged.h"

// @f4 0x140c40510  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsData_lambda_3917b636_operator_call

// @f4 0x140c40560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsData_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsData_lambda_4b841932_operator_call

// @f4 0x140c405b0  game/interface/PipboyStatsData.cpp:126
namespace ns_PipboyStatsData_ctor {
// addr: 0x140c405b0
// src: reasoned name PipboyStatsData constructor (PC_PDB_2019 0x140c405b0, class layout from the same build)

class PipboyArray;

extern char PipboyStatsData_vftable_PipboyDataGroup[];   // PipboyStatsData vtable, PipboyDataGroup part
extern char PipboyStatsData_vftable_ActorValueEvents[];   // BSTEventSink<ActorValueEvents::ActorValueChangedEvent> part
extern char PipboyStatsData_vftable_BGSInventoryListEvent[];   // BSTEventSink<BGSInventoryListEvent::Event> part
extern char PipboyStatsData_vftable_PlayerActiveEffectChanged[];   // BSTEventSink<PlayerActiveEffectChanged::Event> part
extern char PipboyStatsData_vftable_ConditionBoyEvent[];   // BSTEventSink<ConditionBoyEvent> part
extern char PipboyStatsData_vftable_ActorItemEquipped[];   // BSTEventSink<ActorItemEquipped::Event> part
extern char PipboyStatsData_vftable_BGSInventoryItemEvent[];   // BSTEventSink<BGSInventoryItemEvent::Event> part
extern char BSTScatterTableKernel_deadbeef_MagicItem_PipboyObject[];
extern char BSTScatterTableKernel_deadbeef_ActiveEffect[];

struct PipboyStatsData;

// PipboyDataGroup constructor
PipboyStatsData* PipboyDataGroup_ctor(PipboyStatsData* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arValue);

struct ScatterTable
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;      // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct PipboyStatsData
{
    void* vtbl00;                                  // 00
    uint8_t pad08[0x90];
    void* vtbl98;                                  // 98
    void* vtblA0;                                  // A0
    void* vtblA8;                                  // A8
    void* vtblB0;                                  // B0
    void* vtblB8;                                  // B8
    void* vtblC0;                                  // C0
    PipboyValue* rPlayerStatsObject;               // C8
    PipboyArray* pActiveEffectsArray;              // D0
    ScatterTable ActiveEffectsMap;        // D8
    ScatterTable ActiveEffectEntriesMap;  // 108
};

PipboyStatsData* PipboyStatsData_ctor(PipboyStatsData* apThis, PipboyThrottleManager& arThrottleManager, PipboyValue& arStatsObject)
{
    PipboyDataGroup_ctor(apThis, arThrottleManager, arStatsObject);
    apThis->vtbl00 = PipboyStatsData_vftable_PipboyDataGroup;
    apThis->vtbl98 = PipboyStatsData_vftable_ActorValueEvents;
    apThis->vtblA0 = PipboyStatsData_vftable_BGSInventoryListEvent;
    apThis->vtblA8 = PipboyStatsData_vftable_PlayerActiveEffectChanged;
    apThis->vtblB0 = PipboyStatsData_vftable_ConditionBoyEvent;
    apThis->vtblB8 = PipboyStatsData_vftable_ActorItemEquipped;
    apThis->vtblC0 = PipboyStatsData_vftable_BGSInventoryItemEvent;
    apThis->rPlayerStatsObject = &arStatsObject;
    apThis->pActiveEffectsArray = 0;
    ScatterTable* pA = &apThis->ActiveEffectsMap;
    pA->unk0C = 0;
    pA->unk10 = 0;
    pA->unk14 = 0;
    pA->unk18 = BSTScatterTableKernel_deadbeef_MagicItem_PipboyObject;
    pA->unk28 = 0;
    ScatterTable* pB = &apThis->ActiveEffectEntriesMap;
    pB->unk0C = 0;
    pB->unk10 = 0;
    pB->unk14 = 0;
    pB->unk18 = BSTScatterTableKernel_deadbeef_ActiveEffect;
    pB->unk28 = 0;
    return apThis;
}
}   // namespace ns_PipboyStatsData_ctor

// @f4 0x140c40a40  game/interface/PipboyStatsData.cpp:132
namespace ns_PipboyStatsData_DoClearData {
struct Object2;
struct ActiveEffect;

struct PipboyStatsData
{
    uint8_t pad0[0xc8];
    void* rPlayerStatsObject;
    Object2* pActiveEffectsArray;
    uint8_t padd8[0xc];
    int ActiveEffectsMap_uiSize;
    int ActiveEffectsMap_uiFree;
    int ActiveEffectsMap_uiLastFree;
    uint8_t padf0[0x10];
    Object2* ActiveEffectsMap_pTable;
    uint8_t pad108[0xc];
    int ActiveEffectEntriesMap_uiSize;
    int ActiveEffectEntriesMap_uiFree;
    int ActiveEffectEntriesMap_uiLastFree;
    uint8_t pad120[0x10];
    Object2* ActiveEffectEntriesMap_pTable;
};

struct Object2
{
    ActiveEffect* m0;
    void* m8;
    void* m10;
};

struct ActiveEffect
{
    virtual void* vf0(int);
    int uiRefCount;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(void*, void*);
extern "C" void BSTScatterTableKernel_NoOpFunctor_ActiveEffect(void*, void*);
extern "C" void PipboyObject_Clear(void*);

void PipboyStatsData_DoClearData(PipboyStatsData* a)
{
    Object2* entry;
    int count;
    a->pActiveEffectsArray = nullptr;
    entry = (&a->ActiveEffectsMap_pTable)[0];
    if (entry != nullptr)
    {
        count = a->ActiveEffectsMap_uiSize;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_MagicItem_PipboyObject(entry, &entry->m8);
                    entry->m10 = nullptr;
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->ActiveEffectsMap_uiSize = 0;
    }
    a->ActiveEffectsMap_uiFree = a->ActiveEffectsMap_uiSize;
    (&a->ActiveEffectsMap_uiLastFree)[0] = a->ActiveEffectsMap_uiSize;
    entry = a->ActiveEffectEntriesMap_pTable;
    if (entry != nullptr)
    {
        count = a->ActiveEffectEntriesMap_uiSize;
        if (count != 0)
        {
            do
            {
                count--;
                if (entry->m10 != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_ActiveEffect(entry, &entry->m8);
                    ActiveEffect* sp = entry->m0;
                    entry->m10 = nullptr;
                    if (sp != nullptr)
                    {
                        if (_InterlockedDecrement((long*)&sp->uiRefCount) == 0)
                        {
                            sp->vf0(1);
                        }
                    }
                }
                entry = (Object2*)((uint8_t*)entry + 0x18);
            } while (count != 0);
        }
    }
    else
    {
        a->ActiveEffectEntriesMap_uiSize = 0;
    }
    a->ActiveEffectEntriesMap_uiFree = a->ActiveEffectEntriesMap_uiSize;
    (&a->ActiveEffectEntriesMap_uiLastFree)[0] = a->ActiveEffectEntriesMap_uiSize;
    return PipboyObject_Clear(a->rPlayerStatsObject);
}
}   // namespace ns_PipboyStatsData_DoClearData

// @f4 0x140c40b40  game/interface/PipboyStatsData.cpp:144
namespace ns_PipboyStatsData_DoClearSink {
class PipboyStatsData;
class PlayerCharacter;

// src: reasoned (the data object seen as one of its event-sink bases: null stays null)
inline void* PipboyStatsSink(void* data, size_t offset) throw()
{
    return data ? static_cast<char*>(data) + offset : 0;
}

extern uint8_t* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;            // an event source (its dispatcher at +0x10)
extern PlayerCharacter* pPlayer_2;    // the player character (modding community: PlayerCharacter singleton)
void BSTEventSource_ConditionBoyEvent_UnregisterSink(void* dispatcher, void* sink);           // removes the sink
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(void* dispatcher, void* sink);           // removes the sink from the player's +0x60 dispatcher
void TESObjectREFR_UnregisterInventoryEventSink(PlayerCharacter* player, void* sink);    // removes the sink from the player
void PlayerActiveEffectChanged_UnregisterSink(void* sink);                             // removes the sink from its global source
void ActorItemEquipped_UnregisterSink(void* sink);                             // removes the sink from its global source
void BGSInventoryItemEvent_UnregisterSink(void* sink);                             // removes the sink from its global source

// src: RTTI (slot 3 of PipboyStatsData's vtable); the function's name is not known. Unregisters the data's event
// sinks (its bases at +0x98 to +0xC0) from their sources.
void PipboyStatsData_DoClearSink(PipboyStatsData* data)
{
    void* sinkB0 = PipboyStatsSink(data, 0xb0);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent) {
        BSTEventSource_ConditionBoyEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent + 0x10, sinkB0);
    }
    if (pPlayer_2) {
        BSTEventSource_ActorValueEvents_ActorValueChangedEvent_UnregisterSink(reinterpret_cast<char*>(pPlayer_2) + 0x60, PipboyStatsSink(data, 0x98));
        TESObjectREFR_UnregisterInventoryEventSink(pPlayer_2, PipboyStatsSink(data, 0xa0));
    }
    PlayerActiveEffectChanged_UnregisterSink(PipboyStatsSink(data, 0xa8));
    ActorItemEquipped_UnregisterSink(PipboyStatsSink(data, 0xb8));
    BGSInventoryItemEvent_UnregisterSink(PipboyStatsSink(data, 0xc0));
}
}   // namespace ns_PipboyStatsData_DoClearSink

// @f4 0x140c40c00  game/interface/PipboyStatsData.cpp:445
namespace ns_PipboyStatsData_ProcessEvent_ActorValueEvents {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyStatsData_UpdateEntry(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_ProcessEvent_ActorValueEvents(char* self, char* rEvent)
{
    PipboyDataGroup_LockDataGroup((self - 0x98));
    char* value2 = *reinterpret_cast<char**>(rEvent);
    PipboyStatsData_UpdateEntry((self - 0x98), value2);
    PipboyDataGroup_UnlockDataGroup((self - 0x98));
    return Continue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_ActorValueEvents

// @f4 0x140c40c50  game/interface/PipboyStatsData.cpp:456
namespace ns_PipboyStatsData_ProcessEvent_BGSInventoryListEvent {
struct FormRef {
    uint8_t unk00[0x14];
    uint32_t formId;      // 0x14
};

struct Event {
    uint16_t kind;        // 0x00
    uint16_t unk02;
    uint32_t signature;   // 0x04
    FormRef* form;   // 0x08
};

struct StatValue {
    virtual void unk00();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();
    uint8_t fields08[0x10];
    uint32_t current;     // 0x18
};

struct PipboyStatsData {
    uint8_t unk00[0x28];
    void* pPendingRegistersA_pBuffer;         // 0x28
};

struct StatsData;
void PipboyDataGroup_LockDataGroup(StatsData* data);
void PipboyDataGroup_UnlockDataGroup(StatsData* data);

struct StatsData {
    uint8_t unk00[0xa0];
    PipboyStatsData sink;  // 0xa0

    void Lock() { PipboyDataGroup_LockDataGroup(this); }
    void Unlock() { PipboyDataGroup_UnlockDataGroup(this); }
};

struct Player;

extern uint32_t hPlayer_2;
extern FormRef* StimpakObject_pForm;
extern FormRef* RadAwayObject_pForm;
extern Player* pPlayer_2;
extern uint8_t PipboyStatsData_StimpakCountKeySC;
extern uint8_t PipboyStatsData_RadawayCountKeySC;

StatValue* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(void* values, void* key);
uint32_t TESObjectREFR_GetInventoryObjectCount(Player* player, FormRef* form);

// Stores a new amount in the stat for KEY and notifies it when it changed.
static inline void SetStat(PipboyStatsData* sink, void* key, uint32_t amount)
{
    StatValue* value = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(sink->pPendingRegistersA_pBuffer, key);
    if (value->current != amount) {
        value->current = amount;
        value->OnValueChanged();
    }
}

int PipboyStatsData_ProcessEvent_BGSInventoryListEvent(PipboyStatsData* sink, Event* arEvent)
{
    if (arEvent->signature == hPlayer_2 && arEvent->kind != 4 && arEvent->form) {
        StatsData* data = (StatsData*)((uint8_t*)sink - offsetof(StatsData, sink));
        data->Lock();
        uint32_t formId = arEvent->form->formId;
        if (formId == StimpakObject_pForm->formId)
            SetStat(sink, &PipboyStatsData_StimpakCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer_2, StimpakObject_pForm));
        else if (formId == RadAwayObject_pForm->formId)
            SetStat(sink, &PipboyStatsData_RadawayCountKeySC, TESObjectREFR_GetInventoryObjectCount(pPlayer_2, RadAwayObject_pForm));
        data->Unlock();
    }
    return Continue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_BGSInventoryListEvent

// @f4 0x140c40d20  game/interface/PipboyStatsData.cpp:481
namespace ns_PipboyStatsData_ProcessEvent_PlayerActiveEffectChanged {
// addr: 0x140c40d20
// src: reasoned from PC_PDB_2019 0x140c40d20

struct EffectSetting {
    char pad[0x70];
    uint32_t flags;
};

struct ActiveEffect {
    char pad[0x48];
    uint64_t effectId;
};

struct EffectPtr {
    ActiveEffect* ptr;
};

struct EffectEvent {
    EffectPtr spEffect;
    int eStatus;
};


struct Sink {
    char pad0[0x3c];
    uint32_t mapCapacity;
    char pad1[0x48 - 0x40];
    void* mapSentinel;
    char pad2[0x58 - 0x50];
    HashEntry* mapBuckets;
};

extern "C" int nsPipboyStatsData_GetEffectIconID(EffectPtr const& effect);
extern "C" EffectSetting* ActiveEffect_QEffectSetting(ActiveEffect const* effect);
extern "C" void PipboyDataGroup_LockDataGroup(void* obj);
extern "C" void PipboyDataGroup_UnlockDataGroup(void* obj);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t key, uint32_t flags);
extern "C" void PipboyStatsData_AddEffect(void* obj, EffectPtr const& effect);
extern "C" void PipboyStatsData_UpdateEffect(void* obj, EffectPtr const& effect);
extern "C" void PipboyStatsData_RemoveEffect(void* obj, EffectPtr const& effect);

int PipboyStatsData_ProcessEvent_PlayerActiveEffectChanged(Sink* sink, EffectEvent const& arEvent, void*)
{
    int icon = nsPipboyStatsData_GetEffectIconID(arEvent.spEffect);

    if (arEvent.spEffect.ptr) {
        EffectSetting* setting = ActiveEffect_QEffectSetting(arEvent.spEffect.ptr);
        uint8_t shifted = static_cast<uint8_t>(setting->flags >> 15);
        if (!(shifted & 1) && icon != 0x3b) {
            char* obj = reinterpret_cast<char*>(sink) - 0xa8;
            PipboyDataGroup_LockDataGroup(obj);

            switch (arEvent.eStatus) {
            case PlayerActiveEffectChanged::ADDED:
                PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                break;
            case PlayerActiveEffectChanged::REMOVED:
                PipboyStatsData_RemoveEffect(obj, arEvent.spEffect);
                break;
            case PlayerActiveEffectChanged::ACTIVE_STATUS_CHANGED: {
                uint64_t key = arEvent.spEffect.ptr->effectId;
                uint32_t crc;
                BSCRC32_GenerateCRC_uint64(crc, key, 0);

                HashEntry* buckets = sink->mapBuckets;
                HashEntry* found = 0;
                if (buckets) {
                    uint32_t index = crc & (sink->mapCapacity - 1);
                    HashEntry* bucket = &buckets[index];
                    if (bucket && bucket->next) {
                        for (;;) {
                            if (bucket->key == key) {
                                found = bucket;
                                break;
                            }
                            bucket = bucket->next;
                            if (!bucket)
                                break;
                            if (bucket != sink->mapSentinel)
                                continue;
                            break;
                        }
                    }
                }
                if (!found)
                    PipboyStatsData_AddEffect(obj, arEvent.spEffect);
                else
                    PipboyStatsData_UpdateEffect(obj, arEvent.spEffect);
                break;
            }
            }

            PipboyDataGroup_UnlockDataGroup(obj);
        }
    }
    return Continue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_PlayerActiveEffectChanged

// @f4 0x140c40e30  game/interface/PipboyStatsData.cpp:377
namespace ns_PipboyStatsData_ProcessEvent_ConditionBoyEvent {
void BSCRC32_GenerateCRC_uint64(uint32_t* crc, const void* value, uint32_t seed);

// A map key: the address of a pooled string.
struct Unknown_Key {
    const char* data;
};

extern Unknown_Key PipboyStatsData_BodyFlagKeySC;
extern Unknown_Key PipboyStatsData_HeadFlagKeySC;

// A value the map holds; the class is not identified yet.
class Unknown_Value {
public:
    virtual void Unk00();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    void SetState(uint32_t value)
    {
        if (state != value) {
            state = value;
            OnValueChanged();
        }
    }

    uint64_t unk08;
    uint64_t pParentValue;
    uint32_t state;
};

// A key and its value.
struct Unknown_Pair {
    const char* key;
    Unknown_Value* value;
};

// Points at a pair of the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Pair* pair) : pair(pair) {}

    Unknown_Pair* pair;
};

// One slot of the map.
struct Unknown_Entry {
    Unknown_Pair pair;
    Unknown_Entry* next;
};

// A hash map from pooled strings to values.  src: modding community (BSTScatterTable layout)
struct Unknown_Map {
    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;

    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool Find(const Unknown_Key& key, Unknown_Value*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        Unknown_Pair* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->pair.key == key.data) {
                        found = &entry->pair;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.pair != nullptr;
        if (result) {
            value = it.pair->value;
        }
        return result;
    }
};

// The owner of the map; the class is not identified yet.
class PipboyValue;
struct PipboyObject {
    void* unk00;
    void* unk08;
    PipboyValue* pParentValue;
    Unknown_Map values;
};

// The event: two optional values sharing one flag; the type is not identified yet.
struct ConditionBoyEvent {
    uint32_t OptionalValue_AlignedBuffer__Val;
    uint32_t second;
    bool OptionalValue_hasValue;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const T& event, void* source);
};

// The primary part of the receiver; the class is not identified yet.
class Unknown_Base {
public:
    virtual ~Unknown_Base();

    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();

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
    uint64_t unka0;
    uint64_t unka8;
};

// The receiver; the class is not identified yet.
class PipboyStatsData : public Unknown_Base, public BSTEventSink<ConditionBoyEvent> {
public:
    virtual int ProcessEvent(const ConditionBoyEvent& event, void* source);

    uint64_t unkb8;
    uint64_t unkc0;
    PipboyObject* rPlayerStatsObject;
};

// Copies the two values of the event into the two named entries, notifying each one that changes.
int PipboyStatsData::ProcessEvent(const ConditionBoyEvent& arEvent, void* source)
{
    PipboyDataGroup_LockDataGroup();
    uint32_t first = arEvent.OptionalValue_hasValue ? arEvent.OptionalValue_AlignedBuffer__Val : 0;
    Unknown_Value* firstValue = nullptr;
    rPlayerStatsObject->values.Find(PipboyStatsData_BodyFlagKeySC, firstValue);
    firstValue->SetState(first);
    uint32_t second = arEvent.OptionalValue_hasValue ? arEvent.second : 0;
    Unknown_Value* secondValue = nullptr;
    rPlayerStatsObject->values.Find(PipboyStatsData_HeadFlagKeySC, secondValue);
    secondValue->SetState(second);
    PipboyDataGroup_UnlockDataGroup();
    return Continue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_ConditionBoyEvent

// @f4 0x140c40fa0  game/interface/PipboyStatsData.cpp:518
namespace ns_PipboyStatsData_ProcessEvent_ActorItemEquipped {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};

extern unsigned char StimpakObject_pForm[];
extern unsigned char RadAwayObject_pForm[];
extern unsigned char PipboyStatsData_StimpakCountKeySC[];
extern unsigned char PipboyStatsData_RadawayCountKeySC[];
extern unsigned char pPlayer_2[];
__int64 TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
void PipboyDataGroup_LockDataGroup(__int64);
void PipboyDataGroup_UnlockDataGroup(__int64);
__int64 PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(__int64, __int64);

int PipboyStatsData_ProcessEvent_ActorItemEquipped(__int64 self, __int64 arEvent, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned char v1011;
    unsigned int v1012;
    __int64 v1015;
    __int64 v1029;
    __int64 v1030;
    __int64 inventoryObjectCount;
    __int64 v1044;
    __int64 v1045;
    __int64 v1058;
    unsigned int v1059;
    __int64 pipboyInventoryData;
    __int64 v1073;
    __int64 v1074;
    __int64 v1088;
    unsigned int v1104;
    unsigned int v1106;
    v1004 = (__int64)((__int64)(*(__int64*)pPlayer_2));
    v1005 = (__int64)((__int64)(self));
    if ((__int64)*(__int64*)((char*)((__int64)(arEvent)) + 8) == v1004) {
        v1006 = (__int64)(*(__int64*)((char*)((__int64)(arEvent))));
        if (v1006 != (__int64)0) {
            v1007 = (__int64)((__int64)(*(__int64*)StimpakObject_pForm));
            if (v1007 != (__int64)0) {
                v1008 = (unsigned int)(*(int*)((char*)(v1007) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)(v1008)) {
                    v1009 = (unsigned char)((unsigned char)1);
                    v1010 = (unsigned int)((unsigned int)0);
                    goto LocalL;
                }
            }
            v1010 = (__int64)((__int64)(*(__int64*)RadAwayObject_pForm));
            v1009 = (unsigned char)((unsigned char)0);
            LocalL:;
            std::atomic_signal_fence(std::memory_order_seq_cst); if (v1010 != (__int64)0) {
                v1010 = (unsigned int)(*(int*)((char*)(v1010) + 20));
                if ((int)*(int*)((char*)(v1006) + 20) == (int)((unsigned int)(v1010))) {
                    v1011 = (unsigned char)((unsigned char)1);
                    goto LCopy;
                }
            }
            v1011 = (unsigned char)((unsigned char)0);
            LCopy:;
            if (v1009 == (unsigned char)0) {
                if (v1011 == (unsigned char)0) {
                    v1012 = (unsigned int)((unsigned int)0);
                    return (int)((int)(v1012));
                }
            }
            v1015 = (__int64)((__int64)(self) + (__int64)(-184));
            PipboyDataGroup_LockDataGroup((__int64)(v1015));
            v1029 = (__int64)((__int64)(*(__int64*)pPlayer_2));
            if (v1009 != (unsigned char)0) {
                v1030 = (__int64)((__int64)(*(__int64*)StimpakObject_pForm));
                inventoryObjectCount = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1030));
                v1044 = (__int64)((__int64)PipboyStatsData_StimpakCountKeySC);
            } else {
                v1045 = (__int64)((__int64)(*(__int64*)RadAwayObject_pForm));
                inventoryObjectCount = (__int64)TESObjectREFR_GetInventoryObjectCount((__int64)(v1029), (__int64)(v1045));
                v1044 = (__int64)((__int64)PipboyStatsData_RadawayCountKeySC);
            }
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 16));
            v1059 = (unsigned int)((unsigned int)(inventoryObjectCount) + (unsigned int)(-1));
            pipboyInventoryData = (__int64)PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData((__int64)(v1058), (__int64)(v1044));
            if ((int)*(int*)((char*)(pipboyInventoryData) + 24) != (int)(v1059)) {
                v1073 = (__int64)(*(__int64*)((char*)(pipboyInventoryData)));
                v1074 = (__int64)(pipboyInventoryData);
                *(int*)((char*)(pipboyInventoryData) + 24) = (int)(v1059);
                ((vc0*)(v1074))->s5();
            }
            v1088 = (__int64)(v1005 + (__int64)(-184));
            PipboyDataGroup_UnlockDataGroup((__int64)(v1088));
            v1104 = (unsigned int)((unsigned int)0);
            return (int)((int)(v1104));
        }
    }
    v1106 = (unsigned int)((unsigned int)0);
    return (int)((int)(v1106));
}
}   // namespace ns_PipboyStatsData_ProcessEvent_ActorItemEquipped

// @f4 0x140c410b0  game/interface/PipboyStatsData.cpp:542
namespace ns_PipboyStatsData_ProcessEvent_BGSInventoryItemEvent {
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    uint64_t SpinCount;
};
typedef _RTL_CRITICAL_SECTION CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

namespace BGSInventoryItemEvent {
    struct Event {
        uint32_t hOwner;
        uint32_t hItem;
    };
}


template <typename T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* apEventSource) = 0;
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct ConditionBoyEvent;
namespace ActorItemEquipped { struct Event; }

class TESBoundObject {
public:
    uint64_t vtable;
    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t formID;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};

class TESObjectREFR {
public:
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void MarkChanged();
};

template <typename T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    uint64_t unk08;
    uint64_t unk10;
    T value;
};

class PipboyObject {
public:
    template <typename T>
    T* GetMember(const uint64_t& arKey);
};

class PipboyDataGroup {
public:
    virtual ~PipboyDataGroup();
    uint64_t unk08;
    uint64_t pSinksA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    CRITICAL_SECTION dataLock;
    uint64_t rThrottleManager;
    uint64_t rRootValue;
};

class PipboyStatsData
    : public PipboyDataGroup
    , public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public BSTEventSink<PlayerActiveEffectChanged::Event>
    , public BSTEventSink<ConditionBoyEvent>
    , public BSTEventSink<ActorItemEquipped::Event>
    , public BSTEventSink<BGSInventoryItemEvent::Event>
{
public:
    PipboyObject* pPlayerStatsObject;

protected:
    virtual BSEventNotifyControl ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>* apEventSource);
};

extern uint32_t hPlayer_2;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* StimpakObject_pForm;
extern TESBoundObject* RadAwayObject_pForm;
extern uint64_t PipboyStatsData_StimpakCountKeySC;
extern uint64_t PipboyStatsData_RadawayCountKeySC;

PipboyPrimitiveValue<unsigned int>* PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(PipboyObject* apObject, const uint64_t& arKey);

// src: PC_PDB_2019 0x140c410b0
BSEventNotifyControl PipboyStatsData::ProcessEvent(const BGSInventoryItemEvent::Event& arEvent, BSTEventSource<BGSInventoryItemEvent::Event>*)
{
    if (arEvent.hOwner == hPlayer_2) {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEvent.hItem);
        if (item) {
            uint32_t formID = item->object->formID;
            if (formID == StimpakObject_pForm->formID) {
                unsigned int count = pPlayer_2->GetInventoryObjectCount(StimpakObject_pForm);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pPlayerStatsObject, PipboyStatsData_StimpakCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            } else if (formID == RadAwayObject_pForm->formID) {
                unsigned int count = pPlayer_2->GetInventoryObjectCount(RadAwayObject_pForm);
                CRITICAL_SECTION* lock = &dataLock;
                EnterCriticalSection(lock);
                PipboyPrimitiveValue<unsigned int>* member = PipboyObject_GetMember_PipboyPrimitiveValue_unsigned_int_PipboyInventoryData(pPlayerStatsObject, PipboyStatsData_RadawayCountKeySC);
                if (member->value != count) {
                    member->value = count;
                    member->MarkChanged();
                }
                if (lock) {
                    LeaveCriticalSection(lock);
                }
            }
        }
    }

    return kContinue;
}
}   // namespace ns_PipboyStatsData_ProcessEvent_BGSInventoryItemEvent

// @f4 0x140c411b0  game/interface/PipboyStatsData.cpp:433
namespace ns_PipboyStatsData_PopulateActiveEffectsFunctor_operator_call {
uint32_t nsPipboyStatsData_GetEffectIconID(char*);
char* ActiveEffect_QEffectSetting(char*);
void PipboyStatsData_AddEffect(char*, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyStatsData_PopulateActiveEffectsFunctor_operator_call(char* arg0, char* arspEffect)
{
    uint32_t result1 = nsPipboyStatsData_GetEffectIconID(arspEffect);
    char* value2 = *reinterpret_cast<char**>(arspEffect);
    if (value2 != 0) {
        char* result3 = ActiveEffect_QEffectSetting(value2);
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x70));
        uint32_t value5 = value4 >> 0xf;
        if ((value5 & 1) == 0) {
            if (result1 != 0x3B) {
                char* value6 = *reinterpret_cast<char**>(arg0);
                PipboyStatsData_AddEffect(value6, arspEffect, value5);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyStatsData_PopulateActiveEffectsFunctor_operator_call

// @f4 0x140c41390  game/interface/PipboyStatsData.cpp:391
namespace ns_PipboyStatsData_GetKeyByActorValue {
class PipboyStatsData;
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" uint8_t PipboyStatsData_LArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_RArmConditionKeySC;
extern "C" uint8_t PipboyStatsData_LLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_RLegConditionKeySC;
extern "C" uint8_t PipboyStatsData_HeadConditionKeySC;
extern "C" uint8_t PipboyStatsData_TorsoConditionKeySC;
extern "C" uint8_t PipboyStatsData_DefaultConditionKeySC;

extern "C" void* PipboyStatsData_GetKeyByActorValue(PipboyStatsData* self, void* arActorValue)
{
    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x118)) {
        return &PipboyStatsData_LArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x1f8)) {
        return &PipboyStatsData_RArmConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x128)) {
        return &PipboyStatsData_LLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x208)) {
        return &PipboyStatsData_RLegConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x178)) {
        return &PipboyStatsData_HeadConditionKeySC;
    }
    rax = BSTSingletonImplicit_ActorValue_QInstance();
    if (arActorValue == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xc8)) {
        return &PipboyStatsData_TorsoConditionKeySC;
    }
    return &PipboyStatsData_DefaultConditionKeySC;
}
}   // namespace ns_PipboyStatsData_GetKeyByActorValue

// @f4 0x140c41450  game/interface/PipboyStatsData.cpp:191
namespace ns_PipboyStatsData_PopulateActiveEffects {
struct PipboyStatsData;

struct PipboyChild {
    uint8_t unk00[0x18];
    uint8_t holdCount;      // 0x18
};

struct MagicTarget {
    virtual void unk00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual PipboyChild* GetActiveEffectList();   // 0x38
};

struct Player {
    uint8_t unk00[0x110];
    MagicTarget holder;    // 0x110
};

class PipboyArray;
struct PipboyStatsData {
    uint8_t unk00[0xc8];
    void* rPlayerStatsObject;                // 0xc8
    void* pActiveEffectsArray;                // 0xd0
    void PopulateActiveEffects();
};

struct LocalPlayer;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern LocalPlayer* pPlayer_2;
extern uint8_t PipboyStatsData_ActiveEffectsKeySC;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* PipboyArray_ctor(void* storage, void* owner);
void PipboyObject_AddMember(void* owner, void* key, void* object);
void BSTArray_ForEach_PipboyStatsData(PipboyChild* child, PipboyStatsData** owner);

void PipboyStatsData::PopulateActiveEffects()
{
    void* owner = rPlayerStatsObject;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x80, 0, false);
    void* object;
    if (storage)
        object = PipboyArray_ctor(storage, owner);
    else
        object = 0;
    PipboyObject_AddMember(owner, &PipboyStatsData_ActiveEffectsKeySC, object);
    pActiveEffectsArray = object;
    PipboyStatsData* populateEffectsFunc = this;
    PipboyChild* child = ((Player*)pPlayer_2)->holder.GetActiveEffectList();
    if (child) {
        ++child->holdCount;
        BSTArray_ForEach_PipboyStatsData(child, &populateEffectsFunc);
        --child->holdCount;
    }
}
}   // namespace ns_PipboyStatsData_PopulateActiveEffects

// @f4 0x140c41d00  game/interface/PipboyStatsData.cpp:283
namespace ns_PipboyStatsData_RemoveEffect {
struct PipboyValue;
struct PipboyArray {
  char valueState[0x18];
  PipboyValue **items;
  unsigned GetSize() const;
  void RemoveElement(unsigned index);
};
class MagicItem;
struct ActiveEffect {
  char form[0x48];
  MagicItem* source;
};
struct KeyName {
  const char *text;
};
extern KeyName PipboyStatsData_ActiveEffectsArrayKeySC;
struct PipboyValue {
  PipboyArray *PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(const KeyName &);
};
extern void BSCRC32_GenerateCRC_uint64(unsigned *, const void *, unsigned);
struct Visitor {
  PipboyValue **value;
};
template <class Key> struct ValueMap {
  struct Entry {
    Key key;
    PipboyValue *value;
    Entry *next;
  };
  unsigned allocation, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned long long storage;
  unsigned hash(const Key &key) const {
    unsigned result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
  }
  bool locate(const Key &key, Entry *&out) const {
    Entry *found = 0;
    unsigned h = hash(key);
    if (entries) {
      Entry *entry = entries + (h & (capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    out = found;
    return found != 0;
  }
  bool find(const Key &key, PipboyValue *&result) const {
    Entry *found = 0;
    locate(key, found);
    bool present = found != 0;
    if (present)
      result = found->value;
    return present;
  }
  void BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(Entry *, unsigned, const Key &, Visitor &);
};
struct PipboyStatsData {
  char menuState[0xd0];
  PipboyArray *pActiveEffectsArray;
  char groupState[8];
  ValueMap<void *> groupMap;
  ValueMap<ActiveEffect *> effectMap;
    void RemoveEffect(ActiveEffect *const &effect);
};
// src: STRING Effects, removal from a grouped Pip-Boy effect list.
void PipboyStatsData::RemoveEffect(ActiveEffect *const &arspEffect) {
  PipboyValue *peffectEntry = 0;
  effectMap.find(arspEffect, peffectEntry);
  if (peffectEntry) {
    void *key = arspEffect->source;
    PipboyValue *group = 0;
    groupMap.find(key, group);
    if (group) {
      PipboyArray *children = group->PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyStatsData_ActiveEffectsArrayKeySC);
      for (unsigned i = 0; i < children->GetSize(); ++i)
        if (children->items[i] == peffectEntry) {
          children->RemoveElement(i);
          break;
        }
      if (!children->GetSize()) {
        for (unsigned i = 0; i < pActiveEffectsArray->GetSize(); ++i)
          if (pActiveEffectsArray->items[i] == group) {
            pActiveEffectsArray->RemoveElement(i);
            break;
          }
        do {
          void *key = arspEffect->source;
          unsigned h = groupMap.hash(key);
          if (!groupMap.entries)
            break;
          ValueMap<void *>::Entry *e =
              groupMap.entries + (h & (groupMap.capacity - 1));
          if (!e->next)
            break;
          ValueMap<void *>::Entry *prev = 0;
          do {
            if (e->key == key) {
              ValueMap<void *>::Entry *next = e->next;
              if (next == groupMap.sentinel) {
                if (prev)
                  prev->next = groupMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(*e), next, sizeof(*e));
                next->next = 0;
              }
              ++groupMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != groupMap.sentinel);
        } while (false);
      }
    }
    unsigned hash = effectMap.hash(arspEffect);
    Visitor visit = {&peffectEntry};
    effectMap.BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(effectMap.entries, hash, arspEffect, visit);
  }
}
}   // namespace ns_PipboyStatsData_RemoveEffect

// @f4 0x140c41ff0  game/interface/PipboyStatsData.cpp:331
namespace ns_PipboyStatsData_UpdateEffect {
// PipboyStatsData::UpdateEffect (0x140c41ff0): refreshes an active effect's Pip-Boy entries: the icon of its spell's
// group and whether the effect is shown.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

class MagicItem;

class EffectSetting
{
public:
    bool GetFlag9() const { return ((uiFlags >> 9) & 1) != 0; }

    char cPad00[0x70];
    unsigned int uiFlags;   // 70
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    bool GetActive() const { return ((uiFlags >> 15) & 1) == 0; }

    char cPad00[0x48];
    MagicItem* pSpell;          // 48
    EffectItem* pEffect;        // 50
    char cPad58[0x84 - 0x58];
    unsigned int uiFlags;       // 84
    char cPad88[0x90 - 0x88];
    int eCastingType;           // 90
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
};

namespace nsPipboyStatsData
{
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

    inline bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect, float afDuration)
    {
        return arspEffect->GetActive() && (arspEffect->eCastingType != 3 || afDuration > 0.0f || arspEffect->QEffectSetting()->GetFlag9());
    }
}

namespace nsStatsMenuUtils
{
    void GetEffectDisplayInfo(MagicItem* apSpell, EffectItem* apEffect, float& arfMagnitude, float& arfDuration);
}

template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void SetDirtyToGame();      // 28

    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            SetDirtyToGame();
        }
        return *this;
    }

    unsigned int uiID;
    bool bDirtyToGame;
    void* pParent;
    T Value;    // 18
};

class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
};

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;     // the icon
extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;     // shown

class PipboyStatsData : public PipboyDataGroup
{
private:
    void UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);

public:
    char cPad008[0xd8 - 0x08];
    BSTHashMap<const MagicItem*, PipboyObject*, BSTDefaultScatterTable> SpellObjects;     // d8
    BSTHashMap<ActiveEffect*, PipboyObject*, BSTDefaultScatterTable> EffectObjects;    // 108
};

// src: PC_PDB_2019 0x140c41ff0
void PipboyStatsData::UpdateEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect)
{
    PipboyObject* pSpellObject;
    if (SpellObjects.GetValue(static_cast<const MagicItem*>(arspEffect->pSpell), pSpellObject))
        *pSpellObject->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyStatsData_ActiveEffectTypeKeySC) = nsPipboyStatsData::GetEffectIconID(arspEffect);
    PipboyObject* pEffectObject;
    if (EffectObjects.GetValue(arspEffect.pObject, pEffectObject))
    {
        float magnitude = 0.0f;
        float duration = 0.0f;
        nsStatsMenuUtils::GetEffectDisplayInfo(arspEffect->pSpell, arspEffect->pEffect, magnitude, duration);
        *pEffectObject->GetMember<PipboyPrimitiveValue<bool> >(PipboyStatsData_ActiveEffectEntryActiveKeySC) = nsPipboyStatsData::ShouldDisplayEffect(arspEffect, duration);
    }
}
}   // namespace ns_PipboyStatsData_UpdateEffect

// @f4 0x140c421c0  game/interface/PipboyStatsData.cpp:72
namespace ns_nsPipboyStatsData_GetEffectIconID {
struct Object;
struct ActiveEffect;
struct MagicItem;

struct Object
{
    ActiveEffect* m0; // +0x0
};

struct ActiveEffect
{
    uint8_t pad0[0x48];
    MagicItem* pSpell; // +0x48
    uint8_t pad50[0x20];
    MagicItem* pDisplacementSpell; // +0x70
};

struct MagicItem
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf82();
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
    virtual void vf94();
    virtual void vf95();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetSpellType();
};

int PipboyInventoryData_GetItemIconID(void*, int);

int nsPipboyStatsData_GetEffectIconID(Object* arspEffect)
{
    if (arspEffect->m0 != 0)
    {
        void* value2 = arspEffect->m0->pSpell;
        if (arspEffect->m0->pSpell != 0)
        {
            void* value = arspEffect->m0->pSpell;
            if (arspEffect->m0->pSpell->GetSpellType() == 0xa)
            {
                auto t1 = arspEffect->m0->pDisplacementSpell;
                return PipboyInventoryData_GetItemIconID(t1, 0);
            }
            value2 = value;
        }
        return PipboyInventoryData_GetItemIconID(value2, 0);
    }
    return 1;
}
}   // namespace ns_nsPipboyStatsData_GetEffectIconID

// @f4 0x140c42240  game/interface/PipboyStatsData.cpp:94
namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyInventoryData {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x70];
	unsigned int u70;
};

Result0* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData_PipboyInventoryData(Object* arspEffect, unsigned int aeEffectID)
{
	unsigned __int64 v0 = arspEffect->u0;
	if (v0)
	{
	Result0* effectSetting = ActiveEffect_QEffectSetting(v0);
	Result0* v1 = effectSetting;
	if (!((unsigned char)(effectSetting->u70 >> 0xf) & 1))
	{
	if ((unsigned int)aeEffectID != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_nsPipboyStatsData_ShouldStoreEffectData_PipboyInventoryData

// @f4 0x140c42280  game/interface/PipboyStatsData.cpp:103
namespace ns_nsPipboyStatsData_ShouldStoreEffectData {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	char pad00[0x70];
	unsigned int u70;
};

unsigned int nsPipboyStatsData_GetEffectIconID();
Result1* ActiveEffect_QEffectSetting(unsigned __int64);

unsigned char nsPipboyStatsData_ShouldStoreEffectData(Object* arspEffect)
{
	unsigned int effectIconID = nsPipboyStatsData_GetEffectIconID();
	unsigned __int64 v0 = arspEffect->u0;
	unsigned int v1 = (unsigned int)effectIconID;
	if (v0)
	{
	Result1* effectSetting = ActiveEffect_QEffectSetting(v0);
	Result1* v2 = effectSetting;
	if (!((unsigned char)(effectSetting->u70 >> 0xf) & 1))
	{
	if (v1 != 0x3b)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_nsPipboyStatsData_ShouldStoreEffectData

// @f4 0x140c422e0  game/interface/PipboyStatsData.cpp:112
namespace ns_nsPipboyStatsData_ShouldDisplayEffect {
extern "C" void* ActiveEffect_QEffectSetting(void* self);

struct ActiveEffect
{
    char pad000[0x70];
    unsigned int m_u70;
    char pad074[0x10];
    unsigned int uiFlags;
    char pad088[0x08];
    int eCastingSource;
};

struct Self
{
    ActiveEffect* m_p0;
};

bool nsPipboyStatsData_ShouldDisplayEffect(Self* arspEffect, float aDuration)
{
    ActiveEffect* p = arspEffect->m_p0;
    bool b = (p->uiFlags & 0x8000) == 0;
    if (b)
    {
        if (p->eCastingSource != MagicSystem::INSTANT || aDuration > 0.0f)
            return true;
        ActiveEffect* r = (ActiveEffect*)ActiveEffect_QEffectSetting(p);
        bool ok = (r->m_u70 >> 9) & 1;
        if (ok)
            return true;
    }
    return false;
}
}   // namespace ns_nsPipboyStatsData_ShouldDisplayEffect

// @f4 0x140c42340  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsData_lambda_b5d03d07_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsData_lambda_b5d03d07_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsData_lambda_b5d03d07_operator_call

// @f4 0x140c423c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsData_lambda_688a8905_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsData_lambda_688a8905_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsData_lambda_688a8905_operator_call

// @f4 0x140c42440  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyStatsData_lambda_86d537a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyStatsData_lambda_86d537a9_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyStatsData_lambda_86d537a9_operator_call

// @f4 0x140c424d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_a70f3fef_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyStatsData_lambda_a70f3fef_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatsData_lambda_a70f3fef_operator_call

// @f4 0x140c424f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_a70f3fef_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyStatsData_lambda_a70f3fef_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyStatsData_lambda_a70f3fef_helper_func_cdecl

// @f4 0x140c42540  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_950755d7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyStatsData_lambda_950755d7_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyStatsData_lambda_950755d7_operator_call

// @f4 0x140c42590  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_950755d7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsData_lambda_950755d7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsData_lambda_950755d7_helper_func_cdecl

// @f4 0x140c425f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_bc9b805d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsData_lambda_bc9b805d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsData_lambda_bc9b805d_operator_call

// @f4 0x140c42640  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyStatsData_lambda_bc9b805d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyStatsData_lambda_bc9b805d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyStatsData_lambda_bc9b805d_helper_func_cdecl

// @f4 0x140c426a0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_MagicItem_PipboyStatsData: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_MagicItem_PipboyStatsData(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140c426c0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_MagicItem_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_MagicItem_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_MagicItem_BSIntToType

// @f4 0x140c426e0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_uint: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_uint(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140c42700  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_8 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_8(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount_8

// @f4 0x140c42720  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject

// @f4 0x140c42800  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect {


struct ScatterEntry {
    SmartPtr key;
    uint64_t value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ExtractFunctor {
    uint64_t* outValue;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const SmartPtr* key, ExtractFunctor* pred);
};

// src: PC_PDB_2019 0x140c42800
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const SmartPtr* arKey, ExtractFunctor* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key.ptr == arKey->ptr) {
                    *arFunctor->outValue = cur->value;
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect

// @f4 0x140c42930  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_PipboyStatsData {

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template <class F> BSContainer::ForEachResult ForEach(F& functor);
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    operator bool() const { return pObject != nullptr; }

    T* pObject;
};

// src: PC_PDB_2019 (class names)
class TESForm {
public:
    virtual void VirtualFunction00();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction0A();
    virtual void VirtualFunction0B();
    virtual void VirtualFunction0C();
    virtual void VirtualFunction0D();
    virtual void VirtualFunction0E();
    virtual void VirtualFunction0F();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction1A();
    virtual void VirtualFunction1B();
    virtual void VirtualFunction1C();
    virtual void VirtualFunction1D();
    virtual void VirtualFunction1E();
    virtual void VirtualFunction1F();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction2A();
    virtual void VirtualFunction2B();
    virtual void VirtualFunction2C();
    virtual void VirtualFunction2D();
    virtual void VirtualFunction2E();
    virtual void VirtualFunction2F();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction3A();
    virtual void VirtualFunction3B();
    virtual void VirtualFunction3C();
    virtual void VirtualFunction3D();
    virtual void VirtualFunction3E();
    virtual void VirtualFunction3F();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void VirtualFunction45();
    virtual void VirtualFunction46();
    virtual void VirtualFunction47();
    virtual void VirtualFunction48();
    virtual void VirtualFunction49();
    virtual void VirtualFunction4A();
    virtual void VirtualFunction4B();
    virtual void VirtualFunction4C();
    virtual void VirtualFunction4D();
    virtual void VirtualFunction4E();
    virtual void VirtualFunction4F();
    virtual void VirtualFunction50();
    virtual void VirtualFunction51();
    virtual void VirtualFunction52();
    virtual void VirtualFunction53();
    virtual void VirtualFunction54();
    virtual void VirtualFunction55();
    virtual void VirtualFunction56();
    virtual void VirtualFunction57();
    virtual void VirtualFunction58();
    virtual void VirtualFunction59();
    virtual void VirtualFunction5A();
    virtual void VirtualFunction5B();
    virtual void VirtualFunction5C();
    virtual void VirtualFunction5D();
    virtual void VirtualFunction5E();
    virtual void VirtualFunction5F();
    virtual void VirtualFunction60();
    virtual void VirtualFunction61();
    virtual void VirtualFunction62();
    virtual void VirtualFunction63();
    virtual void VirtualFunction64();
    virtual void VirtualFunction65();
    virtual void VirtualFunction66();
};

// The spell type an active effect reports.  Reasoned name; 10 marks an addiction.
enum SPELL_TYPE {
    SPELL_TYPE_ADDICTION = 10
};

// src: PC_PDB_2019 (class name); the spell type is read through the vtable.
class MagicItem : public TESForm {
public:
    virtual SPELL_TYPE GetSpellType() const;
};

// src: PC_PDB_2019 (class name)
class EffectSetting {
public:
    enum {
        HIDE_IN_UI_BIT = 15
    };

    bool IsHiddenInUI() const { return ((uiFlags >> HIDE_IN_UI_BIT) & 1) != 0; }

    char Unknown00[0x70];
    unsigned int uiFlags;   // +0x70
};

// src: PC_PDB_2019 (class name and QEffectSetting)
class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;

    char Unknown00[0x48];
    MagicItem* pSpell;     // +0x48
    char Unknown50[0x20];
    TESForm* pSource;      // +0x70  the item an addiction came from.  Reasoned name.
};

// src: PC_PDB_2019 (class names)
class BGSInventoryItem {
public:
    class Stack;
};

// src: PC_PDB_2019 (class name and GetItemIconID)
class PipboyInventoryData {
public:
    enum ITEM_ICON_ID {
        ITEM_ICON_NONE = 0x3b
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

// src: PC_PDB_2019 (class name, AddEffect and the functor layout)
class PipboyStatsData {
private:
    void AddEffect(const BSTSmartPointer<ActiveEffect>& arEffect);

public:
    class PopulateActiveEffectsFunctor {
    public:
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect)
        {
            if (arEffect) {
                MagicItem* pSpell = arEffect->pSpell;
                PipboyInventoryData::ITEM_ICON_ID eIcon;
                if (pSpell && pSpell->GetSpellType() == SPELL_TYPE_ADDICTION) {
                    TESForm* pSource = arEffect->pSource;
                    eIcon = PipboyInventoryData::GetItemIconID(pSource, nullptr);
                } else {
                    eIcon = PipboyInventoryData::GetItemIconID(pSpell, nullptr);
                }
                if (arEffect && !arEffect->QEffectSetting()->IsHiddenInUI() && eIcon != PipboyInventoryData::ITEM_ICON_NONE) {
                    rStatsData.AddEffect(arEffect);
                }
            }
            return BSContainer::Continue;
        }

        PipboyStatsData& rStatsData;
    };
};

// src: PC_PDB_2019 0x140c42930
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult
BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>::ForEach(PipboyStatsData::PopulateActiveEffectsFunctor&);
}   // namespace ns_BSTArray_ForEach_PipboyStatsData

// @f4 0x140c429f0  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor {
class TESObjectREFR;

void BSTArray_ForEach_PipboyStatsData(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor()
{
    unk18++;
    BSTArray_ForEach_PipboyStatsData(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_PipboyStatsData_PopulateActiveEffectsFunctor

// @f4 0x140c42a10  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_PipboyStatsData {
// A node with a nesting counter at +0x18.  src: reasoned name
struct Node {
    char unknown000[0x18];
    uint8_t busy;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual Node* Get() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_PipboyStatsData(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_PipboyStatsData(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_PipboyStatsData

// @f4 0x140c42a50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData

// @f4 0x140c42ac0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_PipboyStatsData(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_PipboyStatsData(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData

// @f4 0x140c42b30  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c42ba0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor

// @f4 0x140c42d10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData {
struct ActiveEffect {
    uint64_t unk00;
    volatile long refCount;
};

struct SPKey {
    ActiveEffect* ptr;
    SPKey(const SPKey& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    SPKey key;
    uint64_t value;
    ScatterEntry* next;
    ScatterEntry(const SPKey& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ActiveEffect(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, ActiveEffect* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const SPKey* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140c42d10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const SPKey* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.ptr == aKey->ptr) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ActiveEffect(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.ptr, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData

// @f4 0x140c42eb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_MagicItem_PipboyObject(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_MagicItem_PipboyObject(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableKernel

// @f4 0x140c42f40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

struct TableEntry;

struct Table {
    void BSTScatterTableBase_SetAtImpl_PipboyStatsData(const uint64_t& key, void* value, TableEntry** result);
    bool BSTScatterTableKernel_SetAt_PipboyStatsData(TableEntry* entries, uint32_t hash, const uint64_t& key, void* value, TableEntry** result);
    void BSTScatterTableBase_Rehash_ActiveEffect();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;
};

// Inserts the key and value, growing the table until the insertion succeeds; `result` receives the entry.
void Table::BSTScatterTableBase_SetAtImpl_PipboyStatsData(const uint64_t& aKey, void* aValue, TableEntry** arPreviousValue)
{
    uint32_t hash = HashKey(aKey);
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData(entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ActiveEffect();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData

// @f4 0x140c432ac
namespace ns_PipboyStatsData_vector_deleting_dtor {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0x90];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432ac
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor

// @f4 0x140c432b8
namespace ns_PipboyStatsData_vector_deleting_dtor_2 {
// src: RTTI PipboyStatsData
class PipboyThrottleManager;
class PipboyObject;
namespace BGSInventoryListEvent { struct Event; }

// src: reasoned from the secondary base position. The preceding base
// subobjects are opaque to the deleting destructor.
class PipboyStatsPrimaryBases
{
public:
    virtual ~PipboyStatsPrimaryBases();

private:
    std::aligned_storage<0xA0 - sizeof(void*), 8>::type state;
};

class PipboyStatsData : public PipboyStatsPrimaryBases, public BSTEventSink<BGSInventoryListEvent::Event>
{
public:
    PipboyStatsData(PipboyThrottleManager&, PipboyObject&);
    virtual ~PipboyStatsData();
};

PipboyStatsData::PipboyStatsData(PipboyThrottleManager&, PipboyObject&)
{
}
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_2

// @f4 0x140c432c4
namespace ns_PipboyStatsData_vector_deleting_dtor_3 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432c4
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_3

// @f4 0x140c432d0
namespace ns_PipboyStatsData_vector_deleting_dtor_4 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432d0
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_4

// @f4 0x140c432dc
namespace ns_PipboyStatsData_vector_deleting_dtor_5 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xb0];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432dc
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_5

// @f4 0x140c432e8
namespace ns_PipboyStatsData_vector_deleting_dtor_6 {
struct PipboyStatsDataPrimaryBase {
    virtual ~PipboyStatsDataPrimaryBase();
    char pad[0xb8];
};

struct PipboyStatsDataSecondaryBase {
    virtual ~PipboyStatsDataSecondaryBase();
};

class PipboyStatsData : public PipboyStatsDataPrimaryBase, public PipboyStatsDataSecondaryBase {
public:
    // src: RTTI 0x140c432e8
    virtual ~PipboyStatsData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyStatsData>();
}   // namespace ns_PipboyStatsData_vector_deleting_dtor_6

// @f4 0x140c43300
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyStatsData;

void PipboyStatsData_dtor(PipboyStatsData* object);  // PipboyStatsData's destructor

// src: RTTI (slot 0 of PipboyStatsData's vtable, .?AVPipboyStatsData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyStatsData* object, unsigned int flags)
{
    PipboyStatsData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x140c43360  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicItem_PipboyObject {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MagicItem_PipboyObject(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicItem_PipboyObject

// @f4 0x140c433b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ActiveEffect {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ActiveEffect(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ActiveEffect

// @f4 0x140c434d0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_MagicItem_PipboyObject_PipboyStatsData_2

// @f4 0x140c43530  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_PipboyStatsData_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_PipboyStatsData_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PipboyStatsData_2

// @f4 0x140c43590  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_MagicItem {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_MagicItem(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MagicItem

// @f4 0x140c43630  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ActiveEffect {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_ActiveEffect(HashMap* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ActiveEffect

// @f4 0x140c436d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject {
// BSTScatterTableEntry<MagicItem*, PipboyObject*>: one slot of the hash table.
struct MagicItemPipboyObjectEntry {
    void* key;
    void* value;
    MagicItemPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys MagicItem* and values PipboyObject*: the counts of a hash table.
struct MagicItemPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    MagicItemPipboyObjectEntry* GetNewEntry(MagicItemPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
MagicItemPipboyObjectEntry* MagicItemPipboyObjectEntryKernel::GetNewEntry(MagicItemPipboyObjectEntry* apTable)
{
    MagicItemPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject

// @f4 0x140c43730  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ActiveEffect {
// BSTScatterTableEntry<BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, PipboyObject*>: one slot of the hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry {
    void* key;
    void* value;
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount> and values PipboyObject*: the counts of a hash table.
struct BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntryKernel::GetNewEntry(BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* apTable)
{
    BSTSmartPointerActiveEffectBSTSmartPointerIntrusiveRefCountPipboyObjectEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ActiveEffect

// @f4 0x140c43790  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_MagicItem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_MagicItem_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MagicItem_Hash

// @f4 0x140c437b0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_ActiveEffect {
struct Result
{
    Result(const Result& o) : value(o.value) {}
    uint32_t value;
};

Result BSCRC32_GenerateCRC_uint64(void* object, uint32_t flag);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_ActiveEffect(void* unused, void** aKey)
{
    Result r = BSCRC32_GenerateCRC_uint64(*aKey, 0);
    return r.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_ActiveEffect

// @f4 0x140c438d0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_MagicItem {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_MagicItem(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_MagicItem

// @f4 0x140c43940  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_MagicItem {

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableBase_QContainsKeyImpl_MagicItem(HashTable* table, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* entry = Find(table, table->entries, hash, aKey);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_MagicItem

// @f4 0x140c439e0  shared/ai/ActorValue.h:216
namespace ns_ActorValue_QENDURANCE_CONDITION {
// ActorValue_QENDURANCE_CONDITION: the pointer at +0xC8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    void*    value;  // C8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QENDURANCE_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QENDURANCE_CONDITION

// @f4 0x140c43a20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_MagicItem_PipboyObject {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_MagicItem_PipboyObject();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_MagicItem_PipboyObject() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MagicItem_PipboyObject

// @f4 0x140c43b30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ActiveEffect {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PipboyStatsData_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_ActiveEffect();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_ActiveEffect() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_PipboyStatsData_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ActiveEffect

// @f4 0x140c43c40  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_MagicItem {
// BSTHashMapBase_RemoveAt_MagicItem: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_MagicItem(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_MagicItem(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_MagicItem

// @f4 0x140c43ca0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_ActiveEffect {
// BSTHashMapBase_RemoveAt_ActiveEffect: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_ActiveEffect(void* const& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_ActiveEffect(void* const& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_ActiveEffect

// @f4 0x140c43d00  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_MagicItem {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_MagicItem(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_MagicItem

// @f4 0x140c43d30  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_ActiveEffect {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_ActiveEffect(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_ActiveEffect

// @f4 0x140c43d60  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicItem {
// BSTScatterTableBase_RemoveAtImpl_MagicItem: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_MagicItem(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_MagicItem(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_MagicItem_PipboyObject(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_MagicItem

// @f4 0x140c43dc0  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_ActiveEffect {
// BSTScatterTableBase_RemoveAtImpl_ActiveEffect: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_ActiveEffect(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_ActiveEffect(void* const& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_ActiveEffect(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_ActiveEffect

// @f4 0x140c43e40  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_MagicItem_PipboyObject(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c43f90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PipboyStatsData_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_ActiveEffect(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PipboyStatsData_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_ActiveEffect(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PipboyStatsData_2

// @f4 0x140c440e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MagicItem_PipboyObject(HashMap* map);

void BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_MagicItem_PipboyObject_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_MagicItem_PipboyObject(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_MagicItem_PipboyObject_BSTScatterTableHeapAllocator

// @f4 0x140c44170  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PipboyStatsData(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_ActiveEffect(HashMap* map);

void BSTScatterTableBase_SetAtImpl_PipboyStatsData_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PipboyStatsData(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_ActiveEffect(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PipboyStatsData_2

// @f4 0x142a930b0  game/interface/PipboyStatsData.cpp:56
namespace ns_init_PipboyStatsData_ActiveEffectEntryActiveKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryActiveKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC();

// src: The initializer's string literal supplies the name.
void InitializeIsActiveFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryActiveKeySC, "IsActive");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryActiveKeySC

// @f4 0x142a930e0  game/interface/PipboyStatsData.cpp:57
namespace ns_init_PipboyStatsData_ActiveEffectEntryCustomDescKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCustomDescFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC, "CustomDesc");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryCustomDescKeySC

// @f4 0x142a93110  game/interface/PipboyStatsData.cpp:55
namespace ns_init_PipboyStatsData_ActiveEffectEntryDurationKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryDurationKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryDurationKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryDurationKeySC, "Duration");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryDurationKeySC

// @f4 0x142a93140  game/interface/PipboyStatsData.cpp:53
namespace ns_init_PipboyStatsData_ActiveEffectEntryNameKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryNameKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryNameKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryNameKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryNameKeySC, "Name");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryNameKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryNameKeySC

// @f4 0x142a93170  game/interface/PipboyStatsData.cpp:58
namespace ns_init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC, "ShowAsPercent");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryShowPercentKeySC

// @f4 0x142a931a0  game/interface/PipboyStatsData.cpp:54
namespace ns_init_PipboyStatsData_ActiveEffectEntryValueKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectEntryValueKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectEntryValueKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectEntryValueKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectEntryValueKeySC, "Value");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectEntryValueKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectEntryValueKeySC

// @f4 0x142a931d0  game/interface/PipboyStatsData.cpp:50
namespace ns_init_PipboyStatsData_ActiveEffectSourceNameKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectSourceNameKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectSourceNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSourceFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectSourceNameKeySC, "Source");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectSourceNameKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectSourceNameKeySC

// @f4 0x142a93200  game/interface/PipboyStatsData.cpp:51
namespace ns_init_PipboyStatsData_ActiveEffectTypeKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectTypeKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyStatsData_ActiveEffectTypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyStatsData_ActiveEffectTypeKeySC()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectTypeKeySC, "Type");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectTypeKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectTypeKeySC

// @f4 0x142a93230  game/interface/PipboyStatsData.cpp:52
namespace ns_init_PipboyStatsData_ActiveEffectsArrayKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsArrayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectsArrayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeEffectsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectsArrayKeySC, "Effects");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectsArrayKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectsArrayKeySC

// @f4 0x142a93260  game/interface/PipboyStatsData.cpp:49
namespace ns_init_PipboyStatsData_ActiveEffectsKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_ActiveEffectsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_ActiveEffectsKeySC();

// src: The initializer's string literal supplies the name.
void InitializeActiveEffectsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_ActiveEffectsKeySC, "ActiveEffects");
    atexit_atonexit(atexit_PipboyStatsData_ActiveEffectsKeySC);
}
}   // namespace ns_init_PipboyStatsData_ActiveEffectsKeySC

// @f4 0x142a93290  game/interface/PipboyStatsData.cpp:44
namespace ns_init_PipboyStatsData_BodyFlagKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_BodyFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_BodyFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeBodyFlagsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_BodyFlagKeySC, "BodyFlags");
    atexit_atonexit(atexit_PipboyStatsData_BodyFlagKeySC);
}
}   // namespace ns_init_PipboyStatsData_BodyFlagKeySC

// @f4 0x142a932c0  game/interface/PipboyStatsData.cpp:48
extern unsigned char str_empty[];
extern unsigned char PipboyStatsData_DefaultConditionKeySC[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_PipboyStatsData_DefaultConditionKeySC();

void init_PipboyStatsData_DefaultConditionKeySC()
{
    BSFixedString_ctor_char(PipboyStatsData_DefaultConditionKeySC, str_empty);
    atexit_atonexit(atexit_PipboyStatsData_DefaultConditionKeySC);
}

// @f4 0x142a93330  game/interface/PipboyStatsData.cpp:38
namespace ns_init_PipboyStatsData_HeadConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_HeadConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_HeadConditionKeySC, "HeadCondition");
    atexit_atonexit(atexit_PipboyStatsData_HeadConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_HeadConditionKeySC

// @f4 0x142a93360  game/interface/PipboyStatsData.cpp:45
namespace ns_init_PipboyStatsData_HeadFlagKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_HeadFlagKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_HeadFlagKeySC();

// src: The initializer's string literal supplies the name.
void InitializeHeadFlagsFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_HeadFlagKeySC, "HeadFlags");
    atexit_atonexit(atexit_PipboyStatsData_HeadFlagKeySC);
}
}   // namespace ns_init_PipboyStatsData_HeadFlagKeySC

// @f4 0x142a933e0  game/interface/PipboyStatsData.cpp:40
namespace ns_init_PipboyStatsData_LArmConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_LArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_LArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLArmConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_LArmConditionKeySC, "LArmCondition");
    atexit_atonexit(atexit_PipboyStatsData_LArmConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_LArmConditionKeySC

// @f4 0x142a93410  game/interface/PipboyStatsData.cpp:42
namespace ns_init_PipboyStatsData_LLegConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_LLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_LLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeLLegConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_LLegConditionKeySC, "LLegCondition");
    atexit_atonexit(atexit_PipboyStatsData_LLegConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_LLegConditionKeySC

// @f4 0x142a93470  game/interface/PipboyStatsData.cpp:41
namespace ns_init_PipboyStatsData_RArmConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RArmConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RArmConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRArmConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RArmConditionKeySC, "RArmCondition");
    atexit_atonexit(atexit_PipboyStatsData_RArmConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_RArmConditionKeySC

// @f4 0x142a934a0  game/interface/PipboyStatsData.cpp:43
namespace ns_init_PipboyStatsData_RLegConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RLegConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RLegConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRLegConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RLegConditionKeySC, "RLegCondition");
    atexit_atonexit(atexit_PipboyStatsData_RLegConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_RLegConditionKeySC

// @f4 0x142a934d0  game/interface/PipboyStatsData.cpp:47
namespace ns_init_PipboyStatsData_RadawayCountKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_RadawayCountKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_RadawayCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeRadawayCountFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_RadawayCountKeySC, "RadawayCount");
    atexit_atonexit(atexit_PipboyStatsData_RadawayCountKeySC);
}
}   // namespace ns_init_PipboyStatsData_RadawayCountKeySC

// @f4 0x142a93500  game/interface/PipboyStatsData.cpp:46
namespace ns_init_PipboyStatsData_StimpakCountKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_StimpakCountKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_StimpakCountKeySC();

// src: The initializer's string literal supplies the name.
void InitializeStimpakCountFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_StimpakCountKeySC, "StimpakCount");
    atexit_atonexit(atexit_PipboyStatsData_StimpakCountKeySC);
}
}   // namespace ns_init_PipboyStatsData_StimpakCountKeySC

// @f4 0x142a93530  game/interface/PipboyStatsData.cpp:39
namespace ns_init_PipboyStatsData_TorsoConditionKeySC {
class BSFixedString;

extern BSFixedString PipboyStatsData_TorsoConditionKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyStatsData_TorsoConditionKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTorsoConditionFixedString()
{
    BSFixedString_ctor_char(&PipboyStatsData_TorsoConditionKeySC, "TorsoCondition");
    atexit_atonexit(atexit_PipboyStatsData_TorsoConditionKeySC);
}
}   // namespace ns_init_PipboyStatsData_TorsoConditionKeySC

// @f4 0x142a93560  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyStatsData {
extern float DEG_1_PipboyStatsData;
extern float real_41700000;
extern float DEG_15_PipboyStatsData;

void init_DEG_15_PipboyStatsData()
{
	DEG_15_PipboyStatsData = real_41700000 * DEG_1_PipboyStatsData;
}
}   // namespace ns_init_DEG_15_PipboyStatsData

// @f4 0x142a93580  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PipboyStatsData {
extern float DEG_TO_RAD_PipboyStatsData;
extern float DEG_1_PipboyStatsData;

void init_DEG_1_PipboyStatsData()
{
    DEG_1_PipboyStatsData = DEG_TO_RAD_PipboyStatsData;
}
}   // namespace ns_init_DEG_1_PipboyStatsData

// @f4 0x142a935a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyStatsData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyStatsData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyStatsData, 0);
}

// @f4 0x142a935b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsData {
extern float fHk2BSScaleSC_PipboyStatsData;
extern float fBS2HkScaleSC_PipboyStatsData;

float init_bhkConvert_fBS2HkScaleSC_PipboyStatsData()
{
    fBS2HkScaleSC_PipboyStatsData = 1.0f / fHk2BSScaleSC_PipboyStatsData;
    return 1.0f / fHk2BSScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyStatsData

// @f4 0x142a935d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData {
extern float DEG_15_PipboyStatsData;
extern float fMaxAngleToConsiderForwardC_PipboyStatsData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData()
{
    fMaxAngleToConsiderForwardC_PipboyStatsData = DEG_15_PipboyStatsData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyStatsData

// @f4 0x142a935f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatsData {
extern float DEG_1_PipboyStatsData;
extern float fSmallAngleS_PipboyStatsData;

void init_Movement_Constants_fSmallAngleS_PipboyStatsData()
{
    fSmallAngleS_PipboyStatsData = DEG_1_PipboyStatsData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyStatsData

// @f4 0x142a93610  bspathfinding/MovementDefines.h:208
extern float DEG_1_PipboyStatsData;
extern float fSmallAngleSpeedS_PipboyStatsData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyStatsData()
{
    fSmallAngleSpeedS_PipboyStatsData = DEG_1_PipboyStatsData;
}

// @f4 0x142a93630  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsData {
extern float fBS2HkScaleSC_PipboyStatsData;
extern float vBS2HkScaleSC_PipboyStatsData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyStatsData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyStatsData;

void init_bhkConvert_vBS2HkScaleSC_PipboyStatsData()
{
	vBS2HkScaleSC_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
	vBS2HkScaleSC_m128_f32_1_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
	vBS2HkScaleSC_m128_f32_2_PipboyStatsData = fBS2HkScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyStatsData

// @f4 0x142a93660  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsData {
extern float fHk2BSScaleSC_PipboyStatsData;
extern float vHk2BSScaleSC_PipboyStatsData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyStatsData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyStatsData;

void init_bhkConvert_vHk2BSScaleSC_PipboyStatsData()
{
	vHk2BSScaleSC_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
	vHk2BSScaleSC_m128_f32_1_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
	vHk2BSScaleSC_m128_f32_2_PipboyStatsData = fHk2BSScaleSC_PipboyStatsData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyStatsData

// @f4 0x142bd41b0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryActiveKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryActiveKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryActiveKeySC

// @f4 0x142bd41c0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryCustomDescKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryCustomDescKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryCustomDescKeySC

// @f4 0x142bd41d0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryDurationKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryDurationKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryDurationKeySC

// @f4 0x142bd41e0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryNameKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryNameKeySC

// @f4 0x142bd41f0
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryShowPercentKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryShowPercentKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryShowPercentKeySC

// @f4 0x142bd4200
namespace ns_atexit_PipboyStatsData_ActiveEffectEntryValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectEntryValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectEntryValueKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectEntryValueKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectEntryValueKeySC

// @f4 0x142bd4210
namespace ns_atexit_PipboyStatsData_ActiveEffectSourceNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectSourceNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectSourceNameKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectSourceNameKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectSourceNameKeySC

// @f4 0x142bd4220
namespace ns_atexit_PipboyStatsData_ActiveEffectTypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectTypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectTypeKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectTypeKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectTypeKeySC

// @f4 0x142bd4230
namespace ns_atexit_PipboyStatsData_ActiveEffectsArrayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsArrayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectsArrayKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsArrayKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectsArrayKeySC

// @f4 0x142bd4240
namespace ns_atexit_PipboyStatsData_ActiveEffectsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_ActiveEffectsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_ActiveEffectsKeySC() { BSFixedString_dtor(&PipboyStatsData_ActiveEffectsKeySC); }
}   // namespace ns_atexit_PipboyStatsData_ActiveEffectsKeySC

// @f4 0x142bd4250
namespace ns_atexit_PipboyStatsData_BodyFlagKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_BodyFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_BodyFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_BodyFlagKeySC); }
}   // namespace ns_atexit_PipboyStatsData_BodyFlagKeySC

// @f4 0x142bd4260
namespace ns_atexit_PipboyStatsData_DefaultConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_DefaultConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_DefaultConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_DefaultConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_DefaultConditionKeySC

// @f4 0x142bd4270
struct HandleRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long referenceCount;

    void Release()
    {
        uint32_t previous = _InterlockedExchangeAdd(&referenceCount, -1);
        if (((previous - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct HandleEntry
{
    uint32_t handle;
    HandleRefObject* object;
};

const int32_t handleCapacity = 0x200000;
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[handleCapacity];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PipboyStatsData()
{
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + handleCapacity;
    for (int32_t index = handleCapacity - 1; index >= 0; --index)
    {
        HandleRefObject* object = (--entry)->object;
        if (object)
            object->Release();
    }
}

// @f4 0x142bd42d0
namespace ns_atexit_PipboyStatsData_HeadConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_HeadConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_HeadConditionKeySC

// @f4 0x142bd42e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_HeadFlagKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_HeadFlagKeySC() { BSFixedString_dtor(&PipboyStatsData_HeadFlagKeySC); }

// @f4 0x142bd42f0
namespace ns_atexit_PipboyStatsData_LArmConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LArmConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_LArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LArmConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_LArmConditionKeySC

// @f4 0x142bd4300
namespace ns_atexit_PipboyStatsData_LLegConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_LLegConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_LLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_LLegConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_LLegConditionKeySC

// @f4 0x142bd4340
namespace ns_atexit_PipboyStatsData_RArmConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RArmConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RArmConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RArmConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RArmConditionKeySC

// @f4 0x142bd4350
namespace ns_atexit_PipboyStatsData_RLegConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RLegConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RLegConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_RLegConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RLegConditionKeySC

// @f4 0x142bd4360
namespace ns_atexit_PipboyStatsData_RadawayCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_RadawayCountKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_RadawayCountKeySC() { BSFixedString_dtor(&PipboyStatsData_RadawayCountKeySC); }
}   // namespace ns_atexit_PipboyStatsData_RadawayCountKeySC

// @f4 0x142bd4370
namespace ns_atexit_PipboyStatsData_StimpakCountKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_StimpakCountKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_StimpakCountKeySC() { BSFixedString_dtor(&PipboyStatsData_StimpakCountKeySC); }
}   // namespace ns_atexit_PipboyStatsData_StimpakCountKeySC

// @f4 0x142bd4380
namespace ns_atexit_PipboyStatsData_TorsoConditionKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyStatsData_TorsoConditionKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyStatsData_TorsoConditionKeySC() { BSFixedString_dtor(&PipboyStatsData_TorsoConditionKeySC); }
}   // namespace ns_atexit_PipboyStatsData_TorsoConditionKeySC
