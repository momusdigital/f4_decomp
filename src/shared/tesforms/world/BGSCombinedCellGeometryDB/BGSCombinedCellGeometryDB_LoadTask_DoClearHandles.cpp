// src: PC_PDB_2019 0x140369f00 (function name)
// src: PDB 1.10.155 (class, struct, member, method and enumeration names, bases, layouts, virtual slots and
// template arguments of the stand-in types; untouched ranges are gaps named by their offset)
#include "f4_common.h"
#include "BSTArray.h"
#include "BSNonReentrantSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/IOTask.h"
#include "shared/QueuedFile.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"

template <unsigned int BufferBytes> class BSTSmallArrayHeapAllocator;
class BSGeometry;
class BSFadeNode;
class NiNode;

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;
    namespace BSVisDB
    {
        struct DBTraits;
    }
}


// src: PDB 1.10.155 (enumeration BS_TASK_STATE)
enum BS_TASK_STATE
{
    BS_TASK_STATE_PENDING = 0,
    BS_TASK_STATE_QUEUED = 1,
    BS_TASK_STATE_MOVING = 2,
    BS_TASK_STATE_RUNNING = 3,
    BS_TASK_STATE_FINISHED = 4,
    BS_TASK_STATE_COMPLETED = 5,
    BS_TASK_STATE_CANCELED = 6,
    BS_TASK_STATE_POST_PROCESSING = 7,
    BS_TASK_STATE_FORCE_DWORD = 0x7fffffff
};

// src: PDB 1.10.155 (enumeration IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IOPRIORITY_NONE = 0
};


// src: PDB 1.10.155 (enumeration MEM_CONTEXT)
enum MEM_CONTEXT { MEMC_NONE = 0 };


// src: PDB 1.10.155 (class template BSTSmartPointer: member pPtr; the size, 0x8)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount: Acquire and Release, declared only)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr);
};

namespace BSResource
{
    // src: PDB 1.10.155 (class IEntryDB: virtual slots 0 to 5, nested class PostFlushNotify with slots 0 to 2)
    class IEntryDB
    {
    public:
        class PostFlushNotify
        {
        public:
            virtual ~PostFlushNotify();
            virtual bool DoOnNotify() = 0;
            virtual void DoOnFinalize() = 0;

            unsigned char unknown008[0x10];
        };

        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
        virtual void FlushReleases() = 0;
        virtual bool DoLoadIfSameOrBetter(unsigned int auiPriority) = 0;
        virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo) = 0;
        virtual unsigned int UserFlush(void* apNotify, unsigned int auiCount) = 0;

        unsigned char unknown008[0xf8];
    };
}

// src: PDB 1.10.155 (class BSQueuedResourceCollectionBase: bases, primary virtual slots 0 to 20, members;
// the size, 0x88)
class BSQueuedResourceCollectionBase : public QueuedFile, protected BSResource::IEntryDB::PostFlushNotify
{
public:
    virtual void Cancel(BS_TASK_STATE aeState, void* apData);
    virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
    virtual void DoOnQueueMe();
    virtual void DoOnChildrenFinished();
    virtual void DoOnTaskFinished();
    virtual void DoOnCanceled();
    virtual void DoOnCollectionFinished();
    virtual void DoRequestHandles();
    virtual void DoRegisterPostFlush() = 0;
    virtual void DoClearHandles() = 0;
    virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority) = 0;
    virtual unsigned int DoGetBusyHandleCount() = 0;
    virtual void DoForceLoad() = 0;
    virtual bool TryCompleteTask();
    virtual void Requeue(IO_TASK_PRIORITY aePriority);

    unsigned int uiBusyCount;
    IO_TASK_PRIORITY ePreviousPriority;
    bool bWarnOnError;
    unsigned char unknown081[0x7];
};

namespace BSResource
{
    // src: PDB 1.10.155 (enumeration ErrorCode)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };

    // src: PDB 1.10.155 (enumeration ResourceState)
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    // src: PDB 1.10.155 (struct FileID: the file and extension constructors, members uiFile and uiExt; the size, 0x8)
    struct FileID
    {
        FileID(unsigned int auiFile, unsigned int auiExt);
        FileID();

        unsigned int uiFile;
        unsigned int uiExt;
    };

    // src: PDB 1.10.155 (struct ID: base FileID, member uiDir; the size, 0xc)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    // src: PDB 1.10.155 (struct EntryBase: members NameID, Ctrl and pStream; the size, 0x18)
    struct EntryBase
    {
        ID NameID;
        unsigned int Ctrl;
        unsigned char unknown010[0x8];
    };

    // src: PDB 1.10.155 (class template Entry: base EntryBase, members pNext, Data and UserFlags)
    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    public:
        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    template <class TTraits> class EntryDB;

    // src: PDB 1.10.155 (struct template EntryDBTraits: the nested CArgs)
    template <class TTraits, class TDatabase>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (struct DAP: the static Allocate and Deallocate)
    struct DAP
    {
        static void* Allocate(unsigned int auiSize);
        static void Deallocate(void* apPtr);
    };

    // src: PDB 1.10.155 (struct template EntryCacheTraits, the template argument of REntryCache; the typedef names are ours)
    template <class T, class TArgs, class TPolicy, unsigned int CountC>
    struct EntryCacheTraits
    {
        typedef Entry<T, TArgs> EntryType;
        typedef T StorageType;
        typedef TArgs ArgsType;
        typedef TPolicy PolicyType;
    };

    // src: PDB 1.10.155 (class template RHandleType: member pEntry and the dereference)
    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        TEntry* operator->() const { return pEntry; }

        TEntry* pEntry;
    };

    // src: PDB 1.10.155 (class template EntryQueue, the bucket queue's element: Push, members Lock, pHead and ppTail)
    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        BSNonReentrantSpinLock Lock;
        TEntry* pHead;
        TEntry** ppTail;
    };

    // src: PDB 1.10.155 (class template EntryBucketQueue: members Buckets and uiStep; the size, 0x68; Push and
    // its parameters)
    template <class TEntry, unsigned int BucketCount>
    class EntryBucketQueue
    {
    public:
        void Push(TEntry* apEntry, unsigned int auiStepDelay)
        {
            unsigned int uiIndex = uiStep + auiStepDelay;
            uiIndex &= (BucketCount - 1);
            Buckets[uiIndex].Push(apEntry);
        }

        EntryQueue<TEntry> Buckets[BucketCount];
        volatile unsigned int uiStep;
    };

    // src: PDB 1.10.155 (class template REntryCache: Remove and its parameter, members; the size, 0x80)
    template <class TTraits>
    class REntryCache
    {
    public:
        void Remove(const typename TTraits::EntryType* apEntry);

        unsigned int Ctrl;
        typename TTraits::EntryType** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        unsigned char unknown024[0x5c];
    };

    // src: PDB 1.10.155 (class template EntryDBBase: bases, members ECache, EStreamer and ReleaseQueue; the
    // size, 0x90680)
    template <class TTraits>
    class EntryDBBase
    {
    protected:
        unsigned char unknown000[0x80];
    public:
        REntryCache<EntryCacheTraits<typename TTraits::StorageType, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs, DAP, 64> > ECache;
        unsigned char unknown088[0x90500];
        EntryBucketQueue<Entry<typename TTraits::StorageType, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs>, 4> ReleaseQueue;
    };

    // src: PDB 1.10.155 (class template EntryDB: bases, Cancel and its parameter, virtual slots 0 to 5; the
    // size, 0x90800 for the ModelDB instance)
    template <class TTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<TTraits>
    {
    public:
        virtual ~EntryDB();
        virtual void CancelLoads();
        virtual void FlushReleases();
        virtual bool DoLoadIfSameOrBetter(unsigned int auiPriority);
        virtual void DoMergeLoadsFromTo(unsigned int auiFrom, unsigned int auiTo);
        virtual unsigned int UserFlush(void* apNotify, unsigned int auiCount);

        typedef TTraits TraitsType;
        void Cancel(RHandleType<Entry<typename TTraits::StorageType, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs>, EntryDB<TTraits> >& arHandle);

    };

    // src: PDB 1.10.155 (struct EntryDBBaseUtil: the static actions and their parameters)
    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static bool ReleaseEntryAction(EntryBase* apEntry);
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;
    class LoadTask;

    // src: PDB 1.10.155 (struct DBTraits: nested ArgsType; the storage type is Data*)
    struct DBTraits
    {
        struct ArgsType;
        typedef Data* StorageType;
    };

    namespace ModelDB
    {
        // src: PDB 1.10.155 (struct DBTraits: nested ArgsType and StorageType with members spNode and spOwner)
        struct DBTraits
        {
            struct ArgsType;
            struct StorageType
            {
                NiPointer<NiNode> spNode;
                NiPointer<LoadTask> spOwner;
            };
        };
    }
}

// The ModelDB entry database singleton pointer (src: PDB 1.10.155), a .data global the shared map does not name.
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_ModelDB;
// The entry database singleton pointer (src: PDB 1.10.155), a .data global the shared map does not name.
extern BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;



// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: members uiAllocSize and uiUsingInternalBuffer, the
// buffer union, Initialize, QAllocSize, QBuffer and Deallocate)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the extended-buffer union, the constructor,
// QAllocSize, QBuffer and Deallocate)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTArray: bases, the destructor, begin, end, operator[] and Clear with
// its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
    }
    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }

    void Clear(bool abFreeMemory);
};

    // src: PDB 1.10.155 (class template BSQueuedResourceCollection: base, nested HandleEntry, member
    // HandlesA; the instance size, 0xd0)
    template <class TEntryDB, int I0>
    class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase
    {
    public:
        struct HandleEntry
        {
            BSResource::RHandleType<
                BSResource::Entry<typename TEntryDB::TraitsType::StorageType, typename BSResource::EntryDBTraits<typename TEntryDB::TraitsType, TEntryDB>::CArgs>,
                TEntryDB > Handle;
            BSFixedString Name;
            unsigned int NextBusy;
        };

        virtual void DoRegisterPostFlush();
        virtual void DoClearHandles();
        virtual unsigned int DoOnRequeue(IO_TASK_PRIORITY aeOldPriority, IO_TASK_PRIORITY aeNewPriority);
        virtual unsigned int DoGetBusyHandleCount();
        virtual void DoForceLoad();
        virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<typename TEntryDB::TraitsType::StorageType, typename BSResource::EntryDBTraits<typename TEntryDB::TraitsType, TEntryDB>::CArgs>, TEntryDB>&, const BSFixedString& arName, BSResource::ErrorCode aeCode);

        BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > HandlesA;
        unsigned int BusyList;
    };


namespace BGSCombinedCellGeometryDB
{
    namespace ModelDB
    {
        // src: PDB 1.10.155 (class QueuedHandles: base, virtual slots 0 to 21; the size, 0xd0)
        class QueuedHandles : public ::BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
        {
        public:
            virtual ~QueuedHandles();
            virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
            virtual void DoOnChildrenFinished();
            virtual void OnErrorImpl(const BSResource::RHandleType<BSResource::Entry<DBTraits::StorageType, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> >&, const BSFixedString& arName, BSResource::ErrorCode aeCode);
        };
    }
}

// src: PDB 1.10.155 (class template BSTHashMap: the size, 0x30; the members are a gap named by its offset)
template <class TLookup, class TStored, class TTable>
class BSTHashMap
{
public:
    unsigned char unknown000[0x30];
};

namespace BGSCombinedCellGeometryDB
{
    // src: PDB 1.10.155 (class LoadTask: base, virtual slots 0 to 21, members CloneMap, KeyA, hData, hVis,
    // CloneMapLock, QueuedTasks, CompletedTasks, CellID and PhysicsHandleIndex; the size, 0x140)
    class LoadTask : public ModelDB::QueuedHandles
    {
    public:
        virtual ~LoadTask();
        virtual bool GetDescription(char* apDescription, unsigned int aiSize) const;
        virtual void PostProcess();
        virtual void DoOnCanceled();
        virtual void DoOnCollectionFinished();
        virtual void DoRequestHandles();

        bool TryFinish();
        Data* CreateData();

    protected:
        virtual void DoClearHandles();

        BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, int> CloneMap;
        BSTArray<unsigned int, BSTArrayHeapAllocator> KeyA;
        BSResource::RHandleType<
            BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
            BSResource::EntryDB<DBTraits> > hData;
        BSResource::RHandleType<
            BSResource::Entry<
                BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
                BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
            BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > hVis;
        BSNonReentrantSpinLock CloneMapLock;
        unsigned int QueuedTasks;
        unsigned int CompletedTasks;
        unsigned int CellID;
        unsigned int PhysicsHandleIndex;
    };
}

// src: PC_PDB_2019 0x140369f00
void BGSCombinedCellGeometryDB::LoadTask::DoClearHandles()
{
    for (auto& entry : HandlesA)
    {
        BSTSingletonSDMBase_pinstanceS_ModelDB->ECache.Remove(entry.Handle.pEntry);
        if (entry.Handle.pEntry)
        {
            BSResource::Entry< BGSCombinedCellGeometryDB::ModelDB::DBTraits::StorageType, BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::ModelDB::DBTraits, BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits> >::CArgs >* apEntry = entry.Handle.pEntry;
            entry.Handle.pEntry = 0;
            // Q14: the entry database pointer, kept for the bytes (the PDB lists no such local)
            BSResource::EntryDB<BGSCombinedCellGeometryDB::ModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_ModelDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            {
                pDB->ReleaseQueue.Push(apEntry, 3);
            }
        }
    }
    HandlesA.Clear(true);
}
