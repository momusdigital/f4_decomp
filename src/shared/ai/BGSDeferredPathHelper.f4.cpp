// Functions of shared/ai/BGSDeferredPathHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x14000c5a0  shared/ai/BGSDeferredPathHelper.cpp:27
namespace ns_BGSDeferredPathHelper_BuildDeferredPath {
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (apObject != pOld) {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPathingCell;

class BSNavmeshInfo;
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLoc);
    BSPathingLocation& operator=(const BSPathingLocation& arLoc);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

struct BSPathingStart {
    BSPathingLocation Location;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    volatile long uiRefCount;
    BSPathingStart Start;
};

extern void BSActorPathingMessageQueue_scalar_deleting_dtor(class BSActorPathingMessageQueue*, unsigned) throw();
extern void BSTArrayBase_ctor(BSTArrayBase*) throw();

class BSActorPathingMessageQueue {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void IncRef() { _InterlockedIncrement(&refs); }
    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            BSActorPathingMessageQueue_scalar_deleting_dtor(this, 1);
    }
    struct Messages {
        unsigned capacity;
        __declspec(align(8)) char localMessages[24];
        BSTArrayBase count;
        Messages() : capacity(0x80000000) { BSTArrayBase_ctor(&count); }
    };
    struct QueueLock : BSSpinLock {
        QueueLock() {
            owningThread = 0;
            lockCount = 0;
        }
    };
    BSActorPathingMessageQueue() : refs(0), MessagesALock() {}

    long refs;
    Messages MessagesA;
    QueueLock MessagesALock;
};

class Actor {
public:
    bool CalculatePredictedPathLocation(float afLookAheadTime, BSPathingLocation& arOutPredictedLocation);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspPathingRequest);
};

class BSPathManager {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                   const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& aspMessageQueue,
                   bool abQueueIfPossible);
};

extern unsigned BSPathManager_QInstance_local_static_guard;
extern char BSPathManager_QInstance_instance[];
extern unsigned char* BSPathManager_ctor(char* pStorage) throw();
extern void atexit_BSPathManager_QInstance_instance() throw();
static inline BSPathManager* GetPathManager() throw() {
    if (!(BSPathManager_QInstance_local_static_guard & 1)) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
}

class BGSDeferredPathHelper {
public:
    bool BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest,
                           float afLookAheadTime, bool abUseStartLocation);

    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    bool bPathBuilt;
};

// src: PC_PDB_2019 0x14000c5a0
bool BGSDeferredPathHelper::BuildDeferredPath(Actor& arActor, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest,
                                              float afPredictionLookAheadTime, bool abForceBuild)
{
    BSPathingLocation oldStart(arspRequest->Start.Location);
    BSPathingLocation newStart(arspRequest->Start.Location);
    bool bResult;
    if (abForceBuild || (afPredictionLookAheadTime > 0.0f && arActor.CalculatePredictedPathLocation(afPredictionLookAheadTime, newStart))) {
        BSPathingRequest* pRequest = arspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = newStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        if (!spMessageQueue.pObject)
            spMessageQueue = new BSActorPathingMessageQueue();
        if (GetPathManager()->BuildPath(arspRequest, spMessageQueue, true)) {
            bPathBuilt = true;
            spRequest = arspRequest.pObject;
            bResult = true;
            return bResult;
        }
    }
    {
        BSPathingRequest* pRequest = arspRequest.pObject;
        const unsigned char uiClientData = pRequest->Start.Location.uiClientData;
        pRequest->Start.Location = oldStart;
        pRequest->Start.Location.uiClientData = uiClientData;
        bResult = arActor.SetPathfindingGoal(arspRequest);
    }
    return bResult;
}
}   // namespace ns_BGSDeferredPathHelper_BuildDeferredPath

// @f4 0x14000dd90  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_NiNode {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(void* queue);
extern void BSResource_Streamer_ScheduleRequest_NiNode(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x2000];
    uint8_t padTable[0x40000];
    uint8_t kQueue[0x38400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x14000dd90
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_NiNode(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x1fff);
                uint32_t slot = 0x2000;
                uint32_t probes = 0x2000;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x1fff;
                    --probes;
                } while (slot == 0x2000);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_NiNode

// @f4 0x14000df10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSActorPathingMessage {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);

class BSPathingSolution;
extern void BSPathingSolution_dtor(BSPathingSolution*);
class BSPathingSolution {
    long refCount;
public:
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            BSPathingSolution_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() { T* solution = ptr; if (solution) solution->DecRef(); }
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;

};

template<> class BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> {
    BSPathingRequest* ptr;
public:
    ~BSTSmartPointer() {
        BSPathingRequest* request = ptr;
        if (request && _InterlockedDecrement(&request->refCount) == 0)
            delete request;
    }
};

class BSActorPathingMessage {
    unsigned type;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> request;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> solution;
};

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return (capacity & 0x80000000u) ? local : heap; }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14000df10
void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> >::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSActorPathingMessage* first = static_cast<BSActorPathingMessage*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BSActorPathingMessage();
}
}   // namespace ns_BSTArray_DestructItems_BSActorPathingMessage

// @f4 0x14000e040  bsresource/BSResourceEntryDB.h:754
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSModelDB {
// src: PC_PDB_2019 0x14000e040 (BSResource::EntryDBBase<BSModelDB traits>::ForceLoadEntry)

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

// load option bits of the model database arguments; the defaults are set by the constructor
struct ArgsFlags
{
    ArgsFlags()
    {
        flag0 = true;
        flag1 = false;
        flag2 = true;
        flag3 = true;
        flag4 = false;
        flag5 = true;
    }

    bool flag0 : 1;
    bool flag1 : 1;
    bool flag2 : 1;
    bool flag3 : 1;
    bool flag4 : 1;
    bool flag5 : 1;
};

struct CArgs
{
    CArgs() :
        lodMult(0),
        loadLevel(0)
    {
    }

    uint32_t lodMult;
    uint32_t loadLevel;
    ArgsFlags flags;
    BSFixedString texturePath;
};

struct Entry;

void* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, Entry* entry, CArgs& args);
bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(void* db, Entry* entry, const CArgs& args, bool deferred);

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(uint8_t* self, Entry* apEntry)
{
    CArgs cargs;
    if (BSResource_Streamer_PopMatchingEntry_NiNode(self + 0x100, apEntry, cargs))
        BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(self, apEntry, cargs, false);
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BSModelDB

// @f4 0x14000e330  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint64_t s = static_cast<uint64_t>(uiStep + (BUCKETS - 1U));
        Buckets[s % BUCKETS].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BSModelDB {
struct DBTraits {
    typedef NiPointer<NiNode> DataType;
    struct ArgsType {
        int32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bFlags;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData,
        uint32_t& arUserFlags);
};
}  // namespace BSModelDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[69792];
    EntryBucketQueue<EntryType, 512> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x14000e330
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BSModelDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data, apEntry->UserFlags);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB

// @f4 0x14000ebd0  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_NiNode {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSModelDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSModelDB::DBTraits> {
public:
    uint8_t unk00[0x88700];
    EntryBucketQueue<TargetEntry, 512> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x10200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        uint64_t UserArgs[2];
        BSFixedString NameText;
    };
    uint8_t unk00[0x10000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x10200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x14000ebd0
template <>
void BSResource::Streamer<BSResource::TargetHandle, 4096>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 4096>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_NiNode
