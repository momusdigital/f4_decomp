// Functions of game/interface/hud/HUDDirectionalHitIndicatorDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/EntryManager.h"
#include "shared/EventSinkObject.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "BSTEventSource.h"
#include "Actor.h"
#include "MemoryManager.h"
#include "shared/BSTValueRequestEvent.h"
#include "types/NiCamera.h"

// @f4 0x140a26c50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDDirectionalHitIndicatorDataModel_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_3917b636_operator_call

// @f4 0x140a26ca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDDirectionalHitIndicatorDataModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_4b841932_operator_call

// @f4 0x140a26d10  bsmain/Setting.h:704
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

int HUDDirectionalHitIndicatorDataModel_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x140a26d70  bsmain/Setting.h:728
// HUDDirectionalHitIndicatorDataModel_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t HUDDirectionalHitIndicatorDataModel_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::HUDDirectionalHitIndicatorDataModel_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140a27690  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:48
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x58.
struct CollectionAt58 {
    char unk00[0x58];
    char collection[1];  // 58
};

void HUDModes_OnHUDModesChanged(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x58 and
// returns 0.
uint32_t HUDDirectionalHitIndicatorDataModel_ProcessEvent(CollectionAt58* object, ForwardedItem** item)
{
    HUDModes_OnHUDModesChanged(object->collection, *item);
    return 0;
}

// @f4 0x140a276b0  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:57
namespace ns_HUDDirectionalHitIndicatorDataModel_ProcessEvent_TESHitEvent {
class Actor;


extern "C" NiCamera* Main_WorldRootCamera();
extern "C" uint64_t appTimer_uiLastTime;

class TESForm {
public:
    enum FormType { kActorReference = 0x41 };

    unsigned char formState[0x1a];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {};
extern "C" TESObjectREFR* pPlayer_2;

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
    BSPointerHandle<Actor> GetActorHandle();
};

class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    unsigned char hitState[0x90];
    float damage;
    unsigned char additionalHitState[0x6c];
    bool hasHitData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value)
    {
        const unsigned int index = AddUninitialized();
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        Allocator& heap = *this;
        const unsigned int capacity = heap.capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(&heap);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }
};

enum class BSEventNotifyControl { kContinue };

template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

class HUDModes {
public:
    unsigned char modeState[0x1c];
    bool enabled;
};

class HUDDirectionalHitIndicatorDataModel : public BSTEventSink<HUDModeEvent>, public BSTEventSink<TESHitEvent> {
    BSEventNotifyControl ProcessEvent(const HUDModeEvent& event, BSTEventSource<HUDModeEvent>* source) override;
    BSEventNotifyControl ProcessEvent(const TESHitEvent& event, BSTEventSource<TESHitEvent>* source) override;

    struct DirectionalHit {
        DirectionalHit(const BSPointerHandle<Actor>& actor, uint64_t time) : time(time), actor(actor) {}
        DirectionalHit(const DirectionalHit& other) : time(other.time), actor(other.actor) {}

        uint64_t time;
        BSPointerHandle<Actor> actor;
    };

    unsigned char hitIndicatorResult[0x30];
    BSTArray<DirectionalHit> pendingHits;
    HUDModes modes;
};

// src: PC_PDB_2019 0x140a276b0
BSEventNotifyControl HUDDirectionalHitIndicatorDataModel::ProcessEvent(const TESHitEvent& arEvent,
                                                                       BSTEventSource<TESHitEvent>*)
{
    if (modes.enabled) {
        const TESObjectREFR* player = pPlayer_2;
        if (arEvent.GetTarget() == player && arEvent.GetCause()) {
            TESObjectREFR* cause = arEvent.GetCause();
            Actor* actor = cause->formType == TESForm::kActorReference ? static_cast<Actor*>(cause) : 0;
            if (actor && actor != pPlayer_2 && arEvent.hasHitData && !(arEvent.damage <= 0.0f)) {
                float screenX = 0.0f;
                float screenY = 0.0f;
                const NiPoint3& position = actor->GetLocationOnActor();
                if (!Main_WorldRootCamera()->WorldPtToScreenPt(position, screenX, screenY, 0.00001f)) {
                    const uint64_t time = appTimer_uiLastTime;
                    const DirectionalHit hit(actor->GetActorHandle(), time);
                    pendingHits.Add(hit);
                }
            }
        }
    }
    return BSEventNotifyControl::kContinue;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_ProcessEvent_TESHitEvent

// @f4 0x140a27940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_10e8fcb1_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDDirectionalHitIndicatorDataModel_lambda_10e8fcb1_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_10e8fcb1_operator_call

// @f4 0x140a279c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_17da203d_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool HUDDirectionalHitIndicatorDataModel_lambda_17da203d_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_17da203d_operator_call

// @f4 0x140a27a50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_operator_call

// @f4 0x140a27aa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_2487a46b_helper_func_cdecl

// @f4 0x140a27b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_operator_call

// @f4 0x140a27b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_lambda_01f36e3c_helper_func_cdecl

// @f4 0x140a27e60  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_HUDDirectionalHitIndicatorData {
struct ObjectHandle {
    unsigned value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};

struct HUDDirectionalHitIndicatorData {
    void* indicator;
    float amount;
    float direction;
    ObjectHandle handle;
    bool active;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a27e60
void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructItems<const HUDDirectionalHitIndicatorData&>(
    unsigned aiStartIndex, unsigned aiCount, const HUDDirectionalHitIndicatorData& aP0)
{
    HUDDirectionalHitIndicatorData* next = static_cast<HUDDirectionalHitIndicatorData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) HUDDirectionalHitIndicatorData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_HUDDirectionalHitIndicatorData

// @f4 0x140a27fa0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_HUDDirectionalHitIndicatorData {
struct HUDDirectionalHitIndicatorData
{
    HUDDirectionalHitIndicatorData& operator=(const HUDDirectionalHitIndicatorData& arOther)
    {
        if (&arOther != this)
        {
            unk08 = arOther.unk08;
            unk00 = arOther.unk00;
            unk10 = arOther.unk10;
            unk14 = arOther.unk14;
        }
        return *this;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t CalculatedAlpha;
    uint32_t unk10;
    uint8_t unk14;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a27fa0
template <>
template <>
bool BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::CopyTo<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>(BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(HUDDirectionalHitIndicatorData)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_HUDDirectionalHitIndicatorData

// @f4 0x140a28150  bscore/bstarrayalg.h:197
namespace ns_Find_HUDModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_HUDModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDModeEvent_ArrayEqualFunctor

// @f4 0x140a281a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_HUDModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDModeEvent

// @f4 0x140a281f0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a28240  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a28290  bscore/bstarrayalg.h:197
namespace ns_Find_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a282e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_DirectionalHitIndicatorResultEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a28330  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDModeEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_HUDModeEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDModeEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = BSTGlobalEvent_EventSource_HUDModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDModeEvent

// @f4 0x140a28360  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a28390  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_DirectionalHitIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_DirectionalHitIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a283c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDModeEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_HUDModeEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDModeEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = BSTGlobalEvent_EventSource_HUDModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDModeEvent

// @f4 0x140a283f0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a28420  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_DirectionalHitIndicatorResultEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_DirectionalHitIndicatorResultEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_DirectionalHitIndicatorResultEvent

// @f4 0x140a28450  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDModeEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_HUDModeEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDModeEvent_ArrayEqualFunctor

// @f4 0x140a284b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_HUDModeEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDModeEvent

// @f4 0x140a28510  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a28570  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a285d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_DirectionalHitIndicatorResultEvent_ArrayEqualFunctor

// @f4 0x140a28630  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_DirectionalHitIndicatorResultEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a28690  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_DirectionalHitIndicatorResultEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent[];
Manager* BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(void* storage, void* source);
void BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_DirectionalHitIndicatorResultEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = manager;
    }
    BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_DirectionalHitIndicatorResultEvent

// @f4 0x140a287c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a287e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a28800  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_DirectionalHitIndicatorResultEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray of one element type: the heap block, then the element count.
struct ElementArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    ElementArray* BSTArray_ctor_BSTEventSink_DirectionalHitIndicatorResultEvent();
};

// Constructor: an empty array.
ElementArray* ElementArray::BSTArray_ctor_BSTEventSink_DirectionalHitIndicatorResultEvent()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a28820  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_uint64_Actor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_uint64_Actor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_uint64_Actor

// @f4 0x140a28840  bscore/BSTArray.inl:102
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase,
// BSTArrayBase::InitialReserve)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// A handle to an Actor.  src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
struct Unknown_Handle {
    uint32_t handle;
};

// One hit marker of the HUD.  src: PC_PDB_2019 HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& aCopy)
        : TimeHitOccurred(aCopy.TimeHitOccurred), AngleToPlayer(aCopy.AngleToPlayer), CalculatedAlpha(aCopy.CalculatedAlpha), hWhoHitMe(aCopy.hWhoHitMe), IsNew(aCopy.IsNew)
    {
    }

    uint64_t TimeHitOccurred;
    float AngleToPlayer;
    float CalculatedAlpha;
    Unknown_Handle hWhoHitMe;
    bool IsNew;
};
// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140a28840
template <class T, class Allocator>
class BSTArray {
public:
    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (base.size) {
            first = static_cast<const T*>(allocator.data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(allocator.data) + base.size;
        }
        return Unknown_Iterator<const T>(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(T));
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(allocator.data) + index) T(item);
        }
    }

    // The copy constructor.  src: PC_PDB_2019 0x140a28840
    BSTArray* BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(const BSTArray& aCopy);

    Allocator allocator;
    BSTArrayBase base;
};

template <class T, class Allocator>
BSTArray<T, Allocator>* BSTArray<T, Allocator>::BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(const BSTArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}

template class BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel

// @f4 0x140a28950  bscore/BSTArray.inl:43
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel_2

// @f4 0x140a289e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDModeEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDModeEvent_ctor

// @f4 0x140a28a50  bscore/bstevent.h:126
namespace ns_BSTEventSource_ctor_DirectionalHitIndicatorResultEvent {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_ctor_DirectionalHitIndicatorResultEvent

// @f4 0x140a28ac0  bscore/bstevent.h:126
namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_ctor

// @f4 0x140a28b30  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel

// @f4 0x140a28cd0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDDirectionalHitIndicatorDataArray_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalInPlaceF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(OptionalInPlaceF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceF18* BSTValueEvent_HUDDirectionalHitIndicatorDataArray_ctor(OptionalInPlaceF18* optional)
{
    optional->present = false;
    BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTValueEvent_HUDDirectionalHitIndicatorDataArray_ctor

// @f4 0x140a28d00  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ctor {
extern "C" void* BSTValueEventSource_DirectionalHitIndicatorResultEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_DirectionalHitIndicatorResultEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_DirectionalHitIndicatorResultEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VDirectionalHitIndicatorRe value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_DirectionalHitIndicatorResultEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent + 0x10, this);
    BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_ctor

// @f4 0x140a28f80  game/interface/hud/HUDEvents.h:552
namespace ns_DirectionalHitIndicatorResultEvent_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct DirectionalHitIndicatorResultEvent {
    char value[0x18];  // 00
    bool OptionalValue_hasValue;       // 18
};

void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(DirectionalHitIndicatorResultEvent* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
DirectionalHitIndicatorResultEvent* DirectionalHitIndicatorResultEvent_ctor(DirectionalHitIndicatorResultEvent* optional)
{
    optional->OptionalValue_hasValue = false;
    BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(optional);
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_DirectionalHitIndicatorResultEvent_ctor

// @f4 0x140a29020
namespace ns_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel {
void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(void* apThis);

void* HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel(void* apThis)
{
	BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(apThis);
	return apThis;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel

// @f4 0x140a29040
namespace ns_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct HUDDirectionalHitIndicatorDataArray { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
HUDDirectionalHitIndicatorDataArray* HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel_2(HUDDirectionalHitIndicatorDataArray* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataArray_ctor_HUDDirectionalHitIndicatorDataModel_2

// @f4 0x140a29060  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a290a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a290e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_DirectionalHitIndicatorResultEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::BSTArray_dtor_BSTEventSink_DirectionalHitIndicatorResultEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a29120  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_uint64_Actor {
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_uint64_Actor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::BSTArray_dtor_uint64_Actor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_uint64_Actor

// @f4 0x140a29160  bscore/BSTArray.inl:155
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_dtor {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HUDDirectionalHitIndicatorDataArray::BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_dtor

// @f4 0x140a29210
namespace ns_BSTEventSource_HUDModeEvent_dtor {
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
    void BSTEventSource_HUDModeEvent_dtor();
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

void ObjectStub::BSTEventSource_HUDModeEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDModeEvent_dtor

// @f4 0x140a292b0
namespace ns_BSTEventSource_dtor_DirectionalHitIndicatorResultEvent {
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
    void BSTEventSource_dtor_DirectionalHitIndicatorResultEvent();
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

void ObjectStub::BSTEventSource_dtor_DirectionalHitIndicatorResultEvent()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x140a29350
namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_dtor {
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
    void BSTEventSource_DirectionalHitIndicatorResultEvent_dtor();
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

void ObjectStub::BSTEventSource_DirectionalHitIndicatorResultEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_dtor

// @f4 0x140a293f0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_HUDDirectionalHitIndicatorDataArray_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_dtor

// @f4 0x140a294c0
namespace ns_BSTValueEvent_HUDDirectionalHitIndicatorDataArray_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTValueEvent_HUDDirectionalHitIndicatorDataArray_dtor(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEvent_HUDDirectionalHitIndicatorDataArray_dtor

// @f4 0x140a29580
namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_HUDModeEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_HUDModeEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_HUDModeEvent_dtor()
{
    BSTEventSource_HUDModeEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDModeEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_dtor

// @f4 0x140a295b0
namespace ns_BSTGlobalEvent_EventSource_dtor_DirectionalHitIndicatorResultEvent {
struct EventSource;
struct KillSDMDispatch;

struct KillSDMEventSink
{
    const KillSDMDispatch* dispatch;
    void* listenerState;
    EventSource* source;
};

extern const KillSDMDispatch BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
extern KillSDMEventSink* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;

void BSTEventSource_dtor_DirectionalHitIndicatorResultEvent(EventSource** source);

void BSTGlobalEvent_EventSource_dtor_DirectionalHitIndicatorResultEvent(KillSDMEventSink* sink)
{
    BSTEventSource_dtor_DirectionalHitIndicatorResultEvent(&sink->source);
    sink->dispatch = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x140a295e0
namespace ns_BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_DirectionalHitIndicatorResultEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_dtor()
{
    BSTEventSource_DirectionalHitIndicatorResultEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_dtor

// @f4 0x140a29610
namespace ns_DirectionalHitIndicatorResultEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct DirectionalHitIndicatorResultEvent {
    PlainHeapArray OptionalValue;  // 00
    bool OptionalValue_hasValue;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void DirectionalHitIndicatorResultEvent_dtor(DirectionalHitIndicatorResultEvent* optional)
{
    if (optional->OptionalValue_hasValue) {
        if (optional->OptionalValue.data) {
            optional->OptionalValue.Deallocate();
            optional->OptionalValue.size = 0;
        }
        BSTArrayBase_dtor(&optional->OptionalValue);
        BSTArrayHeapAllocator_dtor(&optional->OptionalValue);
        optional->OptionalValue_hasValue = false;
    }
}
}   // namespace ns_DirectionalHitIndicatorResultEvent_dtor

// @f4 0x140a29650
namespace ns_HUDDirectionalHitIndicatorDataArray_dtor {
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(HUDDirectionalHitIndicatorDataArray* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void HUDDirectionalHitIndicatorDataArray_dtor(HUDDirectionalHitIndicatorDataArray* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_HUDDirectionalHitIndicatorDataArray_dtor

// @f4 0x140a29890
namespace ns_BSTEventSink_HUDModeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDModeEvent;

// src: RTTI (BSTEventSink<HUDModeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDModeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDModeEvent>::BSTEventSink_HUDModeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDModeEvent_scalar_deleting_dtor

// @f4 0x140a298e0
namespace ns_BSTEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent {
// The event sink's virtual table.
extern const void* const BSTEventSink_vftable_DirectionalHitIndicatorResultEvent[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = BSTEventSink_vftable_DirectionalHitIndicatorResultEvent;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x140a29930
namespace ns_BSTValueEventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_DirectionalHitIndicatorResultEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent(void* apArg1, int apArg2)
{
    BSTValueEventSource_DirectionalHitIndicatorResultEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x140a29990
namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_HUDModeEvent_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_HUDModeEvent_scalar_deleting_dtor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_HUDModeEvent_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDModeEvent = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_scalar_deleting_dtor

// @f4 0x140a29a00
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {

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


// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Global event source singleton (BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>):
// listens for the kill-singletons event; the instance pointer is cleared on destruction.
class HitIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    HitIndicatorEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(uint32_t flags);

    uint64_t unk08;
    uint8_t source[0x58];  // 0x10
};

extern HitIndicatorEventSource* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;

void BSTEventSource_dtor_DirectionalHitIndicatorResultEvent(void* source);

// Deleting destructor: tears down the source, the sink base, clears the instance pointer and frees when asked to.
HitIndicatorEventSource* HitIndicatorEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(uint32_t flags)
{
    BSTEventSource_dtor_DirectionalHitIndicatorResultEvent(source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a29a70
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_DirectionalHitIndicatorResultEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent(uint32_t flags)
{
    BSTEventSource_DirectionalHitIndicatorResultEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x140a29ae0
namespace ns_HUDDirectionalHitIndicatorDataArray_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, void* c);

// A BSTArray holder: the allocator occupies offset 0, the lock at 0x10.
class HUDDirectionalHitIndicatorDataArray : public BSTArrayHeapAllocator {
public:
    BSSpinLock lock;

    HUDDirectionalHitIndicatorDataArray* HUDDirectionalHitIndicatorDataArray_scalar_deleting_dtor(uint32_t flags);
};

HUDDirectionalHitIndicatorDataArray* HUDDirectionalHitIndicatorDataArray::HUDDirectionalHitIndicatorDataArray_scalar_deleting_dtor(uint32_t flags) {
    if (data != 0) {
        Deallocate();
        lock.owningThread = 0;
    }
    BSTArrayBase_dtor(&lock);
    BSTArrayHeapAllocator_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_HUDDirectionalHitIndicatorDataArray_scalar_deleting_dtor

// @f4 0x140a29b60
namespace ns_HUDDirectionalHitIndicatorDataModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDDirectionalHitIndicatorDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDDirectionalHitIndicatorDataModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDDirectionalHitIndicatorDataModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDDirectionalHitIndicatorDataModel_scalar_deleting_dtor

// @f4 0x140a29bc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_Add {
// BSTEventSink<HUDModeEvent>  // src: PDB 1.10.155
struct HUDModeEvent;
struct BSTEventSink;

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct SinkArray
{
    BSTEventSink** pBuffer; // +0x00
    uint32_t iAllocSize;    // +0x08
    uint32_t pad;           // +0x0c
    BSTArrayBase base;      // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    SinkArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, HeapAllocatorFunctor* functor, uint32_t allocSize, uint32_t itemSize);

// BSTArray<BSTEventSink<HUDModeEvent> *,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_Add(SinkArray* array, BSTEventSink** aValue)
{
    HeapAllocatorFunctor functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = array;
    uint32_t index = BSTArrayBase_AddUninitialized(&array->base, &functor, array->iAllocSize, 8u);
    if (index != 0xFFFFFFFFu)
    {
        BSTEventSink** dest = &array->pBuffer[index];
        if (dest != nullptr)
            *dest = *aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a29c20  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a29c80  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_DirectionalHitIndicatorResultEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_DirectionalHitIndicatorResultEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a29ce0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_uint64_BSPointerHandle {
// BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215 {
    BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::Add(const BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215*>(data)[index]) BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_uint64_BSPointerHandle

// @f4 0x140a29d40  bscore/BSTArray.inl:584
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_Add {
// HUDDirectionalHitIndicatorData
struct HUDDirectionalHitIndicatorData {
    HUDDirectionalHitIndicatorData(const HUDDirectionalHitIndicatorData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint64_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint8_t value4;
};

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDDirectionalHitIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDDirectionalHitIndicatorDataArray::Add(const HUDDirectionalHitIndicatorData& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDDirectionalHitIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDDirectionalHitIndicatorData*>(data)[index]) HUDDirectionalHitIndicatorData(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_Add

// @f4 0x140a29dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDModeEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDModeEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDModeEvent

// @f4 0x140a29e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a29e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_DirectionalHitIndicatorResultEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTEventSink_DirectionalHitIndicatorResultEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a29e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_uint64_Actor {
// A BSTArray of 0x10-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray10 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_uint64(HeapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace ns_BSTArray_AddUninitialized_uint64_Actor

// @f4 0x140a29ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDDirectionalHitIndicatorData {
// A BSTArray of 0x18-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray18 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDDirectionalHitIndicatorData(HeapArray18* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_HUDDirectionalHitIndicatorData

// @f4 0x140a29f10  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent {
extern __int64 BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern __int64 BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(__int64, __int64);
__int64 BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(__int64, __int64);
void BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);

void BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    BSSpinLock_Lock(ptr, 0);
    if (*(unsigned char*)(obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(value2, value);
        value3 = BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
            BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = value3;
        }
        BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
            BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = value5;
        }
        BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            BSTArrayHeapAllocator_Deallocate((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        BSTArrayBase_dtor((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    BSTArrayHeapAllocator_dtor(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)(ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)(ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)(ptr + 4));
    }
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent

// @f4 0x140a2a070  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDModeEvent;  // BSTEventSink<HUDModeEvent>

// BSTArray<BSTEventSink<HUDModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDModeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a2a0a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a0d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a100  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_uint64_Actor {
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215;  // BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>

// BSTArray<BSTTuple<unsigned___int64,BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>>, BSTArrayHeapAllocator>
struct BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUInt64BSPointerHandleActorBSUntypedPointerHandle215Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_uint64_Actor

// @f4 0x140a2a130  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_Clear {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HUDDirectionalHitIndicatorDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_Clear

// @f4 0x140a2a160  bscore/BSTOptional.h:187
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ClearValue {
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void BSTOptional_HUDDirectionalHitIndicatorDataArray_ClearValue(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        BSTArrayBase_dtor(&optional->array);
        BSTArrayHeapAllocator_dtor(&optional->array);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ClearValue

// @f4 0x140a2a240  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_HUDDirectionalHitIndicatorData {
struct ObjectHandle {
    unsigned int value;
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}
};
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;

struct HUDDirectionalHitIndicatorData {
    void* indicator;
    float amount;
    float direction;
    ObjectHandle handle;
    bool active;

    HUDDirectionalHitIndicatorData() : indicator(0), amount(0.0f), handle(BSUntypedPointerHandle_21_5_hNull), active(true) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140a2a240
void BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    HUDDirectionalHitIndicatorData* next = static_cast<HUDDirectionalHitIndicatorData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) HUDDirectionalHitIndicatorData;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_HUDDirectionalHitIndicatorData

// @f4 0x140a2a280  bscore/BSTOptional.h:348
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_Create {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalPlacedF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(OptionalPlacedF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_HUDDirectionalHitIndicatorDataArray_Create(OptionalPlacedF18* optional)
{
    if (optional) {
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_Create

// @f4 0x140a2a330  bscore/BSTOptional.h:368
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_DestructValue {
// A BSTArray on the engine heap (items need no destructor).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one (+0x18).
struct OptionalPlainHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Frees the
// array's block, runs its base destructors and marks the optional empty.
void BSTOptional_HUDDirectionalHitIndicatorDataArray_DestructValue(OptionalPlainHeapArray* optional)
{
    PlainHeapArray* array = &optional->array;
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
    optional->present = false;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_DestructValue

// @f4 0x140a2a370  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_HUDDirectionalHitIndicatorData {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x18 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_HUDDirectionalHitIndicatorData(HeapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), aiReserveSize, 0x18);
}
}   // namespace ns_BSTArray_InitialReserve_HUDDirectionalHitIndicatorData

// @f4 0x140a2a3b0  bscore/BSTOptional.h:306
// src: reasoned name. What the check fills in (unused here).
struct CheckScratch {
    void* value;  // 00
};

// src: reasoned name. A checker enabled by the flag at +0x18.
struct EnabledChecker {
    char unk00[0x18];
    bool enabled;  // 18
};

bool CompareArrays_HUDDirectionalHitIndicatorData(void* subject, EnabledChecker* checker, CheckScratch* scratch);  // the check

// src: reasoned name (one instance of a template). Whether the checker is enabled and the subject passes its check.
bool BSTOptional_HUDDirectionalHitIndicatorDataArray_IsEqualValue(EnabledChecker* checker, void* subject)
{
    if (checker->enabled) {
        CheckScratch scratch;
        if (CompareArrays_HUDDirectionalHitIndicatorData(subject, checker, &scratch)) {
            return true;
        }
    }
    return false;
}

// @f4 0x140a2a3e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDModeEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_HUDModeEvent() {
    if (BSTSingletonSDMBase_pinstanceS_HUDModeEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDModeEvent

// @f4 0x140a2a410  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a440  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_DirectionalHitIndicatorResultEvent {
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent->~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a470  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDModeEvent {
// BSTGlobalEvent::EventSource<HUDModeEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDModeEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDModeEvent();
};

extern BSTGlobalEvent_EventSourceHUDModeEvent* BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDModeEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDModeEvent>>>>
struct BSTGlobalEvent_EventSourceHUDModeEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDModeEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global) {
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global->~BSTGlobalEvent_EventSourceHUDModeEvent();
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDModeEvent

// @f4 0x140a2a4a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventDirectionalHitIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a4d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_DirectionalHitIndicatorResultEvent {
// BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent>>>>
struct BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent->~BSTGlobalEvent_EventSourceDirectionalHitIndicatorResultEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a500  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkHUDModeEvent;  // BSTEventSink<HUDModeEvent>

// BSTArray<BSTEventSink<HUDModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDModeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDModeEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140a2a530  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventDirectionalHitIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a560  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_DirectionalHitIndicatorResultEvent {
struct BSTEventSinkDirectionalHitIndicatorResultEvent;  // BSTEventSink<DirectionalHitIndicatorResultEvent>

// BSTArray<BSTEventSink<DirectionalHitIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDirectionalHitIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDirectionalHitIndicatorResultEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDirectionalHitIndicatorResultEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a2a590  bscore/bstevent.h:207
namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_Notify {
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

    void BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DirectionalHitIndicatorResultEvent_Notify(const UnknownEvent* arEvent)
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
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_Notify

// @f4 0x140a2a9c0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct HUDModeEvent;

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

extern BSTGlobalEvent::EventSource<HUDModeEvent >* BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDModeEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global) {
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDModeEvent_ProcessEvent

// @f4 0x140a2aa00  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class DirectionalHitIndicatorResultEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<DirectionalHitIndicatorResultEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2aa40  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_DirectionalHitIndicatorResultEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class DirectionalHitIndicatorResultEvent;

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

extern BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<DirectionalHitIndicatorResultEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2aaf0  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_QHasValue {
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

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_DirectionalHitIndicatorResultEvent_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_DirectionalHitIndicatorResultEvent_QHasValue

// @f4 0x140a2ac40  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDModeEvent_RegisterSink {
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
void BSTEventSource_HUDModeEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDModeEvent_RegisterSink

// @f4 0x140a2adf0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_DirectionalHitIndicatorResultEvent {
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
void BSTEventSource_RegisterSink_DirectionalHitIndicatorResultEvent(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_DirectionalHitIndicatorResultEvent

// @f4 0x140a2afa0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140a2b000  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2b060  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_DirectionalHitIndicatorResultEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x140a2b0c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_HUDDirectionalHitIndicatorData {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x18-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize_HUDDirectionalHitIndicatorData(HeapArrayForResize* array, uint32_t aiAllocSize)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&(*array), allocator, capacity, aiAllocSize, 0x18);
}
}   // namespace ns_BSTArray_SetAllocSize_HUDDirectionalHitIndicatorData

// @f4 0x140a2b100  bscore/BSTArray.inl:380
namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_SetSize {
struct HUDDirectionalHitIndicatorData;  // HUDDirectionalHitIndicatorData
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<HUDDirectionalHitIndicatorData, BSTArrayHeapAllocator>
struct HUDDirectionalHitIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_HUDDirectionalHitIndicatorData(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool HUDDirectionalHitIndicatorDataArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(HUDDirectionalHitIndicatorData) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(HUDDirectionalHitIndicatorData) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_HUDDirectionalHitIndicatorData(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_HUDDirectionalHitIndicatorData(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_SetSize

// @f4 0x140a2b1a0  bscore/BSTOptional.h:242
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValue {
// src: reasoned name. An optional value (0x18 bytes) with its flag at +0x18.
struct ExchangedOptional {
    char value[0x18];  // 00
    bool present;      // 18
};

void BSTArray_CopyTo_HUDDirectionalHitIndicatorData(void* target, ExchangedOptional* optional);  // copies the held value out
void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(ExchangedOptional* optional, void* source);  // constructs the value from the source

// src: reasoned name (one instance of a template). When a value is held, copies it out to the target; otherwise
// constructs it from the target and marks it held.
void BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValue(ExchangedOptional* optional, void* arValue)
{
    if (optional->present) {
        BSTArray_CopyTo_HUDDirectionalHitIndicatorData(arValue, optional);
    } else {
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValue

// @f4 0x140a2b270  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_SetValueIfDifferent_DirectionalHitIndicatorResultEvent {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0x28.
struct LockedValueOwner28 {
    void* vtable;          // 00
    char value[0x20];      // 08
    BSSpinLock lock;       // 28
};

bool BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent(LockedValueOwner28* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_SetValueIfDifferent_DirectionalHitIndicatorResultEvent(LockedValueOwner28* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_HUDDirectionalHitIndicatorDataArray_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_DirectionalHitIndicatorResultEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_SetValueIfDifferent_DirectionalHitIndicatorResultEvent

// @f4 0x140a2b300  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDModeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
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
            BSTArray_BSTEventSink_HUDModeEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDModeEvent_UnregisterSink

// @f4 0x140a2b4a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_DirectionalHitIndicatorResultEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_DirectionalHitIndicatorResultEvent

// @f4 0x142a79880  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a798b0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDDirectionalHitIndicatorDataModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a798c0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a79910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79930  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79940  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDDirectionalHitIndicatorDataModel {
extern float DEG_1_HUDDirectionalHitIndicatorDataModel;
extern float real_41700000;
extern float DEG_15_HUDDirectionalHitIndicatorDataModel;

void init_DEG_15_HUDDirectionalHitIndicatorDataModel()
{
	DEG_15_HUDDirectionalHitIndicatorDataModel = real_41700000 * DEG_1_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_DEG_15_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79960  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDDirectionalHitIndicatorDataModel {
extern float DEG_TO_RAD_HUDDirectionalHitIndicatorDataModel;
extern float DEG_1_HUDDirectionalHitIndicatorDataModel;

void init_DEG_1_HUDDirectionalHitIndicatorDataModel()
{
    DEG_1_HUDDirectionalHitIndicatorDataModel = DEG_TO_RAD_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_DEG_1_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79980  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDDirectionalHitIndicatorDataModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDDirectionalHitIndicatorDataModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDDirectionalHitIndicatorDataModel, 0);
}

// @f4 0x142a79990  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel {
extern float fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
extern float fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;

float init_bhkConvert_fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel()
{
    fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel = 1.0f / fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
    return 1.0f / fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a799b0  bspathfinding/MovementDefines.h:247
extern float DEG_15_HUDDirectionalHitIndicatorDataModel;
extern float fMaxAngleToConsiderForwardC_HUDDirectionalHitIndicatorDataModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDDirectionalHitIndicatorDataModel()
{
    fMaxAngleToConsiderForwardC_HUDDirectionalHitIndicatorDataModel = DEG_15_HUDDirectionalHitIndicatorDataModel;
}

// @f4 0x142a799d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDDirectionalHitIndicatorDataModel {
extern float DEG_1_HUDDirectionalHitIndicatorDataModel;
extern float fSmallAngleS_HUDDirectionalHitIndicatorDataModel;

void init_Movement_Constants_fSmallAngleS_HUDDirectionalHitIndicatorDataModel()
{
    fSmallAngleS_HUDDirectionalHitIndicatorDataModel = DEG_1_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a799f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDDirectionalHitIndicatorDataModel {
extern float DEG_1_HUDDirectionalHitIndicatorDataModel;
extern float fSmallAngleSpeedS_HUDDirectionalHitIndicatorDataModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDDirectionalHitIndicatorDataModel()
{
    fSmallAngleSpeedS_HUDDirectionalHitIndicatorDataModel = DEG_1_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79a70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel {
extern float fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;
extern float vBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDDirectionalHitIndicatorDataModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDDirectionalHitIndicatorDataModel;

void init_bhkConvert_vBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel()
{
	vBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel = fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;
	vBS2HkScaleSC_m128_f32_1_HUDDirectionalHitIndicatorDataModel = fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;
	vBS2HkScaleSC_m128_f32_2_HUDDirectionalHitIndicatorDataModel = fBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDDirectionalHitIndicatorDataModel

// @f4 0x142a79aa0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel {
extern float fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
extern float vHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDDirectionalHitIndicatorDataModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDDirectionalHitIndicatorDataModel;

void init_bhkConvert_vHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel()
{
	vHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel = fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
	vHk2BSScaleSC_m128_f32_1_HUDDirectionalHitIndicatorDataModel = fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
	vHk2BSScaleSC_m128_f32_2_HUDDirectionalHitIndicatorDataModel = fHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDDirectionalHitIndicatorDataModel

// @f4 0x142bc87a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDDirectionalHitIndicatorDataModel

// @f4 0x142bc8800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDDirectionalHitIndicatorDataModel

// @f4 0x142bc8810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDDirectionalHitIndicatorDataModel

// @f4 0x142bc8820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDDirectionalHitIndicatorDataModel
