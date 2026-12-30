// Functions of bsmusic/BSMusicManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <xlocale>
#include "shared/BSTArrayIterator.h"
#include "shared/PointerEntry.h"
#include "types/BSIMusicType.h"

// @f4 0x142486d40  bsmusic/BSMusicManager.cpp:163
namespace ns_BSMusicEvent_ProcessEvent {
// src: reasoned name

extern unsigned char MESource[];
void* BSTEventSource_BSMusicEvent_Notify(void*, void*);

void* BSMusicEvent_ProcessEvent(char* arEvt)
{
    return BSTEventSource_BSMusicEvent_Notify(MESource, arEvt);
}
}   // namespace ns_BSMusicEvent_ProcessEvent

// @f4 0x142486e40  bsmusic/BSMusicManager.cpp:204
namespace ns_BSMusicManager_KillSDM {
extern "C" void BSTEventSource_BSMusicEvent_UnregisterSink(void* self, void* a);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);
extern "C" void* MESink;
extern "C" char MESource;
extern "C" void* MusicQueue;
extern "C" void* pCurrent_2;
extern "C" uint32_t MusicQueue_HeapArray_iSize;

extern "C" void BSMusicManager_KillSDM()
{
    BSTEventSource_BSMusicEvent_UnregisterSink(&MESource, &MESink);
    if (MusicQueue != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&MusicQueue);
        MusicQueue_HeapArray_iSize = 0;
        pCurrent_2 = nullptr;
        return;
    }
    pCurrent_2 = nullptr;
}
}   // namespace ns_BSMusicManager_KillSDM

// @f4 0x142486ea0  bsmusic/BSMusicManager.cpp:212
namespace ns_BSMusicManager_Reset {
extern uint32_t MusicLock;                  // lock: owning thread
extern uint32_t MusicLock_uiLockCount;                  // lock: lock count
extern BSTArrayHeapAllocator MusicQueue;     // array storage
extern uint32_t MusicQueue_HeapArray_iSize;                  // array size
extern void* pCurrent_2;
extern char MESource[];
extern char MESink[];

void BSSpinLock_Lock(uint32_t* lock, const char* name);
void BSTEventSource_BSMusicEvent_UnregisterSink(void* target, void* source);
void BSMusicManager_InitSDM();

void BSMusicManager_Reset()
{
    BSSpinLock_Lock(&MusicLock, 0);
    BSTEventSource_BSMusicEvent_UnregisterSink(MESource, MESink);
    if (MusicQueue.data)
    {
        MusicQueue.Deallocate();
        MusicQueue_HeapArray_iSize = 0;
    }
    pCurrent_2 = 0;
    BSMusicManager_InitSDM();

    uint32_t expected = MusicLock_uiLockCount;
    uint32_t count = expected - 1;
    if (count == 0)
    {
        MusicLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&MusicLock_uiLockCount, count, expected);
    }
    else
    {
        _InterlockedDecrement((long*)&MusicLock_uiLockCount);
    }
}
}   // namespace ns_BSMusicManager_Reset

// @f4 0x1424871e0  bsmusic/BSMusicManager.cpp:221
extern void* pCurrent_2;

void* BSMusicManager_QCurrentMusic()
{
    return pCurrent_2;
}

// @f4 0x1424871f0  bsmusic/BSMusicManager.cpp:171
struct TrackPriorityCompareFunctor_operator_call_Item
{
    uint8_t unk00[0xc];
    uint8_t priority; // 0x0c
};

// Reasoned: orders items by priority (higher first; a missing item first, a missing other last).
struct TrackPriorityCompareFunctor_operator_call_Compare
{
    bool TrackPriorityCompareFunctor_operator_call(const TrackPriorityCompareFunctor_operator_call_Item* a, const TrackPriorityCompareFunctor_operator_call_Item* b) const;
};

bool TrackPriorityCompareFunctor_operator_call_Compare::TrackPriorityCompareFunctor_operator_call(const TrackPriorityCompareFunctor_operator_call_Item* a, const TrackPriorityCompareFunctor_operator_call_Item* b) const
{
    if (!a)
        return true;
    if (!b)
        return false;
    return a->priority > b->priority ? true : false;
}

// @f4 0x1424875a0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSMusicEvent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1424875f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSMusicEvent {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkBSMusicEventPtrArray& arArray, BSTEventSinkBSMusicEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSMusicEvent

// @f4 0x142487640  bscore/bstpriorityqueue.h:131
namespace ns_BSTPriorityQueue_Find_BSMusicManager {
struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

extern "C" bool BSTPriorityQueue_Find_BSMusicManager(Cls* self, void** arFunctor)
{
    uint32_t count = self->size;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** items = self->data;
            void** k = static_cast<void**>(*arFunctor);
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(items) + off);
            if (*k == item) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace ns_BSTPriorityQueue_Find_BSMusicManager

// @f4 0x1424876a0  bscore/bstpriorityqueue.h:138
struct TrackPriorityFindLambda
{
    void** m_ptr;   // 0x00
};

struct MusicPriorityHeap
{
    void** m_data;       // 0x00
    int unk08;           // 0x08
    int unk0c;           // 0x0c
    unsigned int m_size; // 0x10
};

// src: PC_PDB_2019 0x1424876a0 (BSTPriorityQueue::Find)
bool BSTPriorityQueue_Find_BSMusicManager_2(MusicPriorityHeap* self, const TrackPriorityFindLambda* arFunctor, void** arElement)
{
    unsigned int numElements = self->m_size;
    unsigned int index = (unsigned int)-1;
    unsigned int i = 0;
    while (i < numElements)
    {
        if (index != (unsigned int)-1)
            break;
        if (*arFunctor->m_ptr == self->m_data[i])
            index = i;
        ++i;
    }
    bool found = index != (unsigned int)-1;
    if (found)
    {
        *arElement = self->m_data[index];
    }
    return found;
}

// @f4 0x142487710  bscore/bstbinaryheap.inl:239
namespace ns_BSTBinaryHeap_FindImpl_BSIMusicType {
struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool BSTBinaryHeap_FindImpl(Cls* self, void** arFunctor, void** arElement)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t off = i;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void** data = self->data;
            void* val = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(data) + off);
            if (*reinterpret_cast<void**>(*arFunctor) == val) {
                idx = i;
            }
            ++i;
            off += 8;
        } while (i < count);
    }
    bool found = idx != 0xFFFFFFFF;
    if (found) {
        void** data = self->data;
        *arElement = data[idx];
    }
    return found;
}
}   // namespace ns_BSTBinaryHeap_FindImpl_BSIMusicType

// @f4 0x142487780  bscore/bstbinaryheap.inl:396
// A dynamic array of pointers: the allocator block, its capacity, and the live element count.
struct PointerArray {
    BSTArrayHeapAllocator alloc;  // block at 0x00, capacity at 0x08
    uint32_t size;                // 0x10
};

// Index of the element equal to the pointer held in *key, or -1 when it is absent.
int BSTBinaryHeap_FindInHeap(PointerArray* list, void* const* const* key)
{
    int index = -1;
    for (uint32_t i = 0; i < list->size; ++i) {
        if (index != -1)
            break;
        if (**key == ((void**)list->alloc.data)[i])
            index = (int)i;
    }
    return index;
}

// @f4 0x1424877d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSMusicEvent_ArrayEqualFunctor {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSMusicEvent>*, BSTEventSink<BSMusicEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSMusicEventEqualFunctor {
    bool operator()(const BSTEventSinkBSMusicEvent* a, const BSTEventSinkBSMusicEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& arArray, BSTEventSinkBSMusicEvent*& arValue, BSTEventSinkBSMusicEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSMusicEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSMusicEvent_ArrayEqualFunctor

// @f4 0x142487830  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSMusicEvent {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSMusicEventPtrArray& arArray, BSTEventSinkBSMusicEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSMusicEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSMusicEvent

// @f4 0x142487890  bscore/bstbinaryheap.inl:172
namespace ns_BSTBinaryHeap_RemoveAtImpl_BSIMusicType {
class BSIMusicType;

namespace InternalBinaryHeapAlg
{
    // src: PC_PDB_2019 (InternalBinaryHeapAlg::FindFunctor<T>: matches one item)
    template <class T>
    struct FindFunctor
    {
        bool operator()(const T& arCandidate) const { return arCandidate == rItem; }

        const T& rItem;
    };
}

namespace
{
    // src: PC_PDB_2019 (the music tracks' priority order)
    struct TrackPriorityCompareFunctor
    {
    };
}

// src: PC_PDB_2019 (BSTBinaryHeap<T, Compare, Allocator>: a heap kept in a BSTArray)
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Allocator, public BSTArrayBase
{
};

typedef BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator> MusicTypeHeap;

void BSTBinaryHeap_MoveDown_BSIMusicType(MusicTypeHeap* apHeap, unsigned int auiIndex) throw();   // BSTBinaryHeap<...>::MoveDown (the heap is its first parameter)

// BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor>::RemoveAtImpl<FindFunctor<BSIMusicType*>> (the heap is its
// first parameter): removes the first item the functor matches by moving the last item into its place; true when one
// was removed.
// src: PC_PDB_2019 0x142487890
bool BSTBinaryHeap_RemoveAtImpl_BSIMusicType(MusicTypeHeap* apHeap, const InternalBinaryHeapAlg::FindFunctor<BSIMusicType*>& arFunctor)
{
    bool bRemoved = false;
    unsigned int uiSize = apHeap->size;
    for (unsigned int i = 0; i < uiSize; ++i)
    {
        BSIMusicType** pItems = static_cast<BSIMusicType**>(apHeap->data);
        if (arFunctor(pItems[i]))
        {
            const unsigned int uiLast = --uiSize;
            if (i == uiLast)
                apHeap->size = uiLast;
            else
            {
                BSIMusicType*& rRemoved = pItems[i];
                BSIMusicType*& rLast = pItems[uiLast];
                BSIMusicType* const pRemoved = rRemoved;
                rRemoved = rLast;
                rLast = pRemoved;
                --apHeap->size;
                BSTBinaryHeap_MoveDown_BSIMusicType(apHeap, i);
            }
            bRemoved = true;
            uiSize = apHeap->size;
            i = uiSize;
        }
    }
    return bRemoved;
}
}   // namespace ns_BSTBinaryHeap_RemoveAtImpl_BSIMusicType

// @f4 0x142487910  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_ctor

// @f4 0x142487930  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_ctor {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSIMusicType_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_ctor

// @f4 0x1424879b0  bscore/bstbinaryheap.inl:42
namespace ns_BSTBinaryHeap_ctor_BSIMusicType {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTBinaryHeap_ctor_BSIMusicType(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTBinaryHeap_ctor_BSIMusicType

// @f4 0x142487a10  bscore/bstbinaryheap.h:143
namespace ns_BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_ctor {
// BSTArray<BSIMusicType *,BSTArrayHeapAllocator> held by the default binary heap.  src: PDB 1.10.155
struct MusicTypeArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// The allocator functor passed to BSTArrayBase::InitialReserve.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: PDB 1.10.155
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTDefaultBinaryHeap<BSIMusicType *,TrackPriorityCompareFunctor>::BSTDefaultBinaryHeap  // src: PDB 1.10.155
MusicTypeArray* BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_ctor(MusicTypeArray* array, unsigned int aiReserveSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &array->allocator;
    BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 8);
    return array;
}
}   // namespace ns_BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_ctor

// @f4 0x142487a80  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSMusicEvent_ctor {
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
struct LockedLists142487A80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists142487A80();
};

// Starts unlocked with empty lists.
LockedLists142487A80::LockedLists142487A80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSMusicEvent_ctor

// @f4 0x142487af0  bscore/bstpriorityqueue.h:91
namespace ns_BSTPriorityQueue_ctor_BSIMusicType {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTPriorityQueue_ctor_BSIMusicType(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTPriorityQueue_ctor_BSIMusicType

// @f4 0x142487b70  bsmusic/BSMusicManager.cpp:133
namespace ns_NoMusic_ctor {
struct NoMusic
{
	void** pVtable;
	char pad08[0x4];
	unsigned char ucPriority;
};
extern void* NoMusic_vftable[];
void BSIMusicType_ctor(NoMusic* apThis);

NoMusic* NoMusic_ctor(NoMusic* apThis)
{
	BSIMusicType_ctor(apThis);
	apThis->pVtable = NoMusic_vftable;
	apThis->ucPriority = 0x64;
	return apThis;
}
}   // namespace ns_NoMusic_ctor

// @f4 0x142487ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMusicEventPtrArray::BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_dtor

// @f4 0x142487be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_dtor {
struct BSIMusicType;  // BSIMusicType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSIMusicType_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSIMusicTypePtrArray::BSTArray_BSIMusicType_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_dtor

// @f4 0x142487c40  bscore/bstbinaryheap.inl:48
namespace ns_BSTBinaryHeap_dtor_BSIMusicType {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTBinaryHeap_dtor_BSIMusicType();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTBinaryHeap_dtor_BSIMusicType()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTBinaryHeap_dtor_BSIMusicType

// @f4 0x142487c80
namespace ns_BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTDefaultBinaryHeap_BSIMusicType_TrackPriorityCompareFunctor_dtor

// @f4 0x142487cd0
namespace ns_BSTEventSource_BSMusicEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSMusicEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSMusicEvent_dtor

// @f4 0x142487d70
namespace ns_BSTPriorityQueue_dtor_BSIMusicType {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTPriorityQueue_dtor_BSIMusicType();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTPriorityQueue_dtor_BSIMusicType()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTPriorityQueue_dtor_BSIMusicType

// @f4 0x142487e50
namespace ns_BSTEventSink_BSMusicEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSMusicEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSMusicEvent>* object, unsigned int flags)
{
    object->BSTEventSink<BSMusicEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_BSMusicEvent_scalar_deleting_dtor

// @f4 0x142487ea0
namespace ns_MusicEventSink_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct BSMusicEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UBSMusicEvent@@@@)
template <>
class BSTEventSink<BSMusicEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVMusicEventSink@?A0x82383a1f@@; in an anonymous namespace in the original)
class MusicEventSink : public BSTEventSink<BSMusicEvent> {
public:
    virtual ~MusicEventSink() {}
};

// src: RTTI (slot 0 of MusicEventSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MusicEventSink* object, unsigned int flags)
{
    object->MusicEventSink::~MusicEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MusicEventSink_scalar_deleting_dtor

// @f4 0x142487ef0
namespace ns_NoMusic_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSIMusicType_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NoMusic_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIMusicType_dtor(apArg1, apArg2);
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
}   // namespace ns_NoMusic_scalar_deleting_dtor

// @f4 0x142487f50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSMusicEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSMusicEventPtrArray::Add(BSTEventSinkBSMusicEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSMusicEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSMusicEvent**>(data)[index]) BSTEventSinkBSMusicEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_Add

// @f4 0x142487fb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_Add {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSIMusicType* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSIMusicTypePtrArray::Add(BSIMusicType* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSIMusicType*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSIMusicType**>(data)[index]) BSIMusicType*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_Add

// @f4 0x142488010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMusicEvent {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSMusicEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSMusicEvent

// @f4 0x142488050  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_AddUninitialized {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSIMusicTypePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSIMusicType*));
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424880a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSMusicEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1424880d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_Clear {
struct BSIMusicType;  // BSIMusicType

// BSTArray<BSIMusicType*, BSTArrayHeapAllocator>
struct BSIMusicTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSIMusicTypePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_Clear

// @f4 0x142488100  bscore/bstpriorityqueue.h:177
namespace ns_BSTPriorityQueue_Clear_BSIMusicType {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTPriorityQueue_Clear_BSIMusicType(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTPriorityQueue_Clear_BSIMusicType

// @f4 0x142488140  bscore/bstbinaryheap.inl:304
// src: REASONED; Clears the array and optionally frees its storage.
void BSTBinaryHeap_ClearImpl_BSIMusicType(void* array, bool releaseStorage) {
    if (static_cast<BSTArrayHeapAllocator*>(array)->data) {
        if (releaseStorage) {
            static_cast<BSTArrayHeapAllocator*>(array)->Deallocate();
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}

// @f4 0x142488180  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSIMusicType_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x142488190  bsmusic/BSMusicManager.cpp:137
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To4(uint32_t* fields) {
    fields[18] = 0x4;
}

// @f4 0x1424881a0  bsmusic/BSMusicManager.cpp:136
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To2(uint32_t* fields) {
    fields[18] = 0x2;
}

// @f4 0x1424881b0  bsmusic/BSMusicManager.cpp:135
// src: REASONED sets the field to the observed constant.
void SetDwordAt48To1(uint32_t* fields) {
    fields[18] = 0x1;
}

// @f4 0x1424881c0  bsmusic/BSMusicManager.cpp:134
// Does nothing (an empty override or callback).
void NoMusic_DoUpdate()
{
}

// @f4 0x1424881d0  bsmusic/BSIMusicType.h:102
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BSIMusicType_Finish(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s3();
    return;
}

// @f4 0x1424881e0  bscore/BSTArray.inl:481
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_GetAt {
// BSTArray_BSIMusicType_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_BSIMusicType_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_BSIMusicType_BSTArrayHeapAllocator_GetAt(uint32_t aiIndex)
{
    return &data[aiIndex];
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_GetAt

// @f4 0x1424881f0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSIMusicType_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSIMusicType_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSIMusicType_BSTArrayHeapAllocator_InitialReserve

// @f4 0x142488230  bscore/bstbinaryheap.inl:353
namespace ns_BSTBinaryHeap_MoveDown_BSIMusicType {

namespace {
// Orders music types so the lowest priority value sits on top; an empty slot always rises.
struct TrackPriorityCompareFunctor {
    bool operator()(BSIMusicType* apLeft, BSIMusicType* apRight) const
    {
        if (!apLeft)
            return true;
        if (!apRight)
            return false;
        return apLeft->ucPriority > apRight->ucPriority;
    }
};
}

// PC_PDB_2019 class layout: BSTBinaryHeap<BSIMusicType *,`anonymous namespace'::TrackPriorityCompareFunctor,BSTArrayHeapAllocator>
template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public Compare {
protected:
    uint32_t MoveDown(uint32_t aiIndex);

    BSTArray<T, Allocator> HeapArray;
};

// src: PC_PDB_2019 0x142488230
template <>
uint32_t BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveDown(uint32_t aiIndex)
{
    if (aiIndex >= HeapArray.size / 2)
        return aiIndex;
    char tempBuffer[sizeof(BSIMusicType*)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer));
    uint32_t uiStart = aiIndex;
    while (aiIndex < HeapArray.size / 2) {
        uint32_t uiChild = aiIndex * 2 + 1;
        if (uiChild < HeapArray.size - 1) {
            BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
            if ((*this)(pItems[uiChild], pItems[uiChild + 1]))
                ++uiChild;
        }
        BSIMusicType** pItems = static_cast<BSIMusicType**>(HeapArray.data);
        if ((*this)(pItems[uiChild], *reinterpret_cast<BSIMusicType**>(tempBuffer)))
            break;
        memcpy_s(&pItems[aiIndex], sizeof(BSIMusicType*), &pItems[uiChild], sizeof(BSIMusicType*));
        aiIndex = uiChild;
    }
    if (aiIndex != uiStart)
        memcpy_s(&static_cast<BSIMusicType**>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_BSIMusicType

// @f4 0x142488350  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBSMusicEvent;  // BSTEventSink<BSMusicEvent>

// BSTArray<BSTEventSink<BSMusicEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMusicEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMusicEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSMusicEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x142488380  bscore/bstbinaryheap.inl:313
namespace ns_BSTBinaryHeap_MoveUp_BSIMusicType {
// src: PC_PDB_2019 0x142488380


// TrackPriorityCompareFunctor: whether apLeft comes before apRight in the heap: the higher priority first, and a
// missing track ahead of any other. src: PC_PDB_2019 0x142488380 (its own copy in the image is 0x1424871f0)
namespace
{
    struct TrackPriorityCompareFunctor
    {
        bool operator()(const BSIMusicType* apLeft, const BSIMusicType* apRight) const
        {
            if (apLeft == nullptr)
                return true;
            if (apRight == nullptr)
                return false;
            return apLeft->ucPriority > apRight->ucPriority;
        }
    };
}

// BSTBinaryHeap: the entries of a BSTArray, kept in heap order by TCompare. src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
class BSTBinaryHeap : public TCompare
{
protected:
    unsigned int MoveUp(unsigned int aiIndex);

    BSTArray<T, TAllocator> HeapArray;  // 0x00
};

// Moves the entry at aiIndex up while its parent comes before it, and returns the index the entry ends at.
// The entry is copied aside as raw bytes, the size of one T.
// src: PC_PDB_2019 0x142488380
template <class T, class TCompare, class TAllocator>
unsigned int BSTBinaryHeap<T, TCompare, TAllocator>::MoveUp(unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    uint8_t tempBuffer[sizeof(T)];
    memcpy_s(tempBuffer, sizeof(tempBuffer), &static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer));

    unsigned int origIndex = aiIndex;
    // Q14: `> 0`, not `!= 0`: for the compiler only the greater-than is a condition of its own, so the loop keeps
    // its entry check after the first copy.
    while (aiIndex > 0)
    {
        unsigned int parentIndex = (aiIndex - 1) >> 1;
        if (!(*this)(static_cast<T*>(HeapArray.data)[parentIndex], *reinterpret_cast<T*>(tempBuffer)))
            break;

        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer),
                 &static_cast<T*>(HeapArray.data)[parentIndex], sizeof(tempBuffer));
        aiIndex = parentIndex;
    }

    if (aiIndex != origIndex)
        memcpy_s(&static_cast<T*>(HeapArray.data)[aiIndex], sizeof(tempBuffer), tempBuffer, sizeof(tempBuffer));

    return aiIndex;
}

// The music manager's track heap is the instance the image keeps at this address.
template unsigned int BSTBinaryHeap<BSIMusicType*, TrackPriorityCompareFunctor, BSTArrayHeapAllocator>::MoveUp(unsigned int aiIndex);
}   // namespace ns_BSTBinaryHeap_MoveUp_BSIMusicType

// @f4 0x142488450  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSMusicEvent_Notify {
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

    void BSTEventSource_BSMusicEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSMusicEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSMusicEvent_Notify

// @f4 0x1424887d0  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_BSIMusicType {
struct Handler;

inline void* operator new(size_t, void* where) { return where; }

struct HandlerList {
    bool BSTBinaryHeap_PushImpl_BSIMusicType(Handler* const* handler);
    void BSTBinaryHeap_MoveUp_BSIMusicType(uint32_t index);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends handler and notifies.
bool HandlerList::BSTBinaryHeap_PushImpl_BSIMusicType(Handler* const* arElement) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Handler*));
    if (index != 0xffffffff) {
        new (&static_cast<Handler**>(allocator.data)[index]) Handler*(*arElement);
    }
    bool added = index != 0xffffffff;
    if (added) {
        BSTBinaryHeap_MoveUp_BSIMusicType(index);
    }
    return added;
}
}   // namespace ns_BSTBinaryHeap_PushImpl_BSIMusicType

// @f4 0x1424888c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSMusicEvent_RegisterSink {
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
}   // namespace ns_BSTEventSource_BSMusicEvent_RegisterSink

// @f4 0x142488a80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x142488ae0  bscore/bstbinaryheap.inl:161
namespace ns_BSTBinaryHeap_RemoveImpl {
class BSIMusicType;

// Binary heap of music types ordered by track priority, stored in a heap-allocated array.
struct MusicTypeHeap
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BSIMusicType** Items() const { return static_cast<BSIMusicType**>(allocator.data); }

    void RemoveImpl(BSIMusicType* const& arElement);
};

void BSTBinaryHeap_MoveDown_BSIMusicType(MusicTypeHeap* heap, uint32_t index);

// src: PC_PDB_2019 0x142488ae0
void MusicTypeHeap::RemoveImpl(BSIMusicType* const& arElement)
{
    uint32_t count = base.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (Items()[i] == arElement)
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                base.size = last;
            }
            else
            {
                BSIMusicType*& slot = Items()[i];
                BSIMusicType*& lastSlot = Items()[last];
                BSIMusicType* removed = slot;
                slot = lastSlot;
                lastSlot = removed;
                --base.size;
                BSTBinaryHeap_MoveDown_BSIMusicType(this, i);
            }
            count = base.size;
            i = count;
        }
    }
}
}   // namespace ns_BSTBinaryHeap_RemoveImpl

// @f4 0x142488ba0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSMusicEvent_UnregisterSink {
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

void BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSMusicEvent_UnregisterSink(EventSinkLists* source, void* pSink)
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
            BSTArray_BSTEventSink_BSMusicEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSMusicEvent_UnregisterSink

// @f4 0x142b38510  bsmusic/BSMusicManager.cpp:156
namespace ns_init_MESink {
void atexit_MESink();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object MESink is statically initialised with the `anonymous namespace'::MusicEventSink vtable)
// Registers the exit-time destructor of that `anonymous namespace'::MusicEventSink object.
int RegisterExitDestructor_MusicEventSink()
{
    return atexit_atonexit(atexit_MESink);
}
}   // namespace ns_init_MESink

// @f4 0x142b38520  bsmusic/BSMusicManager.cpp:151
namespace ns_init_MESource {
extern void *volatile MESource;
extern volatile uint32_t MESource_mLock_uiLockCount;
extern char MESource_pSinksA_pBuffer;
extern char MESource_pSinksA_iSize;
extern char MESource_pPendingRegistersA_pBuffer;
extern char MESource_pPendingRegistersA_iSize;
extern char MESource_pPendingUnregistersA_pBuffer;
extern char MESource_pPendingUnregistersA_iSize;
extern bool MESource_cNotifying;
extern char atexit_MESource;

void BSTArrayHeapAllocator_ctor(void *object);
void BSTArrayBase_ctor(void *object);
void atexit_atonexit(void *object);

// src: reasoned name: initializes a group of global engine objects.
void init_MESource() {
  MESource_mLock_uiLockCount = 0;
  (void)MESource;
  BSTArrayHeapAllocator_ctor(&MESource_pSinksA_pBuffer);
  BSTArrayBase_ctor(&MESource_pSinksA_iSize);
  BSTArrayHeapAllocator_ctor(&MESource_pPendingRegistersA_pBuffer);
  BSTArrayBase_ctor(&MESource_pPendingRegistersA_iSize);
  BSTArrayHeapAllocator_ctor(&MESource_pPendingUnregistersA_pBuffer);
  BSTArrayBase_ctor(&MESource_pPendingUnregistersA_iSize);
  MESource_cNotifying = false;
  atexit_atonexit(&atexit_MESource);
}
}   // namespace ns_init_MESource

// @f4 0x142b385a0  bsmusic/BSMusicManager.cpp:146
extern int MusicLock_uiLockCount;

void init_MusicLock()
{
    MusicLock_uiLockCount = 0;
}

// @f4 0x142b385b0  bsmusic/BSMusicManager.cpp:147
namespace ns_init_MusicQueue {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char MusicQueue[];
extern unsigned char MusicQueue_HeapArray_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_MusicQueue();

void init_MusicQueue()
{
    BSTArrayHeapAllocator_ctor(MusicQueue);
    BSTArrayBase_ctor(MusicQueue_HeapArray_iSize);
    {
        StackObj20 tmp;
        tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        tmp.m8 = MusicQueue;
        BSTArrayBase_InitialReserve(MusicQueue_HeapArray_iSize, &tmp, 0, 8);
    }
    atexit_atonexit(atexit_MusicQueue);
}
}   // namespace ns_init_MusicQueue

// @f4 0x142b38610  bsmusic/BSMusicManager.cpp:139
namespace ns_init_NoMusicType {
extern int NoMusicType_eTypeStatus;
extern unsigned char NoMusic_vftable[];
extern unsigned char NoMusicType_ucPriority;
extern unsigned char NoMusicType_TrackHistoryA_pBuffer[];
extern unsigned char NoMusicType_TrackHistoryA_iSize[];
extern unsigned char NoMusicType_TracksA_pBuffer[];
extern unsigned char NoMusicType_TracksA_iSize[];
extern void* NoMusicType;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_NoMusicType();

void init_NoMusicType()
{
    BSTArrayHeapAllocator_ctor(NoMusicType_TrackHistoryA_pBuffer);
    BSTArrayBase_ctor(NoMusicType_TrackHistoryA_iSize);
    BSTArrayHeapAllocator_ctor(NoMusicType_TracksA_pBuffer);
    BSTArrayBase_ctor(NoMusicType_TracksA_iSize);
    NoMusicType = NoMusic_vftable;
    NoMusicType_eTypeStatus = 0;
    NoMusicType_ucPriority = 0x64;
    atexit_atonexit(atexit_NoMusicType);
}
}   // namespace ns_init_NoMusicType

// @f4 0x142c01d70
namespace ns_atexit_MESink {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char BSTEventSink_BSMusicEvent_vftable;
extern void* MESink;

void atexit_MESink()
{
    MESink = &BSTEventSink_BSMusicEvent_vftable;
}
}   // namespace ns_atexit_MESink

// @f4 0x142c01d80
namespace ns_atexit_MESource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MESource;
void BSTEventSource_BSMusicEvent_dtor(void *object);

void atexit_MESource() { BSTEventSource_BSMusicEvent_dtor(&MESource); }
}   // namespace ns_atexit_MESource

// @f4 0x142c01d90
namespace ns_atexit_MusicQueue {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray MusicQueue;
void BSTArray_BSIMusicType_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_MusicQueue()
{
    if (MusicQueue.heap.data) {
        BSTArray_BSIMusicType_BSTArrayHeapAllocator_DestructItems(&MusicQueue, 0, MusicQueue.base.size);
        MusicQueue.heap.Deallocate();
        MusicQueue.base.size = 0;
    }
    BSTArrayBase_dtor(&MusicQueue.base);
    BSTArrayHeapAllocator_dtor(&MusicQueue.heap);
}
}   // namespace ns_atexit_MusicQueue

// @f4 0x142c01df0
extern int NoMusicType_TrackHistoryA_iSize;
extern int NoMusicType_TracksA_iSize;
extern unsigned char BSIMusicType_vftable[];
extern void* NoMusicType;
extern void* NoMusicType_TrackHistoryA_pBuffer;
extern void* NoMusicType_TracksA_pBuffer;
void* BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(void*, int, int);
void* BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems(void*, int, int);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void atexit_NoMusicType()
{
    NoMusicType = BSIMusicType_vftable;
    if (NoMusicType_TracksA_pBuffer != 0)
    {
        BSTArray_BSIMusicTrack_BSTArrayHeapAllocator_DestructItems(&NoMusicType_TracksA_pBuffer, 0, NoMusicType_TracksA_iSize);
        BSTArrayHeapAllocator_Deallocate(&NoMusicType_TracksA_pBuffer);
        NoMusicType_TracksA_iSize = 0;
    }
    BSTArrayBase_dtor(&NoMusicType_TracksA_iSize);
    BSTArrayHeapAllocator_dtor(&NoMusicType_TracksA_pBuffer);
    if (NoMusicType_TrackHistoryA_pBuffer != 0)
    {
        BSTArray_unsigned_int_BSTArrayHeapAllocator_DestructItems(&NoMusicType_TrackHistoryA_pBuffer, 0, NoMusicType_TrackHistoryA_iSize);
        BSTArrayHeapAllocator_Deallocate(&NoMusicType_TrackHistoryA_pBuffer);
        NoMusicType_TrackHistoryA_iSize = 0;
    }
    BSTArrayBase_dtor(&NoMusicType_TrackHistoryA_iSize);
    BSTArrayHeapAllocator_dtor(&NoMusicType_TrackHistoryA_pBuffer);
}
