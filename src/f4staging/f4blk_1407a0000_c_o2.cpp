// src/f4staging/f4blk_1407a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407ac080
namespace f4m_1407ac080 {
// FUN_1407ac080: clears the object's 0x2000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_1407ac080 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_1407ac080 {
    void FUN_1407ac080();

    uint64_t       table[0x400];  // 0
    Bucket_1407ac080 buckets[4];    // 2000
};

void Object_1407ac080::FUN_1407ac080()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_1407ac080

// @f4 0x1407ac0c0
namespace f4m_1407ac0c0 {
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

void FUN_1407ac0c0(Cache* apThis)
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
}   // namespace f4m_1407ac0c0

// @f4 0x1407ac180
namespace f4m_1407ac180 {
// FUN_1407ac180: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_1407ac180(bool releaseBlock);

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

void SlotPool::FUN_1407ac180(bool releaseBlock)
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
}   // namespace f4m_1407ac180

// @f4 0x1407ac3b0
namespace f4m_1407ac3b0 {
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
HeapObject* FUN_1407ac3b0(void* owner, void* argument)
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
}   // namespace f4m_1407ac3b0

// @f4 0x1407ac430
namespace f4m_1407ac430 {
extern "C" void* FUN_141b6f0e0(void* p0);
extern "C" void* FUN_1407ac4a0(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member_1407ac430(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved_1407ac430[2];
    return FUN_1407ac4a0(static_cast<char*>(a0) + 0x100, a1,
                 FUN_141b6f0e0(&resolved_1407ac430[0]), a2, a3, a4);
}
}   // namespace f4m_1407ac430

// @f4 0x1407ac4a0
namespace f4m_1407ac4a0 {
struct FUN_1407ac4a0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1407a8b50(void* table, void* key, void* create);
void* FUN_1407aba60(void* table, void* key);
void* FUN_1407a8ee0(void* table, void* key, void* args);
void  FUN_1407ad0c0();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_1407ab230(void** slot, void* value);
int   FUN_1407ac610(FUN_1407ac4a0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_1407ac4a0(FUN_1407ac4a0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1407a8b50(&owner->table, key, (void*)&FUN_1407ad0c0);
    }
    else
    {
        entry = FUN_1407aba60(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_1407a8ee0(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_1407ab230(slot, 0);
    return FUN_1407ac610(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1407ac4a0

// @f4 0x1407ac5b0
namespace f4m_1407ac5b0 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_1407ac4a0(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_1407ac5b0(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_1407ac4a0(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1407ac5b0

// @f4 0x1407ac610
namespace f4m_1407ac610 {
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
int FUN_1407ab230(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_1407a7010(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_1407ac610(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_1407ab230(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_1407a7010(&found, name, extra, &second->field_20);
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
}   // namespace f4m_1407ac610

// @f4 0x1407ac730
namespace f4m_1407ac730 {
extern "C" void FUN_1407ad370(char*, int, unsigned char);
void FUN_1407ac730(char* self, int a) { FUN_1407ad370(self + 0x100, a, 1); }
}   // namespace f4m_1407ac730

// @f4 0x1407ac740
namespace f4m_1407ac740 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1407ae940(void*);

void FUN_1407ac740(Object* apArg1)
{
    FUN_1407ae940(&apArg1->m200);
}
}   // namespace f4m_1407ac740

// @f4 0x1407ac870
namespace f4m_1407ac870 {
extern "C" void FUN_1407a9d90(void* arg1, void* arg2);

extern "C" void FUN_1407ac870(void* self)
{
    void* ptr = self;
    FUN_1407a9d90((uint8_t*)self + 0x14600, &ptr);
}
}   // namespace f4m_1407ac870

// @f4 0x1407ac890
namespace f4m_1407ac890 {
extern "C" void FUN_1407a9d90(void* target, void** pptr);

struct _1407ac890_Inner {
    uint8_t arr[0x14600];
    uint64_t target;
};

struct _1407ac890_Obj {
    uint8_t pad00[0x100];
    _1407ac890_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407ac890(_1407ac890_Obj* self, bool all) {
    if (all) {
        _1407ac890_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            FUN_1407a9d90(&p->target, &ptr);
        }
    } else {
        _1407ac890_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_1407a9d90(&p->target, &ptr);
    }
}
}   // namespace f4m_1407ac890

// @f4 0x1407ac910
namespace f4m_1407ac910 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void FUN_1407a9d90(char* container, Visitor* visitor);

// FUN_1407ac910: visits the container at offset 0x14700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void FUN_1407ac910(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    FUN_1407a9d90(visitor.target + 0x14600, &visitor);
}
}   // namespace f4m_1407ac910

// @f4 0x1407aca10
namespace f4m_1407aca10 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1407a8b50(char* table, void* key, void (*callback)());
extern void FUN_1407ad0c0();
extern void* FUN_1407aba60(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1407a8ee0(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1407aca10(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1407a8b50(&owner->table, key, FUN_1407ad0c0);
    } else {
        entry = FUN_1407aba60(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1407a8ee0(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407aca10

// @f4 0x1407acb60
namespace f4m_1407acb60 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a077c8;
extern SingletonSource DAT_145a077d0;
Singleton* FUN_1407aa5e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407acb60()
{
    if (!DAT_145a077c8)
        DAT_145a077c8 = FUN_1407aa5e0(&DAT_145a077d0);
}
}   // namespace f4m_1407acb60

// @f4 0x1407acb90
namespace f4m_1407acb90 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a077c8;
extern SingletonSource DAT_145a077d0;
Singleton* FUN_1407aa5e0(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407acb90()
{
    if (!DAT_145a077c8)
        DAT_145a077c8 = FUN_1407aa5e0(&DAT_145a077d0);
}
}   // namespace f4m_1407acb90

// @f4 0x1407acbc0
namespace f4m_1407acbc0 {
class BGSDistantObjectBlock;
namespace BGSBtoDB { struct DBTraits {}; }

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
            BGSDistantObjectBlock*,
            BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtoDB::DBTraits> >,
    512> Traits_1407acbc0;

extern "C" const Traits_1407acbc0::StreamRequest DAT_1436d4f40;

template <>
inline Traits_1407acbc0::StreamRequestKey Traits_1407acbc0::RBTNodeAccess::GetKey(const Traits_1407acbc0::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4f40);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407acbc0
template <>
void BSTIntrusiveRBTree<
    Traits_1407acbc0::StreamRequest,
    Traits_1407acbc0::StreamRequestKey,
    Traits_1407acbc0::RBTNodeAccess>::Insert(
    Traits_1407acbc0::StreamRequest*& arpTreeRoot,
    Traits_1407acbc0::StreamRequest* apInsertNode,
    Traits_1407acbc0::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407acbc0::StreamRequest* pparent;
    Traits_1407acbc0::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407acbc0::StreamRequestKey& insertKey = Traits_1407acbc0::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407acbc0::StreamRequestKey& curKey = Traits_1407acbc0::RBTNodeAccess::GetKey(pcurrent);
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
        Traits_1407acbc0::StreamRequest* cur = apInsertNode;
        Traits_1407acbc0::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407acbc0::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407acbc0::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407acbc0::StreamRequest* grandParent = Traits_1407acbc0::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_1407acbc0

// @f4 0x1407acdd0
namespace f4m_1407acdd0 {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* g_145a077c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a077c8) {
        g_145a077c8->~BSResource_EntryDBBGSBtoDB_DBTraits();
        g_145a077c8 = nullptr;
    }
}
}   // namespace f4m_1407acdd0

// @f4 0x1407ace00
namespace f4m_1407ace00 {
// BSResource::EntryDB<BGSBtoDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtoDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtoDB_DBTraits();
};

extern BSResource_EntryDBBGSBtoDB_DBTraits* g_145a077c8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtoDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtoDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtoDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a077c8) {
        g_145a077c8->~BSResource_EntryDBBGSBtoDB_DBTraits();
        g_145a077c8 = nullptr;
    }
}
}   // namespace f4m_1407ace00
