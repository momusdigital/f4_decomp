// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <stdlib.h>
#include <type_traits>
#include <new>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "types/BSNavmeshWaypoint.h"

// @f4 0x140018810  shared/ai/BGSProcedureRange.cpp:1895
namespace ns_BGSProcedureRangeExecState_AddInvalidWaypoint {
// src: PC_PDB_2019 0x140018810

struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocatorFunctor(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocatorFunctor, capacity, sizeof(T));
        if (index == (uint32_t)-1)
            return 0;
        return (T*)data + index;
    }

    void Add(const T& item)
    {
        T* added = AddUninitialized();
        if (added != 0)
            *added = item;
    }
};

template <class T, class U>
struct ArrayEqualFunctor
{
    ArrayEqualFunctor() {}
};

template <class T, class Compare, class Allocator, class U>
uint32_t Find(const BSTArray<T, Allocator>& array, const U& item, uint32_t startIndex, const Compare& compare);

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        float fRange;
        float fTime;
        NiPoint3 Position;
        unsigned short usTriangleIndex;
        unsigned int uiFlags;

        WaypointRecord() {}

        WaypointRecord(float range, float time, float ax, float ay, float az, unsigned short tri, unsigned int fl)
            : fTime(time), fRange(range), Position(ax, ay, az), usTriangleIndex(tri), uiFlags(fl) {}
    };

    void AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime);

    uint8_t unk00[0x60];
    BSTArray<WaypointRecord, BSTArrayHeapAllocator> InvalidWaypoints;
};

void BGSProcedureRangeExecState::AddInvalidWaypoint(const BSNavmeshWaypoint& arWaypoint, float afCurrentTime)
{
    float x = arWaypoint.Position.x;
    float y = arWaypoint.Position.y;
    float z = arWaypoint.Position.z;
    unsigned short triangleIndex = arWaypoint.usTriangleIndex;
    unsigned int flags = arWaypoint.uiFlags;

    uint32_t index;
    {
        WaypointRecord wpr;
        wpr.fRange = -FLT_MAX;
        wpr.fTime = afCurrentTime;
        wpr.Position.x = x;
        wpr.Position.y = y;
        wpr.Position.z = z;
        wpr.usTriangleIndex = triangleIndex;
        wpr.uiFlags = flags;

        index = Find(InvalidWaypoints, wpr, 0, ArrayEqualFunctor<WaypointRecord, WaypointRecord>());
    }

    if (index == (uint32_t)-1)
    {
        WaypointRecord* added = InvalidWaypoints.AddUninitialized();
        if (added != 0)
        {
            new (added) WaypointRecord(-FLT_MAX, afCurrentTime, x, y, z, triangleIndex, flags);
        }
    }
}
}   // namespace ns_BGSProcedureRangeExecState_AddInvalidWaypoint

// @f4 0x14001cd50  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BGSProcedureRangeExecState {
struct WaypointRecordPoint
{
    WaypointRecordPoint& operator=(const WaypointRecordPoint& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BGSProcedureRangeExecState
{
public:
    struct WaypointRecord
    {
        uint32_t unk00;
        uint32_t unk04;
        WaypointRecordPoint kPoint;
        uint16_t unk14;
        uint32_t unk18;
    };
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

// src: PC_PDB_2019 0x14001cd50
template <>
template <>
bool BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>::CopyTo<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>(BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>& arDestArray) const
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
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(BGSProcedureRangeExecState::WaypointRecord)))
        {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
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
}   // namespace ns_BSTArray_CopyTo_BGSProcedureRangeExecState

// @f4 0x14001e930
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParamList {
    ParamList() { flag = false; }

    ParamArray array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParamList  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>::BGSProcedureTyped();

// @f4 0x140020f40  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_RangeLeaderInfo {
// The deleter a hash map of actor handles to range-leader records is visited with: each record is destroyed (its
// follower array gives its block back) and its memory returned to the main heap; the visit goes on.
// Names from the PDB (src: PDB 1.10.155): BSContainer::HashMapDeleter, ForEachResult and its values, RangeLeaderInfo
// with FollowersA, the pointer handle types with iBits, MemoryManager::UpdateInitState (in a comment).
// BSTArrayHeapAllocator::Deallocate and MemoryManager::Deallocate are bound by name; the array's base destructors are
// called by placeholder as include/ BSTArray.h says. The other types are private stand-ins until include/ has them.

extern MemoryManager MemoryManager_Instance_cbuffer;   // the main heap
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialization state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);   // MemoryManager::UpdateInitState (src: PDB 1.10.155)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

// A BSTArray over the heap allocator; only its teardown is modelled.
template <class T>
struct BSTArray
{
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};


// src: PDB 1.10.155 (member)
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: PDB 1.10.155 (type and member names)
class RangeLeaderInfo
{
public:
    uint8_t                            unknown000[0x8];
    BSTArray<BSPointerHandle<Actor> >  FollowersA;   // 08
};

namespace BSContainer {

// src: PDB 1.10.155
enum ForEachResult
{
    Stop,
    Continue,
    SkipChildren
};

// src: PDB 1.10.155
template <class Key, class Value>
class HashMapDeleter
{
public:
    ForEachResult operator()(const Key& key, Value item);
};

}

template <>
BSContainer::ForEachResult BSContainer::HashMapDeleter<BSPointerHandle<Actor>, RangeLeaderInfo*>::operator()(
    const BSPointerHandle<Actor>&, RangeLeaderInfo* item)
{
    if (item)
    {
        item->~RangeLeaderInfo();
        GetMemoryManager().Deallocate(item, false);
    }
    return Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_RangeLeaderInfo

// @f4 0x140021c40  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_MovementMessageUpdateRequestImmediate(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x140021ca0  bscore/BSTArray.inl:584
struct Outer {
    uint64_t* data;
    uint32_t count;
    uint32_t f12;
    BSTArrayBase array;
};

struct Item {
    uint32_t a, b, c, d, e;
    uint16_t f;
    uint16_t pad;
    uint32_t g;
};

uint32_t BSTArray_Add_BGSProcedureRangeExecState(Outer* self, Item* src)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x1c);
    if (idx != 0xFFFFFFFFu) {
        Item* slot = &((Item*)self->data)[idx];
        if (slot) {
            slot->a = src->a;
            slot->b = src->b;
            slot->c = src->c;
            slot->d = src->d;
            slot->e = src->e;
            slot->f = src->f;
            slot->g = src->g;
        }
    }
    return idx;
}

// @f4 0x140021d30  bscore/BSTArray.inl:584
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_Add_BGSProcedureRange(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}

// @f4 0x1400241b0  bscore/BSTArray.inl:1486
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);

void BSTArray_InitialReserve_BGSProcedureRangeExecState(void* self, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x10, &functor, count, 0x1c);
}

// @f4 0x140024230  bscore/BSTArray.inl:745
struct Arr {
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(void*, void*, void*, uint32_t, uint32_t, uint32_t);
void BSPathingNode_ctor_2(void*, void*);

bool BSTArray_BSPathingNode_BSTArrayHeapAllocator_Insert(Arr* self, uint32_t index, void* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    bool ok = BSTArrayBase_InsertUninitialized(&self->base, &functor, self->data, self->capacity, index, 0x48);
    if (ok) {
        void* p = (char*)self->data + (uint64_t)index * 72;
        if (p)
            BSPathingNode_ctor_2(p, value);
    }
    return ok;
}

// @f4 0x140025040  bscore/bstevent.h:131
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink {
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
void BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_RegisterSink

// @f4 0x140025e50  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BGSProcedureRangeExecState {
struct BGSProcedureRangeExecState_WaypointRecord;  // BGSProcedureRangeExecState::WaypointRecord
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSProcedureRangeExecState::WaypointRecord, BSTArrayHeapAllocator>
struct BGSProcedureRangeExecState_WaypointRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSProcedureRangeExecState_WaypointRecordArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 28  /* sizeof(BGSProcedureRangeExecState::WaypointRecord) */);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSProcedureRangeExecState
