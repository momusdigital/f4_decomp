// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BlockPipboyOpeningEvent.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "shared/RefCounted.h"
#include "shared/RolloverSuppressedEvent.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/ScrapHeap.h"
#include "types/BSFixedStringCS.h"
#include "types/InventoryItemDisplayData.h"
#include "enums/BSEventNotifyControl.h"
#include "types/IMultiActivateUser.h"

// @f4 0x140aa08d0  game/interface/InventoryUserUIInterface.h:74
namespace ns_InventoryUserUIInterfaceEntry_AddStackID {
// BSTArrayBase::InsertUninitialized, bound by address (the shared BSTArrayBase does not declare it yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    bool BSTArrayBase_InsertUninitialized(const IAllocatorFunctor& arFunctor, void* apBuffer, unsigned int auiAllocSize, unsigned int auiIndex,
                       unsigned int auiElemSize) throw();
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
    unsigned int GetCapacity() const { return capacity & 0x7fffffffu; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->GetData())[i]; }
    void Insert(unsigned int auiIndex, const T& arValue) {
        if (BSTArrayBase_InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->GetData(), this->GetCapacity(), auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->GetData())[auiIndex]) T(arValue);
    }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T, class Allocator>
__forceinline unsigned int BinarySearch(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    bool bFound = false;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
            if (!(arValue > element)) {
                if (element > arValue) {
                    high = middle - 1;
                } else {
                    index = middle;
                    bFound = true;
                }
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    return bFound ? index : ~0u;
}

template <class T, class Allocator>
__forceinline unsigned int SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

namespace InventoryInterface {
struct Handle {
    unsigned int id;
};
}

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
    void AddStackID(unsigned int auiStackID);
};

// src: PC_PDB_2019 0x140aa08d0
void InventoryUserUIInterfaceEntry::AddStackID(unsigned int auiStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(auiStackID);
    if (BinarySearch(usStackIndexA, usStackID) == ~0u)
        SortedInsert(usStackIndexA, usStackID);
}
}   // namespace ns_InventoryUserUIInterfaceEntry_AddStackID

// @f4 0x140aa0a60  bscore/BSTArray.inl:731
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize2(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x2);
}

// @f4 0x140aa0aa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InvInterfaceStateChangeEvent {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInvInterfaceStateChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_InvInterfaceStateChangeEvent

// @f4 0x140aa0ae0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_OpenContainerMenuEventData {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOpenContainerMenuEventDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace ns_BSTArray_AddUninitialized_OpenContainerMenuEventData

// @f4 0x140aa0b20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa0b60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_IsPipboyActiveEvent {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140aa0ba0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_RolloverSuppressedEvent {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa0be0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_BlockPipboyOpeningEvent {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_BlockPipboyOpeningEvent

// @f4 0x140aa0c20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_IsPipboyActiveEvent {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_IsPipboyActiveEvent

// @f4 0x140aa0c60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MenuModeChangeEvent {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MenuModeChangeEvent

// @f4 0x140aa0ca0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_QuickContainerStateRequiresUpdate {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140aa0ce0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_RolloverSuppressedEvent {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_RolloverSuppressedEvent

// @f4 0x140aa0d20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDQuickContainerDataModel {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_InventoryUserUIInterfaceEntry(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDQuickContainerDataModel

// @f4 0x140aa0d60  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSInventoryItem_Stack {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSTSmallArray(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSInventoryItem_Stack

// @f4 0x140aa0da0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_InventoryItemDisplayData {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize18(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x80)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_InventoryItemDisplayData

// @f4 0x140aa0de0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 120); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Allocate

// @f4 0x140aa0df0  bscore/BSTSmallArray.inl:36
namespace ns_BSTSmallArrayHeapAllocator_120_Allocate {
void BSTSmallArrayHeapAllocatorCore_Allocate(void*, void*, void*, int);

void BSTSmallArrayHeapAllocator_120_Allocate(void* apArg1, void* auiMinNewSize, void* auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Allocate(apArg1, auiMinNewSize, auiElemSize, 0x78);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_120_Allocate

// @f4 0x140aa0e00  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent {
struct BlockPipboyOpeningEvent {
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void* table, char* name);
void BSTEventSource_BlockPipboyOpeningEvent_Notify(Registry* registry, BlockPipboyOpeningEvent* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        BlockPipboyOpeningEvent request;
        request.OptionalValue_AlignedBuffer = object->value;
        request.OptionalValue_hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_BlockPipboyOpeningEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent->registry, &request);
    } else {
        BlockPipboyOpeningEvent request;
        request.OptionalValue_hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_BlockPipboyOpeningEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent

// @f4 0x140aa1050  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent {
struct RolloverSuppressedEvent {
    uint8_t OptionalValue_AlignedBuffer;
    uint8_t OptionalValue_hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(void* table, char* name);
void BSTEventSource_RolloverSuppressedEvent_Notify(Registry* registry, RolloverSuppressedEvent* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        RolloverSuppressedEvent request;
        request.OptionalValue_AlignedBuffer = object->value;
        request.OptionalValue_hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_RolloverSuppressedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->registry, &request);
    } else {
        RolloverSuppressedEvent request;
        request.OptionalValue_hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_RolloverSuppressedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent

// @f4 0x140aa1120  bscore/BSTArray.inl:1188
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Clear {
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

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Clear(SmallArray8* array, bool abFreeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (abFreeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140aa1160  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_InvInterfaceStateChangeEvent {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_InvInterfaceStateChangeEvent

// @f4 0x140aa1190  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_OpenContainerMenuEventData {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_OpenContainerMenuEventData

// @f4 0x140aa11c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa11f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_IsPipboyActiveEvent {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_IsPipboyActiveEvent

// @f4 0x140aa1220  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_RolloverSuppressedEvent {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa1250  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_BlockPipboyOpeningEvent {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_BlockPipboyOpeningEvent

// @f4 0x140aa1280  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkIsPipboyActiveEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140aa12b0  bscore/BSTArray.inl:1188
struct Buffer
{
    void* data;
    uint64_t capacity;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(Buffer* buffer);

void BSTArray_Clear_QuickContainerStateRequiresUpdate(Buffer* buffer, bool release)
{
    if (buffer->data)
    {
        if (release)
            BSTArrayHeapAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}

// @f4 0x140aa12e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_RolloverSuppressedEvent {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRolloverSuppressedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_RolloverSuppressedEvent

// @f4 0x140aa1310  bscore/BSTArray.inl:1188
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_HUDQuickContainerDataModel(bool enable);
};

void NiCamera::BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_HUDQuickContainerDataModel(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}

// @f4 0x140aa1340  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_Clear {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatTESFormArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_Clear

// @f4 0x140aa1370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSInventoryItem_Stack {
// src: PC_PDB_2019 0x140aa1370
// void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::Clear(bool abFreeMemory) (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its
// small array) and, when asked, frees the scrap storage.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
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

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template void BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_BGSInventoryItem_Stack

// @f4 0x140aa1410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MultiActivateManager {
extern "C" void BSTArray_DestructItems_MultiActivateManager(void* self, uint32_t a, uint32_t b);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x78];
    uint32_t count88;
};

extern "C" void BSTArray_Clear_MultiActivateManager(Cls* self, uint8_t abFreeMemory)
{
    void* p;
    if (self->flags & 0x80000000U) {
        p = &self->data;
    } else {
        p = self->data;
    }
    if (p != nullptr) {
        BSTArray_DestructItems_MultiActivateManager(self, 0, self->count88);
        if (abFreeMemory != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->count88 = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MultiActivateManager

// @f4 0x140aa1550  bscore/BSTOptional.h:187
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTOptional_MultiActivateManager_ButtonInfo_ClearValue(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}

// @f4 0x140aa1570  bscore/BSTOptional.h:187
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class HandleRefObjectPart {
public:
    virtual ~HandleRefObjectPart();
    virtual void DeleteThis();

    long refCountAndFlags;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    HandleRefObjectPart handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTOptional_ClearValue(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            HandleRefObjectPart* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->refCountAndFlags, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}

// @f4 0x140aa15e0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_BlockPipboyOpeningEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ClearValue

// @f4 0x140aa16f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ClearValue {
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

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_RolloverSuppressedEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ClearValue

// @f4 0x140aa1760  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_InventoryItemDisplayData {

extern InventoryItemDisplayData* InventoryItemDisplayData_ctor_InventoryUserUIInterface(InventoryItemDisplayData*);


template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140aa1760
void BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        if (next)
            InventoryItemDisplayData_ctor_InventoryUserUIInterface(next);
}
}   // namespace ns_BSTArray_ConstructDefaultItems_InventoryItemDisplayData

// @f4 0x140aa18e0  bscore/BSTOptional.h:358
namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_Create {
// addr: 0x140aa18e0
// src: reasoned name, PC_PDB_2019 0x140aa18e0

extern "C" char str_empty[];
extern "C" bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void* apString, const char* apText, unsigned __int64 auiLength);


struct ButtonInfo
{
    char* pString;
    unsigned short uiLength;
    unsigned short uiCapacity;
    RefCounted* pObject;
    unsigned int uiValue;
    bool bFlag;
};

struct BSTOptional
{
    ButtonInfo value;
    bool hasValue;
};

void BSTOptional_MultiActivateManager_ButtonInfo_Create(BSTOptional* self, const ButtonInfo& arValue)
{
    if (self) {
        ButtonInfo* pInfo = &self->value;
        pInfo->pString = 0;
        pInfo->uiLength = 0;
        pInfo->uiCapacity = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(pInfo, arValue.pString ? arValue.pString : str_empty, 0);
        pInfo->pObject = arValue.pObject;
        if (arValue.pObject)
            _InterlockedIncrement(&arValue.pObject->refCount);
        pInfo->uiValue = arValue.uiValue;
        pInfo->bFlag = arValue.bFlag;
    }
    self->hasValue = true;
}
}   // namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_Create

// @f4 0x140aa19a0  bscore/BSTOptional.h:358
namespace ns_BSTOptional_BSFixedStringCS_Create_HUDQuickContainerDataModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_ctor_3(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BSFixedStringCS_Create_HUDQuickContainerDataModel(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedStringCS_ctor_3(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BSFixedStringCS_Create_HUDQuickContainerDataModel

// @f4 0x140aa19f0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Deallocate {
class ForwardTarget;

void* BSTSmallArrayHeapAllocatorCore_Deallocate(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Deallocate(ForwardOwner8* owner)
{
    return BSTSmallArrayHeapAllocatorCore_Deallocate(owner->target);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Deallocate

// @f4 0x140aa1a00  bscore/BSTSmallArray.inl:59
namespace ns_BSTSmallArrayHeapAllocator_128_Deallocate {
void BSTSmallArrayHeapAllocatorCore_Deallocate();

void BSTSmallArrayHeapAllocator_128_Deallocate(void)
{
    BSTSmallArrayHeapAllocatorCore_Deallocate();
    return;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_128_Deallocate

// @f4 0x140aa1a10  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_OpenContainerMenuEventData {
// BSTSingletonSDMOpStaticBuffer_Destroy_OpenContainerMenuEventData: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_OpenContainerMenuEventData();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_OpenContainerMenuEventData()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_OpenContainerMenuEventData

// @f4 0x140aa1a20  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_BlockPipboyOpeningEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_BlockPipboyOpeningEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_BlockPipboyOpeningEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_BlockPipboyOpeningEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa1a30  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_IsPipboyActiveEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_IsPipboyActiveEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_IsPipboyActiveEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_IsPipboyActiveEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140aa1a40  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_RolloverSuppressedEvent {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_RolloverSuppressedEvent();
};

// Calls virtual function 0 with 0.
void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_RolloverSuppressedEvent()
{
    Call(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa1a50  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_BlockPipboyOpeningEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_BlockPipboyOpeningEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_BlockPipboyOpeningEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_BlockPipboyOpeningEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_BlockPipboyOpeningEvent

// @f4 0x140aa1a60  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_IsPipboyActiveEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_IsPipboyActiveEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_IsPipboyActiveEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_IsPipboyActiveEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_IsPipboyActiveEvent

// @f4 0x140aa1a70  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_QuickContainerStateRequiresUpdate {
// BSTSingletonSDMOpStaticBuffer_Destroy_QuickContainerStateRequiresUpdate: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_QuickContainerStateRequiresUpdate();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_QuickContainerStateRequiresUpdate()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_QuickContainerStateRequiresUpdate

// @f4 0x140aa1a80  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_RolloverSuppressedEvent {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_RolloverSuppressedEvent: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_RolloverSuppressedEvent();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_RolloverSuppressedEvent()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSTGlobalEvent_RolloverSuppressedEvent

// @f4 0x140aa1a90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_DestructItems()
{
}

// @f4 0x140aa1aa0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_InvInterfaceStateChangeEvent()
{
}

// @f4 0x140aa1ab0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_OpenContainerMenuEventData()
{
}

// @f4 0x140aa1ac0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_BlockPipboyOpeningEvent()
{
}

// @f4 0x140aa1ad0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_IsPipboyActiveEvent()
{
}

// @f4 0x140aa1ae0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTValueRequestEvent_RolloverSuppressedEvent()
{
}

// @f4 0x140aa1af0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_BlockPipboyOpeningEvent()
{
}

// @f4 0x140aa1b00  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_IsPipboyActiveEvent()
{
}

// @f4 0x140aa1b10  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_MenuModeChangeEvent()
{
}

// @f4 0x140aa1b20  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_QuickContainerStateRequiresUpdate()
{
}

// @f4 0x140aa1b30  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTEventSink_RolloverSuppressedEvent()
{
}

// @f4 0x140aa1b40  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator()
{
}

// @f4 0x140aa1b50  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140aa1b60  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSInventoryItem {

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        void* heap;
        unsigned char local[N];
    };
    void* GetData() { return capacityAndFlags & 0x80000000u ? local : heap; }
};

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocator<8>*) throw();
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSInventoryItem {
public:
    class Stack;
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> > StackEntry;

template<>
// src: PC_PDB_2019 0x140aa1b60
void BSTArray<StackEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    StackEntry* next = static_cast<StackEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~StackEntry();
}
}   // namespace ns_BSTArray_DestructItems_BGSInventoryItem

// @f4 0x140aa1be0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_MultiActivateManager {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
};

struct Elem {
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
};

extern "C" void BSTArray_DestructItems_MultiActivateManager(Cls* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->data;
    } else {
        base = self->data;
    }
    Elem* elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(base) + (static_cast<uint64_t>(aiStartIndex) << 5));
    if (aiCount == 0) {
        return;
    }
    uint64_t n = aiCount;
    do {
        void* rc = elem->unk10;
        if (rc != nullptr) {
            RefCounted* r = reinterpret_cast<RefCounted*>(rc);
            if (_InterlockedDecrement(&r->refCount) == 0) {
                delete reinterpret_cast<IMultiActivateUser*>(rc);
            }
        }
        void* ptr = elem->unk00;
        if (ptr != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
            elem->unk00 = nullptr;
        }
        elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
        --n;
    } while (n != 0);
}
}   // namespace ns_BSTArray_DestructItems_MultiActivateManager

// @f4 0x140aa1d40  bscore/BSTOptional.h:368
namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_DestructValue {
// An object with a byte flag at +0x20.  src: reasoned name
struct Object {
    char unknown000[0x20];
    uint8_t flag;

    void BSTOptional_MultiActivateManager_ButtonInfo_DestructValue();
};

void MultiActivateManager_ButtonInfo_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_MultiActivateManager_ButtonInfo_DestructValue()
{
    MultiActivateManager_ButtonInfo_dtor(this);
    flag = 0;
}
}   // namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_DestructValue

// @f4 0x140aa1d60  bscore/BSTOptional.h:368
extern "C" void BSTOptional_DestructValue(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* ref = *reinterpret_cast<uint8_t**>(p);
    if (ref != nullptr) {
        ref += 0x20;
        long prev = _InterlockedExchangeAdd(reinterpret_cast<long*>(ref + 8), -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            typedef void (*ReleaseFunc)(void*);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vtable[1]);
            func(ref);
        }
    }
    p[8] = 0;
}

// @f4 0x140aa1e00  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_HasValueAndValueIs {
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

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_IsPipboyActiveEvent_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_HasValueAndValueIs

// @f4 0x140aa1e80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InitialReserve {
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

// A small array keeping up to 0x8 bytes inline, seen as its allocator and base parts.
struct SmallArrayParts8 {
    BSTSmallArrayHeapAllocator<0x8> allocator;  // 00
    BSTArrayBase base;                            // after the inline space
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTSmallArray<T>::reserve, one instance of the template). Makes room for count items of 0x2
// bytes through the small-array allocator's functor.
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InitialReserve(SmallArrayParts8* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8>>(&array->allocator), aiReserveSize, 0x2);
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InitialReserve

// @f4 0x140aa1ec0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_InventoryItemDisplayData {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED reserves the requested capacity using the allocator identified by RTTI.
bool ReserveInlineArrayFor18ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable, fields};
    return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(fields + 0x80), callback, aiReserveSize, 0x18);
}
}   // namespace ns_BSTArray_InitialReserve_InventoryItemDisplayData

// @f4 0x140aa1f00  bscore/BSTArray.inl:745
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert {
// The small-array allocator: the flags/count word at +0x00 and the inline
// elements at +0x08.  src: reasoned name
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t m_uiFlags;   // +0x00
    uint32_t m_uiPad04;   // +0x04
    union {
        void* m_pData;          // +0x08 (heap form)
        uint16_t m_auInline[4]; // +0x08 (inline form)
    };
};

// The small array: the allocator header and the base at +0x10.  src: reasoned name
struct SmallArray {
    BSTSmallArrayHeapAllocator<8> m_kAllocator;  // +0x00
    BSTArrayBase m_kBase;                        // +0x10
};

// Inserts an uninitialised slot and moves the tail.  src: traced callee
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* pBase, void* pFunctor, void* pData,
                              uint32_t uiCount, uint32_t uiIndex,
                              uint32_t uiItemSize);

// Inserts the value at the index.  src: reasoned name
bool BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert(SmallArray* self, uint32_t aiIndex, uint16_t* aValue)
{
    int32_t iFlags = self->m_kAllocator.m_uiFlags;
    uint32_t uiCount = iFlags & 0x7fffffff;
    void* pData = (iFlags < 0) ? self->m_kAllocator.m_auInline
                               : self->m_kAllocator.m_pData;

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >
        functor(&self->m_kAllocator);
    bool ok = BSTArrayBase_InsertUninitialized(&self->m_kBase, &functor, pData, uiCount, aiIndex,
                            sizeof(uint16_t));
    if (ok)
    {
        uint16_t* pSlot = (uint16_t*)((self->m_kAllocator.m_uiFlags & 0x80000000)
                                          ? self->m_kAllocator.m_auInline
                                          : self->m_kAllocator.m_pData) + aiIndex;
        if (pSlot != NULL)
            *pSlot = *aValue;
    }

    return ok;
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert

// @f4 0x140aa2040  bscore/BSTArray.inl:1024
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InsertUninitialized {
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

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTSmallArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x2-byte items, passing the current items (inline or on the heap) and capacity with the allocator functor.
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InsertUninitialized(SmallArray8* array, uint32_t aiIndex)
{
    uint32_t flags = array->capacityAndFlag;
    uint32_t capacity = flags & 0x7fffffff;
    void* data = (flags & 0x80000000) ? array->inlineData : array->heapData;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x8> > allocator(array);
    BSTArrayBase_InsertUninitialized(array, allocator, data, capacity, aiIndex, 0x2);
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_InsertUninitialized

// @f4 0x140aa2090  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_InventoryUserUIInterfaceEntry {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x20-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_InventoryUserUIInterfaceEntry(HeapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x20);
}
}   // namespace ns_BSTArray_InsertUninitialized_InventoryUserUIInterfaceEntry

// @f4 0x140aa20d0  bscore/BSTOptional.h:306
namespace ns_BSTOptional_QuickContainerStateData_IsEqualValue {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xb8];
    bool enabled;  // b8
};

bool QuickContainerStateData_operator_eq(Record* record);  // the further test

// src: reasoned name. True when the record is enabled and passes 0x140a8fb70.
bool BSTOptional_QuickContainerStateData_IsEqualValue(Record* record)
{
    if (record->enabled && QuickContainerStateData_operator_eq(record)) {
        return true;
    }
    return false;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_IsEqualValue

// @f4 0x140aa2100  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_OpenContainerMenuEventData {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData) {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_OpenContainerMenuEventData

// @f4 0x140aa2130  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa2160  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_IsPipboyActiveEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140aa2190  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_RolloverSuppressedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa21c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_BlockPipboyOpeningEvent {
struct GlobalResource;

struct GlobalResourceDispatch
{
    void (*Destroy)(GlobalResource* resource, uint32_t flags);
};

struct GlobalResource
{
    const GlobalResourceDispatch* dispatch;
};

extern GlobalResource* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;

void BSTSingletonSDM_KillSDM_BlockPipboyOpeningEvent()
{
    GlobalResource* resource = BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
    if (resource)
    {
        resource->dispatch->Destroy(resource, 0);
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_BlockPipboyOpeningEvent

// @f4 0x140aa21f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_IsPipboyActiveEvent {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_IsPipboyActiveEvent

// @f4 0x140aa2220  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_QuickContainerStateRequiresUpdate {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_QuickContainerStateRequiresUpdate

// @f4 0x140aa2250  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_RolloverSuppressedEvent {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_RolloverSuppressedEvent

// @f4 0x140aa2280  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_OpenContainerMenuEventData {
// BSTGlobalEvent::EventSource<OpenContainerMenuEventData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceOpenContainerMenuEventData {
public:
    virtual ~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
};

extern BSTGlobalEvent_EventSourceOpenContainerMenuEventData* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<OpenContainerMenuEventData>>>>
struct BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceOpenContainerMenuEventDataSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData) {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData->~BSTGlobalEvent_EventSourceOpenContainerMenuEventData();
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_OpenContainerMenuEventData

// @f4 0x140aa22b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventBlockPipboyOpeningEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa22e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_IsPipboyActiveEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventIsPipboyActiveEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140aa2310  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_RolloverSuppressedEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventRolloverSuppressedEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa2340  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_BlockPipboyOpeningEvent {
// BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
};

extern BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent>>>>
struct BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlockPipboyOpeningEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent_global->~BSTGlobalEvent_EventSourceBlockPipboyOpeningEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_BlockPipboyOpeningEvent

// @f4 0x140aa2370  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_IsPipboyActiveEvent {
// BSTGlobalEvent::EventSource<IsPipboyActiveEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceIsPipboyActiveEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
};

extern BSTGlobalEvent_EventSourceIsPipboyActiveEvent* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<IsPipboyActiveEvent>>>>
struct BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceIsPipboyActiveEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->~BSTGlobalEvent_EventSourceIsPipboyActiveEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_IsPipboyActiveEvent

// @f4 0x140aa23a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_QuickContainerStateRequiresUpdate {
// BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate {
public:
    virtual ~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
};

extern BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>>>>
struct BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdateSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->~BSTGlobalEvent_EventSourceQuickContainerStateRequiresUpdate();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_QuickContainerStateRequiresUpdate

// @f4 0x140aa23d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_RolloverSuppressedEvent {
// BSTGlobalEvent::EventSource<RolloverSuppressedEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRolloverSuppressedEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
};

extern BSTGlobalEvent_EventSourceRolloverSuppressedEvent* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RolloverSuppressedEvent>>>>
struct BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRolloverSuppressedEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->~BSTGlobalEvent_EventSourceRolloverSuppressedEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_RolloverSuppressedEvent

// @f4 0x140aa2400  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_InvInterfaceStateChangeEvent {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_InvInterfaceStateChangeEvent

// @f4 0x140aa2430  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_OpenContainerMenuEventData {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace ns_BSTArray_MoveItems_OpenContainerMenuEventData

// @f4 0x140aa2460  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa2490  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_IsPipboyActiveEvent {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140aa24c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_RolloverSuppressedEvent {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140aa24f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_BlockPipboyOpeningEvent {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_BlockPipboyOpeningEvent

// @f4 0x140aa2520  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_IsPipboyActiveEvent {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkIsPipboyActiveEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_IsPipboyActiveEvent

// @f4 0x140aa2550  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MenuModeChangeEvent {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMenuModeChangeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_MenuModeChangeEvent

// @f4 0x140aa2580  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_QuickContainerStateRequiresUpdate {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140aa25b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_RolloverSuppressedEvent {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRolloverSuppressedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_RolloverSuppressedEvent

// @f4 0x140aa25e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_Notify {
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

    void BSTEventSource_InvInterfaceStateChangeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_InvInterfaceStateChangeEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_Notify

// @f4 0x140aa28e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify

// @f4 0x140aa2be0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify

// @f4 0x140aa2ee0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BlockPipboyOpeningEvent_Notify {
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

    void BSTEventSource_BlockPipboyOpeningEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BlockPipboyOpeningEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BlockPipboyOpeningEvent_Notify

// @f4 0x140aa31e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_QuickContainerStateEvent_Notify {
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

    void BSTEventSource_QuickContainerStateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_QuickContainerStateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_QuickContainerStateEvent_Notify

// @f4 0x140aa34e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_Notify {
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

    void BSTEventSource_QuickContainerStateRequiresUpdate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_QuickContainerStateRequiresUpdate_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_Notify

// @f4 0x140aa37e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_RolloverSuppressedEvent_Notify {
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

    void BSTEventSource_RolloverSuppressedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RolloverSuppressedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_RolloverSuppressedEvent_Notify

// @f4 0x140aa3bc0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_OnEventReceived {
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

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: RTTI (IsPipboyActiveEvent): the event; its value is one byte.
class IsPipboyActiveEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<IsPipboyActiveEvent>, called from its ProcessEvent at 0x140aa3d00). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_IsPipboyActiveEvent_OnEventReceived(ValueEventSinkFields<IsPipboyActiveEvent>* sink, const OptionalEventValue<IsPipboyActiveEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_OnEventReceived

// @f4 0x140aa3c60  bscore/BSTValueEvent.h:294
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_aa3c60 {
    uint8_t unk00[0x30];
    uint8_t flag30;
    uint8_t unk31[7];
    uint8_t has;
    uint8_t unk39[7];
};

struct Obj_aa3c60 {
    uint8_t unk00[8];
    Opt_aa3c60 opt;
    uint8_t flag48;
    uint8_t unk49[7];
    BSSpinLock lock;
};

extern "C" void __fastcall BSTOptional_ViewCasterUpdateData_SetValue(Opt_aa3c60* dst, Opt_aa3c60* src);

void __fastcall LocalTarget(Obj_aa3c60* self, Opt_aa3c60* src) {
    LockGuard guard(&self->lock);
    Opt_aa3c60* dst = &self->opt;
    if (src != dst) {
        if (src->has) {
            BSTOptional_ViewCasterUpdateData_SetValue(dst, src);
        } else if (dst->has) {
            if (dst->flag30) {
                dst->flag30 = 0;
            }
            dst->has = 0;
        }
    }
    self->flag48 = 1;
}

// @f4 0x140aa3d00  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_ProcessEvent {
void BSTValueEventSink_IsPipboyActiveEvent_OnEventReceived();

int BSTValueEventSink_IsPipboyActiveEvent_ProcessEvent()
{
    BSTValueEventSink_IsPipboyActiveEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_ProcessEvent

// @f4 0x140aa3d10  bscore/BSTValueEvent.h:210
void BSTValueEventSink_ViewCasterUpdateEvent_OnEventReceived();

int BSTValueEventSink_ViewCasterUpdateEvent_ProcessEvent()
{
    BSTValueEventSink_ViewCasterUpdateEvent_OnEventReceived();
    return 0;
}

// @f4 0x140aa3d20  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<BlockPipboyOpeningEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_BlockPipboyOpeningEvent_ProcessEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source, const BSTValueRequestEvent<BlockPipboyOpeningEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<BlockPipboyOpeningEvent>* requester = static_cast<ValueEventReceiver<BlockPipboyOpeningEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<BlockPipboyOpeningEvent>::Send(requester, BSTValueEvent<BlockPipboyOpeningEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<BlockPipboyOpeningEvent>::Send(requester, BSTValueEvent<BlockPipboyOpeningEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ProcessEvent

// @f4 0x140aa3ef0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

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



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<RolloverSuppressedEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_RolloverSuppressedEvent_ProcessEvent(BSTValueEventSource<RolloverSuppressedEvent>* source, const BSTValueRequestEvent<RolloverSuppressedEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<RolloverSuppressedEvent>* requester = static_cast<ValueEventReceiver<RolloverSuppressedEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<RolloverSuppressedEvent>::Send(requester, BSTValueEvent<RolloverSuppressedEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<RolloverSuppressedEvent>::Send(requester, BSTValueEvent<RolloverSuppressedEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ProcessEvent

// @f4 0x140aa3f90  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct OpenContainerMenuEventData;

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

extern BSTGlobalEvent::EventSource<OpenContainerMenuEventData >* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<OpenContainerMenuEventData >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData) {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData->~EventSource();
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ProcessEvent

// @f4 0x140aa3fd0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BlockPipboyOpeningEvent {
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

template <class T0>
class BSTValueRequestEvent;
class BlockPipboyOpeningEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BlockPipboyOpeningEvent

// @f4 0x140aa4010  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_IsPipboyActiveEvent {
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

template <class T0>
class BSTValueRequestEvent;
class IsPipboyActiveEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<IsPipboyActiveEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_IsPipboyActiveEvent

// @f4 0x140aa4050  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_RolloverSuppressedEvent {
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

template <class T0>
class BSTValueRequestEvent;
class RolloverSuppressedEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<RolloverSuppressedEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_RolloverSuppressedEvent

// @f4 0x140aa4090  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ProcessEvent {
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

class BlockPipboyOpeningEvent;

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

extern BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BlockPipboyOpeningEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ProcessEvent

// @f4 0x140aa40d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ProcessEvent {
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

class IsPipboyActiveEvent;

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

extern BSTGlobalEvent::EventSource<IsPipboyActiveEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<IsPipboyActiveEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ProcessEvent

// @f4 0x140aa4110  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_QuickContainerStateRequiresUpdate {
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

class QuickContainerStateRequiresUpdate;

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

extern BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate >* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_QuickContainerStateRequiresUpdate

// @f4 0x140aa4150  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ProcessEvent {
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

class RolloverSuppressedEvent;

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

extern BSTGlobalEvent::EventSource<RolloverSuppressedEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<RolloverSuppressedEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ProcessEvent

// @f4 0x140aa43b0  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_QuickContainerStateEvent_QHasValue {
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

// src: reasoned name. An object with a flag at +0xc0 guarded by the lock at +0xc8.
struct LockedFlagFc0Lc8 {
    char unk00[0xc0];
    bool flag;            // c0
    char pad[0x7];
    BSSpinLock lock;      // c8
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_QuickContainerStateEvent_QHasValue(LockedFlagFc0Lc8* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_QHasValue

// @f4 0x140aa46e0  bsdevices/UserEventDefines.h:161
namespace ns_UserEvents_QQCOpenTransferMenu {
extern int UserEvents_QQCOpenTransferMenu_local_static_guard;
extern unsigned char UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr();

void* UserEvents_QQCOpenTransferMenu()
{
    if ((UserEvents_QQCOpenTransferMenu_local_static_guard & 1) == 0)
    {
        UserEvents_QQCOpenTransferMenu_local_static_guard = UserEvents_QQCOpenTransferMenu_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr, "QCOpenTransferMenu");
        atexit_atonexit(atexit_UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr);
    }
    return UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr;
}
}   // namespace ns_UserEvents_QQCOpenTransferMenu

// @f4 0x140aa4740  bsdevices/UserEventDefines.h:162
namespace ns_UserEvents_QQCTakeItem {
extern int UserEvents_QQCTakeItem_local_static_guard;
extern unsigned char UserEvents_QQCTakeItem_QCTakeItemStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQCTakeItem_QCTakeItemStr();

void* UserEvents_QQCTakeItem()
{
    if ((UserEvents_QQCTakeItem_local_static_guard & 1) == 0)
    {
        UserEvents_QQCTakeItem_local_static_guard = UserEvents_QQCTakeItem_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQCTakeItem_QCTakeItemStr, "QCTakeItem");
        atexit_atonexit(atexit_UserEvents_QQCTakeItem_QCTakeItemStr);
    }
    return UserEvents_QQCTakeItem_QCTakeItemStr;
}
}   // namespace ns_UserEvents_QQCTakeItem

// @f4 0x140aa47a0  bsdevices/UserEventDefines.h:159
namespace ns_UserEvents_QQuickContainerDown {
extern int UserEvents_QQuickContainerDown_local_static_guard;
extern unsigned char UserEvents_QQuickContainerDown_QuickContainerDownStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickContainerDown_QuickContainerDownStr();

void* UserEvents_QQuickContainerDown()
{
    if ((UserEvents_QQuickContainerDown_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickContainerDown_local_static_guard = UserEvents_QQuickContainerDown_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickContainerDown_QuickContainerDownStr, "QuickContainerDown");
        atexit_atonexit(atexit_UserEvents_QQuickContainerDown_QuickContainerDownStr);
    }
    return UserEvents_QQuickContainerDown_QuickContainerDownStr;
}
}   // namespace ns_UserEvents_QQuickContainerDown

// @f4 0x140aa4800  bsdevices/UserEventDefines.h:163
namespace ns_UserEvents_QQuickContainerPerk {
extern int UserEvents_QQuickContainerPerk_local_static_guard;
extern unsigned char UserEvents_QQuickContainerPerk_QuickContainerPerkStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickContainerPerk_QuickContainerPerkStr();

void* UserEvents_QQuickContainerPerk()
{
    if ((UserEvents_QQuickContainerPerk_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickContainerPerk_local_static_guard = UserEvents_QQuickContainerPerk_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickContainerPerk_QuickContainerPerkStr, "QuickContainerPerk");
        atexit_atonexit(atexit_UserEvents_QQuickContainerPerk_QuickContainerPerkStr);
    }
    return UserEvents_QQuickContainerPerk_QuickContainerPerkStr;
}
}   // namespace ns_UserEvents_QQuickContainerPerk

// @f4 0x140aa4860  bsdevices/UserEventDefines.h:160
namespace ns_UserEvents_QQuickContainerUp {
extern int UserEvents_QQuickContainerUp_local_static_guard;
extern unsigned char UserEvents_QQuickContainerUp_QuickContainerUpStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QQuickContainerUp_QuickContainerUpStr();

void* UserEvents_QQuickContainerUp()
{
    if ((UserEvents_QQuickContainerUp_local_static_guard & 1) == 0)
    {
        UserEvents_QQuickContainerUp_local_static_guard = UserEvents_QQuickContainerUp_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QQuickContainerUp_QuickContainerUpStr, "QuickContainerUp");
        atexit_atonexit(atexit_UserEvents_QQuickContainerUp_QuickContainerUpStr);
    }
    return UserEvents_QQuickContainerUp_QuickContainerUpStr;
}
}   // namespace ns_UserEvents_QQuickContainerUp

// @f4 0x140aa4980  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name. An owner holding the block store at +8.
struct BlockStoreOwner {
    void* unk00;        // 00
    BlockStore* store;  // 08
};

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x78-byte elements.
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Reallocate(BlockStoreOwner* owner, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(owner->store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x78);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_Reallocate

// @f4 0x140aa49b0  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_120_Reallocate {
class BlockStore;

// src: reasoned name. Copies a block region in the store; the last argument is the element size.
void BSTSmallArrayHeapAllocatorCore_Reallocate(BlockStore* store, void* first, void* second, void* third, uint32_t fourth, uint32_t fifth,
                   uint32_t elementSize);

// src: reasoned name (one instance of a typed wrapper). Forwards to the store with 0x78-byte elements.
void BSTSmallArrayHeapAllocator_120_Reallocate(BlockStore* store, void* auiMinNewSizeInItems, void* auiFrontCopyCount, void* auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(store, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 0x78);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_120_Reallocate

// @f4 0x140aa49e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ClearQuickContainerEvent_RegisterSink {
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
void BSTEventSource_ClearQuickContainerEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_RegisterSink

// @f4 0x140aa4b90  bscore/bstevent.h:131
namespace ns_BSTEventSource_OpenContainerMenuEventData_RegisterSink {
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
void BSTEventSource_OpenContainerMenuEventData_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_OpenContainerMenuEventData_RegisterSink

// @f4 0x140aa4d40  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_RegisterSink

// @f4 0x140aa4ef0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_QuickContainerStateEvent {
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
void BSTEventSource_RegisterSink_QuickContainerStateEvent(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_QuickContainerStateEvent

// @f4 0x140aa50a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_RegisterSink

// @f4 0x140aa5250  bscore/bstevent.h:131
namespace ns_BSTEventSource_IsPipboyActiveEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_IsPipboyActiveEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_IsPipboyActiveEvent_RegisterSink

// @f4 0x140aa5400  bscore/bstevent.h:131
namespace ns_BSTEventSource_MenuModeChangeEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_MenuModeChangeEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MenuModeChangeEvent_RegisterSink

// @f4 0x140aa55b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ViewCasterUpdateEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ViewCasterUpdateEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_RegisterSink

// @f4 0x140aa5760  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_InvInterfaceStateChangeEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa57c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_OpenContainerMenuEventData {
void BSTArray_RemoveFast_OpenContainerMenuEventData(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_OpenContainerMenuEventData

// @f4 0x140aa5820  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_BlockPipboyOpeningEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_BlockPipboyOpeningEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140aa5880  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_IsPipboyActiveEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa58e0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_RolloverSuppressedEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa5940  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_BlockPipboyOpeningEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa59a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_IsPipboyActiveEvent {
void BSTArray_RemoveFast_BSTEventSink_IsPipboyActiveEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_IsPipboyActiveEvent

// @f4 0x140aa5a00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MenuModeChangeEvent {
void BSTArray_RemoveFast_MenuModeChangeEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_MenuModeChangeEvent

// @f4 0x140aa5a60  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_QuickContainerStateRequiresUpdate(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa5ac0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_RolloverSuppressedEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140aa5b20  bscore/BSTArray.inl:451
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_SetAllocSize {
// The small-array heap allocator whose allocator functor owns the vtable referenced here.
// src: RTTI/vtable symbol ??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$07@@@@6B@
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    BSTArrayBase array;
};

// Grows an array through its allocator functor. src: callee at 0x141b10f40
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& alloc,
                   uint32_t capacity, uint32_t minCount, uint32_t itemSize);

void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_SetAllocSize(BSTSmallArrayHeapAllocator<8>* self, uint32_t aiAllocSize) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > functor(self);
    BSTArrayBase_SetAllocSize(&self->array, functor, self->unk00 & 0x7fffffffu, aiAllocSize, 2);
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140aa5b60  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_InventoryItemDisplayData {
struct InventoryItemDisplayData;  // InventoryItemDisplayData

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120>>
struct InventoryItemDisplayDataArraySmall120 : BSTSmallArrayHeapAllocator<120>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void InventoryItemDisplayDataArraySmall120::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 24  /* sizeof(InventoryItemDisplayData) */);
}
}   // namespace ns_BSTArray_SetAllocSize_InventoryItemDisplayData

// @f4 0x140aa5bb0  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_SetSize {
struct Ushort;  // ushort

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<ushort, BSTSmallArrayHeapAllocator<8>>
struct UshortArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UshortArraySmall8::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                result = Allocate(aiNewSize, 2  /* sizeof(ushort) */);
            } else {
                result = Reallocate(aiNewSize, size, 0, 0, 2  /* sizeof(ushort) */);
            }
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_SetSize

// @f4 0x140aa5c60  bscore/BSTArray.inl:380
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_SetSize {
struct Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ItemArray {
    uint32_t capacity;   // 00, top bit set: items stored inline
    uint32_t unk04;
    Item* data;          // 08
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    uint32_t size;       // 80
    uint32_t IsInline() const { return capacity >> 31; }
    Item* Data() { return IsInline() ? (Item*)&data : data; }
};

void BSFixedStringCS_dtor(Item* item) throw();
bool BSTSmallArrayHeapAllocatorCore_Allocate(ItemArray* array, uint32_t newSize, uint32_t itemSize, uint32_t inlineSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(ItemArray* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize, uint32_t inlineSize);
void BSTArray_ConstructDefaultItems_InventoryItemDisplayData(ItemArray* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_InventoryItemDisplayData(ItemArray* array, uint32_t first, uint32_t count);

bool BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_SetSize(ItemArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->Data()) {
            uint32_t count = array->size;
            Item* p = array->Data();
            if (count) {
                size_t n = count;
                do {
                    BSFixedStringCS_dtor(p);
                    ++p;
                    --n;
                } while (n);
            }
            array->size = 0;
        }
    } else {
        uint32_t size = array->size;
        if (aiNewSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->capacity & 0x7fffffff;
            if (aiNewSize > capacity) {
                if (capacity == 0)
                    ok = BSTSmallArrayHeapAllocatorCore_Allocate(array, aiNewSize, 0x18, 0x78);
                else
                    ok = BSTSmallArrayHeapAllocatorCore_Reallocate(array, aiNewSize, size, 0, 0, 0x18, 0x78);
                if (ok)
                    BSTArray_ConstructDefaultItems_InventoryItemDisplayData(array, array->size, aiNewSize - array->size);
            } else if (aiNewSize < size) {
                BSTArray_DestructItems_InventoryItemDisplayData(array, aiNewSize, size - aiNewSize);
            } else {
                BSTArray_ConstructDefaultItems_InventoryItemDisplayData(array, array->size, aiNewSize - array->size);
            }
        }
    }
    if (ok)
        array->size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_SetSize

// @f4 0x140aa5dc0  bscore/BSTOptional.h:258
namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_SetValue {
// External engine routines used by this function.
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* owner, const char* text, uint32_t arg);
void MultiActivateManager_ButtonInfo_operator_assign(void* self, void* other);
extern "C" long _InterlockedIncrement(long* Addend);

typedef volatile uint8_t VolatileByte;

// A reference-counted payload: the counter lives at offset 8.
struct RefCountedPayload {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t refCount;
    uint32_t unk0c;
};

// The object initialized here.
struct Record {
    const char* text;            // 0x00
    uint32_t textLength;         // 0x08
    uint32_t unk0c;              // 0x0c
    RefCountedPayload* payload;  // 0x10
    uint32_t unk18;              // 0x18
    uint8_t unk1c;               // 0x1c
    uint8_t pad1d;               // 0x1d
    uint8_t pad1e;               // 0x1e
    uint8_t pad1f;               // 0x1f
    uint8_t initialized;         // 0x20
};

// BSTOptional_MultiActivateManager_ButtonInfo_SetValue: 119 bytes.
void BSTOptional_MultiActivateManager_ButtonInfo_SetValue(Record* self, Record* arValue)
{
    if (self->initialized)
        return MultiActivateManager_ButtonInfo_operator_assign(self, arValue);

    self->text = nullptr;
    self->textLength = 0;

    const char* text = arValue->text ? arValue->text : "";
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, text, 0);

    self->payload = arValue->payload;
    if (arValue->payload)
        _InterlockedIncrement(reinterpret_cast<long*>(&arValue->payload->refCount));

    self->unk18 = arValue->unk18;
    self->unk1c = arValue->unk1c;
    *reinterpret_cast<VolatileByte*>(&self->initialized) = 1;
}
}   // namespace ns_BSTOptional_MultiActivateManager_ButtonInfo_SetValue

// @f4 0x140aa5ec0  bscore/BSTOptional.h:258
namespace ns_BSTOptional_BSFixedStringCS_SetValue_HUDQuickContainerDataModel {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedStringCS_operator_assign_2(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedStringCS_ctor_3(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_BSFixedStringCS_SetValue_HUDQuickContainerDataModel(OptionalAssignedF8* optional, const void* arValue)
{
    if (optional->present) {
        BSFixedStringCS_operator_assign_2(optional, arValue);
    } else {
        BSFixedStringCS_ctor_3(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_BSFixedStringCS_SetValue_HUDQuickContainerDataModel

// @f4 0x140aa5ef0  bscore/BSTOptional.h:258
namespace ns_BSTOptional_ENUM_FORM_ID_SetValue {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_ENUM_FORM_ID_SetValue(TargetStruct* self, uint32_t* arValue)
{
    uint32_t val = *arValue;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace ns_BSTOptional_ENUM_FORM_ID_SetValue

// @f4 0x140aa5f00  bscore/BSTOptional.h:258
namespace ns_BSTOptional_QuickContainerMode_SetValue {
struct TargetStruct
{
    uint32_t unk00;
    uint8_t unk04;
};

extern "C" void BSTOptional_QuickContainerMode_SetValue(TargetStruct* self, uint32_t* arValue)
{
    uint32_t val = *arValue;
    self->unk00 = val;
    if (self->unk04 == 0)
    {
        self->unk04 = 1;
    }
}
}   // namespace ns_BSTOptional_QuickContainerMode_SetValue

// @f4 0x140aa5fa0  bscore/BSTOptional.h:275
namespace ns_BSTOptional_QuickContainerStateData_SetValueIfDifferent {
extern "C" bool QuickContainerStateData_operator_eq(void* self);
extern "C" void QuickContainerStateData_operator_assign(void* self, void* other);
extern "C" void QuickContainerStateData_ctor(void* self, void* other);

struct Cls {
    uint8_t unk00[0xb8];
    uint8_t unk_b8;
};

extern "C" bool BSTOptional_QuickContainerStateData_SetValueIfDifferent(Cls* self, void* arValue)
{
    int flag;
    if (self->unk_b8 != 0 && QuickContainerStateData_operator_eq(self)) {
        flag = 1;
    } else {
        flag = 0;
    }
    bool result = (static_cast<uint8_t>(flag) == 0);
    if (result) {
        if (self->unk_b8 != 0) {
            QuickContainerStateData_operator_assign(self, arValue);
        } else {
            QuickContainerStateData_ctor(self, arValue);
            self->unk_b8 = 1;
        }
    }
    return result;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_SetValueIfDifferent

// @f4 0x140aa60e0  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_QuickContainerStateEvent_SetValueIfDifferent {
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

// src: reasoned name. An object whose value at +8 is guarded by the lock at +0xc8.
struct LockedValueOwnerC8 {
    void* vtable;          // 00
    char value[0xc0];      // 08
    BSSpinLock lock;       // c8
};

bool BSTOptional_QuickContainerStateData_SetValueIfDifferent(void* value, const void* newValue) throw();  // stores the value; whether it changed
void BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent(LockedValueOwnerC8* owner) throw();          // tells the owner's listeners

// src: reasoned name (one instance of a template). Under the lock, stores the value and, when it changed, tells
// the listeners; returns whether it changed.
bool BSTValueEventSource_QuickContainerStateEvent_SetValueIfDifferent(LockedValueOwnerC8* owner, const void* arValue)
{
    BSAutoSpinLock locker(&owner->lock);
    bool changed = BSTOptional_QuickContainerStateData_SetValueIfDifferent(owner->value, arValue);
    if (changed) {
        BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent(owner);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_SetValueIfDifferent

// @f4 0x140aa6220  bscore/bstevent.h:166
namespace ns_BSTEventSource_ClearQuickContainerEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ClearQuickContainerEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_ClearQuickContainerEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_UnregisterSink

// @f4 0x140aa63c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_OpenContainerMenuEventData_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_OpenContainerMenuEventData(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_OpenContainerMenuEventData(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_OpenContainerMenuEventData_UnregisterSink

// @f4 0x140aa6560  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_BlockPipboyOpeningEvent {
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

void BSTArray_RemoveFast_BSTValueRequestEvent_BlockPipboyOpeningEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_BlockPipboyOpeningEvent(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_BlockPipboyOpeningEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_UnregisterSink_BlockPipboyOpeningEvent

// @f4 0x140aa6700  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_QuickContainerStateEvent {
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

void BSTArray_RemoveFast_BSTValueRequestEvent_QuickContainerStateEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_QuickContainerStateEvent(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_QuickContainerStateEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_UnregisterSink_QuickContainerStateEvent

// @f4 0x140aa68a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_RolloverSuppressedEvent {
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

void BSTArray_RemoveFast_BSTValueRequestEvent_RolloverSuppressedEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_UnregisterSink_RolloverSuppressedEvent(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTValueRequestEvent_RolloverSuppressedEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_UnregisterSink_RolloverSuppressedEvent

// @f4 0x140aa6a40  bscore/bstevent.h:166
namespace ns_BSTEventSource_IsPipboyActiveEvent_UnregisterSink {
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

void BSTArray_RemoveFast_BSTEventSink_IsPipboyActiveEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_IsPipboyActiveEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTEventSink_IsPipboyActiveEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_IsPipboyActiveEvent_UnregisterSink

// @f4 0x140aa6be0  bscore/bstevent.h:166
namespace ns_BSTEventSource_MenuModeChangeEvent_UnregisterSink {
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

void BSTArray_RemoveFast_MenuModeChangeEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_MenuModeChangeEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_MenuModeChangeEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_MenuModeChangeEvent_UnregisterSink

// @f4 0x140aa6d80  bscore/bstevent.h:166
namespace ns_BSTEventSource_ViewCasterUpdateEvent_UnregisterSink {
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

void BSTArray_RemoveFast_BSTEventSink_ViewCasterUpdateEvent(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_ViewCasterUpdateEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_BSTEventSink_ViewCasterUpdateEvent(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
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
}   // namespace ns_BSTEventSource_ViewCasterUpdateEvent_UnregisterSink

// @f4 0x142a80a80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainerDataModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainerDataModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainerDataModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuickContainerDataModel

// @f4 0x142a80ab0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDQuickContainerDataModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a80ac0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a80b10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel

// @f4 0x142a80b20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel

// @f4 0x142a80b30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel

// @f4 0x142a80b40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel

// @f4 0x142a80b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel

// @f4 0x142a80b60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel

// @f4 0x142a80b70  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDQuickContainerDataModel {
extern float DEG_1_HUDQuickContainerDataModel;
extern float DEG_15_HUDQuickContainerDataModel;

// Derives one global setting from another at startup.
void init_DEG_15_HUDQuickContainerDataModel()
{
    DEG_15_HUDQuickContainerDataModel = DEG_1_HUDQuickContainerDataModel * 15.0f;
}
}   // namespace ns_init_DEG_15_HUDQuickContainerDataModel

// @f4 0x142a80b90  bscore/bscoremath.h:44
extern float DEG_TO_RAD_HUDQuickContainerDataModel;
extern float DEG_1_HUDQuickContainerDataModel;

void init_DEG_1_HUDQuickContainerDataModel()
{
    DEG_1_HUDQuickContainerDataModel = DEG_TO_RAD_HUDQuickContainerDataModel;
}

// @f4 0x142a80bb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDQuickContainerDataModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDQuickContainerDataModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDQuickContainerDataModel, 0);
}

// @f4 0x142a80bc0  game/interface/hud/HUDQuickContainerDataModel.cpp:209
namespace ns_init_craft_SC {
struct BSFixedString;
extern BSFixedString craft_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_craft_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$CRAFT" string and schedules its release.  src: STRING "$CRAFT"
int init_craft_SC()
{
    BSFixedStringCS_ctor_char(&craft_SC, "$CRAFT");
    return atexit_atonexit(atexit_craft_SC);
}
}   // namespace ns_init_craft_SC

// @f4 0x142a80bf0  game/interface/hud/HUDQuickContainerDataModel.cpp:206
namespace ns_init_enter_SC {
struct BSFixedString;
extern BSFixedString enter_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_enter_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$ENTER" string and schedules its release.  src: STRING "$ENTER"
int init_enter_SC()
{
    BSFixedStringCS_ctor_char(&enter_SC, "$ENTER");
    return atexit_atonexit(atexit_enter_SC);
}
}   // namespace ns_init_enter_SC

// @f4 0x142a80c20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDQuickContainerDataModel {
extern float fHk2BSScaleSC_HUDQuickContainerDataModel;
extern float fBS2HkScaleSC_HUDQuickContainerDataModel;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HUDQuickContainerDataModel()
{
    fBS2HkScaleSC_HUDQuickContainerDataModel = 1.0f / fHk2BSScaleSC_HUDQuickContainerDataModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDQuickContainerDataModel

// @f4 0x142a80c40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainerDataModel {
extern float DEG_15_HUDQuickContainerDataModel;
extern float fMaxAngleToConsiderForwardC_HUDQuickContainerDataModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainerDataModel()
{
    fMaxAngleToConsiderForwardC_HUDQuickContainerDataModel = DEG_15_HUDQuickContainerDataModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDQuickContainerDataModel

// @f4 0x142a80c60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDQuickContainerDataModel {
extern float DEG_1_HUDQuickContainerDataModel;
extern float fSmallAngleS_HUDQuickContainerDataModel;

void init_Movement_Constants_fSmallAngleS_HUDQuickContainerDataModel()
{
    fSmallAngleS_HUDQuickContainerDataModel = DEG_1_HUDQuickContainerDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDQuickContainerDataModel

// @f4 0x142a80c80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainerDataModel {
extern float DEG_1_HUDQuickContainerDataModel;
extern float fSmallAngleSpeedS_HUDQuickContainerDataModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainerDataModel()
{
    fSmallAngleSpeedS_HUDQuickContainerDataModel = DEG_1_HUDQuickContainerDataModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDQuickContainerDataModel

// @f4 0x142a80ca0  game/interface/hud/HUDQuickContainerDataModel.cpp:210
namespace ns_init_steal_SC {
struct BSFixedString;
extern BSFixedString steal_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_steal_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$STEAL" string and schedules its release.  src: STRING "$STEAL"
int init_steal_SC()
{
    BSFixedStringCS_ctor_char(&steal_SC, "$STEAL");
    return atexit_atonexit(atexit_steal_SC);
}
}   // namespace ns_init_steal_SC

// @f4 0x142a80cd0  game/interface/hud/HUDQuickContainerDataModel.cpp:205
namespace ns_init_take_SC {
struct BSFixedString;
extern BSFixedString take_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_take_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$TAKE" string and schedules its release.  src: STRING "$TAKE"
int init_take_SC()
{
    BSFixedStringCS_ctor_char(&take_SC, "$TAKE");
    return atexit_atonexit(atexit_take_SC);
}
}   // namespace ns_init_take_SC

// @f4 0x142a80d00  game/interface/hud/HUDQuickContainerDataModel.cpp:207
namespace ns_init_talk_SC {
struct BSFixedString;
extern BSFixedString talk_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_talk_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$TALK" string and schedules its release.  src: STRING "$TALK"
int init_talk_SC()
{
    BSFixedStringCS_ctor_char(&talk_SC, "$TALK");
    return atexit_atonexit(atexit_talk_SC);
}
}   // namespace ns_init_talk_SC

// @f4 0x142a80d90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDQuickContainerDataModel {
extern float fBS2HkScaleSC_HUDQuickContainerDataModel;
extern float vBS2HkScaleSC_HUDQuickContainerDataModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDQuickContainerDataModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDQuickContainerDataModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_HUDQuickContainerDataModel()
{
    vBS2HkScaleSC_HUDQuickContainerDataModel = fBS2HkScaleSC_HUDQuickContainerDataModel;
    vBS2HkScaleSC_m128_f32_1_HUDQuickContainerDataModel = fBS2HkScaleSC_HUDQuickContainerDataModel;
    vBS2HkScaleSC_m128_f32_2_HUDQuickContainerDataModel = fBS2HkScaleSC_HUDQuickContainerDataModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDQuickContainerDataModel

// @f4 0x142a80dc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDQuickContainerDataModel {
extern float fHk2BSScaleSC_HUDQuickContainerDataModel;
extern float vHk2BSScaleSC_HUDQuickContainerDataModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDQuickContainerDataModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDQuickContainerDataModel;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_HUDQuickContainerDataModel()
{
    vHk2BSScaleSC_HUDQuickContainerDataModel = fHk2BSScaleSC_HUDQuickContainerDataModel;
    vHk2BSScaleSC_m128_f32_1_HUDQuickContainerDataModel = fHk2BSScaleSC_HUDQuickContainerDataModel;
    vHk2BSScaleSC_m128_f32_2_HUDQuickContainerDataModel = fHk2BSScaleSC_HUDQuickContainerDataModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDQuickContainerDataModel

// @f4 0x142a80df0  game/interface/hud/HUDQuickContainerDataModel.cpp:208
namespace ns_init_workshop_SC {
struct BSFixedString;
extern BSFixedString workshop_SC;
void BSFixedStringCS_ctor_char(BSFixedString* string, const char* text);
void atexit_workshop_SC();
int atexit_atonexit(void (*function)());

// Builds the global "$WORKSHOP" string and schedules its release.  src: STRING "$WORKSHOP"
int init_workshop_SC()
{
    BSFixedStringCS_ctor_char(&workshop_SC, "$WORKSHOP");
    return atexit_atonexit(atexit_workshop_SC);
}
}   // namespace ns_init_workshop_SC

// @f4 0x142bcaa90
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

// @f4 0x142bcaaf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuickContainerDataModel

// @f4 0x142bcab00
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuickContainerDataModel()
{
}

// @f4 0x142bcab10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_HUDQuickContainerDataModel

// @f4 0x142bcab20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDQuickContainerDataModel

// @f4 0x142bcab30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_HUDQuickContainerDataModel

// @f4 0x142bcab40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_HUDQuickContainerDataModel

// @f4 0x142bcab50
namespace ns_atexit_UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr() { BSFixedString_dtor(&UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr); }
}   // namespace ns_atexit_UserEvents_QQCOpenTransferMenu_QCOpenTransferMenuStr

// @f4 0x142bcab60
namespace ns_atexit_UserEvents_QQCTakeItem_QCTakeItemStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQCTakeItem_QCTakeItemStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQCTakeItem_QCTakeItemStr() { BSFixedString_dtor(&UserEvents_QQCTakeItem_QCTakeItemStr); }
}   // namespace ns_atexit_UserEvents_QQCTakeItem_QCTakeItemStr

// @f4 0x142bcab70
namespace ns_atexit_UserEvents_QQuickContainerDown_QuickContainerDownStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickContainerDown_QuickContainerDownStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickContainerDown_QuickContainerDownStr() { BSFixedString_dtor(&UserEvents_QQuickContainerDown_QuickContainerDownStr); }
}   // namespace ns_atexit_UserEvents_QQuickContainerDown_QuickContainerDownStr

// @f4 0x142bcab80
namespace ns_atexit_UserEvents_QQuickContainerPerk_QuickContainerPerkStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickContainerPerk_QuickContainerPerkStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickContainerPerk_QuickContainerPerkStr() { BSFixedString_dtor(&UserEvents_QQuickContainerPerk_QuickContainerPerkStr); }
}   // namespace ns_atexit_UserEvents_QQuickContainerPerk_QuickContainerPerkStr

// @f4 0x142bcab90
namespace ns_atexit_UserEvents_QQuickContainerUp_QuickContainerUpStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QQuickContainerUp_QuickContainerUpStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QQuickContainerUp_QuickContainerUpStr() { BSFixedString_dtor(&UserEvents_QQuickContainerUp_QuickContainerUpStr); }
}   // namespace ns_atexit_UserEvents_QQuickContainerUp_QuickContainerUpStr

// @f4 0x142bcaba0
namespace ns_atexit_craft_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char craft_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_craft_SC() { BSFixedStringCS_dtor(&craft_SC); }
}   // namespace ns_atexit_craft_SC

// @f4 0x142bcabb0
namespace ns_atexit_enter_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char enter_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_enter_SC() { BSFixedStringCS_dtor(&enter_SC); }
}   // namespace ns_atexit_enter_SC

// @f4 0x142bcabc0
namespace ns_atexit_steal_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char steal_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_steal_SC() { BSFixedStringCS_dtor(&steal_SC); }
}   // namespace ns_atexit_steal_SC

// @f4 0x142bcabd0
namespace ns_atexit_take_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char take_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_take_SC() { BSFixedStringCS_dtor(&take_SC); }
}   // namespace ns_atexit_take_SC

// @f4 0x142bcabe0
namespace ns_atexit_talk_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char talk_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_talk_SC() { BSFixedStringCS_dtor(&talk_SC); }
}   // namespace ns_atexit_talk_SC

// @f4 0x142bcac30
namespace ns_atexit_workshop_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char workshop_SC;
void BSFixedStringCS_dtor(void *object);

void atexit_workshop_SC() { BSFixedStringCS_dtor(&workshop_SC); }
}   // namespace ns_atexit_workshop_SC
