// src/f4staging/f4blk_141c90000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x141c9a000
namespace f4m_141c9a000 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (ITextureDB, vtable slot 0 is its scalar deleting destructor)
class ITextureDB
{
public:
	virtual ~ITextureDB() {}

	void* FUN_141c9a000(unsigned int flags);
};

void* ITextureDB::FUN_141c9a000(unsigned int flags)
{
	this->ITextureDB::~ITextureDB();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_141c9a000

// @f4 0x141c9a050
namespace f4m_141c9a050 {
// Vtables (from .rdata)
extern "C" const unsigned char DAT_142e2dfb8[];
extern "C" const unsigned char DAT_142e2e070[];

// MemoryManager globals (from .data)
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// Callees
extern "C" void FUN_1400ed720(void* a1, bool a2);
extern "C" void FUN_141b10fc0(void* a1);
extern "C" void FUN_141b6d090(void* a1);
extern "C" void FUN_141ca7c70(void* a1);
extern "C" void FUN_141b0f450(void* a1, void* a2);
extern "C" void FUN_141b0f2e0(void* a1, void* a2, bool a3);

// BSTextureDB::QueuedHandles layout (from PDB 1.10.155)
// vtable at +0x00, second vtable at +0x60, queue at +0x88, BSTArrayBase at +0xC0
struct QueuedHandles
{
    void* vftable;           // +0x00
    char pad08[0x58];        // +0x08
    void* secondVftable;     // +0x60
    char pad68[0x20];        // +0x68
    char queue[0x38];        // +0x88
    BSTArrayBase handles;    // +0xC0
};

// BSTextureDB::QueuedHandles::`scalar deleting destructor'  // src: PDB 1.10.155
QueuedHandles* FUN_141c9a050(QueuedHandles* pQueuedHandles, int flags)
{
    void* pVftable = (void*)DAT_142e2dfb8;
    void* pSecondVftable = (void*)DAT_142e2e070;
    pQueuedHandles->vftable = pVftable;
    char* pQueue = (char*)pQueuedHandles + 0x88;
    *(void**)(pQueue - 0x28) = pSecondVftable;
    FUN_1400ed720(pQueue, true);
    FUN_141b10fc0(pQueue + 0x38);
    FUN_141b6d090(pQueue - 0x28);
    FUN_141ca7c70(pQueuedHandles);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pQueuedHandles, false);
    }
    return pQueuedHandles;
}
}   // namespace f4m_141c9a050

// @f4 0x141c9a440
namespace f4m_141c9a440 {
struct _141c9a440_VolInt {
    volatile long v;
    _141c9a440_VolInt() {}
    explicit _141c9a440_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9a440_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9a440_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9a4f0(_141c9a440_Lock* self, void* arg);
}


struct _141c9a440_Lock {
    _141c9a440_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9a440_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9a440_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9a440(void* arg);
};


void _141c9a440_Lock::WithReadLock_141c9a440(void* arg) {
    LockRead();
    FUN_141c9a4f0(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9a440

// @f4 0x141c9a4f0
namespace f4m_141c9a4f0 {
struct _141c9a4f0_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9a4f0_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436f10c8[];
_141c9a4f0_Key** FUN_140cbad60(void* self, const _141c9a4f0_Key* key, void* sentinel);
uint32_t FUN_141c9bda0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9a4f0(void* self, const _141c9a4f0_Key* key) {
    _141c9a4f0_Key** p = FUN_140cbad60(self, key, DAT_1436f10c8);
    if (p && *p && *p != (_141c9a4f0_Key*)DAT_1436f10c8) {
        if (*key == **p) {
            return FUN_141c9bda0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9a4f0

// @f4 0x141c9a570
namespace f4m_141c9a570 {
struct _141c9a570_VolInt {
    volatile long v;
    _141c9a570_VolInt() {}
    explicit _141c9a570_VolInt(long x) : v(x) {}
};

static __forceinline long _141c9a570_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _141c9a570_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_141c9a620(_141c9a570_Lock* self, void* arg);
}


struct _141c9a570_Lock {
    _141c9a570_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _141c9a570_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _141c9a570_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_141c9a570(void* arg);
};


void _141c9a570_Lock::WithReadLock_141c9a570(void* arg) {
    LockRead();
    FUN_141c9a620(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_141c9a570

// @f4 0x141c9a620
namespace f4m_141c9a620 {
struct _141c9a620_Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const _141c9a620_Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t DAT_1436f10c8[];
_141c9a620_Key** FUN_140cbad60(void* self, const _141c9a620_Key* key, void* sentinel);
uint32_t FUN_141c9bdf0(void* node);
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
uint32_t LookupAndApply_141c9a620(void* self, const _141c9a620_Key* key) {
    _141c9a620_Key** p = FUN_140cbad60(self, key, DAT_1436f10c8);
    if (p && *p && *p != (_141c9a620_Key*)DAT_1436f10c8) {
        if (*key == **p) {
            return FUN_141c9bdf0(*p);
        }
    }
    return 0;
}
}   // namespace f4m_141c9a620

// @f4 0x141c9a6a0
namespace f4m_141c9a6a0 {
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
};

void FUN_141c9a6a0(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_141c9a6a0

// @f4 0x141c9a820
namespace f4m_141c9a820 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c5bf48[];
extern const void* DAT_142c496c8[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown141c9a820Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown141c9a820Functor {
    const void* const* vtable;
    Unknown141c9a820Allocator* allocator;
};

struct Unknown141c9a820Field {
    void* unk00;
};

void FUN_141b41e40(Unknown141c9a820Field* field, Unknown141c9a820Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown141c9a820Item {
    Unknown141c9a820Item(Unknown141c9a820Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        FUN_141b41e40(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown141c9a820Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown141c9a820 {
public:
    Unknown141c9a820Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown141c9a820Item*>(items);
    }

    uint32_t FUN_141c9a820(Unknown141c9a820Item& item);

    Unknown141c9a820Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown141c9a820::FUN_141c9a820(Unknown141c9a820Item& item)
{
    Unknown141c9a820Functor functor;
    functor.vtable = DAT_142c5bf48;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = DAT_142c496c8;
    new (Data() + index) Unknown141c9a820Item(static_cast<Unknown141c9a820Item&&>(item));
    return index;
}
}   // namespace f4m_141c9a820

// @f4 0x141c9a8d0
namespace f4m_141c9a8d0 {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
public:
    uint32_t FUN_141c9a8d0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_141c9a8d0()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace f4m_141c9a8d0

// @f4 0x141c9a920
namespace f4m_141c9a920 {
class NiObject;

struct ObjectPointer
{
    NiObject* object;

    ObjectPointer& FUN_140125320(NiObject* other);
};

struct ObjectLookup
{
    NiObject* FUN_141c9a570(const void* key);
    NiObject* FUN_141c9a440(const void* key);
};

struct ObjectOwner
{
    bool FUN_141c9a920(const void* key, ObjectPointer& result, bool alternate);
};

// Looks the key up in the lookup table at +0x180 (one of two searches) and stores the
// object found, if any, into the result pointer; returns whether one was found.
bool ObjectOwner::FUN_141c9a920(const void* key, ObjectPointer& result, bool alternate)
{
    ObjectLookup* lookup = reinterpret_cast<ObjectLookup*>(reinterpret_cast<uint8_t*>(this) + 0x180);
    NiObject* object = alternate ? lookup->FUN_141c9a570(key) : lookup->FUN_141c9a440(key);
    bool found = object != 0;
    if (result.object == object)
        result.FUN_140125320(0);
    result.FUN_140125320(object);
    return found;
}
}   // namespace f4m_141c9a920

// @f4 0x141c9a990
namespace f4m_141c9a990 {
void* FUN_141c9a570(void* table, void* key); // finds or creates
void* FUN_141c9a440(void* table, void* key); // finds

// src: reasoned
struct Owner_141c9a990
{
    bool FUN_141c9a990(void* key, void** result, bool create);

    uint8_t unk00[0x80];
    uint8_t table[0x20]; // 0x80
};

// Looks the key up in the owner's table (creating the entry when asked); returns whether one was found.
bool Owner_141c9a990::FUN_141c9a990(void* key, void** result, bool create)
{
    void* entry;
    if (create)
        entry = FUN_141c9a570(table, key);
    else
        entry = FUN_141c9a440(table, key);
    *result = entry;
    return entry != NULL;
}
}   // namespace f4m_141c9a990

// @f4 0x141c9a9e0
namespace f4m_141c9a9e0 {
char FUN_141b6e600(uint64_t, uint8_t, uint32_t, uint64_t);
char FUN_141c95c70(uint64_t, uint32_t);

uint8_t FUN_141c9a9e0(uint64_t value, uint64_t count, uint8_t index, uint32_t flags, uint64_t total)
{
    char offset;

    offset = FUN_141c95c70(count, flags);
    if (offset == '\0')
    {
        offset = FUN_141b6e600(count, index, flags, total);
        if (offset == '\0')
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_141c9a9e0

// @f4 0x141c9aa50
namespace f4m_141c9aa50 {
struct EntryNode_141c9aa50 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_141c9aa50* apEntry);
extern "C" void FUN_1400f06c0(void* apQueue, EntryNode_141c9aa50* apEntry);

struct QueueSlot_141c9aa50 {
    EntryNode_141c9aa50* pHead;
    EntryNode_141c9aa50** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_141c9aa50* apEntry) {
        FUN_1400f06c0(this, apEntry);
    }
};

struct BucketQueue_141c9aa50 {
    QueueSlot_141c9aa50 Buckets[64];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_141c9aa50* apEntry) {
        uint32_t s = uiStep + (64U - 1U);
        Buckets[s & (64U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase_141c9aa50 {
    uint64_t aHeader[17600];
    BucketQueue_141c9aa50 CancelQueue;

    void CancelEntry(EntryNode_141c9aa50* apEntry);
};

// src: PC_PDB_2019 0x141c9aa50
void EntryDBBase_141c9aa50::CancelEntry(EntryNode_141c9aa50* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace f4m_141c9aa50

// @f4 0x141c9aaa0
namespace f4m_141c9aaa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_141c9b050(void*);

void FUN_141c9aaa0(Object* apArg1)
{
    FUN_141c9b050(&apArg1->m100);
}
}   // namespace f4m_141c9aaa0

// @f4 0x141c9aab0
namespace f4m_141c9aab0 {
// FUN_141c9aab0: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket_141c9aab0 {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object_141c9aab0 {
    void FUN_141c9aab0();

    uint64_t       table[0x800];  // 0
    Bucket_141c9aab0 buckets[4];    // 4000
};

void Object_141c9aab0::FUN_141c9aab0()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace f4m_141c9aab0

// @f4 0x141c9aaf0
namespace f4m_141c9aaf0 {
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

void FUN_141c9aaf0(Cache* apThis)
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
}   // namespace f4m_141c9aaf0

// @f4 0x141c9abc0
namespace f4m_141c9abc0 {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
void FUN_141b6cff0(Result1*, unsigned __int64, unsigned int);

Result1* FUN_141c9abc0(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x30, 0, false));
	if (r1)
	{
	FUN_141b6cff0(r1, auiArg1, (unsigned int)auiArg2);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace f4m_141c9abc0

// @f4 0x141c9ac50
namespace f4m_141c9ac50 {
void FUN_141c9acf0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_141c9ac50(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_141c9acf0(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141c9ac50

// @f4 0x141c9ac80
namespace f4m_141c9ac80 {
struct ResourceId
{
    uint32_t name;
    uint32_t extension;
    uint32_t directory;
};

struct ResourceHandle;
struct ResourceLoadContext;
struct ResourceDatabase
{
    void* entries;
};
struct ResourceCache
{
    uint8_t cacheState[0x100];
    ResourceDatabase database;

    uint32_t FUN_141c9ac80(const char* path, ResourceHandle* handle, bool create, ResourceLoadContext* context);
};

ResourceId* FUN_141b6f0e0(ResourceId* id, const char* path);
uint32_t FUN_141c9acf0(ResourceDatabase* database, const char* path, const ResourceId* id,
                       ResourceHandle* handle, bool create, ResourceLoadContext* context);

uint32_t ResourceCache::FUN_141c9ac80(const char* path, ResourceHandle* handle, bool create, ResourceLoadContext* context)
{
    ResourceId id;
    return FUN_141c9acf0(&database, path, FUN_141b6f0e0(&id, path), handle, create, context);
}
}   // namespace f4m_141c9ac80

// @f4 0x141c9acf0
namespace f4m_141c9acf0 {
struct FUN_141c9acf0_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_140cb2a20(void* table, void* key, void* create);
void* FUN_140cb7e50(void* table, void* key);
void* FUN_141c987d0(void* table, void* key, void* args);
void  FUN_140cb9e00();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_140125320(void** slot, void* value);
int   FUN_141c9aef0(FUN_141c9acf0_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_141c9acf0(FUN_141c9acf0_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_140cb2a20(&owner->table, key, (void*)&FUN_140cb9e00);
    }
    else
    {
        entry = FUN_140cb7e50(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_141c987d0(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_140125320(slot, 0);
    return FUN_141c9aef0(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_141c9acf0

// @f4 0x141c9ae00
namespace f4m_141c9ae00 {
void FUN_141c9acf0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_141c9ae00(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_141c9acf0(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_141c9ae00

// @f4 0x141c9ae30
namespace f4m_141c9ae30 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_141c9acf0(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_141c9ae30(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_141c9acf0(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_141c9ae30

// @f4 0x141c9ae90
namespace f4m_141c9ae90 {
extern void FUN_141c963b0(void*, void*, char, char, int, char, char, char);

void FUN_141c9ae90(void* p1, void* p2, void* p3, char p4, char p5, int p6, char p7, char p8, char p9)
{
    FUN_141c963b0(p2, p3, p4, p5, p6, p7, p8, p9);
}
}   // namespace f4m_141c9ae90

// @f4 0x141c9aef0
namespace f4m_141c9aef0 {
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
int FUN_140125320(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_141c95ac0(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_141c9aef0(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_140125320(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_141c95ac0(&found, name, extra, &second->field_20);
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
}   // namespace f4m_141c9aef0
