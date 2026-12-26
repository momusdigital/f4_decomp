// src/f4staging/f4blk_142110000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <windows.h>
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x142117000
namespace f4m_142117000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142eb8ff8[];
void FUN_14210ead0(Object*, int);

void* FUN_142117000(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142eb8ff8;
    FUN_14210ead0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142117000

// @f4 0x142117050
namespace f4m_142117050 {
struct Object_1421169e0;
struct Owner_1421169e0;

struct RefObj_142117050
{
    uint64_t unk00;
    long refCount;           
};

struct AllocManager_142117050
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object); 
};

struct SmartPtr_142117050
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;         
};

extern Object_1421169e0* DAT_146577eb0;
void FUN_14210ead0(Owner_1421169e0*);

SmartPtr_142117050* FUN_142117050(SmartPtr_142117050* ptr, uint32_t flags)
{
    RefObj_142117050* object = (RefObj_142117050*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        AllocManager_142117050* manager = (*reinterpret_cast<AllocManager_142117050**>(&DAT_146577eb0));
        manager->Release(object);
    }

    FUN_14210ead0(reinterpret_cast<Owner_1421169e0*>(ptr));

    if (flags & 1)
    {
        AllocManager_142117050* manager = (*reinterpret_cast<AllocManager_142117050**>(&DAT_146577eb0));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace f4m_142117050

// @f4 0x1421170b0
namespace f4m_1421170b0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* DAT_146577eb0;
void FUN_142116a20(void*, int);

void* FUN_1421170b0(void* apArg1, int apArg2)
{
    FUN_142116a20(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        DAT_146577eb0->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1421170b0

// @f4 0x142117110
namespace f4m_142117110 {
extern void FUN_141b41ed0(uint64_t, uint64_t);

uint64_t FUN_142117110(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = (((((argument2 - argument1) + -0x80) >> 6) & 0xffffffffU) + 0x60) * 0x10 + argument1;
  FUN_141b41ed0((uint64_t)(argument3), (uint64_t)(argument1));
  FUN_141b41ed0((uint64_t)(argument3 + 8), (uint64_t)(argument1 + 8));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace f4m_142117110

// @f4 0x142117180
namespace f4m_142117180 {
struct _142117180_VolInt {
    volatile long v;
    _142117180_VolInt() {}
    explicit _142117180_VolInt(long x) : v(x) {}
};

static __forceinline long _142117180_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _142117180_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall FUN_142117230(_142117180_Lock* self, void* arg);
}


struct _142117180_Lock {
    _142117180_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _142117180_Cas(&lock.v, cur + 1, cur);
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
            prev = _142117180_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x142117180
    void WithReadLock_142117180(void* arg);
};


void _142117180_Lock::WithReadLock_142117180(void* arg) {
    LockRead();
    FUN_142117230(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_142117180

// @f4 0x142117230
namespace f4m_142117230 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1438676c0;

Entry** FUN_14211a1e0(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* FUN_142117230(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = FUN_14211a1e0(a_map, a_key, &DAT_1438676c0);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1438676c0 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_142117230

// @f4 0x1421172b0
namespace f4m_1421172b0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

typedef volatile long BSAtomicLong_1421172b0;
typedef volatile uint32_t BSAtomicUInt32_1421172b0;

template <class T>
class BSTAtomicValue {
public:
    T Value;

    __forceinline uint32_t CAS(T auiExpect, T auiNew)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            reinterpret_cast<BSAtomicLong_1421172b0*>(&Value),
            static_cast<long>(auiNew),
            static_cast<long>(auiExpect)));
    }
};

class BSSafeSleep {
public:
    uint32_t uiCounter;

    __forceinline void SafeSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            ::Sleep(0);
            std::atomic_signal_fence(std::memory_order_seq_cst);
        } else {
            ::Sleep(1);
        }
    }
};

namespace BSResource {

struct EntryCacheTraits_1421172b0 {};

template <class Traits>
class REntryCache {
public:
    static const uint32_t COUNT_MASK = 0x7fffffffu;
    BSTAtomicValue<BSAtomicUInt32_1421172b0> Ctrl;

private:
    void AcquireReadCtrl(BSSafeSleep& arSleeper);
};

// src: PC_PDB_2019 0x1421172b0
template <>
void REntryCache<EntryCacheTraits_1421172b0>::AcquireReadCtrl(BSSafeSleep& arSleeper)
{
    uint32_t val = Ctrl.Value;
    for (;;) {
        val &= COUNT_MASK;
        uint32_t prev = Ctrl.CAS(val, val + 1);
        if (prev == val) {
            return;
        }
        if (static_cast<int32_t>(prev) < 0) {
            arSleeper.SafeSleep();
            val = Ctrl.Value;
        } else {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            val = prev;
        }
    }
}

} // namespace BSResource
}   // namespace f4m_1421172b0

// @f4 0x142117340
namespace f4m_142117340 {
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

void FUN_142117340(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_142117340

// @f4 0x1421173c0
namespace f4m_1421173c0 {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile

namespace BSResource {
template <class DB>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class ElemT, class ArgsT>
class Entry;
}  // namespace BSResource

struct BSTObjectArenaScrapAlloc {
};

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena {
public:
    unsigned int Add(T const& arElem);

private:
    void* Reserve();
};

typedef BSResource::Entry<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits,
                              BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>
    ArenaEntry;

// src: PC_PDB_2019 0x1421173c0
template <>
unsigned int BSTObjectArena<ArenaEntry*, BSTObjectArenaScrapAlloc, 128>::Add(
    ArenaEntry* const& arElem) {
    void* slot = this->Reserve();
    if (slot) {
        *static_cast<ArenaEntry**>(slot) = arElem;
    }
    unsigned int& count =
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x38);
    return count - 1;
}
}   // namespace f4m_1421173c0

// @f4 0x1421173f0
namespace f4m_1421173f0 {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 4, 0> (PC_PDB_2019): a ring of 4 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 4,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 4, 0>::Add (PC_PDB_2019)
    void FUN_1421173f0(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    uint8_t padQueue[0x80 - kSize * sizeof(StreamRequest*)];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::FUN_1421173f0(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace f4m_1421173f0

// @f4 0x1421174f0
namespace f4m_1421174f0 {
struct ScaleformFileData;
struct ScaleformDBTraits;
struct ScaleformEntryDB;
struct BSTObjectArenaScrapAlloc;

namespace BSResource {

template <typename T>
struct EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits {
    struct CArgs;
};

template <typename T, typename Args>
struct Entry;

}

namespace ScaleformFile {

struct DBTraits;

}

struct ScaleformArenaIterator {
    ScaleformArenaIterator(uint8_t* position, void* owner) : position(position), owner(owner) {}
    ScaleformArenaIterator(const ScaleformArenaIterator& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    void* owner;
};

struct ScaleformArena {
    ScaleformArenaIterator Begin() const;

    uint8_t pad00[0x8];
    void* owner;
    uint8_t pad10[0x8];
    void* firstBlock;
    uint8_t pad20[0x8];
    uint8_t* head;
    uint8_t* tail;

    uint8_t* GetStart() const
    {
        uint8_t* position = head;
        if (firstBlock) {
            uint8_t** link = reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(firstBlock) + 0x400);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link)
                position = *link;
        }
        return position;
    }
};

// src: PC_PDB_2019 0x1421174f0
ScaleformArenaIterator ScaleformArena::Begin() const
{
    return tail == head ? ScaleformArenaIterator(GetStart(), 0)
                        : ScaleformArenaIterator(owner ? tail : 0, owner);
}
}   // namespace f4m_1421174f0

// @f4 0x142117560
namespace f4m_142117560 {
namespace Scaleform {

class String {
public:
    char* ptr;
};

class MemoryFile {
public:
    // src: PC_PDB_2019 0x142117560
    virtual int BytesAvailable();

    int unk08;
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

int MemoryFile::BytesAvailable() {
    return FileSize - FileIndex;
}

} // namespace Scaleform
}   // namespace f4m_142117560

// @f4 0x142117570
namespace f4m_142117570 {
// src: PC_PDB_2019 0x142117570

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSResource
{
    class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace ScaleformFile
{
    struct FileData;

    struct DBTraits
    {
        struct ArgsType
        {
            char* RealPath;
        };

        static void Create(
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
            char const* apNameText,
            ArgsType const& arUserArgs,
            FileData*& apData);
    };
}

struct BSIntToType0 {};

struct ScaleformEntry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    ScaleformFile::FileData* pData;
};

struct EntryDBBaseStandIn
{
    void FUN_142117570(
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
        char const* apNameText,
        ScaleformFile::DBTraits::ArgsType const& arUserArgs,
        ScaleformEntry* apEntry,
        BSIntToType0);
};

void EntryDBBaseStandIn::FUN_142117570(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
    char const* apNameText,
    ScaleformFile::DBTraits::ArgsType const& arUserArgs,
    ScaleformEntry* apEntry,
    BSIntToType0)
{
    ScaleformFile::DBTraits::Create(arspCurr, apNameText, arUserArgs, apEntry->pData);
}
}   // namespace f4m_142117570

// @f4 0x1421175b0
namespace f4m_1421175b0 {
struct EntryNode_1421175b0 {
    uint64_t fields[4];
};

extern "C" int32_t FUN_141b6e370(EntryNode_1421175b0* apEntry);
extern "C" void FUN_142118e80(void* apQueue, EntryNode_1421175b0* apEntry);

struct QueueSlot_1421175b0 {
    EntryNode_1421175b0* pHead;
    EntryNode_1421175b0** ppTail;
    uint64_t uiLock;

    void Push(EntryNode_1421175b0* apEntry) {
        FUN_142118e80(this, apEntry);
    }
};

struct BucketQueue_1421175b0 {
    QueueSlot_1421175b0 Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode_1421175b0* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase_1421175b0 {
    uint64_t aHeader[272];
    BucketQueue_1421175b0 Queue;

    void CancelEntry(EntryNode_1421175b0* apEntry);
};

// src: PC_PDB_2019 0x1421175b0
void EntryDBBase_1421175b0::CancelEntry(EntryNode_1421175b0* apEntry) {
    if (FUN_141b6e370(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace f4m_1421175b0

// @f4 0x142117600
namespace f4m_142117600 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_142117fc0(void*);

void FUN_142117600(Object* apArg1)
{
    FUN_142117fc0(&apArg1->m100);
}
}   // namespace f4m_142117600

// @f4 0x142117610
namespace f4m_142117610 {
namespace Scaleform {
class MemoryFile { public: unsigned __int64 baseFile[3]; int size; virtual bool ChangeSize(int newSize); };
// src: PC_PDB_2019 0x142117610
bool MemoryFile::ChangeSize(int newSize) { size = newSize; return true; }
}
}   // namespace f4m_142117610

// @f4 0x142117620
namespace f4m_142117620 {
extern "C" void FUN_141b138c0(void* alloc, void* page);

struct Item_142117620 {
    uint32_t data[2];
};

struct Page_142117620 {
    Item_142117620 items[128];
    Page_142117620* next;
};

struct ChunkQueue_142117620 {
    void* alloc;
    Page_142117620* head;
    Page_142117620** tailNext;
    Page_142117620* tail;
    Page_142117620* freeList;
    Item_142117620* headPtr;
    Item_142117620* curItem;
    uint32_t count;

    void PopFrontPage(Page_142117620* cur, Page_142117620* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142117620
void ChunkQueue_142117620::Clear(bool freePages) {
    while (count != 0) {
        Page_142117620* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_142117620* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_142117620

// @f4 0x1421177a0
namespace f4m_1421177a0 {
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

void FUN_1421177a0(Cache* apThis)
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
}   // namespace f4m_1421177a0

// @f4 0x142117860
namespace f4m_142117860 {
// FUN_142117860: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_142117860(bool releaseBlock);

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

void SlotPool::FUN_142117860(bool releaseBlock)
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
}   // namespace f4m_142117860

// @f4 0x1421178f0
namespace f4m_1421178f0 {
namespace Scaleform {

class MemoryFile {
public:
    // src: PC_PDB_2019 0x1421178f0
    virtual bool Close();

private:
    // Scaleform::File base (16 bytes; vtable pointer supplied by the compiler)
    int   unk08;
    int   unk0C;

    // Scaleform::MemoryFile fields
    void* FilePath_10;
    const unsigned char* FileData_18;
    int   FileSize_20;
    int   FileIndex_24;
    bool  Valid_28;
};

bool MemoryFile::Close()
{
    Valid_28 = false;
    return false;
}

} // namespace Scaleform
}   // namespace f4m_1421178f0

// @f4 0x142117900
namespace f4m_142117900 {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void FUN_142118720(void*);

void FUN_142117900(Object* apArg1)
{
    FUN_142118720(&apArg1->m80);
}
}   // namespace f4m_142117900

// @f4 0x142117a70
namespace f4m_142117a70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_142117a70();
};

int BGSActionData::FUN_142117a70() {
    return 0;
}
}   // namespace f4m_142117a70

// @f4 0x142117a80
namespace f4m_142117a80 {
extern unsigned char DAT_146577f80[];
void FUN_142115db0(void*);

void FUN_142117a80()
{
    FUN_142115db0(DAT_146577f80);
}
}   // namespace f4m_142117a80

// @f4 0x142117a90
namespace f4m_142117a90 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state) throw();

namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct ID { char data[12]; };
    struct DAP {};

    template <class T>
    class EntryDB {};

    template <class T, class DB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class T, class CArgs, class A, int N>
    struct EntryCacheTraits {};

    // base of every cache entry; its constructor is at 0x141b6cfb0
    struct EntryBase_FUN_141b6cfb0
    {
        EntryBase_FUN_141b6cfb0(const ID& id) throw();
        char data[0x18];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase_FUN_141b6cfb0
    {
    public:
        Entry(const ID& id) throw() : EntryBase_FUN_141b6cfb0(id), pData(0), pExtra(0), uiState(0) {}

        static void* operator new(size_t size) throw()
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
        }

        void* pData;
        void* pExtra;
        uint32_t uiState;
    };

    template <class Traits>
    class REntryCache;

    template <class T, class CArgs, class A, int N>
    class REntryCache<EntryCacheTraits<T, CArgs, A, N> >
    {
    public:
        Entry<T, CArgs>* Create(const ID& arID);
    };

    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs FileCArgs;
    typedef Entry<ScaleformFile::FileData*, FileCArgs> FileEntry;
    typedef REntryCache<EntryCacheTraits<ScaleformFile::FileData*, FileCArgs, DAP, 64> > FileCache;

    // src: PC_PDB_2019 0x142117a90
    template <>
    FileEntry* FileCache::Create(const ID& arID)
    {
        return new FileEntry(arID);
    }
}
}   // namespace f4m_142117a90

// @f4 0x142117c60
namespace f4m_142117c60 {
// src: PC_PDB_2019 0x142117c60

namespace ScaleformFile
{
    struct FileData;

    class DBTraits
    {
    public:
        struct ArgsType
        {
            void* RealPath;   // BSFixedString
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0
    };
}

struct EntryDBBase_142117c60
{
    char data[1];
};

extern BSResource::ErrorCode FUN_142117c90(EntryDBBase_142117c60* self,
                                           const char* apName,
                                           const void* arNameID,
                                           void* arResult,
                                           bool abCreateIfNotExist,
                                           const ScaleformFile::DBTraits::ArgsType& aArgs);

namespace BSResource
{
    struct ID
    {
        unsigned char pad00[8];
        unsigned int uiDir;
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            char data[1];
        };
    };

    template <class Item, class CArgs>
    struct Entry;

    template <class EntryType, class DB>
    class RHandleType;

    template <class Traits>
    class EntryDB
    {
    public:
        ErrorCode Demand(const ID& arNameID,
                         RHandleType<Entry<ScaleformFile::FileData*,
                                           typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                     EntryDB<Traits> >& arResult,
                         bool abCreateIfNotExist,
                         const typename Traits::ArgsType& aArgs);

        char pad00[0x100];
        EntryDBBase_142117c60 base;   // 0x100
    };

    template <class Traits>
    ErrorCode EntryDB<Traits>::Demand(const ID& arNameID,
                                      RHandleType<Entry<ScaleformFile::FileData*,
                                                        typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                                  EntryDB<Traits> >& arResult,
                                      bool abCreateIfNotExist,
                                      const typename Traits::ArgsType& aArgs)
    {
        return FUN_142117c90(&base, 0, &arNameID, &arResult, abCreateIfNotExist, aArgs);
    }

    template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace f4m_142117c60

// @f4 0x142117c90
namespace f4m_142117c90 {
// src: PC_PDB_2019 0x142117c90
// BSResource::EntryDBBase<...>::Demand for ScaleformFile DB entries.

namespace ScaleformFile {
    struct FileData;
    struct DBTraits {
        struct ArgsType { void* RealPath; };
    };
}

namespace BSResource {
    struct ID { unsigned char data[12]; };
    enum ErrorCode { kError_None = 0, kError_Missing = 1 };
    template<class T> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class Data, class Args> class Entry { public: Data* data; };
    template<class E, class DB> class RHandleType { public: E* handle; };
    struct REntryCache {};
}

typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFDBTraits;
typedef BSResource::Entry<ScaleformFile::FileData*, SFDBTraits::CArgs> SFEntry;
typedef BSResource::RHandleType<SFEntry, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

struct Cursor;
struct Reader { Cursor* cursor; };
struct OnCreate { Reader* reader; };

extern "C" {
    void FUN_141b715e0(Cursor* cursor);
    void FUN_141b71700(Reader* result);
    bool FUN_141b72000(Cursor& cursor, const BSResource::ID& id);
    SFEntry* FUN_142114cc0(BSResource::REntryCache* cache, const BSResource::ID& id, void (*functor)(const SFEntry&));
    SFEntry* FUN_142117180(BSResource::REntryCache* cache, const BSResource::ID& id);
    SFEntry* FUN_142115050(BSResource::REntryCache* cache, const BSResource::ID& id, OnCreate* lambda);
    void FUN_142116b10(void* handle, SFEntry* entry);
    BSResource::ErrorCode FUN_142117dd0(void* self, const char* name, SFEntry* entry, void* handle, const ScaleformFile::DBTraits::ArgsType& args, bool create);
    void FUN_1421187d0(const SFEntry& entry);
}

namespace BSResource {

template<class Traits>
struct EntryDBBase {
    char reserved[0x80];
    REntryCache ECache;

private:
    ErrorCode Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                     bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs);
};

template<class Traits>
ErrorCode EntryDBBase<Traits>::Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                                       bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs)
{
    SFEntry* entry;
    if (abCreateIfNotExist) {
        entry = FUN_142114cc0(&ECache, arNameID, FUN_1421187d0);
    } else {
        entry = FUN_142117180(&ECache, arNameID);
        if (!entry) {
            Reader reader;
            FUN_141b71700(&reader);
            if (FUN_141b72000(*reader.cursor, arNameID)) {
                OnCreate onCreate = { &reader };
                entry = FUN_142115050(&ECache, arNameID, &onCreate);
            }
            FUN_141b715e0(reader.cursor);
        }
    }
    if (!entry) return kError_Missing;
    if (arResult.handle == entry)
        FUN_142116b10(&arResult, nullptr);
    return FUN_142117dd0(this, apNameText, entry, &arResult, arUserArgs, abCreateIfNotExist);
}

} // namespace BSResource

template struct BSResource::EntryDBBase<SFDBTraits>;
}   // namespace f4m_142117c90

// @f4 0x142117da0
namespace f4m_142117da0 {
namespace BSResource {
enum ErrorCode { RC_OK };
struct ID { uint32_t file, ext, dir; };
template <class T, class CA> class Entry {};
template <class T, class DB> class RHandleType {};
template <class Traits> class EntryDB {};
template <class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
}
namespace ScaleformFile {
struct FileData;
struct DBTraits { struct ArgsType {}; };
}
namespace BSResource {
template <class T>
class EntryDBBase {
public:
    ErrorCode Demand(const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
private:
    ErrorCode Demand(const char* apName, const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
};
}
typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFTraits;
typedef BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, SFTraits::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

// src: PC_PDB_2019 0x142117da0
template <>
BSResource::ErrorCode BSResource::EntryDBBase<SFTraits>::Demand(const ID& arID, SFHandle& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs) {
    return Demand(static_cast<const char*>(0), arID, arHandle, abBlocking, arArgs);
}
}   // namespace f4m_142117da0

// @f4 0x142117dd0
namespace f4m_142117dd0 {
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
int FUN_142116b10(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_142117b10(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_140673570(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_142116b10(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_142117b10(&found, name, extra, &second->field_20);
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
}   // namespace f4m_142117dd0

// @f4 0x142117ee0
namespace f4m_142117ee0 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b6d030(void* object);
void FUN_141b0f450(void* allocator, int* lockState);
void FUN_141b0f2e0(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void FUN_142117ee0(void* unused, void* object)
{
    if (object == nullptr)
        return;

    FUN_141b6d030(object);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, object, false);
}
}   // namespace f4m_142117ee0

// @f4 0x142117f30
namespace f4m_142117f30 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
extern void FUN_141b0f450(uint64_t, uint64_t);
extern void FUN_141b41e60(uint64_t);
extern uint64_t FUN_142118f70(void);

void FUN_142117f30(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = *argument1;
  *argument1 = 0;
  value2 = FUN_142118f70();
  if (value1 == value2) {
    return;
  }
  if (value1 != 0) {
    FUN_141b41e60((uint64_t)(value1 + 8));
  }
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  FUN_141b0f2e0((uint64_t)(DAT_1438cc980), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace f4m_142117f30

// @f4 0x142117fa0
namespace f4m_142117fa0 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void FUN_142118a60(void*, void*, unsigned char);

void FUN_142117fa0(Object* apArg1, void* apArg2)
{
    FUN_142118a60(&apArg1->m100, apArg2, 1);
}
}   // namespace f4m_142117fa0

// @f4 0x142117fb0
namespace f4m_142117fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_142119af0(void*);

void FUN_142117fb0(Object* apArg1)
{
    FUN_142119af0(&apArg1->m200);
}
}   // namespace f4m_142117fb0
