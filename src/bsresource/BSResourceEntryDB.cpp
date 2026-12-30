// Functions of bsresource/BSResourceEntryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "BSNonReentrantSpinLock.h"
#include <ctype.h>
#include "shared/Member8_Object.h"
#include "shared/BSTAtomicValue.h"
#include "shared/ListNode.h"

// @f4 0x141b6cfb0  bsresource/BSResourceEntryDB.cpp:39
namespace ns_BSResource_EntryBase_ctor_BSResourceEntryDB {
struct ID;
struct EntryBase;
struct Spill;

struct ID
{
    int m0;
    int m4;
    int m8;
};

struct Spill
{
    volatile uint32_t m_value;
};

struct EntryBase
{
    int m0;
    int m4;
    int m8;
    volatile int mc;
    void* m10;
};

EntryBase* BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase* apThis, ID* arID)
{
    Spill auiInitialCtrl;
    int value = arID->m0;
    auiInitialCtrl.m_value = 1;
    apThis->m0 = value;
    apThis->m4 = arID->m4;
    apThis->m8 = arID->m8;
    apThis->mc = auiInitialCtrl.m_value;
    (void)apThis->mc;
    apThis->m10 = 0;
    return apThis;
}
}   // namespace ns_BSResource_EntryBase_ctor_BSResourceEntryDB

// @f4 0x141b6cff0  bsresource/BSResourceEntryDB.cpp:47
struct AtomicValue {
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}

    uint32_t operator=(const AtomicValue& other)
    {
        value = other.value;
        return value;
    }
};

struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    AtomicValue index;
    uint64_t data;
};

Record* BSResource_EntryBase_ctor_uint(Record* dest, const Record* src, uint32_t index)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->index = AtomicValue(index + 1);
    dest->data = 0;
    return dest;
}

// @f4 0x141b6d030  bsresource/BSResourceEntryDB.cpp:50
namespace ns_BSResource_EntryBase_dtor {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct Stream
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct EntryBase
{
    uint8_t unknown000[0x10];
    Stream* refCounted;
};

void BSResource_EntryBase_dtor(EntryBase* object)
{
    Stream* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long value = refCounted->refCount;
        long newRef;
        long previous;
        do
        {
            previous = value;
            newRef = previous - 0x1000;
            value = _InterlockedCompareExchange(&refCounted->refCount, newRef, previous);
        } while (value != previous);
        if ((newRef & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
}
}   // namespace ns_BSResource_EntryBase_dtor

// @f4 0x141b6d070  bsresource/BSResourceEntryDB.cpp:254
namespace ns_BSResource_IEntryDB_PostFlushNotify_ctor {
struct PostFlushNotify
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};
extern void* BSResource_IEntryDB_PostFlushNotify_vftable[];

PostFlushNotify* BSResource_IEntryDB_PostFlushNotify_ctor(PostFlushNotify* apThis)
{
	apThis->pVtable = BSResource_IEntryDB_PostFlushNotify_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_ctor

// @f4 0x141b6d090  bsresource/BSResourceEntryDB.cpp:258
namespace ns_BSResource_IEntryDB_PostFlushNotify_dtor {
// The destructor of BSResource::IEntryDB::PostFlushNotify: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
namespace IEntryDB {
// src: RTTI
class PostFlushNotify {
public:
    virtual ~PostFlushNotify();
};
}
}

BSResource::IEntryDB::PostFlushNotify::~PostFlushNotify()
{
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_dtor

// @f4 0x141b6d0b0  bsresource/BSResourceEntryDB.cpp:264
namespace ns_BSResource_IEntryDB_PostFlushNotify_TryAbort {
// src: reasoned layout: a state word at +8
struct PostFlushNotify {
    void* vtable;           // 00
    volatile long state;    // 08
    bool TryAbort();
};

// src: reasoned; claims the state (0 to 1) atomically; true when this call claimed it. Name unknown.
bool PostFlushNotify::TryAbort()
{
    return _InterlockedCompareExchange(&state, 1, 0) == 0;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_TryAbort

// @f4 0x141b6d0d0  bsresource/BSResourceEntryDB.cpp:269
namespace ns_BSResource_IEntryDB_PostFlushNotify_Aborted {
// src: reasoned layout: a state word at +8
struct PostFlushNotify {
    void* vtable;           // 00
    volatile long state;    // 08
    void Aborted();
};

// src: reasoned; marks the state done (2) after a full fence. Name unknown.
void PostFlushNotify::Aborted()
{
    _mm_mfence();
    state = 2;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_Aborted

// @f4 0x141b6d0f0  bsresource/BSResourceEntryDB.cpp:101
extern uint8_t BSResource_IEntryDB_vftable[];

uint64_t * BSResource_IEntryDB_ctor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(BSResource_IEntryDB_vftable);
  *(uint32_t *)(self + 1) = 0;
  self[2] = 0;
  self[3] = (uint64_t)(self + 2);
  *(uint32_t *)(self + 4) = 0;
  self[5] = 0;
  self[6] = (uint64_t)(self + 5);
  *(uint32_t *)(self + 7) = 0;
  self[8] = 0;
  self[9] = (uint64_t)(self + 8);
  *(uint32_t *)(self + 10) = 0;
  self[0xb] = 0;
  self[0xc] = (uint64_t)(self + 0xb);
  *(uint32_t *)(self + 0xd) = 0;
  self[0xe] = 0;
  self[0xf] = (uint64_t)(self + 0xe);
  *(uint32_t *)(self + 0x10) = 0;
  self[0x11] = 0;
  self[0x12] = (uint64_t)(self + 0x11);
  *(uint32_t *)(self + 0x13) = 0;
  self[0x15] = (uint64_t)(self + 0x14);
  self[0x14] = 0;
  *(uint32_t *)(self + 0x16) = 0;
  self[0x17] = 0;
  self[0x18] = (uint64_t)(self + 0x17);
  *(uint32_t *)(self + 0x19) = 0;
  return self;
}

// @f4 0x141b6d1a0  bsresource/BSResourceEntryDB.cpp:105
namespace ns_BSResource_IEntryDB_dtor {
// The destructor of BSResource::IEntryDB: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSResource {
// src: RTTI
class IEntryDB {
public:
    virtual ~IEntryDB();
};
}

BSResource::IEntryDB::~IEntryDB()
{
}
}   // namespace ns_BSResource_IEntryDB_dtor

// @f4 0x141b6d1c0  bsresource/BSResourceEntryDB.cpp:245
namespace ns_BSResource_IEntryDB_RegisterPostFlushNotify {
struct Slot
{
    uint8_t bytes[24];
};

struct IEntryDB
{
    uint8_t pad00[8];
    Slot slots[8];        // 0x08
};

struct PostFlushNotify
{
    uint8_t pad00[8];
    uint32_t field08;               // 0x08
};

void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(Slot* slot) throw();
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

void BSResource_IEntryDB_RegisterPostFlushNotify(IEntryDB* table, PostFlushNotify* apNotify, uint32_t aPriority)
{
    apNotify->field08 = 0;
    BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(&table->slots[aPriority & 7]);
    BSResource_IEntryDB_QRequestQueuedCB_instance();
}
}   // namespace ns_BSResource_IEntryDB_RegisterPostFlushNotify

// @f4 0x141b6d300  bsresource/BSResourceEntryDB.cpp:142
namespace ns_BSResource_IEntryDB_ExistsIn {
struct TableOwner;
void ClearTables(TableOwner* owner);

// Holds a table owner for the duration of a lookup.
struct Tables
{
    TableOwner* owner;
};

Tables* BSResource_SDirectory2_GetReader(Tables* tables);
bool BSResource_SDirectory2_Exists(TableOwner* owner, void* key);

struct IEntryDB
{
    bool BSResource_IEntryDB_ExistsIn(void* key);
};

bool IEntryDB::BSResource_IEntryDB_ExistsIn(void* arID)
{
    Tables tables;
    bool result = BSResource_SDirectory2_Exists(BSResource_SDirectory2_GetReader(&tables)->owner, arID);
    ClearTables(tables.owner);
    return result;
}
}   // namespace ns_BSResource_IEntryDB_ExistsIn

// @f4 0x141b6d340  bsresource/BSResourceEntryDB.cpp:237
namespace ns_BSResource_IEntryDB_MergePrioritiesFromTo {
class IEntryDB;

class IEntryDB
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	Member8_Object k8;
public:
    void MergePrioritiesFromTo(unsigned int auiArg1, unsigned int auiArg2);
};

void BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute(void*, unsigned int, unsigned int);

void IEntryDB::MergePrioritiesFromTo(unsigned int auiFrom, unsigned int auiTo)
{
	V4();
	BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute(&k8, (unsigned int)auiFrom, (unsigned int)auiTo);
}
}   // namespace ns_BSResource_IEntryDB_MergePrioritiesFromTo

// @f4 0x141b6d380  bsresource/BSResourceEntryDB.cpp:155
namespace ns_BSResource_IEntryDB_FlushPostFlushNotify {
namespace BSResource {

template <class T>
class EntryQueue
{
public:
    void Join(T* apHead, T** appTail);

    void* head;
    void* tail;
    void* pad;
};

template <class T, unsigned N>
class EntryBucketQueue
{
public:
    EntryQueue<T> buckets[N];
};

class IEntryDB
{
public:
    class PostFlushNotify;

    virtual ~IEntryDB();
    void FlushPostFlushNotify(uint32_t aPriority);

    EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;     // 0x08
};

struct PostFlushLambda
{
    IEntryDB::PostFlushNotify** phead;
    IEntryDB::PostFlushNotify*** pptail;
    uint32_t* uicount;
};

void BSResource_EntryBucketQueue_LooseProcessAbsolute(void* queue, uint32_t aPriority, PostFlushLambda* functor);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

// src: PC_PDB_2019 0x141b6d380
void IEntryDB::FlushPostFlushNotify(uint32_t aPriority)
{
    PostFlushNotify* phead = 0;
    PostFlushNotify** pptail = &phead;
    uint32_t uicount = 0;
    PostFlushLambda process = { &phead, &pptail, &uicount };
    BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, aPriority, &process);
    if (uicount) {
        PostFlushNotifyQueue.buckets[aPriority & 7].Join(phead, pptail);
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
}

}
}   // namespace ns_BSResource_IEntryDB_FlushPostFlushNotify

// @f4 0x141b6d410  bsresource/BSResourceEntryDB.cpp:200
namespace ns_BSResource_IEntryDB_FlushLoads {
extern "C" __declspec(dllimport) void Sleep(unsigned long);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

struct BSSafeSleep {
    unsigned uiAttempts;
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template<> struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) {
        BSSafeSleep sleep;
        while (_InterlockedCompareExchange(&arLock.uiLock, 1, 0))
            sleep.Wait();
        _mm_mfence();
    }
    static void Unlock(BSNonReentrantSpinLock& arLock) {
        _mm_mfence();
        _InterlockedExchange(&arLock.uiLock, 0);
    }
};

namespace BSResource {

class IEntryDB {
public:
    struct NotifyLoadDone {
        virtual void Unk00();
        virtual void Notify();
    };
    struct PostFlushNotify;

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual bool ProcessLoad(unsigned auiMaxPriority);
    virtual void Unk20();
    virtual unsigned Unk28();

    struct EntryQueue {
        BSNonReentrantSpinLock Lock;
        PostFlushNotify* pHead;
        PostFlushNotify** ppTail;

        void PushList(PostFlushNotify* apHead, PostFlushNotify** appTail) {
            if (apHead) {
                BSAutoLock<BSNonReentrantSpinLock> lock(Lock);
                *ppTail = apHead;
                ppTail = appTail;
            }
        }
    };
    struct EntryBucketQueue {
        EntryQueue Buckets[8];
        volatile unsigned uiStep;
    };
    EntryBucketQueue PostFlushNotifyQueue;

    unsigned FlushLoads(NotifyLoadDone* apNotify, unsigned auiMaxPriority);
};

}

struct CollectNotify {
    BSResource::IEntryDB::PostFlushNotify** ppHead;
    BSResource::IEntryDB::PostFlushNotify*** pppTail;
    unsigned* puiCount;
};
extern void BSResource_EntryBucketQueue_LooseProcessAbsolute(BSResource::IEntryDB::EntryBucketQueue* apQueue, unsigned auiBucket, const CollectNotify& aFunctor);

// src: PC_PDB_2019 0x141b6d410
unsigned BSResource::IEntryDB::FlushLoads(NotifyLoadDone* apNotify, unsigned auiMaxPriority)
{
    unsigned uiLoaded = Unk28();
    bool bLoaded = true;
    while (bLoaded) {
        bLoaded = ProcessLoad(auiMaxPriority);
        if (bLoaded) {
            if (apNotify)
                apNotify->Notify();
            ++uiLoaded;
        }
    }
    for (unsigned i = 0; i < 8; ++i) {
        PostFlushNotify* pHead = 0;
        PostFlushNotify** ppTail = &pHead;
        unsigned uiCount = 0;
        CollectNotify collect = { &pHead, &ppTail, &uiCount };
        BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, i, collect);
        if (uiCount) {
            PostFlushNotifyQueue.Buckets[i % 8].PushList(pHead, ppTail);
            BSResource_IEntryDB_QRequestQueuedCB_instance();
        }
    }
    return uiLoaded;
}
}   // namespace ns_BSResource_IEntryDB_FlushLoads

// @f4 0x141b6d580  bsresource/BSResourceEntryDB.cpp:223
namespace ns_BSResource_IEntryDB_LoadIfSameOrBetter {
// src: PC_PDB_2019 0x141b6d580 (BSResource/BSResourceEntryDB.cpp)

namespace BSResource
{
    class IEntryDB;

    // src: PC_PDB_2019 (BSResource::EntryQueue<T>, 0x18 bytes)
    template <class T>
    class EntryQueue
    {
    public:
        void Join(T* apHead, T** apTail);

        char unk00[0x18];
    };

    // The lambda handed to LooseProcessAbsolute: links each pending notification onto a local list.
    // (The real one is an anonymous lambda; it captures the list head, tail and count by reference.)
    template <class T>
    struct CollectEntries
    {
        T*& rpHead;
        T**& rppTail;
        uint32_t& ruiCount;
    };

    // src: PC_PDB_2019 (BSResource::EntryBucketQueue<T, N>)
    template <class T, int N>
    class EntryBucketQueue
    {
    public:
        EntryQueue<T>& GetBucket(uint64_t auiIndex) { return Buckets[auiIndex & (N - 1)]; }

        EntryQueue<T> Buckets[N];
    };

    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        // src: RTTI (BSResource::IEntryDB::PostFlushNotify)
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
        };

        virtual ~IEntryDB();
        virtual void Unk01();
        virtual void Unk02();
        virtual bool DoLoadIfSameOrBetter(unsigned int aPriority);

        bool LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty);

        EntryBucketQueue<PostFlushNotify, 8> PostFlushNotifyQueue;   // 08
    };

    // BSResource::EntryBucketQueue<PostFlushNotify, 8>::LooseProcessAbsolute<lambda>
    void BSResource_EntryBucketQueue_LooseProcessAbsolute(EntryBucketQueue<IEntryDB::PostFlushNotify, 8>* apQueue, uint32_t auiBucket,
                       const CollectEntries<IEntryDB::PostFlushNotify>& arFunc);

    // Raised after notifications were queued for a post-flush.
    extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

    // Loads what is pending at the given priority; when nothing was loaded and asked to, moves the post-flush
    // notifications of every bucket back onto the queue and signals it.
    bool IEntryDB::LoadIfSameOrBetter(unsigned int aPriority, bool abSignalPostFlushIfEmpty)
    {
        bool bLoaded = DoLoadIfSameOrBetter(aPriority);
        if (!bLoaded && abSignalPostFlushIfEmpty)
        {
            for (uint32_t i = 0; i < 8; ++i)
            {
                PostFlushNotify* pHead = 0;
                PostFlushNotify** ppTail = &pHead;
                uint32_t uiCount = 0;
                {
                    CollectEntries<PostFlushNotify> kFunc = { pHead, ppTail, uiCount };
                    BSResource_EntryBucketQueue_LooseProcessAbsolute(&PostFlushNotifyQueue, i, kFunc);
                }
                if (uiCount != 0)
                {
                    PostFlushNotifyQueue.GetBucket(i).Join(pHead, ppTail);
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
                }
            }
        }
        return bLoaded;
    }
}
}   // namespace ns_BSResource_IEntryDB_LoadIfSameOrBetter

// @f4 0x141b6d670  bsresource/BSResourceEntryDB.cpp:82
extern void* BSResource_IEntryDB_QRequestQueuedCB_instance;

// src: reasoned; replaces the global pointer and returns the previous one. Name unknown.
void* BSResource_IEntryDB_SetRequestQueuedCB(void* value)
{
    void* previous = BSResource_IEntryDB_QRequestQueuedCB_instance;
    BSResource_IEntryDB_QRequestQueuedCB_instance = value;
    return previous;
}

// @f4 0x141b6d690  bsresource/BSResourceEntryDB.cpp:93
extern __declspec(thread) void* IEntryDBThreadData_pOnWaitHandleCB;

// src: reasoned; replaces the thread-local pointer and returns the previous one. Name unknown.
void* BSResource_IEntryDB_SetThreadOnWaitHandleCB(void* value)
{
    void* previous = IEntryDBThreadData_pOnWaitHandleCB;
    IEntryDBThreadData_pOnWaitHandleCB = value;
    return previous;
}

// @f4 0x141b6d6c0  bsresource/BSResourceEntryDB.cpp:59
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

bool BSResource_IEntryDB_QIsPrimaryLoadingThread()
{
    return GetCurrentThreadId() == BSResource_IEntryDB_PrimaryLoadingThreadID;
}

// @f4 0x141b6d6e0  bsresource/BSResourceEntryDB.cpp:64
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;

// Sets the global value.
void BSResource_IEntryDB_SetPrimaryLoadingThreadID(uint32_t value)
{
    BSResource_IEntryDB_PrimaryLoadingThreadID = value;
}

// @f4 0x141b6d6f0  bsresource/BSResourceEntryDB.cpp:69
extern uint32_t BSResource_IEntryDB_PrimaryLoadingThreadID;
extern uint8_t BSResource_IEntryDB_bPrimaryLoadingThreadActive;

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

bool BSResource_IEntryDB_QCanRequestWait()
{
    if (BSResource_IEntryDB_bPrimaryLoadingThreadActive != 0) {
        if (GetCurrentThreadId() != BSResource_IEntryDB_PrimaryLoadingThreadID) {
            return true;
        }
    }
    return false;
}

// @f4 0x141b6da10  bsresource/BSResourceEntryDB.cpp:313
namespace ns_BSResource_EntryDBBaseUtil_DemandEntryAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template<class T> class BSTAtomicValue {
public:
    T Value;
    typedef volatile long InterlockedWord;
    T load() const { return Value; }
    T compareExchange(T expected, T desired) {
        return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&Value), desired, expected);
    }
};

struct BSSafeSleep {
    unsigned retries;

    BSSafeSleep() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

namespace BSResource {
enum ErrorCode : unsigned { Success, NotExist };
class StreamBase {
public:
    virtual ~StreamBase();
    unsigned uiTotalSize;
    unsigned uiFlags;

    unsigned IncRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous + 0x1000;
            observed = _InterlockedCompareExchange(&uiFlags, next, previous);
        } while (observed != previous);
        return next >> 12;
    }

    unsigned DecRef() {
        unsigned observed = uiFlags;
        unsigned previous, next;
        do {
            previous = observed;
            next = previous - 0x1000;
            observed = _InterlockedCompareExchange(&uiFlags, next, previous);
        } while (observed != previous);
        return next >> 12;
    }
};

class Stream : public StreamBase {};
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
    typedef BSResource::Stream Stream;
public:
    Stream* pPtr;
    void reset(Stream* next) {
        if (next != pPtr) {
            Stream* old = pPtr;
            if (next) next->IncRef();
            pPtr = next;
            if (old && old->DecRef() == 0)
                delete old;
        }
    }
};

namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
struct FileID { unsigned uiFile, uiExt; };
struct ID : FileID { unsigned uiDir; };
class Location;
struct EntryBase {
    enum : unsigned { stateMask = 0x70000000, payloadMask = 0x07ffffff };
    ID NameID;
    BSTAtomicValue<volatile unsigned> Ctrl;
    StreamPtr pStream;
};
struct EntryDBBaseUtil {
    enum RequestAction { NoAction, Load };
    ErrorCode DemandEntryAction(const char*, EntryBase*, StreamPtr&, RequestAction&, bool) const;
    static ErrorCode GetOrCreateEntryStream(EntryBase*, const char*, Location*, StreamPtr&);

    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

// src: PC_PDB_2019 0x141b6da10
ErrorCode EntryDBBaseUtil::DemandEntryAction(const char* apNameText, EntryBase* apEntry,
    StreamPtr& arspStream, RequestAction& arResult, bool abSearchIfNoStream) const {
    BSSafeSleep wait;
    bool finished = false;
    ErrorCode result = NotExist;
    unsigned expected = apEntry->Ctrl.load();
    unsigned state = expected & EntryBase::stateMask;
    unsigned current = expected;
    do {
        if (state == 0 || state == 0x50000000 || state == 0x20000000 || state == 0x10000000) {
            auto& control = apEntry->Ctrl;
            expected &= 0x7fffffff;
            unsigned reserved = (expected & EntryBase::payloadMask) | 0xa0000000;
            current = control.compareExchange(expected, reserved);
            if (current == expected) {
                Stream* existing = apEntry->pStream.pPtr;
                if (existing) {
                    arspStream.reset(existing);
                    result = Success;
                    arResult = Load;
                    finished = true;
                } else if (abSearchIfNoStream && GetOrCreateEntryStream(apEntry, apNameText,
                        pRootLocation, arspStream) == Success) {
                    result = Success;
                    arResult = Load;
                    finished = true;
                } else {
                    unsigned previous = reserved;
                    for (;;) {
                        unsigned released = (previous & EntryBase::payloadMask) | 0x50000000;
                        current = control.compareExchange(previous, released);
                        if (current == previous)
                            break;
                        wait.Wait();
                        previous = current;
                    }
                    arResult = NoAction;
                    finished = true;
                }
            } else {
                wait.Wait();
            }
        } else if (state == 0x30000000 || state == 0x40000000) {
            result = Success;
            arResult = NoAction;
            finished = true;
        } else if (state == 0x70000000) {
            wait.Wait();
            current = apEntry->Ctrl.load();
        }
        expected = current;
        state = current & EntryBase::stateMask;
    } while (!finished);
    return result;
}

}
}   // namespace ns_BSResource_EntryDBBaseUtil_DemandEntryAction

// @f4 0x141b6dca0  bsresource/BSResourceEntryDB.cpp:382
namespace ns_BSResource_EntryDBBaseUtil_PostDemandEntryAction {
template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

struct EntryDBBaseUtil
{
    static void PostDemandEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6dca0
void EntryDBBaseUtil::PostDemandEntryAction(EntryBase* apEntry)
{
    unsigned int uiOld = apEntry->uiCtrl.value;
    for (;;)
    {
        unsigned int uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x30000000u);
        if (uiPrev == uiOld)
            break;
        uiOld = uiPrev;
    }
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_PostDemandEntryAction

// @f4 0x141b6dd10  bsresource/BSResourceEntryDB.cpp:285
namespace ns_BSResource_EntryDBBaseUtil_GetOrCreateEntryStream {
struct EntryBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct LookupResult
{
    void* unk00;
};

struct Location
{
    virtual void unk00();
    virtual void DoMount();
    virtual void DoUnmount();
    virtual int DoCreateStream(void* value, void* state, void** context, bool flag, void* extra);
};

extern uint8_t BSResource_AllowRuntimeStreamCreation;

void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* context, void* state);
bool BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* callContext);
bool BSResource_SDirectory2_Retrieve_ID_Stream(void* target, EntryBase* context, void* state);
LookupResult* BSResource_SDirectory2_GetReader(void** callContext);

int BSResource_EntryDBBaseUtil_GetOrCreateEntryStream(EntryBase* context, void* apNameText, Location* apSearchLocation, void* arspResult)
{
    int result = 1;
    void* callContext;

    LookupResult* lookup = BSResource_SDirectory2_GetReader(&callContext);
    bool found = BSResource_SDirectory2_Retrieve_ID_Stream(lookup->unk00, context, arspResult);
    BSResource_SDirectory2_HandlePolicy_ReleaseReader(callContext);

    if (found)
    {
        result = 0;
    }
    else if (BSResource_AllowRuntimeStreamCreation != 0 && apSearchLocation != 0)
    {
        callContext = 0;
        if (apNameText != 0)
            result = apSearchLocation->DoCreateStream(apNameText, arspResult, &callContext, false, 0);
        else
            result = 2;
    }

    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(&context->unk10, arspResult);
    return result;
}
}   // namespace ns_BSResource_EntryDBBaseUtil_GetOrCreateEntryStream

// @f4 0x141b6dde0  bsresource/BSResourceEntryDB.cpp:526
namespace ns_BSResource_EntryDBBaseUtil_LoadEntryFromQueueAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template<class T> class BSTAtomicValue {
public:
    T Value;
    typedef volatile long InterlockedWord;
    T load() const { return Value; }
    T compareExchange(T expected, T desired) {
        return _InterlockedCompareExchange(reinterpret_cast<InterlockedWord*>(&Value), desired, expected);
    }
};

struct BSSafeSleep {
    unsigned retries;

    BSSafeSleep() : retries(0) {}
    void Wait() {
        if (retries < 10000) {
            ++retries;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

namespace BSResource {
enum ErrorCode : unsigned { Success, NotExist };
class Stream;
}

template<class T, template<class> class Policy> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;

template<> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
    typedef BSResource::Stream Stream;
public:
    Stream* pPtr;
    const BSTSmartPointer& operator=(const BSTSmartPointer&);
};

namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
struct FileID { unsigned uiFile, uiExt; };
struct ID : FileID { unsigned uiDir; };
class Location;
struct EntryBase {
    enum : unsigned { stateMask = 0x70000000, payloadMask = 0x07ffffff };
    ID NameID;
    BSTAtomicValue<volatile unsigned> Ctrl;
    StreamPtr pStream;
};
struct EntryDBBaseUtil {
    enum LoadFromQueueAction { NoAction, Release, Load };
    LoadFromQueueAction LoadEntryFromQueueAction(const char*, EntryBase*, StreamPtr&, bool);
    static ErrorCode GetOrCreateEntryStream(EntryBase*, const char*, Location*, StreamPtr&);

    Location* pRootLocation;
    unsigned ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

// src: PC_PDB_2019 0x141b6dde0
EntryDBBaseUtil::LoadFromQueueAction EntryDBBaseUtil::LoadEntryFromQueueAction(
    const char* apNameText, EntryBase* apEntry, StreamPtr& arspStream, bool abSkipIfBusy) {
    unsigned expected = apEntry->Ctrl.load();
    BSSafeSleep wait;
    LoadFromQueueAction action = NoAction;
    bool finished = false;
    unsigned current = expected;
    unsigned state = expected & EntryBase::stateMask;
    while (!finished) {
        if (bAllowDeadLoadSkipping && (expected == 0x10000001 || expected == 0x20000001)) {
            current = apEntry->Ctrl.compareExchange(expected, 0);
            finished = current == expected;
        } else if (expected == 0x30000001) {
            current = apEntry->Ctrl.compareExchange(expected, 0x40000000);
            if (current == expected) {
                action = Release;
                finished = true;
            }
        } else if (state == 0x10000000 || state == 0x20000000) {
            auto& control = apEntry->Ctrl;
            expected &= 0x7fffffff;
            unsigned reserved = (expected & EntryBase::payloadMask) | 0xa0000000;
            current = control.compareExchange(expected, reserved);
            if (current == expected) {
                if (apEntry->pStream.pPtr) {
                    arspStream = apEntry->pStream;
                    action = Load;
                    finished = true;
                } else if (GetOrCreateEntryStream(apEntry, apNameText, pRootLocation, arspStream) == Success) {
                    action = Load;
                    finished = true;
                } else {
                    unsigned previous = reserved;
                    for (;;) {
                        unsigned released = ((previous & EntryBase::payloadMask) - 1) | 0x50000000;
                        current = control.compareExchange(previous, released);
                        if (current == previous)
                            break;
                        wait.Wait();
                        previous = current;
                    }
                    finished = true;
                }
            } else if (abSkipIfBusy && (current & 0x80000000)) {
                unsigned previous = current;
                current = control.compareExchange(previous, previous - 1);
                finished = current == previous;
            } else {
                wait.Wait();
            }
        } else if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
            unsigned released = ((expected & EntryBase::payloadMask) - 1) | state;
            current = apEntry->Ctrl.compareExchange(expected, released);
            finished = current == expected;
        }
        expected = current;
        state = current & EntryBase::stateMask;
    }
    return action;
}

}
}   // namespace ns_BSResource_EntryDBBaseUtil_LoadEntryFromQueueAction

// @f4 0x141b6e080  bsresource/BSResourceEntryDB.cpp:623
namespace ns_BSResource_EntryDBBaseUtil_PostLoadEntryFromQueueAction {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6e080 (BSResource/BSResourceEntryDB.cpp)
    template <class T>
    struct BSTAtomicValue
    {
        T CompareExchange(T aNew, T aOld)
        {
            return _InterlockedCompareExchange((long*)&value, aNew, aOld);
        }

        T value;
    };

    struct EntryBase
    {
        char NameID[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;   // 0c
    };

    struct EntryDBBaseUtil
    {
        enum LoadFromQueueAction
        {
            kKeep = 0,
            kRemove = 1
        };

        static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);
    };

    // src: PC_PDB_2019 0x141b6e080
    EntryDBBaseUtil::LoadFromQueueAction EntryDBBaseUtil::PostLoadEntryFromQueueAction(EntryBase* apEntry)
    {
        LoadFromQueueAction action = kKeep;
        bool done = false;
        unsigned int ctrl = apEntry->Ctrl.value;
        do
        {
            unsigned int previous;
            unsigned int count = ctrl & 0x7ffffff;
            if (count == 1)
            {
                previous = apEntry->Ctrl.CompareExchange(0x40000000, ctrl);
                if (previous == ctrl)
                {
                    action = kRemove;
                    done = true;
                }
            }
            else
            {
                previous = apEntry->Ctrl.CompareExchange((count - 1) | 0x30000000, ctrl);
                done = previous == ctrl;
            }
            ctrl = previous;
        } while (!done);
        return action;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_PostLoadEntryFromQueueAction

// @f4 0x141b6e100  bsresource/BSResourceEntryDB.cpp:655
namespace ns_BSResource_EntryDBBaseUtil_ReleaseEntryAction {
template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e100
bool EntryDBBaseUtil::ReleaseEntryAction(EntryBase* apEntry)
{
    unsigned int uiOld = apEntry->uiCtrl.value;
    bool bDone = false;
    bool bResult = false;
    do
    {
        unsigned int uiPrev;
        if (uiOld == 0x30000001u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                bDone = true;
                bResult = true;
            }
        }
        else
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, uiOld - 1);
            bDone = (uiPrev == uiOld);
        }
        uiOld = uiPrev;
    } while (!bDone);
    return bResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_ReleaseEntryAction

// @f4 0x141b6e170  bsresource/BSResourceEntryDB.cpp:730
namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

enum ErrorCode
{
    ERROR_NONE = 0,
    ERROR_ONE = 1,
    ERROR_SIX = 6
};

struct EntryDBBaseUtil
{
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e170
ErrorCode EntryDBBaseUtil::RequestUserCreateAction(EntryBase* apEntry)
{
    ErrorCode eResult = ERROR_SIX;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x20000000u);
            if (uiPrev == uiOld)
            {
                eResult = ERROR_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = ERROR_NONE;
            default:
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB

// @f4 0x141b6e240  bsresource/BSResourceEntryDB.cpp:779
extern "C" int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(void* self);
extern "C" void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* self, void* arg);

extern "C" int BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSTSmartPointer(void* self, void* arg)
{
    int result = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(self);
    if (result == 1) {
        BSTSmartPointer_operator_assign_BSResource_TESDataHandler(reinterpret_cast<uint8_t*>(self) + 0x10, arg);
    }
    return result;
}

// @f4 0x141b6e290  bsresource/BSResourceEntryDB.cpp:791
namespace ns_BSResource_EntryDBBaseUtil_DemandUserCreateAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

enum RequestAction
{
    REQUEST_NONE = 0,
    REQUEST_ONE = 1
};

struct EntryDBBaseUtil
{
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e290
RequestAction EntryDBBaseUtil::DemandUserCreateAction(EntryBase* apEntry)
{
    RequestAction eResult = REQUEST_NONE;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u || uiState == 0x20000000u || uiState == 0x10000000u)
        {
            unsigned int uiExpected = uiOld & 0x7FFFFFFFu;
            uiPrev = apEntry->uiCtrl.CompareExchange(uiExpected, (uiExpected & 0x7FFFFFFu) | 0xA0000000u);
            if (uiPrev == uiExpected)
            {
                eResult = REQUEST_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = REQUEST_NONE;
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_DemandUserCreateAction

// @f4 0x141b6e370  bsresource/BSResourceEntryDB.cpp:686
namespace ns_BSResource_EntryDBBaseUtil_TryFailEntryAction {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};
enum TryFailAction
{
    TRYFAIL_NONE = 0,
    TRYFAIL_ONE = 1
};

struct EntryDBBaseUtil
{
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e370
TryFailAction EntryDBBaseUtil::TryFailEntryAction(EntryBase* apEntry)
{
    BSSafeSleep kSleeper;
    bool bDone = false;
    TryFailAction eResult = TRYFAIL_NONE;
    unsigned int uiOld = apEntry->uiCtrl.value & 0x7FFFFFFFu;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiOld == 0x30000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                eResult = TRYFAIL_ONE;
                bDone = true;
            }
        }
        else if (uiState == 0 || uiState == 0x10000000u || uiState == 0x20000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x50000000u);
            bDone = (uiPrev == uiOld);
            if (!bDone)
            {
                kSleeper.DoSleep();
            }
        }
        else if (uiState == 0x30000000u || uiState == 0x40000000u || uiState == 0x50000000u)
        {
            if (uiState != 0x60000000u)
                bDone = true;
        }
        uiOld = uiPrev & 0x7FFFFFFFu;
        uiState = uiPrev & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace ns_BSResource_EntryDBBaseUtil_TryFailEntryAction

// @f4 0x141b6e480  bsresource/BSResourceEntryDB.cpp:903
namespace ns_BSResource_EntryDBBaseUtil_ForceWaitAction {
extern bool BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern DWORD BSResource_IEntryDB_PrimaryLoadingThreadID;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

template <class T>
struct BSTAtomicValue
{
    T value;

    unsigned int CompareExchange(T desired, T expected)
    {
        // vccorlib.h:202 declares the destination as long volatile *.
        return _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&value), desired, expected);
    }
};

namespace BSResource
{
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    struct ID : FileID
    {
        unsigned int dir;
    };

    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        enum TryFailAction { kDefaultAction, kTransitionAction }; // names inferred
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    // src: PC_PDB_2019 0x141b6e480
    EntryDBBaseUtil::TryFailAction EntryDBBaseUtil::ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB)
    {
        unsigned int retries = 0;
        bool done = false;
        unsigned int expected = apEntry->Ctrl.value & 0x7FFFFFFF;
        unsigned int state = expected & 0x70000000;
        TryFailAction action = kDefaultAction;
        unsigned int observed = expected;
        do {
            if (expected == 0x30000000) {
                observed = apEntry->Ctrl.CompareExchange(0x40000000, expected);
                if (observed == expected) {
                    action = kTransitionAction;
                    done = true;
                }
            } else if (state == 0x10000000 || state == 0x20000000) {
                if (BSResource_IEntryDB_bPrimaryLoadingThreadActive && GetCurrentThreadId() != BSResource_IEntryDB_PrimaryLoadingThreadID) {
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } else {
                    arIEntryDB.FlushLoads(0, 7);
                }
                observed = apEntry->Ctrl.value;
            } else if (state == 0) {
                observed = apEntry->Ctrl.CompareExchange((expected & 0x07FFFFFF) | 0x50000000, expected);
                done = observed == expected;
                if (!done) {
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                }
            } else if (state == 0x30000000 || state == 0x40000000 ||
                       state == 0x50000000 || state == 0x60000000) {
                if (state != 0x60000000)
                    done = true;
            }
            expected = observed & 0x7FFFFFFF;
            state = observed & 0x70000000;
        } while (!done);
        return action;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_ForceWaitAction

// @f4 0x141b6e600  bsresource/BSResourceEntryDB.cpp:836
namespace ns_BSResource_EntryDBBaseUtil_WaitForEntry {
typedef unsigned __int64 ULONGLONG;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) ULONGLONG __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD);

extern bool BSResource_IEntryDB_bPrimaryLoadingThreadActive;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
extern __declspec(thread) bool (*IEntryDBThreadData_pOnWaitHandleCB)();


namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    // src: PC_PDB_2019 BSResource::EntryBase::Ctrl
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        static bool WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB);
    };

    typedef BSTAtomicValue<volatile unsigned int> EstateValue;

    struct RetryBox
    {
        unsigned int count;
    };

    // src: PC_PDB_2019 0x141b6e600
    bool EntryDBBaseUtil::WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB)
    {
        EstateValue estate;
        estate.value = apEntry->Ctrl.value & 0x70000000;
        RetryBox retryBox;
        retryBox.count = 0;
        ULONGLONG lastTick = GetTickCount64();
        bool keepWaiting = true;
        bool pending = true;
        bool flushed = false;
        do {
            switch (estate.value) {
            case 0:
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                pending = false;
                break;
            default:
                if (flushed) {
                    keepWaiting = false;
                } else if (!abFlush && BSResource_IEntryDB_bPrimaryLoadingThreadActive) {
                    ULONGLONG now = GetTickCount64();
                    if (now - lastTick > 10) {
                        BSResource_IEntryDB_QRequestQueuedCB_instance();
                        lastTick = now;
                    }
                    if (!IEntryDBThreadData_pOnWaitHandleCB()) {
                        if (retryBox.count < 10000) {
                            ++retryBox.count;
                            Sleep(0);
                        } else {
                            Sleep(1);
                        }
                    }
                } else {
                    arIEntryDB.FlushLoads(0, auiMaxPriority);
                    flushed = true;
                }
                estate.value = apEntry->Ctrl.value & 0x70000000;
                break;
            }
        } while (keepWaiting && pending);
        return !pending;
    }
}
}   // namespace ns_BSResource_EntryDBBaseUtil_WaitForEntry

// @f4 0x141b6e780  bsresource/BSResourceEntryDB.cpp:19
// Always false (a trivial override).
bool IEntryDBThreadData_DefaultWaitHandleCB()
{
    return false;
}

// @f4 0x141b6e790  bsresource/BSResourceEntryDB.cpp:188
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* BSResourceEntryDB_lambda_11bd7638_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}

// @f4 0x141b6e7b0  bsresource/BSResourceEntryDB.cpp:160
namespace ns_BSResourceEntryDB_lambda_11bd7638_operator_call {
struct PostFlushNotify
{
    virtual void Unknown00();
    virtual bool Accept();              // 0x08
    virtual void Release();             // 0x10
    volatile long state;                // 0x08
    char pad0c[4];
    void* next;                         // 0x10
};

struct List
{
    void** tail;
};

struct Collector
{
    void* pad00;
    List* list;               // 0x08
    uint32_t* count;                    // 0x10

    void BSResourceEntryDB_lambda_11bd7638_operator_call(PostFlushNotify* item);
};

void Collector::BSResourceEntryDB_lambda_11bd7638_operator_call(PostFlushNotify* apNotify)
{
    long previous = _InterlockedCompareExchange(&apNotify->state, 1, 0);
    if (previous == 0)
    {
        _mm_mfence();
        if (apNotify->Accept())
        {
            *list->tail = apNotify;
            list->tail = &apNotify->next;
            ++*count;
            _mm_mfence();
            apNotify->state = 0;
        }
        else
        {
            apNotify->state = 0;
            apNotify->Release();
        }
    }
    else if (previous == 2)
    {
        apNotify->Release();
    }
}
}   // namespace ns_BSResourceEntryDB_lambda_11bd7638_operator_call

// @f4 0x141b6e850  bsresource/bsresourceentryqueue.h:313
namespace ns_BSResource_EntryBucketQueue_LooseProcessAbsolute {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueuedTask
{
    void* vtable;
    long state;
    QueuedTask* next;
};

struct TaskQueue
{
    long lock;
    QueuedTask* head;
    QueuedTask** tailLink;

    void Acquire()
    {
        uint32_t yields = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (yields < 10000)
            {
                ++yields;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    bool TryPop(QueuedTask*& task)
    {
        Acquire();
        QueuedTask* first = head;
        bool found;
        if (first)
        {
            task = first;
            head = first->next;
            first->next = 0;
            found = true;
            if (!head)
            {
                tailLink = &head;
            }
        }
        else
        {
            found = false;
        }
        Release();
        return found;
    }
};

struct TaskDispatcher;
void BSResourceEntryDB_lambda_11bd7638_operator_call(TaskDispatcher* dispatcher, QueuedTask* task);

void BSResource_EntryBucketQueue_LooseProcessAbsolute(TaskQueue* queues, uint32_t auiBucket, TaskDispatcher* aFunctor)
{
    TaskQueue& queue = queues[auiBucket];
    if (queue.head)
    {
        QueuedTask* task = 0;
        while (queue.TryPop(task))
        {
            BSResourceEntryDB_lambda_11bd7638_operator_call(aFunctor, task);
        }
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_LooseProcessAbsolute

// @f4 0x141b6ea30
namespace ns_BSResource_IEntryDB_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        virtual ~IEntryDB() {}
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB* object, unsigned int flags)
{
    object->BSResource::IEntryDB::~IEntryDB();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_IEntryDB_scalar_deleting_dtor

// @f4 0x141b6ea80
namespace ns_BSResource_IEntryDB_PostFlushNotify_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVPostFlushNotify@IEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify() {}
        };
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB::PostFlushNotify's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB::PostFlushNotify* object, unsigned int flags)
{
    object->BSResource::IEntryDB::PostFlushNotify::~PostFlushNotify();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSResource_IEntryDB_PostFlushNotify_scalar_deleting_dtor

// @f4 0x141b6ead0  bsresource/bsresourcelocation.h:137
// Resource entry database interface; only the queried virtual slot is modelled.
class BSResourceEntryDB {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual int Query(void* key, unsigned int mode, long long* found, char flag, long long value);
};

int BSResource_Location_CreateStream(BSResourceEntryDB* db, void* key, unsigned int mode, char flag, long long value)
{
    long long found = 0;
    if (key)
        return db->Query(key, mode, &found, flag, value);
    return 2;
}

// @f4 0x141b6eb10  bsresource/bsresourceentryqueue.h:59
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word that is 1 while held.
struct BSNonReentrantSpinLock {
    // Takes the lock, giving up the processor between tries: without sleeping for the first 10000 tries, then
    // one millisecond at a time.
    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }

    long state;
};


// A locked list that nodes are appended to.
struct LockedList {
    void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join(ListNode* first, ListNode** lastLink);

    BSNonReentrantSpinLock lock;
    uint64_t unk08;
    ListNode** tailLink;
};

// Appends a chain of nodes: first is its first node and lastLink the link field of its last one.
void LockedList::BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join(ListNode* apHead, ListNode** appTail)
{
    if (apHead) {
        lock.Lock();
        *tailLink = apHead;
        tailLink = appTail;
        lock.Unlock();
    }
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Join

// @f4 0x141b6ebd0  bsresource/bsresourceentryqueue.h:377
namespace ns_BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute {
// src: PC_PDB_2019 0x141b6ebd0 (BSResource/BSResourceEntryDB.cpp)
// EntryBucketQueue::MergeBucketsFromToAbsolute: for each of the auiFrom - auiTo buckets after the first, takes its whole
// entry list under the bucket's lock and joins it onto the queue of bucket auiTo.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;   // 00
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify;
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<T>): a locked singly linked list with a tail pointer
    template <class T>
    class EntryQueue
    {
    public:
        void Join(T* apHead, T** appTail);

        BSNonReentrantSpinLock QueueLock;   // 00
        T* pHead;                           // 08
        T** ppTail;                         // 10
    };

    // src: PC_PDB_2019 (BSResource::EntryBucketQueue<T, N>)
    template <class T, unsigned int N>
    struct EntryBucketQueue
    {
        void MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);

        EntryQueue<T> Buckets[N];      // 00
        volatile unsigned int uiStep;  // c0
    };

    // src: PC_PDB_2019 0x141b6ebd0
    template <class T, unsigned int N>
    void EntryBucketQueue<T, N>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo)
    {
        if (auiFrom > auiTo)
        {
            unsigned int uiCount = auiFrom - auiTo;
            EntryQueue<T>& kDest = Buckets[auiTo];
            unsigned int uiIndex = 0;
            while (uiCount)
            {
                ++uiIndex;
                --uiCount;
                T* pHead = 0;
                T** ppTail = 0;
                bool bTaken = false;
                {
                    BSNonReentrantSpinLock* pLock = &Buckets[uiIndex].QueueLock;
                    pLock->Lock();
                    if (Buckets[uiIndex].pHead)
                    {
                        ppTail = Buckets[uiIndex].ppTail;
                        pHead = Buckets[uiIndex].pHead;
                        Buckets[uiIndex].pHead = 0;
                        Buckets[uiIndex].ppTail = &Buckets[uiIndex].pHead;
                        bTaken = true;
                    }
                    if (pLock)
                        pLock->Unlock();
                }
                if (bTaken)
                    kDest.Join(pHead, ppTail);
            }
        }
    }

    template void EntryBucketQueue<IEntryDB::PostFlushNotify, 8>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);
}
}   // namespace ns_BSResource_EntryBucketQueue_MergeBucketsFromToAbsolute

// @f4 0x141b6ed00  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct PostFlushNotify
{
    char pad00[0x10];
    PostFlushNotify* pNext;       // 0x10
};

struct Queue
{
    bool BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop(PostFlushNotify** out);

    volatile long lock;         // 0x00
    char pad04[4];
    PostFlushNotify* head;       // 0x08
    PostFlushNotify** tail;      // 0x10
};

bool Queue::BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop(PostFlushNotify** arpEntry)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    PostFlushNotify* node = head;
    if (node)
    {
        *arpEntry = node;
        head = node->pNext;
        node->pNext = 0;
        result = true;
        if (!head)
            tail = &head;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lock, 0);
    return result;
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Pop

// @f4 0x141b6eda0  bsresource/bsresourceentryqueue.h:101
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct PostFlushNotify;  // src: PDB 1.10.155

// One lock-protected queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    uint32_t reserved;
    PostFlushNotify* pHead;
    PostFlushNotify** ppTail;
};

// src: PDB 1.10.155 BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::PopAll
__int64 __fastcall BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll(EntryQueue* queue, PostFlushNotify** arpHead, PostFlushNotify*** arppTail)
{
    unsigned int spin = 0;
    unsigned char tookEntry = 0;

    while (_InterlockedCompareExchange(&queue->lock, 1L, 0L) != 0L)
    {
        if (spin < 10000)
        {
            ++spin;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    PostFlushNotify* head = queue->pHead;
    PostFlushNotify** headSlot = &queue->pHead;
    if (head != nullptr)
    {
        *arpHead = head;
        tookEntry = 1;
        *arppTail = queue->ppTail;
        *headSlot = nullptr;
        queue->ppTail = headSlot;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0L);
    return tookEntry;
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_PopAll

// @f4 0x141b6ee80  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push {
struct FreeNode {
    FreeNode* next;
};

struct FreeList {
    BSSpinLock lock;
    uint32_t m_numElem;
    uint32_t unk0c;
    void** tail;
};

void BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push(FreeList* list, void* apEntry)
{
    if (apEntry == 0)
        return;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&list->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    *list->tail = apEntry;
    list->tail = (void**)((char*)apEntry + 0x10);

    _mm_mfence();
    _InterlockedExchange((long*)&list->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_BSResource_IEntryDB_PostFlushNotify_Push
