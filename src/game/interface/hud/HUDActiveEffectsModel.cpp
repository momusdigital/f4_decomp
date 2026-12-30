// Functions of game/interface/hud/HUDActiveEffectsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "shared/BSTArrayIterator.h"
#include "shared/EntryManager.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/RegisteredObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/ArrayEqualFunctor.h"
#include "Setting.h"
#include "types/BGSKeyword.h"
#include "types/ActiveEffect.h"
#include "types/ScrapHeap.h"
#include "enums/BSEventNotifyControl.h"
#include "types/HUDInventoryChangeMessageEvent.h"

// @f4 0x140a09c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsModel_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsModel_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_3917b636_operator_call

// @f4 0x140a09cc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDActiveEffectsModel_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDActiveEffectsModel_lambda_4b841932_operator_call

// @f4 0x140a09d10  game/interface/hud/HUDActiveEffectsModel.cpp:45
// src: reasoned — constant 2
int nsHUDActiveEffects_GetDefaultSetting()
{
    return 2;
}

// @f4 0x140a09d20  game/interface/hud/HUDActiveEffectsModel.cpp:57
namespace ns_nsHUDActiveEffects_GetCurrentSetting {
extern uint32_t nsHUDActiveEffects_uHUDActiveEffectWidget_uValue_str;  // the stored level

// src: reasoned name. Returns the stored level, at most 2.
uint32_t nsHUDActiveEffects_GetCurrentSetting()
{
    uint32_t level = nsHUDActiveEffects_uHUDActiveEffectWidget_uValue_str;
    uint32_t limit = 2;
    return level > limit ? limit : level;
}
}   // namespace ns_nsHUDActiveEffects_GetCurrentSetting

// @f4 0x140a09d40  game/interface/hud/HUDActiveEffectsModel.cpp:62
namespace ns_nsHUDActiveEffects_UpdateSetting {
extern uint32_t nsHUDActiveEffects_uHUDActiveEffectWidget_uValue_str;  // the stored level

// src: reasoned name. Stores the level, at most 2.
void nsHUDActiveEffects_UpdateSetting(uint32_t aNewSetting)
{
    uint32_t limit = 2;
    nsHUDActiveEffects_uHUDActiveEffectWidget_uValue_str = aNewSetting > limit ? limit : aNewSetting;
}
}   // namespace ns_nsHUDActiveEffects_UpdateSetting

// @f4 0x140a09d60  game/interface/hud/HUDActiveEffectsModel.cpp:117
uint64_t nsPipboyStatsData_GetEffectIconID();
uint64_t nsHUDActiveEffects_CalculateIconColor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t PlayerActiveEffectData_ctor(uint64_t self, uint64_t arspEffect)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arspEffect);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arspEffect);
    if (value3 == 0) {
        const uint64_t callResult1 = nsPipboyStatsData_GetEffectIconID();
        *reinterpret_cast<uint32_t*>(self + 0x8) = static_cast<uint32_t>(callResult1);
        const uint64_t callResult2 = nsHUDActiveEffects_CalculateIconColor(arspEffect);
        *reinterpret_cast<uint32_t*>(self + 0xc) = static_cast<uint32_t>(callResult2);
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value3)->value);
    const uint64_t callResult1 = nsPipboyStatsData_GetEffectIconID();
    *reinterpret_cast<uint32_t*>(self + 0x8) = static_cast<uint32_t>(callResult1);
    const uint64_t callResult2 = nsHUDActiveEffects_CalculateIconColor(arspEffect);
    *reinterpret_cast<uint32_t*>(self + 0xc) = static_cast<uint32_t>(callResult2);
    return self;
}

// @f4 0x140a09dc0  game/interface/hud/HUDActiveEffectsModel.cpp:133
namespace ns_PlayerActiveEffectData_ShouldDisplayOnPipboy {
struct EffectSetting
{
    char pad00[0x70];
    uint32_t data_iFlags;                   // 0x70
    char pad74[0xc8 - 0x74];
    float data_fTaperDuration;               // 0xc8
};

class EffectItem
{
public:
    char pad00[0x10];
    EffectSetting* setting; // 0x10
    int GetDuration() const throw();
};

struct ActiveEffect
{
    char pad00[0x50];
    EffectItem* pEffect;    // 0x50
};

struct SmartPtr
{
    ActiveEffect* ptr;
};

bool nsPipboyStatsData_ShouldDisplayEffect(const SmartPtr& effect, float duration);

struct PlayerActiveEffectData
{
    SmartPtr spEffect;      // 0x00
    uint32_t eEffectID;               // 0x08
    uint32_t eColor;                  // 0x0c

    bool ShouldDisplayOnPipboy() const;
};

// src: PC_PDB_2019 0x140a09dc0
bool PlayerActiveEffectData::ShouldDisplayOnPipboy() const
{
    float duration = 0.0f;
    if (spEffect.ptr && spEffect.ptr->pEffect)
    {
        EffectItem* item = spEffect.ptr->pEffect;
        float base = (item->setting->data_iFlags & 0x600) == 0 ? item->setting->data_fTaperDuration : 0.0f;
        duration = (float)item->GetDuration() + base;
    }
    return nsPipboyStatsData_ShouldDisplayEffect(spEffect, duration);
}
}   // namespace ns_PlayerActiveEffectData_ShouldDisplayOnPipboy

// @f4 0x140a09ed0  game/interface/hud/HUDActiveEffectsModel.cpp:191
namespace ns_PlayerActiveEffectData_GetFullDuration {
struct Base
{
    char pad00[0x70];
    uint32_t flags;         // 0x70
    char pad74[0xc8 - 0x74];
    float value;            // 0xC8
};

struct Inner
{
    char pad00[0x10];
    Base* base;   // 0x10
};

struct Outer
{
    char pad00[0x50];
    Inner* inner; // 0x50
};

int EffectItem_GetDuration(Inner* inner);

float PlayerActiveEffectData_GetFullDuration(Outer** self)
{
    float result = 0.0f;
    Outer* outer = *self;
    if (outer) {
        Inner* inner = outer->inner;
        if (inner) {
            if (!(inner->base->flags & 0x600))
                result = inner->base->value;
            return (float)EffectItem_GetDuration(inner) + result;
        }
    }
    return result;
}
}   // namespace ns_PlayerActiveEffectData_GetFullDuration

// @f4 0x140a09f60  game/interface/hud/HUDActiveEffectsModel.cpp:224
// src: reasoned name. A 0x20-byte plain record copied as a block.
struct Block20 {
    char bytes[0x20];

    Block20* PlayerActiveEffectIcons_ctor(const Block20* other);
};

// Copies the other record (one instance of a block-copy helper) and returns this.
Block20* Block20::PlayerActiveEffectIcons_ctor(const Block20* other)
{
    memcpy_s(this, 0x20, other, 0x20);
    return this;
}

// @f4 0x140a09f90  game/interface/hud/HUDActiveEffectsModel.cpp:232
namespace ns_PlayerActiveEffectIcons_operator_assign {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct AssignedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator= on the 0x20-byte value). Copies the other value with memcpy_s unless it is this one;
// returns this one.
AssignedBlock20* PlayerActiveEffectIcons_operator_assign(AssignedBlock20* value, const AssignedBlock20* arRHS)
{
    if (value != arRHS) {
        memcpy_s(value, sizeof(AssignedBlock20), arRHS, sizeof(AssignedBlock20));
    }
    return value;
}
}   // namespace ns_PlayerActiveEffectIcons_operator_assign

// @f4 0x140a09fc0  game/interface/hud/HUDActiveEffectsModel.cpp:244
// src: reasoned name. A 0x20-byte value compared whole.
struct ComparedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator== on the 0x20-byte value). Whether both values hold the same bytes.
bool PlayerActiveEffectIcons_operator_eq(const ComparedBlock20* first, const ComparedBlock20* second)
{
    return memcmp(first, second, sizeof(ComparedBlock20)) == 0;
}

// @f4 0x140a0a140  game/interface/hud/HUDActiveEffectsModel.cpp:304
namespace ns_PlayerActiveEffectIcons_HasIcons {
// src: reasoned name. The fields this function touches.
struct PlayerActiveEffectIcons {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
    bool HasIcons() const;
};

// src: reasoned name. Whether any of the four words has a bit set.
bool PlayerActiveEffectIcons::HasIcons() const
{
    return (word3 | word2 | word1 | word0) != 0;
}
}   // namespace ns_PlayerActiveEffectIcons_HasIcons

// @f4 0x140a0a160  game/interface/hud/HUDActiveEffectsModel.cpp:292
namespace ns_PlayerActiveEffectIcons_GetMergedField {
// src: reasoned name. The fields this function touches.
struct PlayerActiveEffectIcons {
    uint64_t word0;  // 0
    uint64_t word1;  // 8
    uint64_t word2;  // 10
    uint64_t word3;  // 18
    uint64_t GetMergedField() const;
};

// src: reasoned name. Returns the four words or-ed together.
uint64_t PlayerActiveEffectIcons::GetMergedField() const
{
    return word3 | word2 | word1 | word0;
}
}   // namespace ns_PlayerActiveEffectIcons_GetMergedField

// @f4 0x140a0a180  game/interface/hud/HUDActiveEffectsModel.cpp:313
namespace ns_HUDActiveEffectsModel_ctor {
struct EndLoadGameEvent;
namespace PlayerActiveEffectChanged { struct Event; }


template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

struct BSTGlobalEvent {
    template <class Event>
    struct EventSource {
        EventSource(void* owner) throw();
        char pad[0x10];
        BSTEventSource<Event> source;
    };
};

struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };
struct LockZero : BSSpinLock { LockZero() throw() { owningThread = 0; lockCount = 0; } };
struct SmallHead { uint32_t capacity; uint32_t pad; SmallHead() throw() : capacity(0x80000000) {} };
struct LocalEventSource { char pad[0x400]; };
void BSTValueEventSource_PlayerActiveEffectIconsEvent_ctor(void*) throw();

namespace nsUIDebug { struct UIDebugLogger_NoOp {}; }

struct PlayerActiveEffectChangedUnreg;

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<EndLoadGameEvent>* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent[];

void BSTArrayBase_ctor(void*) throw();
void PlayerActiveEffectChanged_RegisterSink(void*) throw();

class HUDActiveEffectsModel
    : public BSTEventSink<PlayerActiveEffectChanged::Event>,
      public BSTEventSink<EndLoadGameEvent>,
      public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDActiveEffectsModel() throw();
private:
    void PopulateActiveEffects() throw();
public:

    SmallHead head;
    void* effectsData;
    char effectsBuffer[0x3f8];
    BSTArrayBase_ctor_ effectsSize;
    uint32_t sizePad;
    LockZero lock;
    LocalEventSource icons;
};

// src: PC_PDB_2019 0x140a0a180
HUDActiveEffectsModel::HUDActiveEffectsModel() throw()
{
    BSTValueEventSource_PlayerActiveEffectIconsEvent_ctor(&icons);
    PlayerActiveEffectChanged_RegisterSink(this);
    if (!BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent)
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent) BSTGlobalEvent::EventSource<EndLoadGameEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent->source.RegisterSink(this);
    PopulateActiveEffects();
}
}   // namespace ns_HUDActiveEffectsModel_ctor

// @f4 0x140a0a240  game/interface/hud/HUDActiveEffectsModel.cpp:321
namespace ns_HUDActiveEffectsModel_dtor {
uint64_t PlayerActiveEffectChanged_UnregisterSink(uint64_t);
uint64_t BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor(uint64_t);
uint64_t BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_dtor(uint64_t);
uint64_t BSTEventSource_EndLoadGameEvent_UnregisterSink(uint64_t, uint64_t);

extern unsigned char HUDActiveEffectsModel_vftable_PlayerActiveEffectChanged[];
extern unsigned char HUDActiveEffectsModel_vftable_EndLoadGameEvent[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern unsigned char BSTEventSink_EndLoadGameEvent_vftable[];
extern unsigned char BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];

uint64_t HUDActiveEffectsModel_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(HUDActiveEffectsModel_vftable_PlayerActiveEffectChanged);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(HUDActiveEffectsModel_vftable_EndLoadGameEvent);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
    if (value3 == 0) {
        const uint64_t callResult1 = PlayerActiveEffectChanged_UnregisterSink(self);
        const uint64_t callResult2 = BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor(self + 0x428);
        const uint64_t callResult3 = BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_dtor(self + 0x10);
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_EndLoadGameEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_PlayerActiveEffectChanged_Event_vftable);
        return reinterpret_cast<uintptr_t>(BSTEventSink_PlayerActiveEffectChanged_Event_vftable);
    }
    const uint64_t callResult1 = BSTEventSource_EndLoadGameEvent_UnregisterSink((value3 + 16), self + 0x8);
    const uint64_t callResult2 = PlayerActiveEffectChanged_UnregisterSink(self);
    const uint64_t callResult3 = BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor(self + 0x428);
    BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_dtor(self + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_EndLoadGameEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_PlayerActiveEffectChanged_Event_vftable);
    return reinterpret_cast<uintptr_t>(BSTEventSink_PlayerActiveEffectChanged_Event_vftable);
}
}   // namespace ns_HUDActiveEffectsModel_dtor

// @f4 0x140a0a550  game/interface/hud/HUDActiveEffectsModel.cpp:371
namespace ns_HUDActiveEffectsModel_ProcessEvent_PlayerActiveEffectChanged {
class EffectSetting {
public:
    char formData[0x70];
    unsigned flags;
    char effectData[0x54];
    float taperDuration;
    float GetTaperDuration() const { return !(flags & 0x600) ? taperDuration : 0.0f; }
};
class EffectItem {
public:
    char data[16];
    EffectSetting* pEffectSetting;
    int GetDuration() const throw();
};
class ActiveEffect {
public:
    virtual ~ActiveEffect() throw();
    void DeleteThis() throw() { delete this; }
    long refCount;
    char activeEffectData[0x40];
    EffectItem* pEffect;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& rhs) throw() : ptr(rhs.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
    T* get() const { return ptr; }
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
namespace nsPipboyStatsData {
    PipboyInventoryData::ITEM_ICON_ID GetEffectIconID(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
    bool ShouldStoreEffectData(const BSTSmartPointer<ActiveEffect>& arspEffect, PipboyInventoryData::ITEM_ICON_ID aeEffectID) throw();
    bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect>& arspEffect, float aDuration) throw();
}
namespace nsHUDActiveEffects {
    EffectIconColor CalculateIconColor(const BSTSmartPointer<ActiveEffect>& arspEffect) throw();
}

struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

struct PlayerActiveEffectChanged {
    struct Event {
        BSTSmartPointer<ActiveEffect> spEffect;
        int eChangeType;
    };
};

enum BSEventNotifyControl { BSEventNotifyControl_Continue = 0 };
struct EndLoadGameEvent;

static inline float GetTotalDuration(const BSTSmartPointer<ActiveEffect>& arspEffect) {
    float fDuration = 0.0f;
    if (arspEffect.get() && arspEffect.get()->pEffect) {
        EffectItem* item = arspEffect.get()->pEffect;
        float taper = item->pEffectSetting->GetTaperDuration();
        fDuration = item->GetDuration() + taper;
    }
    return fDuration;
}

class HUDActiveEffectsModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>* __formal);
private:
    void RemoveActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
    void AddActiveEffect(const PlayerActiveEffectData& arEffectData) throw();
};

// src: PC_PDB_2019 0x140a0a550
BSEventNotifyControl HUDActiveEffectsModel::ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PlayerActiveEffectData effectData = { arEvent.spEffect, nsPipboyStatsData::GetEffectIconID(effectData.spEffect), nsHUDActiveEffects::CalculateIconColor(arEvent.spEffect) };
    if (nsPipboyStatsData::ShouldStoreEffectData(effectData.spEffect, effectData.eEffectID)) {
        switch (arEvent.eChangeType) {
        case HUDInventoryChangeMessageEvent::ICT_ADDED:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            break;
        case HUDInventoryChangeMessageEvent::ICT_REMOVED:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                RemoveActiveEffect(effectData);
            break;
        case 2:
            if (nsPipboyStatsData::ShouldDisplayEffect(effectData.spEffect, GetTotalDuration(effectData.spEffect)))
                AddActiveEffect(effectData);
            else
                RemoveActiveEffect(effectData);
            break;
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_HUDActiveEffectsModel_ProcessEvent_PlayerActiveEffectChanged

// @f4 0x140a0a720  game/interface/hud/HUDActiveEffectsModel.cpp:416
namespace ns_HUDActiveEffectsModel_ProcessEvent_EndLoadGameEvent {
// HUDActiveEffectsModel_ProcessEvent: 20 bytes.
// Adjustor forwarder on HUDActiveEffectsModel (src: RTTI): the incoming
// pointer addresses a subobject 8 bytes into the object, so it is stepped
// back to the object start before the call. Always returns 0.

struct HUDActiveEffectsModel;

void HUDActiveEffectsModel_PopulateActiveEffects(HUDActiveEffectsModel* object);

int HUDActiveEffectsModel_ProcessEvent(HUDActiveEffectsModel* object)
{
    HUDActiveEffectsModel_PopulateActiveEffects(reinterpret_cast<HUDActiveEffectsModel*>(reinterpret_cast<char*>(object) - 8));
    return Continue;
}
}   // namespace ns_HUDActiveEffectsModel_ProcessEvent_EndLoadGameEvent

// @f4 0x140a0a7e0  game/interface/hud/HUDActiveEffectsModel.cpp:447
namespace ns_HUDActiveEffectsModel_AddActiveEffect {
struct EntryKey;

struct KeyedEntry
{
    EntryKey* key;
    void* value;
};

struct EntryList
{
    uint32_t capacityAndStorage;
    union
    {
        KeyedEntry inlineEntries[64];
        KeyedEntry* heapEntries;
    };
    uint32_t count;

    __forceinline const KeyedEntry* Entries() const
    {
        return (capacityAndStorage & 0x80000000u) ? inlineEntries : heapEntries;
    }

    __forceinline int32_t Find(EntryKey* const& key) const
    {
        const uint32_t size = count;
        int32_t found = -1;
        uint32_t index = 0;
        if (size)
        {
            do
            {
                if (found != -1)
                {
                    break;
                }
                const KeyedEntry* entry = &Entries()[index];
                if (entry->key == key)
                {
                    found = index;
                }
                ++index;
            }
            while (index < size);
        }
        return found;
    }
};

struct BSSpinLock
{
    uint32_t OwningThread;
    long uiLockCount;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add(EntryList* entries, EntryKey* const& key);

struct EntryLockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
        {
            const long depth = lock->uiLockCount;
            if (depth - 1 == 0)
            {
                lock->OwningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(&lock->uiLockCount, 0, depth);
            }
            else
            {
                _InterlockedDecrement(&lock->uiLockCount);
            }
        }
    }
};

struct HUDActiveEffectsModel
{
    void* dispatch;
    void* allocator;
    EntryList PlayerActiveEffectsA;
    BSSpinLock PlayerActiveEffectsLock;
    void AddActiveEffect(EntryKey* const& key);
};

void HUDActiveEffectsModel::AddActiveEffect(EntryKey* const& arEffectData)
{
    EntryLockScope scope;
    scope.Enter(&PlayerActiveEffectsLock);
    if (PlayerActiveEffectsA.Find(arEffectData) == -1)
    {
        BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add(&PlayerActiveEffectsA, arEffectData);
    }
    scope.Leave();
}
}   // namespace ns_HUDActiveEffectsModel_AddActiveEffect

// @f4 0x140a0a980  game/interface/hud/HUDActiveEffectsModel.cpp:67
namespace ns_nsHUDActiveEffects_CalculateIconColor {
extern BGSKeyword* HardcoreIconColorKeywordRed_DO_pForm;
extern BGSKeyword* HardcoreIconColorKeywordOrange_DO_pForm;
extern BGSKeyword* HardcoreIconColorKeywordYellow_DO_pForm;

class BGSKeywordForm
{
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* a_keyword, const void* a_data) const;
};

class TESForm
{
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v078();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v082();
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
    virtual void v094();
    virtual void v095();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int32_t GetMagicType() const;
    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;
};

class MagicItemForm : public TESForm
{
public:
    uint8_t unk20[0x80 - 0x20];
    BGSKeywordForm keywords;
};

class ActiveEffect
{
public:
    uint8_t unk00[0x48];
    TESForm* source;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
};

enum EffectIconColor
{
    kNone = 0,
    kColor1 = 1,
    kColor2 = 2,
    kColor3 = 3
};

namespace nsHUDActiveEffects
{
EffectIconColor CalculateIconColor(BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> const& arspEffect)
{
    EffectIconColor color = kNone;
    TESForm* source = arspEffect.pPtr->source;
    if (source && source->formType == 0x30)
    {
        BGSKeywordForm& keywords = static_cast<MagicItemForm*>(source)->keywords;
        if (keywords.HasKeyword(HardcoreIconColorKeywordRed_DO_pForm, 0))
            color = kColor3;
        else if (keywords.HasKeyword(HardcoreIconColorKeywordOrange_DO_pForm, 0))
            color = kColor2;
        else if (keywords.HasKeyword(HardcoreIconColorKeywordYellow_DO_pForm, 0))
            color = kColor1;
    }
    else if (arspEffect->source && arspEffect->source->GetMagicType() == 10)
    {
        color = kColor3;
    }
    return color;
}
}
}   // namespace ns_nsHUDActiveEffects_CalculateIconColor

// @f4 0x140a0ad00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsModel_lambda_26ed5e40_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsModel_lambda_26ed5e40_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_26ed5e40_operator_call

// @f4 0x140a0ad80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsModel_lambda_039f23f9_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsModel_lambda_039f23f9_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_039f23f9_operator_call

// @f4 0x140a0ae00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDActiveEffectsModel_lambda_279b925a_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDActiveEffectsModel_lambda_279b925a_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_279b925a_operator_call

// @f4 0x140a0ae90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_48849f2e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsModel_lambda_48849f2e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsModel_lambda_48849f2e_operator_call

// @f4 0x140a0aee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_48849f2e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsModel_lambda_48849f2e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsModel_lambda_48849f2e_helper_func_cdecl

// @f4 0x140a0af60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_8b639163_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDActiveEffectsModel_lambda_8b639163_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_8b639163_operator_call

// @f4 0x140a0af80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_8b639163_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDActiveEffectsModel_lambda_8b639163_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDActiveEffectsModel_lambda_8b639163_helper_func_cdecl

// @f4 0x140a0afb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_a9fd39b0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsModel_lambda_a9fd39b0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsModel_lambda_a9fd39b0_operator_call

// @f4 0x140a0b000  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDActiveEffectsModel_lambda_a9fd39b0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDActiveEffectsModel_lambda_a9fd39b0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDActiveEffectsModel_lambda_a9fd39b0_helper_func_cdecl

// @f4 0x140a0b2c0  bscore/bstarrayalg.h:197
namespace ns_Find_EndLoadGameEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_EndLoadGameEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_EndLoadGameEvent_ArrayEqualFunctor

// @f4 0x140a0b310  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_EndLoadGameEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_EndLoadGameEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_EndLoadGameEvent

// @f4 0x140a0b360  bscore/bstarrayalg.h:197
namespace ns_Find_PlayerActiveEffectData_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_1024 {
struct PlayerActiveEffectData {
    ActiveEffect* effect;
    unsigned char remainingData[8];

    bool operator==(const PlayerActiveEffectData& other) const { return effect == other.effect; }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
};

template<class T, class Allocator> class BSTArray;
template<class T, unsigned N>
class BSTArray<T, BSTSmallArrayHeapAllocator<N> > : public BSTSmallArrayHeapAllocator<N>, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const {
        const void* items = this->capacityAndFlags & 0x80000000u ? this->local : this->heap;
        return static_cast<const T*>(items)[i];
    }
};

template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x140a0b360
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >&,
                       const PlayerActiveEffectData&, unsigned, const ArrayEqualFunctor<PlayerActiveEffectData, PlayerActiveEffectData>&);
}   // namespace ns_Find_PlayerActiveEffectData_ArrayEqualFunctor_BSTSmallArrayHeapAllocator_1024

// @f4 0x140a0b3c0  bscore/bstarrayalg.h:220
namespace ns_Find_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_BSTArray {
struct ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;

// BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>.  src: CommonLibF4
template <class T, class T_R>
class BSTSmartPointer
{
public:
	T* pPtr;
};

// PlayerActiveEffectData: one entry of the HUD's list of the player's active
// magic effects - the effect, its pip-boy icon and its icon colour.  src: PDB 1.10.155
struct PlayerActiveEffectData
{
	BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
	unsigned int eEffectID; // PipboyInventoryData::ITEM_ICON_ID
	unsigned int eColor;    // EffectIconColor
};

// The buffer of a BSTSmallArrayHeapAllocator: the heap block, or the start of
// the inline storage.  src: PDB 1.10.155
union Buffer_t
{
	PlayerActiveEffectData* pExternal;
	PlayerActiveEffectData InternalA[64];
};

// BSTSmallArrayHeapAllocatorCore.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore
{
	unsigned int uiAllocSize : 31;
	unsigned int uiUsingInternalBuffer : 1;
	Buffer_t Buffer;
};

// BSTSmallArrayHeapAllocator<N>: the core, or the raw inline storage area
// (the element array proper plus the buffer pointer that overlaps it).  src: PDB 1.10.155
template <unsigned int N>
struct BSTSmallArrayHeapAllocator
{
	union ExtendedBuffer_t
	{
		BSTSmallArrayHeapAllocatorCore Core;
		unsigned char BufferSpaceExtension[N + 8];
	};
	ExtendedBuffer_t ExtendedBuffer;
};

// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>>.  src: PDB 1.10.155
struct PlayerActiveEffectArray : BSTSmallArrayHeapAllocator<1024>, BSTArrayBase
{
};

// Find<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024>, PlayerActiveEffectData>:
// the index of the entry whose effect is arValue's, or -1.  src: PDB 1.10.155
unsigned int Find_PlayerActiveEffectData(const PlayerActiveEffectArray* arArray, const PlayerActiveEffectData* arValue)
{
	unsigned int iSize = arArray->size;
	unsigned int result = 0xFFFFFFFF;
	unsigned int i = 0;
	if (iSize != 0) {
		do {
			if (result != 0xFFFFFFFF)
				break;
			const PlayerActiveEffectData* pBuffer =
				arArray->ExtendedBuffer.Core.uiUsingInternalBuffer != 0
					? arArray->ExtendedBuffer.Core.Buffer.InternalA
					: arArray->ExtendedBuffer.Core.Buffer.pExternal;
			if (pBuffer[i].spEffect.pPtr == arValue->spEffect.pPtr)
				result = i;
			++i;
		} while (i < iSize);
	}
	return result;
}
}   // namespace ns_Find_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_BSTArray

// @f4 0x140a0b420  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_lambda_7136aa7d {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int HUDActiveEffectsModel_lambda_7136aa7d_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_7136aa7d(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = HUDActiveEffectsModel_lambda_7136aa7d_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7136aa7d

// @f4 0x140a0b490  game/magic/MagicTarget.h:62
namespace ns_ActiveEffectList_ForEach_lambda_7136aa7d {
class TESObjectREFR;

void BSTArray_ForEach_lambda_7136aa7d(TESObjectREFR* refr);

class TESObjectREFR {
public:
    void ActiveEffectList_ForEach_lambda_7136aa7d();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void TESObjectREFR::ActiveEffectList_ForEach_lambda_7136aa7d()
{
    unk18++;
    BSTArray_ForEach_lambda_7136aa7d(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_7136aa7d

// @f4 0x140a0b4b0  game/magic/MagicTarget.h:258
namespace ns_MagicTarget_ForEachActiveEffect_lambda_7136aa7d {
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

void BSTArray_ForEach_lambda_7136aa7d(Node* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (Node* node = Get()) {
        ++node->busy;
        BSTArray_ForEach_lambda_7136aa7d(node, arFunc);
        --node->busy;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_7136aa7d

// @f4 0x140a0b510  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_EndLoadGameEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_EndLoadGameEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_EndLoadGameEvent

// @f4 0x140a0b540  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EndLoadGameEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EndLoadGameEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = BSTGlobalEvent_EventSource_EndLoadGameEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_EndLoadGameEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EndLoadGameEvent

// @f4 0x140a0b570  bscore/bstarrayalg.h:305
namespace ns_IsInArray_EndLoadGameEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_EndLoadGameEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_EndLoadGameEvent_ArrayEqualFunctor

// @f4 0x140a0b5d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_EndLoadGameEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_EndLoadGameEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_EndLoadGameEvent

// @f4 0x140a0b630  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PlayerActiveEffectIconsEvent {
// 0x140a0b630: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(void*, void*);
extern "C" void BSTEventSource_PlayerActiveEffectIconsEvent_Notify(void*, void*);

void BSTGlobalEvent_Notify_PlayerActiveEffectIconsEvent(void* arEvent) {
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = p;
    }
    BSTEventSource_PlayerActiveEffectIconsEvent_Notify((char*)p + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PlayerActiveEffectIconsEvent

// @f4 0x140a0b760  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a0b780  bscore/BSTArray.inl:43
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x408);
    return apArg1;
}
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_ctor

// @f4 0x140a0b840  bscore/bstevent.h:126
namespace ns_BSTEventSource_EndLoadGameEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140A0B840 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A0B840();
};

// Starts unlocked with empty lists.
LockedLists140A0B840::LockedLists140A0B840() : flag(false)
{
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_ctor

// @f4 0x140a0b8b0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsModel {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct PlayerActiveEffectIcons {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    PlayerActiveEffectIcons value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsModel(OptionalBlock20* optional, const PlayerActiveEffectIcons* arValue)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(PlayerActiveEffectIcons), arValue, sizeof(PlayerActiveEffectIcons));
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTOptional_PlayerActiveEffectIcons_ctor_HUDActiveEffectsModel

// @f4 0x140a0b950  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_PlayerActiveEffectData_64_ctor {
// Small-buffer allocator: 0x400 bytes stored inline while the top bit of the capacity is set.
struct SmallArrayAllocator {
    uint32_t capacity;
    union {
        void* heap;
        uint64_t local[0x80];
    };

    void Construct() { capacity = 0x80000000; }
};

void BSTArrayBase_ctor(BSTArrayBase* array);

struct SmallArray {
    SmallArrayAllocator allocator;
    BSTArrayBase base;

    SmallArray* BSTSmallArray_PlayerActiveEffectData_64_ctor();
};

SmallArray* SmallArray::BSTSmallArray_PlayerActiveEffectData_64_ctor() {
    allocator.Construct();
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTSmallArray_PlayerActiveEffectData_64_ctor

// @f4 0x140a0b9a0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_PlayerActiveEffectIcons_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct PlayerActiveEffectIcons {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct OptionalBlock20 {
    PlayerActiveEffectIcons value;  // 00
    bool present;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
OptionalBlock20* BSTValueEvent_PlayerActiveEffectIcons_ctor(OptionalBlock20* optional, const PlayerActiveEffectIcons* arEventValue)
{
    optional->present = false;
    memcpy_s(&optional->value, sizeof(PlayerActiveEffectIcons), arEventValue, sizeof(PlayerActiveEffectIcons));
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTValueEvent_PlayerActiveEffectIcons_ctor

// @f4 0x140a0b9e0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ctor {
extern "C" void* BSTValueEventSource_PlayerActiveEffectIconsEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_PlayerActiveEffectIconsEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x20];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_PlayerActiveEffectIconsEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_UPlayerActiveEffectIconsEv value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent = BSTGlobalEvent_EventSource_ctor_PlayerActiveEffectIconsEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerActiveEffectIconsEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_PlayerActiveEffectIconsEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent + 0x10, this);
    BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a0bb30  game/interface/hud/HUDActiveEffectsModel.h:107
namespace ns_PlayerActiveEffectIconsEvent_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct PlayerActiveEffectIcons {
    char bytes[0x20];  // 00
};

// src: reasoned name. An optional 0x20-byte value with its flag at +0x20.
struct PlayerActiveEffectIconsEvent {
    PlayerActiveEffectIcons OptionalValue;  // 00
    bool OptionalValue_hasValue;         // 20
};

// src: reasoned name (one instance of an optional constructor template, written out). Copies the value in with
// memcpy_s and marks the optional held; returns it.
PlayerActiveEffectIconsEvent* PlayerActiveEffectIconsEvent_ctor(PlayerActiveEffectIconsEvent* optional, const PlayerActiveEffectIcons& arValue)
{
    optional->OptionalValue_hasValue = false;
    memcpy_s(&optional->OptionalValue, sizeof(PlayerActiveEffectIcons), &arValue, sizeof(PlayerActiveEffectIcons));
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_PlayerActiveEffectIconsEvent_ctor

// @f4 0x140a0bb70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkEndLoadGameEventPtrArray::BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a0bbb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_dtor {
// src: PC_PDB_2019 0x140a0bbb0
// BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::~BSTArray()
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries, frees the storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >;
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_dtor

// @f4 0x140a0bcb0
namespace ns_BSTEventSource_EndLoadGameEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_EndLoadGameEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_EndLoadGameEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_dtor

// @f4 0x140a0bdc0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor {
extern "C" void* BSTValueEventSource_PlayerActiveEffectIconsEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent;
extern "C" void BSTEventSource_UnregisterSink_PlayerActiveEffectIconsEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x20];
    FlagWrap flag28;
    uint8_t padMid[0x7];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the UPlayerActiveEffectIconsEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_PlayerActiveEffectIconsEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent) {
        BSTEventSource_UnregisterSink_PlayerActiveEffectIconsEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerActiveEffectIconsEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor

// @f4 0x140a0be50
namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_dtor {
void BSTEventSource_EndLoadGameEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;

void BSTGlobalEvent_EventSource_EndLoadGameEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_EndLoadGameEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_dtor

// @f4 0x140a0bf90
namespace ns_BSTEventSink_EndLoadGameEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct EndLoadGameEvent;

// src: RTTI (BSTEventSink<EndLoadGameEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_EndLoadGameEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<EndLoadGameEvent>::BSTEventSink_EndLoadGameEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_EndLoadGameEvent_scalar_deleting_dtor

// @f4 0x140a0bfe0
namespace ns_BSTEventSink_PlayerActiveEffectChanged_Event_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_PlayerActiveEffectChanged_Event_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_PlayerActiveEffectChanged_Event_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSTEventSink_PlayerActiveEffectChanged_Event_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_PlayerActiveEffectChanged_Event_scalar_deleting_dtor

// @f4 0x140a0c030
namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerActiveEffectIconsEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_PlayerActiveEffectIconsEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_PlayerActiveEffectIconsEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_PlayerActiveEffectIconsEvent

// @f4 0x140a0c080
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_PlayerActiveEffectIconsEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_PlayerActiveEffectIconsEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_scalar_deleting_dtor

// @f4 0x140a0c0e0
namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_EndLoadGameEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfEndLoadGameEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfEndLoadGameEvent(void* object, uint32_t flags) {
    BSTEventSource_EndLoadGameEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_scalar_deleting_dtor

// @f4 0x140a0c150
namespace ns_HUDActiveEffectsModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDActiveEffectsModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDActiveEffectsModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDActiveEffectsModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDActiveEffectsModel_scalar_deleting_dtor

// @f4 0x140a0c1b0
namespace ns_PlayerActiveEffectData_scalar_deleting_dtor {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class ActiveEffect {
public:
    virtual ~ActiveEffect();

    long uiRefCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct PlayerActiveEffectData {
    ActiveEffect* spEffect;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
PlayerActiveEffectData* PlayerActiveEffectData_scalar_deleting_dtor(PlayerActiveEffectData* holder, uint32_t flags)
{
    ActiveEffect* object = holder->spEffect;
    if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_PlayerActiveEffectData_scalar_deleting_dtor

// @f4 0x140a0c230  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a0c290  bscore/BSTArray.inl:584
namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_Add

// @f4 0x140a0c2f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndMode;
    union
    {
        void* heap;
        uint64_t inlineStorage[InlineBytes / sizeof(uint64_t)];
    };

    void* Data()
    {
        if (capacityAndMode & 0x80000000u)
            return inlineStorage;
        return heap;
    }
};

struct ActiveEffect
{
    void* dispatch;
    long uiRefCount;
};

struct SharedValue
{
    ActiveEffect* value;

    SharedValue(const SharedValue& other) : value(other.value)
    {
        if (other.value)
            _InterlockedIncrement(&other.value->uiRefCount);
    }
};

struct PlayerActiveEffectData
{
    SharedValue spEffect;
    uint32_t eEffectID;
    uint32_t eColor;
};

struct EntryArray
{
    BSTSmallArrayHeapAllocator<1024> storage;
    BSTArrayBase count;

    uint32_t BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add(const PlayerActiveEffectData& entry);
};

uint32_t EntryArray::BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add(const PlayerActiveEffectData& aValue)
{
    const uint32_t capacity = storage.capacityAndMode & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<1024> > allocator(&storage);
    const uint32_t index = count.AddUninitialized(allocator, capacity, sizeof(PlayerActiveEffectData));
    if (index != uint32_t(-1))
        new (static_cast<PlayerActiveEffectData*>(storage.Data()) + index) PlayerActiveEffectData(aValue);
    return index;
}
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Add

// @f4 0x140a0c390  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_EndLoadGameEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_EndLoadGameEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_EndLoadGameEvent

// @f4 0x140a0c3d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_ActiveEffectIcon_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140a0c410  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PlayerActiveEffectData {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_PlayerActiveEffectData(SmallArray400* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x400>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerActiveEffectData

// @f4 0x140a0c450  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent {
struct Payload {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Entry {
    Entry() : valid(false) {}

    Payload payload;
    bool valid;
};

struct Sink {
    uint32_t Type;
};

struct Manager {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Sink sink;
};

struct Owner {
    uint32_t unk00;
    uint32_t unk04;
    Payload payload;
    bool enabled;
    uint8_t unk29;
    uint16_t unk2a;
    uint32_t unk2c;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t mode);
Manager* BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(void* type, void* context);
void BSTEventSource_PlayerActiveEffectIconsEvent_Notify(Sink* sink, Entry* entry);

extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;

void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(Owner* self)
{
    BSSpinLock* held = &self->lock;
    BSSpinLock_Lock(held, 0);

    if (self->enabled) {
        Entry entry;
        memcpy_s(&entry.payload, sizeof(entry.payload), &self->payload, sizeof(self->payload));
        entry.valid = true;
        Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = manager;
        }
        BSTEventSource_PlayerActiveEffectIconsEvent_Notify(&manager->sink, &entry);
    } else {
        Entry entry;
        Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent;
        if (manager == 0) {
            manager = BSTGlobalEvent_EventSource_PlayerActiveEffectIconsEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActiveEffectIconsEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActiveEffectIconsEvent = manager;
        }
        BSTEventSource_PlayerActiveEffectIconsEvent_Notify(&manager->sink, &entry);
    }

    if (held != 0) {
        uint32_t previous = held->lockCount;
        uint32_t remaining = previous - 1;
        if (remaining == 0) {
            held->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&held->lockCount, remaining, previous);
        } else {
            _InterlockedDecrement((long*)&held->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent

// @f4 0x140a0c540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkEndLoadGameEvent;  // BSTEventSink<EndLoadGameEvent>

// BSTArray<BSTEventSink<EndLoadGameEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkEndLoadGameEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkEndLoadGameEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a0c570  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Clear {
// src: PC_PDB_2019 0x140a0c570
// void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDActiveEffectsModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The effect object an entry holds (reduced: reference count at +8).
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerActiveEffectData, reduced)
struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 00
    uint32_t uiFlags;                                                                    // 08
};

template void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Clear

// @f4 0x140a0c610  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x20-byte held value, its flag at
// +0x28 and the lock at +0x30.
struct ValueSourceFieldsF28L30 {
    void* vtable;            // 00
    char value[0x20];        // 08
    bool present;            // 28
    char pad29[0x7];     // 29
    BSSpinLock lock;         // 30
};

void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(ValueSourceFieldsF28L30* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_PlayerActiveEffectIconsEvent_ClearValue(ValueSourceFieldsF28L30* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_ClearValue

// @f4 0x140a0c690  bscore/BSTArray.inl:1452
struct RefCounted
{
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct SlotEntry
{
    RefCounted* object;
    uint64_t unk08;
};

struct SlotArrayHeader
{
    uint32_t flags;
    uint32_t unk04;
    SlotEntry* heapEntries;
};

static inline SlotEntry* GetSlotEntries(SlotArrayHeader* header)
{
    if (header->flags & 0x80000000u)
        return reinterpret_cast<SlotEntry*>(reinterpret_cast<uint8_t*>(header) + 8);
    return header->heapEntries;
}

void BSTArray_DestructItems_PlayerActiveEffectData(SlotArrayHeader* header, uint32_t index, uint32_t count)
{
    SlotEntry* entry = GetSlotEntries(header) + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        RefCounted* object = entry->object;
        if (object != 0 && _InterlockedDecrement(&object->refCount) == 0)
            object->unk00(1);
        ++entry;
    }
}

// @f4 0x140a0c6f0  shared/magic/EffectItem.h:134
// src: reasoned name. The record: flags at +0x70 and a base value at +0xc8.
struct EffectSetting {
    char unk00[0x70];
    uint32_t data_iFlags;     // 70
    char unk74[0x54];
    float data_fTaperDuration;    // C8
};

// src: reasoned name. An object with its record at +0x10.
struct EffectItem {
    char unk00[0x10];
    EffectSetting* pEffectSetting;  // 10
    float GetFullDuration();
};

int32_t EffectItem_GetDuration(EffectItem* object);  // the whole-number part

// src: reasoned name. The whole-number part plus the record's base value (none when flags 0x600 are set).
float EffectItem::GetFullDuration()
{
    EffectSetting* record = pEffectSetting;
    float base;
    if (!(record->data_iFlags & 0x600)) {
        base = record->data_fTaperDuration;
    } else {
        base = 0.0f;
    }
    return (float)EffectItem_GetDuration(this) + base;
}

// @f4 0x140a0c760  bscore/BSTOptional.h:306
// src: reasoned name. A 0x20-byte value that may be absent, its flag at +0x20.
struct OptionalCompared20 {
    char bytes[0x20];  // 00
    bool present;      // 20
};

// src: reasoned name. Whether the optional holds a value equal to the given one.
bool BSTOptional_PlayerActiveEffectIcons_IsEqualValue(const OptionalCompared20* optional, const void* value)
{
    if (optional->present && memcmp(optional, value, 0x20) == 0) {
        return true;
    }
    return false;
}

// @f4 0x140a0c790  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_EndLoadGameEvent {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_EndLoadGameEvent

// @f4 0x140a0c7c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EndLoadGameEvent {
// BSTGlobalEvent::EventSource<EndLoadGameEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceEndLoadGameEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceEndLoadGameEvent();
};

extern BSTGlobalEvent_EventSourceEndLoadGameEvent* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<EndLoadGameEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<EndLoadGameEvent>>>>
struct BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceEndLoadGameEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global->~BSTGlobalEvent_EventSourceEndLoadGameEvent();
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EndLoadGameEvent

// @f4 0x140a0c7f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140a0c820  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlayerActiveEffectData {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x400 bytes inline (count after the inline space).
struct SmallArray400 : public BSTSmallArrayHeapAllocator<0x400>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x10-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems_PlayerActiveEffectData(SmallArray400* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    array->MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_PlayerActiveEffectData

// @f4 0x140a0c860  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerActiveEffectIconsEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerActiveEffectIconsEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    uint32_t count = lock.lockCount;
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectIconsEvent_Notify

// @f4 0x140a0cc00  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct EndLoadGameEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<EndLoadGameEvent >* BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<EndLoadGameEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EndLoadGameEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_EndLoadGameEvent_ProcessEvent

// @f4 0x140a0ccc0  bscore/bstevent.h:131
namespace ns_BSTEventSource_EndLoadGameEvent_RegisterSink {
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
void BSTEventSource_EndLoadGameEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_RegisterSink

// @f4 0x140a0ce70  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_PlayerActiveEffectIconsEvent {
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
void BSTEventSource_RegisterSink_PlayerActiveEffectIconsEvent(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RegisterSink_PlayerActiveEffectIconsEvent

// @f4 0x140a0d040  bscore/BSTArray.inl:1040
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Remove {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
};

template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[N];
    };
public:
    void* GetBuffer() { return local ? buffer : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    T* data() { return static_cast<T*>(this->GetBuffer()); }
    void DestructItems(unsigned start, unsigned count) {
        T* item = data() + start;
        for (unsigned i = 0; i < count; ++i, ++item)
            item->~T();
    }
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<>
// src: PC_PDB_2019 0x140a0d040
void BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> >::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        if (data()) {
            DestructItems(0, size);
            size = 0;
        }
    } else {
        DestructItems(aiIndex, aiHowMany);
        unsigned moveCount = size - aiIndex - aiHowMany;
        MoveItems(data(), aiIndex, aiIndex + aiHowMany, moveCount, sizeof(PlayerActiveEffectData));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_Remove

// @f4 0x140a0d170  bscore/BSTArray.inl:1076
namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_RemoveAt {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void Remove(unsigned, unsigned);
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d170
EffectIterator EffectArray::RemoveAt(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    Remove(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace ns_BSTArray_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_RemoveAt

// @f4 0x140a0d200  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140a0d260  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_BSTArrayIterator {
class ActiveEffect;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer { T* ptr; };
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    void RemoveFast(unsigned, unsigned);
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
typedef BSTArrayIterator<PlayerActiveEffectData> EffectIterator;

template<>
// src: PC_PDB_2019 0x140a0d260
EffectIterator EffectArray::RemoveFast(EffectIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    RemoveFast(index, 1);
    return EffectIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_BSTArrayIterator

// @f4 0x140a0d2f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_uint {
class ActiveEffect {
public:
    virtual ~ActiveEffect();
    long refCount;
    unsigned DecRefCount() {
        return _InterlockedDecrement(&refCount);
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRefCount() == 0)
            delete object;
    }
};
class PipboyInventoryData { public: enum ITEM_ICON_ID : int; };
enum EffectIconColor : int;
struct PlayerActiveEffectData {
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;
    PipboyInventoryData::ITEM_ICON_ID eEffectID;
    EffectIconColor eColor;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    void RemoveFast(unsigned aiIndex, unsigned aiHowMany);
};

typedef BSTArray<PlayerActiveEffectData, BSTSmallArrayHeapAllocator<1024> > EffectArray;
template<>
// src: PC_PDB_2019 0x140a0d2f0
void EffectArray::RemoveFast(unsigned aiIndex, unsigned aiHowMany)
{
    unsigned remaining = size - aiIndex - aiHowMany;
    unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    PlayerActiveEffectData* item = static_cast<PlayerActiveEffectData*>(GetData()) + aiIndex;
    if (aiHowMany) {
        size_t count = aiHowMany;
        do {
            item->~PlayerActiveEffectData();
            ++item;
        } while (--count);
    }
    const unsigned source = size - moved;
    MoveItems(GetData(), aiIndex, source, moved, sizeof(PlayerActiveEffectData));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerActiveEffectData_BSTSmallArrayHeapAllocator_1024_uint

// @f4 0x140a0d3e0  bscore/BSTOptional.h:275
struct PlayerActiveEffectIcons {
    PlayerActiveEffectIcons& operator=(const PlayerActiveEffectIcons& rhs) {
        if (this != &rhs)
            memcpy_s(this, sizeof(*this), &rhs, sizeof(*this));
        return *this;
    }
    bool operator==(const PlayerActiveEffectIcons& rhs) const { return memcmp(this, &rhs, sizeof(*this)) == 0; }
    uint64_t uiIcons0, uiIcons1, uiIcons2, uiIcons3;
};
template <class T>
class BSTOptional {
public:
    bool operator==(const T& arValue) const { return bHasValue && value == arValue; }
    void SetValue(const T& arValue) {
        if (bHasValue)
            value = arValue;
        else {
            memcpy_s(&value, sizeof(T), &arValue, sizeof(T));
            bHasValue = true;
        }
    }
    bool SetValueIfDifferent(const T& arValue);
    T value;          // 00
    bool bHasValue;   // 20
};

// src: PC_PDB_2019 0x140a0d3e0
template <>
bool BSTOptional<PlayerActiveEffectIcons>::SetValueIfDifferent(const PlayerActiveEffectIcons& arValue) {
    bool bDifferent = !(*this == arValue);
    if (bDifferent)
        SetValue(arValue);
    return bDifferent;
}

// @f4 0x140a0d480  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_SetValueIfDifferent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x30.
struct LockedValueOwner30 {
    void* vtable;          // 00
    char value[0x28];      // 08
    BSSpinLock lock;       // 30
};

bool BSTOptional_PlayerActiveEffectIcons_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(LockedValueOwner30* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_PlayerActiveEffectIconsEvent_SetValueIfDifferent(LockedValueOwner30* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_PlayerActiveEffectIcons_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_PlayerActiveEffectIconsEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_PlayerActiveEffectIconsEvent_SetValueIfDifferent

// @f4 0x140a0d510  bscore/bstevent.h:166
namespace ns_BSTEventSource_EndLoadGameEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_BSTEventSink_EndLoadGameEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_EndLoadGameEvent_UnregisterSink

// @f4 0x140a0d6b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_PlayerActiveEffectIconsEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerActiveEffectIconsEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_PlayerActiveEffectIconsEvent

// @f4 0x142a78060  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel

// @f4 0x142a78090  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDActiveEffectsModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a780a0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a780f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel

// @f4 0x142a78100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel

// @f4 0x142a78110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel

// @f4 0x142a78120  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDActiveEffectsModel {
extern float DEG_1_HUDActiveEffectsModel;
extern float real_41700000;
extern float DEG_15_HUDActiveEffectsModel;

void init_DEG_15_HUDActiveEffectsModel()
{
	DEG_15_HUDActiveEffectsModel = real_41700000 * DEG_1_HUDActiveEffectsModel;
}
}   // namespace ns_init_DEG_15_HUDActiveEffectsModel

// @f4 0x142a78140  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDActiveEffectsModel {
extern float DEG_TO_RAD_HUDActiveEffectsModel;
extern float DEG_1_HUDActiveEffectsModel;

void init_DEG_1_HUDActiveEffectsModel()
{
    DEG_1_HUDActiveEffectsModel = DEG_TO_RAD_HUDActiveEffectsModel;
}
}   // namespace ns_init_DEG_1_HUDActiveEffectsModel

// @f4 0x142a78160  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDActiveEffectsModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDActiveEffectsModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDActiveEffectsModel, 0);
}

// @f4 0x142a78170  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsModel {
extern float fHk2BSScaleSC_HUDActiveEffectsModel;
extern float fBS2HkScaleSC_HUDActiveEffectsModel;

float init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsModel()
{
    fBS2HkScaleSC_HUDActiveEffectsModel = 1.0f / fHk2BSScaleSC_HUDActiveEffectsModel;
    return 1.0f / fHk2BSScaleSC_HUDActiveEffectsModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDActiveEffectsModel

// @f4 0x142a78190  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsModel {
extern float DEG_15_HUDActiveEffectsModel;
extern float fMaxAngleToConsiderForwardC_HUDActiveEffectsModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsModel()
{
    fMaxAngleToConsiderForwardC_HUDActiveEffectsModel = DEG_15_HUDActiveEffectsModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDActiveEffectsModel

// @f4 0x142a781b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDActiveEffectsModel {
extern float DEG_1_HUDActiveEffectsModel;
extern float fSmallAngleS_HUDActiveEffectsModel;

void init_Movement_Constants_fSmallAngleS_HUDActiveEffectsModel()
{
    fSmallAngleS_HUDActiveEffectsModel = DEG_1_HUDActiveEffectsModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDActiveEffectsModel

// @f4 0x142a781d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsModel {
extern float DEG_1_HUDActiveEffectsModel;
extern float fSmallAngleSpeedS_HUDActiveEffectsModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsModel()
{
    fSmallAngleSpeedS_HUDActiveEffectsModel = DEG_1_HUDActiveEffectsModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDActiveEffectsModel

// @f4 0x142a781f0  game/interface/hud/HUDActiveEffectsModel.cpp:49
namespace ns_init_nsHUDActiveEffects_uHUDActiveEffectWidget {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting nsHUDActiveEffects_uHUDActiveEffectWidget;   // INIPrefSetting "uHUDActiveEffectWidget:Interface"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_nsHUDActiveEffects_uHUDActiveEffectWidget();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "uHUDActiveEffectWidget:Interface": registers it with the INIPrefSettingCollection.
// src: STRING "uHUDActiveEffectWidget:Interface" (the key of the setting at nsHUDActiveEffects_uHUDActiveEffectWidget)
void InitINIPrefSetting_uHUDActiveEffectWidget_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&nsHUDActiveEffects_uHUDActiveEffectWidget);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_nsHUDActiveEffects_uHUDActiveEffectWidget);
}
}   // namespace ns_init_nsHUDActiveEffects_uHUDActiveEffectWidget

// @f4 0x142a78250  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsModel {
extern float fBS2HkScaleSC_HUDActiveEffectsModel;
extern float vBS2HkScaleSC_HUDActiveEffectsModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDActiveEffectsModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDActiveEffectsModel;

void init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsModel()
{
	vBS2HkScaleSC_HUDActiveEffectsModel = fBS2HkScaleSC_HUDActiveEffectsModel;
	vBS2HkScaleSC_m128_f32_1_HUDActiveEffectsModel = fBS2HkScaleSC_HUDActiveEffectsModel;
	vBS2HkScaleSC_m128_f32_2_HUDActiveEffectsModel = fBS2HkScaleSC_HUDActiveEffectsModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDActiveEffectsModel

// @f4 0x142a78280  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_HUDActiveEffectsModel;
extern float vHk2BSScaleSC_HUDActiveEffectsModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDActiveEffectsModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDActiveEffectsModel;

void init_bhkConvert_vHk2BSScaleSC_HUDActiveEffectsModel()
{
	vHk2BSScaleSC_HUDActiveEffectsModel = fHk2BSScaleSC_HUDActiveEffectsModel;
	vHk2BSScaleSC_m128_f32_1_HUDActiveEffectsModel = fHk2BSScaleSC_HUDActiveEffectsModel;
	vHk2BSScaleSC_m128_f32_2_HUDActiveEffectsModel = fHk2BSScaleSC_HUDActiveEffectsModel;
}

// @f4 0x142bc7ed0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel {
// Exit-time teardown of the global handle table: walks the 0x200000 entries from the last to the first and drops
// each entry's reference on its object; the last reference deletes the object.

class NiRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();

	long m_uiRefCount;  // 08
};

struct HandleRefPtr
{
	~HandleRefPtr()
	{
		NiRefObject* released = object;
		if (released && (_InterlockedDecrement(&released->m_uiRefCount) & 0x3FF) == 0)
			released->DeleteThis();
	}

	NiRefObject* object;  // 00
};

struct HandleEntry
{
	uint32_t handleBits;            // 00
	uint32_t unk04;                 // 04
	HandleRefPtr pointer;  // 08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel()
{
	HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + 0x200000;
	for (int32_t count = 0x1FFFFF; count >= 0; --count) {
		--entry;
		entry->~HandleEntry();
	}
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDActiveEffectsModel

// @f4 0x142bc7f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDActiveEffectsModel

// @f4 0x142bc7f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDActiveEffectsModel

// @f4 0x142bc7f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDActiveEffectsModel

// @f4 0x142bc7f60
namespace ns_atexit_nsHUDActiveEffects_uHUDActiveEffectWidget {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "uHUDActiveEffectWidget:Interface" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *nsHUDActiveEffects_uHUDActiveEffectWidget;

void SettingDestructor_uHUDActiveEffectWidget_Interface()
{
    nsHUDActiveEffects_uHUDActiveEffectWidget = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&nsHUDActiveEffects_uHUDActiveEffectWidget);

    Setting_dtor(&nsHUDActiveEffects_uHUDActiveEffectWidget);
}
}   // namespace ns_atexit_nsHUDActiveEffects_uHUDActiveEffectWidget
