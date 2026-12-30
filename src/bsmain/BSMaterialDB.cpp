// Functions of bsmain/BSMaterialDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <atomic>
#include "BSSpinLock.h"
#include <new>
#include <stddef.h>
#include <windows.h>
#include <cstring>
#include "BSTEventSource.h"
#include "shared/BSTAtomicValue.h"
#include "shared/Bucket.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/EntryNode.h"
#include "shared/Group.h"
#include "shared/PointerBlockPool.h"
#include "shared/SlotBlock.h"
#include "shared/VolInt.h"
#include "shared/RefPtr.h"
#include "shared/RefObject.h"
#include "enums/BSResource.h"

// @f4 0x141c9cb60  bsmain/BSMaterialDB.cpp:99
namespace ns_BSMaterialDB_DBTraits_Destroy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSShaderData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSMaterialDB_DBTraits_Destroy(void** arpMaterialData) {
    uint8_t* ptr = static_cast<uint8_t*>(arpMaterialData[0]);
    if (ptr != nullptr) {
        BSShaderData_dtor(ptr);
        HeapFree(ptr);
        arpMaterialData[0] = nullptr;
        return;
    }
    arpMaterialData[0] = nullptr;
}
}   // namespace ns_BSMaterialDB_DBTraits_Destroy

// @f4 0x141c9cbe0  bsmain/BSMaterialDB.cpp:106
// Always true (a trivial override).
bool BSMaterialDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x141c9cca0  bsmain/BSMaterialDB.cpp:127
namespace ns_BSMaterialDB_KillSDM {
// BSMaterialDB_KillSDM: shuts the job manager down. Stops it, posts 32 stop requests to its queue so
// every worker wakes up and exits, releases its two thread-local slots, then destroys the manager
// in place and clears the global pointer.

class JobManager;

extern JobManager* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern unsigned int BSMaterialDB_MaterialIDBGSM_uiExt;
extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;

struct JobQueue
{
    void BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(void** a_job);
};

void BSResource_UnregisterDBExtension(unsigned int a_slot, void** a_value);

class JobManager
{
public:
    virtual ~JobManager();
    virtual void Stop();

    struct WorkerPool
    {
        unsigned char pad000000[0x100600];
        JobQueue queue;
    };

    unsigned char pad008[0xf8];
    WorkerPool pool;
};

void BSMaterialDB_KillSDM()
{
    BSTSingletonSDMBase_pinstanceS_BSMaterialDB->Stop();
    JobManager::WorkerPool* pool = &BSTSingletonSDMBase_pinstanceS_BSMaterialDB->pool;
    void* stopJob = pool;
    JobQueue* queue = &pool->queue;
    for (unsigned __int64 i = 32; i != 0; --i) {
        queue->BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(&stopJob);
    }
    void* pDB;
    BSResource_UnregisterDBExtension(BSMaterialDB_MaterialIDBGSM_uiExt, &pDB);
    BSResource_UnregisterDBExtension(BSMaterialDB_MaterialIDBGEM_uiExt, &pDB);
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialDB) {
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB->~JobManager();
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB = 0;
    }
}
}   // namespace ns_BSMaterialDB_KillSDM

// @f4 0x141c9cd40  bsmain/BSMaterialDB.cpp:198
namespace ns_BSMaterialDB_ClearCache {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern "C" void BSResource_REntryCache_Clear_BSShaderData(void* self);
extern "C" void BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(void* self, void* arg);

extern "C" void BSMaterialDB_ClearCache()
{
    uint8_t* base = static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB);
    BSResource_REntryCache_Clear_BSShaderData(base + 0x180);
    uint8_t* p = static_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_BSMaterialDB) + 0x100;
    uint64_t count = 0x20;
    uint8_t* it = p + 0x100600;
    do {
        BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(it, &p);
        --count;
    } while (count != 0);
}
}   // namespace ns_BSMaterialDB_ClearCache

// @f4 0x141c9cdb0  bsmain/BSMaterialDB.cpp:164
namespace ns_BSMaterialDB_Request_ID {
namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 6 };
struct ID
{
    uint32_t uiFile;
    uint32_t uiDir;
    uint32_t uiExt;
};
}

namespace BSMaterialDB {
struct DBTraits
{
    struct ArgsType
    {
        bool bIsInDataDir;
    };
};
struct RHandle;

BSResource::ErrorCode Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority);
}

struct MaterialEntryDB;
BSResource::ErrorCode BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(MaterialEntryDB* apDB, const char* apName, const BSResource::ID& arID, BSMaterialDB::RHandle& arResult, bool abAllowSearch, uint32_t auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

extern char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern uint32_t BSMaterialDB_MaterialIDBGEM_uiExt;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

// src: PC_PDB_2019 0x141c9cdb0
BSResource::ErrorCode BSMaterialDB::Request(const BSResource::ID& arNameID, RHandle& arResult, bool aAllowSearch, uint32_t aPriority)
{
    DBTraits::ArgsType args;
    args.bIsInDataDir = arNameID.uiDir == BSMaterialDB_MaterialIDBGEM_uiExt;
    BSResource::ErrorCode eResult = BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData((MaterialEntryDB*)(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x100), 0, arNameID, arResult, aAllowSearch, aPriority, args);
    if (eResult == BSResource::RC_NOT_FOUND)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return eResult;
}
}   // namespace ns_BSMaterialDB_Request_ID

// @f4 0x141c9cfd0  bsmain/BSMaterialDB.cpp:175
namespace ns_BSMaterialDB_Demand_BSResource {
class BSShaderData;

namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 1, RC_INVALID_NAME = 7 };
struct ID {
  unsigned int uiFile;
  unsigned int uiExt;
  unsigned int uiDir;
  ID(const char *apName);
};
struct EntryBase;
const char *PrepareName(char *apBuffer, unsigned int auiBufferSize,
                        const char *apName, const char *apPrefix) throw();
} // namespace BSResource
using namespace BSResource;

struct MaterialEntry;
struct ArgsType {
  bool bDefault;
};
struct RHandle {
  MaterialEntry *pEntry;
};

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *apEntry) throw();
extern MaterialEntry *BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(void *self, const ID &arID) throw();
extern void BSResource_REntryCache_Remove_BSShaderData(void *self, const MaterialEntry *apEntry) throw();
extern void BSResource_EntryQueue_Push_BSShaderData(void *self, MaterialEntry *apEntry) throw();
extern MaterialEntry *BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(void *self, const ID &arID,
                                    void (&arFunctor)(const MaterialEntry &)) throw();
extern RHandle &BSResource_RHandleType_operator_assign_BSShaderData(RHandle *self, MaterialEntry *apRhs) throw();
extern ErrorCode BSResource_EntryDBBase_DemandEntry_BSMaterialDB(void *self, const char *apNameText,
                               MaterialEntry *apEntry, RHandle &arResult,
                               const ArgsType &arUserArgs,
                               bool abSearchIfNoStream) throw();
extern void BSResource_REntryCache_NoOpFunctor_BSShaderData(const MaterialEntry &);

struct EntryQueue {
  char pad[0x18];
};
struct ReleaseQueueSet {
  EntryQueue Buckets[32];
  volatile unsigned int uiStep;
  void Push(MaterialEntry *apEntry, unsigned int auiStepDelay) throw() {
    auiStepDelay += uiStep;
    auiStepDelay &= 31;
    BSResource_EntryQueue_Push_BSShaderData(&Buckets[auiStepDelay], apEntry);
  }
};
struct MaterialEntryDB {
  char pad0[0x100];
  char kBase[0x80];  // +0x100
  char kCache[1];    // +0x180
  char pad181[0x100700 - 0x181];
  ReleaseQueueSet ReleaseQueueData;  // +0x100700
};
extern MaterialEntryDB *BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;

struct HandleType {
  MaterialEntry *pEntry;
  HandleType(MaterialEntry *apEntry) throw() : pEntry(apEntry) {}
  ~HandleType() throw() {
    if (pEntry) {
      MaterialEntry *released = pEntry;
      MaterialEntryDB *db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction((EntryBase *)released))
        db->ReleaseQueueData.Push(released, 31);
    }
  }
};

static __forceinline bool AcquireIfAvailOrBusy(const ID &arID, HandleType &arHandle) throw() {
  MaterialEntry *p = BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->kCache, arID);
  bool b = p != 0;
  arHandle.pEntry = p ? p : arHandle.pEntry;
  return b;
}
namespace BSMaterialDB {
// src: PC_PDB_2019 0x141c9cfd0
ErrorCode Demand(const char *apNameText, RHandle &arResult, bool abForceReload) {
  if (!apNameText || !*apNameText)
    return RC_INVALID_NAME;
  struct {
    char buffer[260];
    const char *pName;
  } name;
  name.pName = PrepareName(name.buffer, 260, apNameText, "materials\\");
  ID srcID(name.pName);
  if (abForceReload) {
    HandleType ctx(0);
    if (AcquireIfAvailOrBusy(srcID, ctx))
      BSResource_REntryCache_Remove_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB->kCache, ctx.pEntry);
  }
  ArgsType args;
  args.bDefault = srcID.uiExt == BSMaterialDB_MaterialIDBGEM_uiExt;
  MaterialEntryDB *db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
  ErrorCode eResult = RC_NOT_FOUND;
  MaterialEntry *pEntry = BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(db->kCache, srcID, BSResource_REntryCache_NoOpFunctor_BSShaderData);
  if (pEntry) {
    if (arResult.pEntry == pEntry)
      BSResource_RHandleType_operator_assign_BSShaderData(&arResult, 0);
    eResult = BSResource_EntryDBBase_DemandEntry_BSMaterialDB(db->kBase, 0, pEntry, arResult, args, true);
  }
  return eResult;
}
} // namespace BSMaterialDB
}   // namespace ns_BSMaterialDB_Demand_BSResource

// @f4 0x141c9d210  bsmain/BSMaterialDB.cpp:226
namespace ns_BSMaterialDB_QueuedHandles_ctor {
class QueuedFile;
// BSMaterialDB::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSMaterialDB::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSMaterialDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSMaterialDB_IEntryDB[];
extern const void* const BSMaterialDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSMaterialDB_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSMaterialDB::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBSMaterialDB_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, false);
    handles->vtable = BSQueuedResourceCollection_vftable_BSMaterialDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSMaterialDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = BSMaterialDB_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BSMaterialDB_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BSMaterialDB_QueuedHandles_ctor

// @f4 0x141c9d280  bsmain/BSMaterialDB.cpp:229
namespace ns_BSMaterialDB_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* BSMaterialDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSMaterialDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSMaterialDB_48(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSMaterialDB_48(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSMaterialDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSMaterialDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

void BSMaterialDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSMaterialDB_QueuedHandles_dtor

// @f4 0x141c9d2f0  bsmain/BSMaterialDB.cpp:238
namespace ns_BSMaterialDB_QueuedHandles_AddRequest_BSResource {
class BSShaderData;

namespace BSMaterialDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            bool bIsEffect;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        kError_None = 0,
        kError_NotExist = 1,
        kError_Busy = 6
    };

    struct FileID
    {
        uint32_t uiFile;
        uint32_t uiExt;
    };

    struct ID : FileID
    {
        uint32_t uiDir;
    };

    struct EntryBase
    {
    };

    template <class TData, class TCArgs>
    class Entry : public EntryBase
    {
    };

    struct DAP
    {
    };

    template <class TTraits>
    class EntryDB;

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TCArgs, class TPolicy, int N>
    struct EntryCacheTraits
    {
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        template <class TFunctor>
        EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);
        EntryType* AcquireIfExist(const ID& arID);

        uint64_t unk00[0x20];
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            kAction_None = 0,
            kAction_Queue = 1
        };

        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arAction, unsigned int auiPriority) const;
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class TEntryDBTraits>
    class EntryDBBase : public EntryDBBaseUtil
    {
    public:
        typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryType;

        ErrorCode QueueToStreamer(const char* apName, EntryType* apEntry, unsigned int auiPriority, const BSMaterialDB::DBTraits::ArgsType& arArgs);

        uint64_t unk00[0x10];
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        void Push(TEntry* apEntry);

        void* pFirst;
        void* pLast;
        void* pLock;
    };

    template <>
    class EntryDB<BSMaterialDB::DBTraits>
    {
    public:
        typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>> TraitsType;
        typedef Entry<BSShaderData*, TraitsType::CArgs> EntryType;
        typedef EntryCacheTraits<BSShaderData*, TraitsType::CArgs, DAP, 64> CacheTraitsType;

        uint64_t unk00[0x20];
        EntryDBBase<TraitsType> entryDB;
        REntryCache<CacheTraitsType> cache;
        uint64_t unk280[0x20090];
        // Inferred grouping (name ours): the 32 release queues and their cursor are used as one sub-object.
        struct ReleaseRing
        {
            EntryQueue<EntryType> queues[32];
            int32_t uiIndex;
        };
        ReleaseRing releaseRing;
    };

    namespace SDirectory2
    {
        class Cursor;
        struct HandlePolicy
        {
            static void ReleaseReader(Cursor* apCursor);
        };
        struct ReaderHandlePolicy
        {
        };
    }
}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() {}
    T* pPointer;
};

namespace BSResource
{
    namespace SDirectory2
    {
        BSTSmartPointer<Cursor, ReaderHandlePolicy> GetReader();
        bool Exists(Cursor& arCursor, const ID& arID);
    }
}

class lambda_c4e56dbcbaade9a534b420c52bf14714
{
public:
    BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy>* pReader;
};

typedef BSResource::EntryDB<BSMaterialDB::DBTraits> MaterialEntryDB;
typedef MaterialEntryDB::EntryType MaterialEntry;

extern uint32_t BSMaterialDB_MaterialIDBGEM_uiExt;
extern void BSResource_REntryCache_NoOpFunctor_BSShaderData(const MaterialEntry& arEntry);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
extern MaterialEntryDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

BSFixedString* BSFixedString_ctor(BSFixedString* apSelf);
void BSFixedString_ctor_3(BSFixedString* apDest, BSFixedString* apSrc);
void BSFixedString_dtor(BSFixedString* apSelf);

template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer()
    {
        return (uiCapacity & 0x80000000u) ? aLocal : pData;
    }

    uint32_t uiCapacity;
    uint32_t uiPad04;
    union
    {
        void* pData;
        uint8_t aLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& arValue);

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(Allocator::QBuffer())[auiIndex];
    }
};

template <class TDB, int N>
class BSQueuedResourceCollection
{
public:
    struct HandleEntry
    {
        MaterialEntry* pEntry;
        BSFixedString name;
        uint32_t uiNext;
    };

    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t ucPriority;
    uint64_t unk10[0x0d];
    uint32_t uiPendingCount;
    uint32_t unk7c;
    uint64_t unk80;
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48>> handles;
    uint32_t uiPendingHead;
    uint32_t uiPadcc;
};

namespace BSMaterialDB
{
    class QueuedHandles : public BSQueuedResourceCollection<BSResource::EntryDB<DBTraits>, 2>
    {
    public:
        void AddRequest(const BSResource::ID& arID, bool aAllowSearch);
    };

    // src: PC_PDB_2019 0x141c9d2f0
    void QueuedHandles::AddRequest(const BSResource::ID& arID, bool aAllowSearch)
    {
        MaterialEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        uint32_t uiPriority = ucPriority;
        DBTraits::ArgsType args;
        args.bIsEffect = (arID.uiExt == BSMaterialDB_MaterialIDBGEM_uiExt);

        MaterialEntry* pEntry;
        if (aAllowSearch)
        {
            pEntry = pDB->cache.Acquire(arID, BSResource_REntryCache_NoOpFunctor_BSShaderData);
        }
        else
        {
            pEntry = pDB->cache.AcquireIfExist(arID);
            if (!pEntry)
            {
                BSTSmartPointer<BSResource::SDirectory2::Cursor, BSResource::SDirectory2::ReaderHandlePolicy> reader = BSResource::SDirectory2::GetReader();
                if (BSResource::SDirectory2::Exists(*reader.pPointer, arID))
                {
                    lambda_c4e56dbcbaade9a534b420c52bf14714 functor;
                    functor.pReader = &reader;
                    pEntry = pDB->cache.Acquire(arID, functor);
                }
                BSResource::SDirectory2::HandlePolicy::ReleaseReader(reader.pPointer);
            }
        }

        if (!pEntry)
            return;

        BSFixedString pendingName;
        BSFixedString readyName;
        HandleEntry pendingEntry;
        HandleEntry readyEntry;

        BSResource::EntryDBBaseUtil::RequestAction action = BSResource::EntryDBBaseUtil::kAction_None;
        BSResource::ErrorCode err = pDB->entryDB.RequestEntryAction(pEntry, action, uiPriority);
        if (action == BSResource::EntryDBBaseUtil::kAction_Queue)
            err = pDB->entryDB.QueueToStreamer(nullptr, pEntry, uiPriority, args);

        if (err == BSResource::kError_Busy)
            BSResource_IEntryDB_QRequestQueuedCB_instance();

        bool bHandled = false;
        switch (err)
        {
        case BSResource::kError_Busy:
        {
            BSFixedString* pName = BSFixedString_ctor(&pendingName);
            pendingEntry.pEntry = pEntry;
            BSFixedString_ctor_3(&pendingEntry.name, pName);
            pendingEntry.uiNext = 0xFFFFFFFFu;
            uint32_t uiIndex = handles.Add(static_cast<HandleEntry&&>(pendingEntry));
            BSFixedString_dtor(&pendingEntry.name);
            MaterialEntry* pReleased = pendingEntry.pEntry;
            if (pReleased)
            {
                pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    // Inferred: the ring is reached through one reference here (register assignment depends on it).
                    MaterialEntryDB::ReleaseRing& rRing = pDB->releaseRing;
                    uint32_t uiCurrent = static_cast<uint32_t>(rRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    rRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            ++uiPendingCount;
            handles[uiIndex].uiNext = uiPendingHead;
            uiPendingHead = uiIndex;
            BSFixedString_dtor(&pendingName);
            bHandled = true;
            break;
        }
        case BSResource::kError_None:
        {
            BSFixedString* pName = BSFixedString_ctor(&readyName);
            readyEntry.pEntry = pEntry;
            BSFixedString_ctor_3(&readyEntry.name, pName);
            readyEntry.uiNext = 0xFFFFFFFFu;
            handles.Add(static_cast<HandleEntry&&>(readyEntry));
            BSFixedString_dtor(&readyEntry.name);
            MaterialEntry* pReleased = readyEntry.pEntry;
            if (pReleased)
            {
                pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pReleased))
                {
                    uint32_t uiCurrent = static_cast<uint32_t>(pDB->releaseRing.uiIndex);
                    const uint32_t* pCurrent = &uiCurrent;
                    const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: keep ring-buffer wrap offset separate before bitmask
                    pDB->releaseRing.queues[rSlot & 0x1Fu].Push(pReleased);
                }
            }
            BSFixedString_dtor(&readyName);
            bHandled = true;
            break;
        }
        }
        if (!bHandled)
        {
            MaterialEntryDB* pOwner = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pEntry))
            {
                uint32_t uiCurrent = static_cast<uint32_t>(pOwner->releaseRing.uiIndex);
                const uint32_t* pCurrent = &uiCurrent;
                const uint32_t& rSlot = *pCurrent + 0x1Fu; // Q14: preserve add 0x1f before mask
                pOwner->releaseRing.queues[rSlot & 0x1Fu].Push(pEntry);
            }
        }
    }
}
}   // namespace ns_BSMaterialDB_QueuedHandles_AddRequest_BSResource

// @f4 0x141c9d7c0  bsmain/BSMaterialDB.cpp:291
// Does nothing (an empty override or callback).
void BSMaterialDB_QueuedHandles_OnErrorImpl()
{
}

// @f4 0x141c9d7d0  bsmain/BSMaterialDB.cpp:298
namespace ns_BSMaterialDB_QueuedHandles_TryCompleteTask {
struct Object {
    uint8_t unk00[0x78];
    uint32_t flag;
};

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(Object* self, void* arg);

bool BSMaterialDB_QueuedHandles_TryCompleteTask(Object* self)
{
    void* local;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(self, &local);
    self->flag = 0;
    return true;
}
}   // namespace ns_BSMaterialDB_QueuedHandles_TryCompleteTask

// @f4 0x141c9d800  bsmain/BSMaterialDB.cpp:37
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BSMaterialDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "materials\\");
	return apThis;
}

// @f4 0x141c9d840  bsmain/BSMaterialDB.cpp:39
// Does nothing (an empty override or callback).
void BSMaterialDB_NameContext_dtor()
{
}

// @f4 0x141c9d850  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BSMaterialDB_lambda_f80d9ef2_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x141c9d860  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSMaterialDB_lambda_f80d9ef2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141c9d8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMaterialDB_lambda_25672203_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSMaterialDB_lambda_25672203_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSMaterialDB_lambda_25672203_operator_call

// @f4 0x141c9d950  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BSMaterialDB_lambda_d3b361bb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x141c9d970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMaterialDB_lambda_d3b361bb_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSMaterialDB_lambda_d3b361bb_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BSMaterialDB_lambda_d3b361bb_helper_func_cdecl

// @f4 0x141c9d9c0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSMaterialDB_lambda_a4564b34_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}

// @f4 0x141c9d9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMaterialDB_lambda_a4564b34_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSMaterialDB_lambda_a4564b34_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSMaterialDB_lambda_a4564b34_helper_func_cdecl

// @f4 0x141c9da50  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB {
// Shader entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x141c9da50

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct ShaderEntry;
struct ShaderEntryCache;

extern ShaderEntry BSResource_REntryCache_deadbeef_BSShaderData;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor_BSResourceEntryDB(ShaderEntry* entry, const ID& id);
ShaderEntry** BSResource_REntryCache_Search_BSShaderData(const ShaderEntryCache* cache, const ID& id, const ShaderEntry* tombstone);
ShaderEntry* BSResource_REntryCache_Create_BSShaderData(ShaderEntryCache* cache, const ID& id);
void BSResource_REntryCache_RemoveTombstones_BSShaderData(ShaderEntryCache* cache);

struct ShaderEntry {
    ID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t shaderData;
    uint64_t loadState;
    uint32_t flags;

    ShaderEntry* Construct(const ID& arID)
    {
        BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID);
        shaderData = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(ShaderEntry** appTable, uint32_t auiSize, ShaderEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct ShaderEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    ShaderEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    ShaderEntry* BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(const ID& arID, void (&arFunctor)(const ShaderEntry&));
};

ShaderEntry* ShaderEntryCache::BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(const ID& arID, void (&arFunctor)(const ShaderEntry&))
{
    ShaderEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        ShaderEntry** ppEntry = BSResource_REntryCache_Search_BSShaderData(this, arID, &BSResource_REntryCache_deadbeef_BSShaderData);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            ShaderEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &BSResource_REntryCache_deadbeef_BSShaderData;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create_BSShaderData(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones_BSShaderData(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            ShaderEntry** ppNewTable = static_cast<ShaderEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(ShaderEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(ShaderEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                ShaderEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_BSShaderData)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(ShaderEntry));
            pEntry = pMemory ? static_cast<ShaderEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace ns_BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB

// @f4 0x141c9dde0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_c4e56dbc {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
class BSShaderData;
namespace BSMaterialDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<BSShaderData *,
                         EntryDBTraits<BSMaterialDB::DBTraits,
                                       EntryDB<BSMaterialDB::DBTraits>>::CArgs,
                         DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_c4e56dbcbaade9a534b420c52bf14714 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_BSShaderData;
ResourceEntry **BSResource_REntryCache_Search_BSShaderData(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSShaderData(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSShaderData(Cache *);

// src: PC_PDB_2019 0x141c9dde0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_c4e56dbcbaade9a534b420c52bf14714>(
    const ID &arID, const lambda_c4e56dbcbaade9a534b420c52bf14714 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSShaderData(this, arID, &BSResource_REntryCache_deadbeef_BSShaderData);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSShaderData;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_BSShaderData(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSShaderData(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_BSShaderData)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_c4e56dbc

// @f4 0x141c9e190  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_bd0b21bd {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BSMaterialDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_bd0b21bd

// @f4 0x141c9e280  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_25672203 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSShaderData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_25672203(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSShaderData((char*)BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_25672203

// @f4 0x141c9e3a0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern "C" void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* db, void* handle);

struct ResourceEntry {
    uint8_t pad00[0x0c];
    volatile uint32_t stateFlags;
};

struct QueuedNode {
    ResourceEntry* entry;
    uint64_t pad08;
    uint32_t nextIndex;
    uint32_t pad14;
};

struct QueuedResourceList {
    uint8_t pad00[0x78];
    uint32_t pendingCount;
    uint8_t pad7c[0x0c];
    uint32_t capacityAndFlags;
    uint32_t pad8c;
    union {
        QueuedNode* heapData;
        uint8_t localStorage[0x38];
    };
    uint32_t headIndex;

    __forceinline QueuedNode* Data() {
        return (capacityAndFlags & 0x80000000u) ? reinterpret_cast<QueuedNode*>(localStorage) : heapData;
    }

    uint32_t DrainPending();
};

// Drains queued resource nodes and requests loading for entries in states 1 or 2.
// src: PC_PDB_2019 0x141c9e3a0
uint32_t QueuedResourceList::DrainPending() {
    uint32_t* pCur = &headIndex;
    uint32_t idx = *pCur;
    while (idx != 0xffffffffu) {
        ResourceEntry* entry = Data()[idx].entry;
        if (entry != nullptr) {
            uint32_t state = entry->stateFlags & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, &Data()[idx]);
            }
        }
        *pCur = Data()[idx].nextIndex;
        --pendingCount;
        idx = *pCur;
    }
    return pendingCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb

// @f4 0x141c9e550  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSMaterialDB_2 {
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSMaterialDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSMaterialDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSMaterialDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSMaterialDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>
BSQueuedResourceCollection_BSMaterialDB* ConstructBSQueuedResourceCollection_BSMaterialDB(BSQueuedResourceCollection_BSMaterialDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSMaterialDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSMaterialDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSMaterialDB_2

// @f4 0x141c9e5a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSMaterialDB_48 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BSMaterialDB_48(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BSMaterialDB_48

// @f4 0x141c9e5d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSShaderData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSShaderData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSShaderData

// @f4 0x141c9e680  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSMaterialDB_2 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BSMaterialDB_2(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BSMaterialDB_2

// @f4 0x141c9e6b0  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BSShaderData {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BSShaderData(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BSShaderData

// @f4 0x141c9e710  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSMaterialDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BSMaterialDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x100980];
    Base1() { BSResource_EntryDBBase_ctor_BSMaterialDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x100a80);
    BSTSingletonSDMBase_pinstanceS_BSMaterialDB = b ? (Derived*)((char*)b - 0x100a80) : 0;
    vtbl = BSResource_EntryDB_BSMaterialDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_ctor

// @f4 0x141c9e780  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSMaterialDB {
namespace BSMaterialDB
{
    struct DBTraits
    {
    };
}

namespace BSResource
{
    template <typename Traits, typename DB>
    struct EntryDBTraits
    {
    };

    template <typename Traits>
    class EntryDB
    {
    };

    struct ZeroHolder
    {
        volatile uint32_t value;
    };

    struct EntryBucketNode
    {
        uint32_t count;
        char pad04[4];
        void* pHead;
        void* pTail;
    };

    template <typename Traits>
    struct EntryDBBase
    {
        void* pRootLocation;                    // 0x000
        uint32_t resourcePriority;              // 0x008
        uint8_t allowDeadLoadSkipping;          // 0x00c
        char pad00d[0x080 - 0x00d];
        volatile uint32_t ctrlValue;            // 0x080
        char pad084[4];
        void* ppTable;                          // 0x088
        uint32_t tableSize;                     // 0x090
        uint32_t tombstoneCount;                // 0x094
        uint32_t active;                        // 0x098
        uint32_t maxActive;                     // 0x09c
        uint32_t misses;                        // 0x0a0
        char pad0a4[0x100 - 0x0a4];
        char streamer[0x100600 - 0x100];        // 0x100
        EntryBucketNode buckets[32];            // 0x100600
        volatile uint32_t step;                 // 0x100900

    protected:
        EntryDBBase();
    };
}

extern "C" void* BSResource_DAP_Allocate(uint32_t size);
extern "C" void BSResource_Streamer_ctor_BSShaderData(void* self);
extern "C" void memset_2(void* dst, int value, uint32_t size);

// src: PC_PDB_2019 0x141c9e780
BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits> > >::EntryDBBase()
{
    resourcePriority = 8;
    pRootLocation = nullptr;
    allowDeadLoadSkipping = 0;

    BSResource::ZeroHolder zero = { 0 };
    ctrlValue = zero.value;
    (void)ctrlValue;

    void* allocated = BSResource_DAP_Allocate(0x200);
    tableSize = 0x40;
    tombstoneCount = 0;
    active = 0;
    ppTable = allocated;
    maxActive = 0x10;
    misses = 0;
    memset_2(allocated, 0, 0x200);

    BSResource_Streamer_ctor_BSShaderData(streamer);

    int i = 31;
    void** pHead = &buckets[0].pHead;
    do
    {
        ((uint32_t*)pHead)[-2] = 0;
        *pHead = nullptr;
        pHead[1] = pHead;
        pHead += 3;
    } while (--i >= 0);
    step = 0;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_BSMaterialDB

// @f4 0x141c9e860
void BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSShaderData(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData(apThis);
	return apThis;
}

// @f4 0x141c9e880  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct Ring {
    void* buf[16384];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[8192];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 8192 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 8192; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData

// @f4 0x141c9ea60  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSShaderData();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSShaderData()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}

// @f4 0x141c9eaa0  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BSShaderData {
void* BSResource_DAP_Allocate(uint64_t size);

// src: reasoned name
struct CounterInit {
    volatile uint32_t value;
    CounterInit(uint32_t v) : value(v) {}
};
// A counter shared between threads.  src: reasoned name
struct Counter {
    volatile uint32_t value;
    Counter(const CounterInit& init) : value(init.value) {}
};
// A table of 0x40 eight-byte slots.  src: reasoned name
struct SlotTable {
    Counter counter;
    void** slots;
    uint32_t capacity;
    uint32_t unknown014;
    uint32_t count;
    uint32_t growBy;
    uint32_t unknown020;

    SlotTable();
};

SlotTable::SlotTable()
    : counter(CounterInit(0))
{
    slots = (void**)BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    unknown014 = 0;
    count = 0;
    growBy = 0x10;
    unknown020 = 0;
    memset(slots, 0, 0x200);
}
}   // namespace ns_BSResource_REntryCache_ctor_BSShaderData

// @f4 0x141c9eb00  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BSShaderData {
extern const uint32_t BSResource_Streamer_deadbeef_BSShaderData;    // the 0xDEADBEEF end-of-chain sentinel

struct Value_BSFixedString_ctor
{
    Value_BSFixedString_ctor();
    uint64_t value;
};

struct Block_BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData
{
    Block_BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData();
    char data[0xc0400];
};

// One slot of the slot table: an in-use flag and its value.
struct Slot
{
    Slot() : used(0) {}

    uint8_t used;
    Value_BSFixedString_ctor value;  // 0x08
};

// A pair of indices (-1 when empty) and six pointers.
struct Range
{
    Range() : first(-1), last(-1), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0) {}

    int64_t first;
    int64_t last;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
};

// A chained hash table header; its owner points it at the shared sentinel.
struct Table
{
    Table() : size(0), free(0), entries(0), capacity(0) {}

    uint32_t size;
    void* free;                 // 0x08
    void* entries;              // 0x10
    const uint32_t* sentinel;   // 0x18
    uint32_t capacity;          // 0x20
};

class Pool_BSResource_Streamer_ctor_BSShaderData
{
public:
    Pool_BSResource_Streamer_ctor_BSShaderData();

    char buffer[0x20000];
    Block_BSTLocklessQueue_ObjQueueBase_ctor_BSShaderData block;      // 0x20000
    Slot slots[0x2000];   // 0xe0400
    uint32_t count;                 // 0x100400
    char pad100404[0x100440 - 0x100404];
    Range range;          // 0x100440
    Table table;          // 0x100480
};

Pool_BSResource_Streamer_ctor_BSShaderData::Pool_BSResource_Streamer_ctor_BSShaderData() : count(0)
{
    table.sentinel = &BSResource_Streamer_deadbeef_BSShaderData;
    range.first = 0;
    range.last = 0;
    memset(buffer, 0, sizeof(buffer));
}
}   // namespace ns_BSResource_Streamer_ctor_BSShaderData

// @f4 0x141c9ec00  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB_ArgsType {
void BSFixedString_ctor_2(void* string, void* other);

struct Entry {
    unsigned char flag;  // 00
    char unk01[7];
    char name[8];        // 08
};

// src: reasoned; sets the flag from *flag and copies the name; returns the entry. Name unknown.
Entry* BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB_ArgsType(Entry* entry, void* aNameText, const unsigned char* arUserArgs)
{
    entry->flag = *arUserArgs;
    BSFixedString_ctor_2(entry->name, aNameText);
    return entry;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB_ArgsType

// @f4 0x141c9ec30  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB {

void BSFixedString_ctor_2(RefPtr* self, const RefPtr* rhs);

struct FlaggedHolder {
    uint8_t flag;
    RefPtr ref;
};

FlaggedHolder* BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB(FlaggedHolder* self, const FlaggedHolder* arRhs)
{
    self->flag = arRhs->flag;
    BSFixedString_ctor_2(&self->ref, &arRhs->ref);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BSMaterialDB

// @f4 0x141c9ec60  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_2 {
struct Object
{
    uint64_t unknown000;
    uint8_t unknown008[0x8];
    uint32_t unknown010;
};

void BSFixedString_ctor_3(uint8_t* destination, uint8_t* source);

Object* BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_2(Object* destination, Object* aRhs)
{
    destination->unknown000 = aRhs->unknown000;
    aRhs->unknown000 = 0;
    BSFixedString_ctor_3(destination->unknown008, aRhs->unknown008);
    destination->unknown010 = aRhs->unknown010;
    aRhs->unknown010 = 0xffffffff;
    return destination;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_2

// @f4 0x141c9ecb0  bsmain/BSQueuedResourceCollection.h:104
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_RHandleType_BSShaderData {
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_RHandleType_BSShaderData(void** apThis, void** amHandle, void* amName)
{
	apThis[0] = *amHandle;
	*amHandle = 0;
	BSFixedString_ctor_3(apThis + 1, amName);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BSMaterialDB_RHandleType_BSShaderData

// @f4 0x141c9ed40
namespace ns_BSQueuedResourceCollection_dtor_BSMaterialDB_2 {
struct Member60;
struct ArrayCount;
struct Member88;
struct OwnerBase;
void BSTArray_Clear_BSMaterialDB_48(Member88* member, bool freeBlock) throw();
void BSTArrayBase_dtor(ArrayCount* count) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(Member60* member) throw();
void QueuedFile_dtor(OwnerBase* base) throw();

// src: reasoned name
struct Member60 {
    char unknown000;
    ~Member60() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
};

// The count of an array; its destructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ~ArrayCount() { BSTArrayBase_dtor(this); }
};

// A block owner whose array count sits at +0x38.  src: reasoned name
struct Member88 {
    char unknown000[0x38];
    ArrayCount count;
    ~Member88() { BSTArray_Clear_BSMaterialDB_48(this, true); }
};

// src: reasoned name
struct OwnerBase {
    char unknown000;
    ~OwnerBase() { QueuedFile_dtor(this); }
};

// An object whose members are torn down before its base.  src: reasoned name
struct Owner : OwnerBase {
    char unknown001[0x5f];
    Member60 member60;
    char unknown061[0x27];
    Member88 member88;

    ~Owner();
};

// The members and the base are torn down.
Owner::~Owner()
{
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSMaterialDB_2

// @f4 0x141c9ed90  bscore/BSTArray.inl:155
void BSTArray_Clear_BSMaterialDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSMaterialDB_48(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}

// @f4 0x141c9edb0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSShaderData {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_BSShaderData(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BSShaderData

// @f4 0x141c9ef00
namespace ns_BSTSmallArray_dtor_BSMaterialDB_2 {
void BSTArray_Clear_BSMaterialDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSMaterialDB_2(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BSMaterialDB_2

// @f4 0x141c9ef30  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_dtor {
// src: RTTI identifies BSResource::EntryDB<BSMaterialDB::DBTraits>; BSFixedString destructor is in official symbols.
// Reference: FNV hkfreelistallocator.cpp reverse destruction. This is a sparse ABI view; large tail offsets are measured from the target, not filler arrays.
class BSFixedString {void* value;public:~BSFixedString();};
struct StringEntry {BSFixedString name;unsigned __int64 field8;};
struct Pool;
struct Drain {void BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(Pool**);};
struct Embedded {void* field0;void BSResource_REntryCache_Clear_BSShaderData();};
struct Pool {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
Embedded field80;void* allocation;
void BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB();
Drain& Drains(){return *reinterpret_cast<Drain*>(reinterpret_cast<char*>(this)+0x100600);}
StringEntry* StringEnd(){return reinterpret_cast<StringEntry*>(reinterpret_cast<char*>(this)+0x100508);}
};
void BSResource_DAP_Deallocate(void*);void BSResource_IEntryDB_dtor(void*);
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern const unsigned char BSResource_EntryDB_BSMaterialDB_DBTraits_vftable[];
namespace BSMaterialDB {struct DBTraits;}
namespace BSResource {template<class Traits>struct EntryDB {const void* vtable;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
Pool pool;~EntryDB();};}
template<>BSResource::EntryDB<BSMaterialDB::DBTraits>::~EntryDB(){vtable=BSResource_EntryDB_BSMaterialDB_DBTraits_vftable;{Pool* current=&pool;current->BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB();Pool* context=current;for(unsigned __int64 i=32;i;--i)current->Drains().BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(&context);BSTSingletonSDMBase_pinstanceS_BSMaterialDB=0;StringEntry* end=current->StringEnd();for(int i=8191;i>=0;--i)(--end)->name.~BSFixedString();current->field80.BSResource_REntryCache_Clear_BSShaderData();BSResource_DAP_Deallocate(current->allocation);}BSResource_IEntryDB_dtor(this);}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_dtor

// @f4 0x141c9eff0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSMaterialDB {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_BSShaderData(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
};

extern "C" void BSResource_EntryDBBase_dtor_BSMaterialDB(Cls* self)
{
    int edi = 0x1fff;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x100508;
    do {
        rbx -= 0x10;
        BSFixedString_dtor(rbx);
        --edi;
    } while (edi >= 0);
    BSResource_REntryCache_Clear_BSShaderData(reinterpret_cast<uint8_t*>(self) + 0x80);
    void* rcx = self->unk88;
    BSResource_DAP_Deallocate(rcx);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSMaterialDB

// @f4 0x141c9f080  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BSShaderData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BSShaderData(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BSShaderData(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BSShaderData(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSShaderData

// @f4 0x141c9f0a0  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BSShaderData {
void BSFixedString_dtor(void* string);

struct Entry {
    char name[0x10];
};

struct Table {
    char unk00[0xe0408];
    Entry entries[0x2000];  // e0408
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor_BSShaderData(Table* table)
{
    int i = 0x1fff;
    Entry* entry = table->entries + 0x2000;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_BSShaderData

// @f4 0x141c9f0e0  bsmain/BSQueuedResourceCollection.h:117
namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSMaterialDB_2 {
// src: PDB 1.10.155
struct BSMaterialEntry;

// One bucket of the release queue.
struct BSMaterialReleaseQueue
{
    struct Bucket
    {
        BSSpinLock Lock;          // 0x00
        unsigned int uiPad08;     // 0x08
        unsigned int uiPad0C;     // 0x0C
        BSMaterialEntry* pWrite;  // 0x10
    };

    Bucket Buckets[32];             // 0x000
    volatile unsigned int uiStep;   // 0x300
};

// src: PDB 1.10.155
struct BSMaterialDB
{
    unsigned char m_Pad0000[0x100700];
    BSMaterialReleaseQueue ReleaseQueue;  // 0x100700
};

// A queued entry handle: the entry pointer, then its name.  // src: PDB 1.10.155
struct MaterialEntryHandle
{
    BSMaterialEntry* pEntry;  // 0x00
    BSFixedString Name;       // 0x08
};

extern BSMaterialDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;   // material entry database singleton
extern char BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSMaterialEntry* apEntry);                                   // release action
extern void BSResource_EntryQueue_Push_BSShaderData(BSMaterialReleaseQueue::Bucket* apBucket, BSMaterialEntry* apEntry);
extern void BSFixedString_dtor(BSFixedString* name);

// Destroys an entry handle: releases its name, then returns the entry to the release queue.
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::HandleEntry::~HandleEntry
// src: PDB 1.10.155
void BSQueuedResourceCollection_HandleEntry_dtor_BSMaterialDB(MaterialEntryHandle* handle)
{
    BSFixedString_dtor(&handle->Name);
    BSMaterialEntry* pEntry = handle->pEntry;
    if (pEntry != nullptr)
    {
        BSMaterialDB* pDB = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        {
            unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 31;
            uiIndex &= 0x1F;
            BSResource_EntryQueue_Push_BSShaderData(&pDB->ReleaseQueue.Buckets[uiIndex], pEntry);
        }
    }
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_dtor_BSMaterialDB_2

// @f4 0x141c9f140  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BSShaderData {
// src: PC_PDB_2019 0x141c9f140

class BSShaderData;
namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BSShaderData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[65632];
    EntryBucketQueue<EntryType, 32> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>& RHandleType<
    Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>,
    EntryDB<BSMaterialDB::DBTraits>
>::operator=(Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSMaterialDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BSShaderData

// @f4 0x141c9f300
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_2 {
// src: PC_PDB_2019 0x141c9f300
// BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>,2>::`scalar deleting destructor'

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSMaterialDB_48(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSMaterialDB_48(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// // src: PC_PDB_2019 0x141c9f300
struct QueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~QueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued collection and, when asked, returns its memory to the heap.
QueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_2(QueuedCollection* self, unsigned int flags) {
    self->~QueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSMaterialDB_2

// @f4 0x141c9f390
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_BSMaterialDB_DBTraits_dtor(void*, int);

void* BSResource_EntryDB_BSMaterialDB_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_dtor(apArg1, apArg2);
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

// @f4 0x141c9f3f0
namespace ns_BSShaderData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSShaderData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSShaderData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShaderData_dtor(apArg1, apArg2);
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
}   // namespace ns_BSShaderData_scalar_deleting_dtor

// @f4 0x141c9f450
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_2 {
struct ObjectPool;
struct ReleaseManager;


// One per-frame list of objects whose last reference was dropped (lock, head, tail).
struct ReleaseQueue
{
    int lock;
    void* head;
    void* tail;
};

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(RefObject* obj);
void BSResource_EntryQueue_Push_BSShaderData(ReleaseQueue* queue, RefObject* obj);
void BSFixedString_dtor(BSFixedString* member);
void MemoryManager_UpdateInitState(ObjectPool* pool, int* state);
void MemoryManager_Deallocate(ObjectPool* pool, void* mem, int flags);

extern ReleaseManager* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Holder
{
    RefObject* obj;
    BSFixedString member;
    Holder* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_2(unsigned int flags);
};

// Destroys the holder: tears down the member at +8, then drops the reference it holds; an object whose last
// reference goes is queued on the release manager's list for the previous of its 32 frames. With bit 0 of flags
// set, the holder's memory goes back to its pool (initialised on first use).
Holder* Holder::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_2(unsigned int flags)
{
    BSFixedString_dtor(&member);
    RefObject* object = obj;
    if (object)
    {
        ReleaseManager* manager = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object))
        {
            char* base = (char*)manager;
            unsigned int previous = *(unsigned int*)(base + 0x100a00) + 31;
            const unsigned int* frame = &previous;
            BSResource_EntryQueue_Push_BSShaderData((ReleaseQueue*)(base + 0x100700) + (*frame & 31), object);
        }
    }
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSMaterialDB_2

// @f4 0x141c9f500
namespace ns_BSMaterialDB_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSMaterialDB::QueuedHandles
extern void* BSMaterialDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSMaterialDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSMaterialDB_48(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSMaterialDB_48(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSMaterialDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSMaterialDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSMaterialDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BSMaterialDB_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSMaterialDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x141c9f5c0  bsresource/bsresourceentrycache.h:534
namespace ns_BSResource_REntryCache_AcquireIfAvail_BSShaderData {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void* __fastcall BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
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
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvail_BSShaderData@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvail_BSShaderData

// @f4 0x141c9f670  bsresource/bsresourceentrycache.h:254
namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_BSShaderData[];
Key** BSResource_REntryCache_Search_BSShaderData(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailable_BSShaderData(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailable_BSShaderData(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_BSShaderData(self, key, BSResource_REntryCache_deadbeef_BSShaderData);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_BSShaderData) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable_BSShaderData(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_BSShaderData

// @f4 0x141c9f6f0  bsresource/bsresourceentrycache.h:548
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __clang__
    void* __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData(Lock* self, void* arg);
#else
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData(Lock* self, void* arg);
#endif
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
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
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData

// @f4 0x141c9f7a0  bsresource/bsresourceentrycache.h:275
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_BSShaderData[];
Key** BSResource_REntryCache_Search_BSShaderData(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailableOrBusy_BSShaderData(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_BSShaderData(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_BSShaderData(self, key, BSResource_REntryCache_deadbeef_BSShaderData);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_BSShaderData) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_BSShaderData(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_BSShaderData

// @f4 0x141c9f820  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_BSShaderData {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BSShaderData(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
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
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BSShaderData(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BSShaderData

// @f4 0x141c9f8d0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSShaderData {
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

extern Entry BSResource_REntryCache_deadbeef_BSShaderData;

Entry** BSResource_REntryCache_Search_BSShaderData(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BSShaderData(void* a_map, const Key* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BSShaderData(a_map, arID, &BSResource_REntryCache_deadbeef_BSShaderData);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_BSShaderData && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSShaderData

// @f4 0x141c9f950  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSShaderData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_BSShaderData(volatile long* lock, uint32_t* arSleeper)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *arSleeper;
            if (n < 10000)
            {
                *arSleeper = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSShaderData

// @f4 0x141c9f9e0  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSShaderData {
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

void BSResource_REntryCache_AcquireWriteCtrl_BSShaderData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSShaderData

// @f4 0x141c9fb60  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSMaterialDB_48 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BSMaterialDB_48(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BSMaterialDB_48(Unknown_Item& amValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSMaterialDB_48

// @f4 0x141c9fc10  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSShaderData {
void** BSTObjectArena_Reserve_BSShaderData(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_BSShaderData(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_BSShaderData(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSShaderData

// @f4 0x141c9fc80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMaterialDB_48 {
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
    uint32_t BSTArray_AddUninitialized_BSMaterialDB_2();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSMaterialDB_2()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x30> > functor(this);
    return AddUninitialized(functor, oldCapacity, 24);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMaterialDB_48

// @f4 0x141c9fcd0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSShaderData {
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
Cursor* BSTObjectArena_Begin_BSShaderData(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSShaderData

// @f4 0x141c9fd40  bsresource/BSResourceEntryDB.h:1664
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_CachedGetAt {
struct Node;

// A counted pointer to a node.
struct NodePtr
{
    void BSResource_RHandleType_operator_assign_BSShaderData(Node* node); // assigns

    Node* node;
};

struct List
{
    Node* BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(Node* from); // the next node
    Node* BSResource_REntryCache_AcquireIfAvail_BSShaderData(Node* from); // the previous node
};

struct Owner
{
    bool BSResource_EntryDB_BSMaterialDB_DBTraits_CachedGetAt(Node* from, NodePtr* result, bool forward);

    uint8_t        unk000[0x180];
    List list; // 0x180
};

// Moves the result to the next or previous node from the given one; returns whether there was one.
bool Owner::BSResource_EntryDB_BSMaterialDB_DBTraits_CachedGetAt(Node* arNameID, NodePtr* arResult, bool abAllowFoundIfBusy)
{
    Node* node = abAllowFoundIfBusy ? list.BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(arNameID) : list.BSResource_REntryCache_AcquireIfAvail_BSShaderData(arNameID);
    bool found = node != NULL;
    if (arResult->node == node)
    {
        arResult->BSResource_RHandleType_operator_assign_BSShaderData(NULL);
    }
    arResult->BSResource_RHandleType_operator_assign_BSShaderData(node);
    return found;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_CachedGetAt

// @f4 0x141c9fdb0  bsresource/BSResourceEntryDB.h:830
namespace ns_BSResource_EntryDBBase_CachedGetAt_BSMaterialDB {
// BSResource_EntryDBBase_CachedGetAt_BSMaterialDB: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail_BSShaderData), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail_BSShaderData(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool BSResource_EntryDBBase_CachedGetAt_BSMaterialDB(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDBBase_CachedGetAt_BSMaterialDB(void* arNameID, FoundObject*& arpEntry, bool abAllowFoundIfBusy)
{
    arpEntry = abAllowFoundIfBusy ? table.BSResource_REntryCache_AcquireIfAvailOrBusy_BSShaderData(arNameID) : table.BSResource_REntryCache_AcquireIfAvail_BSShaderData(arNameID);
    return arpEntry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_CachedGetAt_BSMaterialDB

// @f4 0x141c9fe00  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BSMaterialDB {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSShaderData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSShaderData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[131264];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x141c9fe00
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSMaterialDB

// @f4 0x141c9fe50  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB(void*);

void BSResource_EntryDB_BSMaterialDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_CancelLoads

// @f4 0x141c9ff30  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSShaderData {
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

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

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
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSShaderData(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSShaderData

// @f4 0x141ca0080  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSShaderData {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSShaderData: clears the object's 0x20000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSShaderData();

    uint64_t       table[0x4000];  // 0
    Bucket buckets[4];    // 20000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSShaderData()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSShaderData

// @f4 0x141ca00c0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BSShaderData {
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

void BSResource_REntryCache_Clear_BSShaderData(Cache* apThis)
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
}   // namespace ns_BSResource_REntryCache_Clear_BSShaderData

// @f4 0x141ca01a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSShaderData {
// A block of queued pointers; the link to the next block follows the items.
struct QueueBlock
{
    void* items[128];  // 000
    QueueBlock* next;  // 400
};

// Block-linked FIFO of pointers: items are read from the head block and
// written to the tail block.
struct BlockQueue
{
    void* allocator;          // 00
    QueueBlock* head;         // 08
    QueueBlock** tailLink;    // 10
    QueueBlock* tail;         // 18
    QueueBlock* freeBlocks;   // 20
    void** writePos;          // 28
    void** readPos;           // 30
    int32_t count;            // 38

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArena_ClearFront_BSShaderData(bool releaseBlock);
};

// Drops the front item; once the head block is used up it is released to the
// allocator or kept on the free list.
void BlockQueue::BSTObjectArena_ClearFront_BSShaderData(bool abFreeMemory)
{
    ++readPos;
    if (readPos >= head->items + 128) {
        QueueBlock* next = head->next;
        if (head == tail) {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        } else {
            readPos = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(head);
        } else {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSShaderData

// @f4 0x141ca0240  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BSShaderData {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_BSShaderData(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BSShaderData

// @f4 0x141ca02c0  bsresource/BSResourceEntryDB.h:1604
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Demand {
// The owner whose +0x100 list is forwarded.  src: reasoned name
struct Owner {
    char pad00[0x100];
};

extern "C" void BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData(void* self, uint32_t zero, void* a, void* b, uint8_t c, uint64_t d);

// Forwards the call to the +0x100 sub-object with a zero second argument.
// src: reasoned name
void BSResource_EntryDB_BSMaterialDB_DBTraits_Demand(Owner* self, void* arNameID, void* arResult, uint8_t abCreateIfNotExist, uint64_t aArgs)
{
    BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData((char*)self + 0x100, 0, arNameID, arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Demand

// @f4 0x141ca02f0  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData {
struct BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_BSShaderData(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_c4e56dbc(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_BSShaderData_address();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_BSShaderData(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BSMaterialDB(BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData(BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_BSShaderData_address);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_BSShaderData(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_c4e56dbc(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return ::BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_BSShaderData(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BSMaterialDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData

// @f4 0x141ca0400  bsresource/BSResourceEntryDB.h:1078
namespace ns_BSResource_EntryDBBase_Demand_BSMaterialDB_ID_BSShaderData_ArgsType {
void BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDBBase_Demand_BSMaterialDB_ID_BSShaderData_ArgsType(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Demand_BSMaterialDB_char_ID_BSShaderData(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSMaterialDB_ID_BSShaderData_ArgsType

// @f4 0x141ca0430  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BSMaterialDB {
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

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BSShaderData(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BSMaterialDB_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BSMaterialDB(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    RefCountedObject* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BSShaderData(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BSMaterialDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    RefCountedObject* owned = pcurr;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(&owned->refCount, desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BSMaterialDB

// @f4 0x141ca05f0  bsmain/BSQueuedResourceCollection.h:237
namespace ns_BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_2 {
void BSTArray_Clear_BSMaterialDB_48(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_2(void* apArg1)
{
    BSTArray_Clear_BSMaterialDB_48((uint8_t*)apArg1 + 0x88, true);
}
}   // namespace ns_BSQueuedResourceCollection_DoClearHandles_BSMaterialDB_2

// @f4 0x141ca0600  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_2(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSMaterialDB_2

// @f4 0x141ca0620  bsmain/BSQueuedResourceCollection.h:234
namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_2 {
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_2(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}
}   // namespace ns_BSQueuedResourceCollection_DoGetBusyHandleCount_BSMaterialDB_2

// @f4 0x141ca06c0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB(char*, int, unsigned char);
void BSResource_EntryDB_BSMaterialDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x141ca06d0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BSShaderData(void*);

void BSResource_EntryDB_BSMaterialDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BSShaderData(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x141ca06e0  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSMaterialDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_25672203(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSMaterialDB_2(void* apThis, void* aeOldPriority, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_25672203(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSMaterialDB_2

// @f4 0x141ca0700  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_2 {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_2(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSMaterialDB_2

// @f4 0x141ca0810  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_FlushReleases {
void BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(void* object, char** base);

struct Object {
    char unk00[0x100];
    char data[0x100600];  // 100
    char tail[8];         // 100700
};

// src: reasoned; runs BSResource_EntryBucketQueue_Process_lambda_bd0b21bd on the +0x100700 part with the address of the +0x100 base. Name unknown.
void BSResource_EntryDB_BSMaterialDB_DBTraits_FlushReleases(Object* object)
{
    char* base = object->data;
    BSResource_EntryBucketQueue_Process_lambda_bd0b21bd(base + 0x100600, &base);
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_FlushReleases

// @f4 0x141ca0840  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSMaterialDB_2 {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSMaterialDB_2(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_d3b361bb(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSMaterialDB_2

// @f4 0x141ca0860  bsresource/BSResourceEntryDB.h:1737
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Forget {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSResource_REntryCache_Remove_BSShaderData(unsigned __int64, unsigned __int64);
void BSResource_RHandleType_operator_assign_BSShaderData(Arg1*, unsigned int);

void BSResource_EntryDB_BSMaterialDB_DBTraits_Forget(unsigned __int64 auiArg0, Arg1* arHandle)
{
	unsigned __int64 v0 = arHandle->u0;
	BSResource_REntryCache_Remove_BSShaderData(auiArg0 + 0x180, v0);
	BSResource_RHandleType_operator_assign_BSShaderData(arHandle, 0);
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Forget

// @f4 0x141ca0890  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSMaterialDB_2 {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSMaterialDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x141ca0890
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(1) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSMaterialDB_2

// @f4 0x141ca08e0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BSMaterialDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BSShaderData_address();
extern void* BSResource_REntryCache_AcquireIfExist_BSShaderData(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_c4e56dbc(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BSMaterialDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BSShaderData_address);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BSShaderData(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_c4e56dbc(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BSMaterialDB

// @f4 0x141ca09a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSMaterialDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void* BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_BSMaterialDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB = BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSMaterialDB

// @f4 0x141ca09d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSMaterialDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void* BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSMaterialDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB = BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSMaterialDB

// @f4 0x141ca0a00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSMaterialDB {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global->~BSResource_EntryDBBSMaterialDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSMaterialDB

// @f4 0x141ca0a30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSMaterialDB {
// BSResource::EntryDB<BSMaterialDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSMaterialDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSMaterialDB_DBTraits();
};

extern BSResource_EntryDBBSMaterialDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSMaterialDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSMaterialDB::DBTraits>>>>
struct BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSMaterialDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global->~BSResource_EntryDBBSMaterialDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSMaterialDB

// @f4 0x141ca0a70  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_BSShaderData {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSResource_REntryCache_NoOpFunctor_BSShaderData()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BSShaderData

// @f4 0x141ca0a80  bsmain/BSQueuedResourceCollection.h:244
namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSMaterialDB_2_BSShaderData {
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSMaterialDB_2_BSShaderData()
{
}
}   // namespace ns_BSQueuedResourceCollection_OnErrorImpl_BSMaterialDB_2_BSShaderData

// @f4 0x141ca0a90  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSShaderData {
void* BSTObjectArena_PageEnd_BSShaderData(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSShaderData

// @f4 0x141ca0aa0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSShaderData {
void* BSTObjectArena_PageEndT_BSShaderData(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSShaderData

// @f4 0x141ca0f30  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BSShaderData {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x100490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_BSShaderData(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** appDeadHead) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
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
        BSTIntrusiveRBTree_Remove_BSShaderData(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BSShaderData

// @f4 0x141ca10d0  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSMaterialDB {
namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct BSFixedString {
    const char* pData;
};

struct CArgs {
    uint8_t b0;
    BSFixedString str;
};

} // namespace BSResource

extern "C" {
BSResource::BSFixedString* BSFixedString_ctor_char(BSResource::BSFixedString* dst, const char* src);
BSResource::BSFixedString* BSFixedString_ctor_2(BSResource::BSFixedString* dst, const BSResource::BSFixedString* src);
void BSFixedString_dtor(BSResource::BSFixedString* str);
bool BSResource_Streamer_Request_BSShaderData(void* streamer, BSResource::Entry* entry, uint32_t prio, const BSResource::CArgs* args);
bool BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB(void* db, uint32_t prio, bool flag);
void BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(void* db, BSResource::Entry* entry, const BSResource::CArgs* args, uint32_t flag);
}

namespace BSResource {

struct EntryDBBase {
    uint8_t pad0[0x100];
    uint8_t kStreamer[8];

    uint32_t QueueToStreamer(const char* apPath, Entry* apEntry, uint32_t auiPriority, const CArgs& arArgs);
};

// Queues a resource entry to the streamer or loads it synchronously if the streamer queue is full.
// src: PC_PDB_2019 0x141ca10d0
uint32_t EntryDBBase::QueueToStreamer(const char* apNameText, Entry* apEntry, uint32_t aPriority, const CArgs& arUserArgs) {
    BSFixedString tmp;
    BSFixedString* pTmp = BSFixedString_ctor_char(&tmp, apNameText);

    CArgs cargs;
    cargs.b0 = arUserArgs.b0;
    BSFixedString_ctor_2(&cargs.str, pTmp);
    BSFixedString_dtor(&tmp);

    uint32_t minPrio = aPriority ? (aPriority - 1) : 0;
    uint32_t res = 6;
    while (!BSResource_Streamer_Request_BSShaderData(kStreamer, apEntry, aPriority, &cargs)) {
        if (!BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB(this, minPrio, true)) {
            BSResource_EntryDBBase_LoadEntryFromQueue_BSMaterialDB(this, apEntry, &cargs, 0);
            res = ((apEntry->uiState & 0x70000000u) != 0x30000000u) ? 1u : 0u;
            break;
        }
    }

    BSFixedString_dtor(&cargs.str);
    return res;
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BSMaterialDB

// @f4 0x141ca11e0  bsresource/bsresourceentrycache.h:725
namespace ns_BSResource_REntryCache_Remove_BSShaderData {
// addr: 0x14036ea70
// src: PC_PDB_2019 0x14036ea70
// src: public symbol name, PC_PDB_2019 0x14036ea70

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct LocalID;
struct Entry;

extern Entry BSResource_REntryCache_deadbeef_BSShaderData;

// BSSafeSleep
struct SafeSleep
{
    SafeSleep() : uiCount(0) {}

    void Wait()
    {
        if (uiCount < 10000)
        {
            ++uiCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    uint32_t uiCount;
};

// BSTAtomicValue
template <class T>
struct AtomicValue
{
    T CompareExchange(T aOld, T aNew) { return _InterlockedCompareExchange((long*)&value, (long)aNew, (long)aOld); }
    T Exchange(T aNew) { return _InterlockedExchange((long*)&value, (long)aNew); }

    T value;
};

// BSResource::REntryCache
class LocalREntryCache
{
public:
    void BSResource_REntryCache_Remove_BSShaderData(Entry* apEntry);

private:
    void BSResource_REntryCache_RemoveTombstones_BSShaderData();
    Entry** BSResource_REntryCache_Search_BSShaderData(const LocalID& aId, const Entry* const apTombstone) const;

    AtomicValue<volatile uint32_t> Lock;     // 0x00
    Entry** pTable;       // 0x08
    uint32_t TableSize;             // 0x10
    uint32_t TombstoneCount;        // 0x14
    uint32_t Active;                // 0x18
    uint32_t MaxActive;             // 0x1c
    uint32_t Misses;                // 0x20
};

void LocalREntryCache::BSResource_REntryCache_Remove_BSShaderData(Entry* apEntryArg)
{
    Entry* apEntry = apEntryArg;
    SafeSleep sleeper;
    while (Lock.CompareExchange(0, 0x80000000) != 0)
        sleeper.Wait();
    _mm_mfence();

    Entry** ppSlot = BSResource_REntryCache_Search_BSShaderData(*(const LocalID*)apEntry, &BSResource_REntryCache_deadbeef_BSShaderData);
    if (ppSlot && apEntry == *ppSlot)
    {
        *ppSlot = &BSResource_REntryCache_deadbeef_BSShaderData;
        ++TombstoneCount;
        --Active;
        if (TableSize > 32 && TombstoneCount > TableSize / 2)
            BSResource_REntryCache_RemoveTombstones_BSShaderData();
    }

    _mm_mfence();
    Lock.Exchange(0);
}
}   // namespace ns_BSResource_REntryCache_Remove_BSShaderData

// @f4 0x141ca12b0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSShaderData {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BSShaderData(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSShaderData

// @f4 0x141ca1330  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BSShaderData {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BSShaderData(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BSShaderData;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t unk00;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_BSShaderData(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSShaderData) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BSShaderData

// @f4 0x141ca15b0  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_BSShaderData {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* BSResource_Entry_ReplicateIfAvailable_BSShaderData();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141ca15b0
EntryTexture* EntryTexture::BSResource_Entry_ReplicateIfAvailable_BSShaderData()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_BSShaderData

// @f4 0x141ca1600  bsresource/bsresourceentry.h:223
namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BSShaderData {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141ca1600
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_BSShaderData

// @f4 0x141ca1650  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Request {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_BSMaterialDB_DBTraits_Request(Object* object, uint64_t arNameID, uint64_t arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    uint32_t result = BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(&object->unknown100, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
    {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_Request

// @f4 0x141ca16a0  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_c4e56dbc(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BSShaderData(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BSShaderData(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BSMaterialDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BSShaderData();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BSShaderData_BSMaterialDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BSShaderData);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BSShaderData(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_c4e56dbc(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return ::BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BSShaderData(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BSMaterialDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData

// @f4 0x141ca17a0  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_BSMaterialDB_ID_BSShaderData_ArgsType {
struct ResourceManager;
struct ResourceRequest;
struct ResourceHandle;
struct ResourceContext;

uint32_t BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(ResourceManager* manager, ResourceContext* context,
                      const ResourceRequest* request, ResourceHandle* handle,
                      bool createIfMissing, uint32_t flags, void* callbackContext);

uint32_t BSResource_EntryDBBase_Request_BSMaterialDB_ID_BSShaderData_ArgsType(ResourceManager* manager, const ResourceRequest* arNameID,
                      ResourceHandle* arResult, bool abCreateIfNotExist,
                      uint32_t aPriority, void* arUserArgs)
{
    return BSResource_EntryDBBase_Request_BSMaterialDB_char_ID_BSShaderData(manager, 0, arNameID, arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSMaterialDB_ID_BSShaderData_ArgsType

// @f4 0x141ca17d0  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BSShaderData {
extern "C" void BSFixedString_ctor_2(void* dst, const void* src);

namespace LocalSr {

struct StreamVtbl {
    uint64_t f00[3];
    uint64_t (*GetHash)(void* self);
};
struct Stream {
    StreamVtbl* vtbl;
};
struct Entry {
    uint64_t f00[2];
    Stream* f10;
};
struct Req {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    Entry* f38;
};
struct NameArg { uint8_t f00; uint64_t f08; };
struct Slot {
    uint8_t f00;
    uint64_t f08;
    __forceinline Slot(const NameArg& n) : f00(n.f00) { BSFixedString_ctor_2(&f08, &n.f08); }
};

} // namespace LocalSr

extern "C" LocalSr::Req* BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(void* pool);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(void* q, LocalSr::Req* req);

namespace LocalSr {

struct Streamer {
    uint64_t fHead[16384];
    Req reqs[8192];
    uint64_t fSched[16448];
    uint64_t fAlloc[16448];
    Slot slots[8192];
    uint64_t fSeqGap[16];
    volatile long seqCounter;

    Req* AllocReq() { return BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(fAlloc); }
    void Schedule(Req* r) { BSTLocklessQueue_PtrMultiProdCons_Add_BSShaderData(fSched, r); }
};

} // namespace LocalSr

extern "C" bool BSResource_Streamer_Request_BSShaderData(LocalSr::Streamer* self, LocalSr::Entry* apEntry, uint32_t aPriority, const LocalSr::NameArg* arArgs) {
    using namespace LocalSr;
    Req* req = self->AllocReq();
    if (!req) {
        return false;
    }
    uint32_t idx = static_cast<uint32_t>(req - self->reqs);
    Slot* slot = &self->slots[idx];
    if (slot) {
        ::new (slot) Slot(*arArgs);
    }
    uint32_t seq = static_cast<uint32_t>(_InterlockedIncrement(&self->seqCounter));
    uint64_t hash = apEntry->f10 ? apEntry->f10->vtbl->GetHash(apEntry->f10) : 0;
    req->f38 = apEntry;
    req->f30 = 0;
    req->f00 = (static_cast<uint64_t>(aPriority) << 32) | (hash >> 32);
    req->f08 = (hash << 32) | seq;
    self->Schedule(req);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BSShaderData

// @f4 0x141ca18d0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BSMaterialDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BSShaderData(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BSMaterialDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BSMaterialDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_BSShaderData(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BSMaterialDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BSMaterialDB

// @f4 0x141ca1960  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BSShaderData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 8192, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSShaderData;
extern StreamRequest* BSTIntrusiveRBTree_Search_BSShaderData(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BSShaderData(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BSShaderData(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BSShaderData(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BSShaderData(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

void BSResource_Streamer_Reschedule_BSShaderData(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BSShaderData(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BSShaderData(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BSShaderData(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BSShaderData(queue, &discard.head);
}

}
}   // namespace ns_BSResource_Streamer_Reschedule_BSShaderData

// @f4 0x141ca1d50  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSShaderData {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BSShaderData(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSShaderData

// @f4 0x141ca1de0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BSShaderData {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BSShaderData;
extern "C" void BSTIntrusiveRBTree_Insert_BSShaderData(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x100488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x100488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BSShaderData(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BSShaderData

// @f4 0x141ca1ea0  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BSShaderData {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BSShaderData;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_BSShaderData(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BSShaderData);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BSShaderData

// @f4 0x141ca1fd0  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BSShaderData {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BSShaderData(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BSShaderData

// @f4 0x141ca20d0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSShaderData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// An interlocked operand staged through memory.
struct AtomicValue {
	volatile uint32_t value;

	AtomicValue(uint32_t v) : value(v) {}
};

struct LockWord {
	uint32_t value;

	uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
	{
		AtomicValue exchange(newValue);
		AtomicValue comparand(expected);
		return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
	}

	bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSShaderData(uint32_t& spinCount);
};

// Tries to turn a single holder into the exclusive writer; on failure drops the hold and backs off,
// yielding for the first 10000 attempts and sleeping a millisecond after that.
bool LockWord::BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSShaderData(uint32_t& arSleeper)
{
	bool acquired = CompareExchange(0x80000000, 1) == 1;
	if (!acquired) {
		_InterlockedDecrement(&value);
		if (arSleeper < 10000) {
			++arSleeper;
			Sleep(0);
		} else {
			Sleep(1);
		}
	} else {
		_mm_mfence();
	}
	return acquired;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BSShaderData

// @f4 0x141ca21a0  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush {
// Returns a null pointer.
void *BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush()
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BSMaterialDB_DBTraits_UserFlush

// @f4 0x142af43a0  bsmain/BSMaterialDB.cpp:111
namespace ns_init_BSMaterialDB_MaterialIDBGEM {
extern unsigned char BSMaterialDB_MaterialIDBGEM[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSMaterialDB_MaterialIDBGEM()
{
    BSResource_ID_ctor_char_BSResourceID(BSMaterialDB_MaterialIDBGEM, ".bgem");
}
}   // namespace ns_init_BSMaterialDB_MaterialIDBGEM

// @f4 0x142af43c0  bsmain/BSMaterialDB.cpp:110
namespace ns_init_BSMaterialDB_MaterialIDBGSM {
extern unsigned char BSMaterialDB_MaterialIDBGSM[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSMaterialDB_MaterialIDBGSM()
{
    BSResource_ID_ctor_char_BSResourceID(BSMaterialDB_MaterialIDBGSM, ".bgsm");
}
}   // namespace ns_init_BSMaterialDB_MaterialIDBGSM
