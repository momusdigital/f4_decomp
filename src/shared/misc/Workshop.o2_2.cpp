// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include <vector>
#include <functional>
#include <xutility>
#include "NiExtraData.h"
#include <stdlib.h>
#include "havok_base.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include <type_traits>
#include "Setting.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BlockPool.h"
#include "shared/CopyableBlock.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/NodeQueue.h"
#include "shared/Page.h"
#include "shared/Point3.h"
#include "shared/PoolBlock.h"
#include "shared/Position.h"
#include "shared/QueueNode.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SetForEachConstShimFunctor.h"
#include "hknpCollisionTypes.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "BSTEventSource.h"
#include "BSHandleRefObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "hkcdRay.h"
#include "shared/ScatterEntry.h"
#include "shared/hkDiagonalizedMassProperties.h"
#include "BSTArray_inst.h"
#include "types/hkbEventPayload.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hknpCompositeShape.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hknpShapeCastQuery.h"
#include "shared/hknpShapeQueryInfo.h"
#include "shared/hknpQueryFilterData.h"
#include "types/BGSKeyword.h"
#include "types/TaskQueueInterface.h"
#include "types/ScrapHeap.h"
#include "types/hkGeometry.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hkRefCountedProperties.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x1402451d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPickRefUpdateEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPickRefUpdateEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140245200  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PlacementStatusEvent

// @f4 0x140245230  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PowerOffEvent {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PowerOffEvent

// @f4 0x140245260  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PowerOnEvent {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PowerOnEvent

// @f4 0x140245290  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_WorkshopModeEvent

// @f4 0x1402452c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_MoveItems {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PowerUtils_PowerGridPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(PowerUtils_PowerGrid*));
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_MoveItems

// @f4 0x1402452f0  bscore/bstbtree.h:934
namespace ns_BSTBTreePolicy_MoveLeft_TESObjectREFR {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void BSTBTreePolicy_MoveLeft_TESObjectREFR(void* apNode, uint32_t auiDest, uint32_t auiStart, uint32_t auiCount)
{
    if (auiStart == auiDest) {
        return;
    }
    if (auiCount == 0) {
        return;
    }
    uint64_t byteCount = static_cast<uint64_t>(auiCount) * 8;
    memmove_s(static_cast<uint8_t*>(apNode) + static_cast<uint64_t>(auiDest) * 8, byteCount,
              static_cast<uint8_t*>(apNode) + static_cast<uint64_t>(auiStart) * 8, byteCount);
    memmove_s(static_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiDest) + 7) * 8, byteCount,
              static_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiStart) + 7) * 8, byteCount);
}
}   // namespace ns_BSTBTreePolicy_MoveLeft_TESObjectREFR

// @f4 0x140245370  bscore/bstbtree.h:916
void BSTBTreePolicy_MoveRight_TESObjectREFR(int64_t apNode,uint32_t auiStart,uint32_t auiDest,uint32_t auiCount)

{

  int64_t value1;

  if ((auiDest != auiStart) && (auiCount != 0)) {

    value1 = (uint64_t)auiCount << 3;

    memmove_s((void*)(apNode + (uint64_t)auiDest * 8), (size_t)(value1), (const void*)(apNode + (uint64_t)auiStart * 8), (size_t)(value1));

    memmove_s((void*)(apNode + ((uint64_t)auiDest + 7) * 8), (size_t)(value1), (const void*)(apNode + ((uint64_t)auiStart + 7) * 8), (size_t)(value1));

  }

  return;

}

// @f4 0x140245790  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTSet()
{
}

// @f4 0x1402457a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTTuple3()
{
}

// @f4 0x1402457b0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PowerUtils_GridConnection()
{
}

// @f4 0x1402457c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_Notify {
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

    void BSTEventSource_Workshop_BuildableAreaEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_BuildableAreaEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_Notify

// @f4 0x140245ac0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemDestroyedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemDestroyedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_Notify

// @f4 0x140245dc0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemGrabbedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemGrabbedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_Notify

// @f4 0x1402460c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemMovedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemMovedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_Notify

// @f4 0x1402463c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemPlacedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemPlacedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_Notify

// @f4 0x1402466c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemRepairedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemRepairedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_Notify

// @f4 0x1402469c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_Notify {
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

    void BSTEventSource_Workshop_ItemScrappedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_ItemScrappedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_Notify

// @f4 0x140246cc0  bscore/bstevent.h:207
namespace ns_BSTEventSource_PickRefUpdateEvent_Notify {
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

    void BSTEventSource_PickRefUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PickRefUpdateEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_Notify

// @f4 0x140246fc0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_Notify {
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

    void BSTEventSource_Workshop_PlacementStatusEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_PlacementStatusEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_Notify

// @f4 0x1402472c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_PowerOffEvent_Notify {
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

    void BSTEventSource_Workshop_PowerOffEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_PowerOffEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_Notify

// @f4 0x1402475c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_PowerOnEvent_Notify {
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

    void BSTEventSource_Workshop_PowerOnEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_PowerOnEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_Notify

// @f4 0x1402478c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_Notify {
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

    void BSTEventSource_Workshop_WorkshopModeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Workshop_WorkshopModeEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_Notify

// @f4 0x140247bd0  shared/misc/Workshop.cpp:8187
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Workshop_RequestScrapCallback_OnAccept {
enum EXTRA_FLAGS_ENUM { PowerConnection = 0x40 };
class ExtraDataList {
public:
  bool GetExtraFlag(EXTRA_FLAGS_ENUM) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  ExtraDataList &GetExtraList() const { return *spExtraList; }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  template <class H> explicit NiPointer(H &handle) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T>
template <class H>
NiPointer<T>::NiPointer(H &handle) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                     *this);
}

#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  void Clear() throw() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
  }
  ~BSTArray() throw() { Clear(); }
  static void operator delete(void *pointer) {
    MemoryManager::Instance().Deallocate(pointer, false);
  }
};
namespace ExamineConfirmMenu {
class ICallback {
public:
  virtual ~ICallback();
  virtual void OnAccept();
  unsigned uiRefCount;
};
} // namespace ExamineConfirmMenu
namespace Workshop {
struct ContextData {
  ContextData(const Actor &) throw();
  char context[48];
};
class PlacementItemData {
public:
  void Clear() throw();
};
class RequestScrapCallback : public ExamineConfirmMenu::ICallback {
public:
  virtual void OnAccept();
  ObjectRefHandle hScrapRef;
  BSTArray<BSTTuple<TESBoundObject *, unsigned>> *pRewardsA;
  const ContextData Context;
};
} // namespace Workshop
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Workshop_hPlacementItem;
extern bool Workshop_bActiveEdit, Workshop_bEditMode;
extern unsigned short Workshop_uiCurrentRow;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;
extern Actor *pPlayer_2;
extern void BSFixedString_ctor_char(BSFixedString *, const char *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class TESObjectREFR;
extern bool TESForm_IsCreated(TESForm const *self) throw();
extern bool PowerUtils_ItemIsPowerConnection(class TESObjectREFR const &arRefr) throw();
extern class BSExtraData *TESObjectREFR_GetExtraData(TESObjectREFR const *self,
                                        unsigned char aType) throw();
extern void Workshop_CheckPowerConnection(void *arExtra,
                          class TESObjectREFR &arConnection) throw();
extern void Workshop_CancelActiveEdit(const void *arContext) throw();
extern void Workshop_ScrapReference(const void *arContext, void *arspScrapRef,
                          void *apRewardsA) throw();
extern class BSFixedString const &InterfaceStrings_QWorkshopMenu() throw();
extern void BSUIMessageData_SendUIStringMessage(class BSFixedString const &arMenuName, int aeType,
                          class BSFixedString const &arFixedString) throw();
extern void UIUtils_PlayMenuSound_char(char const *apSoundNameA) throw();
extern void *Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow,
                           unsigned int &auiColumn) throw();
extern bool Workshop_GetAvailableCount(unsigned int &auiTotalAvailable, unsigned int auiRow,
                          unsigned int auiColumn) throw();
extern void Workshop_ToggleEditMode(const void *arContext) throw();

// src: PC_PDB_2019 0x140247bd0
void Workshop::RequestScrapCallback::OnAccept() {
  NiPointer<TESObjectREFR> spscrapRef(hScrapRef);
  if (!spscrapRef.ptr)
    return;
  if (!TESForm_IsCreated(spscrapRef.ptr) && PowerUtils_ItemIsPowerConnection(*spscrapRef.ptr) &&
      !spscrapRef.ptr->GetExtraList().GetExtraFlag(PowerConnection)) {
    NiPointer<TESObjectREFR> spworkshop(Workshop_hCurrentWorkshop);
    if (spworkshop.ptr) {
      BSExtraData *extra = TESObjectREFR_GetExtraData(spworkshop.ptr, 0xbf);
      if (extra)
        Workshop_CheckPowerConnection(extra, *spscrapRef.ptr);
    }
  }
  if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull && Workshop_bActiveEdit)
    Workshop_CancelActiveEdit(&Context);
  Workshop_ScrapReference(&Context, &spscrapRef, pRewardsA);
  if (pRewardsA) {
    pRewardsA->Clear();
    delete pRewardsA;
  }
  BSFixedString strItemScrapped;
  BSFixedString_ctor_char(&strItemScrapped, "ItemScrapped");
  BSUIMessageData_SendUIStringMessage(InterfaceStrings_QWorkshopMenu(), UIMT_USER_EVENT, strItemScrapped);
  UIUtils_PlayMenuSound_char("UIWorkshopModeItemScrapGeneric");
  if (Workshop_bActiveEdit) {
    Workshop_CurrentPlacementItemData.Clear();
    Workshop_bEditMode = false;
    Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
    Workshop_bActiveEdit = false;
  }
  unsigned column = 0, total = 0;
  if (Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column) &&
      Workshop_GetAvailableCount(total, Workshop_uiCurrentRow, column) && total &&
      !(Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull && Workshop_bActiveEdit)) {
    ContextData workshopContext(*pPlayer_2);
    Workshop_ToggleEditMode(&workshopContext);
  }
  BSFixedString_dtor(&strItemScrapped);
}
}   // namespace ns_Workshop_RequestScrapCallback_OnAccept
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140247f00  shared/misc/Workshop.cpp:11555
namespace ns_Workshop_MainStatusHandler_ProcessEvent {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void Workshop_InitItemRecipeMaps();
extern "C" void* Workshop_ppAssignmentCategoryActorValueFormsA_1;
extern "C" void* Workshop_ppAssignmentCategoryActorValueFormsA_2;

extern "C" int Workshop_MainStatusHandler_ProcessEvent(void* self, uint32_t* arEvt)
{
    if (*arEvt == 2) {
        void* a = BSTSingletonImplicit_ActorValue_QInstance();
        Workshop_ppAssignmentCategoryActorValueFormsA_1 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x358);
        void* b = BSTSingletonImplicit_ActorValue_QInstance();
        Workshop_ppAssignmentCategoryActorValueFormsA_2 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x368);
        Workshop_InitItemRecipeMaps();
    }
    return Continue;
}
}   // namespace ns_Workshop_MainStatusHandler_ProcessEvent

// @f4 0x140247f40  shared/misc/Workshop.cpp:11974
extern "C" {
    void Workshop_HandleTurretLifeStateChange(void* param);
}

int32_t Workshop_WorkshopReferenceEventSink_ProcessEvent_Bleedout(void* self, void** arEvt)
{
    void* ptr = *arEvt;

    if (ptr != nullptr)
    {
        Workshop_HandleTurretLifeStateChange(ptr);
        return 0;
    }

    return 0;
}

// @f4 0x140247f60  shared/misc/Workshop.cpp:12017
namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_LocationLinked {
// src: PC_PDB_2019 0x140247f60
// Workshop::WorkshopReferenceEventSink::ProcessEvent: when shared workshop container refills are enabled and the
// event reports the workshop keyword, the workshop reference is looked up and queued for the container refill.

enum BSEventNotifyControl
{
    kContinue = 0
};


namespace LocationLinked
{
    struct Event
    {
        void* pLocationA;              // 0x00
        void* pLocationB;              // 0x08
        const BGSKeyword* pKeyword;    // 0x10
        bool Linked;                   // 0x18
    };
}




struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;   // 0x20
};


namespace Workshop
{
    class WorkshopReferenceEventSink
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(LocationLinked::Event const& arEvt,
            BSTEventSource<LocationLinked::Event>* apSource);
    };
}

extern bool Workshop_bEnabled;         // shared workshop container refills are enabled
extern BGSKeyword* Workshop_WorkshopLocationShareResourcesKeyword_pForm;  // the workshop keyword
extern void* Workshop_hCurrentWorkshop;        // handle of the workshop reference
extern void* TaskQueueInterface_pInstance;        // the task queue

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, void** appOut);
extern "C" void TaskQueueInterface_QueueRefillSharedWorkshopContainer(TaskQueueInterface* apQueue);

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(LocationLinked::Event const& arEvt,
    BSTEventSource<LocationLinked::Event>*)
{
    if (Workshop_bEnabled && arEvt.pKeyword == Workshop_WorkshopLocationShareResourcesKeyword_pForm)
    {
        TESObjectREFR* spworkshop = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hCurrentWorkshop, (void**)&spworkshop);
        TESObjectREFR* ref = spworkshop;
        if (ref)
        {
            TaskQueueInterface_QueueRefillSharedWorkshopContainer((TaskQueueInterface*)TaskQueueInterface_pInstance);
            ref->handleRef.DecRefCount();
        }
    }
    return kContinue;
}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_LocationLinked

// @f4 0x140247fe0  shared/misc/Workshop.cpp:11938
namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESHarvestEvent {
uint64_t ExtraDataList_GetLinkedRef(uint64_t, uint64_t, uint8_t);
uint64_t VatsEffectControl_Disable(uint8_t);

extern uint64_t Workshop_WorkshopItemKeyword_pForm;
extern uint8_t Workshop_bEnabled;

uint32_t Workshop_WorkshopReferenceEventSink_ProcessEvent_TESHarvestEvent(uint64_t self, uint64_t arEvt)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arEvt + 0x8);
    if (value1 == 0) {
        return Continue;
    }
    const uint64_t value2 = Workshop_WorkshopItemKeyword_pForm;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x100);
    const uint64_t callResult1 = ExtraDataList_GetLinkedRef(value3, value2, 1);
    if (callResult1 == 0) {
        return Continue;
    }
    const uint8_t value5 = Workshop_bEnabled;
    if (value5 == 0) {
        return Continue;
    }
    VatsEffectControl_Disable(1);
    return Continue;
}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_ProcessEvent_TESHarvestEvent

// @f4 0x140248330  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_BSTSet {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_BSTSet(HashTable* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned int* aKey)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (apTable) {
        entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSTSet

// @f4 0x140248390  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint {
// A node of the ordered index: inline sort keys followed by child links.
struct SearchNode {
    uint32_t keys[8];           // 0x00
    SearchNode* children[9];    // 0x20
    uint32_t count;             // 0x68
};

struct SearchTree {
    uint32_t unk00;             // 0x00
    uint32_t unk04;             // 0x04
    uint32_t unk08;             // 0x08
    uint32_t unk0C;             // 0x0C
    SearchNode* root;           // 0x10
};

// Looks up a key in the ordered index, descending through child links.
bool BSTBTreePolicy_QContainsKeyImpl_uint(SearchTree* tree, const uint32_t* arKey)
{
    SearchNode* root = tree->root;
    if (root) {
        SearchNode* node = root;
        bool found = false;
        for (;;) {
            uint32_t count = node->count;
            uint32_t low = 0;
            uint32_t high = count;
            if (count > 0) {
                while (low < high) {
                    uint32_t mid = (low + high) >> 1;
                    if (*arKey <= node->keys[mid])
                        high = mid;
                    else
                        low = mid + 1;
                }
                if (high < count && node->keys[high] == *arKey) {
                    found = true;
                    break;
                }
            }
            node = node->children[high];
            if (!node)
                break;
        }
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_uint

// @f4 0x140248420  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint_BSTScatterTableHeapAllocator {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Table* table, const uint32_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_uint_BSTScatterTableHeapAllocator

// @f4 0x1402484a0  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTSet {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool BSTScatterTableBase_QContainsKeyImpl_BSTSet(HashTable* table, const unsigned int* aKey)
{
    unsigned int hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSTSet

// @f4 0x1402486f0  shared/ai/ActorValue.h:321
namespace ns_ActorValue_QLOGIC_OPERATION {
// ActorValue_QLOGIC_OPERATION: the pointer at +0x408 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    void*    value;  // 408
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLOGIC_OPERATION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLOGIC_OPERATION

// @f4 0x140248710  shared/ai/ActorValue.h:322
namespace ns_ActorValue_QLOGIC_OUTPUT {
// ActorValue_QLOGIC_OUTPUT: the pointer at +0x410 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    void*    value;  // 410
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLOGIC_OUTPUT()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLOGIC_OUTPUT

// @f4 0x140248780  shared/ai/ActorValue.h:296
namespace ns_ActorValue_QPOWER_GENERATED {
void *BSTSingletonImplicit_ActorValue_QInstance();

void *ActorValue_QPOWER_GENERATED() {
  char *result = static_cast<char *>(BSTSingletonImplicit_ActorValue_QInstance());
  return *reinterpret_cast<void **>(result + 0x340);
}
}   // namespace ns_ActorValue_QPOWER_GENERATED

// @f4 0x1402487a0  shared/ai/ActorValue.h:297
namespace ns_ActorValue_QPOWER_RADIATION {
// ActorValue_QPOWER_RADIATION: the pointer at +0x348 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    void*    value;  // 348
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPOWER_RADIATION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPOWER_RADIATION

// @f4 0x1402487c0  shared/ai/ActorValue.h:298
namespace ns_ActorValue_QPOWER_REQUIRED {
// ActorValue_QPOWER_REQUIRED: the pointer at +0x350 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    void*    value;  // 350
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QPOWER_REQUIRED()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QPOWER_REQUIRED

// @f4 0x140248850  shared/ai/ActorValue.h:302
namespace ns_ActorValue_QRESOURCE_BED {
// ActorValue_QRESOURCE_BED: the pointer at +0x370 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    void*    value;  // 370
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESOURCE_BED()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESOURCE_BED

// @f4 0x140248870  shared/ai/ActorValue.h:299
namespace ns_ActorValue_QRESOURCE_FOOD {
// ActorValue_QRESOURCE_FOOD: the pointer at +0x358 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    void*    value;  // 358
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESOURCE_FOOD()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESOURCE_FOOD

// @f4 0x140248890  shared/ai/ActorValue.h:301
namespace ns_ActorValue_QRESOURCE_SAFETY {
// ActorValue_QRESOURCE_SAFETY: the pointer at +0x368 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    void*    value;  // 368
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESOURCE_SAFETY()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESOURCE_SAFETY

// @f4 0x1402488b0  shared/ai/ActorValue.h:300
namespace ns_ActorValue_QRESOURCE_WATER {
// ActorValue_QRESOURCE_WATER: the pointer at +0x360 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    void*    value;  // 360
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRESOURCE_WATER()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QRESOURCE_WATER

// @f4 0x140248b20  shared/ai/ActorValue.h:318
namespace ns_ActorValue_QWORKSHOP_ALLOW_UNSUPPORTED_STACKING {
// ActorValue_QWORKSHOP_ALLOW_UNSUPPORTED_STACKING: the pointer at +0x3F0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    void*    value;  // 3F0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_ALLOW_UNSUPPORTED_STACKING()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_ALLOW_UNSUPPORTED_STACKING

// @f4 0x140248b40  shared/ai/ActorValue.h:312
namespace ns_ActorValue_QWORKSHOP_ANYTHING_IS_GROUND {
// ActorValue_QWORKSHOP_ANYTHING_IS_GROUND: the pointer at +0x3C0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    void*    value;  // 3C0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_ANYTHING_IS_GROUND()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_ANYTHING_IS_GROUND

// @f4 0x140248b60  shared/ai/ActorValue.h:316
namespace ns_ActorValue_QWORKSHOP_CURRENT_DRAWS {
// ActorValue_QWORKSHOP_CURRENT_DRAWS: the pointer at +0x3E0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    void*    value;  // 3E0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_CURRENT_DRAWS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_CURRENT_DRAWS

// @f4 0x140248b80  shared/ai/ActorValue.h:315
namespace ns_ActorValue_QWORKSHOP_CURRENT_TRIANGLES {
// ActorValue_QWORKSHOP_CURRENT_TRIANGLES: the pointer at +0x3D8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    void*    value;  // 3D8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_CURRENT_TRIANGLES()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_CURRENT_TRIANGLES

// @f4 0x140248ba0  shared/ai/ActorValue.h:317
namespace ns_ActorValue_QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS {
// ActorValue_QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS: the pointer at +0x3E8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    void*    value;  // 3E8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS

// @f4 0x140248bc0  shared/ai/ActorValue.h:306
namespace ns_ActorValue_QWORKSHOP_ITEM_CLAMP_DIRECTION {
// ActorValue_QWORKSHOP_ITEM_CLAMP_DIRECTION: the pointer at +0x390 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    void*    value;  // 390
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_ITEM_CLAMP_DIRECTION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_ITEM_CLAMP_DIRECTION

// @f4 0x140248be0  shared/ai/ActorValue.h:305
namespace ns_ActorValue_QWORKSHOP_ITEM_OVERLAP {
// ActorValue_QWORKSHOP_ITEM_OVERLAP: the pointer at +0x388 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    void*    value;  // 388
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_ITEM_OVERLAP()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_ITEM_OVERLAP

// @f4 0x140248c00  shared/ai/ActorValue.h:314
namespace ns_ActorValue_QWORKSHOP_MAX_DRAWS {
// ActorValue_QWORKSHOP_MAX_DRAWS: the pointer at +0x3D0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    void*    value;  // 3D0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_MAX_DRAWS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_MAX_DRAWS

// @f4 0x140248c20  shared/ai/ActorValue.h:313
namespace ns_ActorValue_QWORKSHOP_MAX_TRIANGLES {
// ActorValue_QWORKSHOP_MAX_TRIANGLES: the pointer at +0x3C8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    void*    value;  // 3C8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_MAX_TRIANGLES()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_MAX_TRIANGLES

// @f4 0x140248c40  shared/ai/ActorValue.h:320
namespace ns_ActorValue_QWORKSHOP_POWER_CONNECTION {
// ActorValue_QWORKSHOP_POWER_CONNECTION: the pointer at +0x400 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    void*    value;  // 400
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_POWER_CONNECTION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_POWER_CONNECTION

// @f4 0x140248c60  shared/ai/ActorValue.h:311
namespace ns_ActorValue_QWORKSHOP_SNAP_POINT_RADIUS {
// ActorValue_QWORKSHOP_SNAP_POINT_RADIUS: the pointer at +0x3B8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    void*    value;  // 3B8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_SNAP_POINT_RADIUS()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_SNAP_POINT_RADIUS

// @f4 0x140248c80  shared/ai/ActorValue.h:319
namespace ns_ActorValue_QWORKSHOP_SNAP_TRANSMITS_POWER {
// ActorValue_QWORKSHOP_SNAP_TRANSMITS_POWER: the pointer at +0x3F8 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    void*    value;  // 3F8
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_SNAP_TRANSMITS_POWER()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_SNAP_TRANSMITS_POWER

// @f4 0x140248ca0  shared/ai/ActorValue.h:310
namespace ns_ActorValue_QWORKSHOP_STACKABLE_ITEM {
// ActorValue_QWORKSHOP_STACKABLE_ITEM: the pointer at +0x3B0 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    void*    value;  // 3B0
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QWORKSHOP_STACKABLE_ITEM()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QWORKSHOP_STACKABLE_ITEM

// @f4 0x140249f90  bscore/bstevent.h:131
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink {
struct IAllocatorFunctor;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* arrayBase,
                                  IAllocatorFunctor* functor,
                                  uint32_t capacity,
                                  uint32_t elemSize);
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* arrayBase,
                              void* data,
                              uint32_t dstIndex,
                              uint32_t srcIndex,
                              uint32_t count,
                              uint32_t elemSize);


struct IAllocatorFunctor {
    virtual bool Allocate(uint32_t num, uint32_t elemSize) = 0;
    virtual bool Reallocate(uint32_t minNewSizeInItems,
                            uint32_t frontCopyCount,
                            uint32_t shiftCount,
                            uint32_t backCopyCount,
                            uint32_t elemSize) = 0;
    virtual void Deallocate() = 0;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : public IAllocatorFunctor {
    Allocator* allocator;

    explicit BSTArrayAllocatorFunctor(Allocator* alloc) : allocator(alloc) {}

    virtual bool Allocate(uint32_t num, uint32_t elemSize);
    virtual bool Reallocate(uint32_t minNewSizeInItems,
                            uint32_t frontCopyCount,
                            uint32_t shiftCount,
                            uint32_t backCopyCount,
                            uint32_t elemSize);
    virtual void Deallocate();
};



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
        uint32_t idx = BSTArrayBase_AddUninitialized(&base, &functor, capacity, sizeof(T));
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
        BSTArrayBase_MoveItems(&base, data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::RegisterSink  // src: RTTI
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    lock.Lock();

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

    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_RegisterSink

// @f4 0x14024a140  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTSet {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTSet(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTSet
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14024a250  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTTuple3 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTTuple3(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTTuple3
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14024a360  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PowerUtils_GridConnection {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

inline void EnsureMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

// One slot of the hash set; a slot is free while its chain link is null.
struct HashEntry
{
    uint64_t key;
    HashEntry* chain;
};

struct HashSet
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    HashEntry* endOfChain;
    void* unk18;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_PowerUtils(HashEntry* table, uint32_t hash, HashEntry* source);
    void BSTScatterTableBase_Rehash_PowerUtils_GridConnection();
};

// Doubles the slot table (eight slots when empty) and re-inserts every used slot of the old table.
void HashSet::BSTScatterTableBase_Rehash_PowerUtils_GridConnection()
{
    uint32_t oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    EnsureMemoryManager();
    HashEntry* newEntries = static_cast<HashEntry*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(HashEntry), 0, false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        HashEntry* slot = newEntries;
        for (uint32_t remaining = newCapacity; remaining; --remaining)
        {
            slot->chain = 0;
            ++slot;
        }
    }

    if (oldEntries)
    {
        HashEntry* entry = oldEntries;
        while (oldCapacity--)
        {
            if (entry->chain)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_PowerUtils(entries, hash, entry);
            }
            ++entry;
        }
        EnsureMemoryManager();
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PowerUtils_GridConnection

// @f4 0x14024a470  bscore/BSTArray.inl:1040
void BSTArray_unsigned_int_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}

// @f4 0x14024a4d0  bscore/BSTArray.inl:1040
void BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14024a530  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTSet {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSTSet(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTSet

// @f4 0x14024a590  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTSet {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTSet(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTSet

// @f4 0x14024a5b0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_PowerUtils_GridConnection {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_PowerUtils_GridConnection(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_PowerUtils_GridConnection

// @f4 0x14024a5d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14024a670  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_BSTSet {
void BSTScatterTableBase_RemoveAtImpl_BSTSet(void*, void*);

void* BSTHashMapBase_RemoveAt_BSTSet(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_BSTSet(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSTSet

// @f4 0x14024a690  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTSet {
struct HashEntry {
    uint32_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t field_0c;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

struct HashIterator {
    HashEntry* current;
    HashEntry* end;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, int flags);

static bool IsEmpty(const HashEntry* current, const HashEntry* end)
{
    return current < end && current->next == 0;
}

// Removes the entry at a position of a chained hash table and returns the next occupied position.
HashIterator* BSTScatterTableBase_RemoveAtImpl_BSTSet(HashTable* table, HashIterator* result, HashIterator* aWhere)
{
    HashEntry* entry = aWhere->current;
    if (entry) {
        HashEntry* link = entry->next;
        if (link) {
            if (link == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                HashEntry* slot = &table->entries[(table->capacity - 1) & hash];
                if (slot != entry) {
                    while (slot->next != entry)
                        slot = slot->next;
                    slot->next = table->sentinel;
                }
                link = entry;
                ++entry;
            } else {
                entry->key = link->key;
                entry->value = link->value;
                entry->next = link->next;
                if (link < entry)
                    ++entry;
            }
            link->next = 0;
            ++table->freeCount;
        }
        while (IsEmpty(entry, aWhere->end))
            ++entry;
    }
    HashEntry* end = aWhere->end;
    result->current = entry;
    result->end = end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTSet

// @f4 0x14024a790  shared/misc/Workshop.cpp:2249
void PowerUtils_PowerGrid_RemoveEdgeFromNode(void* a, void* b, void* c, void* d);

void PowerUtils_PowerGrid_RemoveEdge(void* a, void* b, void* c, void* d)
{
    if (b == c)
        return;
    PowerUtils_PowerGrid_RemoveEdgeFromNode(a, b, c, d);
    PowerUtils_PowerGrid_RemoveEdgeFromNode(a, c, b, d);
}

// @f4 0x14024a7f0  shared/misc/Workshop.cpp:3597
namespace ns_PowerUtils_PowerGrid_RemoveEdgeFromNode {
// src: PC_PDB_2019 0x14024a7f0

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned int auiValue, unsigned int auiStart);
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiStart);
}


namespace PowerUtils {
// One edge of the power grid: the node it leads to and the wire/connector that makes it.
struct GridConnection {
    GridConnection(unsigned int auiToNode, unsigned int auiConnection) : uiToNode(auiToNode), uiConnection(auiConnection) {}
    bool operator==(const GridConnection& a) const { return uiToNode == a.uiToNode && uiConnection == a.uiConnection; }

    unsigned int uiToNode;
    unsigned int uiConnection;
};
}

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection> {
    unsigned int operator()(const PowerUtils::GridConnection& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class Storage>
struct BSTScatterTableEntry<K, K, Storage> {
    ~BSTScatterTableEntry() { pNext = 0; }
    const K& GetKey() const { return key; }

    K key;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    Entry* pEntries;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public BSTScatterTableHeapAllocator<typename Traits::entry_type> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    unsigned int size() const { return this->uiCapacity - this->uiFree; }

    __forceinline entry_type* Find(entry_type* apEntries, unsigned int auiHash, key_type aKey) const
    {
        entry_type* pResult = 0;
        if (apEntries) {
            entry_type* p = &apEntries[auiHash & (this->uiCapacity - 1)];
            if (p && p->pNext) {
                do {
                    if (p->GetKey() == aKey) {
                        pResult = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != this->pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(key_type aKey, mapped_type& aValue) const
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        entry_type* p = Find(this->pEntries, uiHash, aKey);
        bool bFound = p != 0;
        if (bFound) {
            aValue = p->value;
        }
        return bFound;
    }

    __forceinline bool RemoveAt(key_type aKey)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        if (this->pEntries) {
            entry_type* pEntry = &this->pEntries[uiHash & (this->uiCapacity - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->GetKey() == aKey) {
                        entry_type* pNext = pEntry->pNext;
                        if (pNext == this->pSentinel) {
                            if (pPrev) {
                                pPrev->pNext = this->pSentinel;
                            }
                            pEntry->~entry_type();
                        } else {
                            pEntry->~entry_type();
                            memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                            pNext->pNext = 0;
                        }
                        ++this->uiFree;
                        return true;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != this->pSentinel);
            }
        }
        return false;
    }

protected:
    ~BSTScatterTableBase();
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTable : public BSTScatterTableBase<Traits> {
public:
    ~BSTScatterTable() {}
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
struct BSTDefaultScatterTable {
    typedef BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Type;
};

// src: PC_PDB_2019 (class name)
template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTScatterTableHeader, public Table<K, V>::Type {
};

// src: PC_PDB_2019 (class name)
template <class K, template <class> class Hash>
class BSTSet : public BSTScatterTableHeader,
               public BSTScatterTable<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, Hash<K>,
                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
public:
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

namespace PowerUtils {
// src: PC_PDB_2019 (class name)
class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> ConnectionSet;

private:
    void RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection);

public:
    BSTHashMap<unsigned int, ConnectionSet*, BSTDefaultScatterTable> AdjacencyMap;  // +0x00
    uint64_t LoadGameDataA[3];                                                        // +0x30 (BSTArray<GridSaveLoadData>)
    unsigned int LoadElement;                                                         // +0x48
    uint64_t CurrentlyPoweredA[3];                                                    // +0x50 (BSTArray<unsigned int>)
    float fCapacity;                                                                  // +0x68
    float fLoad;                                                                      // +0x6c
};

// src: PC_PDB_2019 0x14024a7f0
void PowerGrid::RemoveEdgeFromNode(TESObjectREFR* apFromNode, TESObjectREFR* apToNode, TESObjectREFR* apConnection)
{
    ConnectionSet* pConnections;
    if (AdjacencyMap.GetAt(apFromNode->iFormID, pConnections)) {
        if (pConnections) {
            GridConnection kConnection(apToNode->iFormID, apConnection ? apConnection->iFormID : 0);
            pConnections->RemoveAt(kConnection);
            if (pConnections->size() == 0) {
                delete pConnections;
                AdjacencyMap.RemoveAt(apFromNode->iFormID);
            }
        }
    }
}
}
}   // namespace ns_PowerUtils_PowerGrid_RemoveEdgeFromNode

// @f4 0x14024aa30  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_PowerUtils {
// Nested record holding the bucket table.  src: reasoned name — the table is read
// from +0x20 of the record that sits at +8 of the container.
struct SubOwner {
    uint8_t pad0[0x20];
    void* table;
};

// Container whose nested record is used for the lookup.  src: reasoned name.
struct LookupContainer {
    uint8_t pad0[8];
    SubOwner sub;
};

// Hashes a 64-bit key with a seed into a 64-bit result.  src: modding community.
void BSCRC32_GenerateCRC_uint64(uint64_t* hash, uint64_t value, uint32_t seed);

// Looks a key up in the table and writes the found entry to out.  src: reasoned name.
bool BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(void* owner, void* table, uint32_t hash, const uint64_t* key, void* out);

bool BSTSetBase_RemoveElement_PowerUtils(LookupContainer* self, const uint64_t* arElem)
{
    uint32_t out;
    uint64_t hash;
    SubOwner* sub = &self->sub;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(sub, sub->table, (uint32_t)hash, arElem, &out);
}
}   // namespace ns_BSTSetBase_RemoveElement_PowerUtils

// @f4 0x14024aa80  bscore/bstbtree.h:767
namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_TESObjectREFR {
struct SearchTree;

struct TreeEntry
{
    uint32_t key;
    uint32_t value;
};

struct TreeNode
{
    TreeEntry entries[6];
    TreeNode* children[7];
    uint32_t count;
};

void BSTBTreePolicy_HandleUnderflow_TESObjectREFR(SearchTree* tree, TreeNode* parent, TreeNode* child,
                    uint32_t* underflow, uint32_t index);

void BSTBTreePolicy_RemoveEntryFromNonLeaf_TESObjectREFR(SearchTree* tree, TreeNode* apNode, TreeNode* apNextNode,
                    uint32_t* aruiHeightModified, uint32_t auiRight)
{
    const uint32_t newCount = apNextNode->count - 1;
    TreeNode* child = apNextNode->children[newCount + 1];
    if (child)
    {
        BSTBTreePolicy_RemoveEntryFromNonLeaf_TESObjectREFR(tree, apNode, child, aruiHeightModified, auiRight);
        if (*aruiHeightModified)
            return BSTBTreePolicy_HandleUnderflow_TESObjectREFR(tree, apNextNode, child, aruiHeightModified, apNextNode->count);
    }
    else
    {
        apNextNode->children[newCount + 1] = apNode->children[auiRight + 1];
        memcpy_s(&apNode->entries[auiRight], sizeof(TreeEntry), &apNextNode->entries[newCount], sizeof(TreeEntry));
        memcpy_s(&apNode->children[1] + auiRight, sizeof(TreeNode*), &apNextNode->children[1] + newCount, sizeof(TreeNode*));
        apNextNode->count = newCount;
        *aruiHeightModified = newCount < 3;
    }
}
}   // namespace ns_BSTBTreePolicy_RemoveEntryFromNonLeaf_TESObjectREFR

// @f4 0x14024ab70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_RemoveFast {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void Workshop_DeletedItemInfoPtrArray::BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(Workshop_DeletedItemInfo*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14024abd0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BuildableAreaEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_RemoveFast_BuildableAreaEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BuildableAreaEvent

// @f4 0x14024ac30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemDestroyedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_RemoveFast_ItemDestroyedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemDestroyedEvent

// @f4 0x14024ac90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemGrabbedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_RemoveFast_ItemGrabbedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemGrabbedEvent

// @f4 0x14024acf0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemMovedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_RemoveFast_ItemMovedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemMovedEvent

// @f4 0x14024ad50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemPlacedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_RemoveFast_ItemPlacedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemPlacedEvent

// @f4 0x14024adb0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemRepairedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_RemoveFast_ItemRepairedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemRepairedEvent

// @f4 0x14024ae10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_ItemScrappedEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_RemoveFast_ItemScrappedEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemScrappedEvent

// @f4 0x14024ae70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PickRefUpdateEvent {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_PickRefUpdateEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_RemoveFast_PickRefUpdateEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkPickRefUpdateEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PickRefUpdateEvent

// @f4 0x14024aed0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_PlacementStatusEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_RemoveFast_PlacementStatusEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlacementStatusEvent

// @f4 0x14024af30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PowerOffEvent {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_PowerOffEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_RemoveFast_PowerOffEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PowerOffEvent

// @f4 0x14024af90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PowerOnEvent {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_PowerOnEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_RemoveFast_PowerOnEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PowerOnEvent

// @f4 0x14024aff0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_WorkshopModeEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_RemoveFast_WorkshopModeEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_WorkshopModeEvent

// @f4 0x14024b050  bscore/BSTArray.inl:1121
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x14024b0e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_uint {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void PowerUtils_PowerGridPtrArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(PowerUtils_PowerGrid*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x14024b140  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_RemoveHeadPage_Workshop {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_RemoveHeadPage_Workshop(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_RemoveHeadPage_Workshop

// @f4 0x14024b1c0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_32 {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_32(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_32

// @f4 0x14024b240  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_PowerUtils {
struct Block {
    uint64_t raw[0x180 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_PowerUtils(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_PowerUtils(bool abFreeMemory) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_PowerUtils

// @f4 0x14024b2c0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(Object* object, bool abFreeMemory)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x14024b340  bscore/bstbtree.h:326
namespace ns_BSTBTreePolicy_RemoveImpl_TESObjectREFR {


template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeCount, unsigned int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry entries[6];     // 00
        Node* children[7];    // 30
        uint32_t count;       // 68
    };

    struct NoOpFunctor
    {
    };

    bool RemoveImpl(const Key& arKey);

private:
    template <class Functor>
    bool RemoveEntry(Node* apNode, unsigned int& aruiUnderflow, const Key& arKey, Functor& arFunctor);

public:
    Allocator allocator;    // 00
    uint32_t uiSize;        // 08
    Node* pRoot;            // 10
    Node* pFreeNodes;       // 18
};

// src: PC_PDB_2019 0x14024b340
template <>
bool BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::RemoveImpl(TESObjectREFR* const& arKey)
{
    Node* root = pRoot;
    if (root)
    {
        NoOpFunctor functor;
        unsigned int underflow = 0;
        bool removed = RemoveEntry(root, underflow, arKey, functor);
        if (underflow && root->count == 0 && root->children[0])
        {
            pRoot = root->children[0];
            root->children[0] = pFreeNodes;
            root->count = 0;
            pFreeNodes = root;
        }
        uiSize -= removed;
        return removed;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_RemoveImpl_TESObjectREFR

// @f4 0x14024b3d0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTSet {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTSet(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSet(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTSet

// @f4 0x14024b420  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_PowerUtils_GridConnection {
// BSTScatterTableBase_RemoveImpl_PowerUtils_GridConnection: reports whether the map holds an entry for *a_key (the lookup also returns a flag that is not used here).

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(HashCode* a_out, void* a_key, int a_unk);

struct PointerKeyMap
{
    bool BSTScatterTableBase_RemoveImpl_PowerUtils_GridConnection(void** a_key);
    bool BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(void* a_entries, uint32_t a_hash, void** a_key, bool* a_value);

    unsigned char pad00[0x20];
    void* entries;
};

bool PointerKeyMap::BSTScatterTableBase_RemoveImpl_PowerUtils_GridConnection(void** aKey)
{
    bool value;
    HashCode hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_PowerUtils_GridConnection(entries, hash.value, aKey, &value);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_PowerUtils_GridConnection

// @f4 0x14024b470  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop

// @f4 0x14024b500  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_PowerUtils {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x180];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_PowerUtils(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x180) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x188);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0xc;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_PowerUtils

// @f4 0x14024b590  bscore/BSTObjectArena.h:72
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}

// @f4 0x14024c230  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTSet(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTSet(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_BSTScatterTableHeapAllocator

// @f4 0x14024c380  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTTuple3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2

// @f4 0x14024c4d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_PowerUtils {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_PowerUtils(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_PowerUtils

// @f4 0x14024c670  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x40];
    int m68;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x1c];
    void* m20;
    void* m28;
    uint8_t pad30[0x38];
    int m68;
};

struct StackObj40
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct StackObj50
{
    void* m0;
    int m8;
};

unsigned char BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet(Object* arKey, void* arValue, void* apArg1)
{
    unsigned char tmp;
    StackObj50 tmp2;
    StackObj40 tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.m0 = &tmp;
    tmp3.m8 = 0;
    tmp4 = 0;
    tmp2.m8 = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_PreviousValueInvokedDetect_EntryAccum(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.m0;
        value9->m28 = tmp3.m8;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.m8;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint_BSTScrapSet

// @f4 0x14024c790  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTSet(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTSet_PowerUtils_GridConnection_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSTSet(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSet_Workshop_2

// @f4 0x14024c820  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTTuple3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTTuple3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2

// @f4 0x14024c8b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_PowerUtils {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PowerUtils_GridConnection(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_PowerUtils(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PowerUtils_GridConnection_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PowerUtils_GridConnection(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_PowerUtils

// @f4 0x14024c9c0  shared/misc/Workshop.cpp:9245
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_Workshop_hknpClosestConnectPointCollector_SetParentConnectPoint {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiPoint3A, 0x10 bytes: a NiPoint3 padded to one aligned SIMD register; its operator= kept copy
// 0x1401863e0 is one movaps load and store)
__declspec(align(16)) class NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& pt) : NiPoint3(pt) {}
    NiPoint3A& operator+=(const NiPoint3A& pt) { _mm_store_ps(&x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); return *this; }
    NiPoint3A& operator*=(float fScalar) { _mm_store_ps(&x, _mm_mul_ps(_mm_set1_ps(fScalar), _mm_load_ps(&x))); return *this; }

    float pad_000c;
};

// src: PC_PDB_2019 (NiMatrix3, 0x30 bytes)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// src: PC_PDB_2019 (NiTransform, 0x40 bytes; operator*(const NiPoint3&) returns NiPoint3A, kept copy 0x14000a540)
class NiTransform
{
public:
    NiPoint3A operator*(const NiPoint3& kPoint) const
    {
        NiPoint3A kTranslate(m_Translate);
        // Q14: the rotation is written straight into the aligned result, then scaled and offset in place (the kept
        // copy's schedule; going through NiMatrix3::operator* and a NiPoint3 temporary orders the rows differently)
        NiPoint3A kResult;
        kResult.x = kPoint.x * m_Rotate.m_pEntry[0][0] + kPoint.y * m_Rotate.m_pEntry[1][0] + kPoint.z * m_Rotate.m_pEntry[2][0];
        kResult.y = kPoint.x * m_Rotate.m_pEntry[0][1] + kPoint.y * m_Rotate.m_pEntry[1][1] + kPoint.z * m_Rotate.m_pEntry[2][1];
        kResult.z = kPoint.x * m_Rotate.m_pEntry[0][2] + kPoint.y * m_Rotate.m_pEntry[1][2] + kPoint.z * m_Rotate.m_pEntry[2][2];
        kResult *= m_fScale;
        kResult += kTranslate;
        return kResult;
    }

    NiMatrix3 m_Rotate;      // 0x00
    NiPoint3 m_Translate;    // 0x30
    float m_fScale;          // 0x3c
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSConnectPoint
{
// src: reasoned layout (only the connect point's position at +0x28 is used here)
class Parent
{
public:
    char pad00[0x28];
    NiPoint3 kPosition;   // 0x28
};
}

// src: reasoned layout (the Havok hit collector base the PDB names; 0x400 bytes, of which only the early-out
// threshold at 0x10 and the hit count at 0x28 are used here)
class hknpUniqueBodyIdHitCollector
{
public:
    virtual ~hknpUniqueBodyIdHitCollector();

    // src: reasoned name (clears the hits and reopens the early-out threshold)
    void reset()
    {
        m_earlyOutThreshold = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        m_numHits = 0;
    }

    unsigned int m_hints;            // 0x08
    hkSimdReal m_earlyOutThreshold;  // 0x10
    char pad20[0x8];
    int m_numHits;                   // 0x28
    char pad2c[0x400 - 0x2c];
};

namespace Workshop
{
class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector
{
public:
    void SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint);

    const NiTransform& DetectTransfWS;     // 0x400
    NiPoint3 kParentConnectPointLocation;  // 0x408
    char pad414[0x560 - 0x414];
    BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spParentConnectPoint;   // 0x560
};
}

// src: PC_PDB_2019 0x14024c9c0
// Remembers the parent connect point, keeps its position in world space and restarts the hit collection.
void Workshop::hknpClosestConnectPointCollector::SetParentConnectPoint(const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspParentConnectPoint)
{
    spParentConnectPoint = arspParentConnectPoint;
    kParentConnectPointLocation = DetectTransfWS * arspParentConnectPoint->kPosition;
    reset();
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_SetParentConnectPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14024cb10  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize

// @f4 0x14024cba0  bscore/BSTArray.inl:380
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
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
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize

// @f4 0x14024cc30  bscore/BSTArray.inl:380
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_SetSize {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool BSTArrayHeapAllocator_Allocate(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool BSTArray_hknpShape_BSTArrayHeapAllocator_SetSize(uint32_t newCount);
};

bool PointerArray::BSTArray_hknpShape_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool resized = true;
    if (aiNewSize == 0)
    {
        Clear();
    }
    else if (aiNewSize == count)
    {
        resized = aiNewSize == count;
    }
    else if (aiNewSize > storage.capacity)
    {
        resized = storage.capacity == 0
            ? BSTArrayHeapAllocator_Allocate(&storage, aiNewSize, sizeof(void*))
            : BSTArrayHeapAllocator_Reallocate(&storage, aiNewSize, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = aiNewSize;
    return resized;
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_SetSize

// @f4 0x14024ccc0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_BSTTuple_TESBoundObject {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleTESBoundObjectUintArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_BSTTuple_TESBoundObject

// @f4 0x14024cd50  bscore/BSTArray.inl:380
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem() : a(0), b(0), c(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x14024cd50
bool Arr::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            uiSize = 0;
        }
    } else if (aiNewSize == uiSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, aiNewSize - uiSize);
            }
        } else if (aiNewSize >= uiSize) {
            ConstructRange(uiSize, aiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_SetSize

// @f4 0x14024ced0  bscore/bstbtree.h:898
// Removes slot a_index from two parallel seven-entry pointer arrays by shifting the slots after it (up to a_count)
// down by one.

struct PairedSlots
{
	void BSTBTreePolicy_ShiftLeft_TESObjectREFR(uint32_t a_index, uint32_t a_count);

	void* first[7];   // 00
	void* second[7];  // 38
};

void PairedSlots::BSTBTreePolicy_ShiftLeft_TESObjectREFR(uint32_t a_index, uint32_t a_count)
{
	uint32_t moved = a_count - a_index;
	if (moved) {
		uint64_t index = a_index;
		size_t bytes = (size_t)moved * sizeof(void*);
		memmove_s(&first[index], bytes, &first[index + 1], bytes);
		memmove_s(&second[index], bytes, &second[index + 1], bytes);
	}
}

// @f4 0x14024d650  shared/tesforms/world/TESObjectCELL.h:1286
uint64_t TESObjectCELL_Get3D();

uint64_t TESObjectCELL_StaticNode()
{
    const uint64_t callResult1 = TESObjectCELL_Get3D();
    if (!(callResult1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(callResult1 + 0x132);
        if (!(static_cast<uint16_t>(3) >= value2)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x128);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x18);
            return value4;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}

// @f4 0x14024ea10  shared/misc/Workshop.cpp:3136
namespace ns_PowerUtils_PowerGrid_UpdateDetectionForWirelessPower {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// shared end-of-chain marker of the scatter tables
extern char BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection[];

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    V& GetValue() { return second; }
    void SetValue(const V& value) { second = value; }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        second = value;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

// a set entry holds only the key
template <class K>
struct BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return first; }
    K& GetValue() { return first; }
    void SetValue(const K&) {}
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const K&, BSTScatterTableEntry* nextEntry)
    {
        first = key;
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : size(0), freeCount(0), lastFree(0), sentinel(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                --lastFree;
                lastFree &= size - 1;
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14022a800
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->SetValue(value);
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : Kernel(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_PowerUtils_GridConnection)) { this->entries = 0; }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

    template <class S>
    void ForEachImpl(S& shim) const;

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
struct BSTDefaultScatterTable;

namespace PowerUtils {
struct FindRadiatorLambda;
}

template <class K, template <class> class HashPolicy>
class BSTSet {
public:
    template <class F>
    void ForEach(const F& functor) const
    {
        SetForEachConstShimFunctor<F> shim(functor);
        table.BSTScatterTableBase_ForEachImpl_lambda_6c7925db(shim);
    }

    uint64_t unk00;
    struct Table : BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, HashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > {
        void BSTScatterTableBase_ForEachImpl_lambda_6c7925db(SetForEachConstShimFunctor<PowerUtils::FindRadiatorLambda>& shim) const;
    } table;
};

template <>
class BSTArray<unsigned int, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef unsigned int T;
    void Remove(uint32_t index, uint32_t count);

    uint32_t Find(const T& item) const
    {
        uint32_t count = this->size;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                index = i;
        }
        return index;
    }
};

namespace PowerUtils {

struct GridConnection {
    bool operator==(const GridConnection& other) const { return uiNode == other.uiNode && uiConnection == other.uiConnection; }

    unsigned int uiNode;
    unsigned int uiConnection;
};

struct GridSaveLoadData;

bool ItemInterruptsPower(TESObjectREFR& arRefr);
bool IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arRefr);

// finds the radiator among a node's connections
struct FindRadiatorLambda {
    TESObjectREFR*& pfoundPowerRadiator;
};

class PowerGrid {
public:
    typedef BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy> AdjacencySet;

    bool UpdateDetectionForWirelessPower(TESObjectREFR& arRefr, TESObjectREFR** apPowerRadiator);

    BSTHashMap<unsigned int, AdjacencySet*, BSTDefaultScatterTable> AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    unsigned int LoadElement;
    BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}

// src: PC_PDB_2019 0x14024ea10
// A wirelessly powered item stays powered while a working radiator it is connected to is in range; otherwise it
// leaves the powered list.
bool PowerUtils::PowerGrid::UpdateDetectionForWirelessPower(TESObjectREFR& arRefr, TESObjectREFR** apPowerRadiator)
{
    TESObjectREFR* pfoundPowerRadiator = 0;
    bool bDetected = false;
    AdjacencySet* pset;
    const unsigned int uiFormID = arRefr.iFormID;
    if (AdjacencyMap.GetAt(uiFormID, pset) && pset && !ItemInterruptsPower(arRefr)) {
        FindRadiatorLambda kFind = { pfoundPowerRadiator };
        pset->ForEach(kFind);
        if (pfoundPowerRadiator && !ItemInterruptsPower(*pfoundPowerRadiator) && IsWithinRadiatorRange(*pfoundPowerRadiator, arRefr))
            bDetected = true;
        else
            bDetected = false;
    }
    if (apPowerRadiator)
        *apPowerRadiator = pfoundPowerRadiator;
    if (!bDetected) {
        const unsigned int uiID = arRefr.iFormID;
        uint32_t index = CurrentlyPoweredA.Find(uiID);
        if (index < 0xffffffff)
            CurrentlyPoweredA.Remove(index, 1);
    }
    return bDetected;
}
}   // namespace ns_PowerUtils_PowerGrid_UpdateDetectionForWirelessPower

// @f4 0x14024eba0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_054c0f92 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_054c0f92;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_054c0f92(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_054c0f92(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_054c0f92;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_054c0f92

// @f4 0x14024ec20  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_0fbe6c20 {
namespace std
{
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct MemoryManager;
struct PowerGrid;
struct ConnectionVisitor;

struct ConnectionCallback
{
    const void* vtable;
    PowerGrid* grid;
    ConnectionVisitor* visitor;
};

extern const void* const std_Func_impl_vftable_lambda_0fbe6c20[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

ConnectionCallback* std_Func_impl_Copy_lambda_0fbe6c20(const ConnectionCallback* source, ConnectionCallback* _Where)
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<ConnectionCallback*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 32, 0, false));
        if (!_Where)
        {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = std_Func_impl_vftable_lambda_0fbe6c20;
    _Where->grid = source->grid;
    _Where->visitor = source->visitor;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_0fbe6c20

// @f4 0x14024eca0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_1e2e2f32 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_1e2e2f32[];

Object* std_Func_impl_Copy_lambda_1e2e2f32(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_1e2e2f32;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_1e2e2f32

// @f4 0x14024ed20  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_8ecb0e8b {
struct MemoryManager;
struct GridAdjacencyVisitor
{
    const void* vtable;
    void* capturedContext;

    GridAdjacencyVisitor* std_Func_impl_Copy_lambda_8ecb0e8b(GridAdjacencyVisitor* destination) const;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_lambda_8ecb0e8b;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridAdjacencyVisitor* GridAdjacencyVisitor::std_Func_impl_Copy_lambda_8ecb0e8b(GridAdjacencyVisitor* _Where) const
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = static_cast<GridAdjacencyVisitor*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false));
        if (!_Where)
            std::_Xbad_alloc();
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_8ecb0e8b;
    _Where->capturedContext = capturedContext;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_8ecb0e8b

// @f4 0x14024ed90  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_929d9fe2 {
// FuncImpl::_Copy: std::_Func_impl<...>::_Copy, virtual slot 0. // src: RTTI (owner in pack.json)

extern "C" {
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern char std_Func_impl_vftable_lambda_929d9fe2[];
    extern void* imp_Xbad_alloc_std_YAXXZ;
    void MemoryManager_UpdateInitState(void*, void*);
    void* MemoryManager_Allocate(void*, unsigned long long, unsigned long long, unsigned long long);
}

__declspec(noreturn) inline void bad_alloc()
{
    ((void(*)())imp_Xbad_alloc_std_YAXXZ)();
}

struct CallableState {
    unsigned long long word0;
    unsigned long long word1;
    unsigned long long word2;
};

struct FuncImpl {
    void* vptr;
    CallableState callable;
    char allocator;

    void* _Copy(void* where);
};

void* FuncImpl::_Copy(void* _Where)
{
    if (_Where == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* p = 0;
        if ((p = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0)) == 0)
            bad_alloc();
        _Where = p;
    }
    *(void**)_Where = std_Func_impl_vftable_lambda_929d9fe2;
    ((unsigned long long*)_Where)[1] = callable.word0;
    ((unsigned long long*)_Where)[2] = callable.word1;
    ((unsigned long long*)_Where)[3] = callable.word2;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_929d9fe2

// @f4 0x14024ee10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_9656ec23 {
struct MemoryManager;
struct GridConnectionVisitorVTable;
struct GridConnectionVisitorContext;

struct GridConnectionVisitor
{
    const GridConnectionVisitorVTable* vtable;
    GridConnectionVisitorContext* context;
    std::allocator<GridConnectionVisitor> allocator;
};

extern const GridConnectionVisitorVTable std_Func_impl_vftable_lambda_9656ec23;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridConnectionVisitor* std_Func_impl_Copy_lambda_9656ec23(const GridConnectionVisitor* visitor,
                                    GridConnectionVisitor* _Where)
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = static_cast<GridConnectionVisitor*>(
            MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(GridConnectionVisitor), 0, false));
        if (!_Where)
            std::_Xbad_alloc();
    }

    _Where->vtable = &std_Func_impl_vftable_lambda_9656ec23;
    _Where->context = visitor->context;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_9656ec23

// @f4 0x14024ee80  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_99b9e662 {
// std::_Func_impl callable-object copy thunk.
// src: RTTI (?$_Func_impl::U?$_Callable_obj::V<lambda_99b9e662d59d0132ee41231>)

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_99b9e662;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_99b9e662(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_99b9e662(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_99b9e662;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_99b9e662

// @f4 0x14024ef00  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a3113fde {
extern char std_Func_impl_vftable_lambda_a3113fde;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_a3113fde(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a3113fde;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a3113fde

// @f4 0x14024ef70  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_ad2bacf6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	char pad28[0x8];
};
extern void* std_Func_impl_vftable_lambda_ad2bacf6[];

Object* std_Func_impl_Copy_lambda_ad2bacf6(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_ad2bacf6;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u20 = apThis->u20;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_ad2bacf6

// @f4 0x14024f000  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c29ad068 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_c29ad068;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Copy_lambda_c29ad068(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Copy_lambda_c29ad068(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_c29ad068;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c29ad068

// @f4 0x14024f080  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_e0e04721 {
struct MemoryManager;
struct GridVisitorOperations;

struct GridVisitor
{
    const GridVisitorOperations* operations;
    uint8_t callable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const GridVisitorOperations std_Func_impl_vftable_lambda_e0e04721;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateVisitor(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

GridVisitor* std_Func_impl_Copy_lambda_e0e04721(const GridVisitor* source, GridVisitor* _Where)
{
    if (!_Where)
    {
        _Where = static_cast<GridVisitor*>(AllocateVisitor(sizeof(GridVisitor)));
        if (!_Where)
            std::_Xbad_alloc();
    }

    _Where->operations = &std_Func_impl_vftable_lambda_e0e04721;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_e0e04721

// @f4 0x14024f0e0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_f84b8c60 {
extern char std_Func_impl_vftable_lambda_f84b8c60;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_lambda_f84b8c60(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_f84b8c60;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_f84b8c60

// @f4 0x14024f150  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_054c0f92 {
struct MemoryManager;
struct GridVisitor;

struct GridVisitorOperations
{
    void (*copy)(GridVisitor*);
    void (*move)(GridVisitor*);
    void (*invoke)(GridVisitor*);
    void (*type)(GridVisitor*);
    void (*release)(GridVisitor*, bool);
    void (*destroy)(GridVisitor*, bool);
};

struct GridVisitor
{
    const GridVisitorOperations* operations;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void std_Func_impl_Delete_this_lambda_054c0f92(GridVisitor* visitor, bool _Deallocate)
{
    visitor->operations->destroy(visitor, false);
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, visitor, false);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_054c0f92

// @f4 0x14024f1b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_0fbe6c20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0fbe6c20...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda0fbe6c20FuncImpl
{
    virtual Lambda0fbe6c20FuncImpl* _Copy(void* where) = 0;
    virtual Lambda0fbe6c20FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0fbe6c20FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda0fbe6c20FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_0fbe6c20

// @f4 0x14024f210  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_1e2e2f32 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_1e2e2f32...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda1e2e2f32FuncImpl
{
    virtual Lambda1e2e2f32FuncImpl* _Copy(void* where) = 0;
    virtual Lambda1e2e2f32FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda1e2e2f32FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda1e2e2f32FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_1e2e2f32

// @f4 0x14024f270  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_8ecb0e8b {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct GridAdjacencyCallable
{
    virtual void Copy();
    virtual void Move();
    virtual void _Do_call();
    virtual void TargetType();
    virtual void DestroyAndDeallocate();
    virtual void Destroy(bool deallocate);

    void std_Func_impl_Delete_this_lambda_8ecb0e8b(bool deallocate);
};

void GridAdjacencyCallable::std_Func_impl_Delete_this_lambda_8ecb0e8b(bool _Deallocate)
{
    Destroy(false);
    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_8ecb0e8b

// @f4 0x14024f2d0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_929d9fe2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CallableImpl {
    virtual void _Copy() = 0;
    virtual void _Move() = 0;
    virtual void _Do_call() = 0;
    virtual void _Target_type() = 0;
    virtual void _Delete_this() = 0;
    virtual void Slot5(bool deallocate) = 0;
};

void std_Func_impl_Delete_this_GridConnection(CallableImpl* object, bool _Deallocate)
{
    object->Slot5(false);

    if (_Deallocate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_929d9fe2

// @f4 0x14024f330  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_9656ec23 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_9656ec23...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda9656ec23FuncImpl
{
    virtual Lambda9656ec23FuncImpl* _Copy(void* where) = 0;
    virtual Lambda9656ec23FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda9656ec23FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda9656ec23FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_9656ec23

// @f4 0x14024f390  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_99b9e662 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_99b9e662...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambda99b9e662FuncImpl
{
    virtual Lambda99b9e662FuncImpl* _Copy(void* where) = 0;
    virtual Lambda99b9e662FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda99b9e662FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda99b9e662FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_99b9e662

// @f4 0x14024f3f0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a3113fde {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a3113fde...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaa3113fdeFuncImpl
{
    virtual Lambdaa3113fdeFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa3113fdeFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa3113fdeFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa3113fdeFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a3113fde

// @f4 0x14024f450  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_ad2bacf6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ad2bacf6...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaad2bacf6FuncImpl
{
    virtual Lambdaad2bacf6FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaad2bacf6FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaad2bacf6FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaad2bacf6FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_ad2bacf6

// @f4 0x14024f4b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c29ad068 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c29ad068...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdac29ad068FuncImpl
{
    virtual Lambdac29ad068FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac29ad068FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac29ad068FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac29ad068FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c29ad068

// @f4 0x14024f510  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_e0e04721 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_e0e04721...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdae0e04721FuncImpl
{
    virtual Lambdae0e04721FuncImpl* _Copy(void* where) = 0;
    virtual Lambdae0e04721FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdae0e04721FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdae0e04721FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_e0e04721

// @f4 0x14024f570  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_f84b8c60 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f84b8c60...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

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

struct Lambdaf84b8c60FuncImpl
{
    virtual Lambdaf84b8c60FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf84b8c60FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf84b8c60FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaf84b8c60FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_f84b8c60

// @f4 0x14024f5d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_054c0f92 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_054c0f92_operator_call(void*);

void std_Func_impl_Do_call_lambda_054c0f92(Object* apArg1)
{
    Workshop_lambda_054c0f92_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_054c0f92

// @f4 0x14024f5e0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_0fbe6c20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_0fbe6c20_operator_call(void*);

void std_Func_impl_Do_call_lambda_0fbe6c20(Object* apArg1)
{
    Workshop_lambda_0fbe6c20_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_0fbe6c20

// @f4 0x14024f5f0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_1e2e2f32 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_1e2e2f32_operator_call(void*);

void std_Func_impl_Do_call_lambda_1e2e2f32(Object* apArg1)
{
    Workshop_lambda_1e2e2f32_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_1e2e2f32

// @f4 0x14024f600  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_8ecb0e8b {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_8ecb0e8b_operator_call(void*);

void std_Func_impl_Do_call_lambda_8ecb0e8b(Object* apArg1)
{
    Workshop_lambda_8ecb0e8b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_8ecb0e8b

// @f4 0x14024f610  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_929d9fe2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_929d9fe2_operator_call(void*);

void std_Func_impl_Do_call_lambda_929d9fe2(Object* apArg1)
{
    Workshop_lambda_929d9fe2_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_929d9fe2

// @f4 0x14024f620  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_9656ec23 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_9656ec23_operator_call(void*);

void std_Func_impl_Do_call_lambda_9656ec23(Object* apArg1)
{
    Workshop_lambda_9656ec23_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_9656ec23

// @f4 0x14024f630  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_99b9e662 {
namespace BSContainer {
enum ForEachResult { FOR_EACH_RESULT_CONTINUE = 1 };
}

namespace PowerUtils {
struct GridConnection {
    uint32_t uiConnection;
    uint32_t uiConnector;
};

class PowerGrid;
}

namespace std {
struct _Nil {};
}

struct GridAdjacencyMapNode {
    uint32_t uiFormID;
    uint8_t pad04[4];
    PowerUtils::PowerGrid* pConnectionSet;
};

struct FuncImplLambda {
    uint8_t pad0[8];
    GridAdjacencyMapNode* callable;
    PowerUtils::PowerGrid** gridPtr;
};

void PowerUtils_PowerGrid_AddEdgeToNode(PowerUtils::PowerGrid* grid, uint32_t a, uint32_t b, uint32_t c);

// src: PC_PDB_2019 0x14024f630
BSContainer::ForEachResult FuncImplLambda_Do_call(FuncImplLambda* obj, const PowerUtils::GridConnection& _V0)
{
    GridAdjacencyMapNode* callable = obj->callable;
    uint32_t node = callable->uiFormID;
    uint32_t connector = _V0.uiConnector;
    uint32_t connection = _V0.uiConnection;
    PowerUtils::PowerGrid* grid = *obj->gridPtr;
    if (node != connection)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(grid, node, connection, connector);
        PowerUtils_PowerGrid_AddEdgeToNode(grid, connection, node, connector);
    }
    return BSContainer::FOR_EACH_RESULT_CONTINUE;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_99b9e662

// @f4 0x14024f6a0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_a3113fde {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_a3113fde_operator_call(void*);

void std_Func_impl_Do_call_lambda_a3113fde(Object* apArg1)
{
    Workshop_lambda_a3113fde_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_a3113fde

// @f4 0x14024f6b0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_ad2bacf6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_ad2bacf6_operator_call(void*);

void std_Func_impl_Do_call_lambda_ad2bacf6(Object* apArg1)
{
    Workshop_lambda_ad2bacf6_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_ad2bacf6

// @f4 0x14024f6c0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c29ad068 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void Workshop_lambda_c29ad068_operator_call(void*);

void std_Func_impl_Do_call_lambda_c29ad068(Object* apArg1)
{
    Workshop_lambda_c29ad068_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c29ad068

// @f4 0x14024f6d0  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_e0e04721 {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float real_bf800000;

extern "C" int32_t std_Func_impl_Do_call_lambda_e0e04721(void* self, uint32_t* _V0)
{
    void* obj = TESForm_GetFormByNumericID(*_V0);
    if (obj != nullptr) {
        void* mgr = BSTSingletonImplicit_ActorValue_QInstance();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = BSTSingletonImplicit_ActorValue_QInstance();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                real_bf800000);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_e0e04721

// @f4 0x14024f730  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_f84b8c60 {
enum class ForEachResult : int;
struct GridAdjacencyMapNode;
struct GridAdjacencyMap;

struct GridAdjacencyCallback
{
    GridAdjacencyMap* map;
};

ForEachResult Workshop_lambda_f84b8c60_operator_call(GridAdjacencyCallback* callback, GridAdjacencyMapNode& node);

class GridAdjacencyVisitor
{
public:
    ForEachResult std_Func_impl_Do_call_lambda_f84b8c60(GridAdjacencyMapNode& node);

private:
    const void* vtable;
    GridAdjacencyCallback callback;
};

ForEachResult GridAdjacencyVisitor::std_Func_impl_Do_call_lambda_f84b8c60(GridAdjacencyMapNode& _V0)
{
    return Workshop_lambda_f84b8c60_operator_call(&callback, _V0);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_f84b8c60

// @f4 0x14024f740  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_054c0f92_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f750  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_054c0f92_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f760  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_0fbe6c20_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f770  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_0fbe6c20_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f780  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_1e2e2f32_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f790  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_1e2e2f32_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f7a0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_8ecb0e8b_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f7b0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_8ecb0e8b_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f7c0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_929d9fe2_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f7d0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_929d9fe2_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f7e0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_9656ec23_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f7f0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_9656ec23_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f800  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_99b9e662_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f810  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_99b9e662_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f820  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_a3113fde_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f830  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_a3113fde_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f840  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_ad2bacf6_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f850  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_ad2bacf6_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f860  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_c29ad068_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f870  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_c29ad068_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f880  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_e0e04721_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f890  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_e0e04721_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f8a0  VC/xrefwrap:326
// Returns the object itself.
void* std_Callable_base_lambda_f84b8c60_0_Get_Workshop(void* self) { return self; }

// @f4 0x14024f8b0  VC/xrefwrap:321
// Returns the object itself.
void* std_Callable_base_lambda_f84b8c60_0_Get_Workshop_2(void* self) { return self; }

// @f4 0x14024f8c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_054c0f92 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_054c0f92(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_054c0f92

// @f4 0x14024f8d0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_0fbe6c20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_0fbe6c20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_0fbe6c20

// @f4 0x14024f8e0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_1e2e2f32 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_1e2e2f32(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_1e2e2f32

// @f4 0x14024f8f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_8ecb0e8b {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_8ecb0e8b(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_8ecb0e8b

// @f4 0x14024f900  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_929d9fe2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_929d9fe2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_929d9fe2

// @f4 0x14024f910  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_9656ec23 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_9656ec23(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_9656ec23

// @f4 0x14024f920  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_99b9e662 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_99b9e662(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_99b9e662

// @f4 0x14024f930  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a3113fde {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a3113fde(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a3113fde

// @f4 0x14024f940  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_ad2bacf6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_ad2bacf6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_ad2bacf6

// @f4 0x14024f950  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c29ad068 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c29ad068(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c29ad068

// @f4 0x14024f960  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_e0e04721 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_e0e04721(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_e0e04721

// @f4 0x14024f970  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_f84b8c60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_f84b8c60(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_f84b8c60

// @f4 0x14024f980  VC/functional:515
namespace ns_std_Func_class_Local_GridAdjacencyMapNode {
class NiPointer {
public:
    bool std_Func_class_Local_GridAdjacencyMapNode();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_GridAdjacencyMapNode()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_GridAdjacencyMapNode

// @f4 0x14024f990  VC/functional:515
namespace ns_std_Func_class_Local_GridConnection {
class NiPointer {
public:
    bool std_Func_class_Local_GridConnection();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_GridConnection()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_GridConnection

// @f4 0x14024f9a0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_054c0f92 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_054c0f92;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_054c0f92(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_054c0f92(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_054c0f92;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_054c0f92

// @f4 0x14024fa20  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_0fbe6c20 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_0fbe6c20;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_0fbe6c20(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_0fbe6c20(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_0fbe6c20;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_0fbe6c20

// @f4 0x14024faa0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_1e2e2f32 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_1e2e2f32[];

Object* std_Func_impl_Move_lambda_1e2e2f32(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_1e2e2f32;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_1e2e2f32

// @f4 0x14024fb20  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_8ecb0e8b {
extern char std_Func_impl_vftable_lambda_8ecb0e8b;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_8ecb0e8b(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_8ecb0e8b;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_8ecb0e8b

// @f4 0x14024fb90  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_929d9fe2 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
};
extern void* std_Func_impl_vftable_lambda_929d9fe2[];

Object* std_Func_impl_Move_lambda_929d9fe2(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x28, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_929d9fe2;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_929d9fe2

// @f4 0x14024fc10  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_9656ec23 {
extern char std_Func_impl_vftable_lambda_9656ec23;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_9656ec23(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_9656ec23;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_9656ec23

// @f4 0x14024fc80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_99b9e662 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern char std_Func_impl_vftable_lambda_99b9e662;
extern void MemoryManager_UpdateInitState(char* scratch, int* flag);
extern void* MemoryManager_Allocate(char* scratch, size_t size, size_t align, size_t hint);

namespace std
{
	__declspec(noreturn) __declspec(dllimport) void _Xbad_alloc();
}

struct FuncImpl
{
	void* vftable;
	void* field08;
	void* field10;

	FuncImpl* std_Func_impl_Move_lambda_99b9e662(FuncImpl* dest);
};

FuncImpl* FuncImpl::std_Func_impl_Move_lambda_99b9e662(FuncImpl* _Where)
{
	if (_Where == 0)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

		_Where = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
		if (_Where == 0)
			std::_Xbad_alloc();
	}

	_Where->vftable = &std_Func_impl_vftable_lambda_99b9e662;
	_Where->field08 = this->field08;
	_Where->field10 = this->field10;
	return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_99b9e662

// @f4 0x14024fd00  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a3113fde {
extern char std_Func_impl_vftable_lambda_a3113fde;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_a3113fde(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_a3113fde;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_a3113fde

// @f4 0x14024fd70  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_ad2bacf6 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	char pad28[0x8];
};
extern void* std_Func_impl_vftable_lambda_ad2bacf6[];

Object* std_Func_impl_Move_lambda_ad2bacf6(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_ad2bacf6;
	pObject->u8 = apThis->u8;
	pObject->u10 = apThis->u10;
	pObject->u18 = apThis->u18;
	pObject->u20 = apThis->u20;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_ad2bacf6

// @f4 0x14024fe00  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c29ad068 {
struct MemoryManager;
struct GridVisitorOperations;
struct GridVisitorContext;
struct GridAdjacencyMap;

struct GridVisitor
{
    const GridVisitorOperations* operations;
    GridVisitorContext* context;
    GridAdjacencyMap* adjacencyMap;
    std::allocator<GridVisitor> allocator;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const GridVisitorOperations std_Func_impl_vftable_lambda_c29ad068;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

GridVisitor* std_Func_impl_Move_lambda_c29ad068(const GridVisitor* source, GridVisitor* _Where)
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        _Where = static_cast<GridVisitor*>(
            MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(GridVisitor), 0, false));
        if (!_Where)
            std::_Xbad_alloc();
    }

    _Where->operations = &std_Func_impl_vftable_lambda_c29ad068;
    _Where->context = source->context;
    _Where->adjacencyMap = source->adjacencyMap;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_c29ad068

// @f4 0x14024fe80  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_e0e04721 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_e0e04721[];

Object* std_Func_impl_Move_lambda_e0e04721(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_e0e04721;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_e0e04721

// @f4 0x14024fee0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_f84b8c60 {
extern char std_Func_impl_vftable_lambda_f84b8c60;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_lambda_f84b8c60(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_lambda_f84b8c60;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_f84b8c60

// @f4 0x14024ff70  VC/functional:239
// src: reasoned name

extern unsigned char lambda_054c0f92_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_054c0f92()
{
    return lambda_054c0f92_RTTI_Type_Descriptor;
}

// @f4 0x14024ff80  VC/functional:239
// src: reasoned name

extern unsigned char lambda_0fbe6c20_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_0fbe6c20()
{
    return lambda_0fbe6c20_RTTI_Type_Descriptor;
}

// @f4 0x14024ff90  VC/functional:239
// src: reasoned name

extern unsigned char lambda_1e2e2f32_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_1e2e2f32()
{
    return lambda_1e2e2f32_RTTI_Type_Descriptor;
}

// @f4 0x14024ffa0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_8ecb0e8b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_8ecb0e8b()
{
    return lambda_8ecb0e8b_RTTI_Type_Descriptor;
}

// @f4 0x14024ffb0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_929d9fe2_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_929d9fe2()
{
    return lambda_929d9fe2_RTTI_Type_Descriptor;
}

// @f4 0x14024ffc0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_9656ec23_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_9656ec23()
{
    return lambda_9656ec23_RTTI_Type_Descriptor;
}

// @f4 0x14024ffd0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_99b9e662_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_99b9e662()
{
    return lambda_99b9e662_RTTI_Type_Descriptor;
}

// @f4 0x14024ffe0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a3113fde_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a3113fde()
{
    return lambda_a3113fde_RTTI_Type_Descriptor;
}

// @f4 0x14024fff0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_ad2bacf6_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_ad2bacf6()
{
    return lambda_ad2bacf6_RTTI_Type_Descriptor;
}

// @f4 0x140250000  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c29ad068_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c29ad068()
{
    return lambda_c29ad068_RTTI_Type_Descriptor;
}

// @f4 0x140250010  VC/functional:239
// src: reasoned name

extern unsigned char lambda_e0e04721_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_e0e04721()
{
    return lambda_e0e04721_RTTI_Type_Descriptor;
}

// @f4 0x140250020  VC/functional:239
// src: reasoned name

extern unsigned char lambda_f84b8c60_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_f84b8c60()
{
    return lambda_f84b8c60_RTTI_Type_Descriptor;
}

// @f4 0x140250030  VC/functional:515
namespace ns_std_Func_class_Tidy_GridAdjacencyMapNode {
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
void std_Func_class_Tidy_GridAdjacencyMapNode(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_GridAdjacencyMapNode

// @f4 0x140250060  VC/functional:515
namespace ns_std_Func_class_Tidy_GridConnection {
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
void std_Func_class_Tidy_GridConnection(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(block != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_GridConnection

// @f4 0x140250090  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpShapeInstance_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x140250090
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};










struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hknpShapeInstance_clearAndDeallocate

// @f4 0x140250170  Havok/common/base/container/array/hkarray.inl:169
// hkArrayBase_hkAabb_clearAndDeallocate: empties an array of 32-byte entries. Unless bit 31 of the capacity word says
// the storage is not owned, the buffer goes back to a_allocator; the array is then left empty
// and marked as not owning any storage.

class ScrapAllocator
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Deallocate(void* a_block, unsigned int a_bytes);
};

struct Entry32
{
    unsigned char pad00[0x20];
};

struct Entry32Array
{
    Entry32* data;
    unsigned int size;
    int capacity;
};

void hkArrayBase_hkAabb_clearAndDeallocate(Entry32Array* a_array, ScrapAllocator* a_allocator)
{
    a_array->size = 0;
    if (a_array->capacity >= 0) {
        a_allocator->Deallocate(a_array->data, (a_array->capacity & 0x3fffffff) * sizeof(Entry32));
    }
    a_array->data = 0;
    a_array->capacity = 0x80000000;
}

// @f4 0x1402501d0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:107
namespace ns_dispatchClosestPointsQuery_Workshop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hknpShapeSignals;
class hknpCollisionQueryCollector;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x1402501d0
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace ns_dispatchClosestPointsQuery_Workshop

// @f4 0x140250370  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:129
namespace ns_dispatchShapeCastQuery_Workshop {
class hknpShape
{
public:
    virtual void V0();
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual unsigned int GetType();
};

struct Key
{
    uint16_t a;
    uint32_t b;
    uint64_t c;
};

struct Transform
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint32_t d;
};

struct Info
{
    Info(const Key& k, const Transform& t, hknpShape* s) throw()
    {
        key.a = k.a;
        key.b = k.b;
        key.c = k.c;
        transform.a = t.a;
        transform.b = t.b;
        transform.c = t.c;
        transform.d = t.d;
        shape = s;
    }

    Key key;
    Transform transform;
    hknpShape* shape;
};

class hknpCollisionFilter
{
public:
    virtual void V0();
    virtual void V1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void filterBodyPairs();
    virtual bool Check(int mode, bool flag, const Info* a, const Info* b);
};

struct Body
{
    hknpCollisionFilter* filter;
    Key key;
    uint64_t pad18;
    hknpShape* shape;
};

struct Context
{
    int* typeIndex;
};

typedef bool (*CollideFn)(Context* ctx, Body* a, const Transform* ta,
    hknpShape* shapeB, const Key* keyB, const Transform* tb,
    void* p8, bool p9, void* p10, void* p11);

struct Dispatcher
{
    CollideFn fns[1];
};

void dispatchShapeCastQuery_Workshop(Dispatcher* dispatchTable, Context* queryContext, Body* query,
    const Transform* queryShapeInfo, hknpShape* targetShape, const Key* targetShapeFilterData,
    const Transform* targetShapeInfo, void* queryToTarget, bool queryAndTargetSwapped, void* collector, void* startCollector)
{
    if (query->filter)
    {
        Info infoA(query->key, *queryShapeInfo, query->shape);
        Info infoB(*targetShapeFilterData, *targetShapeInfo, targetShape);
        if (!query->filter->Check(2, !queryAndTargetSwapped, &infoA, &infoB))
            return;
    }
    int typeA = queryContext->typeIndex[(int)query->shape->GetType()];
    dispatchTable->fns[queryContext->typeIndex[(int)targetShape->GetType()] + typeA * 11](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace ns_dispatchShapeCastQuery_Workshop

// @f4 0x140250520  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hknpBodyCinfo_expandOne {
// One 0x60-byte record of the array below.  src: reasoned (the record's
// constructor at hknpBodyCinfo_ctor initialises these fields).
class hknpShape;
struct hknpBodyCinfo {
    hknpShape* m_shape;
    uint32_t m_reservedBodyId;
    uint32_t m_motionId;
    uint32_t unk10;
    uint32_t m_collisionFilterInfo;
    uint32_t m_flags;
    uint32_t m_collisionLookAheadDistance;
    uint64_t m_name;
    uint64_t m_userData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t m_localFrame;
};

// A growable block of Element records.  src: reasoned (the growth helper
// hkArrayUtil_reserveMore reads the same three fields).
struct ElementArray {
    hknpBodyCinfo* data;
    int32_t size;
    uint32_t capacityFlags;
};

void hkArrayUtil_reserveMore(void* allocator, ElementArray* array, uint32_t itemSize);
void hknpBodyCinfo_ctor(hknpBodyCinfo* element);

// Appends one default-constructed record and returns it.
hknpBodyCinfo* hkArrayBase_hknpBodyCinfo_expandOne(ElementArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->capacityFlags & 0x3FFFFFFFu))
        hkArrayUtil_reserveMore(alloc, array, sizeof(hknpBodyCinfo));

    hknpBodyCinfo* element = &array->data[array->size];
    if (element)
        hknpBodyCinfo_ctor(element);

    return &array->data[array->size++];
}
}   // namespace ns_hkArrayBase_hknpBodyCinfo_expandOne

// @f4 0x1402506e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1009
namespace ns_initializeGetClosestPoints_Workshop {
// Fills a square table of handler pointers: defaults first, then entries enabled by the type mask.
struct HandlerTable {
    void* entry[11][11];
};

extern char notImplementedClosestPoints_Workshop;
extern char hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_convexVsExternMesh_Workshop;
extern char hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
extern char hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
extern char hknpClosestPointFuncs_convexVsHeightField_Workshop;
extern char hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
extern char nopClosestPoints_Workshop;
extern char hknpClosestPointFuncs_convexVsConvex_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop;
extern char hknpClosestPointFuncs_externMeshVsShape_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop;
extern char hknpClosestPointFuncs_compoundVsShape_Workshop;
extern char hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
extern char hknpClosestPointFuncs_compoundVsCompound_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_0_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_1_Workshop;
extern char unwrapLodShapeClosestPointsFunc_0_Workshop;
extern char unwrapLodShapeClosestPointsFunc_1_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
extern char unwrapMaskedShapeClosestPointsFunc_2_Workshop;
extern char unwrapLodShapeClosestPointsFunc_2_Workshop;
extern char unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;

inline void RegisterEntry(unsigned int mask, HandlerTable* table, int a, int b, void* fn)
{
    int bits = (1 << a) | (1 << b);
    if ((mask & bits) == bits) {
        table->entry[a][b] = fn;
    }
}

void initializeGetClosestPoints_Workshop(unsigned int shapeMask, HandlerTable* dispatchTable)
{
    for (int row = 0; row < 11; ++row) {
        for (int column = 0; column < 11; ++column) {
            RegisterEntry(0xFFFFFFFFu, dispatchTable, row, column, &notImplementedClosestPoints_Workshop);
        }
        dispatchTable->entry[row][0] = &nopClosestPoints_Workshop;
        dispatchTable->entry[0][row] = &nopClosestPoints_Workshop;
    }
    RegisterEntry(shapeMask, dispatchTable, 1, 1, &hknpClosestPointFuncs_convexVsConvex_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 1, 2, &hknpClosestPointFuncs_convexVsCompressedMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 1, 3, &hknpClosestPointFuncs_convexVsExternMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 1, 4, &hknpClosestPointFuncs_convexVsStaticCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 1, 5, &hknpClosestPointFuncs_convexVsDynamicCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 1, 6, &hknpClosestPointFuncs_convexVsHeightField_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 1, &hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 2, &hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 2, &hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 6, &hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 6, &hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 3, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 2, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 6, &hknpClosestPointFuncs_externMeshVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 3, &hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 2, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 3, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 6, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 4, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 4, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 4, 5, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 2, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 2, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 3, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 3, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 4, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 5, &hknpClosestPointFuncs_compoundVsCompound_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 5, 6, &hknpClosestPointFuncs_compoundVsShape_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 6, 5, &hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop);
    for (int index = 0; index < 11; ++index) {
        RegisterEntry(shapeMask, dispatchTable, 8, index, &unwrapMaskedShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(shapeMask, dispatchTable, index, 8, &unwrapMaskedShapeClosestPointsFunc_1_Workshop);
        RegisterEntry(shapeMask, dispatchTable, 7, index, &unwrapLodShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(shapeMask, dispatchTable, index, 7, &unwrapLodShapeClosestPointsFunc_1_Workshop);
        RegisterEntry(shapeMask, dispatchTable, 9, index, &unwrapScaledConvexShapeClosestPointsFunc_0_Workshop);
        RegisterEntry(shapeMask, dispatchTable, index, 9, &unwrapScaledConvexShapeClosestPointsFunc_1_Workshop);
    }
    RegisterEntry(shapeMask, dispatchTable, 8, 8, &unwrapMaskedShapeClosestPointsFunc_2_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 7, 7, &unwrapLodShapeClosestPointsFunc_2_Workshop);
    RegisterEntry(shapeMask, dispatchTable, 9, 9, &unwrapScaledConvexShapeClosestPointsFunc_2_Workshop);
}
}   // namespace ns_initializeGetClosestPoints_Workshop

// @f4 0x140250ab0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1090
namespace ns_initializeShapeCast_Workshop {
extern "C" {
void notImplementedShapeCast_Workshop();
void nopShapeCast_Workshop();
void hknpCastShapeFuncs_castShapeConvex_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop();
void hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop();
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop();
void unwrapMaskedShapeShapeCastFunc_0_Workshop();
void unwrapMaskedShapeShapeCastFunc_1_Workshop();
void unwrapLodShapeShapeCastFunc_0_Workshop();
void unwrapLodShapeShapeCastFunc_1_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_0_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_1_Workshop();
void unwrapMaskedShapeShapeCastFunc_2_Workshop();
void unwrapLodShapeShapeCastFunc_2_Workshop();
void unwrapScaledConvexShapeShapeCastFunc_2_Workshop();
}

typedef void (*DispatchFn)();

struct DispatchTable {
    DispatchFn entries[11][11];

    inline void set(int mask, int a, int b, DispatchFn fn) {
        int req = (1 << a) | (1 << b);
        if ((mask & req) == req) {
            entries[a][b] = fn;
        }
    }

    inline void setSymmetric(int mask, int a, int b, DispatchFn fnAB, DispatchFn fnBA) {
        set(mask, a, b, fnAB);
        set(mask, b, a, fnBA);
    }
};

static __forceinline void SetCastBlock(int shapeMask, DispatchTable& table, int col, DispatchFn fnPair1, DispatchFn fnCol) {
    int bit = 1 << col;
    if (shapeMask & bit) {
        for (int i = 0; i < 10; ++i) {
            if (i == 1) {
                table.set(shapeMask, col, 1, fnPair1);
            }
            table.set(shapeMask, i, col, fnCol);
        }
    }
}

// Initializes the 11x11 Havok shape-cast dispatch table from the enabled shape type bitmask.
// src: reasoned name
void InitializeCastShapeFunctions(int shapeMask, DispatchTable& dispatchTable) {
    for (int i = 0; i < 11; ++i) {
        for (int j = 0; j < 11; ++j) {
            dispatchTable.set(-1, i, j, notImplementedShapeCast_Workshop);
        }
        dispatchTable.set(-1, i, 0, nopShapeCast_Workshop);
        dispatchTable.set(-1, 0, i, nopShapeCast_Workshop);
    }
    dispatchTable.set(shapeMask, 1, 1, hknpCastShapeFuncs_castShapeConvex_Workshop);

    SetCastBlock(shapeMask, dispatchTable, 6, hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop);
    SetCastBlock(shapeMask, dispatchTable, 2, hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop);
    SetCastBlock(shapeMask, dispatchTable, 3, hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop);
    SetCastBlock(shapeMask, dispatchTable, 4, hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop);
    SetCastBlock(shapeMask, dispatchTable, 5, hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop);

    for (int i = 0; i < 11; ++i) {
        dispatchTable.setSymmetric(shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_Workshop, unwrapMaskedShapeShapeCastFunc_1_Workshop);
        dispatchTable.setSymmetric(shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_Workshop, unwrapLodShapeShapeCastFunc_1_Workshop);
        dispatchTable.setSymmetric(shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop, unwrapScaledConvexShapeShapeCastFunc_1_Workshop);
    }
    dispatchTable.set(shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_Workshop);
    dispatchTable.set(shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_Workshop);
    dispatchTable.set(shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_Workshop);
}
}   // namespace ns_initializeShapeCast_Workshop

// @f4 0x140250dd0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:955
namespace ns_initializeUnwrapClosestPointsFunctions_Workshop {
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ClosestPointsHandler)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*);

void unwrapMaskedShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_Workshop(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ClosestPointsHandler func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250dd0
void _initializeUnwrapClosestPointsHandlertions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsHandler>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeClosestPointsFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeClosestPointsFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeClosestPointsFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeClosestPointsFunc_1_Workshop);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeClosestPointsFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeClosestPointsFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeClosestPointsFunc_2_Workshop);
}
}
}   // namespace ns_initializeUnwrapClosestPointsFunctions_Workshop

// @f4 0x140250f00  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:983
namespace ns_initializeUnwrapShapeCastFunctions_Workshop {
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpCollisionQueryDispatcherBase
{
public:
    enum
    {
        kShapeTypeCount = 11  // reasoned name: row length of the table
    };

    template <class FUNC>
    struct DispatchTable
    {
        FUNC aFunctions[kShapeTypeCount][kShapeTypeCount];  // reasoned name; [shape type A][shape type B]
    };
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
                              const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                              const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

void unwrapMaskedShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_Workshop(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
                   const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
                   hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace
{
// Sets one table entry when both shape types are in shapeMask (reasoned helper name).
inline void SetPairFunction(hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable,
                         unsigned int shapeMask, int typeA, int typeB, ShapeCastFunc func)
{
    unsigned int pairMask = (1 << typeA) | (1 << typeB);
    if ((shapeMask & pairMask) == pairMask)
        dispatchTable.aFunctions[typeA][typeB] = func;
}

// Fills the shape cast dispatch table for the shape types 7, 8 and 9 (paired with every type) when both
// types of a pair are in shapeMask.
// src: PC_PDB_2019 0x140250f00
void _initializeUnwrapShapeCastFunctions(
    unsigned int shapeMask, hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCastFunc>& dispatchTable)
{
    for (int i = 0; i < hknpCollisionQueryDispatcherBase::kShapeTypeCount; ++i)
    {
        SetPairFunction(dispatchTable, shapeMask, 8, i, unwrapMaskedShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 8, unwrapMaskedShapeShapeCastFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 7, i, unwrapLodShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 7, unwrapLodShapeShapeCastFunc_1_Workshop);
        SetPairFunction(dispatchTable, shapeMask, 9, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop);
        SetPairFunction(dispatchTable, shapeMask, i, 9, unwrapScaledConvexShapeShapeCastFunc_1_Workshop);
    }

    SetPairFunction(dispatchTable, shapeMask, 8, 8, unwrapMaskedShapeShapeCastFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 7, 7, unwrapLodShapeShapeCastFunc_2_Workshop);
    SetPairFunction(dispatchTable, shapeMask, 9, 9, unwrapScaledConvexShapeShapeCastFunc_2_Workshop);
}
}
}   // namespace ns_initializeUnwrapShapeCastFunctions_Workshop

// @f4 0x140251030  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkAabb_pushBack {
// 32-byte vector pair (two 16-byte SIMD values).
struct hkAabb
{
    __m128 first;
    __m128 second;  // 0x10
};

struct Heap;

// Growable array whose capacity word keeps two flag bits at the top.
struct VectorPairArray
{
    hkAabb* data;
    int size;            // 0x08
    uint32_t capacity;   // 0x0c

    void hkArrayBase_hkAabb_pushBack(Heap* heap, const hkAabb& value);
};

void hkArrayUtil_reserveMore(Heap* heap, VectorPairArray* array, uint32_t itemSize);

// Appends a copy of the value, growing the array first when it is full.
void VectorPairArray::hkArrayBase_hkAabb_pushBack(Heap* alloc, const hkAabb& t)
{
    if (size == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkAabb));
    new (&data[size]) hkAabb(t);
    ++size;
}
}   // namespace ns_hkArrayBase_hkAabb_pushBack

// @f4 0x140251290  shared/misc/Workshop.cpp:10318
namespace ns_Workshop_ForwardCastCollector_addHit {
extern "C" void* TESHavokUtilities_FindBodyIdRef(void* self, uint32_t id);
extern "C" bool TESObjectREFR_IsSpline(void* self);
extern "C" void hknpClosestHitCollector_addHit(void* self, void* arg);

extern "C" void Workshop_ForwardCastCollector_addHit(void* self, void* arHit)
{
    uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arHit) + 0x40);
    void* obj = TESHavokUtilities_FindBodyIdRef(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90), id);
    if (obj != nullptr && TESObjectREFR_IsSpline(obj)) {
        return;
    }
    hknpClosestHitCollector_addHit(self, arHit);
}
}   // namespace ns_Workshop_ForwardCastCollector_addHit

// @f4 0x1402512e0  shared/misc/Workshop.cpp:10991
namespace ns_Workshop_GroundIntersectCollector_addHit {
struct hknpCollisionResult
{
    char pad00[0x40];
    uint32_t m_hitBodyId;               // 0x40
    char pad44[0x1c];
};

class hknpBSWorld;

struct ObjectHandle
{
    uint32_t value;
};

struct ScenePlacement
{
    char pad00[0x60];
    ObjectHandle handle;                // 0x60
    char pad64[0xc];
};

extern ScenePlacement* Workshop_MovingStackedItemsA;
extern uint32_t Workshop_MovingStackedItemsA_iSize;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

TESObjectREFR* TESHavokUtilities_FindBodyIdRef(const hknpBSWorld& arWorld, uint32_t aBodyId) throw();
ObjectHandle* TESObjectREFR_GetHandle(TESObjectREFR* self, ObjectHandle* out) throw();

class hknpAnyHitCollector
{
public:
    virtual ~hknpAnyHitCollector();
    virtual void Slot1();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& arHit);
    void hknpAnyHitCollector_addHit(const hknpCollisionResult& arHit);

    char pad08[0x88];
};

namespace Workshop
{
    class GroundIntersectCollector : public hknpAnyHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        const hknpBSWorld* pPhysicsWorld;       // 0x90
        const TESObjectREFR* pIgnore;           // 0x98
    };
}

// src: PC_PDB_2019 0x1402512e0
void Workshop::GroundIntersectCollector::addHit(const hknpCollisionResult& arHit)
{
    TESObjectREFR* ref = TESHavokUtilities_FindBodyIdRef(*pPhysicsWorld, arHit.m_hitBodyId);
    ObjectHandle handle;
    const ObjectHandle& refHandle = *TESObjectREFR_GetHandle(ref, &handle);
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < Workshop_MovingStackedItemsA_iSize && found == (uint32_t)-1; ++i)
    {
        if (Workshop_MovingStackedItemsA[i].handle.value == refHandle.value)
            found = i;
    }
    if (!ref || (ref != pIgnore && ref != TESObjectREFR_pPlayerRefr && found >= 0xffffffffu))
        hknpAnyHitCollector::hknpAnyHitCollector_addHit(arHit);
}
}   // namespace ns_Workshop_GroundIntersectCollector_addHit

// @f4 0x140251390  shared/misc/Workshop.cpp:6829
namespace ns_Workshop_hknpCheckShelterHitsCollector_addHit {
// src: PC_PDB_2019 0x140251390


struct hknpBodyId
{
    unsigned int m_value;
    operator unsigned int() const { return m_value; }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};

struct BSTObjectArenaScrapAlloc { unsigned int m_unk00; unsigned int m_unk04; };

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
    bool SetAtImpl(Key const& arKey, Value const& arValue);
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline bool GetIsElement(T const& aKey) const
    {
        const typename Policy::Node* pNode = m_tree.m_pRoot;
        while (pNode)
        {
            unsigned int uiBegin = 0;
            unsigned int uiEnd = pNode->m_count;
            if (pNode->m_count != 0)
            {
                while (uiBegin < uiEnd)
                {
                    unsigned int uiMid = (uiBegin + uiEnd) >> 1;
                    if (aKey <= pNode->m_keys[uiMid])
                        uiEnd = uiMid;
                    else
                        uiBegin = uiMid + 1;
                }
                if (uiEnd < pNode->m_count && pNode->m_keys[uiEnd] == aKey)
                    return true;
            }
            pNode = pNode->m_children[uiEnd];
        }
        return false;
    }

    __forceinline bool SetAt(T arKey)
    {
        return m_tree.SetAtImpl(arKey, arKey);
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    unsigned int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

void Workshop::hknpCheckShelterHitsCollector::addHit(hknpCollisionResult const& arHit)
{
    BSTScrapSet<unsigned int>& rKeys = VisitedKeys;
    hknpBodyId idKey = arHit.m_queryBodyInfo.m_unk08;
    if (rKeys.GetIsElement(idKey))
        return;
    rKeys.SetAt(idKey);
    hknpAllHitsCollector::addHit(arHit);
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_addHit

// @f4 0x140251440  shared/misc/Workshop.cpp:9254
namespace ns_Workshop_hknpClosestConnectPointCollector_addHit {
class NiMatrix3 {
public:
    float entries[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};


namespace hknpCollisionQueryType {
enum Enum { Unknown };
}

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkUint32 m_filterInfo;
        hkUint16 m_materialId;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

// src: RTTI (collector hierarchy), reasoned from the hit accessor and inline hit storage
class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(hknpCollisionResult const& hit);
    virtual hknpCollisionResult const* getHits() const;
    virtual int getNumHits() const;

protected:
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
protected:
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    virtual void addHit(hknpCollisionResult const& hit);

private:
    void* m_bodyRemovedSlot;
    void* m_bodyAddedSlot;
};

// src: RTTI and reasoned layout from the world passed to FindBodyIdRef
class hknpBSWorld;
class bhkWorld {
public:
    virtual ~bhkWorld();

    hknpBSWorld const& GetWorld() const { return *world; }

private:
    NiTransform origin;
    NiPoint3 worldOrigin;
    void* physicsStepListeners;
    hknpBSWorld* world;
};

// src: PC_PDB_2019 (scene graph accessor declarations), reasoned partial layout for Parents
namespace BSConnectPoint {
class Parent;
class Parents : public NiExtraData {
public:
    BSTArrayHeapAllocator parentPoints;
};
}

class NiObjectNET {
public:
    NiExtraData* GetExtraData(BSFixedString const& name) const;
};

class NiAVObject : public NiObjectNET {};

class TESObjectREFR {
    // Unmapped virtual slots preceding the scene graph accessor.
    virtual void UnmappedVirtual000();
    virtual void UnmappedVirtual001();
    virtual void UnmappedVirtual002();
    virtual void UnmappedVirtual003();
    virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006();
    virtual void UnmappedVirtual007();
    virtual void UnmappedVirtual008();
    virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011();
    virtual void UnmappedVirtual012();
    virtual void UnmappedVirtual013();
    virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016();
    virtual void UnmappedVirtual017();
    virtual void UnmappedVirtual018();
    virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021();
    virtual void UnmappedVirtual022();
    virtual void UnmappedVirtual023();
    virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026();
    virtual void UnmappedVirtual027();
    virtual void UnmappedVirtual028();
    virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031();
    virtual void UnmappedVirtual032();
    virtual void UnmappedVirtual033();
    virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036();
    virtual void UnmappedVirtual037();
    virtual void UnmappedVirtual038();
    virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041();
    virtual void UnmappedVirtual042();
    virtual void UnmappedVirtual043();
    virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046();
    virtual void UnmappedVirtual047();
    virtual void UnmappedVirtual048();
    virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051();
    virtual void UnmappedVirtual052();
    virtual void UnmappedVirtual053();
    virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056();
    virtual void UnmappedVirtual057();
    virtual void UnmappedVirtual058();
    virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061();
    virtual void UnmappedVirtual062();
    virtual void UnmappedVirtual063();
    virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066();
    virtual void UnmappedVirtual067();
    virtual void UnmappedVirtual068();
    virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071();
    virtual void UnmappedVirtual072();
    virtual void UnmappedVirtual073();
    virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076();
    virtual void UnmappedVirtual077();
    virtual void UnmappedVirtual078();
    virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081();
    virtual void UnmappedVirtual082();
    virtual void UnmappedVirtual083();
    virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086();
    virtual void UnmappedVirtual087();
    virtual void UnmappedVirtual088();
    virtual void UnmappedVirtual089();
    virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091();
    virtual void UnmappedVirtual092();
    virtual void UnmappedVirtual093();
    virtual void UnmappedVirtual094();
    virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096();
    virtual void UnmappedVirtual097();
    virtual void UnmappedVirtual098();
    virtual void UnmappedVirtual099();
    virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101();
    virtual void UnmappedVirtual102();
    virtual void UnmappedVirtual103();
    virtual void UnmappedVirtual104();
    virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106();
    virtual void UnmappedVirtual107();
    virtual void UnmappedVirtual108();
    virtual void UnmappedVirtual109();
    virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111();
    virtual void UnmappedVirtual112();
    virtual void UnmappedVirtual113();
    virtual void UnmappedVirtual114();
    virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116();
    virtual void UnmappedVirtual117();
    virtual void UnmappedVirtual118();
    virtual void UnmappedVirtual119();
    virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121();
    virtual void UnmappedVirtual122();
    virtual void UnmappedVirtual123();
    virtual void UnmappedVirtual124();
    virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126();
    virtual void UnmappedVirtual127();
    virtual void UnmappedVirtual128();
    virtual void UnmappedVirtual129();
    virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131();
    virtual void UnmappedVirtual132();
    virtual void UnmappedVirtual133();
    virtual void UnmappedVirtual134();
    virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136();
    virtual void UnmappedVirtual137();
    virtual void UnmappedVirtual138();
    virtual void UnmappedVirtual139();
public:
    virtual NiAVObject* Get3D() const;
    void GetTransform(NiTransform& transform) const;
};

// src: PC_PDB_2019 0x14063baf0
namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(hknpBSWorld const& world, hknpBodyId bodyId);
}


namespace Workshop {
// src: PC_PDB_2019 (collector fields), reasoned candidate data layout
struct __declspec(align(16)) MatchingConnectPoint {
    NiTransform transform;
    NiPoint3 location;
    NiPoint3 rotation;
    TESObjectREFR const* reference;
    BSConnectPoint::Parent* parent;
    float distanceSquared;
    float zRotation;
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
public:
    virtual void addHit(hknpCollisionResult const& arHit);

private:
    NiTransform const& DetectTransfWS;
    NiPoint3 kParentConnectPointLocation;
    bhkWorld const& rWorld;
    BSTArray<MatchingConnectPoint*, BSTArrayHeapAllocator> CandidatesA;
    MatchingConnectPoint ClosestConnectPoint;
    MatchingConnectPoint SmallestZRotationConnectPoint;
    NiTransform ClosestSnapPointTransf;
    BSConnectPoint::Parent* spParentConnectPoint;
    TESObjectREFR const* pWorkshopItem;
    unsigned int uiRejectedReferences;
    unsigned int uiMatchingReferences;
    float fRadiusSquared;
    float fWorkshopItemZRotate;
};

// src: reasoned from the connect-point visitor captures
struct MatchConnectPoints {
    NiTransform& transform;
    hknpClosestConnectPointCollector* collector;
    unsigned int& matchingSnapPoints;
    TESObjectREFR*& reference;
    unsigned int& rejectedSnapPoints;
};

struct VisitConnectPoints {
    BSConnectPoint::Parent const*& parent;
    MatchConnectPoints const& match;
};
}

// src: reasoned from the parent connect-point extra data lookup
extern BSFixedString BSConnectPoint_Parents_TagS;
// src: PC_PDB_2019 (parentNameStr), with its initialization state and cleanup
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;
extern "C" void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_e75324c6();
extern "C" void BSFixedString_ctor_char(BSFixedString* string, char const* text);
extern "C" void BSTArray_ForEach_lambda_a0bd3c64(BSTArrayHeapAllocator& parents,
                             Workshop::VisitConnectPoints const& visitor);

// src: PC_PDB_2019 0x140251440
void Workshop::hknpClosestConnectPointCollector::addHit(hknpCollisionResult const& arHit)
{
    int hitCount = getNumHits();
    hknpUniqueBodyIdHitCollector::addHit(arHit);
    if (getNumHits() <= hitCount)
        return;

    hknpBodyId hitBodyId = arHit.m_hitBodyInfo.m_bodyId;
    TESObjectREFR* prefr = TESHavokUtilities::FindBodyIdRef(rWorld.GetWorld(), hitBodyId);
    if (!prefr)
        return;

    NiTransform hitTransf;
    prefr->GetTransform(hitTransf);
    unsigned int uimatchingSnapPoints = 0;
    unsigned int uirejectedSnapPoints = 0;
    MatchConnectPoints match = {hitTransf, this, uimatchingSnapPoints, prefr, uirejectedSnapPoints};
    BSConnectPoint::Parent const* parent = 0;
    if (!prefr)
        return;

    NiAVObject* root = prefr->Get3D();
    if (root) {
        BSConnectPoint::Parents* parents = static_cast<BSConnectPoint::Parents*>(root->GetExtraData(BSConnectPoint_Parents_TagS));
        if (parents) {
            if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6 & 1)) {
                anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_e75324c6 |= 1;
                BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr, "WorkshopConnectPoints");
                atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_e75324c6);
            }
            VisitConnectPoints visitor = {parent, match};
            BSTArray_ForEach_lambda_a0bd3c64(parents->parentPoints, visitor);
        }
    }

    if (uimatchingSnapPoints) {
        ++uiMatchingReferences;
        if (uirejectedSnapPoints == uimatchingSnapPoints)
            ++uiRejectedReferences;
    }
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_addHit

// @f4 0x1402515c0  shared/misc/Workshop.cpp:9527
namespace ns_Workshop_hknpCountIntersectingRefsCollector_addHit {
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPointPtr;

static inline const TESObjectREFR *AsActor(const TESObjectREFR *apReference) {
  return apReference->cFormType == 65 ? apReference : 0;
}

struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId, m_shapeMaterialId, m_shapeKey;
    union {
      unsigned m_shapeCollisionFilterInfo;
      struct {
        unsigned short flags, group;
      } filter;
    };
    hkUint64 m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
};
class hknpBSWorld;
struct bhkWorld {
  char state[0x60];
  hknpBSWorld *world;
  const hknpBSWorld & GetWorld() const { return *world; }
};
class hknpUniqueBodyIdHitCollector : public hkBaseObject {
public:
  virtual ~hknpUniqueBodyIdHitCollector();
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &arHit);
  virtual bool hasHit() const;
  virtual int getNumHits() const;
  char hitStorage[0x3f8];
};

struct BSTObjectArenaScrapAlloc;
template<class T, class Allocator, unsigned PageSize> class BSTObjectArena;
typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> ItemArena;

template<> class BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> {
  void *Reserve();
public:
  void *allocator;
  typedef TESObjectREFR *Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  __forceinline unsigned GetIndex(const Value &key) const {
    unsigned index = 0;
    for (Iterator it = begin(), last = end(); it.value != last.value;
         ++index, it.advance())
      if (*it.value == key)
        return index;
    return ~0u;
  }
  __forceinline void AddUnique(Value const &key);
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

inline void ItemArena::AddUnique(Value const &key) {
  if (GetIndex(key) == ~0u) {
    Value *slot = static_cast<Value *>(Reserve());
    if (slot)
      *slot = key;
  }
}

template<class T> struct BSTScrapSet { struct Entry; };
template<class Key, class Value, class Entry, class Allocator, unsigned NodeSize,
         unsigned Flags> class BSTBTreePolicy;
typedef BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry,
                      BSTObjectArenaScrapAlloc, 128, 0> InspectedSet;

template<> class BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *,
                              BSTScrapSet<TESObjectREFR *>::Entry,
                              BSTObjectArenaScrapAlloc, 128, 0> {
public:
  struct Node {
    TESObjectREFR *entries[6];
    Node *children[7];
    unsigned count;
  };
  char allocatorState[16];
  Node *root;
  size_t size;
  __forceinline bool QContainsKeyImpl(TESObjectREFR *const &key) const {
    bool found = false;
    for (Node *n = root; n;) {
      unsigned lo = 0, hi = n->count;
      if (hi) {
        do {
          unsigned m = (lo + hi) / 2;
          if (key <= n->entries[m])
            hi = m;
          else
            lo = m + 1;
        } while (lo < hi);
        if (hi < n->count && n->entries[hi] == key) {
          found = true;
          break;
        }
      }
      n = n->children[hi];
    }
    return found;
  }
  bool SetAtImpl(TESObjectREFR *const &arKey, TESObjectREFR *const &arValue);
};

namespace {
bool WouldSnap(const TESObjectREFR &arTarget, const TESObjectREFR &arItem,
               const TESObjectREFR *apSnappedItem, const SnapPointPtr &arspSnappedToPoint);
}

namespace Workshop {
bool SkipHit(const hknpBSWorld &arWorld, const hknpCollisionResult &arHit,
             bool aHitActors, TESObjectREFR **apHitReference);

class hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector {
  unsigned IgnoreBody;
  InspectedSet InspectedRefrSet;
  ItemArena *pSkippedRefsA;
  SnapPointPtr spSnappedToPoint;
  const TESObjectREFR *pWorkshopItem;
  const TESObjectREFR *pExcludedReference;
  const bhkWorld &rWorld;
  unsigned uiCount;

public:
  virtual void addHit(const hknpCollisionResult &arHit);
};

// src: PC_PDB_2019 0x1402515c0
void hknpCountIntersectingRefsCollector::addHit(
    const hknpCollisionResult &arHit) {
  if (IgnoreBody != 0x7fffffff && arHit.m_hitBodyInfo.m_bodyId == IgnoreBody)
    return;
  int count = getNumHits();
  hknpUniqueBodyIdHitCollector::addHit(arHit);
  TESObjectREFR *prefr = 0;
  if (getNumHits() <= count)
    return;
  if (SkipHit(rWorld.GetWorld(), arHit, AsActor(pWorkshopItem) != 0, &prefr))
    return;

  if (prefr) {
    // Q14: Keep the same set reference for the lookup and insertion.
    InspectedSet &inspected = InspectedRefrSet;
    if (inspected.QContainsKeyImpl(prefr))
      return;
    if (pSkippedRefsA->GetIndex(prefr) != ~0u)
      return;
    inspected.SetAtImpl(prefr, prefr);
    if (prefr == pWorkshopItem ||
        (AsActor(prefr) && !AsActor(pWorkshopItem)) ||
        WouldSnap(*prefr, *pWorkshopItem, pExcludedReference, spSnappedToPoint)) {
      pSkippedRefsA->AddUnique(prefr);
      return;
    }
  } else if (arHit.m_hitBodyInfo.filter.group != 7)
    return;
  ++uiCount;
}
} // namespace Workshop
}   // namespace ns_Workshop_hknpCountIntersectingRefsCollector_addHit

// @f4 0x1402518d0  Havok/physics/physics/collide/query/collector/hknpFlippedShapeCastQueryCollector.inl:39
namespace ns_hknpFlippedShapeCastQueryCollector_addHit {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedShapeCastQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hknpBodyIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedShapeCastQueryCollector;
struct hknpMaterialIdBaseDiscriminant;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset();
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hkVector4f m_castDirectionWS;
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpFlippedShapeCastQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
    hkSimdFloat32 fraction = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
    hknpCollisionResult hit = flippedHit;
    hit.m_position.setAddMul(flippedHit.m_position, m_castDirectionWS, fraction);
    hit.m_normal.setNeg<3>(flippedHit.m_normal);
    hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
    hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
    m_childCollector->addHit(hit);
    m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_addHit

// @f4 0x140251c50  shared/misc/Workshop.cpp:9029
namespace ns_Workshop_hknpWorkshopIntersectCollector_addHit {
// src: reasoned partial declarations of the body lookup and collision result layouts.
struct hknpBodyId
{
    int32_t m_value;
};

struct hknpCollisionQueryType
{
    enum Enum : int;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint16_t m_materialId;
        uint32_t m_shapeKey;
        uint32_t m_collisionFilterInfo;
        uint64_t m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};


class hknpBody
{
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    std::aligned_storage<0x40, 8>::type m_motionAndBroadPhaseData;
};


// src: reasoned scoped read access for the body lookup.
class ScopedBodyRead
{
public:
    explicit ScopedBodyRead(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~ScopedBodyRead()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpBSWorld
{
public:
    std::aligned_storage<0x20, 8>::type m_worldHeader;
    const hknpBody* m_bodies;
    std::aligned_storage<0x668, 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

};

class TESObjectREFR
{
public:
    bool IsSpline() const;

    std::aligned_storage<0xe0, 8>::type referenceState;
    TESForm* dataObject;
};

class BGSDefaultObject;

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& world, hknpBodyId bodyId);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
}

// src: PC_PDB_2019 arena and equality functor names from the body ID search signature.
struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena
{
    std::aligned_storage<0x40, 8>::type arenaStorage;
};

template <class T, class U>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}
};

template <class T, class Equal, class Allocator, class U, unsigned int PageSize>
unsigned int Find(const BSTObjectArena<T, Allocator, PageSize>& arena, const U& value, const Equal& equal);

// src: reasoned collector base layout from the size of the stored hit and derived member offsets.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkSimdFloat32 m_earlyOutThreshold;
    unsigned int m_hints;
    bool m_earlyOut;
};

class hknpAnyHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult m_hit;
};

namespace Workshop
{
    // src: PC_PDB_2019 collector member layout and filter declarations.
    class hknpWorkshopIntersectCollector : public hknpAnyHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& hit);

    private:
        BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> IgnoreBodyA;
        const hknpBSWorld* pPhysicsWorld;
        bool bSinkable;
        bool IgnoreSplineIntersections;
    };

    bool IsMovingStackedItem(TESObjectREFR& reference);
    bool IsMatchingMaterial(unsigned int material, const BGSDefaultObject& defaultObject);
}

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;
extern const float real_3ca3d70a;
extern const BGSDefaultObject Workshop_MaterialTypeTerrain;
extern const BGSDefaultObject Workshop_WorkshopPenetrationMaterialTypes;

void hknpAnyHitCollector_addHit(hknpAnyHitCollector* collector, const hknpCollisionResult& hit);

// src: reasoned name for the collision layers excluded from workshop intersections.
static inline bool IsIgnoredCollisionLayer(unsigned int filterInfo)
{
    const unsigned int layer = filterInfo & 0x7f;
    // Q14: Group the adjacent pair and the pair separated by one bit.
    return layer == 8 || (layer - 32) <= 1 || ((layer - 22) & ~8u) == 0;
}

// src: PC_PDB_2019 0x140251c50
void Workshop::hknpWorkshopIntersectCollector::addHit(const hknpCollisionResult& hit)
{
    if (Find(IgnoreBodyA, hit.m_hitBodyInfo.m_bodyId, ArrayEqualFunctor<hknpBodyId, hknpBodyId>()) < UINT32_MAX)
        return;

    const unsigned int queryFilter = hit.m_queryBodyInfo.m_collisionFilterInfo;
    const unsigned int hitFilter = hit.m_hitBodyInfo.m_collisionFilterInfo;
    TESObjectREFR* reference = nullptr;
    bool ignoreHit = true;

    if (!IsIgnoredCollisionLayer(queryFilter) && !IsIgnoredCollisionLayer(hitFilter))
    {
        reference = TESHavokUtilities::FindBodyIdRef(*pPhysicsWorld, hit.m_hitBodyInfo.m_bodyId);
        if (reference)
        {
            unsigned int formType = reference->dataObject->cFormType;
            if (formType != 0x27 && formType != 0x29)
                ignoreHit = IsMovingStackedItem(*reference) || reference == TESObjectREFR_pPlayerRefr;
        }
        else
            ignoreHit = false;
    }

    if (IgnoreSplineIntersections && reference && reference->IsSpline())
        return;
    if (ignoreHit)
        return;

    // Q14: Copy the fraction bits before loading them into the scalar SIMD lane.
    if (!bSinkable)
    {
        float fraction;
        memcpy(&fraction, &hit.m_fraction.ref(), sizeof(fraction));
        const __m128 absoluteFraction = _mm_and_ps(_mm_load_ss(&fraction), xmm_7fffffff7fffffff7fffffff7fffffff);
        if (_mm_cvtss_f32(absoluteFraction) >= real_3ca3d70a)
        {
            hknpAnyHitCollector_addHit(this, hit);
            return;
        }
    }

    if (!reference)
    {
        // Q14: Read the hit data before resolving the world and entering the read check.
        const hknpBodyId bodyId = hit.m_hitBodyInfo.m_bodyId;
        const unsigned int shapeKey = hit.m_hitBodyInfo.m_shapeKey;
        const hknpBSWorld* world = pPhysicsWorld;
        const hknpBody* body;
        {
            const ScopedBodyRead readAccess(world->m_threadSafetyCheck);
            body = &world->m_bodies[bodyId.m_value];
        }

        const unsigned int material = bhkUtilFunctions::GetMaterialForShape(body->m_shape, shapeKey);
        if (IsMatchingMaterial(material, Workshop_MaterialTypeTerrain) || IsMatchingMaterial(material, Workshop_WorkshopPenetrationMaterialTypes))
            return;
    }

    hknpAnyHitCollector_addHit(this, hit);
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_addHit

// @f4 0x140251e00  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_054c0f92 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem32 { char b[32]; };

void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

Elem32* std_allocator_allocate_lambda_054c0f92(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0x7ffffffffffffffULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_054c0f92
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140251e70  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_0fbe6c20 {
// addr: 0x140251e70
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e70)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct FuncImpl32 { char b[32]; };

void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

FuncImpl32* std_allocator_allocate_lambda_0fbe6c20(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0x7ffffffffffffffULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (FuncImpl32*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_0fbe6c20
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140251ee0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_1e2e2f32 {
// std_allocator_allocate_lambda_1e2e2f32: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_1e2e2f32(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_1e2e2f32(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_1e2e2f32

// @f4 0x140251f50  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_8ecb0e8b {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem24 { char b[24]; };

extern unsigned int MemoryManager_Instance_uiinitFence;
void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 24, 0, false);
}

Elem24* std_allocator_allocate_lambda_8ecb0e8b(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0xaaaaaaaaaaaaaaaULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_8ecb0e8b
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140251fc0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_929d9fe2 {
// std_allocator_allocate_lambda_929d9fe2: allocates room for a_count 40-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_929d9fe2(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_929d9fe2(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_929d9fe2

// @f4 0x140252030  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_9656ec23 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem24 { char b[24]; };

extern unsigned int MemoryManager_Instance_uiinitFence;
void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 24, 0, false);
}

Elem24* std_allocator_allocate_lambda_9656ec23(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0xaaaaaaaaaaaaaaaULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_9656ec23
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1402520a0  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_99b9e662 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem32 { char b[32]; };

void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

Elem32* std_allocator_allocate_lambda_99b9e662(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0x7ffffffffffffffULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_99b9e662
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140252110  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_a3113fde {
extern char     MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	void* Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned) throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }

// src: PC_PDB_2019 0x140252110 - std::allocator<_Func_impl<lambda,...>>::allocate (24-byte function object)
struct FuncImplStorage { uint64_t raw[3]; };

struct FuncImplAllocator
{
	FuncImplStorage* std_allocator_allocate_lambda_a3113fde(size_t count);
};

FuncImplStorage* FuncImplAllocator::std_allocator_allocate_lambda_a3113fde(size_t _Count)
{
	void* ptr = 0;
	if (_Count == 0)
		;
	else if (static_cast<size_t>(-1) / sizeof(FuncImplStorage) < _Count || (ptr = MemoryManager::GetSingleton().Allocate(_Count * sizeof(FuncImplStorage), 0, false)) == 0)
		std::_Xbad_alloc();
	return static_cast<FuncImplStorage*>(ptr);
}
}   // namespace ns_std_allocator_allocate_lambda_a3113fde

// @f4 0x140252180  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_ad2bacf6 {
// std_allocator_allocate_lambda_ad2bacf6: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_ad2bacf6(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_ad2bacf6(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_ad2bacf6

// @f4 0x1402521f0  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_c29ad068 {
// addr: 0x140251e00
// src: Fallout allocator wrapper (PC_PDB_2019 0x140251e00)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem32 { char b[32]; };

void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 32, 0, false);
}

Elem32* std_allocator_allocate_lambda_c29ad068(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0x7ffffffffffffffULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem32*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_c29ad068
#pragma pop_macro("LocalMemoryManager")

// @f4 0x140252260  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_e0e04721 {
// addr: 0x140252260
// src: Fallout allocator wrapper (PC_PDB_2019 0x140252260)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem16 { char b[16]; };

void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 16, 0, false);
}

Elem16* std_allocator_allocate_lambda_e0e04721(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0xfffffffffffffffULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem16*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_e0e04721
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1402522d0  VC/xmemory0:590
#pragma push_macro("LocalMemoryManager")
namespace ns_std_allocator_allocate_lambda_f84b8c60 {
// addr: 0x1402522d0
// src: Fallout allocator wrapper (PC_PDB_2019 0x1402522d0)

namespace std { __declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc(); }

#define LocalMemoryManager MemoryManager
class LocalMemoryManager
{
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(unsigned __int64 size, unsigned int align, bool aligned);
    static void* Alloc(unsigned __int64 count);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;

struct Elem24 { char b[24]; };

extern unsigned int MemoryManager_Instance_uiinitFence;
void* LocalMemoryManager::Alloc(unsigned __int64 count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        LocalMemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(count * 24, 0, false);
}

Elem24* std_allocator_allocate_lambda_f84b8c60(void* self, unsigned __int64 _Count)
{
    void* p = 0;
    if (_Count != 0)
    {
        if (_Count > 0xaaaaaaaaaaaaaaaULL || (p = LocalMemoryManager::Alloc(_Count)) == 0)
            std::_Xbad_alloc();
    }
    return (Elem24*)p;
}
}   // namespace ns_std_allocator_allocate_lambda_f84b8c60
#pragma pop_macro("LocalMemoryManager")

// @f4 0x1402528d0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_Workshop {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_Workshop() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_Workshop() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin_Workshop

// @f4 0x140252940  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1402529b0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_PowerUtils {
// addr: 0x1402529b0
// src: Fallout object arena iterator begin (PC_PDB_2019 0x1402529b0)

struct ArenaPage {
    uint8_t data[0x180];
    ArenaPage* pNext;
};

struct ArenaIterator {
    void* pos;
    void* page;
    ArenaIterator(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator(const ArenaIterator& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator BSTObjectArena_begin_PowerUtils();
};

ArenaIterator Arena::BSTObjectArena_begin_PowerUtils()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator(GetAddPos(), 0) : ArenaIterator(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_begin_PowerUtils

// @f4 0x140252a20  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin {
// addr: 0x140252a20
// src: Fallout object arena iterator begin (PC_PDB_2019 0x140252a20)

struct ArenaPage {
    uint8_t data[0x80];
    ArenaPage* pNext;
};

struct ArenaIterator {
    void* pos;
    void* page;
    ArenaIterator(void* a_pos, void* a_page) : pos(a_pos), page(a_page) {}
    ArenaIterator(const ArenaIterator& a_rhs) : pos(a_rhs.pos), page(a_rhs.page) {}
};

struct Arena {
    void* pad0;
    void* pHead;
    void* pad10;
    ArenaPage* pTail;
    void* pad20;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    char* GetAddPos()
    {
        char* pos = pCurrAddPos;
        if (pTail && pos >= (char*)&pTail->pNext && pTail->pNext)
            pos = (char*)pTail->pNext;
        return pos;
    }

    ArenaIterator BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin();
};

ArenaIterator Arena::BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin()
{
    return pCurrHeadPos == pCurrAddPos ? ArenaIterator(GetAddPos(), 0) : ArenaIterator(pHead ? pCurrHeadPos : 0, pHead);
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x140252aa0  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:82
namespace ns_hknpShapeQueryInterface_castShape_hkRotationf {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<hkReal> m_accuracy;
    hkPadSpu<hkReal> m_startTolerance;
    hkPadSpu<hkReal> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_numBits(0) {}

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() : m_shapeToWorld(0)
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = false;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { SHAPE_CAST = 2 };
}

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                                           const hknpShape* shape, hknpQueryFilterData* filterData) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    void setEarlyOutThreshold(hkSimdFloat32Parameter maxFraction)
    {
        m_earlyOutThreshold.setMin(m_earlyOutThreshold, maxFraction);
    }

protected:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                   const hknpShapeQueryInfo& queryInfo, const hknpShape* targetShape,
                   const hknpQueryFilterData& targetFilterData, const hknpShapeQueryInfo& targetInfo,
                   const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector) const;
};

class hknpShapeQueryInterface
{
public:
    static void castShape(hknpCollisionQueryContext* context, const hknpShapeCastQuery& query,
                          const hkRotationf& queryRotation, const hknpShape& targetShape,
                          const hkTransformf& targetTransform, hknpCollisionQueryCollector* collector,
                          hknpCollisionQueryCollector* startCollector);
};

extern unsigned long hkMonitorStream_m_instance;  // Monitor stream TLS slot.
extern const char str_Et[];  // Timer end marker.

class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* command)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* timer = m_end;
            timer->m_command = command;
            timer->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = timer + 1;
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    TimerCommand* m_end;
    char* m_capacity;
    TimerCommand* m_capacityMinus16;
};

// src: PC_PDB_2019 0x140252aa0
void hknpShapeQueryInterface::castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                       const hkRotationf& queryShapeOrientationInWorld, const hknpShape& targetShape,
                                       const hkTransformf& targetShapeToWorld, hknpCollisionQueryCollector* collector,
                                       hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtCastShape");

    hkTransformf queryShapeTransform;
    const hkVector4f& origin = query.m_ray.m_origin;
    const hkRotationf& targetRotation = targetShapeToWorld.getRotation();
    hkVector4f& worldOrigin = queryShapeTransform.getTranslation();
    worldOrigin.setMul(targetRotation.getColumn<0>(), origin.getComponent<0>());
    worldOrigin.addMul(targetRotation.getColumn<1>(), origin.getComponent<1>());
    worldOrigin.addMul(targetRotation.getColumn<2>(), origin.getComponent<2>());
    worldOrigin.add(targetShapeToWorld.getTranslation());
    queryShapeTransform.setRotation(queryShapeOrientationInWorld);
    hknpShapeQueryInfo queryShapeInfo;
    queryShapeInfo.m_shapeToWorld = &queryShapeTransform;

    hknpQueryFilterData targetShapeFilterData;
    if (queryContext->m_shapeTagCodec)
    {
        queryContext->m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, 0, &targetShape,
                                                           &targetShapeFilterData);
    }

    hknpShapeQueryInfo targetShapeInfo;
    targetShapeInfo.m_shapeToWorld = &targetShapeToWorld;
    collector->setEarlyOutThreshold(query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfo, &targetShape, targetShapeFilterData, targetShapeInfo,
                                    queryToTarget, false, collector, startCollector);
    monitor.addTimerCommand(str_Et);
}
}   // namespace ns_hknpShapeQueryInterface_castShape_hkRotationf

// @f4 0x140252d80  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpShapeInstance_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;





namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x140252d80
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};










struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::clear();
}   // namespace ns_hkArrayBase_hknpShapeInstance_clear

// @f4 0x140252e40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140252e40
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct Elem
{
	char m_head[0x50];
	hkReferencedObject* m_ref;
	char m_tail[0x28];
	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x140252e40
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140252f10  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

// src: PC_PDB_2019 0x140252f10
template <>
void hkArray<hkAabb, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140252f70  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.inl:23
namespace ns_hknpCapsuleShape_createInPlace {

class hkReferencedObject
{
public:
    hkReferencedObject() throw() { m_refAndSize = 0xffff0001; }
    virtual ~hkReferencedObject() throw() {}
    long m_refAndSize;              // 0x08
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(float radius) throw() { m_convexRadius = radius; }
    uint32_t m_flags;               // 0x10
    float m_convexRadius;           // 0x14
};

class hkRefCountedProperties;
class hknpCapsuleShape : public hknpShape
{
public:
    virtual ~hknpCapsuleShape();
    static hknpCapsuleShape* createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize);

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius) throw() : hknpShape(radius)
    {
        m_properties = 0;
        m_flags = 0x1000103;
        m_userData = 0;
        m_planesInfo = 0x400008;
        m_facesInfo = 0xb00008;
        m_edgesInfo = 0x12c0006;
        m_vertsInfo = 0x1480018;
        init(a, b);
    }

protected:
    void init(const hkVector4f& a, const hkVector4f& b);
public:

    void* m_userData;           // 0x18
    hkRefCountedProperties* m_properties;         // 0x20
    char pad28[8];
    uint32_t m_planesInfo;      // 0x30
    char pad34[12];
    uint32_t m_facesInfo;       // 0x40
    uint32_t m_edgesInfo;       // 0x44
    uint32_t m_vertsInfo;       // 0x48
    char pad4c[4];
    hkVector4f m_a;             // 0x50
    hkVector4f m_b;             // 0x60
};

// src: PC_PDB_2019 0x140252f70
hknpCapsuleShape* hknpCapsuleShape::createInPlace(const hkVector4f& posA, const hkVector4f& posB, float radius, unsigned char* buffer, int bufferSize)
{
    hknpCapsuleShape* shape = new (buffer) hknpCapsuleShape(posA, posB, radius);
    long expected;
    do
    {
        expected = shape->m_refAndSize;
    } while (_InterlockedCompareExchange((long*)&shape->m_refAndSize, expected & 0xffff, expected) != expected);
    return shape;
}
}   // namespace ns_hknpCapsuleShape_createInPlace

// @f4 0x140253090  Havok/physics/physics/collide/shape/convex/triangle/hknpTriangleShape.inl:13


// src: PC_PDB_2019 0x140253090
hknpTriangleShape* hknpTriangleShape::createTriangleShape(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c, float radius)
{
    hknpTriangleShape* shape = createEmptyTriangleShape(radius);
    shape->setVertices(a, b, c);
    return shape;
}

// @f4 0x1402530f0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_054c0f92 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_054c0f92(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_054c0f92

// @f4 0x140253130  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_0fbe6c20 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_0fbe6c20(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_0fbe6c20

// @f4 0x140253170  VC/xmemory0:585
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_1e2e2f32(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}

// @f4 0x1402531b0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_8ecb0e8b {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_8ecb0e8b(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_8ecb0e8b

// @f4 0x1402531f0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_929d9fe2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_929d9fe2(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_929d9fe2

// @f4 0x140253230  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_9656ec23 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_9656ec23(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_9656ec23

// @f4 0x140253270  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_99b9e662 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_99b9e662(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_99b9e662

// @f4 0x1402532b0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_a3113fde {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_a3113fde(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_a3113fde

// @f4 0x1402532f0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_ad2bacf6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_ad2bacf6(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_ad2bacf6

// @f4 0x140253330  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_c29ad068 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_c29ad068(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_c29ad068

// @f4 0x140253370  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_e0e04721 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_e0e04721(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_e0e04721

// @f4 0x1402533b0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_f84b8c60 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_allocator_deallocate_lambda_f84b8c60(void* apArg1, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, _Ptr, 0);
}
}   // namespace ns_std_allocator_deallocate_lambda_f84b8c60

// @f4 0x140253c60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne {
// addr: 0x140253c60
// src: reasoned from PC_PDB_2019 0x140253c60
// hkArray<hknpBodyCinfo,hkContainerHeapAllocator>::expandOne

struct hknpBodyCinfo
{
    uint64_t m_storage[12];
};

struct hkArrayBodyCinfo
{
    hknpBodyCinfo* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

// hkArrayUtil::_reserveMore
void hkArrayUtil_reserveMore(void* allocator, void* array, int sizeElem);
// hknpBodyCinfo constructor
void hknpBodyCinfo_ctor(hknpBodyCinfo* self);

hknpBodyCinfo* hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne(hkArrayBodyCinfo* array)
{
    if (array->m_size == (int32_t)(array->m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    hknpBodyCinfo* slot = array->m_data + array->m_size;
    if (slot != 0)
        hknpBodyCinfo_ctor(slot);

    return array->m_data + array->m_size++;
}
}   // namespace ns_hkArray_hknpBodyCinfo_hkContainerHeapAllocator_expandOne

// @f4 0x140253cc0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne {
struct hknpShapeInstance
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    uint64_t m_shape;
    uint32_t unk58;
    uint32_t unk5c;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct EntryArray
{
    hknpShapeInstance* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern __m128 g_vectorfConstants_32_m128_f32_0;
extern __m128 g_vectorfConstants_3_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);
void hkString_memSet(uint32_t* object, uint32_t a, uint32_t b);

hknpShapeInstance* hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x80);

    hknpShapeInstance* entry = array->data + array->size;
    if (entry != 0)
    {
        __m128 v0 = g_vectorfConstants_29_m128_f32_0;
        __m128 v1 = g_vectorfConstants_30_m128_f32_0;
        __m128 v2 = g_vectorfConstants_31_m128_f32_0;
        __m128 v3 = g_vectorfConstants_32_m128_f32_0;
        entry->unk00 = v0;
        entry->unk10 = v1;
        entry->unk20 = v2;
        entry->unk30 = v3;
        entry->unk40 = g_vectorfConstants_3_m128_f32_0;
        (&entry->m_shape)[0] = 0;
        entry->unk58 = 0xffffffff;
        entry->unk00.m128_u32[3] = 0x3f000040;
        hkString_memSet(&entry->unk5c, 0, 30);
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_expandOne

// @f4 0x140254010  Havok/physics/physics/dynamics/world/hknpWorld.inl:189
namespace ns_hknpWorld_getCollisionFilter {

namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpCollisionFilter
{
public:
    unsigned char m_pad_0000[24];
};

class hknpModifierManager
{
public:
    unsigned char m_pad_0000[0x5E8];                        // +0x000
    hknpCollisionFilter* m_collisionFilter;                 // +0x5E8
};

class hknpWorld
{
public:
    hknpCollisionFilter const* getCollisionFilter() const;

    unsigned char m_pad_0000[0x150];                        // +0x000
    hknpModifierManager* m_modifierManager;                 // +0x150
    unsigned char m_pad_0158[0x690 - 0x158];                // +0x158
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x140254010
hknpCollisionFilter const* hknpWorld::getCollisionFilter() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_modifierManager->m_collisionFilter;
}
}   // namespace ns_hknpWorld_getCollisionFilter

// @f4 0x140254200  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.inl:69
namespace ns_hknpConvexPolytopeShape_getFaceInfo {
// src: PC_PDB_2019 0x140254200




class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    // One face of the polytope: an index range into m_indices plus the face's
    // smallest edge angle.
    struct Face
    {
        unsigned char m_firstIndex;  // 0x00
        unsigned char m_numIndices;  // 0x01
        unsigned char m_planeIndex;  // 0x02
        unsigned char m_minAngle;    // 0x03
    };

    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;

private:
    hkRelArray<hkVector4f> m_planes;    // 0x40
    hkRelArray<Face> m_faces;           // 0x44
    hkRelArray<unsigned char> m_indices; // 0x48
};

void hknpConvexPolytopeShape::getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const
{
    planeOut.m_quad = m_planes[faceId].m_quad;
    minAngleOut = m_faces[faceId].m_minAngle;
}
}   // namespace ns_hknpConvexPolytopeShape_getFaceInfo

// @f4 0x140254230  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1258
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_hknpClosestPointsQuery(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}

// @f4 0x140254250  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:1258
void* hknpCollisionQueryDispatcherBase_DispatchTable_getFunction_hknpShapeCastQuery(void** table, int row, int col)
{
    return table[(int64_t)row * 11 + (int64_t)col];
}

// @f4 0x140254270  Havok/physics/physics/collide/query/hknpCollisionResult.inl:268
namespace ns_hknpClosestPointsQueryResult_getHitBodyId {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    int m40; // +0x40
};

struct Object2
{
    int m0; // +0x0
};


Object2* hknpClosestPointsQueryResult_getHitBodyId(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m40;
    return apArg2;
}
}   // namespace ns_hknpClosestPointsQueryResult_getHitBodyId

// @f4 0x140254280  Havok/physics/physics/collide/query/hknpCollisionResult.inl:198
// src: PC_PDB_2019 0x140254280  hknpShapeCastQueryResult::getHitShapeKey
struct hknpShapeCastQueryResult
{
    uint8_t pad0[0x48];      // 0x00
    unsigned int hitShapeKey; // 0x48
    unsigned int getHitShapeKey() const;
};

unsigned int hknpShapeCastQueryResult::getHitShapeKey() const
{
    return hitShapeKey;
}

// @f4 0x140254290  Havok/physics/physics/collide/query/collector/hknpFlippedShapeCastQueryCollector.inl:34
namespace ns_hknpFlippedShapeCastQueryCollector_getHits {
struct hknpFlippedShapeCastQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedShapeCastQueryCollector
{
    uint8_t pad0[0x30];
    hknpCollisionQueryCollector* m_childCollector; // +0x30
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual void getNumHits();
    virtual void getHits();
};


void hknpFlippedShapeCastQueryCollector_getHits(const hknpFlippedShapeCastQueryCollector* apArg1)
{
    apArg1->m_childCollector->getHits();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_getHits

// @f4 0x1402542a0  Havok/common/base/math/matrix/hkTransformf.inl:118
namespace ns_hkTransformf_getIdentity {
extern unsigned char g_vectorfConstants_29_m128_f32_0[];

void* hkTransformf_getIdentity()
{
    return g_vectorfConstants_29_m128_f32_0;
}
}   // namespace ns_hkTransformf_getIdentity

// @f4 0x1402542b0  Havok/common/base/monitor/hkMonitorStream.h:60
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMonitorStream_m_instance;  // TLS slot of the per-thread monitor stream


// src: PC_PDB_2019 0x1402542b0
hkMonitorStream* hkMonitorStream::getInstancePtr()
{
	return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
}

// @f4 0x1402542c0  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.inl:54
namespace ns_hknpLodShape_getLodSubShape {
class hknpShape;
struct hknpLodShape
{
    uint8_t unk00[0xa8];
    void* entries[1];
    void* getLodSubShape(int index);
};

void* hknpLodShape::getLodSubShape(int levelOfDetail)
{
    return entries[levelOfDetail];
}
}   // namespace ns_hknpLodShape_getLodSubShape

// @f4 0x1402542d0  Havok/physics/physics/collide/shape/decorator/masked/hknpMaskedShape.h:37
// Object whose +0x40 slot holds the 64-bit value this accessor returns.
struct SettingsStorage {
    uint64_t reserved[8];   // +0x00 .. +0x3f
    uint64_t value;         // +0x40
};

uint64_t hknpMaskedShape_getMask(const SettingsStorage* self) {
    return self->value;
}

// @f4 0x1402542e0  Havok/physics/physics/collide/query/collector/hknpFlippedShapeCastQueryCollector.inl:29
namespace ns_hknpFlippedShapeCastQueryCollector_getNumHits {
struct hknpFlippedShapeCastQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedShapeCastQueryCollector
{
    uint8_t pad0[0x30];
    hknpCollisionQueryCollector* m_childCollector; // +0x30
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual void getNumHits();
};


void hknpFlippedShapeCastQueryCollector_getNumHits(const hknpFlippedShapeCastQueryCollector* apArg1)
{
    apArg1->m_childCollector->getNumHits();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_getNumHits

// @f4 0x1402542f0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.h:77
namespace ns_hknpConvexPolytopeShape_getNumberOfFaces {
// hknpConvexPolytopeShape, virtual function slot 12.
// Stand-in declaration: only the word field this accessor reads is needed.
struct hknpConvexPolytopeShape
{
    uint8_t  m_reserved[0x44]; // bytes preceding the queried field
    uint16_t m_index;          // word at offset 0x44
};

uint16_t hknpConvexPolytopeShape_getNumberOfFaces(const hknpConvexPolytopeShape *shape)
{
    return shape->m_index;
}
}   // namespace ns_hknpConvexPolytopeShape_getNumberOfFaces

// @f4 0x140254300  Havok/physics/physics/collide/shape/decorator/scaled/hknpScaledConvexShape.inl:51
namespace ns_hknpScaledConvexShapeBase_getScale {
// src: PC_PDB_2019 0x140254300
class hkVector4f;
class hknpScaledConvexShapeBase {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpScaledConvexShapeBase::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace ns_hknpScaledConvexShapeBase_getScale

// @f4 0x140254310  Havok/common/base/math/vector/hkVector4f.inl:893
extern const float hkVector4fComparison_maskToComparison_Workshop[];

__m128* hkVector4f_getSimdAt(const __m128* values, __m128* dest, uint32_t index)
{
    int bit = 1 << index;
    __m128 mask = _mm_load_ps(&hkVector4fComparison_maskToComparison_Workshop[bit * 4]);
    __m128 result = _mm_and_ps(mask, *values);
    __m128 shifted = _mm_shuffle_ps(result, result, 0x4e);
    result = _mm_or_ps(shifted, result);
    shifted = _mm_shuffle_ps(result, result, 0xb1);
    result = _mm_or_ps(shifted, result);
    *dest = result;
    return dest;
}

// @f4 0x140254350  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpShapeInstance_getSize {
// src: PC_PDB_2019 0x140254350  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpShapeInstance_getSize

// @f4 0x140254360  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkAabb_getSize {
// src: PC_PDB_2019 0x140254360  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkAabb_getSize

// @f4 0x140254370  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hknpMaterial_getSize {
// src: PC_PDB_2019 0x140254370
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hknpMaterial_getSize

// @f4 0x140254380  Havok/common/base/container/relarray/hkrelarray.inl:42
namespace ns_hkRelArray_hknpConvexPolytopeShape_Face_getSize {
// src: PC_PDB_2019 0x140254380  hkRelArray::getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short getSize() const;
};

unsigned short hkRelArray::getSize() const
{
    return size;
}
}   // namespace ns_hkRelArray_hknpConvexPolytopeShape_Face_getSize

// @f4 0x140254400  Havok/physics/physics/collide/shape/convex/capsule/hknpCapsuleShape.h:56
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hknpCapsuleShape_getType()
{
    return 3;
}

// @f4 0x140254410  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.h:75
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpConvexPolytopeShape_getType()
{
    return 1;
}

// @f4 0x140254420  Havok/physics/physics/collide/query/collector/hknpFlippedShapeCastQueryCollector.inl:24
namespace ns_hknpFlippedShapeCastQueryCollector_hasHit {
struct hknpFlippedShapeCastQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedShapeCastQueryCollector
{
    uint8_t pad0[0x30];
    hknpCollisionQueryCollector* m_childCollector; // +0x30
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
};


void hknpFlippedShapeCastQueryCollector_hasHit(const hknpFlippedShapeCastQueryCollector* apArg1)
{
    apArg1->m_childCollector->hasHit();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_hasHit

// @f4 0x140254430  Havok/physics/physics/collide/shape/hknpShapeQueryInterface.inl:12
// src: PC_PDB_2019 0x140254430
// The helper has no name in the development build's symbols; it takes the
// component-wise minimum of two four-float vectors in place.

extern "C" void hknpShapeQueryInterface_setEOT(const __m128* a, __m128* b)
{
    *b = _mm_min_ps(*b, *a);
}

// @f4 0x140254440  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.inl:44
namespace ns_hknpConvexPolytopeShape_init {
struct hknpFace { unsigned char d[4]; };


class hknpShape
{
public:
    virtual ~hknpShape();
    char pad0[8];
    unsigned short m_flags;
    char pad1[46];
};

class hknpConvexShape : public hknpShape
{
public:
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    void init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<hknpFace> m_faces;
    hkRelArray<unsigned char> m_indices;
};

static inline unsigned short alignUp16(unsigned short x) { return (unsigned short)((x + 15) & 0xfff0); }

// src: PC_PDB_2019 0x140254440
void hknpConvexPolytopeShape::init(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass)
{
    m_flags |= 2;
    if (numFaces < 256)
    {
        m_flags |= 0x100;
    }
    int numPlanes = (numFaces + 3) & ~3;

    unsigned short planesOffset = alignUp16((unsigned short)(alignUp16((unsigned short)sizeOfBaseClass) + numVertices * 16));
    unsigned short facesOffset = alignUp16((unsigned short)(planesOffset + numPlanes * 16));
    unsigned short indicesOffset = alignUp16((unsigned short)(facesOffset + numFaces * 4));

    m_planes.m_offset = planesOffset - 0x40;
    m_planes.m_size = (unsigned short)numPlanes;
    m_faces.m_size = (unsigned short)numFaces;
    m_faces.m_offset = facesOffset - 0x44;
    m_indices.m_size = (unsigned short)numIndices;
    m_indices.m_offset = indicesOffset - 0x48;
}
}   // namespace ns_hknpConvexPolytopeShape_init

// @f4 0x1402545a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_pushBack {
struct hkAabb
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    hkAabb* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_hkAabb_hkContainerHeapAllocator_pushBack(EntryArray* array, const hkAabb* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    hkAabb* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = e->unk00;
        slot->unk10 = e->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_pushBack

// @f4 0x140254610  Havok/common/base/container/array/hkarray.inl:202
namespace ns_hkArrayBase_hknpShapeInstance_removeAt {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x140254610
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};










struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::removeAt(int index);
}   // namespace ns_hkArrayBase_hknpShapeInstance_removeAt

// @f4 0x1402546d0  shared/misc/Workshop.cpp:6840
namespace ns_Workshop_hknpCheckShelterHitsCollector_reset {
// src: PC_PDB_2019 0x1402546d0



struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned int m_unk00;
        unsigned int m_unk04;
        hknpBodyId m_unk08;
        unsigned int m_unk0C;
        unsigned int m_unk10;
        unsigned int m_unk14;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    unsigned int m_unk24;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned int m_hitResult;
};


template <class T> class BSTScrapSet;

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
public:
    struct NoOpFunctor {};
    struct Node { Key m_keys[8]; Node* m_children[9]; unsigned int m_count; };
private:
    template <class> friend class BSTScrapSet;
    template <class Functor>
    void ClearNode(Node** appNode, Functor& arFunctor, bool abFree);
public:
    unsigned int m_size;
    unsigned int m_maxEntries;
    Node* m_pRoot;
    Node* m_pFree;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry { T m_key; };
    typedef BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> Policy;

    __forceinline void Clear()
    {
        typename Policy::Node* pNode = m_tree.m_pRoot;
        if (pNode)
        {
            unsigned int uiCount = pNode->m_count;
            if (uiCount != 0)
            {
                typename Policy::NoOpFunctor functor;
                typename Policy::Node** ppChild = pNode->m_children;
                do
                {
                    m_tree.ClearNode(ppChild++, functor, false);
                } while (--uiCount);
                m_tree.ClearNode(ppChild, functor, false);
            }
            pNode->m_children[0] = m_tree.m_pFree;
            pNode->m_count = 0;
            m_tree.m_pFree = pNode;
        }
        m_tree.m_pRoot = 0;
        m_tree.m_size = 0;
    }

    Policy m_tree;
};

class hknpAllHitsCollector
{
public:
    virtual void addHit(hknpCollisionResult const& arHit);
    unsigned int m_unk08;
    unsigned int m_unk0C;
    __m128 m_earlyOutThreshold;
    hknpCollisionResult* m_pHits;
    int m_numHits;
    int m_maxHits;
    hknpCollisionResult m_hits[10];
};

namespace Workshop
{
    class hknpCheckShelterHitsCollector : public hknpAllHitsCollector
    {
    public:
        virtual void addHit(hknpCollisionResult const& arHit);
        virtual void reset();
        BSTScrapSet<unsigned int> VisitedKeys;
    };
}

extern const __m128 g_vectorfConstants_34_m128_f32_0;

void Workshop::hknpCheckShelterHitsCollector::reset()
{
    VisitedKeys.Clear();
    _mm_store_ps((float*)&m_earlyOutThreshold, g_vectorfConstants_34_m128_f32_0);
    m_numHits = 0;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_reset

// @f4 0x140254780  Havok/physics/physics/collide/query/collector/hknpFlippedShapeCastQueryCollector.inl:19
namespace ns_hknpFlippedShapeCastQueryCollector_reset {
struct hknpFlippedShapeCastQueryCollector;
struct hknpCollisionQueryCollector;

struct hknpFlippedShapeCastQueryCollector
{
    uint8_t pad0[0x30];
    hknpCollisionQueryCollector* m_childCollector; // +0x30
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual void reset();
};


void hknpFlippedShapeCastQueryCollector_reset(hknpFlippedShapeCastQueryCollector* apArg1)
{
    apArg1->m_childCollector->reset();
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_reset

// @f4 0x140254790  shared/misc/Workshop.cpp:9083
namespace ns_Workshop_hknpWorkshopCastCollector_reset {
struct hknpWorkshopCastCollector;

struct hknpWorkshopCastCollector
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    int m_hit_m_fraction; // +0x40
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId; // +0x48
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId; // +0x4c
    uint8_t pad4e[0x2];
    unsigned int m_hit_m_queryBodyInfo_m_shapeKey; // +0x50
    int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x54
    void* m_hit_m_queryBodyInfo_m_shapeUserData; // +0x58
    int m_hit_m_hitBodyInfo_m_bodyId; // +0x60
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId; // +0x64
    char pad66[0x2];
    unsigned int m_hit_m_hitBodyInfo_m_shapeKey; // +0x68
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0x6c
    void* m_hit_m_hitBodyInfo_m_shapeUserData; // +0x70
    void* m78; // +0x78
    uint8_t m_hasHit; // +0x80
    uint8_t pad81[0x1f];
    void* pSettledRef; // +0xa0
};


extern __m128 g_vectorfConstants_34_m128_f32_0;

int Workshop_hknpWorkshopCastCollector_reset(hknpWorkshopCastCollector* apArg1)
{
    apArg1->pSettledRef = 0;
    (&apArg1->m10)[0] = g_vectorfConstants_34_m128_f32_0;
    apArg1->m78 = 0;
    (&apArg1->m_hit_m_fraction)[0] = 0x7f7fffee;
    apArg1->m20 = _mm_setzero_ps();
    (&apArg1->m30)[0] = _mm_setzero_ps();
    (&apArg1->m_hit_m_queryBodyInfo_m_bodyId)[0] = 0x7fffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeKey = 0xffffffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeMaterialId = 0xffff;
    apArg1->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    apArg1->m_hit_m_queryBodyInfo_m_shapeUserData = 0;
    (&apArg1->m_hit_m_hitBodyInfo_m_bodyId)[0] = 0x7fffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeKey = 0xffffffff;
    apArg1->m_hit_m_hitBodyInfo_m_shapeMaterialId = 0xffff;
    (&apArg1->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo)[0] = 0;
    apArg1->m_hit_m_hitBodyInfo_m_shapeUserData = 0;
    apArg1->m_hasHit = 0;
    return 0xffff;
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_reset

// @f4 0x140254800  Havok/physics/physics/collide/shape/composite/lod/hknpLodShape.inl:43
namespace ns_hknpLodShape_resolveLod {

extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];

namespace hkMath
{
template <typename T>
inline T min2(T a, T b)
{
    return a < b ? a : b;
}
}

struct hknpShapeKeyPath
{
    uint32_t m_key;
    int m_size;

    void appendSubKey(uint32_t subKey, int subKeySize)
    {
        int oldSize = m_size;
        int newSize = subKeySize + oldSize;
        uint32_t keyBits = ((subKey + 1) << (uint8_t)(32 - newSize)) - 1;
        m_key = keyBits | (hknpShapeKeyPath_usedBitsMaskTable[oldSize] & m_key);
        m_size = newSize;
    }
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
};



class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo
    {
        float m_maxDistance;
        float m_maxShrink;
    };

    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    uint32_t m_padding0A4;
    const hknpShape* m_shapes[8];

    const hknpShape* resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const;
};

// src: PC_PDB_2019 0x140254800
const hknpShape* hknpLodShape::resolveLod(int levelOfDetail, hknpShapeQueryInfo* queryInfo) const
{
    int numLods = m_numLevelsOfDetail;
    int numBits = m_numShapeKeyBits;
    int lod = hkMath::min2(levelOfDetail, numLods - 1);
    queryInfo->m_shapeKeyPath.appendSubKey(lod, numBits);
    return m_shapes[lod];
}
}   // namespace ns_hknpLodShape_resolveLod

// @f4 0x1402548b0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpPhysicsSystemData
{
public:
    virtual ~hknpPhysicsSystemData();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpPhysicsSystemData_setAndDontIncrementRefCount(hknpPhysicsSystemData** slot, hknpPhysicsSystemData* object)
{
    hknpPhysicsSystemData* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x140254920  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class hknpTriangleShape
{
public:
    virtual ~hknpTriangleShape();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount(hknpTriangleShape** slot, hknpTriangleShape* e)
{
    hknpTriangleShape* old = *slot;
    if (old && old != e && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = e;
}
}   // namespace ns_hkRefPtr_hknpTriangleShape_setAndDontIncrementRefCount

// @f4 0x1429b9400  shared/misc/Workshop.cpp:15098
namespace ns_init_Workshop_AllWorkshopsA {
extern unsigned char AllWorkshopsA[];
extern unsigned char AllWorkshopsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_AllWorkshopsA();

void init_Workshop_AllWorkshopsA()
{
    BSTArrayHeapAllocator_ctor(AllWorkshopsA);
    BSTArrayBase_ctor(AllWorkshopsA_iSize);
    atexit_atonexit(atexit_Workshop_AllWorkshopsA);
}
}   // namespace ns_init_Workshop_AllWorkshopsA

// @f4 0x1429b9430  shared/misc/Workshop.cpp:4525
namespace ns_init_Workshop_BuildableItemsMap {
extern uint8_t atexit_Workshop_BuildableItemsMap;
void* atexit_atonexit(void*);

void* init_Workshop_BuildableItemsMap(void) {
    return atexit_atonexit(&atexit_Workshop_BuildableItemsMap);
}
}   // namespace ns_init_Workshop_BuildableItemsMap

// @f4 0x1429b9440  shared/misc/Workshop.cpp:1881
namespace ns_init_CanBePowered {
extern unsigned char CanBePowered[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CanBePowered();

void init_CanBePowered()
{
    BGSDefaultObject_ctor(CanBePowered, "CanBePowered", 4, "Keyword to signify an object should receive power on/off events.");
    atexit_atonexit(atexit_CanBePowered);
}
}   // namespace ns_init_CanBePowered

// @f4 0x1429b9480  shared/misc/Workshop.cpp:1882
namespace ns_init_CanBePoweredAV {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char CanBePoweredAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CanBePoweredAV();

void init_CanBePoweredAV()
{
    BGSDefaultObject_ctor(CanBePoweredAV, "CanBePoweredAV", 0x62, "Actor Value to signify an object should receive power on/off events if nonzero.");
    atexit_atonexit(atexit_CanBePoweredAV);
}
}   // namespace ns_init_CanBePoweredAV

// @f4 0x1429b94c0  shared/misc/Workshop.cpp:5057
namespace ns_init_Workshop_ConnectPointArt {
extern unsigned char Workshop_ConnectPointArt[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_ConnectPointArt();

void init_Workshop_ConnectPointArt()
{
    BGSDefaultObject_ctor(Workshop_ConnectPointArt, "WorkshopConnectPointArt", 0x81, "Art used to display Connect Points in Workshop.");
    atexit_atonexit(atexit_Workshop_ConnectPointArt);
}
}   // namespace ns_init_Workshop_ConnectPointArt

// @f4 0x1429b9500  shared/misc/Workshop.cpp:12041
namespace ns_init_Workshop_CreatedPhysicsA {
extern unsigned char Workshop_CreatedPhysicsA[];
extern unsigned char Workshop_CreatedPhysicsA_at_10[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_CreatedPhysicsA();

void init_Workshop_CreatedPhysicsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_CreatedPhysicsA);
    BSTArrayBase_ctor(Workshop_CreatedPhysicsA_at_10);
    atexit_atonexit(atexit_Workshop_CreatedPhysicsA);
}
}   // namespace ns_init_Workshop_CreatedPhysicsA

// @f4 0x1429b9530  shared/misc/Workshop.cpp:4959
namespace ns_init_Workshop_CurrentPlacementItemData {
extern unsigned char Workshop_CurrentPlacementItemData[];
extern unsigned char Workshop_CurrentPlacementItemData_DropProxyA_pBuffer[];
extern unsigned char Workshop_CurrentPlacementItemData_DropProxyA_iSize[];
extern unsigned char Workshop_CurrentPlacementItemData_BodyA_pBuffer[];
extern unsigned char Workshop_CurrentPlacementItemData_BodyA_iSize[];
extern unsigned char Workshop_CurrentPlacementItemData_SnapPointsA_pBuffer[];
extern unsigned char Workshop_CurrentPlacementItemData_SnapPointsA_iSize[];
extern unsigned char Workshop_CurrentPlacementItemData_DropProxyExtents_m_min_m_quad_m128_f32_0[];
extern void* Workshop_CurrentPlacementItemData_spRecenterPoint_pPtr;
void hkAabb_ctor(void*);
void Workshop_PlacementItemData_Clear(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_CurrentPlacementItemData();

void init_Workshop_CurrentPlacementItemData()
{
    BSTArrayHeapAllocator_ctor(Workshop_CurrentPlacementItemData_DropProxyA_pBuffer);
    BSTArrayBase_ctor(Workshop_CurrentPlacementItemData_DropProxyA_iSize);
    BSTArrayHeapAllocator_ctor(Workshop_CurrentPlacementItemData_BodyA_pBuffer);
    BSTArrayBase_ctor(Workshop_CurrentPlacementItemData_BodyA_iSize);
    BSTArrayHeapAllocator_ctor(Workshop_CurrentPlacementItemData_SnapPointsA_pBuffer);
    BSTArrayBase_ctor(Workshop_CurrentPlacementItemData_SnapPointsA_iSize);
    Workshop_CurrentPlacementItemData_spRecenterPoint_pPtr = 0;
    hkAabb_ctor(Workshop_CurrentPlacementItemData_DropProxyExtents_m_min_m_quad_m128_f32_0);
    Workshop_PlacementItemData_Clear(Workshop_CurrentPlacementItemData);
    atexit_atonexit(atexit_Workshop_CurrentPlacementItemData);
}
}   // namespace ns_init_Workshop_CurrentPlacementItemData

// @f4 0x1429b95b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Workshop {
extern float DEG_1_Workshop;
extern float real_41700000;
extern float DEG_15_Workshop;

void init_DEG_15_Workshop()
{
	DEG_15_Workshop = real_41700000 * DEG_1_Workshop;
}
}   // namespace ns_init_DEG_15_Workshop

// @f4 0x1429b95d0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_Workshop {
extern float DEG_1_Workshop;
extern float real_43340000;
extern float DEG_180_Workshop;

void init_DEG_180_Workshop()
{
	DEG_180_Workshop = real_43340000 * DEG_1_Workshop;
}
}   // namespace ns_init_DEG_180_Workshop

// @f4 0x1429b95f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Workshop {
extern float DEG_TO_RAD_Workshop;
extern float DEG_1_Workshop;

void init_DEG_1_Workshop()
{
    DEG_1_Workshop = DEG_TO_RAD_Workshop;
}
}   // namespace ns_init_DEG_1_Workshop

// @f4 0x1429b9610  bscore/bscoremath.h:58
namespace ns_init_DEG_360_Workshop {
extern float DEG_1_Workshop;
extern float real_43b40000;
extern float DEG_360_Workshop;

void init_DEG_360_Workshop()
{
	DEG_360_Workshop = real_43b40000 * DEG_1_Workshop;
}
}   // namespace ns_init_DEG_360_Workshop

// @f4 0x1429b9630  shared/misc/Workshop.cpp:5855
namespace ns_init_Workshop_DropUnsupportedItemsA {
extern unsigned char Workshop_DropUnsupportedItemsA[];
extern unsigned char Workshop_DropUnsupportedItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_DropUnsupportedItemsA();

void init_Workshop_DropUnsupportedItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_DropUnsupportedItemsA);
    BSTArrayBase_ctor(Workshop_DropUnsupportedItemsA_iSize);
    atexit_atonexit(atexit_Workshop_DropUnsupportedItemsA);
}
}   // namespace ns_init_Workshop_DropUnsupportedItemsA

// @f4 0x1429b9660  shared/misc/Workshop.cpp:4520
namespace ns_init_Workshop_EditItemAABB {
extern uint8_t Workshop_EditItemAABB;
void* hkAabb_ctor(void*);

void* init_Workshop_EditItemAABB(void) {
    return hkAabb_ctor(&Workshop_EditItemAABB);
}
}   // namespace ns_init_Workshop_EditItemAABB

// @f4 0x1429b9670  shared/misc/Workshop.cpp:4550
namespace ns_init_Workshop_EditItemLoc {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float Workshop_EditItemLoc;
extern float Workshop_EditItemLoc_y;
extern float Workshop_EditItemLoc_z;

void init_Workshop_EditItemLoc()
{
    Workshop_EditItemLoc = NiPoint3_ZERO;
    Workshop_EditItemLoc_y = NiPoint3_ZERO_y;
    Workshop_EditItemLoc_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_Workshop_EditItemLoc

// @f4 0x1429b96b0  shared/misc/Workshop.cpp:4551
namespace ns_init_Workshop_EditItemRot {
extern Point3 Workshop_EditItemRot;
extern const Point3 NiPoint3_ZERO;

// Initialises the point from its default value.
void init_Workshop_EditItemRot()
{
    Workshop_EditItemRot.x = NiPoint3_ZERO.x;
    Workshop_EditItemRot.y = NiPoint3_ZERO.y;
    Workshop_EditItemRot.z = NiPoint3_ZERO.z;
}
}   // namespace ns_init_Workshop_EditItemRot

// @f4 0x1429b96f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_Workshop[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_Workshop()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_Workshop, 0);
}

// @f4 0x1429b9700  shared/misc/Workshop.cpp:1892
namespace ns_init_PowerUtils_GeneratesPower {
extern unsigned char PowerUtils_GeneratesPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_GeneratesPower();

void init_PowerUtils_GeneratesPower()
{
    BGSDefaultObject_ctor(PowerUtils_GeneratesPower, "GeneratesPower", 4, "Keyword to signify this object generates power.");
    atexit_atonexit(atexit_PowerUtils_GeneratesPower);
}
}   // namespace ns_init_PowerUtils_GeneratesPower

// @f4 0x1429b9740  shared/misc/Workshop.cpp:4563
namespace ns_init_Workshop_ItemBoundOffset {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float Workshop_ItemBoundOffset;
extern float Workshop_ItemBoundOffset_y;
extern float Workshop_ItemBoundOffset_z;

void init_Workshop_ItemBoundOffset()
{
    Workshop_ItemBoundOffset = NiPoint3_ZERO;
    Workshop_ItemBoundOffset_y = NiPoint3_ZERO_y;
    Workshop_ItemBoundOffset_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_Workshop_ItemBoundOffset

// @f4 0x1429b9780  shared/misc/Workshop.cpp:5023
namespace ns_init_Workshop_MaterialTypeTerrain {
extern unsigned char Workshop_MaterialTypeTerrain[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_MaterialTypeTerrain();

void init_Workshop_MaterialTypeTerrain()
{
    BGSDefaultObject_ctor(Workshop_MaterialTypeTerrain, "MaterialTypeTerrain", 0x5e, "List of material types to indicate terrain.");
    atexit_atonexit(atexit_Workshop_MaterialTypeTerrain);
}
}   // namespace ns_init_Workshop_MaterialTypeTerrain

// @f4 0x1429b97c0  shared/misc/Workshop.cpp:5089
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint32_t Workshop_uWorkshopBudgetDrawCount_uValue_str;
extern uint32_t Workshop_Budget_MaxDraws;

void init_Workshop_Budget_MaxDraws()
{
    Workshop_Budget_MaxDraws = Workshop_uWorkshopBudgetDrawCount_uValue_str;
}

// @f4 0x1429b97d0  shared/misc/Workshop.cpp:5090
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern int Workshop_uWorkshopBudgetTriangleCount_uValue_str;
extern int Workshop_Budget_MaxTriangles;

void init_Workshop_Budget_MaxTriangles()
{
    Workshop_Budget_MaxTriangles = Workshop_uWorkshopBudgetTriangleCount_uValue_str;
}

// @f4 0x1429b97e0  shared/misc/Workshop.cpp:5941
namespace ns_init_Workshop_MovingStackedItemsA {
extern unsigned char Workshop_MovingStackedItemsA[];
extern unsigned char Workshop_MovingStackedItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_MovingStackedItemsA();

void init_Workshop_MovingStackedItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_MovingStackedItemsA);
    BSTArrayBase_ctor(Workshop_MovingStackedItemsA_iSize);
    atexit_atonexit(atexit_Workshop_MovingStackedItemsA);
}
}   // namespace ns_init_Workshop_MovingStackedItemsA

// @f4 0x1429b9810  shared/misc/Workshop.cpp:5942
namespace ns_init_Workshop_MovingStackedWiresA {
extern unsigned char Workshop_MovingStackedWiresA[];
extern unsigned char Workshop_MovingStackedWiresA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_MovingStackedWiresA();

void init_Workshop_MovingStackedWiresA()
{
    BSTArrayHeapAllocator_ctor(Workshop_MovingStackedWiresA);
    BSTArrayBase_ctor(Workshop_MovingStackedWiresA_iSize);
    atexit_atonexit(atexit_Workshop_MovingStackedWiresA);
}
}   // namespace ns_init_Workshop_MovingStackedWiresA

// @f4 0x1429b9840  shared/misc/Workshop.cpp:4463
namespace ns_init_MustSnapAVObject {
extern unsigned char MustSnapAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MustSnapAVObject();

void init_MustSnapAVObject()
{
    BGSDefaultObject_ctor(MustSnapAVObject, "WorkshopItemMustSnapAV_DO", 0x62, "Workshop items with this actor value nonzero cannot be placed in the world unless they are validly snapped.");
    atexit_atonexit(atexit_MustSnapAVObject);
}
}   // namespace ns_init_MustSnapAVObject

// @f4 0x1429b9880  shared/misc/Workshop.cpp:4461
namespace ns_init_MustSnapObject {
extern unsigned char MustSnapObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MustSnapObject();

void init_MustSnapObject()
{
    BGSDefaultObject_ctor(MustSnapObject, "WorkshopItemMustSnap_DO", 4, "Workshop items with this keyword cannot be placed in the world unless they are validly snapped.");
    atexit_atonexit(atexit_MustSnapObject);
}
}   // namespace ns_init_MustSnapObject

// @f4 0x1429b98c0  shared/misc/Workshop.cpp:5047
namespace ns_init_Workshop_ObjectTypeWaterKeyword_DO {
extern unsigned char Workshop_ObjectTypeWaterKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_ObjectTypeWaterKeyword_DO();

void init_Workshop_ObjectTypeWaterKeyword_DO()
{
    BGSDefaultObject_ctor(Workshop_ObjectTypeWaterKeyword_DO, "ObjectTypeWaterKeyword_DO", 4, "Keyword used to designate an object type of Water.");
    atexit_atonexit(atexit_Workshop_ObjectTypeWaterKeyword_DO);
}
}   // namespace ns_init_Workshop_ObjectTypeWaterKeyword_DO

// @f4 0x1429b9900  shared/misc/Workshop.cpp:4554
namespace ns_init_Workshop_PlacementItemTranslLS {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_y;
extern float Workshop_PlacementItemTranslLS_z;

void init_Workshop_PlacementItemTranslLS()
{
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO;
    Workshop_PlacementItemTranslLS_y = NiPoint3_ZERO_y;
    Workshop_PlacementItemTranslLS_z = NiPoint3_ZERO_z;
}
}   // namespace ns_init_Workshop_PlacementItemTranslLS

// @f4 0x1429b9940  shared/misc/Workshop.cpp:1889
namespace ns_init_PowerUtils_PowerConnectionKeyword {
extern unsigned char PowerUtils_PowerConnectionKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_PowerConnectionKeyword();

void init_PowerUtils_PowerConnectionKeyword()
{
    BGSDefaultObject_ctor(PowerUtils_PowerConnectionKeyword, "PowerConnection", 4, "Keyword to signify a wire from the workshop can be connect to the item.");
    atexit_atonexit(atexit_PowerUtils_PowerConnectionKeyword);
}
}   // namespace ns_init_PowerUtils_PowerConnectionKeyword

// @f4 0x1429b9980  shared/misc/Workshop.cpp:1902
namespace ns_init_PowerUtils_PowerLineCableStartSound {
extern unsigned char PowerUtils_PowerLineCableStartSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_PowerLineCableStartSound();

void init_PowerUtils_PowerLineCableStartSound()
{
    BGSDefaultObject_ctor(PowerUtils_PowerLineCableStartSound, "PowerLineCableStartSound", 0x84, "Default sound played when a power line is started");
    atexit_atonexit(atexit_PowerUtils_PowerLineCableStartSound);
}
}   // namespace ns_init_PowerUtils_PowerLineCableStartSound

// @f4 0x1429b99c0  shared/misc/Workshop.cpp:1903
namespace ns_init_PowerUtils_PowerLineCableStopSound {
extern unsigned char PowerUtils_PowerLineCableStopSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_PowerLineCableStopSound();

void init_PowerUtils_PowerLineCableStopSound()
{
    BGSDefaultObject_ctor(PowerUtils_PowerLineCableStopSound, "PowerLineCableStopSound", 0x84, "Default sound played when a power line is connected");
    atexit_atonexit(atexit_PowerUtils_PowerLineCableStopSound);
}
}   // namespace ns_init_PowerUtils_PowerLineCableStopSound

// @f4 0x1429b9a00  shared/misc/Workshop.cpp:1899
namespace ns_init_PowerUtils_PowerSparks {
extern unsigned char PowerUtils_PowerSparks[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_PowerSparks();

void init_PowerUtils_PowerSparks()
{
    BGSDefaultObject_ctor(PowerUtils_PowerSparks, "PowerSparks", 0x26, "Sparks which fire from the wire spline when running cable.");
    atexit_atonexit(atexit_PowerUtils_PowerSparks);
}
}   // namespace ns_init_PowerUtils_PowerSparks

// @f4 0x1429b9a40  shared/misc/Workshop.cpp:1893
extern unsigned char PowerUtils_RadiatesPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_RadiatesPower();

void init_PowerUtils_RadiatesPower()
{
    BGSDefaultObject_ctor(PowerUtils_RadiatesPower, "RadiatesPower", 4, "Keyword to signify this object radiates power to objects in the vicinity.");
    atexit_atonexit(atexit_PowerUtils_RadiatesPower);
}

// @f4 0x1429b9a80  shared/misc/Workshop.cpp:5766
namespace ns_init_Workshop_RecalculateResourcesA {
extern unsigned char Workshop_RecalculateResourcesA[];
extern unsigned char Workshop_RecalculateResourcesA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_RecalculateResourcesA();

void init_Workshop_RecalculateResourcesA()
{
    BSTArrayHeapAllocator_ctor(Workshop_RecalculateResourcesA);
    BSTArrayBase_ctor(Workshop_RecalculateResourcesA_iSize);
    atexit_atonexit(atexit_Workshop_RecalculateResourcesA);
}
}   // namespace ns_init_Workshop_RecalculateResourcesA

// @f4 0x1429b9ab0  shared/misc/Workshop.cpp:5765
extern uint8_t Workshop_RecalculateResourcesALock;
void* BSReadWriteLock_ctor(void*);

void* init_Workshop_RecalculateResourcesALock(void) {
    return BSReadWriteLock_ctor(&Workshop_RecalculateResourcesALock);
}

// @f4 0x1429b9ac0  shared/misc/Workshop.cpp:5769
namespace ns_init_Workshop_RecalculateResourcesCurrentlyProcessing {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_RecalculateResourcesCurrentlyProcessing;

void init_Workshop_RecalculateResourcesCurrentlyProcessing()
{
	Workshop_RecalculateResourcesCurrentlyProcessing = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_Workshop_RecalculateResourcesCurrentlyProcessing

// @f4 0x1429b9ad0  shared/misc/Workshop.cpp:7341
namespace ns_init_Workshop_RootNode {
extern __m128i Workshop_RootNode_pSourceFormListRecipe;
extern int Workshop_RootNode_uiRow;
extern unsigned char Workshop_RootNode_ChildA_pBuffer[];
extern unsigned char Workshop_RootNode_ChildA_iSize[];
extern unsigned char Workshop_RootNode_bSelected;
extern unsigned int Workshop_RootNode_uiUniqueID;
extern void* Workshop_RootNode_pRecipe;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_RootNode();

void init_Workshop_RootNode()
{
    BSTArrayHeapAllocator_ctor(Workshop_RootNode_ChildA_pBuffer);
    BSTArrayBase_ctor(Workshop_RootNode_ChildA_iSize);
    Workshop_RootNode_pRecipe = 0;
    Workshop_RootNode_uiUniqueID = 0xffffffff;
    Workshop_RootNode_uiRow = 0;
    Workshop_RootNode_pSourceFormListRecipe = _mm_setzero_si128();
    Workshop_RootNode_bSelected = 0;
    atexit_atonexit(atexit_Workshop_RootNode);
}
}   // namespace ns_init_Workshop_RootNode

// @f4 0x1429b9b30  shared/misc/Workshop.cpp:4524
namespace ns_init_Workshop_ScrappableItemsMap {
extern uint8_t atexit_Workshop_ScrappableItemsMap;
void* atexit_atonexit(void*);

void* init_Workshop_ScrappableItemsMap(void) {
    return atexit_atonexit(&atexit_Workshop_ScrappableItemsMap);
}
}   // namespace ns_init_Workshop_ScrappableItemsMap

// @f4 0x1429b9b40  shared/misc/Workshop.cpp:1910
namespace ns_init_PowerUtils_SendPoweredOffC {
class BSFixedString;

extern BSFixedString SendPoweredOffC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PowerUtils_SendPoweredOffC();
extern int atexit_atonexit(void (*cleanup)());

void init_PowerUtils_SendPoweredOffC()
{
    BSFixedString_ctor_char(&SendPoweredOffC, "TurnOff");
    atexit_atonexit(atexit_PowerUtils_SendPoweredOffC);
}
}   // namespace ns_init_PowerUtils_SendPoweredOffC

// @f4 0x1429b9b70  shared/misc/Workshop.cpp:1909
namespace ns_init_PowerUtils_SendPoweredOnC {
class BSFixedString;

extern BSFixedString SendPoweredOnC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PowerUtils_SendPoweredOnC();
extern int atexit_atonexit(void (*cleanup)());

void init_PowerUtils_SendPoweredOnC()
{
    BSFixedString_ctor_char(&SendPoweredOnC, "Powered");
    atexit_atonexit(atexit_PowerUtils_SendPoweredOnC);
}
}   // namespace ns_init_PowerUtils_SendPoweredOnC

// @f4 0x1429b9ba0  shared/misc/Workshop.cpp:11567
namespace ns_init_Workshop_StatusHandler {
void MainStatus_RegisterForStageEvents(void* object);
void atexit_atonexit(void (*callback)());
void atexit_Workshop_StatusHandler();
extern uint64_t Workshop_StatusHandler;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_Workshop_StatusHandler() {
    MainStatus_RegisterForStageEvents(&Workshop_StatusHandler);
    atexit_atonexit(atexit_Workshop_StatusHandler);
}
}   // namespace ns_init_Workshop_StatusHandler

// @f4 0x1429b9bc0  shared/misc/Workshop.cpp:5854
extern int Workshop_UnsupportedItemsALock_uiLockCount;

void init_Workshop_UnsupportedItemsALock()
{
    Workshop_UnsupportedItemsALock_uiLockCount = 0;
}

// @f4 0x1429b9bd0  shared/misc/Workshop.cpp:304
namespace ns_init_Workshop_UpdatePositionAndMakeStaticItemsA {
extern unsigned char Workshop_UpdatePositionAndMakeStaticItemsA[];
extern unsigned char Workshop_UpdatePositionAndMakeStaticItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_UpdatePositionAndMakeStaticItemsA();

void init_Workshop_UpdatePositionAndMakeStaticItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionAndMakeStaticItemsA);
    BSTArrayBase_ctor(Workshop_UpdatePositionAndMakeStaticItemsA_iSize);
    atexit_atonexit(atexit_Workshop_UpdatePositionAndMakeStaticItemsA);
}
}   // namespace ns_init_Workshop_UpdatePositionAndMakeStaticItemsA

// @f4 0x1429b9c00  shared/misc/Workshop.cpp:303
namespace ns_init_Workshop_UpdatePositionItemsA {
extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char Workshop_UpdatePositionItemsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_UpdatePositionItemsA();

void init_Workshop_UpdatePositionItemsA()
{
    BSTArrayHeapAllocator_ctor(Workshop_UpdatePositionItemsA);
    BSTArrayBase_ctor(Workshop_UpdatePositionItemsA_iSize);
    atexit_atonexit(atexit_Workshop_UpdatePositionItemsA);
}
}   // namespace ns_init_Workshop_UpdatePositionItemsA

// @f4 0x1429b9c30  shared/misc/Workshop.cpp:7342
namespace ns_init_Workshop_WireNode {
extern __m128i Workshop_WireNode_pSourceFormListRecipe;
extern int Workshop_WireNode_uiRow;
extern unsigned char Workshop_WireNode_ChildA_pBuffer[];
extern unsigned char Workshop_WireNode_ChildA_iSize[];
extern unsigned char Workshop_WireNode_bSelected;
extern unsigned int Workshop_WireNode_uiUniqueID;
extern void* Workshop_WireNode_pRecipe;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WireNode();

void init_Workshop_WireNode()
{
    BSTArrayHeapAllocator_ctor(Workshop_WireNode_ChildA_pBuffer);
    BSTArrayBase_ctor(Workshop_WireNode_ChildA_iSize);
    Workshop_WireNode_pRecipe = 0;
    Workshop_WireNode_uiUniqueID = 0xffffffff;
    Workshop_WireNode_uiRow = 0;
    Workshop_WireNode_pSourceFormListRecipe = _mm_setzero_si128();
    Workshop_WireNode_bSelected = 0;
    atexit_atonexit(atexit_Workshop_WireNode);
}
}   // namespace ns_init_Workshop_WireNode

// @f4 0x1429b9c90  shared/misc/Workshop.cpp:159
namespace ns_init_WorkshopAcousticSpaceAV_DO {
extern unsigned char WorkshopAcousticSpaceAV_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpaceAV_DO();

void init_WorkshopAcousticSpaceAV_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceAV_DO, "WorkshopAcousticSpaceAV_DO", 0x62, "Actor Value used to indicate a workshop piece should create an Acoustic Space ref when placed.");
    atexit_atonexit(atexit_WorkshopAcousticSpaceAV_DO);
}
}   // namespace ns_init_WorkshopAcousticSpaceAV_DO

// @f4 0x1429b9cd0  shared/misc/Workshop.cpp:158
namespace ns_init_WorkshopAcousticSpaceKeyword_DO {
extern unsigned char WorkshopAcousticSpaceKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpaceKeyword_DO();

void init_WorkshopAcousticSpaceKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpaceKeyword_DO, "WorkshopAcousticSpaceKeyword_DO", 4, "Keyword applied to AcousticSpace linked refs.");
    atexit_atonexit(atexit_WorkshopAcousticSpaceKeyword_DO);
}
}   // namespace ns_init_WorkshopAcousticSpaceKeyword_DO

// @f4 0x1429b9d10  shared/misc/Workshop.cpp:160
namespace ns_init_WorkshopAcousticSpace_DO {
extern unsigned char WorkshopAcousticSpace_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAcousticSpace_DO();

void init_WorkshopAcousticSpace_DO()
{
    BGSDefaultObject_ctor(WorkshopAcousticSpace_DO, "WorkshopAcousticSpace_DO", 0x13, "Acoustic Space to place when workshop pieces indicate they should create one.");
    atexit_atonexit(atexit_WorkshopAcousticSpace_DO);
}
}   // namespace ns_init_WorkshopAcousticSpace_DO

// @f4 0x1429b9d50  shared/misc/Workshop.cpp:5643
extern unsigned char Workshop_WorkshopAllowFreeBuild_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopAllowFreeBuild_DO();

void init_Workshop_WorkshopAllowFreeBuild_DO()
{
    BGSDefaultObject_ctor(Workshop_WorkshopAllowFreeBuild_DO, "WorkshopAllowFreeBuild_DO", 4, "Keyword to indicate that the Workshop where this keyword is found allows for free building.");
    atexit_atonexit(atexit_Workshop_WorkshopAllowFreeBuild_DO);
}

// @f4 0x1429b9d90  shared/misc/Workshop.cpp:515
namespace ns_init_WorkshopAlwaysShowIcon {
extern unsigned char WorkshopAlwaysShowIcon[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopAlwaysShowIcon();

void init_WorkshopAlwaysShowIcon()
{
    BGSDefaultObject_ctor(WorkshopAlwaysShowIcon, "WorkshopAlwaysShowIcon", 4, "Icon should be shown even if it doesn't pass conditions, goes on Recipe/Constructable object");
    atexit_atonexit(atexit_WorkshopAlwaysShowIcon);
}
}   // namespace ns_init_WorkshopAlwaysShowIcon

// @f4 0x1429b9dd0  shared/misc/Workshop.cpp:156
namespace ns_init_WorkshopArmorRackKeyword_DO {
extern unsigned char WorkshopArmorRackKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopArmorRackKeyword_DO();

void init_WorkshopArmorRackKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopArmorRackKeyword_DO, "WorkshopArmorRackKeyword_DO", 4, "Workshop actors with this keyword are Armor Racks/Mannequins.");
    atexit_atonexit(atexit_WorkshopArmorRackKeyword_DO);
}
}   // namespace ns_init_WorkshopArmorRackKeyword_DO

// @f4 0x1429b9e10  shared/misc/Workshop.cpp:6313
namespace ns_init_Workshop_WorkshopBlockInteractionKeyword {
extern unsigned char Workshop_WorkshopBlockInteractionKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopBlockInteractionKeyword();

void init_Workshop_WorkshopBlockInteractionKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopBlockInteractionKeyword, "WorkshopBlockInteractionKeyword", 4, "Keyword to indicate that player interaction with the item in Workshop is blocked.");
    atexit_atonexit(atexit_Workshop_WorkshopBlockInteractionKeyword);
}
}   // namespace ns_init_Workshop_WorkshopBlockInteractionKeyword

// @f4 0x1429b9e50  shared/misc/Workshop.cpp:5008
namespace ns_init_Workshop_WorkshopContainerLinkKeyword {
extern unsigned char Workshop_WorkshopContainerLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopContainerLinkKeyword();

void init_Workshop_WorkshopContainerLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopContainerLinkKeyword, "WorkshopContainerLink", 4, "Keyword to link a workshop to its container of components.");
    atexit_atonexit(atexit_Workshop_WorkshopContainerLinkKeyword);
}
}   // namespace ns_init_Workshop_WorkshopContainerLinkKeyword

// @f4 0x1429b9e90  shared/misc/Workshop.cpp:16863
namespace ns_init_WorkshopEditorPowerGridKeywordObject {
extern unsigned char WorkshopEditorPowerGridKeywordObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopEditorPowerGridKeywordObject();

void init_WorkshopEditorPowerGridKeywordObject()
{
    BGSDefaultObject_ctor(WorkshopEditorPowerGridKeywordObject, "WorkshopEditorPowerGridLink", 4, "Keyword used to link Workshop Power Connectors together in the editor.");
    atexit_atonexit(atexit_WorkshopEditorPowerGridKeywordObject);
}
}   // namespace ns_init_WorkshopEditorPowerGridKeywordObject

// @f4 0x1429b9ed0  shared/misc/Workshop.cpp:5064
namespace ns_init_Workshop_WorkshopHideHappinessBarAVObject {
extern unsigned char Workshop_WorkshopHideHappinessBarAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopHideHappinessBarAVObject();

void init_Workshop_WorkshopHideHappinessBarAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopHideHappinessBarAVObject, "WorkshopHideHappinessBarAVObject", 0x62, "Actor Value used on Workshop references to hide the Happiness bar if nonzero.");
    atexit_atonexit(atexit_Workshop_WorkshopHideHappinessBarAVObject);
}
}   // namespace ns_init_Workshop_WorkshopHideHappinessBarAVObject

// @f4 0x1429b9f10  shared/misc/Workshop.cpp:1883
namespace ns_init_WorkshopIconWire {
extern unsigned char WorkshopIconWire[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopIconWire();

void init_WorkshopIconWire()
{
    BGSDefaultObject_ctor(WorkshopIconWire, "WorkshopIconWire", 4, "Keyword for wire art object");
    atexit_atonexit(atexit_WorkshopIconWire);
}
}   // namespace ns_init_WorkshopIconWire

// @f4 0x1429b9f50  shared/misc/Workshop.cpp:4460
namespace ns_init_WorkshopIgnoreNonRefOccupiedSnapPoint {
extern unsigned char WorkshopIgnoreNonRefOccupiedSnapPoint[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopIgnoreNonRefOccupiedSnapPoint();

void init_WorkshopIgnoreNonRefOccupiedSnapPoint()
{
    BGSDefaultObject_ctor(WorkshopIgnoreNonRefOccupiedSnapPoint, "WorkshopIgnoreNonRefOccupiedSnapPoint", 0x62, "If nonzero, when we check the reference for occupied snap points ignore non-reference collisions.");
    atexit_atonexit(atexit_WorkshopIgnoreNonRefOccupiedSnapPoint);
}
}   // namespace ns_init_WorkshopIgnoreNonRefOccupiedSnapPoint

// @f4 0x1429b9f90  shared/misc/Workshop.cpp:5002
namespace ns_init_Workshop_WorkshopItemDeleteOnlyList {
extern unsigned char Workshop_WorkshopItemDeleteOnlyList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemDeleteOnlyList();

void init_Workshop_WorkshopItemDeleteOnlyList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemDeleteOnlyList, "WorkshopItemDeleteOnlyList", 0x5e, "FormList of items whose refs can only be deleted in workshop edit mode.");
    atexit_atonexit(atexit_Workshop_WorkshopItemDeleteOnlyList);
}
}   // namespace ns_init_Workshop_WorkshopItemDeleteOnlyList

// @f4 0x1429b9fd0  shared/misc/Workshop.cpp:4999
namespace ns_init_Workshop_WorkshopItemKeyword {
extern unsigned char Workshop_WorkshopItemKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemKeyword();

void init_Workshop_WorkshopItemKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemKeyword, "WorkshopItem", 4, "Keyword to signify a placed workshop item.");
    atexit_atonexit(atexit_Workshop_WorkshopItemKeyword);
}
}   // namespace ns_init_Workshop_WorkshopItemKeyword

// @f4 0x1429ba010  shared/misc/Workshop.cpp:5055
namespace ns_init_Workshop_WorkshopItemPlaceFailSound {
extern unsigned char Workshop_WorkshopItemPlaceFailSound[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopItemPlaceFailSound();

void init_Workshop_WorkshopItemPlaceFailSound()
{
    BGSDefaultObject_ctor(Workshop_WorkshopItemPlaceFailSound, "WorkshopItemPlaceFailSound", 0x84, "Default sound played when an item can not be placed.");
    atexit_atonexit(atexit_Workshop_WorkshopItemPlaceFailSound);
}
}   // namespace ns_init_Workshop_WorkshopItemPlaceFailSound

// @f4 0x1429ba050  shared/misc/Workshop.cpp:4996
namespace ns_init_Workshop_WorkshopKeyword {
extern unsigned char Workshop_WorkshopKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopKeyword();

void init_Workshop_WorkshopKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopKeyword, "Workshop", 4, "Keyword to signify workshop activator.");
    atexit_atonexit(atexit_Workshop_WorkshopKeyword);
}
}   // namespace ns_init_Workshop_WorkshopKeyword

// @f4 0x1429ba090  shared/misc/Workshop.cpp:11890
namespace ns_init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword {
extern unsigned char Workshop_WorkshopLinkedBuildAreaEdgeKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword();

void init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedBuildAreaEdgeKeyword, "WorkshopLinkedBuildAreaEdgeKeyword", 4, "Buildable area edge references are linked to a workshop using this keyword.");
    atexit_atonexit(atexit_Workshop_WorkshopLinkedBuildAreaEdgeKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLinkedBuildAreaEdgeKeyword

// @f4 0x1429ba0d0  shared/misc/Workshop.cpp:5030
namespace ns_init_Workshop_WorkshopLinkedPrimitiveKeyword {
extern unsigned char Workshop_WorkshopLinkedPrimitiveKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLinkedPrimitiveKeyword();

void init_Workshop_WorkshopLinkedPrimitiveKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLinkedPrimitiveKeyword, "WorkshopLinkedPrimitiveKeyword", 4, "Link one or more Primitive references to a workshop reference using this keyword to define the extents of the workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopLinkedPrimitiveKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLinkedPrimitiveKeyword

// @f4 0x1429ba110  shared/misc/Workshop.cpp:5005
namespace ns_init_Workshop_WorkshopLocationLinkKeyword {
extern unsigned char Workshop_WorkshopLocationLinkKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLocationLinkKeyword();

void init_Workshop_WorkshopLocationLinkKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationLinkKeyword, "WorkshopLocationLink", 4, "Keyword to link a location with a workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopLocationLinkKeyword);
}
}   // namespace ns_init_Workshop_WorkshopLocationLinkKeyword

// @f4 0x1429ba150  shared/misc/Workshop.cpp:5028
extern unsigned char Workshop_WorkshopLocationShareResourcesKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopLocationShareResourcesKeyword();

void init_Workshop_WorkshopLocationShareResourcesKeyword()
{
    BGSDefaultObject_ctor(Workshop_WorkshopLocationShareResourcesKeyword, "WorkshopLocationShareResourcesKeyword", 4, "Keyword to link a location to another one so that their workshop containers share resources.");
    atexit_atonexit(atexit_Workshop_WorkshopLocationShareResourcesKeyword);
}

// @f4 0x1429ba190  shared/misc/Workshop.cpp:7030
namespace ns_init_Workshop_WorkshopMenuRootFormList {
extern unsigned char Workshop_WorkshopMenuRootFormList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMenuRootFormList();

void init_Workshop_WorkshopMenuRootFormList()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMenuRootFormList, "WorkshopMenuRootFormList_DO", 0x5e, "Formatted form list of keywords and other lists used to build the workshop menu keyword hierarchy.");
    atexit_atonexit(atexit_Workshop_WorkshopMenuRootFormList);
}
}   // namespace ns_init_Workshop_WorkshopMenuRootFormList

// @f4 0x1429ba1d0  shared/misc/Workshop.cpp:5061
namespace ns_init_Workshop_WorkshopMissingFoodAVObject {
extern unsigned char Workshop_WorkshopMissingFoodAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingFoodAVObject();

void init_Workshop_WorkshopMissingFoodAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingFoodAVObject, "WorkshopMissingFoodAVObject", 0x62, "Actor Value used to indicate a Workshop has missing food resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingFoodAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingFoodAVObject

// @f4 0x1429ba210  shared/misc/Workshop.cpp:5063
namespace ns_init_Workshop_WorkshopMissingSafetyAVObject {
extern unsigned char Workshop_WorkshopMissingSafetyAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingSafetyAVObject();

void init_Workshop_WorkshopMissingSafetyAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingSafetyAVObject, "WorkshopMissingSafetyAVObject", 0x62, "Actor Value used to indicate a Workshop has missing safety resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingSafetyAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingSafetyAVObject

// @f4 0x1429ba250  shared/misc/Workshop.cpp:5062
namespace ns_init_Workshop_WorkshopMissingWaterAVObject {
extern unsigned char Workshop_WorkshopMissingWaterAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopMissingWaterAVObject();

void init_Workshop_WorkshopMissingWaterAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopMissingWaterAVObject, "WorkshopMissingWaterAVObject", 0x62, "Actor Value used to indicate a Workshop has missing water resources.");
    atexit_atonexit(atexit_Workshop_WorkshopMissingWaterAVObject);
}
}   // namespace ns_init_Workshop_WorkshopMissingWaterAVObject

// @f4 0x1429ba290  shared/misc/Workshop.cpp:1884
namespace ns_init_WorkshopNewDLC05List {
extern unsigned char WorkshopNewDLC05List[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNewDLC05List();

void init_WorkshopNewDLC05List()
{
    BGSDefaultObject_ctor(WorkshopNewDLC05List, "WorkshopNewDLC05_DO", 0x5e, "Workshop category keywords that we want to indicate are new in DLC05, even if they originate in Fallout4.esm");
    atexit_atonexit(atexit_WorkshopNewDLC05List);
}
}   // namespace ns_init_WorkshopNewDLC05List

// @f4 0x1429ba2d0  shared/misc/Workshop.cpp:4450
namespace ns_init_WorkshopNoRepairKeyword_DO {
extern unsigned char WorkshopNoRepairKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNoRepairKeyword_DO();

void init_WorkshopNoRepairKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoRepairKeyword_DO, "WorkshopNoRepairKeyword_DO", 4, "Keyword indicating that this reference cannot be repaired.");
    atexit_atonexit(atexit_WorkshopNoRepairKeyword_DO);
}
}   // namespace ns_init_WorkshopNoRepairKeyword_DO

// @f4 0x1429ba310  shared/misc/Workshop.cpp:4451
namespace ns_init_WorkshopNoScrapKeyword_DO {
extern unsigned char WorkshopNoScrapKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopNoScrapKeyword_DO();

void init_WorkshopNoScrapKeyword_DO()
{
    BGSDefaultObject_ctor(WorkshopNoScrapKeyword_DO, "WorkshopNoScrapKeyword_DO", 4, "Keyword indicating that this reference cannot be scrapped.");
    atexit_atonexit(atexit_WorkshopNoScrapKeyword_DO);
}
}   // namespace ns_init_WorkshopNoScrapKeyword_DO

// @f4 0x1429ba350  shared/misc/Workshop.cpp:4455
namespace ns_init_WorkshopOverrideXBoundMaxAV {
extern unsigned char WorkshopOverrideXBoundMaxAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXBoundMaxAV();

void init_WorkshopOverrideXBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMaxAV, "WorkshopOverrideXBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum X bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideXBoundMaxAV

// @f4 0x1429ba390  shared/misc/Workshop.cpp:4454
namespace ns_init_WorkshopOverrideXBoundMinAV {
extern unsigned char WorkshopOverrideXBoundMinAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXBoundMinAV();

void init_WorkshopOverrideXBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXBoundMinAV, "WorkshopOverrideXBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum X bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideXBoundMinAV

// @f4 0x1429ba3d0  shared/misc/Workshop.cpp:4453
namespace ns_init_WorkshopOverrideXYBoundAV {
extern unsigned char WorkshopOverrideXYBoundAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideXYBoundAV();

void init_WorkshopOverrideXYBoundAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideXYBoundAV, "WorkshopOverrideXYBoundAV", 0x62, "Actor Value used to override BOTH the XY bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideXYBoundAV);
}
}   // namespace ns_init_WorkshopOverrideXYBoundAV

// @f4 0x1429ba410  shared/misc/Workshop.cpp:4457
namespace ns_init_WorkshopOverrideYBoundMaxAV {
extern unsigned char WorkshopOverrideYBoundMaxAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideYBoundMaxAV();

void init_WorkshopOverrideYBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMaxAV, "WorkshopOverrideYBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Y bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideYBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideYBoundMaxAV

// @f4 0x1429ba450  shared/misc/Workshop.cpp:4456
namespace ns_init_WorkshopOverrideYBoundMinAV {
extern unsigned char WorkshopOverrideYBoundMinAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideYBoundMinAV();

void init_WorkshopOverrideYBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideYBoundMinAV, "WorkshopOverrideYBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Y bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideYBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideYBoundMinAV

// @f4 0x1429ba490  shared/misc/Workshop.cpp:4459
namespace ns_init_WorkshopOverrideZBoundMaxAV {
extern unsigned char WorkshopOverrideZBoundMaxAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideZBoundMaxAV();

void init_WorkshopOverrideZBoundMaxAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMaxAV, "WorkshopOverrideZBoundMaxAV", 0x62, "Actor Value used to override ONLY the maximum Z bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideZBoundMaxAV);
}
}   // namespace ns_init_WorkshopOverrideZBoundMaxAV

// @f4 0x1429ba4d0  shared/misc/Workshop.cpp:4458
namespace ns_init_WorkshopOverrideZBoundMinAV {
extern unsigned char WorkshopOverrideZBoundMinAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopOverrideZBoundMinAV();

void init_WorkshopOverrideZBoundMinAV()
{
    BGSDefaultObject_ctor(WorkshopOverrideZBoundMinAV, "WorkshopOverrideZBoundMinAV", 0x62, "Actor Value used to override ONLY the minimum Z bound of an item being snapped, for use in the intersection test.");
    atexit_atonexit(atexit_WorkshopOverrideZBoundMinAV);
}
}   // namespace ns_init_WorkshopOverrideZBoundMinAV

// @f4 0x1429ba510  shared/misc/Workshop.cpp:5024
namespace ns_init_Workshop_WorkshopPenetrationMaterialTypes {
extern unsigned char Workshop_WorkshopPenetrationMaterialTypes[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPenetrationMaterialTypes();

void init_Workshop_WorkshopPenetrationMaterialTypes()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPenetrationMaterialTypes, "WorkshopPenetrationMaterialTypes", 0x5e, "List of material types that workshop items with a Sink Depth can sink into.");
    atexit_atonexit(atexit_Workshop_WorkshopPenetrationMaterialTypes);
}
}   // namespace ns_init_Workshop_WorkshopPenetrationMaterialTypes

// @f4 0x1429ba550  shared/misc/Workshop.cpp:5019
extern unsigned char Workshop_WorkshopPlacementWaterAllowedAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPlacementWaterAllowedAV();

void init_Workshop_WorkshopPlacementWaterAllowedAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterAllowedAV, "WorkshopPlacementWaterAllowedAV", 0x62, "Actor Value to indicate a workshop item may be placed in water. Absence of this or WorkshopPlacementWaterOnly means it may not be placed in water.");
    atexit_atonexit(atexit_Workshop_WorkshopPlacementWaterAllowedAV);
}

// @f4 0x1429ba590  shared/misc/Workshop.cpp:5018
namespace ns_init_Workshop_WorkshopPlacementWaterOnlyAV {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyAV[]; // src: PDB 1.10.155 (WorkshopPlacementWaterOnlyAV)
extern const char str_WorkshopPlacementWaterOnlyAV[];    // "WorkshopPlacementWaterOnlyAV"
extern const char str_Actor_Value_to_indicate_a_workshop_item[];    // "Actor Value to indicate a workshop item can only be placed in water."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_atonexit(__int64 func); // src: PDB 1.10.155 (atexit)
void atexit_Workshop_WorkshopPlacementWaterOnlyAV(void); // src: PDB 1.10.155 (dynamic atexit destructor for 'WorkshopPlacementWaterOnlyAV')

// dynamic initializer for 'WorkshopPlacementWaterOnlyAV'  // src: PDB 1.10.155
__int64 init_Workshop_WorkshopPlacementWaterOnlyAV()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopPlacementWaterOnlyAV, str_WorkshopPlacementWaterOnlyAV, 0x62, str_Actor_Value_to_indicate_a_workshop_item);
    return atexit_atonexit((__int64)atexit_Workshop_WorkshopPlacementWaterOnlyAV);
}
}   // namespace ns_init_Workshop_WorkshopPlacementWaterOnlyAV

// @f4 0x1429ba5d0  shared/misc/Workshop.cpp:5022
namespace ns_init_Workshop_WorkshopPlacementWaterOnlyTerrainAV {
extern unsigned char Workshop_WorkshopPlacementWaterOnlyTerrainAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV();

void init_Workshop_WorkshopPlacementWaterOnlyTerrainAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopPlacementWaterOnlyTerrainAV, "WorkshopPlacementTerrainOnlyAV", 0x62, "Actor Value to indicate a workshop item can only be placed on terrain.");
    atexit_atonexit(atexit_Workshop_WorkshopPlacementWaterOnlyTerrainAV);
}
}   // namespace ns_init_Workshop_WorkshopPlacementWaterOnlyTerrainAV

// @f4 0x1429ba610  shared/misc/Workshop.cpp:5045
namespace ns_init_Workshop_WorkshopRatingBeds {
extern unsigned char Workshop_WorkshopRatingBeds[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingBeds();

void init_Workshop_WorkshopRatingBeds()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingBeds, "WorkshopRatingBedsKey", 4, "Keyword to link workshop beds rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingBeds);
}
}   // namespace ns_init_Workshop_WorkshopRatingBeds

// @f4 0x1429ba650  shared/misc/Workshop.cpp:5033
namespace ns_init_Workshop_WorkshopRatingFood {
extern unsigned char Workshop_WorkshopRatingFood[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingFood();

void init_Workshop_WorkshopRatingFood()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingFood, "WorkshopRatingFoodKey", 4, "Keyword to link workshop food rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingFood);
}
}   // namespace ns_init_Workshop_WorkshopRatingFood

// @f4 0x1429ba690  shared/misc/Workshop.cpp:5035
namespace ns_init_Workshop_WorkshopRatingHappiness {
struct WorkshopRatingKey;
struct WorkshopRatingDefault;

extern WorkshopRatingKey Workshop_WorkshopRatingHappiness;
extern const WorkshopRatingDefault str_Keyword_to_link_workshop_happiness_ratin;

typedef void (*CleanupCallback)();
void atexit_Workshop_WorkshopRatingHappiness();
void BGSDefaultObject_ctor(WorkshopRatingKey* setting, const char* name, uint8_t type,
                  const WorkshopRatingDefault* initialValue);
int atexit_atonexit(CleanupCallback callback);

int init_Workshop_WorkshopRatingHappiness()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopRatingHappiness, "WorkshopRatingHappinessKey", 4, &str_Keyword_to_link_workshop_happiness_ratin);
    return atexit_atonexit(atexit_Workshop_WorkshopRatingHappiness);
}
}   // namespace ns_init_Workshop_WorkshopRatingHappiness

// @f4 0x1429ba6d0  shared/misc/Workshop.cpp:5037
namespace ns_init_Workshop_WorkshopRatingPopulation {
extern unsigned char Workshop_WorkshopRatingPopulation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingPopulation();

void init_Workshop_WorkshopRatingPopulation()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPopulation, "WorkshopRatingPopulationKey", 4, "Keyword to link workshop population rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingPopulation);
}
}   // namespace ns_init_Workshop_WorkshopRatingPopulation

// @f4 0x1429ba710  shared/misc/Workshop.cpp:5043
namespace ns_init_Workshop_WorkshopRatingPower {
extern unsigned char Workshop_WorkshopRatingPower[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingPower();

void init_Workshop_WorkshopRatingPower()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingPower, "WorkshopRatingPowerKey", 4, "Keyword to link workshop power rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingPower);
}
}   // namespace ns_init_Workshop_WorkshopRatingPower

// @f4 0x1429ba750  shared/misc/Workshop.cpp:5039
namespace ns_init_Workshop_WorkshopRatingSafety {
extern unsigned char Workshop_WorkshopRatingSafety[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingSafety();

void init_Workshop_WorkshopRatingSafety()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingSafety, "WorkshopRatingSafetyKey", 4, "Keyword to link workshop safety rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingSafety);
}
}   // namespace ns_init_Workshop_WorkshopRatingSafety

// @f4 0x1429ba790  shared/misc/Workshop.cpp:5041
namespace ns_init_Workshop_WorkshopRatingWater {
extern unsigned char Workshop_WorkshopRatingWater[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopRatingWater();

void init_Workshop_WorkshopRatingWater()
{
    BGSDefaultObject_ctor(Workshop_WorkshopRatingWater, "WorkshopRatingWaterKey", 4, "Keyword to link workshop water rating with a location.");
    atexit_atonexit(atexit_Workshop_WorkshopRatingWater);
}
}   // namespace ns_init_Workshop_WorkshopRatingWater

// @f4 0x1429ba7d0  shared/misc/Workshop.cpp:5015
namespace ns_init_Workshop_WorkshopResourceObjectAV {
extern unsigned char Workshop_WorkshopResourceObjectAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceObjectAV();

void init_Workshop_WorkshopResourceObjectAV()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceObjectAV, "WorkshopResourceObjectAV", 0x62, "Actor Value used to indicate an item is a Workshop Resource Object.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceObjectAV);
}
}   // namespace ns_init_Workshop_WorkshopResourceObjectAV

// @f4 0x1429ba810  shared/misc/Workshop.cpp:5066
namespace ns_init_Workshop_WorkshopResourceProvisionerAVObject {
extern unsigned char Workshop_WorkshopResourceProvisionerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceProvisionerAVObject();

void init_Workshop_WorkshopResourceProvisionerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceProvisionerAVObject, "WorkshopResourceProvisionerAVObject", 0x62, "Actor Value used for a provisioner in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceProvisionerAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceProvisionerAVObject

// @f4 0x1429ba850  shared/misc/Workshop.cpp:5067
namespace ns_init_Workshop_WorkshopResourceScavengerAVObject {
extern unsigned char Workshop_WorkshopResourceScavengerAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceScavengerAVObject();

void init_Workshop_WorkshopResourceScavengerAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceScavengerAVObject, "WorkshopResourceScavengerAVObject", 0x62, "Actor Value used for a scavenger in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceScavengerAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceScavengerAVObject

// @f4 0x1429ba890  shared/misc/Workshop.cpp:5071
namespace ns_init_Workshop_WorkshopResourceVendorArmorAVObject {
extern unsigned char Workshop_WorkshopResourceVendorArmorAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorArmorAVObject();

void init_Workshop_WorkshopResourceVendorArmorAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorArmorAVObject, "WorkshopResourceVendorArmorAVObject", 0x62, "Actor Value used for an armor vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorArmorAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorArmorAVObject

// @f4 0x1429ba8d0  shared/misc/Workshop.cpp:5073
namespace ns_init_Workshop_WorkshopResourceVendorBarAVObject {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorBarAVObject;
extern void atexit_Workshop_WorkshopResourceVendorBarAVObject();
void BGSDefaultObject_ctor(ActorValue*, const char*, uint8_t, const char*);
int atexit_atonexit(void (*)());

int init_Workshop_WorkshopResourceVendorBarAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorBarAVObject, "WorkshopResourceVendorBarAVObject", 0x62,
                  "Actor Value used for a bar vendor in Workshop.");
    return atexit_atonexit(atexit_Workshop_WorkshopResourceVendorBarAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorBarAVObject

// @f4 0x1429ba910  shared/misc/Workshop.cpp:5069
namespace ns_init_Workshop_WorkshopResourceVendorClinicAVObject {
struct NamedStatic;
struct NamedStaticInfo;
extern NamedStatic Workshop_WorkshopResourceVendorClinicAVObject;
extern const NamedStaticInfo str_Actor_Value_used_for_a_clinic_vendor_in;

void BGSDefaultObject_ctor(NamedStatic* object, const char* name, uint8_t kind, const NamedStaticInfo* info);
void atexit_Workshop_WorkshopResourceVendorClinicAVObject();                   // its exit-time destructor
int  atexit_atonexit(void (*function)()); // atexit

// Start-up initialiser: constructs the static object named "WorkshopResourceVendorClinicAVObject" and registers
// its destructor to run at exit.
void init_Workshop_WorkshopResourceVendorClinicAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorClinicAVObject, "WorkshopResourceVendorClinicAVObject", 0x62, &str_Actor_Value_used_for_a_clinic_vendor_in);
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorClinicAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorClinicAVObject

// @f4 0x1429ba950  shared/misc/Workshop.cpp:5070
namespace ns_init_Workshop_WorkshopResourceVendorClothingAVObject {
extern unsigned char Workshop_WorkshopResourceVendorClothingAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorClothingAVObject();

void init_Workshop_WorkshopResourceVendorClothingAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorClothingAVObject, "WorkshopResourceVendorClothingAVObject", 0x62, "Actor Value used for a clothing vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorClothingAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorClothingAVObject

// @f4 0x1429ba990  shared/misc/Workshop.cpp:5068
extern unsigned char Workshop_WorkshopResourceVendorGeneralAVObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopResourceVendorGeneralAVObject();

void init_Workshop_WorkshopResourceVendorGeneralAVObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopResourceVendorGeneralAVObject, "WorkshopResourceVendorGeneralAVObject", 0x62, "Actor Value used for a general vendor in Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopResourceVendorGeneralAVObject);
}

// @f4 0x1429ba9d0  shared/misc/Workshop.cpp:5072
namespace ns_init_Workshop_WorkshopResourceVendorWeaponsAVObject {
struct ActorValue;
extern ActorValue Workshop_WorkshopResourceVendorWeaponsAVObject;

void BGSDefaultObject_ctor(ActorValue* value, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*cleanup)());
void atexit_Workshop_WorkshopResourceVendorWeaponsAVObject();

int init_Workshop_WorkshopResourceVendorWeaponsAVObject()
{
    BGSDefaultObject_ctor(&Workshop_WorkshopResourceVendorWeaponsAVObject, "WorkshopResourceVendorWeaponsAVObject", 0x62,
                  "Actor Value used for a weapons vendor in Workshop.");
    return atexit_atonexit(atexit_Workshop_WorkshopResourceVendorWeaponsAVObject);
}
}   // namespace ns_init_Workshop_WorkshopResourceVendorWeaponsAVObject

// @f4 0x1429baa10  shared/misc/Workshop.cpp:4447
namespace ns_init_WorkshopScrappableKeyword {
extern unsigned char WorkshopScrappableKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopScrappableKeyword();

void init_WorkshopScrappableKeyword()
{
    BGSDefaultObject_ctor(WorkshopScrappableKeyword, "WorkshopScrappableKeyword", 4, "Keyword indicating a constructible object represents a scrap list.");
    atexit_atonexit(atexit_WorkshopScrappableKeyword);
}
}   // namespace ns_init_WorkshopScrappableKeyword

// @f4 0x1429baa50  shared/misc/Workshop.cpp:5059
namespace ns_init_Workshop_WorkshopSplineObject {
extern unsigned char Workshop_WorkshopSplineObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Workshop_WorkshopSplineObject();

void init_Workshop_WorkshopSplineObject()
{
    BGSDefaultObject_ctor(Workshop_WorkshopSplineObject, "WorkshopSplineObject", 0x35, "The Bendable Spline used as wire for Workshop.");
    atexit_atonexit(atexit_Workshop_WorkshopSplineObject);
}
}   // namespace ns_init_Workshop_WorkshopSplineObject

// @f4 0x1429baa90  shared/misc/Workshop.cpp:448
namespace ns_init_WorkshopStackedItemParentObject {
extern unsigned char WorkshopStackedItemParentObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopStackedItemParentObject();

void init_WorkshopStackedItemParentObject()
{
    BGSDefaultObject_ctor(WorkshopStackedItemParentObject, "WorkshopStackedItemParentObject", 4, "Items that are stacked on other items are linked with this keyword.");
    atexit_atonexit(atexit_WorkshopStackedItemParentObject);
}
}   // namespace ns_init_WorkshopStackedItemParentObject

// @f4 0x1429baad0  shared/misc/Workshop.cpp:4462
namespace ns_init_WorkshopStacksWhenSnappedAV {
extern unsigned char WorkshopStacksWhenSnappedAV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopStacksWhenSnappedAV();

void init_WorkshopStacksWhenSnappedAV()
{
    BGSDefaultObject_ctor(WorkshopStacksWhenSnappedAV, "WorkshopStacksWhenSnappedAV", 0x62, "If nonzero, a workshop item with this actor value stacks onto the reference it snaps to.");
    atexit_atonexit(atexit_WorkshopStacksWhenSnappedAV);
}
}   // namespace ns_init_WorkshopStacksWhenSnappedAV

// @f4 0x1429bab10  shared/misc/Workshop.cpp:1907
namespace ns_init_PowerUtils_WorkshopStartPoweredOffObject {
extern unsigned char PowerUtils_WorkshopStartPoweredOffObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_WorkshopStartPoweredOffObject();

void init_PowerUtils_WorkshopStartPoweredOffObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOffObject, "WorkshopStartPoweredOffObject", 4, "Items with this keyword on them will start in a Powered Off state when placed.");
    atexit_atonexit(atexit_PowerUtils_WorkshopStartPoweredOffObject);
}
}   // namespace ns_init_PowerUtils_WorkshopStartPoweredOffObject

// @f4 0x1429bab50  shared/misc/Workshop.cpp:1906
namespace ns_init_PowerUtils_WorkshopStartPoweredOnObject {
extern unsigned char PowerUtils_WorkshopStartPoweredOnObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerUtils_WorkshopStartPoweredOnObject();

void init_PowerUtils_WorkshopStartPoweredOnObject()
{
    BGSDefaultObject_ctor(PowerUtils_WorkshopStartPoweredOnObject, "WorkshopStartPoweredOnObject", 4, "Items with this keyword on them will start in a Powered On state when placed.");
    atexit_atonexit(atexit_PowerUtils_WorkshopStartPoweredOnObject);
}
}   // namespace ns_init_PowerUtils_WorkshopStartPoweredOnObject
