// Functions of bsmain/BSMaterialDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include "types/BSShaderData.h"

// @f4 0x141c9c950  bsmain/BSMaterialDB.cpp:46
namespace ns_BSMaterialDB_DBTraits_Create {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

namespace BSResource {
class Stream {
public:
    virtual ~Stream();
    unsigned totalSize;
};
}
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;
class BSIOStreamTraits {
public:
    StreamPtr spStream;
    bool bValid;
    BSFixedString FileName;
    unsigned Read(void* apDest, unsigned auiBytes);
};
class BSIStream {
public:
    BSIStream(const StreamPtr&, bool);
    virtual ~BSIStream();
    BSIOStreamTraits traits;
};
namespace BSStreamer {
class ScrapAllocator {
protected:
    void Allocate();
    void Free();
public:
    char* pBuffer;
    unsigned uiSize;
};
class ScrapStreamer : public ScrapAllocator {
public:
    char* pCursor;
    unsigned short usVersion;
    explicit ScrapStreamer(unsigned size) {
        uiSize = size;
        Allocate();
        pCursor = pBuffer;
        usVersion = 0;
    }
    ~ScrapStreamer() { Free(); }
};
}
namespace BSShaderManager {
enum ShaderEnum { Effect = 0, Lighting = 8 };
}
extern void* operator_new(size_t);
class BSShaderData {
    unsigned char materialData[0x1e0];
public:
    static void* operator new(size_t size) throw() { return operator_new(size); }
    BSShaderData();
    bool LoadFromJSONStream(const char*, BSShaderManager::ShaderEnum);
    void LoadBinary(const BSStreamer::ScrapStreamer&, BSShaderManager::ShaderEnum);
};
namespace BSMaterialDB {
struct DBTraits {
    struct ArgsType { bool effectMaterial; };
    static void Create(StreamPtr&, const char*, const ArgsType&, BSShaderData*&);
};
}
// src: PC_PDB_2019 0x141c9c950
void BSMaterialDB::DBTraits::Create(StreamPtr& arspStream, const char*, const ArgsType& arArgs, BSShaderData*& arpResult) {
    MemoryContextScope context(15);
    if (!arspStream.ptr->totalSize)
        return;
    BSIStream instream(arspStream, true);
    if (!instream.traits.bValid || !instream.traits.spStream.ptr)
        return;
    const unsigned size = instream.traits.spStream.ptr->totalSize;
    if (!size)
        return;
    char firstCharacter = 0;
    instream.traits.Read(&firstCharacter, 1);
    arpResult = new BSShaderData;
    if (firstCharacter == '{') {
        MemoryManager::AutoScrapBuffer buffer(size + 1, 8);
        char* text = static_cast<char*>(buffer.pPtr);
        text[0] = firstCharacter;
        instream.traits.Read(text + 1, size - 1);
        text[size] = 0;
        for (unsigned i = 0; i < size; ++i) {
            if (text[i] == '\\' && text[i + 1] != '\\')
                text[i] = '/';
        }
        arpResult->LoadFromJSONStream(text, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    } else {
        BSStreamer::ScrapStreamer streamer(size);
        char* data = streamer.pBuffer;
        data[0] = firstCharacter;
        instream.traits.Read(data + 1, size - 1);
        arpResult->LoadBinary(streamer, arArgs.effectMaterial ? BSShaderManager::Effect : BSShaderManager::Lighting);
    }
}
}   // namespace ns_BSMaterialDB_DBTraits_Create

// @f4 0x141c9cbf0  bsmain/BSMaterialDB.cpp:115
namespace ns_BSMaterialDB_InitSDM {
// BSMaterialDB::InitSDM, ported from the InitSDM twins 0x1427b6750 and 0x1407cbd30 (registers two extensions)

extern __declspec(thread) uint32_t etMemContextS;

struct Scope {
    Scope(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern uint32_t BSMaterialDB_MaterialIDBGSM_uiExt;
extern uint32_t BSMaterialDB_MaterialIDBGEM_uiExt;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB[];
EntryDB* BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB* db);

static inline void Help_1()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSMaterialDB)
        BSTSingletonSDMBase_pinstanceS_BSMaterialDB = BSResource_EntryDB_BSMaterialDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSMaterialDB);
}

void BSMaterialDB_InitSDM()
{
    Scope scope(9);
    void* proot = 0;
    Help_1();
    BSResource_GetLocationRoot(&proot, false);
    BSTSingletonSDMBase_pinstanceS_BSMaterialDB->root = proot;
    BSResource_RegisterDBForExtension(BSMaterialDB_MaterialIDBGSM_uiExt, BSTSingletonSDMBase_pinstanceS_BSMaterialDB);
    BSResource_RegisterDBForExtension(BSMaterialDB_MaterialIDBGEM_uiExt, BSTSingletonSDMBase_pinstanceS_BSMaterialDB);
}
}   // namespace ns_BSMaterialDB_InitSDM

// @f4 0x141c9fa60  bsmain/BSQueuedResourceCollection.h:150
namespace ns_BSQueuedResourceCollection_Add_BSMaterialDB_BSShaderData {
class BSFixedString {
public:
    const char* data;
    BSFixedString(BSFixedString&& arOther);
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {
    uint64_t unk00;
};
struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};
template <class T, class ArgsT>
class Entry : public EntryBase {
public:
    T data;
};
template <class TraitsT>
class EntryDB;
template <class TraitsT, class DBT>
struct EntryDBTraits {
    struct CArgs {};
};
template <class EntryT>
class EntryQueue {
public:
    uint64_t unk00[3];
    void Push(EntryT* apEntry);
};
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
    __forceinline RHandleType(RHandleType&& arOther) : pEntry(arOther.pEntry) {
        arOther.pEntry = 0;
    }
    __forceinline ~RHandleType();
};

typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;

template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacityAndFlags;
    uint32_t unk04;
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        if (uiCapacityAndFlags & 0x80000000u) {
            return aLocal;
        }
        return pHeap;
    }
};

template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    uint32_t Add(T&& arVal);
};

template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;

        __forceinline HandleEntry(BSResource::TargetHandle&& amHandle, BSFixedString&& amName)
            : hEntry(static_cast<BSResource::TargetHandle&&>(amHandle))
            , kName(static_cast<BSFixedString&&>(amName))
            , iNextBusy(-1)
        {}
    };

    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
    uint8_t unk7C[0x0c];
    BSTArray<HandleEntry, BSTSmallArrayHeapAllocator<48> > aEntries;
    int32_t iFirstBusy;

    void Add(BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName);
};

// src: PC_PDB_2019 0x141c9fa60
template <>
void BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::Add(
    BSResource::TargetHandle&& amHandle, bool abBusy, BSFixedString&& amName)
{
    if (!amHandle.pEntry) {
        return;
    }
    uint32_t uiIdx = aEntries.Add(HandleEntry(static_cast<BSResource::TargetHandle&&>(amHandle), static_cast<BSFixedString&&>(amName)));
    if (abBusy) {
        ++uiBusyCount;
        static_cast<HandleEntry*>(aEntries.GetData())[uiIdx].iNextBusy = iFirstBusy;
        iFirstBusy = static_cast<int32_t>(uiIdx);
    }
}
}   // namespace ns_BSQueuedResourceCollection_Add_BSMaterialDB_BSShaderData

// @f4 0x141c9fe60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSMaterialDB_48 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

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
typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BSMaterialDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BSMaterialDB::DBTraits> {
public:
    uint8_t unk00[0x100700];
    EntryBucketQueue<TargetEntry, 32> ReleaseQueue;
};
}

extern "C" BSResource::EntryDB<BSMaterialDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}
}

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk04;
    void Deallocate();
};
template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        uint8_t aLocal[N];
    };
    __forceinline void* GetData() {
        return bLocal ? aLocal : pHeap;
    }
};
template <class DBT, uint32_t N>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        BSResource::TargetHandle hEntry;
        BSFixedString kName;
        int32_t iNextBusy;
        uint32_t unk14;
    };
};
template <class T, class AllocT>
class BSTArray : public AllocT {
public:
    uint32_t uiSize;
    void Clear(bool abDeallocate);
};
typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::HandleEntry TargetHE;

// src: PC_PDB_2019 0x141c9fe60
template <>
void BSTArray<TargetHE, BSTSmallArrayHeapAllocator<48> >::Clear(bool abFreeMemory) {
    if (GetData()) {
        uint32_t uiCount = uiSize;
        TargetHE* pData = static_cast<TargetHE*>(GetData());
        for (uint32_t i = 0; i < uiCount; ++i) {
            pData[i].~TargetHE();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        uiSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSMaterialDB_48

// @f4 0x141ca0550  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSMaterialDB_2 {
namespace BSMaterialDB { struct DBTraits; }
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};

namespace BSResource {
    struct EntryBase;
    template <class Traits> class EntryDB;
}
struct ReleaseQueue {
    unsigned __int64 lock;
    BSResource::EntryBase* head;
    BSResource::EntryBase** tail;
};
void BSResource_EntryQueue_Push_BSShaderData(ReleaseQueue* queue, BSResource::EntryBase* entry);
struct ReleaseState {
    unsigned char precedingState[0x100700];
    struct {
        ReleaseQueue Buckets[32];
        volatile unsigned int uiStep;
        void Push(BSResource::EntryBase* apEntry, unsigned int auiStepDelay) {
            auiStepDelay += uiStep;
            auiStepDelay &= 31;
            BSResource_EntryQueue_Push_BSShaderData(&Buckets[auiStepDelay], apEntry);
        }
    } ReleaseQueueData;
};
extern ReleaseState* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(BSResource::EntryBase* entry);

template <class DB, unsigned int Count>
class BSQueuedResourceCollection {
public:
    struct HandleEntry {
        struct HandleType {
            BSResource::EntryBase* entry;
            ~HandleType() {
                if (entry) {
                    BSResource::EntryBase* released = entry;
                    ReleaseState* state = BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
                    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                        state->ReleaseQueueData.Push(released, 31);
                }
            }
        } Handle;
        BSFixedString Name;
        unsigned int NextBusy;
    };
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        unsigned char local[Bytes];
        void* heap;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

typedef BSQueuedResourceCollection<BSResource::EntryDB<BSMaterialDB::DBTraits>, 2>::HandleEntry MaterialHandleEntry;

template <>
// src: PC_PDB_2019 0x141ca0550
void BSTArray<MaterialHandleEntry, BSTSmallArrayHeapAllocator<48> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    MaterialHandleEntry* items = static_cast<MaterialHandleEntry*>((capacity & 0x80000000u) ? static_cast<void*>(local) : heap);
    MaterialHandleEntry* item = items + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            item->~MaterialHandleEntry();
            ++item;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSMaterialDB_2

// @f4 0x141ca0720  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace BSMaterialDB { struct DBTraits {}; }

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        bool unk00;
        uint8_t unk01[7];
        BSFixedString name;
        __forceinline CArgs() : unk00(false) {}
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BSShaderData*, EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BSShaderData*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BSMaterialDB::DBTraits>>, 8192> streamer;
    uint8_t unk101[1050112 - 0x101];
    EntryBucketQueue<EntryT, 32> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits, BSResource::EntryDB<BSMaterialDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB<BSMaterialDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BSMaterialDB

// @f4 0x141ca0ab0  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BSShaderData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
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

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint8_t bFlag;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSShaderData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSShaderData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BSShaderData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSShaderData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x20000];
    StreamRequest aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs aArgs[8192];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x141ca0ab0
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSShaderData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSShaderData(this, &pdead);
            if (pReq) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BSShaderData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSShaderData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSShaderData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BSShaderData

// @f4 0x141ca0c60  bsresource/BSResourceEntryDB.h:947
namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB {
namespace BSMaterialDB { struct DBTraits; }
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSResource {
template <class Storage, class Args> class Entry;
template <class Traits> class EntryDB;

template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs {
        CArgs() : args() {}

        bool args;
        BSFixedString name;
    };
};

template <class E, class Database> class RHandleType {
public:
    typedef E EntryType;
    typedef Database DBType;
};

template <class Handle, unsigned Capacity> class Streamer {
public:
    typedef typename Handle::EntryType EntryType;
    typedef typename Handle::DBType Database;
    EntryType* PopRequestIfSameOrBetter(unsigned int priority, typename Database::CArgs& args);

private:
    EntryType* requestTable[2 * Capacity];
};

template <class Traits> class EntryDBBase;

template <> class EntryDB<BSMaterialDB::DBTraits> {
public:
    typedef EntryDBTraits<BSMaterialDB::DBTraits, EntryDB>::CArgs CArgs;
};

typedef EntryDB<BSMaterialDB::DBTraits> MaterialDB;
typedef EntryDBTraits<BSMaterialDB::DBTraits, MaterialDB> MaterialTraits;
typedef Entry<BSShaderData*, MaterialTraits::CArgs> MaterialEntry;
typedef RHandleType<MaterialEntry, MaterialDB> MaterialHandle;

template <> class EntryDBBase<MaterialTraits> {
protected:
    bool PopIfSameOrBetter(unsigned int priority, bool keepResource);

private:
    bool LoadEntryFromQueue(MaterialEntry* entry, const MaterialTraits::CArgs& args, bool keepResource);

    unsigned char entryIndex[0x100];
    Streamer<MaterialHandle, 8192> streamer;
};

// src: PC_PDB_2019 0x141ca0c60
bool EntryDBBase<MaterialTraits>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy)
{
    MaterialTraits::CArgs cargs;
    MaterialEntry* entry = streamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool popped = entry != nullptr;
    if (popped && !LoadEntryFromQueue(entry, cargs, abSkipIfBusy)) {
        entry = streamer.PopRequestIfSameOrBetter(aPriority, cargs);
        while (entry) {
            if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy))
                break;
            entry = streamer.PopRequestIfSameOrBetter(aPriority, cargs);
        }
    }
    return popped;
}
}
}   // namespace ns_BSResource_EntryDBBase_PopIfSameOrBetter_BSMaterialDB

// @f4 0x141ca0d40  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSShaderData {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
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

struct BSFixedString {
    const char* pData;
    BSFixedString& operator=(const BSFixedString& rhs);
};

struct CArgs {
    uint8_t bFlag;
    BSFixedString str;
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BSShaderData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BSShaderData(void* streamer, BSResource::StreamRequest** appDeadHead);
extern void* BSFixedString_operator_assign(void* dst, const void* src);
extern void BSTIntrusiveRBTree_Remove_BSShaderData(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BSShaderData(void* streamer, BSResource::StreamRequest*& arpDeadHead);

inline BSResource::BSFixedString& BSResource::BSFixedString::operator=(const BSResource::BSFixedString& rhs) {
    BSFixedString_operator_assign(this, &rhs);
    return *this;
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x20000];
    StreamRequest aRequests[1];
    uint8_t padMid[0xc03c0];
    CArgs aArgs[8192];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x141ca0d40
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BSShaderData(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BSShaderData(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = pReq->pEntry;
                *arArgsResult = aArgs[(uint32_t)(pReq - aRequests)];
                pReq->pEntry = 0;
                if (pReq == pBestNode) {
                    StreamRequest* right = pReq->pRight;
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (right) {
                        next = right;
                        while (next->pLeft) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = (StreamRequest*)(cur->uParent & ~uintptr_t(1));
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = (StreamRequest*)(parent->uParent & ~uintptr_t(1));
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BSShaderData(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BSShaderData(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BSShaderData(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BSShaderData
