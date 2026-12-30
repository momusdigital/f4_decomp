// Functions of game/ai/PlayerRegionState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <new>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSReadWriteLock.h"

// @f4 0x140f01870  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerRegionState_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerRegionState_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerRegionState_lambda_3917b636_operator_call

// @f4 0x140f018c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerRegionState_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PlayerRegionState_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PlayerRegionState_lambda_4b841932_operator_call

// @f4 0x140f01a00  game/ai/PlayerRegionState.cpp:63
namespace ns_PlayerRegionState_dtor {
uint64_t BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(uint64_t, uint64_t);
uint64_t PlayerRegionState_Data_dtor(uint64_t);
uint64_t BSTEventSource_BGSActorCellEvent_UnregisterSink(uint64_t, uint64_t);

extern unsigned char PlayerRegionState_vftable_BGSActorCellEvent[];
extern unsigned char PlayerRegionState_vftable_BGSHotloadCompletedEvent[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern unsigned char BSTEventSink_BGSHotloadCompletedEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern unsigned char BSTEventSink_BGSActorCellEvent_vftable[];

uint64_t PlayerRegionState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(PlayerRegionState_vftable_BGSActorCellEvent);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(PlayerRegionState_vftable_BGSHotloadCompletedEvent);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    BSTEventSource_BGSHotloadCompletedEvent_UnregisterSink(value3, self + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x70);
    if (value5 == 0) {
        const uint64_t callResult2 = PlayerRegionState_Data_dtor(self + 0x18);
        BSTSingletonSDMBase_pinstanceS_PlayerRegionState = 0;
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSHotloadCompletedEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSActorCellEvent_vftable);
        return reinterpret_cast<uintptr_t>(BSTEventSink_BGSActorCellEvent_vftable);
    }
    const uint64_t callResult2 = BSTEventSource_BGSActorCellEvent_UnregisterSink(value5, self);
    PlayerRegionState_Data_dtor(self + 0x18);
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState = 0;
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSHotloadCompletedEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSActorCellEvent_vftable);
    return reinterpret_cast<uintptr_t>(BSTEventSink_BGSActorCellEvent_vftable);
}
}   // namespace ns_PlayerRegionState_dtor

// @f4 0x140f01c20  game/ai/PlayerRegionState.cpp:343
namespace ns_PlayerRegionState_GetRegionSoundsCopy {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class TableVisitor;

// A BSTArray of 16-byte entries.
class Data : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void BSTArray_CopyTo_TESRegionSound(TableVisitor& visitor) throw();
};

// src: reasoned name. An object that keeps a BSTArray of 16-byte entries at +0x18 behind a reader/writer lock
// at +0x68 (the same shape as the locked entry list of the 0x140510000 block, other offsets).
class PlayerRegionState {
public:
    void PlayerRegionState_GetRegionSoundsCopy(TableVisitor& visitor);

    char unk00[0x18];
    Data entries;  // 18
    char unk30[0x38];
    BSReadWriteLock lock;     // 68
};

// Visits every entry while holding the read lock.
void PlayerRegionState::PlayerRegionState_GetRegionSoundsCopy(TableVisitor& arOutSounds)
{
    BSAutoReadLock locker(&lock);
    entries.BSTArray_CopyTo_TESRegionSound(arOutSounds);
}
}   // namespace ns_PlayerRegionState_GetRegionSoundsCopy

// @f4 0x140f023a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerRegionState_lambda_fe015366_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PlayerRegionState_lambda_fe015366_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerRegionState_lambda_fe015366_operator_call

// @f4 0x140f02420  bsmain/BSQueuedResourceCollection.h:216
extern "C" {
    extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, void* item, uint32_t id);
}

struct PendingItem {
    void* item;
};

struct Source {
    uint32_t id;
};

bool PlayerRegionState_lambda_5475a809_operator_call(Source* self, PendingItem* pending)
{
    void* item = pending->item;
    uint32_t id = self->id;
    if (!item) return false;
    BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB)[0x200], item, id);
    return false;
}

// @f4 0x140f024b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerRegionState_lambda_4afbf95b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerRegionState_lambda_4afbf95b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerRegionState_lambda_4afbf95b_operator_call

// @f4 0x140f024d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerRegionState_lambda_4afbf95b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool PlayerRegionState_lambda_4afbf95b_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_PlayerRegionState_lambda_4afbf95b_helper_func_cdecl

// @f4 0x140f02520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerRegionState_lambda_917d5d84_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerRegionState_lambda_917d5d84_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerRegionState_lambda_917d5d84_operator_call

// @f4 0x140f02570  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerRegionState_lambda_917d5d84_helper_func_cdecl {
struct Asset
{
    void* vtable;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

struct AssetRegistry;
struct AssetManager
{
    unsigned char managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->flags & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->flags;
    }
}

bool PlayerRegionState_lambda_917d5d84_helper_func_cdecl(Asset* const& aHandle)
{
    NotifyChangedAsset(aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_PlayerRegionState_lambda_917d5d84_helper_func_cdecl

// @f4 0x140f02640  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TESRegionSound {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_TESRegionSound(const Unknown_Array* source, Unknown_Array* arDestArray)
{
    bool result = true;
    if (arDestArray->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            arDestArray->Data()[i++] = item;
        }
        arDestArray->BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (arDestArray->capacity >= source->size || arDestArray->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = arDestArray->size;
        for (auto& item : *source) {
            if (i < count) {
                arDestArray->Data()[i] = item;
                ++i;
            } else {
                arDestArray->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_TESRegionSound

// @f4 0x140f027d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESRegion {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

struct TESRegionPointList;  // src: PDB 1.10.155

// One entry in the region's point-list chain. src: PDB 1.10.155
struct RegionPointEntry {
    TESRegionPointList* pointList;  // +0x00
    RegionPointEntry* next;         // +0x08
};

// TESRegion  src: PDB 1.10.155
struct TESRegion {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    char pad0[0x10];
    uint32_t flags;  // +0x10
    char pad14[0x14];
    RegionPointEntry* pointLists;  // +0x28
};

// TESRegionPointList::IsInsideRegion  src: PDB 1.10.155
extern "C" bool TESRegionPointList_IsInsideRegion(TESRegionPointList* pointList, const void* testPoint);

// The array of regions to test. src: PDB 1.10.155
struct RegionArray {
    TESRegion** data;  // +0x00
    char pad08[8];     // +0x08
    uint32_t size;     // +0x10
};

// BSTArrayConstIterator<TESRegion*>  src: PDB 1.10.155
struct RegionIterator {
    TESRegion* operator*() const { return *p; }
    void operator++() { ++p; }
    bool operator!=(const RegionIterator& other) const { return p != other.p; }

    TESRegion** p;
};

// `anonymous namespace'::RegionSetIntersectTester  src: PDB 1.10.155
struct RegionSetIntersectTester {
    const void* testPoint;  // +0x00
    bool bInsideARegion;    // +0x08
};

// BSTArray<TESRegion*,BSTArrayHeapAllocator>::ForEach<RegionSetIntersectTester>  // src: PC_PDB_2019 0x140f027d0
BSContainer::ForEachResult BSTArray_ForEach_TESRegion(RegionArray* array, RegionSetIntersectTester* functor)
{
    RegionIterator it;
    TESRegion** end;
    if (array->size == 0)
        it.p = nullptr;
    else
        it.p = array->data;
    if (array->size == 0)
        end = nullptr;
    else
        end = array->data + array->size;
    if (it.p != end)
    {
        BSContainer::ForEachResult result;
        do
        {
            if (!(*it)->IsDeleted())
            {
                RegionPointEntry* entry = (*it)->pointLists;
                if (!functor->bInsideARegion)
                {
                    do
                    {
                        if (entry == nullptr)
                            break;
                        if (entry->next == nullptr && entry->pointList == nullptr)
                            break;
                        functor->bInsideARegion = TESRegionPointList_IsInsideRegion(entry->pointList, functor->testPoint);
                        entry = entry->next;
                    } while (!functor->bInsideARegion);
                }
            }
            result = (functor->bInsideARegion == false) ? BSContainer::kContinue : BSContainer::kStop;
            if (result != BSContainer::kContinue)
                break;
            ++it;
        } while (it.p != end);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_TESRegion

// @f4 0x140f02a40
namespace ns_PlayerRegionState_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PlayerRegionState;

void PlayerRegionState_dtor(PlayerRegionState* object);  // PlayerRegionState's destructor

// src: RTTI (slot 0 of PlayerRegionState's vtable, .?AVPlayerRegionState@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PlayerRegionState* object, unsigned int flags)
{
    PlayerRegionState_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PlayerRegionState_scalar_deleting_dtor

// @f4 0x140f02aa0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_Add {
// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct TESRegion;  // src: PDB 1.10.155

// BSTArray<TESRegion*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct RegionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A manually built allocator functor: vftable pointer followed by the owning array.  // src: PDB 1.10.155
struct AllocatorFunctorStorage {
    const unsigned char* vftable;
    RegionArray* allocator;
};

// BSTArray<TESRegion*, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_TESRegion_BSTArrayHeapAllocator_Add(RegionArray* pArray, TESRegion* const* aValue)
{
    AllocatorFunctorStorage functor;
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = pArray;

    uint32_t index = pArray->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        pArray->allocator.capacity, sizeof(TESRegion*));

    if (index != 0xFFFFFFFFu) {
        TESRegion** dest = reinterpret_cast<TESRegion**>(
            reinterpret_cast<char*>(pArray->allocator.data) + index * sizeof(TESRegion*));
        if (dest != nullptr) {
            *dest = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_Add

// @f4 0x140f02b00  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_AddUninitialized {
struct TESRegion;  // TESRegion

// BSTArray<TESRegion*, BSTArrayHeapAllocator>
struct TESRegionPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESRegionPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESRegion*));
}
}   // namespace ns_BSTArray_TESRegion_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140f02ba0  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_TESRegionSound_BSTArrayHeapAllocator_SetSize

// @f4 0x142aacf60  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerRegionState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerRegionState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerRegionState);
}

// @f4 0x142aacf90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerRegionState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aacfa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState

// @f4 0x142aacfb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState

// @f4 0x142aacfc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState

// @f4 0x142aacfd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState

// @f4 0x142aacfe0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState

// @f4 0x142aacff0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PlayerRegionState {
extern float DEG_1_PlayerRegionState;
extern float real_41700000;
extern float DEG_15_PlayerRegionState;

void init_DEG_15_PlayerRegionState()
{
	DEG_15_PlayerRegionState = real_41700000 * DEG_1_PlayerRegionState;
}
}   // namespace ns_init_DEG_15_PlayerRegionState

// @f4 0x142aad010  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PlayerRegionState;
extern float DEG_1_PlayerRegionState;

void init_DEG_1_PlayerRegionState()
{
    DEG_1_PlayerRegionState = DEG_TO_RAD_PlayerRegionState;
}

// @f4 0x142aad030  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PlayerRegionState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerRegionState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerRegionState, 0);
}

// @f4 0x142aad040  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerRegionState {
extern float fHk2BSScaleSC_PlayerRegionState;
extern float fBS2HkScaleSC_PlayerRegionState;

float init_bhkConvert_fBS2HkScaleSC_PlayerRegionState()
{
    fBS2HkScaleSC_PlayerRegionState = 1.0f / fHk2BSScaleSC_PlayerRegionState;
    return 1.0f / fHk2BSScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerRegionState

// @f4 0x142aad060  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState {
extern float DEG_15_PlayerRegionState;
extern float fMaxAngleToConsiderForwardC_PlayerRegionState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState()
{
    fMaxAngleToConsiderForwardC_PlayerRegionState = DEG_15_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerRegionState

// @f4 0x142aad080  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerRegionState {
extern float DEG_1_PlayerRegionState;
extern float fSmallAngleS_PlayerRegionState;

void init_Movement_Constants_fSmallAngleS_PlayerRegionState()
{
    fSmallAngleS_PlayerRegionState = DEG_1_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerRegionState

// @f4 0x142aad0a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState {
extern float DEG_1_PlayerRegionState;
extern float fSmallAngleSpeedS_PlayerRegionState;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState()
{
    fSmallAngleSpeedS_PlayerRegionState = DEG_1_PlayerRegionState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerRegionState

// @f4 0x142aad0c0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerRegionState {
extern float fBS2HkScaleSC_PlayerRegionState;
extern float vBS2HkScaleSC_PlayerRegionState;
extern float vBS2HkScaleSC_m128_f32_1_PlayerRegionState;
extern float vBS2HkScaleSC_m128_f32_2_PlayerRegionState;

void init_bhkConvert_vBS2HkScaleSC_PlayerRegionState()
{
	vBS2HkScaleSC_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
	vBS2HkScaleSC_m128_f32_1_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
	vBS2HkScaleSC_m128_f32_2_PlayerRegionState = fBS2HkScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerRegionState

// @f4 0x142aad0f0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerRegionState {
extern float fHk2BSScaleSC_PlayerRegionState;
extern float vHk2BSScaleSC_PlayerRegionState;
extern float vHk2BSScaleSC_m128_f32_1_PlayerRegionState;
extern float vHk2BSScaleSC_m128_f32_2_PlayerRegionState;

void init_bhkConvert_vHk2BSScaleSC_PlayerRegionState()
{
	vHk2BSScaleSC_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
	vHk2BSScaleSC_m128_f32_1_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
	vHk2BSScaleSC_m128_f32_2_PlayerRegionState = fHk2BSScaleSC_PlayerRegionState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerRegionState

// @f4 0x142be4400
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

// @f4 0x142be4460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerRegionState

// @f4 0x142be4470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerRegionState

// @f4 0x142be4480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerRegionState

// @f4 0x142be4490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerRegionState

// @f4 0x142be44a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerRegionState
