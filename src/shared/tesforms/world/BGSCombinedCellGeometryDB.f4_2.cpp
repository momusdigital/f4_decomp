// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <new>
#include "NiAVObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/QueuedFile.h"
#include "NiPointer.h"
#include "types/BSGeometry.h"
#include "types/BSFadeNode.h"

// @f4 0x1403640e0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:880
namespace ns_BGSCombinedCellGeometryDB_LoadTask_ctor_ExtraCombinedRefs {
class ExtraCombinedRefs;
enum IO_TASK_PRIORITY : int;

namespace BGSCombinedCellGeometryDB {
class Data;
struct DBTraits;
namespace ModelDB {
struct DBTraits;
}
}

namespace BSResource {
class IEntryDB {
public:
    class PostFlushNotify {
    public:
        virtual ~PostFlushNotify();
        virtual void PostFlush();
    };
};

template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry;

template <class T, class DB> class RHandleType {
public:
    RHandleType() : entry(nullptr) {}
    RHandleType(RHandleType&& other) : entry(other.entry) { other.entry = nullptr; }
    ~RHandleType();

private:
    T* entry;
};
}


class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool startSuspended);
    virtual ~BSQueuedResourceCollectionBase();

protected:
    virtual void DoClearHandles();

private:
    unsigned char queuedCollectionFields[0x20];
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

struct QueuedHandleArray {
    uint32_t capacity;
    uint32_t alignmentPadding;
    unsigned char inlineStorage[0x30];
    BSTArrayBase count;

    QueuedHandleArray() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
};

template <class EntryDB, unsigned int policy> class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    explicit BSQueuedResourceCollection(IO_TASK_PRIORITY priority)
        : BSQueuedResourceCollectionBase(priority, nullptr, false), loadIndex(-1) {}
    virtual ~BSQueuedResourceCollection();
    virtual void PostFlush();

private:
    QueuedHandleArray handles;
    uint32_t handleState;
    int loadIndex;
    unsigned char queueTail[0xc];
};

extern const unsigned char BSTScatterTableKernel_deadbeef_BSFadeNode[];

struct ClonedGeometryMap {
    uint32_t tableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const void* sentinel;
    uint64_t allocatorState;
    void* entries;

    ClonedGeometryMap() : capacity(0), freeCount(0), freeIndex(0), sentinel(BSTScatterTableKernel_deadbeef_BSFadeNode), entries(nullptr) {}
    ~ClonedGeometryMap();
};

class Unknown {
public:
    Unknown(const Unknown& other);
    ~Unknown();

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

typedef Unknown CombinedRefIDs;

class ExtraCombinedRefs {
public:
    unsigned char extraDataFields[0x48];
    CombinedRefIDs combinedRefIDs;
};

namespace BGSCombinedCellGeometryDB {
typedef BSResource::EntryDB<DBTraits> GeometryDB;
typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, GeometryDB>::CArgs> GeometryEntry;
typedef BSResource::RHandleType<GeometryEntry, GeometryDB> GeometryHandle;
typedef BSQueuedResourceCollection<BSResource::EntryDB<ModelDB::DBTraits>, 2> ModelCollection;

class LoadTask : public ModelCollection {
public:
    LoadTask(GeometryHandle&& entry, unsigned int cellID, const ExtraCombinedRefs* refs, IO_TASK_PRIORITY priority);
    virtual ~LoadTask();

protected:
    virtual void DoClearHandles();

private:
    ClonedGeometryMap clones;
    CombinedRefIDs combinedRefIDs;
    GeometryHandle geometry;
    void* visibility;
    void* loadContext;
    unsigned int loadedCount;
    unsigned int cellID;
    int requestIndex;
};

// src: PC_PDB_2019 0x1403640e0
LoadTask::LoadTask(GeometryHandle&& amHandle, unsigned int cellID, const ExtraCombinedRefs* apExtra, IO_TASK_PRIORITY aePriority)
    : ModelCollection(aePriority), combinedRefIDs(apExtra->combinedRefIDs), geometry(static_cast<GeometryHandle&&>(amHandle)),
      visibility(nullptr), loadContext(nullptr), loadedCount(0), cellID(cellID), requestIndex(-1) {}
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_ctor_ExtraCombinedRefs

// @f4 0x1403641f0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:895
namespace ns_BGSCombinedCellGeometryDB_LoadTask_ctor {
// src: PC_PDB_2019 0x1403641f0

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);
extern void BSTArrayBase_ctor(BSTArrayBase* p);

template <class T, class TAlloc>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
    TAlloc alloc;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_0 = 0
};


namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };

    template <class TTraits>
    class EntryDB {};

    template <class TData, class TCArgs>
    class Entry {};

    template <class TTraits, class TDB>
    struct EntryDBTraits {
        struct CArgs {};
    };

    template <class TEntry, class TDB>
    class RHandleType {
    public:
        RHandleType() : ptr(0) {}
        RHandleType(RHandleType&& other) : ptr(other.ptr) { other.ptr = 0; }
        TEntry* ptr;
    };
}

class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY aePriority, QueuedFile* apParent, bool abFlag);
    uint64_t unk68;
    uint64_t pNext;
    uint64_t unk78;
    uint64_t unk80;
};

template <class TEntryDB, int N>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY aePriority)
        : BSQueuedResourceCollectionBase(aePriority, 0, false)
        , unk88(0x80000000)
    {
        BSTArrayBase_ctor(&unkC0);
        unkC8 = -1;
    }

    uint32_t unk88; // +0x88
    uint32_t unk8C;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSTArrayBase unkC0; // +0xc0
    uint32_t unkC4; // +0xc4
    int32_t unkC8; // +0xc8
};

class BSGeometry;
class BSFadeNode;
struct BSTDefaultScatterTable {};

extern "C" const uint32_t BSTScatterTableKernel_deadbeef_BSFadeNode;

template <class K, class V, class Table>
class BSTHashMap {
public:
    BSTHashMap()
        : unk0C(0)
        , unk10(0)
        , unk14(0)
        , sentinel(&BSTScatterTableKernel_deadbeef_BSFadeNode)
        , unk28(0)
    {
    }
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C; // +0x0c (+0xdc)
    uint32_t unk10; // +0x10 (+0xe0)
    uint32_t unk14; // +0x14 (+0xe4)
    const uint32_t* sentinel; // +0x18 (+0xe8)
    uint64_t unk20;
    uint64_t unk28; // +0x28 (+0xf8)
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    struct BSVisDB { struct DBTraits {}; };
}
template <class T> struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R> class BSTSmartPointer {};

// src: PC_PDB_2019 0x1403641f0
namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits {};
    namespace ModelDB {
        struct DBTraits {};
        typedef BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2> QueuedHandles;
    }

    typedef BSResource::RHandleType<BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > DataHandle;
    typedef BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount<BSPrecomputedVisibility::CellVisibilityData> >, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > VisHandle;

    class LoadTask : public ModelDB::QueuedHandles {
    public:
        LoadTask(DataHandle&& amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority);

        BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, BSTDefaultScatterTable> CloneMap; // +0xd0
        BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA; // +0x100
        DataHandle hData; // +0x118
        VisHandle hVis; // +0x120
        uint32_t CloneMapLock; // +0x128
        uint32_t QueuedTasks; // +0x12c
        uint32_t CompletedTasks; // +0x130
        unsigned int CellID; // +0x134
        unsigned int PhysicsHandleIndex; // +0x138
        uint32_t unk13C;
    };

    // src: PC_PDB_2019 0x1403641f0
    LoadTask::LoadTask(DataHandle&& amHandle, unsigned int aCellID, IO_TASK_PRIORITY aePriority)
        : ModelDB::QueuedHandles(aePriority)
        , hData(static_cast<DataHandle&&>(amHandle))
        , hVis()
        , CloneMapLock(0)
        , QueuedTasks(0)
        , CompletedTasks(0)
        , CellID(aCellID)
        , PhysicsHandleIndex(0xffffffff)
    {
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_ctor

// @f4 0x140364600  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1794
namespace ns_BGSCombinedCellGeometryDB_Unpacker_ThreadData_ctor {
extern const void* BSTCommonStaticMessageQueue_vftable_ModelDB[];
void BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void*);
struct QueueStorage { QueueStorage() { BSTLocklessQueue_ObjQueueBase_ctor_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(this); } char storage[394240]; };
struct StaticMessageQueueABI {
    const void* const* vtable;
    __declspec(align(128)) char QueueBuffer[394240];
    QueueStorage* pLLQueue;
    StaticMessageQueueABI():vtable(BSTCommonStaticMessageQueue_vftable_ModelDB) { pLLQueue=new(QueueBuffer) QueueStorage; }
};
class BSSemaphore {
public:
    HANDLE handle;
    BSSemaphore(long initial,long maximum):handle(CreateSemaphoreA(0,initial,maximum,0)) {}
};
class BSEventFlag {
public:
    HANDLE handle;
    BSEventFlag():handle(CreateEventA(0,TRUE,FALSE,0)) {}
};
class BSCriticalSection {
public:
    CRITICAL_SECTION section;
    BSCriticalSection() { InitializeCriticalSection(&section); }
};
template<class T> class BSTAtomicValue {
public:
    T Value;
    BSTAtomicValue(T value=0) { Value=value; }
};
namespace BGSCombinedCellGeometryDB { namespace Unpacker {
struct ThreadData {
    StaticMessageQueueABI Queue;
    BSSemaphore TaskSema,AvailSema;
    BSEventFlag InternalWorkersPaused,InternalWorkersResumed;
    BSCriticalSection PauseProt;
    BSTAtomicValue<volatile unsigned int> ActiveCount,WorkingCount,ExternalWorkersActive;
    volatile bool bPauseSignal,bExit;
    ThreadData();
};
// src: PC_PDB_2019 0x140364600
ThreadData::ThreadData():TaskSema(0,0x40000000),AvailSema(8192,8192),bPauseSignal(false),bExit(false) {}
} }
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_ThreadData_ctor

// @f4 0x140372380  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1966
namespace ns_BGSCombinedCellGeometryDB_Unpacker_Update {
// Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp
// src: PC_PDB_2019 0x140372380
// void BGSCombinedCellGeometryDB::Unpacker::Update(unsigned int aTimeoutMS)

// Gamebryo's reference-counted pointer (NiPointer<T>): null by default, releases its object on destruction.
template <class T>
class NiRefPtr
{
public:
    NiRefPtr() : _ptr(0) {}
    ~NiRefPtr() { T* ptr = _ptr; if (ptr) ptr->DecRefCount(); }
    operator T*() const { return _ptr; }
    T* operator->() const { return _ptr; }

    T* _ptr;
};

namespace BSVisit
{
    enum BSVisitControl { kVisitContinue, kVisitStop };

    template <class Visitor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, Visitor& aVisitor);
}

namespace BGSCombinedCellGeometryDB { class LoadTask; }

// The functor the game's 0x140372270 and the worker thread pass to BSVisit::TraverseScenegraphGeometries.
struct Lambda
{
    BGSCombinedCellGeometryDB::LoadTask* task;

    BSVisit::BSVisitControl operator()(NiAVObject* apObject);
};

namespace BGSCombinedCellGeometryDB
{
    // A load of combined-cell geometry: owns the unpacked scenegraph and the counters the unpacker advances.
    class LoadTask
    {
    public:
        virtual ~LoadTask();

        void DecRefCount() { if (_InterlockedDecrement(&refCount) == 0) delete this; }

        unsigned char unk008[0x30 - 0x8];   // QueuedFile (vtable at 0), BSQueuedResourceCollectionBase
        volatile long refCount;       // 0x30
        long state;                   // 0x34
        unsigned char unk038[0x12c - 0x38];
        volatile long remaining;      // 0x12c
        volatile long processed;      // 0x130
        long priority;                // 0x134
        long unk138;                  // 0x138
    };

    namespace ModelDB
    {
        struct DBTraits
        {
            struct StorageType
            {
                NiRefPtr<NiAVObject> object;
                NiRefPtr<LoadTask> task;
            };
        };
    }

    typedef ModelDB::DBTraits::StorageType StorageType;

    // A fixed-capacity lock-free message queue (BSTCommonMessageQueue<T> is its interface).
    template <class T, unsigned int N>
    class BSTCommonStaticMessageQueue
    {
    public:
        virtual ~BSTCommonStaticMessageQueue();
        virtual bool Push(const T& arMessage);
        virtual bool TryPush(const T& arMessage);
        virtual bool Pop(T& arMessage);
        virtual bool TryPop(T& arMessage);
    };

    class Unpacker
    {
    public:
        void Update(unsigned int aTimeoutMS);

        unsigned char unk000[0x8];   // BSTSingletonSDM<Unpacker, BSTSingletonSDMOpStaticBuffer>
        // BSThread (0x50 B) with the owning ThreadData at +0x50; created as "UnpackTrishapeThread"
        class Thread
        {
        public:
            unsigned char unk000[0x50];
            void* data;
        };
        Thread Threads[1];            // 0x08
        unsigned char unk060[0x20];   // 0x60
        class ThreadData : public BSTCommonStaticMessageQueue<StorageType, 10>
        {
        public:
            unsigned char unk008[0x60500 - 0x8];   // the queue (ObjQueueBase at +0x80), its storage and book-keeping
            HANDLE workSemaphore;       // 0x60500: AddTask releases it, the worker thread and Update wait for it
            HANDLE freeSlotSemaphore;   // 0x60508: released when a queue entry is free again, AddTask waits for it
            HANDLE unk60510;
            HANDLE unk60518;
            CRITICAL_SECTION unk60520;
            volatile long unk60548;
            volatile long unk6054c;
            volatile long unk60550;
            bool unk60554;
            bool unk60555;
        };
        ThreadData Data;              // 0x80
    };
}

void BGSCombinedCellGeometryDB::Unpacker::Update(unsigned int aTimeoutMS)
{
    StorageType data;
    ULONGLONG startTime = GetTickCount64();
    ULONGLONG timeout = aTimeoutMS;

    // Q14: a single-trip outer loop around the time slice; it compiles away and keeps the frame of the original
    int once = 1;
    while (once--)
    {
        do
        {
            if (!Data.TryPop(data))
                break;

            WaitForSingleObject(Data.workSemaphore, 0);
            ReleaseSemaphore(Data.freeSlotSemaphore, 1, NULL);

            LoadTask* task = data.task;
            Lambda functor;
            functor.task = task;
            BSVisit::TraverseScenegraphGeometries(data.object._ptr, functor);
            _mm_mfence();
            InterlockedIncrement(&task->processed);
            InterlockedDecrement(&task->remaining);
        } while (GetTickCount64() - startTime <= timeout);
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_Unpacker_Update
