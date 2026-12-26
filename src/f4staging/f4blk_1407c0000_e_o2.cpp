// src/f4staging/f4blk_1407c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407ce0c0
namespace f4m_1407ce0c0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_1407ce0c0(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_1407ce0c0

// @f4 0x1407ce130
namespace f4m_1407ce130 {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void FUN_1407cbac0(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void FUN_1407ce130(void* a1, void* a2, void* a3, void* a4, TargetRef ref)
{
    FUN_1407cbac0(a2, a3, a4, (char*)ref.m_pTarget + 0x20);
}
}   // namespace f4m_1407ce130

// @f4 0x1407ce170
namespace f4m_1407ce170 {
struct EntryNode_1407ce170 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1407ce170* apEntry);
extern "C" void FUN_1400051e0(void* apQueue, EntryNode_1407ce170* apEntry);

struct QueueSlot_1407ce170 {
    EntryNode_1407ce170* pHead;
    EntryNode_1407ce170** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1407ce170* apEntry) {
        FUN_1400051e0(this, apEntry);
    }
};

struct BucketQueue_1407ce170 {
    QueueSlot_1407ce170 Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1407ce170* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_1407ce170 {
    uint64_t aHeader[1216];
    BucketQueue_1407ce170 CancelQueue;

    void CancelEntry(EntryNode_1407ce170* apEntry);
};

// src: PC_PDB_2019 0x1407ce170
void EntryDBBase_1407ce170::CancelEntry(EntryNode_1407ce170* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_1407ce170

// @f4 0x1407ce1c0
namespace f4m_1407ce1c0 {
// src: PC_PDB_2019 0x1407ce1c0
namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits;
}

namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
    };

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <class Traits>
    class __declspec(align(256)) EntryDBBase
    {
    protected:
        void EmptyLoadQueue();
    };

    template <class Traits>
    class EntryDB :
        public IEntryDB,
        public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        virtual void CancelLoads();
    };

    // src: PC_PDB_2019 0x1407ce1c0
    template <>
    void EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::CancelLoads()
    {
        EmptyLoadQueue();
    }
}
}   // namespace f4m_1407ce1c0

// @f4 0x1407ce1d0
namespace f4m_1407ce1d0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_1407ce1d0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_1407ce1d0

// @f4 0x1407ce320
namespace f4m_1407ce320 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void FUN_1407ce320(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace f4m_1407ce320

// @f4 0x1407ce360
namespace f4m_1407ce360 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void FUN_1407ce360(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace f4m_1407ce360

// @f4 0x1407ce420
namespace f4m_1407ce420 {
// FUN_1407ce420: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1407ce420(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_1407ce420(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_1407ce420

// @f4 0x1407ce640
namespace f4m_1407ce640 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(char* heap, int* state);
void* FUN_141b0efd0(char* heap, size_t size, uint32_t alignment, bool flag);
void FUN_141b6cfb0(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* FUN_1407ce640(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        FUN_141b6cfb0(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_1407ce640

// @f4 0x1407ce6c0
namespace f4m_1407ce6c0 {
extern "C" void* FUN_141b6f0e0(void* p0);
extern "C" void* FUN_1407ce730(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407ce6c0(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407ce6c0[2];
    return FUN_1407ce730(static_cast<char*>(a0) + 0x100, a1,
                 FUN_141b6f0e0(&resolved_1407ce6c0[0]), a2, a3, a4);
}
}   // namespace f4m_1407ce6c0

// @f4 0x1407ce730
namespace f4m_1407ce730 {
struct FUN_1407ce730_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1407cc070(void* table, void* key, void* create);
void* FUN_1407cdd40(void* table, void* key);
void* FUN_1407cc400(void* table, void* key, void* args);
void  FUN_1407cf1a0();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_1407cda10(void** slot, void* value);
int   FUN_1407ce8a0(FUN_1407ce730_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_1407ce730(FUN_1407ce730_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1407cc070(&owner->table, key, (void*)&FUN_1407cf1a0);
    }
    else
    {
        entry = FUN_1407cdd40(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_1407cc400(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_1407cda10(slot, 0);
    return FUN_1407ce8a0(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1407ce730

// @f4 0x1407ce840
namespace f4m_1407ce840 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_1407ce730(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_1407ce840(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_1407ce730(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1407ce840

// @f4 0x1407ce8a0
namespace f4m_1407ce8a0 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int FUN_141b6da10(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int FUN_1407cda10(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_1407cbac0(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_1407ce8a0(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_1407cda10(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_1407cbac0(&found, name, extra, &second->field_20);
        FUN_141b6dca0(second);
        FUN_141b41e60(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_1407ce8a0

// @f4 0x1407ce9c0
namespace f4m_1407ce9c0 {
extern "C" void FUN_1407cf420(char*, int, unsigned char);
void FUN_1407ce9c0(char* self, int a) { FUN_1407cf420(self + 0x100, a, 1); }
}   // namespace f4m_1407ce9c0

// @f4 0x1407ce9d0
namespace f4m_1407ce9d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1407d0580(void*);

void FUN_1407ce9d0(Object* apArg1)
{
    FUN_1407d0580(&apArg1->m200);
}
}   // namespace f4m_1407ce9d0

// @f4 0x1407ceae0
namespace f4m_1407ceae0 {
void FUN_1407cc830(void* owner, void* value);

void FUN_1407ceae0(void* owner)
{
    void* saved = owner;
    FUN_1407cc830((char*)owner + 0x2600, &saved);
}
}   // namespace f4m_1407ceae0

// @f4 0x1407ceb00
namespace f4m_1407ceb00 {
extern "C" void FUN_1407cc830(void* target, void** pptr);

struct _1407ceb00_Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct _1407ceb00_Obj {
    uint8_t pad00[0x100];
    _1407ceb00_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407ceb00(_1407ceb00_Obj* self, bool all) {
    if (all) {
        _1407ceb00_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            FUN_1407cc830(&p->target, &ptr);
        }
    } else {
        _1407ceb00_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_1407cc830(&p->target, &ptr);
    }
}
}   // namespace f4m_1407ceb00

// @f4 0x1407ceb80
namespace f4m_1407ceb80 {
void FUN_1407cc830(void* arg0, void* arg1);

void FUN_1407ceb80(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    FUN_1407cc830((char*)p + 0x2600, &local);
}
}   // namespace f4m_1407ceb80

// @f4 0x1407cebc0
namespace f4m_1407cebc0 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1407cc070(char* table, void* key, void (*callback)());
extern void FUN_1407cf1a0();
extern void* FUN_1407cdd40(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1407cc400(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1407cebc0(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1407cc070(&owner->table, key, FUN_1407cf1a0);
    } else {
        entry = FUN_1407cdd40(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1407cc400(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407cebc0

// @f4 0x1407cec80
namespace f4m_1407cec80 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a545b8;
extern SingletonSource DAT_145a545c0;
Singleton* FUN_1407cd060(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407cec80()
{
    if (!DAT_145a545b8)
        DAT_145a545b8 = FUN_1407cd060(&DAT_145a545c0);
}
}   // namespace f4m_1407cec80

// @f4 0x1407cecb0
namespace f4m_1407cecb0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a545b8;
extern SingletonSource DAT_145a545c0;
Singleton* FUN_1407cd060(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407cecb0()
{
    if (!DAT_145a545b8)
        DAT_145a545b8 = FUN_1407cd060(&DAT_145a545c0);
}
}   // namespace f4m_1407cecb0

// @f4 0x1407cece0
namespace f4m_1407cece0 {
class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSTerrainVisibilityData*,
            BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest DAT_1436cb000;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb000);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1407cece0
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1407cece0

// @f4 0x1407ceef0
namespace f4m_1407ceef0 {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* g_145a545b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a545b8) {
        g_145a545b8->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        g_145a545b8 = nullptr;
    }
}
}   // namespace f4m_1407ceef0

// @f4 0x1407cef20
namespace f4m_1407cef20 {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* g_145a545b8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>>>>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a545b8) {
        g_145a545b8->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        g_145a545b8 = nullptr;
    }
}
}   // namespace f4m_1407cef20
