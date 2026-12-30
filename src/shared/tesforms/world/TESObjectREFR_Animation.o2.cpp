// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/NiCamera.h"

// @f4 0x140430ae0  shared/tesforms/world/TESObjectREFR_Animation.cpp:95
namespace ns_TESObjectREFR_InitAnimation {
extern "C" {
extern __declspec(thread) int etMemContextS;
}

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct NiNode;

struct NiAVObjectVtable {
    void* slot00[4];
    NiNode* (*getNode)(void* object);
};

struct NiAVObject {
    NiAVObjectVtable* vtable;
};

struct NiNode {
    NiAVObjectVtable* vtable;
};


struct TESObjectREFR;

struct TESObjectREFRVtable {
    void* slot00[143];
    bool (*populateGraphProjectsToLoad)(TESObjectREFR* object, NiNode* node, void* updateData);
    void* slot80[18];
    void** (*getBiped)(TESObjectREFR* object);
};

struct TESObjectREFR {
    TESObjectREFRVtable* vtable;
    unsigned char gap08[8];
    uint32_t iFormFlags;
    unsigned char gap14[6];
    uint8_t cFormType;
    unsigned char gap1b[0x2d];
    IAnimationGraphManagerHolder graphManagerHolder;

protected:
    void InitAnimation(); // src: PC_PDB_2019 0x140430ae0
};

struct NiUpdateData {
    float fTime;
    uint32_t gap04;
    NiCamera* pCamera;
    uint32_t flags;
    uint32_t renderObjects;
    BSTArrayBase fadeNodeDepth;
};

struct AllocFunctor {
    void* vftable;
    void* allocator;
};

struct AllocationContext {
    uint32_t previous;
};

NiAVObject* TESObjectREFR_Get3D(TESObjectREFR* object);
bool TESObjectREFR_GetEditorDead(TESObjectREFR* object);
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(IAnimationGraphManagerHolder* holder);
void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, void* functor, uint32_t count, uint32_t itemSize);
bool IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray(IAnimationGraphManagerHolder* holder, void* updateData);
void BSScrapArrayAllocator_Deallocate(void* allocatorContext);
void BSTArrayBase_dtor(BSTArrayBase* array);
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(IAnimationGraphManagerHolder* holder, bool enable);
bool TESObjectREFR_InitKFAnimation(TESObjectREFR* object, NiNode* node);
void NiAVObject_Update(NiNode* node, NiUpdateData* updateData);
void TESForm_ForceChange(TESObjectREFR* object, uint32_t changeFlags);
bool TESObjectREFR_IsEditorMarker(TESObjectREFR* object);
void TESObjectREFR_ReplaceModel(TESObjectREFR* object);

void TESObjectREFR::InitAnimation()
{
    AllocationContext context;
    uint32_t flags = iFormFlags;
    TESObjectREFR* self = this;
    if (((unsigned char)(flags >> 5) & 1) != 0)
        return;

    NiAVObject* object3D = TESObjectREFR_Get3D(self);
    if (object3D != nullptr)
    {
        NiNode* node = object3D->vtable->getNode(object3D);
        if (node != nullptr && !TESObjectREFR_GetEditorDead(self))
        {
            bool hasGraph = IAnimationGraphManagerHolder_HasAnimationGraphManager(&self->graphManagerHolder);
            NiUpdateData updateData;
            if (!hasGraph)
            {
                context.previous = etMemContextS;
                etMemContextS = 115;

                *(uint64_t*)&updateData = 0;
                *((uint64_t*)&updateData + 1) = 0;
                *(uint32_t*)((unsigned char*)&updateData + 0x10) = 0;
                BSTArrayBase_ctor(&updateData.fadeNodeDepth);

                AllocFunctor functor;
                functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &updateData;
                BSTArrayBase_InitialReserve(&updateData.fadeNodeDepth, &functor, 2, 0x118);

                if (self->vtable->populateGraphProjectsToLoad(self, node, &updateData))
                    hasGraph = IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray(&self->graphManagerHolder, &updateData);

                if (updateData.pCamera != nullptr)
                {
                    size_t count = updateData.fadeNodeDepth.size;
                    if ((uint32_t)count != 0)
                    {
                        uint64_t* targetFlags = (uint64_t*)((unsigned char*)updateData.pCamera + 0x108);
                        do
                        {
                            if (*targetFlags != 0)
                                *targetFlags = 0;
                            targetFlags += 35;
                            --count;
                        } while (count != 0);
                    }
                    BSScrapArrayAllocator_Deallocate(&updateData);
                    updateData.fadeNodeDepth.size = 0;
                }
                BSTArrayBase_dtor(&updateData.fadeNodeDepth);
                etMemContextS = context.previous;
            }

            if (hasGraph)
                IAnimationGraphManagerHolder_SetAnimationGraphTargets(&self->graphManagerHolder, true);

            if (!hasGraph)
            {
                if (TESObjectREFR_InitKFAnimation(self, node))
                    goto forceChange;
            }
            else
            {
                TESObjectREFR* actor = (self->cFormType == 0x41) ? self : nullptr;
                if (actor == nullptr)
                {
                    updateData.pCamera = nullptr;
                    updateData.flags = 0x200;
                    updateData.renderObjects = 0;
                    updateData.fadeNodeDepth.size = 0;
                    updateData.fTime = 0.0f;
                    NiAVObject_Update(node, &updateData);
                }
            }

            if (hasGraph)
            {
        forceChange:
                TESForm_ForceChange(self, 0x10000000);
            }
        }
    }

    void** biped = self->vtable->getBiped(self);
    if (*biped != nullptr && !TESObjectREFR_IsEditorMarker(self))
        TESObjectREFR_ReplaceModel(self);
}
}   // namespace ns_TESObjectREFR_InitAnimation

// @f4 0x1404334f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_Add_BSActiveGraphIfInactiveEvent(BSTEventSinkBSActiveGraphIfInactiveEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSActiveGraphIfInactiveEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSActiveGraphIfInactiveEvent**>(data)[index]) BSTEventSinkBSActiveGraphIfInactiveEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSActiveGraphIfInactiveEvent

// @f4 0x1404335f0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSActiveGraphIfInactiveEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1404338f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSAnimationGraphEvent_RegisterSink {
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
void BSTEventSource_BSAnimationGraphEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_RegisterSink

// @f4 0x140433b90  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSActiveGraphIfInactiveEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_UnregisterSink

// @f4 0x140433d30  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSAnimationGraphEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSAnimationGraphEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSAnimationGraphEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSAnimationGraphEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_UnregisterSink
