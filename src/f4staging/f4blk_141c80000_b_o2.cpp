// src/f4staging/f4blk_141c80000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include <new>

// @f4 0x141c8b030
namespace f4m_141c8b030 {
extern "C" void *FUN_141b13790(void *pool, unsigned int size);

// src: reasoned name - pops a node from the pool's free list, allocating a fresh 0x400-byte block when the list is empty, and clears the node's link and state fields.
struct PoolStub
{
    unsigned int unk0;
    unsigned int allocated;
    void *unk8;
    void *freeList;

    void *PopFreeNode();
};

void *PoolStub::PopFreeNode()
{
    void *node = this->freeList;

    if (node != 0) {
        this->freeList = *(void **)((char *)node + 0x320);
    } else {
        node = FUN_141b13790(this, 0x400);
        this->allocated += 0x14;
    }

    *(void **)((char *)node + 0x320) = 0;
    *(unsigned int *)((char *)node + 0x3c8) = 0;
    return node;
}
}   // namespace f4m_141c8b030

// @f4 0x141c8b080
namespace f4m_141c8b080 {
uint64_t FUN_141b59dd0(uint64_t, uint64_t);

uint64_t FUN_141c8b080(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    outputValue1 = 0;
    const uint64_t callResult1 = FUN_141b59dd0(value1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t value4 = outputValue1;
    *reinterpret_cast<uint64_t*>(arg2) = value4;
    return callResult1;
}
}   // namespace f4m_141c8b080

// @f4 0x141c8b0b0
namespace f4m_141c8b0b0 {
struct Object;
struct Local20;
struct Local8;
struct Arg1;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	char pad10[0xc];
	unsigned int u1c;
};

struct Local20
{
	unsigned __int64 u0;
};

struct Local8
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Type4_8
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x984];
	unsigned __int64 u990;
	unsigned __int64 u998;
	char pad9a0[0x65c];
	unsigned int uffc;
};

unsigned char FUN_141b59dd0(unsigned __int64, void*, void*);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

void FUN_141c8b0b0(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Local8 kLocal8;
	Local20 kLocal20;
	unsigned __int64 v0 = apThis->u0;
	kLocal20.u0 = 0;
	kLocal8.u0 = 0;
	unsigned char r0 = FUN_141b59dd0(v0, &kLocal8, &kLocal20);
	if ((unsigned char)r0)
	{
	memcpy_s((void*)kLocal8.u0, 0x1000, apThis->p8, 0x1000);
	Type4_8* v1 = apThis->p8;
	unsigned __int64 v2 = kLocal20.u0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	unsigned int v3 = apArg1->u8;
	v1->u8 = v3;
	}
	v1->u990 = v2;
	v1->u998 = auiArg2;
	v1->uffc = 1;
	++apThis->u1c;
	}
}
}   // namespace f4m_141c8b0b0

// @f4 0x141c8b150
namespace f4m_141c8b150 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141c8b150()
{
}
}   // namespace f4m_141c8b150

// @f4 0x141c8b160
namespace f4m_141c8b160 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141c8b160Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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
        Unknown141c8b160Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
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

class UnknownEvent141c8b160;
class Unknown141c8b160;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141c8b160 {
public:
    virtual ~UnknownSink141c8b160();
    virtual int ProcessEvent(const UnknownEvent141c8b160* event, Unknown141c8b160* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141c8b160 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141c8b160*> sinks;
    BSTArray<UnknownSink141c8b160*> pendingRegisters;
    BSTArray<UnknownSink141c8b160*> pendingUnregisters;
    int8_t notifying;

    void FUN_141c8b160(const UnknownEvent141c8b160* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141c8b160::FUN_141c8b160(const UnknownEvent141c8b160* event)
{
    FUN_1400244d0(&lock, nullptr);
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
            if (sink->ProcessEvent(event, this)) {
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
}   // namespace f4m_141c8b160

// @f4 0x141c8b460
namespace f4m_141c8b460 {
void FUN_141b109b0(BSReadWriteLock* apLock) throw();
void FUN_141b10c00(BSReadWriteLock* apLock) throw();

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) throw() : pLock(&arLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock() throw() { if (pLock) FUN_141b10c00(pLock); }
    BSReadWriteLock* pLock;
};

struct CursorPage
{
    void* pPage;
    uint64_t uiPageIndex;

    CursorPage() throw() : pPage(0), uiPageIndex(0) {}
};

struct Cursor
{
    CursorPage PageA[3];
    uint32_t uiPosA[3];
    uint32_t uiDepth;

    Cursor() throw() : uiDepth(0)
    {
        memset(uiPosA, 0, sizeof(uiPosA));
    }

    ~Cursor() throw()
    {
        if (uiDepth) {
            uint32_t i = uiDepth - 1;
            for (;;) {
                PageA[i].uiPageIndex = 0;
                uiPosA[i] = 0;
                uint32_t uiIdx = i;
                --i;
                if (uiIdx == 0)
                    break;
            }
        }
    }
};

struct NOOPFunctor
{
    char pad;
};

struct BPTree
{
    char pad[0x20];
};

struct IndexLayout
{
    BPTree Tr;
    BSReadWriteLock Lock;
};

void FUN_141c850f0(BPTree* apTree, Cursor* apCursor, NOOPFunctor* apFunctor) throw();

void FUN_141c8b460(IndexLayout* self)
{
    BSAutoWriteLock lock(self->Lock);
    {
        Cursor cursor;
        NOOPFunctor functor;
        FUN_141c850f0(&self->Tr, &cursor, &functor);
    }
}
}   // namespace f4m_141c8b460

// @f4 0x141c8b4f0
namespace f4m_141c8b4f0 {
// Does nothing (an empty override or callback).
void FUN_141c8b4f0()
{
}
}   // namespace f4m_141c8b4f0

// @f4 0x141c8b500
namespace f4m_141c8b500 {
struct Obj { char m_pad[1]; };
Obj* FUN_141c8b500(Obj* self) { return (Obj*)((char*)self + 0x2000); }
}   // namespace f4m_141c8b500

// @f4 0x141c8b510
namespace f4m_141c8b510 {
void* FUN_141c8b510(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141c8b510

// @f4 0x141c8b520
namespace f4m_141c8b520 {
void* FUN_141c8b520(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_141c8b520

// @f4 0x141c8b530
namespace f4m_141c8b530 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_141c8b530(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_141c8b530

// @f4 0x141c8b7a0
namespace f4m_141c8b7a0 {
struct EntryDBTraits
{
    uint8_t pad[0x18];
    BSFixedString name;
};

struct BSResourceEntry
{
    void* m0;
};

struct EntryDBBase
{
    uint8_t pad0[0x100];
    void* field100;
    bool FUN_141c8b7a0(unsigned int aPriority, bool abSkipIfBusy);
};

void FUN_141b41ca0(void*);
void FUN_141b41e60(void* object);
BSResourceEntry* FUN_141c8b880(void*, unsigned int, EntryDBTraits&);
bool FUN_140004930(void*, BSResourceEntry*, const EntryDBTraits&, bool);

bool EntryDBBase::FUN_141c8b7a0(unsigned int aPriority, bool abSkipIfBusy)
{
    EntryDBTraits cargs;
    FUN_141b41ca0(&cargs.name);

    BSResourceEntry* entry = FUN_141c8b880((uint8_t*)this + 0x100, aPriority, cargs);
    bool result = entry != nullptr;
    if (result)
    {
        if (!FUN_140004930(this, entry, cargs, abSkipIfBusy))
        {
            entry = FUN_141c8b880((uint8_t*)this + 0x100, aPriority, cargs);
            if (entry != nullptr)
            {
                do
                {
                    if (FUN_140004930(this, entry, cargs, abSkipIfBusy))
                        break;
                    entry = FUN_141c8b880((uint8_t*)this + 0x100, aPriority, cargs);
                } while (entry != nullptr);
            }
        }
    }

    FUN_141b41e60(&cargs.name);
    return result;
}
}   // namespace f4m_141c8b7a0

// @f4 0x141c8baa0
namespace f4m_141c8baa0 {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
};
void FUN_141c8b460(void* apThis);

int FUN_141c8baa0(Object* apThis)
{
	FUN_141c8b460(&apThis->k10);
	return 0;
}
}   // namespace f4m_141c8baa0

// @f4 0x141c8bad0
namespace f4m_141c8bad0 {
struct TrackedTreeObj_141c8bad0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_141c8bad0 {
    uint64_t fields0[2];
    TaggedRBNode_141c8bad0* left;
    TaggedRBNode_141c8bad0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_141c8bad0* obj;

    TaggedRBNode_141c8bad0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141c8bad0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_141c8bad0 {
    uint8_t headerData[0x240490];
    TaggedRBNode_141c8bad0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1400064a0(TaggedRBNode_141c8bad0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_141c8bad0* PruneExpiredTreeNodes_141c8bad0(RBTreeOwner_141c8bad0* owner, TaggedRBNode_141c8bad0** freeList) {
    TaggedRBNode_141c8bad0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_141c8bad0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_141c8bad0* child = cur;
        TaggedRBNode_141c8bad0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_141c8bad0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_1400064a0(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_141c8bad0

// @f4 0x141c8bd40
namespace f4m_141c8bd40 {
namespace BSResource {

struct Entry_141c8bd40 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString_141c8bd40 {
    const char* pData;
};

struct CArgs_141c8bd40 {
    uint64_t f0;
    uint32_t f8;
    uint32_t fc;
    uint32_t f10;
    uint8_t f14;
    BSFixedString_141c8bd40 str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString_141c8bd40* FUN_141b41d40(BSResource::BSFixedString_141c8bd40* dst, const char* src);
BSResource::BSFixedString_141c8bd40* FUN_141b41d70(BSResource::BSFixedString_141c8bd40* dst, const BSResource::BSFixedString_141c8bd40* src);
void FUN_141b41e60(BSResource::BSFixedString_141c8bd40* str);
bool FUN_141c8c400(void* streamer, BSResource::Entry_141c8bd40* entry, uint32_t prio, const BSResource::CArgs_141c8bd40* args);
bool FUN_141c8b7a0(void* db, uint32_t prio, bool flag);
void FUN_140004930(void* db, BSResource::Entry_141c8bd40* entry, const BSResource::CArgs_141c8bd40* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase_141c8bd40 {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry_141c8bd40* apEntry, uint32_t auiPriority, const CArgs_141c8bd40& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141c8bd40
uint32_t EntryDBBase_141c8bd40::QueueToStreamer(const char* apPath, Entry_141c8bd40* apEntry, uint32_t auiPriority, const CArgs_141c8bd40& arArgs) {
    BSFixedString_141c8bd40 tmp;
    BSFixedString_141c8bd40* pTmp = FUN_141b41d40(&tmp, apPath);

    CArgs_141c8bd40 local;
    local.f0 = arArgs.f0;
    local.f8 = arArgs.f8;
    local.fc = arArgs.fc;
    local.f10 = arArgs.f10;
    local.f14 = arArgs.f14;
    FUN_141b41d70(&local.str, pTmp);
    FUN_141b41e60(&tmp);

    uint32_t minPrio = auiPriority ? (auiPriority - 1) : 0;
    uint32_t res = 6;
    while (!FUN_141c8c400(kStreamer, apEntry, auiPriority, &local)) {
        if (!FUN_141c8b7a0(this, minPrio, true)) {
            FUN_140004930(this, apEntry, &local, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    FUN_141b41e60(&local.str);
    return res;
}

} // namespace BSResource
}   // namespace f4m_141c8bd40

// @f4 0x141c8be60
namespace f4m_141c8be60 {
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

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141c8be60(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141c8be60
