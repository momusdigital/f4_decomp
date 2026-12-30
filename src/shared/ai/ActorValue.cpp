// Functions of shared/ai/ActorValue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <string.h>
#include <functional>
#include <vector>
#include <xmemory>
#include <memory>
#include "shared/CopyableBlock.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefStub.h"
#include "BSTSingletonImplicit.h"
#include "TESForm.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "ActorValue.h"
#include "enums/BSContainer.h"

// @f4 0x14069af40  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ActorValue_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14069af60  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool ActorValue_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::ActorValue_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14069afa0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ActorValue_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14069afb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorValue_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_3917b636_operator_call

// @f4 0x14069b000  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValue_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool ActorValue_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorValue_lambda_4b841932_operator_call

// @f4 0x14069b050  shared/ai/ActorValue.cpp:402
namespace ns_ActorValue_ctor {
// The constructed object: two engine arrays, five pointers, then the arrays'
// helpers are initialised.  src: reasoned name
struct ActorValue {
    char pad00[0x420];
    BSTArrayHeapAllocator firstAllocator;   // +0x420
    BSTArrayBase firstBase;                 // +0x430
    BSTArrayHeapAllocator secondAllocator;  // +0x438
    BSTArrayBase secondBase;                // +0x448
    void* field450;                         // +0x450
    void* field458;                         // +0x458
    void* field460;                         // +0x460
    void* field468;                         // +0x468
    void* field470;                         // +0x470
};

// The per-thread flag at TLS offset 0x9C0.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

// Initialises one allocator.  src: BSTArray
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// Initialises one element count.  src: BSTArray
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

// Finishes the construction.  src: reasoned name
extern "C" void ActorValue_RegisterActorValues(ActorValue* self);

// Builds the object with two empty arrays and five null pointers.
// src: reasoned name
ActorValue* ActorValue_ctor(ActorValue* self)
{
    BSTArrayHeapAllocator_ctor(&self->firstAllocator);
    BSTArrayBase_ctor(&self->firstBase);
    BSTArrayHeapAllocator_ctor(&self->secondAllocator);
    BSTArrayBase_ctor(&self->secondBase);

    uint32_t saved = etMemContextS;
    etMemContextS = 0x65;

    self->field450 = NULL;
    self->field458 = NULL;
    self->field460 = NULL;
    self->field468 = NULL;
    self->field470 = NULL;

    ActorValue_RegisterActorValues(self);

    etMemContextS = saved;
    return self;
}
}   // namespace ns_ActorValue_ctor

// @f4 0x14069b1b0  shared/ai/ActorValue.cpp:862

struct Form {
    uint8_t pad[0x16c];
    uint32_t flags;

    bool IsDisabled() const { return (flags >> 1) & 1; }
};

struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
uint32_t TESDataHandler_GetSizeOfFormList(Manager* mgr, uint8_t type);
Form* TESDataHandler_GetFormOfTypeAtIndex(Manager* mgr, uint8_t type, uint32_t index);
void TESForm_InitItem(Form* form);

void ActorValue::InitializeActorValues()
{
    uint32_t count = TESDataHandler_GetSizeOfFormList(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62);
    for (uint32_t i = 0; i < count; ++i) {
        Form* form = TESDataHandler_GetFormOfTypeAtIndex(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0x62, i);
        if (form && !form->IsDisabled())
            TESForm_InitItem(form);
    }
}


// @f4 0x14069b220  shared/ai/ActorValue.cpp:877

// ActorValue_AddHardcodedActorValuesToDataHandler
struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Item;

struct ItemArray {
    Item** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

struct Registry {
    char pad[0x420];
    ItemArray items;      // 0x420
};

Registry* BSTSingletonImplicit_ActorValue_QInstance();
void TESDataHandler_AddFormToDataHandler(Manager* manager, Item* item);

void ActorValue::AddHardcodedActorValuesToDataHandler()
{
    ItemArray& items = BSTSingletonImplicit_ActorValue_QInstance()->items;
    Item** it = items.begin();
    Item** last = items.end();
    for (; it != last; ++it)
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *it);
}


// @f4 0x14069b280  shared/ai/ActorValue.cpp:316
namespace ns_ActorValue_FromFullCacheIndex {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int iOldActorValue;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int uiEnumCount;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, iOldActorValue, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached value, or null.
const ActorValueInfo* GetInfoOfCachedValue(unsigned int auiIndex)
{
    return FindActorValueInfo(CACHED_VALUE, auiIndex);
}
}   // namespace ns_ActorValue_FromFullCacheIndex

// @f4 0x14069b310  shared/ai/ActorValue.cpp:324
namespace ns_ActorValue_FromPermanentCacheIndex {
namespace BSContainer
{
enum ForEachResult
{
    kForEachStop = 0,
    kForEachContinue = 1
};
}

template <class T>
class InfoArray
{
public:
    T* begin() { return size == 0 ? 0 : data; }
    T* end() { return size == 0 ? 0 : data + size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor)
    {
        for (T* item = begin(), * const last = end(); item != last; ++item) {
            if (functor(*item) == BSContainer::kForEachStop)
                return BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    }

    T* data;
    uint64_t capacity;
    unsigned int size;   // 0x10
};

enum CACHED_VALUE_KIND
{
    CACHED_VALUE = 0x10,
    CACHED_PERMANENT_VALUE = 0x20
};

class ActorValueInfo
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160;
    unsigned int iOldActorValue;
    unsigned int flags;   // 0x16c
    bool IsUnused() const { return ((flags >> 1) & 1) != 0; }
    unsigned int GetIndex(CACHED_VALUE_KIND kind) const { return kind == CACHED_VALUE ? cachedIndex : cachedPermanentIndex; }
    uint64_t unk170;
    unsigned int uiEnumCount;
    unsigned int cachedIndex;   // 0x17c
    unsigned int cachedPermanentIndex;   // 0x180
};

class TESDataHandler
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, iOldActorValue, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8;
    uint64_t unk2C0, unk2C8, unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3A0, unk3A8, unk3B0, unk3B8;
    uint64_t unk3C0, unk3C8, unk3D0, unk3D8, unk3E0, unk3E8, unk3F0, unk3F8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4A0, unk4A8, unk4B0, unk4B8;
    uint64_t unk4C0, unk4C8, unk4D0, unk4D8, unk4E0, unk4E8, unk4F0, unk4F8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5A0, unk5A8, unk5B0, unk5B8;
    uint64_t unk5C0, unk5C8, unk5D0, unk5D8, unk5E0, unk5E8, unk5F0, unk5F8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6A0, unk6A8, unk6B0, unk6B8;
    uint64_t unk6C0, unk6C8, unk6D0, unk6D8, unk6E0, unk6E8, unk6F0, unk6F8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7A0, unk7A8, unk7B0, unk7B8;
    uint64_t unk7C0, unk7C8, unk7D0, unk7D8, unk7E0, unk7E8, unk7F0, unk7F8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8A0, unk8A8, unk8B0, unk8B8;
    uint64_t unk8C0, unk8C8, unk8D0, unk8D8, unk8E0, unk8E8, unk8F0, unk8F8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988, unk990;
    InfoArray<ActorValueInfo*> actorValues;   // 0x998
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // the data handler

// Looks through all actor values for the one with the given place in the list of cached values.
inline const ActorValueInfo* FindActorValueInfo(CACHED_VALUE_KIND kind, unsigned int index)
{
    const ActorValueInfo* found = 0;
    auto checkInfo = [&index, &kind, &found](const ActorValueInfo* info) -> BSContainer::ForEachResult {
        if (info && !info->IsUnused()) {
            if (info->GetIndex(kind) == index)
                found = info;
            return found == 0 ? BSContainer::kForEachContinue : BSContainer::kForEachStop;
        }
        return BSContainer::kForEachContinue;
    };
    auto visit = [&checkInfo](const ActorValueInfo* info) -> BSContainer::ForEachResult { return checkInfo(info); };
    BSTSingletonSDMBase_pinstanceS_TESDataHandler->actorValues.ForEach(visit);
    return found;
}

// src: reasoned name (CachedValues::SaveGame uses it to turn a place in its list into the actor value)
// Returns the actor value that belongs to a cached permanent value, or null.
const ActorValueInfo* GetInfoOfCachedPermanentValue(unsigned int auiIndex)
{
    return FindActorValueInfo(CACHED_PERMANENT_VALUE, auiIndex);
}
}   // namespace ns_ActorValue_FromPermanentCacheIndex

// @f4 0x14069b3a0  shared/ai/ActorValue.cpp:333
namespace ns_ActorValue_RemapActorValueIndex {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS


// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    template <class F>
    static void ForEachActorValue(const F& arFunctor, AVType aeType);
    static const ActorValueInfo* RemapActorValueIndex(int aiOldActorValue);

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 (ActorValue::ForEachActorValue)
template <class F>
void ActorValue::ForEachActorValue(const F& arFunctor, AVType aeType)
{
    if (aeType == AVT_SPECIAL)
    {
        const ActorValueVisitor<F> kVisitor = { arFunctor };
        QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<F> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}

// The lambda in ActorValue.cpp: keeps the actor value that had the old index.
class RemapActorValueFunctor
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == iOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const ActorValueInfo*& rpResult;
    int iOldActorValue;
};

// The actor value that had an old (pre-1.0 save) index.
// src: PC_PDB_2019 0x14069b3a0
const ActorValueInfo* ActorValue::RemapActorValueIndex(int aiOldActorValue)
{
    const ActorValueInfo* presult = 0;
    if (aiOldActorValue >= 0)
    {
        const RemapActorValueFunctor func = { presult, aiOldActorValue };
        ForEachActorValue(func, AVT_ALL);
    }
    return presult;
}
}   // namespace ns_ActorValue_RemapActorValueIndex

// @f4 0x14069b440  shared/ai/ActorValue.cpp:856
namespace ns_ActorValue_GetAVTypeCount {
// src: reasoned name
struct Settings {
    char unknown000[0x450];
    uint32_t values[1];
};

Settings* BSTSingletonImplicit_ActorValue_QInstance();

// The current settings' value at the index.
uint32_t ActorValue_GetAVTypeCount(uint32_t aeType)
{
    return BSTSingletonImplicit_ActorValue_QInstance()->values[aeType];
}
}   // namespace ns_ActorValue_GetAVTypeCount

// @f4 0x14069b460  shared/ai/ActorValue.cpp:544
namespace ns_ActorValue_RegisterActorValues {
struct Actor;
struct ActorValueOwner;
struct ActorValueInfo;
struct CallbackStorage;

typedef void (*ChangeCallback)(Actor*, const ActorValueInfo&, float, float, Actor*);
typedef float (*DerivationCallback)(const ActorValueOwner*, const ActorValueInfo&);

struct CallbackDispatch {
    void* clone;
    void* move;
    void* invoke;
    void* targetType;
    void (*destroy)(CallbackStorage* callable, bool releaseStorage);
};

extern const CallbackDispatch std_Func_impl_vftable_ActorValueOwner;
extern const CallbackDispatch std_Func_impl_vftable_Actor;

struct CallbackStorage {
    const CallbackDispatch* dispatch;
    union {
        DerivationCallback derive;
        ChangeCallback change;
    };
    void* externalState;
    CallbackStorage* implementation;

    CallbackStorage* Empty()
    {
        implementation = nullptr;
        return this;
    }

    CallbackStorage* BindDerivation(DerivationCallback callback)
    {
        dispatch = &std_Func_impl_vftable_ActorValueOwner;
        derive = callback;
        implementation = this;
        return this;
    }

    void BindChange(ChangeCallback callback)
    {
        dispatch = &std_Func_impl_vftable_Actor;
        change = callback;
        implementation = this;
    }

    void Destroy()
    {
        if (implementation)
            implementation->dispatch->destroy(implementation, implementation != this);
    }
};

struct ActorValueInfo {
    std::aligned_storage<0x48, 8>::type formComponents;
    CallbackStorage modified;
    const char* editorId;
    uint64_t editorIdState;
    ActorValueInfo* dependentValues[15];
    CallbackStorage derivation;
    const char* enumNames[10];
    const char* abbreviation;
    int32_t legacyId;
    uint32_t flags;
    uint32_t category;
    uint32_t dependentCount;
    uint32_t enumCount;

    void AddEnumName(const char* name)
    {
        if (enumCount + 1 < 10) {
            enumNames[enumCount] = name;
            ++enumCount;
        }
    }
};

struct ActorValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum class ActorValueKind : uint32_t {
    DerivedAttribute = 0,
    Attribute = 1,
    Skill = 2,
    AiAttribute = 3,
    Resistance = 4,
    Condition = 5,
    Charge = 6,
    Integer = 7,
    Variable = 8,
    Resource = 9
};

struct ActorValue {
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
    ActorValueInfo* pWATER_BREATHING;
    ActorValueInfo* pWATER_WALKING;
    ActorValueInfo* pWEAPON_SPEED_MULT;
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;
    ActorValueInfo* pRESTORE_HEALTH_RATE;
    ActorValueInfo* pRESTORE_AP_RATE;
    ActorValueInfo* pAP_RATE_MULT;
    ActorValueInfo* pRESTORE_RADS_RATE;
    ActorValueInfo* pRADS_RATE_MULT;
    ActorValueInfo* pRESTORE_FATIGUE_RATE;
    ActorValueInfo* pFATIGUE_RATE_MULT;
    ActorValueInfo* pCONDITION_RATE_MULT;
    ActorValueInfo* pFIRE_RESISTANCE;
    ActorValueInfo* pELECTRICAL_RESISTANCE;
    ActorValueInfo* pFROST_RESISTANCE;
    ActorValueInfo* pMAGIC_RESISTANCE;
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;
    ActorValueInfo* pENERGY;
    ActorValueInfo* pENERGY_RESISTANCE;
    ActorValueInfo* pPARALYSIS;
    ActorValueInfo* pATTACK_CONDITION_ALT1;
    ActorValueInfo* pATTACK_CONDITION_ALT2;
    ActorValueInfo* pATTACK_CONDITION_ALT3;
    ActorValueInfo* pPOWER_GENERATED;
    ActorValueInfo* pPOWER_RADIATION;
    ActorValueInfo* pPOWER_REQUIRED;
    ActorValueInfo* pRESOURCE_FOOD;
    ActorValueInfo* pRESOURCE_WATER;
    ActorValueInfo* pRESOURCE_SAFETY;
    ActorValueInfo* pRESOURCE_BED;
    ActorValueInfo* pRESOURCE_HAPPINESS;
    ActorValueInfo* pRESOURCE_ARTILLERY;
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;
    ActorValueInfo* pWORKSHOP_ANYTHING_IS_GROUND;
    ActorValueInfo* pWORKSHOP_MAX_TRIANGLES;
    ActorValueInfo* pWORKSHOP_MAX_DRAWS;
    ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;
    ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;
    ActorValueInfo* pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    ActorValueInfo* pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;
    ActorValueInfo* pWORKSHOP_POWER_CONNECTION;
    ActorValueInfo* pLOGIC_OPERATION;
    ActorValueInfo* pLOGIC_OUTPUT;
    ActorValueInfo* pIGNORE_PLAYER_WHILE_FRENZIED;
    ActorValueArray kHardcodedActorValuesA;
    void RegisterActorValues();
};

struct ConditionCallbackVisitor {};

extern bool bActorValuesRegistered;
extern const char* const cAggressionValues[];
extern const char* const cConfidenceValues[];
extern const char* const cMoralityValues[];
extern const char* const cAssistanceValues[];
extern const char* const cLogicOperationValues[];
float AiFormulas_AVDeriveFatigueAPMax(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveRadHealthMax(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveHealth(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveActionPoints(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveCarryWeight(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveMeleeDamage(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveUnarmedDamage(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveVoiceRate(const ActorValueOwner* owner, const ActorValueInfo& value);
float Actor_GetBaseDamageResistance(const ActorValueOwner* owner, const ActorValueInfo& value);
float AiFormulas_AVDeriveBowSpeedBonus(const ActorValueOwner* owner, const ActorValueInfo& value);
void Actor_APModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_FatigueModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ItemChargeModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_StaminaModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_WardPowerModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_RadsModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ExperienceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_InvisibilityModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ConfidenceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_DamageResistanceModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_TelekinesisModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_CombatHealthRegenMultModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_ParalysisModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_WeapReloadSpeedModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_DragonSoulsModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_BlockFlyingModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void PowerArmor_BatteryModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_CarryWeightModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_SpeedMultModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);
void Actor_HealthModifiedCallback(Actor* actor, const ActorValueInfo& value, float previous, float delta, Actor* source);

ActorValueInfo* ActorValue_RegisterActorValue(ActorValue* values, int32_t legacyId, const char* name, ActorValueKind kind,
                             uint32_t sortIndex, uint32_t flags, CallbackStorage* derive, uint32_t dependentCount, ...);
CallbackStorage* std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(CallbackStorage* storage, ChangeCallback callback);
void std_function_operator_assign_Actor(CallbackStorage* current, CallbackStorage* incoming);
void ActorValueInfo_SetModifiedCallback(ActorValueInfo* value, CallbackStorage* callback);
void BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(ActorValueArray* values, ConditionCallbackVisitor* visitor);

inline void LoadEnumNames(ActorValueInfo*& value, const char* const* names)
{
    for (uint32_t index = 0; names[index]; ++index)
        value->AddEnumName(names[index]);
}

inline void SetInlineCallback(ActorValueInfo* value, CallbackStorage& storage, ChangeCallback callback)
{
    storage.BindChange(callback);
    std_function_operator_assign_Actor(&value->modified, &storage);
    storage.Destroy();
}

void ActorValue::RegisterActorValues()
{
    if (bActorValuesRegistered)
        return;

    bActorValuesRegistered = true;
    const uint32_t Unsorted = 99;
    CallbackStorage scratch;
    pAGGRESSION = ActorValue_RegisterActorValue(this, 0, "Aggression", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(pAGGRESSION, cAggressionValues);
    pCONFIDENCE = ActorValue_RegisterActorValue(this, 1, "Confidence", ActorValueKind::AiAttribute, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(pCONFIDENCE, cConfidenceValues);
    pENERGY = ActorValue_RegisterActorValue(this, 2, "Energy", ActorValueKind::AiAttribute, Unsorted,
        0x0, scratch.Empty(), 0);
    pMORALITY = ActorValue_RegisterActorValue(this, 3, "Morality", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(pMORALITY, cMoralityValues);
    pASSISTANCE = ActorValue_RegisterActorValue(this, 5, "Assistance", ActorValueKind::AiAttribute, Unsorted,
        0x1c, scratch.Empty(), 0);
    LoadEnumNames(pASSISTANCE, cAssistanceValues);
    pFATIGUE_AP_MAX = ActorValue_RegisterActorValue(this, 148, "FatigueAPMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveFatigueAPMax), 0);
    pRAD_HEALTH_MAX = ActorValue_RegisterActorValue(this, 50, "RadHealthMax", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveRadHealthMax), 0);
    pHEALTH = ActorValue_RegisterActorValue(this, 24, "Health", ActorValueKind::DerivedAttribute, 7,
        0x8018030, scratch.BindDerivation(AiFormulas_AVDeriveHealth), 1, pRAD_HEALTH_MAX);
    pACTION_POINTS = ActorValue_RegisterActorValue(this, 25, "ActionPoints", ActorValueKind::DerivedAttribute, Unsorted,
        0xa018030, scratch.BindDerivation(AiFormulas_AVDeriveActionPoints), 1, pFATIGUE_AP_MAX);
    pSTAMINA = ActorValue_RegisterActorValue(this, 26, "UnusedStamina", ActorValueKind::DerivedAttribute, Unsorted,
        0x2, scratch.Empty(), 0);
    pRESTORE_HEALTH_RATE = ActorValue_RegisterActorValue(this, 27, "HealRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    pRESTORE_AP_RATE = ActorValue_RegisterActorValue(this, 28, "ActionPointsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    pRESTORE_CONDITION_RATE = ActorValue_RegisterActorValue(this, 29, "ConditionRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    pRESTORE_RADS_RATE = ActorValue_RegisterActorValue(this, 31, "RadsRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    pRESTORE_FATIGUE_RATE = ActorValue_RegisterActorValue(this, 149, "FatigueRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.Empty(), 0);
    pSPEED_MULT = ActorValue_RegisterActorValue(this, 30, "SpeedMult", ActorValueKind::DerivedAttribute, Unsorted,
        0x10, scratch.Empty(), 0);
    pCARRY_WEIGHT = ActorValue_RegisterActorValue(this, 32, "CarryWeight", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(AiFormulas_AVDeriveCarryWeight), 0);
    pCRITICAL_CHANCE = ActorValue_RegisterActorValue(this, 33, "CritChance", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    pMELEE_DAMAGE = ActorValue_RegisterActorValue(this, 34, "MeleeDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveMeleeDamage), 0);
    pUNARMED_DAMAGE = ActorValue_RegisterActorValue(this, 35, "UnarmedDamage", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveUnarmedDamage), 0);
    pMASS = ActorValue_RegisterActorValue(this, 36, "Mass", ActorValueKind::DerivedAttribute, Unsorted,
        0x8000, scratch.Empty(), 0);
    pFATIGUE = ActorValue_RegisterActorValue(this, 147, "Fatigue", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, pFATIGUE_AP_MAX);
    pRADS = ActorValue_RegisterActorValue(this, 37, "Rads", ActorValueKind::DerivedAttribute, Unsorted,
        0x4000030, scratch.Empty(), 1, pRAD_HEALTH_MAX);
    ActorValue_RegisterActorValue(this, 38, "VoiceRate", ActorValueKind::DerivedAttribute, Unsorted,
        0x8010, scratch.BindDerivation(AiFormulas_AVDeriveVoiceRate), 0);
    pSTRENGTH = ActorValue_RegisterActorValue(this, 6, "Strength", ActorValueKind::Attribute, 0,
        0x2100040, scratch.Empty(), 3, pCARRY_WEIGHT, pMELEE_DAMAGE, pUNARMED_DAMAGE);
    pPERCEPTION = ActorValue_RegisterActorValue(this, 7, "Perception", ActorValueKind::Attribute, 1,
        0x2100040, scratch.Empty(), 0);
    pENDURANCE = ActorValue_RegisterActorValue(this, 8, "Endurance", ActorValueKind::Attribute, 2,
        0x2100040, scratch.Empty(), 2, pHEALTH, pRAD_HEALTH_MAX);
    pCHARISMA = ActorValue_RegisterActorValue(this, 9, "Charisma", ActorValueKind::Attribute, 3,
        0x2100040, scratch.Empty(), 0);
    pINTELLIGENCE = ActorValue_RegisterActorValue(this, 10, "Intelligence", ActorValueKind::Attribute, 4,
        0x2100040, scratch.Empty(), 0);
    pAGILITY = ActorValue_RegisterActorValue(this, 11, "Agility", ActorValueKind::Attribute, 5,
        0x2100040, scratch.Empty(), 2, pACTION_POINTS, pFATIGUE_AP_MAX);
    pLUCK = ActorValue_RegisterActorValue(this, 12, "Luck", ActorValueKind::Attribute, 6,
        0x2100040, scratch.Empty(), 0);
    pDAMAGE_RESISTANCE = ActorValue_RegisterActorValue(this, 39, "DamageResist", ActorValueKind::Resistance, 9,
        0x8000, scratch.BindDerivation(Actor_GetBaseDamageResistance), 0);
    pPOISON_RESISTANCE = ActorValue_RegisterActorValue(this, 40, "PoisonResist", ActorValueKind::Resistance, 10,
        0x430, scratch.Empty(), 0);
    pFIRE_RESISTANCE = ActorValue_RegisterActorValue(this, 41, "FireResist", ActorValueKind::Resistance, 11,
        0x430, scratch.Empty(), 0);
    pELECTRICAL_RESISTANCE = ActorValue_RegisterActorValue(this, 42, "ElectricResist", ActorValueKind::Resistance, 12,
        0x430, scratch.Empty(), 0);
    pFROST_RESISTANCE = ActorValue_RegisterActorValue(this, 43, "FrostResist", ActorValueKind::Resistance, 13,
        0x430, scratch.Empty(), 0);
    pMAGIC_RESISTANCE = ActorValue_RegisterActorValue(this, 44, "MagicResist", ActorValueKind::Resistance, Unsorted,
        0x1000430, scratch.Empty(), 0);
    pRAD_INGESTION_RESISTANCE = ActorValue_RegisterActorValue(this, 45, "RadResistIngestion", ActorValueKind::Resistance, 14,
        0x430, scratch.Empty(), 0);
    pRAD_EXPOSURE_RESISTANCE = ActorValue_RegisterActorValue(this, 46, "RadResistExposure", ActorValueKind::Resistance, 15,
        0x430, scratch.Empty(), 0);
    pENERGY_RESISTANCE = ActorValue_RegisterActorValue(this, 47, "EnergyResist", ActorValueKind::Resistance, 16,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 186, "One Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 187, "Two Handed Weapons", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 188, "Marksman", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 193, "PickPocket", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    pLOCKPICKING = ActorValue_RegisterActorValue(this, 194, "Lockpicking", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    pSNEAK = ActorValue_RegisterActorValue(this, 195, "Sneak", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 190, "Smithing", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 191, "Heavy Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 192, "Light Armor", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    pBLOCK = ActorValue_RegisterActorValue(this, 189, "Block", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    pALCHEMY = ActorValue_RegisterActorValue(this, 196, "Alchemy", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 197, "Speechcraft", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 198, "Alteration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 199, "Conjuration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 200, "Destruction", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 201, "Illusion", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 202, "Restoration", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 203, "Enchanting", ActorValueKind::Skill, Unsorted,
        0x400002, scratch.Empty(), 0);
    pEXPERIENCE = ActorValue_RegisterActorValue(this, 13, "Experience", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pBLOODY_MESS = ActorValue_RegisterActorValue(this, 49, "BloodyMess", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pPARALYSIS = ActorValue_RegisterActorValue(this, 54, "Paralysis", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    pINVISIBILITY = ActorValue_RegisterActorValue(this, 55, "Invisibility", ActorValueKind::Integer, Unsorted,
        0x410, scratch.Empty(), 0);
    pNIGHT_EYE_BONUS = ActorValue_RegisterActorValue(this, 56, "NightEye", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 57, "DetectLifeRange", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWATER_BREATHING = ActorValue_RegisterActorValue(this, 58, "WaterBreathing", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWATER_WALKING = ActorValue_RegisterActorValue(this, 59, "WaterWalking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pIDLE_CHATTER_TIME_MIN = ActorValue_RegisterActorValue(this, 16, "IdleChatterTimeMin", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pIDLE_CHATTER_TIME_MAX = ActorValue_RegisterActorValue(this, 17, "IdleChatterTimeMax", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pIGNORE_CRIPPLED_LIMBS = ActorValue_RegisterActorValue(this, 60, "IgnoreCrippledLimbs", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pTELEKINESIS = ActorValue_RegisterActorValue(this, 89, "Telekinesis", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 61, "Fame", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 62, "Infamy", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 63, "JumpingBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pWARD_POWER = ActorValue_RegisterActorValue(this, 64, "WardPower", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 68, "WardDeflection", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    pRIGHT_ITEM_CHARGE = ActorValue_RegisterActorValue(this, 65, "RightItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    pLEFT_ITEM_CHARGE = ActorValue_RegisterActorValue(this, 83, "LeftItemCharge", ActorValueKind::Variable, Unsorted,
        0x8000010, scratch.Empty(), 0);
    pARMOR_PERKS = ActorValue_RegisterActorValue(this, 66, "ArmorPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pSHIELD_PERKS = ActorValue_RegisterActorValue(this, 67, "ShieldPerks", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pBOW_SPEED_BONUS = ActorValue_RegisterActorValue(this, 79, "BowSpeedBonus", ActorValueKind::Variable, Unsorted,
        0x8000, scratch.BindDerivation(AiFormulas_AVDeriveBowSpeedBonus), 0);
    pBOW_STAGGER_BONUS = ActorValue_RegisterActorValue(this, 88, "BowStaggerBonus", ActorValueKind::Variable, Unsorted,
        0x420, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 80, "FavorActive", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 81, "FavorsPerDay", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 82, "FavorsPerDayTimer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pABSORB_CHANCE = ActorValue_RegisterActorValue(this, 84, "AbsorbChance", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    pBLINDNESS = ActorValue_RegisterActorValue(this, 85, "Blindness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pDEAFNESS = ActorValue_RegisterActorValue(this, 113, "Deafness", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pWEAPON_SPEED_MULT = ActorValue_RegisterActorValue(this, 86, "WeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    pWEAP_RELOAD_SPEED_MULT = ActorValue_RegisterActorValue(this, 23, "WeapReloadSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    pLEFT_WEAPON_SPEED_MULT = ActorValue_RegisterActorValue(this, 133, "LeftWeaponSpeedMult", ActorValueKind::Variable, Unsorted,
        0x410, scratch.Empty(), 0);
    pSHOUT_RECOVERY_MULT = ActorValue_RegisterActorValue(this, 87, "ShoutRecoveryMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 90, "FavorPointsBonus", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 91, "LastBribedIntimidated", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 92, "LastFlattered", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pMOVEMENT_NOISE_MULT = ActorValue_RegisterActorValue(this, 93, "MovementNoiseMult", ActorValueKind::Variable, Unsorted,
        0x4000800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 94, "BypassVendorStolenCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 95, "BypassVendorKeywordCheck", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pWAITING_FOR_PLAYER = ActorValue_RegisterActorValue(this, 96, "WaitingForPlayer", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pSUSPICIOUS = ActorValue_RegisterActorValue(this, 48, "Suspicious", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 69, "Variable01", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 70, "Variable02", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 71, "Variable03", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 72, "Variable04", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 73, "Variable05", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 74, "Variable06", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 75, "Variable07", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 76, "Variable08", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 77, "Variable09", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 78, "Variable10", ActorValueKind::Variable, Unsorted,
        0x0, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 97, "SkillMagAV01", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 98, "SkillMagAV02", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 99, "SkillMagAV03", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 100, "SkillMagAV04", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 101, "SkillMagAV05", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 102, "SkillMagAV06", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 103, "SkillMagAV07", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 104, "SkillMagAV08", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 105, "SkillMagAV09", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 106, "SkillMagAV10", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 107, "SkillMagAV11", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 108, "SkillMagAV12", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 109, "SkillMagAV13", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 110, "SkillMagAV14", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 111, "SkillMagAV15", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValueInfo* dragonSouls = ActorValue_RegisterActorValue(this, 134, "DragonSouls", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    pCOMBAT_HEALTH_REGEN_MULT = ActorValue_RegisterActorValue(this, 135, "CombatHealthRegenMult", ActorValueKind::Variable, Unsorted,
        0x800410, scratch.Empty(), 0);
    ActorValueInfo* dragonRend = ActorValue_RegisterActorValue(this, 154, "DragonRend", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 136, "FollowerState", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 137, "FollowerDistance", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 138, "FollowerStance", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 139, "FollowerStanceAllowCombatOverride", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pATTACK_DAMAGE_MULT = ActorValue_RegisterActorValue(this, 155, "AttackDamageMult", ActorValueKind::Variable, Unsorted,
        0x810, scratch.Empty(), 0);
    pHEAL_RATE_MULT = ActorValue_RegisterActorValue(this, 156, "HealRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pAP_RATE_MULT = ActorValue_RegisterActorValue(this, 157, "ActionPointsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pCONDITION_RATE_MULT = ActorValue_RegisterActorValue(this, 158, "ConditionRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pFATIGUE_RATE_MULT = ActorValue_RegisterActorValue(this, 150, "FatigueRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pRADS_RATE_MULT = ActorValue_RegisterActorValue(this, 153, "RadsRateMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pAIM_STABILITY = ActorValue_RegisterActorValue(this, 159, "AimStability", ActorValueKind::Variable, Unsorted,
        0x2000, scratch.Empty(), 0);
    pPOWER_ARMOR_BATTERY = ActorValue_RegisterActorValue(this, 160, "PowerArmorBattery", ActorValueKind::Variable, Unsorted,
        0x2000030, scratch.Empty(), 0);
    pREFLECT_DAMAGE = ActorValue_RegisterActorValue(this, 163, "ReflectDamage", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pPOWER_ARMOR_HEAD_CONDITION = ActorValue_RegisterActorValue(this, 51, "PowerArmorHeadCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    pPOWER_ARMOR_TORSO_CONDITION = ActorValue_RegisterActorValue(this, 52, "PowerArmorTorsoCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    pPOWER_ARMOR_LEFT_ARM_CONDITION = ActorValue_RegisterActorValue(this, 53, "PowerArmorLeftArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    pPOWER_ARMOR_RIGHT_ARM_CONDITION = ActorValue_RegisterActorValue(this, 161, "PowerArmorRightArmCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    pPOWER_ARMOR_LEFT_LEG_CONDITION = ActorValue_RegisterActorValue(this, 162, "PowerArmorLeftLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    pPOWER_ARMOR_RIGHT_LEG_CONDITION = ActorValue_RegisterActorValue(this, 204, "PowerArmorRightLegCondition", ActorValueKind::Condition, Unsorted,
        0x1a001000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 164, "CraftingAbilityGeneral", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 165, "CraftingAbilityExplosives", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 166, "CraftingAbilityGuns", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 167, "CraftingAbilityMechanics", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 168, "CraftingAbilityMedicine", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 169, "CraftingAbilityMelee", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 170, "CraftingAbilityScience", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 171, "CraftingAbilitySurvival", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 172, "ComponentUsageMultChemical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 173, "ComponentUsageMultMetallic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 174, "ComponentUsageMultOrganic", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 175, "ComponentUsageMultTechnical", ActorValueKind::Variable, Unsorted,
        0x800, scratch.Empty(), 0);
    pPERCEPTION_CONDITION = ActorValue_RegisterActorValue(this, 176, "PerceptionCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    pENDURANCE_CONDITION = ActorValue_RegisterActorValue(this, 177, "EnduranceCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    pLEFT_ATTACK_CONDITION = ActorValue_RegisterActorValue(this, 178, "LeftAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    pRIGHT_ATTACK_CONDITION = ActorValue_RegisterActorValue(this, 179, "RightAttackCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    pLEFT_MOBILITY_CONDITION = ActorValue_RegisterActorValue(this, 180, "LeftMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    pRIGHT_MOBILITY_CONDITION = ActorValue_RegisterActorValue(this, 181, "RightMobilityCondition", ActorValueKind::Condition, Unsorted,
        0xa009010, scratch.Empty(), 0);
    pROTATION_SPEED_CONDITION = ActorValue_RegisterActorValue(this, 18, "RotationSpeedCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    pBRAIN_CONDITION = ActorValue_RegisterActorValue(this, 182, "BrainCondition", ActorValueKind::Condition, Unsorted,
        0xa009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 183, "AvailableCondition1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 184, "AvailableCondition2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 185, "AvailableCondition3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    pATTACK_CONDITION_ALT1 = ActorValue_RegisterActorValue(this, 14, "AttackConditionAlt1", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    pATTACK_CONDITION_ALT2 = ActorValue_RegisterActorValue(this, 15, "AttackConditionAlt2", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    pATTACK_CONDITION_ALT3 = ActorValue_RegisterActorValue(this, 19, "AttackConditionAlt3", ActorValueKind::Condition, Unsorted,
        0x2009000, scratch.Empty(), 0);
    ActorValue_RegisterActorValue(this, 21, "WorkshopID", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pANIMATION_MULT = ActorValue_RegisterActorValue(this, 22, "AnimationMult", ActorValueKind::Variable, Unsorted,
        0x1010, scratch.Empty(), 0);
    pVANS_PERK = ActorValue_RegisterActorValue(this, 205, "VANSPerk", ActorValueKind::Variable, Unsorted,
        0x10, scratch.Empty(), 0);
    pKARMA = ActorValue_RegisterActorValue(this, 112, "KARMA", ActorValueKind::Variable, Unsorted,
        0x402, scratch.Empty(), 0);
    pPOWER_RADIATION = ActorValue_RegisterActorValue(this, 115, "PowerRadiation", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pPOWER_GENERATED = ActorValue_RegisterActorValue(this, 114, "PowerGenerated", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pPOWER_REQUIRED = ActorValue_RegisterActorValue(this, 116, "PowerRequired", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_FOOD = ActorValue_RegisterActorValue(this, 117, "Food", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_WATER = ActorValue_RegisterActorValue(this, 118, "Water", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_SAFETY = ActorValue_RegisterActorValue(this, 119, "Safety", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_BED = ActorValue_RegisterActorValue(this, 120, "Bed", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_HAPPINESS = ActorValue_RegisterActorValue(this, 121, "Happiness", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pRESOURCE_ARTILLERY = ActorValue_RegisterActorValue(this, 122, "Artillery", ActorValueKind::Resource, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ITEM_OVERLAP = ActorValue_RegisterActorValue(this, 123, "WorkshopItemOverlap", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ITEM_CLAMP_DIRECTION = ActorValue_RegisterActorValue(this, 125, "WorkshopItemClampDirection", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ITEM_Z_OFFSET = ActorValue_RegisterActorValue(this, 126, "WorkshopItemZOffset", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ACTOR_WOUNDED = ActorValue_RegisterActorValue(this, 127, "WorkshopActorWounded", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_PLAYER_OWNED = ActorValue_RegisterActorValue(this, 128, "WorkshopPlayerOwned", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_STACKABLE_ITEM = ActorValue_RegisterActorValue(this, 129, "WorkshopStackableItem", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_SNAP_POINT_RADIUS = ActorValue_RegisterActorValue(this, 130, "WorkshopSnapPointRadius", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ANYTHING_IS_GROUND = ActorValue_RegisterActorValue(this, 131, "WorkshopAnythingIsGround", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_MAX_TRIANGLES = ActorValue_RegisterActorValue(this, 141, "WorkshopMaxTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_MAX_DRAWS = ActorValue_RegisterActorValue(this, 143, "WorkshopMaxDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_CURRENT_TRIANGLES = ActorValue_RegisterActorValue(this, 140, "WorkshopCurrentTriangles", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_CURRENT_DRAWS = ActorValue_RegisterActorValue(this, 142, "WorkshopCurrentDraws", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS = ActorValue_RegisterActorValue(this, 145, "WorkshopIgnoreSimpleIntersections", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_ALLOW_UNSUPPORTED_STACKING = ActorValue_RegisterActorValue(this, 146, "WorkshopAllowUnsupportedStacking", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_SNAP_TRANSMITS_POWER = ActorValue_RegisterActorValue(this, 152, "WorkshopSnapTransmitsPower", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pWORKSHOP_POWER_CONNECTION = ActorValue_RegisterActorValue(this, 20, "WorkshopPowerConnection", ActorValueKind::Variable, Unsorted,
        0x400, scratch.Empty(), 0);
    pLOGIC_OPERATION = ActorValue_RegisterActorValue(this, 124, "LogicOperation", ActorValueKind::Integer, Unsorted,
        0xc, scratch.Empty(), 0);
    LoadEnumNames(pLOGIC_OPERATION, cLogicOperationValues);
    pLOGIC_OUTPUT = ActorValue_RegisterActorValue(this, 151, "LogicOutput", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);
    pIGNORE_PLAYER_WHILE_FRENZIED = ActorValue_RegisterActorValue(this, 132, "IgnorePlayerWhileFrenzied", ActorValueKind::Integer, Unsorted,
        0x400, scratch.Empty(), 0);

    SetInlineCallback(pCARRY_WEIGHT, scratch, Actor_CarryWeightModifiedCallback);
    SetInlineCallback(pSPEED_MULT, scratch, Actor_SpeedMultModifiedCallback);
    SetInlineCallback(pHEALTH, scratch, Actor_HealthModifiedCallback);
    ActorValueInfo_SetModifiedCallback(pACTION_POINTS, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_APModifiedCallback));
    ActorValueInfo_SetModifiedCallback(pFATIGUE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_FatigueModifiedCallback));
    ActorValueInfo_SetModifiedCallback(pLEFT_ITEM_CHARGE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_ItemChargeModifiedCallback));
    ActorValueInfo_SetModifiedCallback(pRIGHT_ITEM_CHARGE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&scratch, Actor_ItemChargeModifiedCallback));
    CallbackStorage unusedStaminaChange;
    ActorValueInfo_SetModifiedCallback(pSTAMINA, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&unusedStaminaChange, Actor_StaminaModifiedCallback));
    CallbackStorage wardPowerChange;
    ActorValueInfo_SetModifiedCallback(pWARD_POWER, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&wardPowerChange, Actor_WardPowerModifiedCallback));
    CallbackStorage radsChange;
    ActorValueInfo_SetModifiedCallback(pRADS, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&radsChange, Actor_RadsModifiedCallback));
    CallbackStorage experienceChange;
    ActorValueInfo_SetModifiedCallback(pEXPERIENCE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&experienceChange, Actor_ExperienceModifiedCallback));
    CallbackStorage invisibilityChange;
    ActorValueInfo_SetModifiedCallback(pINVISIBILITY, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&invisibilityChange, Actor_InvisibilityModifiedCallback));
    CallbackStorage confidenceChange;
    ActorValueInfo_SetModifiedCallback(pCONFIDENCE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&confidenceChange, Actor_ConfidenceModifiedCallback));
    CallbackStorage damageResistChange;
    ActorValueInfo_SetModifiedCallback(pDAMAGE_RESISTANCE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&damageResistChange, Actor_DamageResistanceModifiedCallback));
    CallbackStorage telekinesisChange;
    ActorValueInfo_SetModifiedCallback(pTELEKINESIS, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&telekinesisChange, Actor_TelekinesisModifiedCallback));
    CallbackStorage combatHealthRegenMultChange;
    ActorValueInfo_SetModifiedCallback(pCOMBAT_HEALTH_REGEN_MULT, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&combatHealthRegenMultChange, Actor_CombatHealthRegenMultModifiedCallback));
    CallbackStorage paralysisChange;
    ActorValueInfo_SetModifiedCallback(pPARALYSIS, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&paralysisChange, Actor_ParalysisModifiedCallback));
    CallbackStorage weapReloadSpeedMultChange;
    ActorValueInfo_SetModifiedCallback(pWEAP_RELOAD_SPEED_MULT, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&weapReloadSpeedMultChange, Actor_WeapReloadSpeedModifiedCallback));
    CallbackStorage strengthChange;
    ActorValueInfo_SetModifiedCallback(pSTRENGTH, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&strengthChange, Actor_SPECIALModifiedCallback));
    CallbackStorage perceptionChange;
    ActorValueInfo_SetModifiedCallback(pPERCEPTION, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&perceptionChange, Actor_SPECIALModifiedCallback));
    CallbackStorage enduranceChange;
    ActorValueInfo_SetModifiedCallback(pENDURANCE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&enduranceChange, Actor_SPECIALModifiedCallback));
    CallbackStorage charismaChange;
    ActorValueInfo_SetModifiedCallback(pCHARISMA, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&charismaChange, Actor_SPECIALModifiedCallback));
    CallbackStorage intelligenceChange;
    ActorValueInfo_SetModifiedCallback(pINTELLIGENCE, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&intelligenceChange, Actor_SPECIALModifiedCallback));
    CallbackStorage agilityChange;
    ActorValueInfo_SetModifiedCallback(pAGILITY, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&agilityChange, Actor_SPECIALModifiedCallback));
    CallbackStorage luckChange;
    ActorValueInfo_SetModifiedCallback(pLUCK, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&luckChange, Actor_SPECIALModifiedCallback));
    CallbackStorage dragonSoulsChange;
    ActorValueInfo_SetModifiedCallback(dragonSouls, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&dragonSoulsChange, Actor_DragonSoulsModifiedCallback));
    CallbackStorage dragonRendChange;
    ActorValueInfo_SetModifiedCallback(dragonRend, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&dragonRendChange, Actor_BlockFlyingModifiedCallback));
    CallbackStorage powerArmorBatteryChange;
    ConditionCallbackVisitor conditionVisitor;
    BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(&kHardcodedActorValuesA, &conditionVisitor);
    ActorValueInfo_SetModifiedCallback(pPOWER_ARMOR_BATTERY, std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_ctor(&powerArmorBatteryChange, PowerArmor_BatteryModifiedCallback));
}
}   // namespace ns_ActorValue_RegisterActorValues

// @f4 0x14069efc0  shared/ai/ActorValue.cpp:481
namespace ns_ActorValue_FreeActorValues {
extern uint32_t ActorValue_iFullCacheIndexCounter;
extern uint32_t ActorValue_iPermanentCacheIndexCounter;
extern bool     bActorValuesRegistered;

// A BSTArray: allocator then base.
struct Array
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct ActorValue
{
    void ActorValue_FreeActorValues(); // clear

    uint8_t         unk000[0x420];
    Array array; // 0x420
};

void ActorValue::ActorValue_FreeActorValues()
{
    array.Free();
    ActorValue_iFullCacheIndexCounter = 0;
    ActorValue_iPermanentCacheIndexCounter = 0;
    bActorValuesRegistered = false;
}
}   // namespace ns_ActorValue_FreeActorValues

// @f4 0x14069f010  shared/ai/ActorValue.cpp:892
namespace ns_ActorValue_AddConditionActorValue {
class ActorValueInfo;
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void AddUnique_ActorValueInfo_BSTArrayHeapAllocator(void* self, void* out);

extern "C" void ActorValue_AddConditionActorValue(ActorValueInfo* apInfo)
{
    if (apInfo == nullptr)
        return;
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apInfo) + 0x170) != 5)
        return;
    void* p = BSTSingletonImplicit_ActorValue_QInstance();
    AddUnique_ActorValueInfo_BSTArrayHeapAllocator(reinterpret_cast<uint8_t*>(p) + 0x438, &apInfo);
}
}   // namespace ns_ActorValue_AddConditionActorValue

// @f4 0x14069f4b0  shared/ai/ActorValue.cpp:966
namespace ns_ActorValueInfo_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ActorValueInfo;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct ActorValueInfo
{
    ~ActorValueInfo();
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x7];
    void* m30; // +0x30
    uint8_t pad38[0x10];
    unsigned char m48; // +0x48
    uint8_t pad49[0x17];
    Object4* pModifiedCallback__Impl; // +0x60
    void* cFormEditorID_pString; // +0x68
    uint8_t pad70[0x80];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x6f];
    unsigned char m160; // +0x160
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void* _Delete_this(bool);
};

struct Object4
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void* _Delete_this(bool);
};

struct Object5
{
    uint8_t pad0[0x18];
    Object6* m18; // +0x18
};

struct Object6
{
    virtual void _Copy();
    virtual void _Move();
    virtual void _Do_call();
    virtual void _Target_type();
    virtual void* _Delete_this(bool);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BaseFormComponent_vftable[];
extern unsigned char ActorValueInfo_vftable_TESForm[];
extern unsigned char ActorValueInfo_vftable_TESFullName[];
extern unsigned char ActorValueInfo_vftable_TESDescription[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESForm_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedStringCS_dtor(void*);

// src: PC_PDB_2019 0x14069f4b0
ActorValueInfo::~ActorValueInfo()
{
    this->m0 = ActorValueInfo_vftable_TESForm;
    this->m20 = ActorValueInfo_vftable_TESFullName;
    this->m30 = ActorValueInfo_vftable_TESDescription;
    BSFixedStringCS_dtor(&this->m160);
    Object2* sub = (Object2*)&this->mf0;
    if (sub->m18 != 0)
    {
        sub->m18->_Delete_this((sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if (sub->m18 != 0)
    {
        sub->m18->_Delete_this((sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    void* value9 = this->cFormEditorID_pString;
    if (this->cFormEditorID_pString != 0)
    {
        void* value7 = this->cFormEditorID_pString;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value5 = this->cFormEditorID_pString;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value7 = value5;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value7, 0);
        this->cFormEditorID_pString = 0;
        value9 = value7;
    }
    Object5* value12 = (Object5*)&this->m48;
    if (this->pModifiedCallback__Impl != 0)
    {
        this->pModifiedCallback__Impl->_Delete_this((this->pModifiedCallback__Impl != (void*)&this->m48));
        Object5* sub2 = (Object5*)&this->m48;
        sub2->m18 = 0;
        value12 = sub2;
    }
    if (value12->m18 != 0)
    {
        value12->m18->_Delete_this(((void*)value12->m18 != value12));
        value12->m18 = 0;
    }
    this->m30 = BaseFormComponent_vftable;
    BSFixedStringCS_dtor(&this->m28);
    this->m20 = BaseFormComponent_vftable;
    TESForm_dtor(this);
}
}   // namespace ns_ActorValueInfo_dtor

// @f4 0x14069f5e0  shared/ai/ActorValue.cpp:899
namespace ns_ActorValueInfo_ClearData {
// src: RTTI .?AVActorValueInfo@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorValueInfo {
public:
    virtual void ClearData();  // vtable slot 8
};

// Does nothing in this class.
void ActorValueInfo::ClearData()
{
}
}   // namespace ns_ActorValueInfo_ClearData

// @f4 0x14069f5f0  shared/ai/ActorValue.cpp:976
void ActorValueInfo_AddEnumeration(uint64_t self, uint64_t acName)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x178);
    if (!(static_cast<uint32_t>(static_cast<uint64_t>(value1) + 0x1) >= 10)) {
        *reinterpret_cast<uint64_t*>(self + (static_cast<uint64_t>(value1) * 8) + 0x110) = acName;
        *reinterpret_cast<uint32_t*>(self + 0x178) = (*reinterpret_cast<const uint32_t*>(self + 0x178) + 1);
    }
}

// @f4 0x14069f620  shared/ai/ActorValue.cpp:1096
namespace ns_ActorValueInfo_GetActorValueName {
class TESFullName {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
    virtual void GetFullNameLength();
    virtual const char* GetName();
};

class ActorValueInfo {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void v06();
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
    virtual void v32();
    virtual void v33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetDefaultName();

    const char* ActorValueInfo_GetActorValueName();

    uint8_t unk08[0x18];
    TESFullName name;
};

// Returns the custom name when set, else the default name.
const char* ActorValueInfo::ActorValueInfo_GetActorValueName() {
    if (name.GetName() && strlen(name.GetName()) != 0) {
        return name.GetName();
    }
    return GetDefaultName();
}
}   // namespace ns_ActorValueInfo_GetActorValueName

// @f4 0x14069f720  shared/ai/ActorValue.cpp:353
struct ActorFlags
{
    uint8_t unk000[0x16C];
    uint32_t flags16C;
    uint8_t unk170[0x184 - 0x170];
    uint32_t value184;
};

bool ActorValueInfo_HasImplicitBaseValue(ActorFlags* actor, float* out)
{
    *out = 0.0f;

    uint32_t flags = actor->flags16C;

    if ((uint8_t)(flags >> 10) & 1)
    {
        *out = 0.0f;
        return true;
    }
    if ((uint8_t)(flags >> 11) & 1)
    {
        *out = 1.0f;
        return true;
    }
    if ((uint8_t)(flags >> 12) & 1)
    {
        *out = 100.0f;
        return true;
    }
    if ((uint8_t)(flags >> 13) & 1)
    {
        *(uint32_t*)out = actor->value184;
        return true;
    }
    return false;
}

// @f4 0x14069f790  shared/ai/ActorValue.cpp:387
class CallbackQueryArgument;
class CallbackQueryContext;

// src: reasoned name from evaluating the optional callback and writing its float result.
bool EvaluateOptionalQueryCallback(CallbackQueryContext* context, CallbackQueryArgument* argument, float* output)
{
    bool evaluated = false;
    *output = 0.0f;
    const void* const* target = reinterpret_cast<void* const*>(
        reinterpret_cast<const unsigned char*>(context) + 0x108);
    if (*target) {
        typedef std::function<float(CallbackQueryArgument*, CallbackQueryContext&)> Callback;
        const Callback& callback = *reinterpret_cast<const Callback*>(
            reinterpret_cast<const unsigned char*>(context) + 0xf0);
        *output = callback(argument, *context);
        evaluated = true;
    }
    return evaluated;
}

// @f4 0x14069f7f0  shared/ai/ActorValue.cpp:1103
namespace ns_ActorValueInfo_QAbbreviation {
struct ActorValueInfo;

struct ActorValueInfo
{
    uint8_t pad0[0x160];
    unsigned char m8; // +0x8
    void QAbbreviation();
};

void BGSLocalizedString_QString(void*);

void ActorValueInfo::QAbbreviation()
{
    BGSLocalizedString_QString(&m8);
}
}   // namespace ns_ActorValueInfo_QAbbreviation

// @f4 0x14069f810  shared/ai/ActorValue.cpp:985
namespace ns_ActorValueInfo_Load {
// src: RTTI (ActorValueInfo, TESTexture). Loads an actor value record from
// the plugin file: reads every chunk, then fixes old editor IDs.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};

class AVFormPart
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};


class TESDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};


class ActorValueInfo : public AVFormPart, public TESFullName, public TESDescription
{
public:
    bool Load(TESFile* file);

    uint64_t unk50[34];
    uint8_t  unk160[0x0c];       // +0x160
    uint32_t flags;              // +0x16c
    uint32_t eAVType;             // +0x170
    uint32_t unk174[4];
    float    defaultValue;       // +0x184
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(ActorValueInfo* form, TESFile* file);
void    TESForm_SetInitialized(ActorValueInfo* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESDescription_LoadDescriptionData(TESDescription* description, TESFile* file);
void    TESForm_LoadVMData(ActorValueInfo* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void    BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    TESTexture_LoadTextureChunk(TESTexture* texture, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    TESForm_LoadSoundTagComponent(ActorValueInfo* form, TESFile* file);
int     FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
extern "C" const char str_AV[];
extern "C" const char str_s[];

bool ActorValueInfo::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x62)
        return false;
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        {
            switch (chunk) {
            case 'CSED':
                TESDescription_LoadDescriptionData(this, apFile);
                break;
            case '1MAN':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData_uint(apFile, &value, 4);
                    eAVType = value;
                }
                break;
            case '0MAN':
                TESFile_GetChunkData_uint(apFile, &defaultValue, 4);
                if (apFile->version < 0x51) {
                    uint32_t f = flags;
                    if ((bool)((f >> 10) & 1))
                        defaultValue = 0.0f;
                    else if ((bool)((f >> 11) & 1))
                        defaultValue = 1.0f;
                    else if ((bool)((f >> 12) & 1))
                        defaultValue = 100.0f;
                }
                break;
            case 'DAMV':
                TESForm_LoadVMData(this, apFile);
                break;
            case 'LFVA':
                {
                    uint32_t value = 0;
                    TESFile_GetChunkData_uint(apFile, &value, 4);
                    if (!(bool)((flags >> 31) & 1))
                        flags = value;
                }
                break;
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    AutoScrapBuffer buffer;
                    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                    char* buf = buffer.pPtr;
                    TESFile_GetChunkData_uint(apFile, buf, apFile->chunkSize);
                    SetFormEditorID(buf);
                    MemoryManager_AutoScrapBuffer_dtor(&buffer);
                    context.Restore();
                }
                break;
            case 'DNBO':
                LoadBounds(apFile);
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        BGSMod_Template_Items_Load(objectTemplate, apFile);
                }
                break;
            case 'MANA':
                BGSLocalizedString_LoadChunk(unk160, apFile);
                break;
            case 'LLUF':
                TESFullName_LoadFullNameChunk(this, apFile);
                break;
            case 'NOCI':
                TESTexture_LoadTextureChunk(dynamic_cast<TESTexture*>(this), apFile);
                break;
            case 'NRTP':
                LoadPattern(apFile);
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, apFile);
                break;
            }
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    if (apFile->version < 0x4f && !_strnicmp(GetFormEditorID(), str_AV, 2)) {
        char buf[0x104];
        FormatTextBuffer(buf, 0x104, str_s, GetFormEditorID() + 2);
        SetFormEditorID(buf);
    }
    return true;
}
}   // namespace ns_ActorValueInfo_Load

// @f4 0x14069fd40  shared/ai/ActorValue.cpp:1086
namespace ns_ActorValueInfo_CallModifiedCallback {
class Actor;
struct ActorValueInfo;
typedef std::function<void(void*, ActorValueInfo&, float, float, void*)> Callback;

struct ActorValueInfo {
    void ActorValueInfo_CallModifiedCallback(Actor* a, float b, float c, Actor* d);

    uint8_t unk00[0x48];
    Callback callback;
};

// Invokes the callback when set.
void ActorValueInfo::ActorValueInfo_CallModifiedCallback(Actor* apActor, float afOriginalValue, float afDelta, Actor* apActorSource) {
    if (callback) {
        callback(apActor, *this, afOriginalValue, afDelta, apActorSource);
    }
}
}   // namespace ns_ActorValueInfo_CallModifiedCallback

// @f4 0x14069ff90  shared/ai/ActorValue.cpp:846
namespace ns_ActorValue_lambda_c07e0742_helper_func_cdecl {
extern "C" void std_function_operator_assign_Actor(void* self, void* result);
extern "C" void Actor_ConditionModifiedCallback();
extern "C" char std_Func_impl_vftable_Actor;

struct ActorValueInfo {
    uint8_t unk00[0x48];
    uint8_t callable[0x128];
    uint32_t eAVType;
};

extern "C" int ActorValue_lambda_c07e0742_helper_func_cdecl(ActorValueInfo* apInfo)
{
    if (apInfo != nullptr && apInfo->eAVType == 5) {
        struct {
            void* vtable;
            void (*fn)();
            void* pad;
            void* bound;
        } obj;
        obj.vtable = &std_Func_impl_vftable_Actor;
        obj.fn = Actor_ConditionModifiedCallback;
        obj.bound = &obj;
        std_function_operator_assign_Actor(apInfo->unk00 + 0x48, &obj);
        if (obj.bound != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj.bound);
            char dl = (obj.bound != &obj);
            reinterpret_cast<void(*)(void*, bool)>(vtbl[4])(obj.bound, dl != 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ActorValue_lambda_c07e0742_helper_func_cdecl

// @f4 0x1406a0010  shared/ai/ActorValue.cpp:879
namespace ns_ActorValue_lambda_a71f1a11_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(void*);

int ActorValue_lambda_a71f1a11_operator_call()
{
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    return BSContainer::Continue;
}
}   // namespace ns_ActorValue_lambda_a71f1a11_operator_call

// @f4 0x1406a0030  shared/ai/ActorValue.cpp:883
namespace ns_ActorValue_lambda_a71f1a11_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(void*, void*);

int ActorValue_lambda_a71f1a11_helper_func_cdecl(void* apInfo)
{
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apInfo);
    return BSContainer::Continue;
}
}   // namespace ns_ActorValue_lambda_a71f1a11_helper_func_cdecl

// @f4 0x1406a0080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorValue_lambda_fca0a2ee_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_fca0a2ee_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_fca0a2ee_operator_call

// @f4 0x1406a0100  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorValue_lambda_edf36e9d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool ActorValue_lambda_edf36e9d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_ActorValue_lambda_edf36e9d_operator_call

// @f4 0x1406a0190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValue_lambda_864dc756_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ActorValue_lambda_864dc756_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorValue_lambda_864dc756_operator_call

// @f4 0x1406a01b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValue_lambda_864dc756_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool ActorValue_lambda_864dc756_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorValue_lambda_864dc756_helper_func_cdecl

// @f4 0x1406a0200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValue_lambda_161c2771_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool ActorValue_lambda_161c2771_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_ActorValue_lambda_161c2771_operator_call

// @f4 0x1406a0250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorValue_lambda_161c2771_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorValue_lambda_161c2771_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorValue_lambda_161c2771_helper_func_cdecl

// @f4 0x1406a0420  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue {
extern const void* const std_Func_impl_vftable_ActorValueOwner[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0(uintptr_t* fields, const uintptr_t* _Val) {
    fields[0] = reinterpret_cast<uintptr_t>(std_Func_impl_vftable_ActorValueOwner);
    fields[1] = _Val[0];
    return fields;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue

// @f4 0x1406a0440  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue(Object* apThis, Source* _Val)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = _Val->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue

// @f4 0x1406a0460  VC/xrefwrap:317
namespace ns_std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor {
struct Object
{
    Object& std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor(const Object& _Val)
{
    value = _Val.value;
    return *this;
}
}   // namespace ns_std_Callable_base_float_cdecl_ActorValueOwner_ActorValueInfo_0_ctor

// @f4 0x1406a0470  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_2 {
extern const void* const std_Func_impl_vftable_ActorValueOwner[];

// src: REASONED sets the dispatch table identified by RTTI and initializes the supplied value.
uintptr_t* InitializeActorValueInfoCallableFromValueAt0(uintptr_t* fields, const uintptr_t* _Val) {
    fields[0] = reinterpret_cast<uintptr_t>(std_Func_impl_vftable_ActorValueOwner);
    fields[1] = _Val[0];
    return fields;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_2

// @f4 0x1406a0490  VC/xrefwrap:317
namespace ns_std_Callable_base_ctor {
struct Object
{
    Object& std_Callable_base_ctor(const Object& other);

    void* value; // 0x00
};

// Assignment.
Object& Object::std_Callable_base_ctor(const Object& _Val)
{
    value = _Val.value;
    return *this;
}
}   // namespace ns_std_Callable_base_ctor

// @f4 0x1406a04a0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2(Object* apThis, Source* _Val)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = _Val->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_2

// @f4 0x1406a04c0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_3 {
// Forward declarations

extern const void * const std_Func_impl_vftable_ActorValueOwner;

struct Callable_Object // src: PDB 1.10.155
{
    void *_Object;
};

struct Func_Impl_Base // src: PDB 1.10.155
{
    const void *__vftable;
    void *_Callee;
};

Func_Impl_Base * std_Func_impl_ctor_ActorValueOwner(Func_Impl_Base *pThis, const Callable_Object *_Val) // src: PDB 1.10.155
{
    pThis->__vftable = &std_Func_impl_vftable_ActorValueOwner;
    pThis->_Callee = _Val->_Object;
    return pThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_float_ActorValueOwner_ActorValue_3

// @f4 0x1406a04e0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
};

struct Source
{
	unsigned __int64 u0;
};

extern void* std_Func_impl_vftable_Actor[];

Object* std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3(Object* apThis, Source* _Val)
{
	apThis->pVtable = std_Func_impl_vftable_Actor;
	apThis->u8 = _Val->u0;
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_Callable_fun_Actor_ActorValueInfo_ActorValue_3

// @f4 0x1406a0500  VC/xmemory0:574
// Returns the object itself.
void* std_allocator_ctor_ActorValueOwner(void* self) { return self; }

// @f4 0x1406a0510  VC/xmemory0:574
// Returns the object itself.
void* std_allocator_ctor_Actor(void* self) { return self; }

// @f4 0x1406a0520  bscore/bstarrayalg.h:351
namespace ns_AddUnique_ActorValueInfo_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_ActorValueInfo_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_ActorValueInfo_BSTArrayHeapAllocator

// @f4 0x1406a0600  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorValueInfo(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1406a0650  bscore/bstarrayalg.h:220
namespace ns_Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorValueInfo_BSTArrayHeapAllocator_ActorValueInfo

// @f4 0x1406a06a0  bscore/BSTArray.h:700
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11 {
class Item;
class ItemProcessor;

extern "C" void TESDataHandler_AddFormToDataHandler(ItemProcessor* processor, Item* item);

extern ItemProcessor* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ItemList
{
public:
    uint32_t BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *begin);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_a71f1a11

// @f4 0x1406a0700  bscore/BSTArray.h:700
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742 {
// src: PC_PDB_2019 0x1406a0700

namespace BSContainer {
enum ForEachResult {
    STOP = 0,
    CONTINUE = 1
};
}

class Actor;
class ActorValueInfo;

class ActorValueInfo {
public:
    char pad00[0x48];
    std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> callback;  // +0x48
    char pad68[0x108];
    unsigned int type;                                                                  // +0x170
};

class Actor {
public:
    static void ConditionModifiedCallback(Actor*, ActorValueInfo const&, float, float, Actor*);
};

struct IterRef {
    ActorValueInfo** p;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742(BSTArrayT<ActorValueInfo*, BSTArrayHeapAllocator> const* self) throw()
{
    IterRef it = { self->begin() };
    ActorValueInfo** last = self->end();
    for (; it.p != last; ++it.p) {
        ActorValueInfo* info = *it.p;
        if (info && info->type == 5) {
            std::function<void (Actor*, ActorValueInfo const&, float, float, Actor*)> cb;
            cb = &Actor::ConditionModifiedCallback;
            info->callback = cb;
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ForEach_lambda_c07e0742

// @f4 0x1406a0820  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_65c0172d {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x16c];
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiPad16c : 30;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS


// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };

    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Finds the actor value whose cache index matches; what the lambda in ActorValue.cpp captures, in order.
class lambda_65c0172ddb18be5e55824d96c346c9b4
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        const unsigned int uiIndex = (rCacheType == 0x10) ? apInfo->uiFullCacheIndex : apInfo->uiPermanentCacheIndex;
        if (uiIndex == ruiIndex)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& rCacheType;
    const unsigned int& ruiIndex;
    ActorValueInfo*& rpResult;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// src: PC_PDB_2019 0x1406a0820
// ActorValue::ForEachActorValue<lambda_65c0172ddb18be5e55824d96c346c9b4>
void ActorValue_ForEachActorValue_lambda_65c0172d(const lambda_65c0172ddb18be5e55824d96c346c9b4& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_65c0172ddb18be5e55824d96c346c9b4> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_65c0172d

// @f4 0x1406a0970  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_d6fbed78 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ActorValueInfo; fields this function reads)
class ActorValueInfo
{
public:
    char cTESForm[0x168];
    int iOldActorValue;
    unsigned int bHidden : 1;
    unsigned int bDisabled : 1;
    unsigned int uiFlags2 : 29;
    unsigned int bHasOldActorValue : 1;
    unsigned int eType;
    unsigned int uiPad174;
    unsigned int uiPad178;
    unsigned int uiFullCacheIndex;
    unsigned int uiPermanentCacheIndex;

    bool IsDisabled() const { return bDisabled; }
    bool HasOldActorValue() const { return bHasOldActorValue; }
};

// src: PC_PDB_2019 (TESDataHandler; the ActorValueInfo form array at 0x998)
class TESDataHandler
{
public:
    char cFormArrays[0x998];
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;    // TESDataHandler::pinstanceS


// src: PC_PDB_2019 (class ActorValue, 1144 bytes: the named actor value pointers, then the list at 0x438)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType
    {
        AVT_SPECIAL = 5,
        AVT_ALL = 10,
    };


    ActorValueInfo* pNamed[0x87];
    BSTArray<ActorValueInfo*> kSpecialActorValues;
};

// Skips the empty entries of a list of actor values.
template <class F>
struct ActorValueVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo)
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Visits the enabled actor values of a type (or of every type).
template <class F>
struct ActorValueTypeVisitor
{
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo && (eType == ActorValue::AVT_ALL || apInfo->eType == (unsigned int)eType) && !apInfo->IsDisabled())
            return rFunctor(apInfo);
        return BSContainer::Continue;
    }

    const F& rFunctor;
    ActorValue::AVType eType;
};

// The lambda in ActorValue.cpp that finds the actor value with an old index: what it captures, in order.
class lambda_d6fbed786a58c8691e84ae8a74d831b7
{
public:
    BSContainer::ForEachResult operator()(ActorValueInfo* apInfo) const
    {
        if (apInfo->HasOldActorValue() && apInfo->iOldActorValue == riOldActorValue)
            rpResult = apInfo;
        return rpResult ? BSContainer::Stop : BSContainer::Continue;
    }

    const int& riOldActorValue;
    const ActorValueInfo*& rpResult;
};

// src: PC_PDB_2019 0x1406a0970
// ActorValue::ForEachActorValue<lambda_d6fbed786a58c8691e84ae8a74d831b7>
void ActorValue_ForEachActorValue_lambda_d6fbed78(const lambda_d6fbed786a58c8691e84ae8a74d831b7& arFunctor, ActorValue::AVType aeType)
{
    if (aeType == ActorValue::AVT_SPECIAL)
    {
        const ActorValueVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor };
        ActorValue::QInstance().kSpecialActorValues.ForEach(kVisitor);
    }
    else
    {
        const ActorValueTypeVisitor<lambda_d6fbed786a58c8691e84ae8a74d831b7> kVisitor = { arFunctor, aeType };
        const BSTArray<ActorValueInfo*>& kList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kActorValueInfos;
        for (BSTArray<ActorValueInfo*>::const_iterator it = kList.begin(), itEnd = kList.end(); it != itEnd; ++it)
        {
            if (kVisitor(*it) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_d6fbed78

// @f4 0x1406a0c00  VC/xmemory0:22
namespace ns_std_Allocate_ActorValueOwner {
// std_Allocate_ActorValueOwner: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_ActorValueOwner(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_ActorValueOwner

// @f4 0x1406a0c70  VC/xmemory0:22
namespace ns_std_Allocate_Actor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                        // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate     // src: PDB 1.10.155

// Allocates the heap block that backs a std::function wrapper around an
// actor-value member function pointer (three pointers per element).
void* std_Allocate_Actor(size_t _Count)
{
    void* result = nullptr;
    if (_Count != 0)
    {
        if (_Count > 0xAAAAAAAAAAAAAAALL)
            goto bad_alloc;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        result = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, _Count * 24, 0, false);
        if (result == nullptr)
        {
bad_alloc:
            std::_Xbad_alloc();
            __debugbreak();
        }
    }
    return result;
}
}   // namespace ns_std_Allocate_Actor

// @f4 0x1406a0cf0  VC/xrefwrap:544
namespace ns_std_Callable_fun_ApplyX {
typedef uint64_t (*HelperCallback_35)(uint64_t, uint64_t, float, float, uint64_t);

void std_Callable_fun_ApplyX(uint64_t self, uint64_t _V0, uint64_t _V1, uint64_t _V2, uint64_t _V3, uint64_t _V4)
{
    const float value111 = *reinterpret_cast<const float*>(_V2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(_V4);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(_V0);
    const float value411 = *reinterpret_cast<const float*>(_V3);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(self);
    reinterpret_cast<HelperCallback_35>(value451)(value301, _V1, value111, value411, value191);
}
}   // namespace ns_std_Callable_fun_ApplyX

// @f4 0x1406a0f20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1406a0f50  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_ActorValueInfo_98_ctor {
class ActorValueInfo;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<ActorValueInfo, 98>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(98, this);
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_ctor

// @f4 0x1406a10c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor {
struct ActorValueInfo;  // ActorValueInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ActorValueInfoPtrArray::BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1406a1110  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_ActorValueInfo_98_dtor {
class ActorValueInfo;


// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<ActorValueInfo, 98>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_dtor

// @f4 0x1406a1140
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor {
extern char ConcreteFormFactory_ActorValueInfo_98_vftable;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* object);

struct ConcreteFormFactoryActorValueInfo {
    void* vtable;
};

void ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor(ConcreteFormFactoryActorValueInfo* object) {
    object->vtable = &ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(0x62);
    return IFormFactory_dtor(object);
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_dtor

// @f4 0x1406a1190  VC/functional:516
namespace ns_std_Func_class_dtor_ActorValueOwner {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_ActorValueOwner(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_ActorValueOwner

// @f4 0x1406a11c0  VC/functional:516
namespace ns_std_Func_class_dtor_Actor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_Actor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_Actor

// @f4 0x1406a1210  VC/functional:637
namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor();
};

void ObjectStub::std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_float_cdecl_ActorValueOwner_ActorValueInfo_dtor

// @f4 0x1406a1260  VC/functional:637
namespace ns_std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor {
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor();
};

void ObjectStub::std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_void_cdecl_Actor_ActorValueInfo_float_float_Actor_dtor

// @f4 0x1406a12b0  VC/functional:652
class FuncImpl
{
public:
    virtual FuncImpl* Copy(void* where);
    virtual FuncImpl* Move(void* where);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Delete(bool dealloc);
};

class Function
{
public:
    char buffer[0x18];
    FuncImpl* impl;           // 0x18

    Function* std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(Function* other);
};

Function* Function::std_function_float_cdecl_ActorValueOwner_ActorValueInfo_operator_assign(Function* other)
{
    if (this != other)
    {
        if (impl)
        {
            impl->Delete(impl != (FuncImpl*)this);
            impl = 0;
        }
        FuncImpl* src = other->impl;
        if (src == 0)
            impl = 0;
        else if (src == (FuncImpl*)other)
            impl = src->Copy(this);
        else
            impl = src->Copy(0);
    }
    return this;
}

// @f4 0x1406a1320  VC/functional:652
namespace ns_std_function_operator_assign_Actor {
// The stored target of a callback, kept inline or on the heap.
struct CallbackImpl
{
    virtual CallbackImpl* Copy(void* where) = 0;
    virtual CallbackImpl* Move(void* where) = 0;
    virtual void Call() = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool freeMemory) = 0;
};

// A copyable callback: small targets live in the inline space, others on the heap.
struct Callback
{
    void* space[3];
    CallbackImpl* impl;  // 0x18

    bool IsLocal() const { return static_cast<void*>(impl) == space; }

    Callback& std_function_operator_assign_Actor(const Callback& other);
};

// Copy assignment: drops the current target, then copies the other's.
Callback& Callback::std_function_operator_assign_Actor(const Callback& _Right)
{
    if (this != &_Right) {
        if (impl != 0) {
            impl->DeleteThis(!IsLocal());
            impl = 0;
        }
        if (_Right.impl == 0)
            impl = 0;
        else if (_Right.IsLocal())
            impl = _Right.impl->Copy(space);
        else
            impl = _Right.impl->Copy(0);
    }
    return *this;
}
}   // namespace ns_std_function_operator_assign_Actor

// @f4 0x1406a13d0  VC/functional:516
namespace ns_std_Func_class_operator_call_ActorValueOwner {
// The callable's vtable: slot 2 takes the argument block.  src: reasoned name
struct CallableVtbl {
    void* m_pad00[2];
    void (*slot2)(void* self, void* pArgument);   // +0x10
};

// The callable stored by the functor.  src: reasoned name
struct Callable {
    CallableVtbl* m_pVtable;   // +0x00
};

// The functor that owns the callable.  src: reasoned name
struct Functor {
    uint8_t m_pad00[0x18];
    Callable* m_pCallable;     // +0x18
};

// Reports a call on an empty functor.  src: symbol (std::_Xbad_function_call)
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_function_call();
}

// Invokes the stored callable with the argument.  src: reasoned name
void std_Func_class_operator_call_ActorValueOwner(Functor* self, void* _Vx0)
{
    Callable* pCallable = self->m_pCallable;
    if (pCallable == NULL)
        std::_Xbad_function_call();

    pCallable->m_pVtable->slot2(pCallable, &_Vx0);
}
}   // namespace ns_std_Func_class_operator_call_ActorValueOwner

// @f4 0x1406a1400  VC/functional:516
namespace ns_std_Func_class_operator_call_Actor {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}

struct Target
{
    virtual void _Copy() = 0;
    virtual void _Move() = 0;
    virtual void _Do_call(void* arg1, void* arg2, void* arg3, void* arg4, void* arg5) = 0;
};

struct Wrapper
{
    void* unk00;
    void* unk08;
    void* unk10;
    Target* target;
};

void std_Func_class_operator_call_Actor(Wrapper* wrapper, uint64_t _Vx0, void* _Vx1, float _Vx2, uint64_t _Vx3, uint64_t _Vx4)
{
    Target* target = wrapper->target;
    if (!target)
        std::_Xbad_function_call();
    target->_Do_call(&_Vx0, _Vx1, &_Vx2, &_Vx3, &_Vx4);
}
}   // namespace ns_std_Func_class_operator_call_Actor

// @f4 0x1406a1460
namespace ns_ConcreteFormFactory_ActorValueInfo_98_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_ActorValueInfo_98_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_scalar_deleting_dtor

// @f4 0x1406a14d0
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_ActorValueInfo_98_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfActorValueInfo; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfActorValueInfo(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_ActorValueInfo_98_vftable;
    IFormFactory_UnregisterFormFactory(98);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_scalar_deleting_dtor

// @f4 0x1406a1540
namespace ns_std_Func_base_scalar_deleting_dtor_ActorValueOwner {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_ActorValueOwner;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_ActorValueOwner(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_ActorValueOwner;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_ActorValueOwner

// @f4 0x1406a1590
namespace ns_std_Func_base_scalar_deleting_dtor_Actor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Actor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_Actor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Actor;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_Actor

// @f4 0x1406a15e0
namespace ns_std_Func_impl_scalar_deleting_dtor_ActorValueOwner {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_ActorValueOwner;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_ActorValueOwner(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_ActorValueOwner;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_ActorValueOwner

// @f4 0x1406a1630
namespace ns_std_Func_impl_scalar_deleting_dtor_Actor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_Actor;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_Actor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_Actor;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Actor

// @f4 0x1406a1680
namespace ns_ActorValueInfo_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ActorValueInfo_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ActorValueInfo_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ActorValueInfo_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ActorValueInfo_scalar_deleting_dtor

// @f4 0x1406a16e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Add

// @f4 0x1406a1740  bscore/BSTArray.inl:731
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_AddUninitialized {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorValueInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(ActorValueInfo*));
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406a1780  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Clear {
struct ActorValueInfo;  // ActorValueInfo

// BSTArray<ActorValueInfo*, BSTArrayHeapAllocator>
struct ActorValueInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ActorValueInfoPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ActorValueInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1406a17b0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_ActorValueInfo_98_Create {
struct MemoryManager;
struct ActorValueInfo;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
ActorValueInfo* ActorValueInfo_ctor(void* storage);

ActorValueInfo* ConcreteFormFactory_ActorValueInfo_98_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x190, 0, false);
    return storage ? ActorValueInfo_ctor(storage) : 0;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_Create

// @f4 0x1406a1810  shared/ai/ActorValue.h:447
extern const char str_empty[]; // ""

// Reasoned: the name at 0x68, or "" when there is none.
struct ActorValueInfo_GetFormEditorID_Object
{
    const char* ActorValueInfo_GetFormEditorID() const;

    uint8_t     unk00[0x68];
    const char* name; // 0x68
};

const char* ActorValueInfo_GetFormEditorID_Object::ActorValueInfo_GetFormEditorID() const
{
    return (uintptr_t)name >= 1 ? name : str_empty;
}

// @f4 0x1406a1830  shared/ai/ActorValue.h:445
namespace ns_ActorValueInfo_GetFormEditorIDLength {
// Reasoned: the name length (0x70), measured from the text (0x68) when not cached (0xffff).
struct ActorValueInfo
{
    size_t ActorValueInfo_GetFormEditorIDLength() const;

    uint8_t     unk00[0x68];
    const char* cFormEditorID_pString;   // 0x68
    uint16_t    cFormEditorID_sLen; // 0x70
};

size_t ActorValueInfo::ActorValueInfo_GetFormEditorIDLength() const
{
    if (cFormEditorID_sLen == 0xffff)
        return strlen(cFormEditorID_pString);
    return cFormEditorID_sLen;
}
}   // namespace ns_ActorValueInfo_GetFormEditorIDLength

// @f4 0x1406a1860  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class ActorValueInfo;

const ENUM_FORM_ID kAVIF = static_cast<ENUM_FORM_ID>(0x62);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<ActorValueInfo, kAVIF>*)
{
    return kAVIF;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormID

// @f4 0x1406a1870  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_ActorValueInfo_98_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_ActorValueInfo_98_GetFormName

// @f4 0x1406a1880  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_CATEGORY_TYPE kActorValueInfoObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    static_cast<OBJECT_TYPE>(119), kActorValueInfoObjectCategory> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectCategory

// @f4 0x1406a1890  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectName

// @f4 0x1406a18a0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class ActorValueInfo;

const OBJECT_TYPE kActorValueInfoObjectType = static_cast<OBJECT_TYPE>(119);
typedef ConcreteObjectFormFactory<
    ActorValueInfo, static_cast<ENUM_FORM_ID>(0x62),
    kActorValueInfoObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> ActorValueInfoObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ActorValueInfoObjectFactory*)
{
    return kActorValueInfoObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_ActorValueInfo_98_119_4_GetObjectType

// @f4 0x1406a18b0  shared/ai/ActorValue.h:419
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    unsigned char pad178;
    unsigned char pad179;
    unsigned char pad17a;
    unsigned char pad17b;
    unsigned int unk17c;
};

unsigned int ActorValueInfo_QFullCacheIndex(C* self)
{
    return self->unk17c;
}

// @f4 0x1406a18c0  shared/ai/ActorValue.h:420
namespace ns_ActorValueInfo_QPermanentCacheIndex {
struct ActorValueInfo {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int iPermanentCacheIndex;
    unsigned int QPermanentCacheIndex();
};

unsigned int ActorValueInfo::QPermanentCacheIndex()
{
    return iPermanentCacheIndex;
}
}   // namespace ns_ActorValueInfo_QPermanentCacheIndex

// @f4 0x1406a18d0  shared/ai/ActorValue.h:425
// An object with 32-bit flags at +0x16c.  src: reasoned name
struct Flags {
    char unknown000[0x16c];
    uint32_t bits;

    void ActorValueInfo_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::ActorValueInfo_SetFlag(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}

// @f4 0x1406a18f0  shared/ai/ActorValue.h:467
namespace ns_ActorValueInfo_SetModifiedCallback {
extern "C" void std_function_operator_assign_Actor(void* self);

struct ActorValueInfo {
    uint8_t unk00[0x18];
    void* ptr18;
};

extern "C" void ActorValueInfo_SetModifiedCallback(ActorValueInfo* self, ActorValueInfo* apFunction)
{
    std_function_operator_assign_Actor(reinterpret_cast<uint8_t*>(self) + 0x48);
    void* p = apFunction->ptr18;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != apFunction);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        apFunction->ptr18 = nullptr;
    }
    void* q = apFunction->ptr18;
    if (q != nullptr) {
        void** vt = *reinterpret_cast<void***>(q);
        bool flag = (q != apFunction);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(q, flag);
        apFunction->ptr18 = nullptr;
    }
}
}   // namespace ns_ActorValueInfo_SetModifiedCallback

// @f4 0x1406a1950  VC/functional:239
namespace ns_std_Func_impl_Copy_ActorValueOwner {
extern char std_Func_impl_vftable_ActorValueOwner;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_ActorValueOwner(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_ActorValueOwner;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_ActorValueOwner

// @f4 0x1406a19c0  VC/functional:239
namespace ns_std_Func_impl_Copy_Actor {
extern char std_Func_impl_vftable_Actor;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Actor(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Actor;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Actor

// @f4 0x1406a1a30  VC/functional:239
namespace ns_std_Func_impl_Delete_this_ActorValueOwner {
// src: RTTI. std::_Func_impl<std::_Callable_fun<float (*)(const ActorValueOwner*, const ActorValueInfo&)>, std::allocator<std::function<float (const ActorValueOwner*, const ActorValueInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct ActorValueFunctionFuncImpl
{
    virtual ActorValueFunctionFuncImpl* _Copy(void* where) = 0;
    virtual ActorValueFunctionFuncImpl* _Move(void* where) = 0;
    virtual float _Do_call(const void* owner, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueFunctionFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void ActorValueFunctionFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_ActorValueOwner

// @f4 0x1406a1a90  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Actor {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// std::function storage for a void(Actor*, const ActorValueInfo&, float, float, Actor*) callback.
class ActorValueCallbackImpl
{
public:
    virtual ActorValueCallbackImpl* _Copy(void* where) const;
    virtual void _Do_call(void* actor, const void* info, float oldValue, float delta, void* source);
    virtual const void* _Target_type() const;
    virtual const void* _Get() const;
    virtual void _Delete_this(bool deallocate);
    virtual ~ActorValueCallbackImpl();
};

// src: RTTI std::_Func_impl<...>, virtual slot 4 (_Delete_this)
void ActorValueCallbackImpl::_Delete_this(bool _Deallocate)
{
    this->~ActorValueCallbackImpl();
    if (_Deallocate) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_Actor

// @f4 0x1406a1af0  VC/functional:239
// Reasoned: a stored callback (function pointer at 0x08).
struct std_Func_impl_Do_call_ActorValueOwner_Callback
{
    void* unk00;
    void* (*function)(void* object, void* argument); // 0x08

    void* std_Func_impl_Do_call_ActorValueOwner(void* const* object, void* argument) const;
};

void* std_Func_impl_Do_call_ActorValueOwner_Callback::std_Func_impl_Do_call_ActorValueOwner(void* const* object, void* argument) const
{
    return function(*object, argument);
}

// @f4 0x1406a1b00  VC/functional:239
namespace ns_std_Func_impl_Do_call_Actor {
typedef uint64_t (*HelperCallback_36)(uint64_t, uint64_t, float, float, uint64_t);

void std_Func_impl_Do_call_Actor(uint64_t self, uint64_t _V0, uint64_t _V1, uint64_t _V2, uint64_t _V3, uint64_t _V4)
{
    const float value111 = *reinterpret_cast<const float*>(_V2);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(_V4);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(_V0);
    const float value411 = *reinterpret_cast<const float*>(_V3);
    const uint64_t value451 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    reinterpret_cast<HelperCallback_36>(value451)(value301, _V1, value111, value411, value191);
}
}   // namespace ns_std_Func_impl_Do_call_Actor

// @f4 0x1406a1b80  VC/functional:239
namespace ns_std_Func_impl_Get_ActorValueOwner {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_ActorValueOwner(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_ActorValueOwner

// @f4 0x1406a1b90  VC/functional:239
namespace ns_std_Func_impl_Get_Actor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Actor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Actor

// @f4 0x1406a1ba0  VC/functional:516
namespace ns_std_Func_class_Local_ActorValueOwner {
class NiPointer {
public:
    bool std_Func_class_Local_ActorValueOwner();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_ActorValueOwner()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_ActorValueOwner

// @f4 0x1406a1bb0  VC/functional:516
namespace ns_std_Func_class_Local_Actor {
class NiPointer {
public:
    bool std_Func_class_Local_Actor();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_Actor()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_Actor

// @f4 0x1406a1bc0  VC/functional:239
namespace ns_std_Func_impl_Move_ActorValueOwner {
extern char std_Func_impl_vftable_ActorValueOwner;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_ActorValueOwner(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_ActorValueOwner;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_ActorValueOwner

// @f4 0x1406a1c30  VC/functional:239
namespace ns_std_Func_impl_Move_Actor {
extern char std_Func_impl_vftable_Actor;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Actor(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Actor;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Actor

// @f4 0x1406a1ca0  VC/functional:516
namespace ns_std_Func_class_Reset_ActorValueOwner {
struct Node
{
    virtual Node* _Copy(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_ActorValueOwner(Node* object, Node* _Right)
{
    Node* owner = _Right->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == _Right)
        object->unknown018 = owner->_Copy(object);
    else
        object->unknown018 = owner->_Copy(NULL);
}
}   // namespace ns_std_Func_class_Reset_ActorValueOwner

// @f4 0x1406a1d00  VC/functional:516
namespace ns_std_Func_class_Reset_Actor {
struct Node
{
    virtual Node* _Copy(Node* other) = 0;
    uint8_t unknown008[0x10];
    Node* unknown018;
};

void std_Func_class_Reset_Actor(Node* object, Node* _Right)
{
    Node* owner = _Right->unknown018;
    if (owner == NULL)
    {
        object->unknown018 = NULL;
        return;
    }
    if (owner == _Right)
        object->unknown018 = owner->_Copy(object);
    else
        object->unknown018 = owner->_Copy(NULL);
}
}   // namespace ns_std_Func_class_Reset_Actor

// @f4 0x1406a1d80  VC/functional:239
extern void* float_cdecl_ActorValueOwner_const_ptr64_ActorValueInfo_const_ptr64_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143734890.
void* std_Func_impl_Target_type_ActorValueOwner()
{
    return &float_cdecl_ActorValueOwner_const_ptr64_ActorValueInfo_const_ptr64_RTTI_Type_Descriptor;
}

// @f4 0x1406a1d90  VC/functional:239
extern void* void_cdecl_Actor_ptr64_ActorValueInfo_const_ptr64_float_float_Actor_ptr64_RTTI_Type_Descriptor;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437348d8.
void* std_Func_impl_Target_type_Actor()
{
    return &void_cdecl_Actor_ptr64_ActorValueInfo_const_ptr64_float_float_Actor_ptr64_RTTI_Type_Descriptor;
}

// @f4 0x1406a1da0  VC/functional:516
namespace ns_std_Func_class_Tidy_ActorValueOwner {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_ActorValueOwner(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_ActorValueOwner

// @f4 0x1406a1dd0  VC/functional:516
namespace ns_std_Func_class_Tidy_Actor {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_Actor(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_Actor

// @f4 0x1406a1e00  VC/xmemory0:590
namespace ns_std_allocator_allocate_ActorValueOwner {
struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};
struct ListAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline ListNode* AllocateNodes(size_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return static_cast<ListNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * sizeof(ListNode), 0, false));
}

ListNode* std_allocator_allocate_Callable_fun(ListAllocator*, size_t _Count)
{
    ListNode* nodes = 0;
    if (_Count)
    {
        if (_Count > size_t(-1) / sizeof(ListNode) || !(nodes = AllocateNodes(_Count)))
        {
            std::_Xbad_alloc();
        }
    }
    return nodes;
}
}   // namespace ns_std_allocator_allocate_ActorValueOwner

// @f4 0x1406a1e70  VC/xmemory0:590
namespace ns_std_allocator_allocate_Actor {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Actor

// @f4 0x1406a1ee0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_ActorValueOwner {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_ActorValueOwner(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_ActorValueOwner

// @f4 0x1406a1f20  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Actor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Actor(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Actor

// @f4 0x142a55900  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorValue {
extern float DEG_1_ActorValue;
extern float real_41700000;
extern float DEG_15_ActorValue;

void init_DEG_15_ActorValue()
{
	DEG_15_ActorValue = real_41700000 * DEG_1_ActorValue;
}
}   // namespace ns_init_DEG_15_ActorValue

// @f4 0x142a55920  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorValue {
extern float DEG_TO_RAD_ActorValue;
extern float DEG_1_ActorValue;

void init_DEG_1_ActorValue()
{
    DEG_1_ActorValue = DEG_TO_RAD_ActorValue;
}
}   // namespace ns_init_DEG_1_ActorValue

// @f4 0x142a55940  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorValue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorValue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorValue, 0);
}

// @f4 0x142a55950  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorValue {
extern float fHk2BSScaleSC_ActorValue;
extern float fBS2HkScaleSC_ActorValue;

float init_bhkConvert_fBS2HkScaleSC_ActorValue()
{
    fBS2HkScaleSC_ActorValue = 1.0f / fHk2BSScaleSC_ActorValue;
    return 1.0f / fHk2BSScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorValue

// @f4 0x142a55970  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue {
extern float DEG_15_ActorValue;
extern float fMaxAngleToConsiderForwardC_ActorValue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue()
{
    fMaxAngleToConsiderForwardC_ActorValue = DEG_15_ActorValue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorValue

// @f4 0x142a55990  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorValue {
extern float DEG_1_ActorValue;
extern float fSmallAngleS_ActorValue;

void init_Movement_Constants_fSmallAngleS_ActorValue()
{
    fSmallAngleS_ActorValue = DEG_1_ActorValue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorValue

// @f4 0x142a559b0  bspathfinding/MovementDefines.h:208
extern float DEG_1_ActorValue;
extern float fSmallAngleSpeedS_ActorValue;

void init_Movement_Constants_fSmallAngleSpeedS_ActorValue()
{
    fSmallAngleSpeedS_ActorValue = DEG_1_ActorValue;
}

// @f4 0x142a559d0  shared/ai/ActorValue.cpp:279
extern void* sActorValueFormFactory;
extern void* ConcreteObjectFormFactory_ActorValueInfo_98_119_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sActorValueFormFactory();
int atexit_atonexit(void (*apFunc)());

void init_sActorValueFormFactory()
{
	IFormFactory_RegisterFormFactory(0x62, &sActorValueFormFactory);
	sActorValueFormFactory = ConcreteObjectFormFactory_ActorValueInfo_98_119_4_vftable;
	atexit_atonexit(atexit_sActorValueFormFactory);
}

// @f4 0x142a55a00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorValue {
extern float fBS2HkScaleSC_ActorValue;
extern float vBS2HkScaleSC_ActorValue;
extern float vBS2HkScaleSC_m128_f32_1_ActorValue;
extern float vBS2HkScaleSC_m128_f32_2_ActorValue;

void init_bhkConvert_vBS2HkScaleSC_ActorValue()
{
	vBS2HkScaleSC_ActorValue = fBS2HkScaleSC_ActorValue;
	vBS2HkScaleSC_m128_f32_1_ActorValue = fBS2HkScaleSC_ActorValue;
	vBS2HkScaleSC_m128_f32_2_ActorValue = fBS2HkScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorValue

// @f4 0x142a55a30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorValue {
extern float fHk2BSScaleSC_ActorValue;
extern float vHk2BSScaleSC_ActorValue;
extern float vHk2BSScaleSC_m128_f32_1_ActorValue;
extern float vHk2BSScaleSC_m128_f32_2_ActorValue;

void init_bhkConvert_vHk2BSScaleSC_ActorValue()
{
	vHk2BSScaleSC_ActorValue = fHk2BSScaleSC_ActorValue;
	vHk2BSScaleSC_m128_f32_1_ActorValue = fHk2BSScaleSC_ActorValue;
	vHk2BSScaleSC_m128_f32_2_ActorValue = fHk2BSScaleSC_ActorValue;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorValue

// @f4 0x142bb8090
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
