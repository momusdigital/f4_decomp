// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "types/BGSSaveLoadGame.h"

// @f4 0x140109010  bsresource/bsresourcestreamer.h:365
// A 64-byte node of the pool; nodes are chained through next.
struct PoolNode
{
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint64_t data18;
    uint64_t data20;
    uint64_t data28;
    uint64_t data30;
    PoolNode* next;
};

void BSFixedString_operator_assign(uint64_t* destination, const uint64_t* source);

// Per-node record kept in a parallel table: a kind byte and a value.
struct PoolRecord
{
    uint8_t kind;
    uint64_t value;

    void Assign(const PoolRecord& other)
    {
        kind = other.kind;
        BSFixedString_operator_assign(&value, &other.value);
    }
};

struct NodePool
{
    uint8_t header[0x20000];
    PoolNode nodes[0x3010];
    PoolRecord records[1];

    PoolNode* BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out);
};

// Copies the node's record to out, unlinks the node and returns the node that followed it.
PoolNode* NodePool::BSResource_Streamer_AcquireEntry_BSShaderData(PoolNode* node, PoolRecord* out)
{
    PoolNode* following = node->next;
    out->Assign(records[(uint32_t)(node - nodes)]);
    node->next = 0;
    return following;
}

// @f4 0x140109070  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkCellAttachDetachEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add(BSTEventSinkCellAttachDetachEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkCellAttachDetachEvent**>(data)[index]) BSTEventSinkCellAttachDetachEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Add

// @f4 0x1401090d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_LoadingStatusChanged(BSTEventSinkLoadingStatusChanged_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::BSTArray_Add_LoadingStatusChanged(BSTEventSinkLoadingStatusChanged_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLoadingStatusChanged_Event**>(data)[index]) BSTEventSinkLoadingStatusChanged_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_LoadingStatusChanged

// @f4 0x140109130  bscore/BSTArray.inl:584
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESObjectCELL_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}

// @f4 0x140109190  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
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

// @f4 0x1401091f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add {

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x1401091f0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Add

// @f4 0x140109260  bscore/bstlocklessqueue.h:218
struct LockFreeQueue {
    void* items[0x4000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3fff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3fff] = item;
    long tail = writeTail;
    if (items[tail & 0x3fff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3fff]);
    }
}

// @f4 0x140109330  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CellAttachDetachEvent {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCellAttachDetachEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCellAttachDetachEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_CellAttachDetachEvent

// @f4 0x140109370  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLoadingStatusChanged_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLoadingStatusChanged_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LoadingStatusChanged

// @f4 0x1401093b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_AddUninitialized {
struct TESObjectCELL;  // TESObjectCELL
class ScrapHeap;

// BSTArray<TESObjectCELL*, BSScrapArrayAllocator>
struct TESObjectCELLPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELLPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL*));
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401093f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140109430  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESActorBaseUshortArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESActorBase*,ushort>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESActorBase

// @f4 0x140109470  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>
class ScrapHeap;

// BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>
struct NiPointerTESObjectREFRArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401094d0  bsresource/BSResourceEntryDB.h:615
// The record whose member at +0x20 is handed on.
struct Record094d0
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context094d0
{
	void* m_value;  // 00

	~Context094d0() {}
};

void BSMaterialDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BSMaterialDB(Context094d0 a_context, void* a_first, void* a_second, void* a_third, Record094d0* a_record)
{
	BSMaterialDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}

// @f4 0x140109540  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkCellAttachDetachEvent;  // BSTEventSink<CellAttachDetachEvent>

// BSTArray<BSTEventSink<CellAttachDetachEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkCellAttachDetachEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCellAttachDetachEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140109570  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_LoadingStatusChanged {
struct BSTEventSinkLoadingStatusChanged_Event;  // BSTEventSink<LoadingStatusChanged::Event>

// BSTArray<BSTEventSink<LoadingStatusChanged::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLoadingStatusChanged_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLoadingStatusChanged_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_LoadingStatusChanged

// @f4 0x1401095a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Clear {
struct BGSDefaultObject;  // BGSDefaultObject

// BSTArray<BGSDefaultObject*, BSTArrayHeapAllocator>
struct BGSDefaultObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSDefaultObjectPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_Clear

// @f4 0x1401095d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_Clear

// @f4 0x140109600  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Clear {
struct TESObjectCELL;  // TESObjectCELL

// BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>
struct TESObjectCELLPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectCELLPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_Clear

// @f4 0x140109630  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Clear {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectREFRPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_Clear

// @f4 0x140109660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESActorBase {
struct BSTTupleTESActorBaseUshort;  // BSTTuple<TESActorBase*,ushort>

// BSTArray<BSTTuple<TESActorBase*,ushort>, BSTArrayHeapAllocator>
struct BSTTupleTESActorBaseUshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESActorBaseUshortArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESActorBase

// @f4 0x140109690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear {
// BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear: empties a scrap array of counted reference pointers: when it has a buffer, destroys each element
// (releasing its reference), gives the buffer back when asked, and sets the size to 0. The references' objects have
// their BSHandleRefObject part (CommonLibF4 BSHandleRefObject.h: the count in the low 10 bits) at +0x20; the array
// follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); private stand-ins until include/ has them.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};


class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate();   // gives the buffer back to the scrap heap

    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear(bool release);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void ReferenceArray::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(allocator._data);
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        if (abFreeMemory)
            allocator.BSScrapArrayAllocator_Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_Clear

// @f4 0x140109950  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantObjectBlock(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor(apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSDistantObjectBlock

// @f4 0x1401099a0  bsresource/bsresourceentrycache.h:796
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSDistantTreeBlock(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}

// @f4 0x1401099f0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk {
struct Resource;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(Resource* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_BGSTerrainChunk(void*, Resource* apEntry)
{
    if (apEntry)
    {
        BSResource_EntryBase_dtor(apEntry);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSTerrainChunk

// @f4 0x140109a50  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LoadingStatusChanged()
{
}

// @f4 0x140109a60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140109a70  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESObjectCELL_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x140109a80  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESObjectCELL_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140109a90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140109aa0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESActorBase()
{
}

// @f4 0x140109ab0  bscore/BSTArray.inl:1452
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_DestructItems(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}

// @f4 0x140109b20  shared/fileio/TES.h:170
// Does nothing (an empty override or callback).
void AddCellGrassTask_Finish()
{
}

// @f4 0x140109b30  bsmain/BSUtilities.h:163
namespace ns_FloatToInt {
int FloatToIntTruncate(float afFloat)
{
    return (int)afFloat;
}
}   // namespace ns_FloatToInt

// @f4 0x140109b40  bsmain/BSUtilities.h:155
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}

// @f4 0x140109b50  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force {
struct BSFixedString { void* p; ~BSFixedString() throw(); };
void BSFixedString_ctor(BSFixedString*) throw();
struct Info { bool flag; BSFixedString name; Info() throw() : flag(false) { BSFixedString_ctor(&name); } };
struct Clip { char pad[0xc]; unsigned int flags; };
struct Graph { void* BSResource_Streamer_PopMatchingEntry_BSShaderData(Clip*, Info*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(Clip*, Info*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& clip);
};
int Caps::BSResource_EntryDB_BSMaterialDB_DBTraits_Force(Clip* const& arHandle) {
    Clip* c = arHandle;
    int result = 0;
    unsigned int s = c->flags & 0x70000000;
    if (s == 0x10000000 || s == 0x20000000) {
        Mgr* m = &mgr;
        {
            Info info;
            if (m->graph.BSResource_Streamer_PopMatchingEntry_BSShaderData(c, &info)) m->BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(c, &info, 0);
        }
        s = c->flags & 0x70000000;
        if (s != 0x30000000 && s != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Force

// @f4 0x140109c00  bsresource/BSResourceEntryDB.h:754
extern "C" {
void BSFixedString_ctor(uint64_t* scope);
void* BSResource_Streamer_PopMatchingEntry_BSShaderData(void* entries, const void* key, bool* found);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(void* owner, const void* key, bool* found, bool notify);
void BSFixedString_dtor(uint64_t* scope);
}

// src: reasoned name
void RemoveRegisteredEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    BSFixedString_ctor(&state.scope);
    if (BSResource_Streamer_PopMatchingEntry_BSShaderData(owner + 0x100, key, &state.found)) {
        BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(owner, key, &state.found, false);
    }
    BSFixedString_dtor(&state.scope);
}

// @f4 0x140109d10  shared/tesforms/world/TESObjectCELL.h:1272
extern "C" const uint8_t* TESObjectCELL_Get3D(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = TESObjectCELL_Get3D(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}

// @f4 0x140109f40  bsshader/BSShaderManager.h:607
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return BSShaderManager_St[sceneGraphIndex];
}

// @f4 0x140109f50  shared/tesforms/world/TESObjectCELL.h:694
// The object the accessor reads from. Only one access is visible, so only two things about
// the layout are claimed: the flag sits at +0x40, and it is the top bit of a 16-bit flag
// unit whose other seven bits are read elsewhere. A byte-wide unit would shift and be done;
// the shift-then-mask form needs the wider unit.
struct FlagWordOwner
{
    char reserved[0x40];
    unsigned short lowBits : 7;
    unsigned short highBit : 1;
};

// Reads bit 7 of the flag unit at +0x40 and returns it as 0 or 1. Nothing here says whether
// the caller treats that 0 or 1 as a flag, so the answer is left at the width it is read at.
unsigned char TESObjectCELL_GetShowSky(FlagWordOwner* owner)
{
    return owner->highBit;
}

// @f4 0x140109f60  gamebryo/corelibs/nimain/NiTArray.inl:53
struct WordField {
    void* unk00;      // 0x00
    void* unk08;      // 0x08
    uint16_t unk10;   // 0x10
    uint16_t word12;  // 0x12
};

uint16_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_GetSize(WordField* self)
{
    return self->word12;
}

// @f4 0x140109f70  shared/fileio/TES.h:487
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* TES_GetSky(Obj* self) { return self->m_value; }

// @f4 0x140109f80  bscore/bstintrusiverbtree.h:381
extern "C" void* BSTIntrusiveRBTree_Iterate_BSShaderData(void* self);
// src: PC_PDB_2019 0x140109f80
void* BSTIntrusiveRBTree_GetSuccessor_BSShaderData(void* self) { return BSTIntrusiveRBTree_Iterate_BSShaderData(self); }

// @f4 0x140109f90  shared/sky/Sky.h:450
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Sky_GetSun(Object* obj)
{
    return obj->field;
}

// @f4 0x140109fa0  shared/sky/Sun.h:101
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* Sun_GetSunLight(UnkObject* self) {
    return &self->unk38;
}

// @f4 0x140109fb0  game/savegame/BGSSaveLoadGame.h:180
enum SaveLoadThreadFlags { kDisallowChanges = 1 };

// This query uses only the low byte of the thread's save/load flags.
extern __declspec(thread) unsigned char BGSSaveLoadGame_iThreadSpecificFlags;


// src: PC_PDB_2019 0x140109fb0
bool BGSSaveLoadGame::GetThreadAllowChanges() const {
    const bool allowed = (BGSSaveLoadGame_iThreadSpecificFlags & kDisallowChanges) == 0;
    return allowed;
}

// @f4 0x140109fe0  bsshader/BSShaderManager.h:297
extern "C" float BSShaderManager_St_fTimerValues_0[];

float BSShaderManager_GetTimer(int32_t index)
{
    float val = BSShaderManager_St_fTimerValues_0[index];
    return val;
}

// @f4 0x140109ff0  shared/tesforms/world/TESObjectCELL.h:551
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectCELL_GetTransitionCell(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 4);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
