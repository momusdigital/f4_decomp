// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new.h>
#include <string.h>
#include "BSReadWriteLock.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSTEventSink.h"
#include "types/BSThread.h"

// @f4 0x141cb0360  bsmain/BSTextureStreamer.cpp:1881
namespace ns_BSTextureStreamer_lambda_b91db845_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_15(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BSTextureStreamer_lambda_b91db845_operator_call(int64_t *self,int64_t *arTexture)
{
    int64_t *v1;
    int64_t *v3;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, int64_t))(*v3 + 0xf8))(v3,*self);
    self = (int64_t *)*self;
    v3 = (int64_t *)*arTexture;
    if (v3 != self) {
        if (self != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(self + 1));
        }
        *arTexture = (int64_t)self;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_15(v1, v3);
        }
    }
    return;
}
}   // namespace ns_BSTextureStreamer_lambda_b91db845_operator_call

// @f4 0x141cb0410  bsmain/BSTextureStreamer.cpp:2009
namespace ns_BSTextureStreamer_lambda_629cb2bb_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void BSTextureStreamer_lambda_629cb2bb_operator_call(int64_t *self,int64_t *arTexture)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*self + 200));
    v3 = (int64_t *)*arTexture;
    v4 = *(int64_t **)(*self + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *arTexture = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace ns_BSTextureStreamer_lambda_629cb2bb_operator_call

// @f4 0x141cb04d0  bsmain/BSTextureStreamer.cpp:2378
namespace ns_BSTextureStreamer_lambda_b977ca9a_operator_call {
extern int64_t * IRendererResourceManager_pInstance;
extern __declspec(thread) uint32_t etMemContextS;


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
inline uint32_t decref_16(int64_t * v1, int64_t * v3, int64_t * v4)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v3 + 8))(v3,v4);
    }
    return count;
}

void BSTextureStreamer_lambda_b977ca9a_operator_call(int64_t *self,int64_t *arTexture)
{
    int64_t *v1;
    int64_t *v3;
    int64_t *v4;

    MemoryContextScope ctx0(0x2a);
    v3 = IRendererResourceManager_pInstance;
    (*(void (**)(int64_t *, uint64_t))(*v3 + 0xf8))(v3,*(uint64_t *)(*self + 200));
    v3 = (int64_t *)*arTexture;
    v4 = *(int64_t **)(*self + 200);
    if (v3 != v4) {
        if (v4 != (int64_t *)0x0) {
            _InterlockedIncrement((long *)&*(int *)(v4 + 1));
        }
        *arTexture = (int64_t)v4;
        if (v3 != (int64_t *)0x0) {
            v1 = v3 + 1;
            decref_16(v1, v3, v4);
        }
    }
    return;
}
}   // namespace ns_BSTextureStreamer_lambda_b977ca9a_operator_call

// @f4 0x141cb0aa0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845 {
// src: PC_PDB_2019 0x141cb0aa0

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};


class NiTexture : public NiRefObject {};

class IRendererResourceManager
{
public:
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
    virtual void CreateTriShapeRendererData(); virtual void CreateSubIndexTriShape(); virtual void IncRefTriShape(); virtual void DecRefTriShape();
    virtual void v40(); virtual void v48(); virtual void IncRefDynamicTriShape(); virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape(); virtual void ApplyMaterials(); virtual void SetTriShapeStreamDynamicFlags(); virtual void CreateParticleShape();
    virtual void IncRefParticleShape(); virtual void DecRefParticleShape(); virtual void CreateLineShape(); virtual void v98();
    virtual void va0(); virtual void va8(); virtual void IncRefLines(); virtual void DecRefLines();
    virtual void IncRefDynamicLines(); virtual void DecRefDynamicLines(); virtual void LoadTexture(); virtual void CreateStreamingTexture();
    virtual void ReadStreamingTextureData(); virtual void CreateStreamingTextureArraySlice(); virtual void ReadStreamingTextureDataToArraySlice();
    virtual void CreateTexture(NiTexture* apTexture);   // +0xf8
};

extern "C" IRendererResourceManager* IRendererResourceManager_pInstance;

namespace BSResource
{
    struct EntryBase;

    struct EntryDBBaseUtil
    {
        enum RequestAction { kNone = 0, kCreate = 1 };
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    struct EntryBase
    {
        char pad00[0x20];
    };

    template <class T>
    struct Entry : public EntryBase
    {
        T data;   // +0x20
    };

    template <class E>
    struct RHandleType
    {
        E* pEntry;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<NiPointer<NiTexture> > EntryType;
        template <class F>
        bool DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate);
    };
}

namespace BSTextureDB { struct DBTraits; }

struct lambda
{
    NiTexture* operator()() const
    {
        IRendererResourceManager_pInstance->CreateTexture(pTexture);
        return pTexture;
    }
    NiTexture* pTexture;
};

template <class Traits>
template <class F>
bool BSResource::EntryDB<Traits>::DemandUserCreate(const RHandleType<EntryType>& arHandle, const F& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && EntryDBBaseUtil::DemandUserCreateAction(arHandle.pEntry) == EntryDBBaseUtil::kCreate) {
        NiPointer<NiTexture> spData;
        {
            MemoryContextScope kScope(0x2a);
            spData = arCreate();
        }
        arHandle.pEntry->data = spData;
        EntryDBBaseUtil::PostDemandEntryAction(arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}

template bool BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<lambda>(const RHandleType<EntryType>&, const lambda&);
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b91db845

// @f4 0x141cb0ba0  bsresource/BSResourceEntryDB.h:1641
namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a {
// src: PC_PDB_2019 0x141cb0ba0
// BSResource::EntryDB<BSTextureDB::DBTraits>::DemandUserCreate<<lambda_b977ca9ad0805a0c8373a66c37715ab1> >
// (the lambda's operator() is BSTextureStreamer_lambda_b977ca9a_operator_call; the decorated name carries the lambda's hash, so FUN_ names stand in)

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        if (m_pObject && _InterlockedDecrement(&m_pObject->m_uiRefCount) == 0)
            m_pObject->DeleteThis();
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        T* pOld = m_pObject;
        if (pOld != arOther.m_pObject)
        {
            if (arOther.m_pObject)
                _InterlockedIncrement(&arOther.m_pObject->m_uiRefCount);
            m_pObject = arOther.m_pObject;
            if (pOld)
            {
                long lCount = _InterlockedExchangeAdd(&pOld->m_uiRefCount, -1) - 1;
                if (lCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    T* m_pObject;
};

namespace BSResource
{
    struct EntryBase;
    enum RequestAction { RA_NONE = 0, RA_CREATE = 1 };
    struct EntryDBBaseUtil
    {
        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };
    struct TextureEntry
    {
        uint8_t pad_00[0x20];
        NiPointer<NiRefObject> data;   // 0x20
    };
    struct TextureHandle
    {
        TextureEntry* pEntry;
    };
}

struct TextureCreateLambda
{
    void* pCapture;
    // Q14: the lambda's operator() lives in the original unit, where the compiler sees that it only writes through
    // arData; the checker binds callees only by name, so it is declared here and noalias stands in for that knowledge.
    __declspec(noalias) void BSTextureStreamer_lambda_b977ca9a_operator_call(NiPointer<NiRefObject>& arData) const;
    __forceinline void operator()(NiPointer<NiRefObject>& arData) const { BSTextureStreamer_lambda_b977ca9a_operator_call(arData); }
};

struct TextureEntryDB
{
    bool BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate);
};

bool TextureEntryDB::BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a(const BSResource::TextureHandle& arHandle, const TextureCreateLambda& arCreate)
{
    bool bResult = false;
    if (arHandle.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction((BSResource::EntryBase*)arHandle.pEntry) == BSResource::RA_CREATE)
    {
        NiPointer<NiRefObject> data;
        arCreate(data);
        arHandle.pEntry->data = data;
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase*)arHandle.pEntry);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_EntryDB_BSTextureDB_DBTraits_DemandUserCreate_lambda_b977ca9a

// @f4 0x141cb12f0  bsresource/bsresourceutil.h:96
namespace ns_BSResource_Replicate_NiTexture {
class NiTexture;
template <class T> class NiPointer;

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 63);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<TexEntry, 64> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BSTextureDB;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BSTextureDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x141cb12f0
    template <>
    void Replicate<TexEntry, EntryDB<BSTextureDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace ns_BSResource_Replicate_NiTexture

// @f4 0x141cb2740  bsmain/BSTextureStreamer.cpp:1443
namespace ns_BSTextureStreamer_Manager_ctor {
typedef void* HANDLE;
extern "C" __declspec(dllimport) HANDLE __stdcall CreateEventA(void*, int, int, const char*);

class BSThread {
    unsigned char threadData[72];
public:
    BSThread();
    virtual ~BSThread();
};
namespace BSResource {
    struct NameFoundEvent;
    namespace Archive2 { class RegisteredEvent; struct ClearRegistryEvent; }
}
namespace BSTextureStreamer { class Manager; }
extern BSTextureStreamer::Manager* BSTSingletonSDMBase_pinstanceS_BSTextureStreamer;
template<class T> class BSTSingletonSDM {
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSTextureStreamer = static_cast<T*>(this); }
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);
inline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = previous; }
};
struct BSEventFlag {
    HANDLE handle;
    BSEventFlag(bool manual = false) : handle(CreateEventA(0, manual, false, 0)) {}
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
public:
    BSReadWriteLock();
};
namespace BSBTreeFile { class MemoryPager { public: unsigned uiPageSize; protected: MemoryPager(unsigned, unsigned); }; }
extern char BSTScatterTableKernel_deadbeef_BSResource_ID;
extern bool BSTextureStreamer_HasAManager;
extern void BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest(void*);
extern void BSTLocklessQueue_ObjQueueBase_ctor_TextureEscalateRequest(void*);
extern void BSTextureIndex_Index_ctor(void*, void*);
extern void BSResource_RegisterNameFoundEventSink(void*);
extern void BSResource_RegisterArchive2RegisteredEvent(void*);
extern void BSResource_RegisterClearArchiveRegistryEventSink(void*);
extern bool BSThread_Initialize(BSThread*, int, const char*);
extern void BSThread_SetThreadPriority(BSThread*, int);
extern void* simpleMalloc(void*, unsigned, unsigned);
extern void simpleFree(void*, void*);
namespace BSTextureStreamer {
class StreamDetailI {
    bool active;
public:
    StreamDetailI() : active(true) {}
    virtual ~StreamDetailI();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*)) = 0;
    virtual void Initialize(void*) = 0;
    virtual void Start() = 0;
    virtual void Stop() = 0;
    virtual void Reset() = 0;
    virtual void Finish() = 0;
    virtual bool IsReady() = 0;
};
class zlibStreamDetail : public StreamDetailI {
    unsigned char stream[88];
public:
    zlibStreamDetail() {}
    virtual ~zlibStreamDetail();
    virtual void SetAllocator(void* (*)(void*,unsigned,unsigned),void (*)(void*,void*));
    virtual void Initialize(void*);
    virtual void Start();
    virtual void Stop();
    virtual void Reset();
    virtual void Finish();
    virtual bool IsReady();
    static void* operator new(size_t size) { return Allocate(size); }
};
struct RequestQueueType {
    unsigned char requests[623616];
    RequestQueueType() { BSTLocklessQueue_ObjQueueBase_ctor_TextureRequest(this); }
};
struct EscalateQueueType {
    unsigned char requests[2304];
    EscalateQueueType() { BSTLocklessQueue_ObjQueueBase_ctor_TextureEscalateRequest(this); }
};
class Pager : public BSBTreeFile::MemoryPager {
    unsigned pageState;
public:
    Pager() : MemoryPager(0, 4096) {}
};
struct TextureIndex {
    unsigned char index[3168];
    TextureIndex(Pager* pager) { BSTextureIndex_Index_ctor(this,pager); }
};
struct LooseTextureSet {
    void* policy;
    unsigned flags, capacity, freeCount, lastFree;
    void* sentinel;
    void* allocator;
    void* entries;
    LooseTextureSet() : capacity(0), freeCount(0), lastFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BSResource_ID), entries(0) {}
};
typedef BSTEventSink<BSResource::NameFoundEvent> NameSink;
typedef BSTEventSink<BSResource::Archive2::RegisteredEvent> RegisteredSink;
typedef BSTEventSink<BSResource::Archive2::ClearRegistryEvent> ClearSink;
class Manager : public BSThread, public NameSink, public RegisteredSink, public ClearSink, public BSTSingletonSDM<Manager> {
    __declspec(align(128)) RequestQueueType RequestQueue;
    EscalateQueueType EscalateQueue;
    std::unique_ptr<StreamDetailI> pThreadZStream;
    void* pThreadShadowBuffer;
    void* pRootRequest;
    void* pLowestRequest;
    BSEventFlag HasWork, AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    volatile bool bThreadActive;
public:
    virtual ~Manager();
    virtual unsigned ProcessEvent(const BSResource::NameFoundEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::RegisteredEvent&, void*);
    virtual unsigned ProcessEvent(const BSResource::Archive2::ClearRegistryEvent&, void*);
    Manager();
};

// src: PC_PDB_2019 0x141cb2740
Manager::Manager() : pThreadShadowBuffer(0), HasWork(false), AnyTextureComplete(true),
    StreamArrayLock(BSReadWriteLock()), Tr(&Pg), bRun(true), bThreadActive(false) {
    BSTextureStreamer_HasAManager = true;
    MemoryContext context(42);
    pThreadZStream.reset(new zlibStreamDetail);
    pThreadZStream->SetAllocator(simpleMalloc, simpleFree);
    pThreadZStream->Initialize(0);
    pThreadShadowBuffer = Allocate(0x80000);
    if (pThreadZStream->IsReady()) {
        BSResource_RegisterNameFoundEventSink(static_cast<NameSink*>(this));
        BSResource_RegisterArchive2RegisteredEvent(static_cast<RegisteredSink*>(this));
        BSResource_RegisterClearArchiveRegistryEventSink(static_cast<ClearSink*>(this));
        BSThread_Initialize(this, 0x10000, "BSTextureStreamer");
        BSThread_SetThreadPriority(this, 0);
    }
}
}
}   // namespace ns_BSTextureStreamer_Manager_ctor

// @f4 0x141cb3630
namespace ns_BSTextureStreamer_TextureRequest_dtor {


class NiTexture : public NiRefObject {
};


namespace BSGraphics { struct TextureHeader {}; }
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {};

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
        T* pEntry;
    };
}

namespace BSTextureStreamer {
    struct NativeDescHeader {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
        BSFixedString Name;
    };

    class TextureRequest {
    public:
        // src: PC_PDB_2019 0x141cb3630
        ~TextureRequest();

        NativeDescHeader Desc;
        uint32_t uiUncompressedSizesA[4];
        uint64_t uiParentAndBlack;
        TextureRequest* pLeft;
        TextureRequest* pRight;
        TextureRequest** ppRoot;
        TextureRequest* pNext;
        TextureRequest* pAuxBatchLink;
        BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handle;
        NiPointer<NiTexture> spTexture;
        BSFixedString Name;
    };

    TextureRequest::~TextureRequest() {
    }
}
}   // namespace ns_BSTextureStreamer_TextureRequest_dtor

// @f4 0x141cb4540  bssystem/BSTBTreeFile.h:1894
namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSTextureStreamer {
// src: PC_PDB_2019 0x141cb4540
// Template shapes from verified donors 141b780c0 (PGFSEDL/PageBasics) and
// 141ceae10 (PageBasics helpers); body reconstructed from the 0x141cb4540 listing.

namespace BSResource {
struct FileID {
private:
    unsigned uiFile;
    unsigned uiExt;

public:
    unsigned long long QFileAndExt() const
    {
        return (static_cast<unsigned long long>(uiExt) << 32) | uiFile;
    }
    const FileID& operator=(const FileID& arOther)
    {
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }

protected:
    void SetFileAndExt(unsigned long long value)
    {
        uiFile = static_cast<unsigned>(value);
        uiExt = static_cast<unsigned>(value >> 32);
    }
};
struct ID : FileID {
private:
    unsigned uiDir;

public:
    const ID& operator=(const ID& arOther)
    {
        uiDir = arOther.uiDir;
        SetFileAndExt(arOther.QFileAndExt());
        return *this;
    }
};
} // namespace BSResource

namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned long long ui64;
        struct {
            unsigned short uiHeight;
            unsigned short uiWidth;
            unsigned char uiMipCount;
            unsigned char uiFormat;
            unsigned char uiFlags;
            unsigned char uiTilemode;
        };
    };
};
} // namespace BSGraphics

namespace BSTextureStreamer {

struct ChunkDesc {
    unsigned long long uiDataFileOffset;
    unsigned int uiSize;
    unsigned int uiUncompressedSize;
    unsigned short usMipFirst;
    unsigned short usMipLast;
    unsigned int uiPadding;
};

struct TextureDescHeader {
    BSResource::ID ID;
    unsigned char ucDataFileIndex;
    unsigned char ucChunkCount;
    unsigned short usChunkOffset;
};

template<class T>
struct NativeDesc : public TextureDescHeader {
    NativeDesc(const NativeDesc& arOther);
    const BSResource::ID& QKey() const { return ID; }

    T Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
};

} // namespace BSTextureStreamer

namespace BSBTreeFile {
template<class Key, int PageSize>
struct PageBasics {
    struct InteriorNode {
        enum { keyCapacity = (PageSize - sizeof(unsigned) - sizeof(uint64_t)) / (sizeof(Key) + sizeof(uint64_t)) };
        Key KeyA[keyCapacity];
        uint64_t uiPageIndexA[keyCapacity + 1];
    };

    static unsigned* QFlagsAddr(void* apPage)
    {
        return static_cast<unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }

    static const unsigned* QFlagsAddr(const void* apPage)
    {
        return static_cast<const unsigned*>(apPage) + PageSize / sizeof(unsigned) - 1;
    }
};

template<class Entry, class Key, int PageSize>
struct PGFSEDL : PageBasics<Key, PageSize> {
    enum {
        eMaxEntries = ((PageSize - sizeof(unsigned)) / sizeof(Entry)) & ~1u
    };

    struct LeafNode {
        Entry EntryA[eMaxEntries];
    };

    static unsigned QActiveCount(const LeafNode* apNode)
    {
        return *PageBasics<Key, PageSize>::QFlagsAddr(apNode) & 0x7fffffffu;
    }

    static void SetActiveCount(LeafNode* apNode, unsigned auiCount)
    {
        *PageBasics<Key, PageSize>::QFlagsAddr(apNode) = auiCount | 0x80000000u;
    }

private:
    static void MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                           LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount);

public:
    static void MoveRight(LeafNode* apNode, unsigned auiStart, unsigned auiDest, unsigned auiCount)
    {
        const unsigned uiDelta = auiDest - auiStart;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void MoveLeft(LeafNode* apNode, unsigned auiDest, unsigned auiStart, unsigned auiCount)
    {
        const unsigned uiDelta = auiStart - auiDest;
        if (uiDelta && auiCount) {
            unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(&apNode->EntryA[auiDest], uiBytes, &apNode->EntryA[auiStart], uiBytes);
        }
    }

    static void ShiftRight(LeafNode* apNode, unsigned auiStart, unsigned auiEnd)
    {
        const unsigned uiCount = auiEnd - auiStart;
        if (uiCount) {
            unsigned uiBytes = uiCount * static_cast<unsigned>(sizeof(Entry));
            memmove_s(apNode->EntryA + auiStart + 1, uiBytes, apNode->EntryA + auiStart, uiBytes);
        }
    }

    static bool BalancedInsert(LeafNode* __restrict apLeaf1, LeafNode* __restrict apLeaf2, LeafNode* __restrict apLeaf3, const Entry& arEntry, unsigned auiPos, typename PageBasics<Key, PageSize>::InteriorNode* __restrict apInteriorNode, unsigned auiInteriorPos, unsigned& arFlag);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureEntry;
typedef PGFSEDL<TextureEntry, BSResource::ID, 4096> TexturePolicy;

// src: PC_PDB_2019, PGFSEDL sibling 0x141c88ce0; destination first.
// @f4-second-body 0x141cb8040
template<> void TexturePolicy::MoveToNode(LeafNode* __restrict apDest, unsigned auiDestPos,
                                          LeafNode* __restrict apSrc, unsigned auiSourcePos, unsigned auiCount)
{
    if (auiCount) {
        unsigned uiBytes = auiCount * static_cast<unsigned>(sizeof(TextureEntry));
        memcpy_s(&apDest->EntryA[auiDestPos], uiBytes, &apSrc->EntryA[auiSourcePos], uiBytes);
    }
}

template<> bool TexturePolicy::BalancedInsert(LeafNode* __restrict apLeft, LeafNode* __restrict apRight, LeafNode* __restrict apNode, const TextureEntry& arEntry, unsigned auiPos, InteriorNode* __restrict apParent, unsigned auiParentPos, unsigned& aruiDirtyFlags)
{
    const unsigned uiLeftCount = apLeft ? QActiveCount(apLeft) : eMaxEntries;
    const unsigned uiRightCount = apRight ? QActiveCount(apRight) : eMaxEntries;
    bool bResult = false;

    if (uiRightCount < eMaxEntries)
    {
        const unsigned uiNewCount = (uiRightCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        MoveRight(apRight, 0, uiMove, uiRightCount);
        if (auiPos <= uiNewCount)
        {
            MoveToNode(apRight, 0, apNode, uiNewCount, uiMove);
            ShiftRight(apNode, auiPos, uiNewCount);
            new (&apNode->EntryA[auiPos]) TextureEntry(arEntry);
        }
        else
        {
            const unsigned uiRightPos = auiPos - uiNewCount;
            MoveToNode(apRight, 0, apNode, uiNewCount + 1, uiRightPos - 1);
            new (&apRight->EntryA[uiRightPos - 1]) TextureEntry(arEntry);
            MoveToNode(apRight, uiRightPos, apNode, auiPos, eMaxEntries - auiPos);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apRight, uiMove + uiRightCount);
        apParent->KeyA[auiParentPos] = apNode->EntryA[uiNewCount].QKey();
        aruiDirtyFlags = 2;
        bResult = true;
    }
    else if (uiLeftCount < uiRightCount)
    {
        const unsigned uiNewCount = (uiLeftCount + eMaxEntries) / 2;
        const unsigned uiMove = eMaxEntries - uiNewCount;
        if (uiMove <= auiPos)
        {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, uiMove);
            const unsigned uiLeftKeep = auiPos - uiMove;
            MoveLeft(apNode, 0, uiMove, uiLeftKeep);
            new (apNode->EntryA + auiPos - uiMove) TextureEntry(arEntry);
            MoveLeft(apNode, uiLeftKeep + 1, auiPos, eMaxEntries - auiPos);
        }
        else
        {
            MoveToNode(apLeft, uiLeftCount, apNode, 0, auiPos);
            unsigned uiInsertPos = uiLeftCount + auiPos;
            unsigned uiRem = uiMove - auiPos;
            new (&apLeft->EntryA[uiInsertPos]) TextureEntry(arEntry);
            ++uiInsertPos;
            --uiRem;
            MoveToNode(apLeft, uiInsertPos, apNode, auiPos, uiRem);
            MoveLeft(apNode, 0, uiRem + auiPos, uiNewCount + 1);
        }
        SetActiveCount(apNode, uiNewCount + 1);
        SetActiveCount(apLeft, uiLeftCount + uiMove);
        apParent->KeyA[auiParentPos - 1] = apLeft->EntryA[uiLeftCount + uiMove - 1].QKey();
        aruiDirtyFlags = 1;
        bResult = true;
    }
    else
    {
        aruiDirtyFlags = 0;
    }
    return bResult;
}
} // namespace BSBTreeFile
}   // namespace ns_BSBTreeFile_PGFSEDL_BalancedInsert_BSTextureStreamer

// @f4 0x141cb6650  bsmain/BSTextureStreamer.cpp:1604
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ExistsIn {
// src: PC_PDB_2019 0x141cb6650
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSGraphics
{
    struct TextureHeader;
}

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;   // 0x00
        unsigned int unk04;    // 0x04
    };

    struct ID : FileID
    {
        unsigned int uiDir;    // 0x08
    };
}

namespace BSTextureStreamer
{
    // one streamed chunk of a texture
    struct ChunkDesc
    {
        ChunkDesc() : unk00(0), unk08(0), unk10(0) {}
        unsigned long long unk00;   // 0x00
        unsigned long long unk08;   // 0x08
        unsigned int unk10;         // 0x10
    };

    // the head of a native texture description: its ID and where the chunk array starts
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short aunk0E) : unk00(0), unk08(0), unk0C(0), unk0D(0), unk0E(aunk0E) {}
        unsigned long long unk00;   // 0x00
        unsigned int unk08;         // 0x08
        unsigned char unk0C;        // 0x0C
        unsigned char unk0D;        // 0x0D: the chunk count
        unsigned short unk0E;       // 0x0E
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        // Q14: __forceinline keeps the inlined construction (header zero, four chunk descriptions, the name) in ExistsIn
        __forceinline NativeDesc() : TextureDescHeader(0), unk10(0), chunks(), unkName() { unk0E = sizeof(ChunkDesc); }
        const NativeDesc& operator=(const NativeDesc& arRhs);

        unsigned long long unk10;    // 0x10
        ChunkDesc chunks[4];         // 0x18
        BSFixedString unkName;       // 0x78
    };

    class Pager;
}

namespace BSBTreeFile
{
    // the on-page format: EntryType values of one leaf page (T2 bytes), keyed by KeyType
    template <class T0, class T1, unsigned int T2>
    struct PGFSEDL
    {
        typedef T0 EntryType;
        typedef T1 KeyType;

        struct LeafNode
        {
            T0 unk00[(T2 - 4) / sizeof(T0)];          // 0x000: the entries, sizeof(T0) each
            unsigned char unkTail[(T2 - 4) % sizeof(T0)];   // up to the count
            unsigned int uiCount;                     // 0xFFC: bit 31 marks an interior node

            unsigned int QCount() const { return uiCount & 0x7FFFFFFF; }
        };
    };

    template <class T0, class T1, unsigned int T2>
    class BPTree
    {
    public:
        struct PageEntry
        {
            typename T1::LeafNode* pPage;   // 0x0
            unsigned long long uiPageID;    // 0x8
        };

        struct Cursor
        {
            // Q14: __forceinline keeps the loop and the zeroing inlined in ExistsIn; the two 32-byte clears stand for
            // one memset of uiPosA (a single 64-byte call is not expanded by the compiler)
            __forceinline Cursor()
            {
                PageEntry* e = PageA;
                for (int i = (int)T2 - 1; i >= 0; i--)
                {
                    e->pPage = 0;
                    e->uiPageID = 0;
                    e++;
                }
                memset(uiPosA, 0, 32);
                memset(uiPosA + 8, 0, 32);
                uiDepth = 0;
            }

            PageEntry PageA[T2];        // 0x000
            unsigned int uiPosA[T2];    // 0x100
            unsigned int uiDepth;       // 0x140
        };

        struct CursorWithEntry
        {
            // Q14: __forceinline keeps both members' construction inlined in ExistsIn
            __forceinline CursorWithEntry() : cursor(), entry() {}

            Cursor cursor;                          // 0x000
            typename T1::EntryType entry;           // 0x148
        };

        void* pPager;                          // 0x00
        typename T1::LeafNode* pRoot;          // 0x08
        unsigned long long uiRootPageID;       // 0x10
        unsigned int unk18;                    // 0x18
        unsigned int uiDepth;                  // 0x1C

        bool CursorGoto(Cursor& aCursor, const typename T1::KeyType& aKey) const;

        // the leaf page and the position the cursor rests on; false when it rests nowhere
        // Q14: an inline helper returning the position test gives the setb/test/je shape of the inlined check
        bool QCursorLeafPos(const Cursor& aCursor, const typename T1::LeafNode*& apLeaf, unsigned int& auiPos) const
        {
            if (aCursor.uiDepth != uiDepth)
                return false;
            apLeaf = aCursor.PageA[uiDepth - 1].pPage;
            auiPos = aCursor.uiPosA[uiDepth - 1];
            return auiPos < apLeaf->QCount();
        }

        bool CursorGetAt(Cursor& aCursor, typename T1::EntryType& aEntry) const
        {
            const typename T1::LeafNode* pLeaf;
            unsigned int uiPos;
            if (QCursorLeafPos(aCursor, pLeaf, uiPos))
            {
                aEntry = pLeaf->unk00[uiPos];
                return true;
            }
            return false;
        }
    };
}

namespace BSTextureIndex
{
    template <class T0, class T1>
    class Index
    {
    public:
        typedef BSBTreeFile::PGFSEDL<BSTextureStreamer::NativeDesc<T1>, BSResource::ID, 4096> Format;
        typedef BSBTreeFile::BPTree<T0, Format, 16> Tree;

        // a cursor over the tree that holds the index locked for reading while it lives
        struct CursorWithEntry : Tree::CursorWithEntry
        {
            // Q14: __forceinline keeps the construction (and with it the base class's) inlined in ExistsIn
            __forceinline CursorWithEntry(Index* aOwner)
            {
                pLock = &aOwner->lock;
                pLock->LockForRead();
                pOwner = aOwner;
            }

            ~CursorWithEntry()
            {
                // Q14: the counted loop with the depth reset inside the guard gives the game's loop shape
                if (cursor.uiDepth)
                {
                    unsigned int i = cursor.uiDepth - 1;
                    do
                    {
                        cursor.PageA[i].uiPageID = 0;
                        cursor.uiPosA[i] = 0;
                    } while (i-- > 0);
                    cursor.uiDepth = 0;
                }
                if (pLock)
                    pLock->UnlockRead();
            }

            BSReadWriteLock* pLock;             // 0x1C8
            Index* pOwner;                      // 0x1D0
        };

        unsigned char unk0000[0xC38];           // 0x000: the file index table
        Tree tree;                              // 0xC38
        BSReadWriteLock lock;                   // 0xC58
    };
}

namespace BSTextureStreamer
{
    class Manager
    {
    public:
        unsigned char unk0000[0x80];            // 0x0000: BSThread, the event sinks and the singleton base
        unsigned char unk0080[0x98480 - 0x80];  // 0x0080: RequestQueue
        unsigned char unk98480[0x98D80 - 0x98480];   // 0x98480: EscalateQueue
        void* pThreadZStream;                   // 0x98D80
        void* pThreadShadowBuffer;              // 0x98D88
        void* pRootRequest;                     // 0x98D90
        void* pLowestRequest;                   // 0x98D98
        void* HasWork;                          // 0x98DA0
        void* AnyTextureComplete;               // 0x98DA8
        BSReadWriteLock StreamArrayLock;        // 0x98DB0
        void* Pg;                               // 0x98DB8
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;   // 0x98DC0
        unsigned char unk99A20[0x99A50 - 0x99A20];   // 0x99A20: LooseTexturesToRemove
        bool bRun;                              // 0x99A50
        volatile bool bThreadActive;            // 0x99A51

        bool ExistsIn(BSResource::ID const& arID);
    };

    // the reader locks the texture index, walks to the ID and copies the entry it rests on
    bool Manager::ExistsIn(BSResource::ID const& arID)
    {
        typedef BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> TextureIndex;
        TextureIndex::CursorWithEntry rdr(&Tr);
        bool result = Tr.tree.CursorGoto(rdr.cursor, arID) && Tr.tree.CursorGetAt(rdr.cursor, rdr.entry);
        return result;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_ExistsIn
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb7410  bsmain/BSTextureStreamer.cpp:2179
namespace ns_BSTextureStreamer_Manager_HandleUpgradeLoadRequest {
namespace BSResource { class Stream; }
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class Policy> class BSTSmartPointer { public: T* ptr; };
class BSResourceNiBinaryStream {
    void* streamState[5];
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, bool, bool);
    virtual ~BSResourceNiBinaryStream();
};
struct Texture {
    char objectState[24];
    unsigned flags;
    char textureState[20];
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> resourceStream;
    void* rendererTexture;
};
struct Renderer;
extern Renderer BSGraphics_gRenderer;
void BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(Renderer*, void*, BSResourceNiBinaryStream*);

namespace BSTextureStreamer {
struct TextureRequest {
    char descriptor[128];
    unsigned uncompressedSizes[4];
    unsigned long long parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* batchLink;
    void* handle;
    Texture* texture;
    const char* name;
    unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, requestID, totalLoadSize;
};
struct TextureModifyBatch { void* owner; TextureRequest* head; TextureRequest** tail; };
struct LocalHeap { void* Allocate(unsigned); };
struct Manager {
    char threadState[128];
    char requestQueue[623744 - 128];
    char escalateQueue[626048 - 623744];
    void* threadStream;
    void* threadBuffer;
    TextureRequest* root;
    TextureRequest* lowest;
    void ReleaseRequest(TextureRequest*&);
    void StartStreamingChunks(TextureRequest*);
    void Unlink(TextureRequest*);
    void HandleUpgradeLoadRequest(TextureModifyBatch&, LocalHeap&, TextureRequest*);
};
}
using namespace BSTextureStreamer;
TextureRequest* BSTIntrusiveRBTree_Iterate_BSTextureStreamer(TextureRequest*);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer(TextureRequest*);

inline void Manager::Unlink(TextureRequest* request) {
    if (request == lowest)
        lowest = BSTIntrusiveRBTree_Iterate_BSTextureStreamer(request);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer(request);
}

// src: PC_PDB_2019 0x141cb7410
void Manager::HandleUpgradeLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq) {
    TextureRequest* request = apReq;
    Texture* texture = request->texture;
    if (texture->resourceStream.ptr) {
        BSResourceNiBinaryStream stream(apReq->texture->resourceStream, true, false);
        BSGraphics_Renderer_LoadUpgradeTextureDataFromStream(&BSGraphics_gRenderer, texture->rendererTexture, &stream);
        Unlink(request);
        texture->flags &= ~16u;
        ReleaseRequest(apReq);
    } else {
        request->inputBuffer = arHeap.Allocate(request->totalLoadSize);
        if (request->inputBuffer) {
            StartStreamingChunks(request);
            Unlink(request);
            *arWaitQueue.tail = request;
            arWaitQueue.tail = &request->next;
            *arWaitQueue.tail = 0;
        }
    }
}
}   // namespace ns_BSTextureStreamer_Manager_HandleUpgradeLoadRequest

// @f4 0x141cb79b0  bssystem/BSTBTreeFile.h:1857
namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSTextureStreamer {
namespace BSResource {
struct FileID {
    uint32_t uiFile, uiExt;
    uint64_t GetFileID() const { return (uint64_t(uiExt) << 32) | uiFile; }
    void SetFileID(uint64_t value) { uiFile = uint32_t(value); uiExt = uint32_t(value >> 32); }
};
struct ID : FileID {
    uint32_t uiDir;
    void Set(const ID& id) { uiDir = id.uiDir; SetFileID(id.GetFileID()); }
};
}

namespace BSGraphics { struct TextureHeader { uint16_t height, width; uint8_t mipCount, format, flags, tileMode; }; }
namespace BSTextureStreamer {
struct TextureDescHeader { BSResource::ID id; uint32_t flags; };
struct ChunkDesc { uint64_t offset; uint32_t packedSize, unpackedSize; uint16_t startMip, endMip; uint32_t alignment; };
template<class H> struct NativeDesc : TextureDescHeader {
    H Info;
    ChunkDesc ChunkA[4];
    BSFixedString StreamName;
    NativeDesc(const NativeDesc&);
};
}

namespace BSBTreeFile {
template<class Entry, class Key, unsigned PageBytes>
struct PGFSEDL {
    enum { Half = (PageBytes - sizeof(uint32_t)) / sizeof(Entry) / 2 };
    struct LeafNode {
        Entry EntryA[2 * Half];
        void SetCount(unsigned count) {
            reinterpret_cast<uint32_t*>(this)[PageBytes / sizeof(uint32_t) - 1] = 0x80000000u | count;
        }
    };
    static void CopyEntries(Entry* dest, const Entry* src, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memcpy_s(dest, bytes, src, bytes);
        }
    }
    static void ShiftEntries(Entry* first, unsigned count) {
        if (count) {
            unsigned bytes = count * unsigned(sizeof(Entry));
            memmove_s(first + 1, bytes, first, bytes);
        }
    }
    static void InsertSplit(LeafNode* __restrict dest, LeafNode* __restrict src, const Entry& entry, unsigned pos, Key& split);
};

typedef BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> TextureDesc;
// src: PC_PDB_2019 0x141cb79b0
template<>
void PGFSEDL<TextureDesc, BSResource::ID, 4096>::InsertSplit(LeafNode* __restrict apDest, LeafNode* __restrict apSrc, const TextureDesc& arEntry, unsigned auiPos, BSResource::ID& arKeySplit)
{
    if (auiPos < Half) {
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, Half);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            TextureDesc* first = apSrc->EntryA + auiPos;
            memmove_s(first + 1, bytes, first, bytes);
        }
        new (apSrc->EntryA + auiPos) TextureDesc(arEntry);
        apSrc->SetCount(Half + 1);
        apDest->SetCount(Half);
        arKeySplit.Set(apSrc->EntryA[Half].id);
    } else {
        auiPos -= Half;
        CopyEntries(apDest->EntryA, apSrc->EntryA + Half, auiPos);
        new (apDest->EntryA + auiPos) TextureDesc(arEntry);
        const unsigned count = Half - auiPos;
        if (count) {
            size_t bytes = count * unsigned(sizeof(TextureDesc));
            const TextureDesc* first = apSrc->EntryA + (auiPos + Half);
            memcpy_s(apDest->EntryA + (auiPos + 1), bytes, first, bytes);
        }
        apSrc->SetCount(Half);
        apDest->SetCount(Half + 1);
        arKeySplit.Set(apSrc->EntryA[Half - 1].id);
    }
}
}
}   // namespace ns_BSBTreeFile_PGFSEDL_InsertSplit_BSTextureStreamer

// @f4 0x141cb7c50  bsmain/BSTextureStreamer.cpp:1621
namespace ns_BSTextureStreamer_Manager_LoadChunks_NiTexture {
class BSEventFlag;
class NiTexture;
namespace BSSystemFileStreamer
{
BSEventFlag *GetThreadEventFlag();
}
namespace BSGraphics
{
struct TextureHeader;
}
extern __declspec(thread) unsigned etMemContextS;

namespace BSResource
{
struct FileID
{
    unsigned uiFile;
    unsigned uiExt;
};
struct ID : FileID
{
    unsigned uiDir;
};

enum ErrorCode
{
    kNone,
    kNotFound,
    kInvalidPath,
    kFileError
};

class StreamBase
{
  public:
    virtual ~StreamBase();
    unsigned uiTotalSize;
    unsigned uiFlags;

    __forceinline unsigned changeRef(int amount)
    {
        unsigned prev, next, value = uiFlags;
        do
        {
            prev = value;
            next = prev + amount;
            value = _InterlockedCompareExchange(reinterpret_cast<long *>(&uiFlags), next, prev);
        } while (value != prev);
        return next >> 12;
    }
};
class Stream : public StreamBase
{
};

struct StreamPtr
{
    Stream *pPtr;
    StreamPtr() : pPtr(0)
    {
    }
    ~StreamPtr()
    {
        Stream *ptr = pPtr;
        if (ptr && !ptr->changeRef(-4096))
            delete ptr;
    }
    __forceinline StreamPtr &operator=(const StreamPtr &rhs)
    {
        Stream *old = pPtr;
        if (rhs.pPtr != pPtr)
        {
            pPtr = rhs.pPtr;
            if (pPtr)
                pPtr->changeRef(4096);
            if (old && !old->changeRef(-4096))
                delete old;
        }
        return *this;
    }
    __forceinline StreamPtr &operator=(Stream *other)
    {
        Stream *previous = pPtr;
        if (other != previous)
        {
            if (other)
                other->changeRef(4096);
            pPtr = other;
            if (previous && !previous->changeRef(-4096))
                delete previous;
        }
        return *this;
    }
};
}

namespace BSTextureIndex
{
template <class Pager, class Header> struct Index
{
    uint64_t NameTable[4];
    BSTArray<BSResource::StreamPtr, BSTArrayHeapAllocator> DataFileA;
    __forceinline bool GetDataFile(unsigned index, BSResource::StreamPtr &out) const
    {
        bool found = index < DataFileA.size;
        if (found)
            out = static_cast<BSResource::StreamPtr *>(DataFileA.data)[index];
        return found;
    }
};
}

namespace BSBTreeFile
{
class MemoryPager
{
    unsigned uiPageSize;
};
}

namespace BSTextureStreamer
{
class Pager : public BSBTreeFile::MemoryPager
{
};

struct Context
{
    unsigned previous;
    Context() : previous(etMemContextS)
    {
        etMemContextS = 42;
    }
    ~Context()
    {
        etMemContextS = previous;
    }
};
struct ReadGuard
{
    BSReadWriteLock *lock;
    ReadGuard(BSReadWriteLock *p) : lock(p)
    {
        lock->LockForRead();
    }
    ~ReadGuard()
    {
        if (lock)
            lock->UnlockRead();
    }
};
struct ChunkDesc;
struct PreloadState;
struct TextureDescHeader
{
    BSResource::ID ID;
    unsigned char ucDataFileIndex, ucChunkCount;
    unsigned short usChunkOffset;
};
template <class T> struct NativeDesc : TextureDescHeader
{
    const ChunkDesc *GetChunks() const
    {
        return reinterpret_cast<const ChunkDesc *>(reinterpret_cast<const char *>(this) + usChunkOffset);
    }
};
struct ReadState
{
    void *pBuffers[2];
    BSResource::StreamPtr spStream;
    char *pCurrentOut;
    uint64_t uiPos;
    volatile unsigned uiTags[2];
    unsigned uiTagVals[2], uiBufferSize, uiRemainFetch, uiRemainIn, uiUncompSize;
    unsigned uiWhichFetch, uiWhichWait, uiToFetch, uiChunkRemain, uiChunkToFetch, uiFetchingChunk, uiPriority;
};

class StreamDetailI
{
  public:
    virtual ~StreamDetailI();
    virtual void SetAllocators(void *(*)(void *, unsigned, unsigned), void (*)(void *, void *));
    virtual void SetTotalOut(unsigned);
    virtual void SetAvailableOut(unsigned);
    virtual void SetAvailableOut(void *, unsigned);
    virtual bool InputAvailable();
    virtual bool OutputAvailable();
    virtual bool InitStream();
    virtual void Uninitialize();
    bool isSoftware;
    StreamDetailI() : isSoftware(true)
    {
    }
};
class zlibStreamDetail : public StreamDetailI
{
    uint64_t zlibStream[11];
};
struct Stream
{
    StreamDetailI *pStreamDetail;
    const ChunkDesc *pChunkA;
    const unsigned *puiUncompressedSizesA;
    PreloadState *pPreload;
    ReadState *pRead;
    BSEventFlag *pEventFlag;
    void *pShadowBuffer;
    struct ShadowState
    {
        unsigned uiShadowBufferSize, uiShadowAvail;
    } shadow;
    struct ChunkState
    {
        unsigned uiChunkCount, uiCurrentChunk;
    } chunks;
    unsigned uiCurrentMip, uiFirstAvailChunk, uiLastAvailChunk;

    Stream(BSEventFlag *flag)
        : pStreamDetail(0), pChunkA(0), puiUncompressedSizesA(0), pPreload(0), pRead(0), pEventFlag(flag),
          pShadowBuffer(0)
    {
        // Q14: The shadow and chunk counters each start as a single zeroed pair.
        const uint64_t empty = 0;
        memcpy(&shadow, &empty, sizeof(shadow));
        memcpy(&chunks, &empty, sizeof(chunks));
        uiCurrentMip = 0;
        uiFirstAvailChunk = 0;
        uiLastAvailChunk = 0;
    }
};

struct TextureLoader
{
    struct Methods
    {
        void *preceding[28];
        bool (*ReadTexture)(TextureLoader *, NiTexture *, Stream &);
        void *upgrade;
        bool (*ReadArraySlice)(TextureLoader *, NiTexture *, Stream &, unsigned);
    } *methods;
};
extern TextureLoader *IRendererResourceManager_pInstance;

class Manager
{
    char threadAndQueues[626096];
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;

  public:
    static void *zscrapAllocate(void *, unsigned, unsigned);
    static void zscrapDeallocate(void *, void *);
    BSResource::ErrorCode LoadChunks(NiTexture *, const NativeDesc<BSGraphics::TextureHeader> &,
                                     const unsigned *, unsigned, unsigned, unsigned, unsigned, bool,
                                     unsigned);
};

// src: PC_PDB_2019 0x141cb7c50
BSResource::ErrorCode Manager::LoadChunks(NiTexture *apTexure,
                                          const NativeDesc<BSGraphics::TextureHeader> &arDesc,
                                          const unsigned *apuiUncompressedSizesA, unsigned auiChunkCount,
                                          unsigned auiDataFileIndex, unsigned auiFirstChunk,
                                          unsigned auiLastChunk, bool abArray, unsigned auiSlice)
{
    BSResource::ErrorCode result;
    if (auiChunkCount)
    {
        BSResource::StreamPtr file;
        ReadGuard guard(&StreamArrayLock);
        if (Tr.GetDataFile(auiDataFileIndex, file))
        {
            ReadState rdst;
            Stream stream(BSSystemFileStreamer::GetThreadEventFlag());
            const unsigned bufferSize = 65536;
            MemoryManager::AutoScrapBuffer buffer(4 * bufferSize + sizeof(zlibStreamDetail), 8);
            char *data = static_cast<char *>(buffer.pPtr);
            StreamDetailI *detail = new (data + 4 * bufferSize) zlibStreamDetail;
            stream.pStreamDetail = detail;
            stream.pStreamDetail->SetAllocators(zscrapAllocate, zscrapDeallocate);
            if (stream.pStreamDetail->InitStream())
            {
                stream.pStreamDetail->SetTotalOut(0);
                stream.pChunkA = arDesc.GetChunks();
                stream.puiUncompressedSizesA = apuiUncompressedSizesA;
                stream.pPreload = 0;
                stream.pRead = &rdst;
                stream.pShadowBuffer = static_cast<char *>(buffer.pPtr) + 2 * bufferSize;
                stream.shadow.uiShadowBufferSize = 2 * bufferSize;
                stream.shadow.uiShadowAvail = 0;
                stream.chunks.uiChunkCount = auiChunkCount;
                stream.uiFirstAvailChunk = auiFirstChunk;
                stream.uiLastAvailChunk = auiLastChunk;
                rdst.pBuffers[0] = buffer.pPtr;
                rdst.pBuffers[1] = static_cast<char *>(buffer.pPtr) + bufferSize;
                rdst.spStream = file.pPtr;
                rdst.uiBufferSize = bufferSize;
                rdst.uiPriority = 0;
                Context context;
                TextureLoader *loader = IRendererResourceManager_pInstance;
                bool success = abArray ? loader->methods->ReadArraySlice(loader, apTexure, stream, auiSlice)
                                       : loader->methods->ReadTexture(loader, apTexure, stream);
                result = success ? BSResource::kNone : BSResource::kFileError;
                stream.pStreamDetail->Uninitialize();
            }
            else
            {
                result = BSResource::kFileError;
            }
            detail->~StreamDetailI();
        }
        else
        {
            result = BSResource::kNotFound;
        }
    }
    else
    {
        result = BSResource::kNone;
    }
    return result;
}
}
}   // namespace ns_BSTextureStreamer_Manager_LoadChunks_NiTexture

// @f4 0x141cb85a0  bsmain/BSTextureStreamer.cpp:1513
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ProcessEvent_RegisteredEvent {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

enum BSEventNotifyControl { kContinue };
namespace BSResource {
class Stream;
}
template <class T, template <class> class Policy> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    BSResource::Stream *pPtr;
};
typedef BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> StreamPtr;

// The registration callback receives the sink subobject at offset 88.
template <class T> class ArchiveEventSink : public BSTEventSink<T> {
  public:
    virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
namespace BSResource {
enum ErrorCode { kNone };
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
    unsigned __int64 fileID() const { return (static_cast<unsigned __int64>(ext) << 32) | file; }
    bool operator==(const ID &rhs) const { return (dir == rhs.dir) & (fileID() == rhs.fileID()); }
    bool operator<(const ID &rhs) const {
        return (dir < rhs.dir) | ((dir == rhs.dir) & (fileID() < rhs.fileID()));
    }
};
class NameFoundEvent;
namespace Archive2 {
class DataReader {
  public:
    StreamPtr stream;
    void *dataLoader;
    void *stringLoader;
    unsigned totalFiles;
    ErrorCode GetData(void *, size_t) const;
    const char *QCurrentString() const;
    ErrorCode NextString() const;
    ErrorCode Reset() const;
};
class RegisteredEvent {
  public:
    enum { kDX10 = 0x30315844 };
    DataReader reader;
    ID nameID;
    const char *nameText;
    unsigned contentsFormat, fileCount;
};
struct ClearRegistryEvent;
} // namespace Archive2
} // namespace BSResource
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T &m) { m.LockForWrite(); }
    static void Unlock(T &m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
// Interior and leaf pages share the count and leaf flag in the final word.
struct Page {
    enum {
        maxKeys =
            (4096 - sizeof(unsigned) - sizeof(unsigned __int64)) / (sizeof(ID) + sizeof(unsigned __int64))
    };
    ID keys[maxKeys];
    unsigned __int64 children[maxKeys + 1];
    unsigned pageData, count;
    Page *branch() { return count & 0x80000000u ? 0 : this; }
    __forceinline unsigned search(const ID &key) const {
        unsigned lo = 0, hi = count;
        while (lo < hi) {
            unsigned mid = lo + hi;
            mid >>= 1;
            const ID &entry = keys[mid];
            if (key == entry) {
                hi = mid;
                break;
            }
            if (key < entry)
                hi = mid;
            else
                lo = mid + 1;
        }
        return hi;
    }
};
static_assert(sizeof(Page) == 4096, "Texture index page size");
struct PageRef {
    Page *page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
// Leaf search takes the same page pointer the cursor used for the leaf test.
extern bool BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(const Page *, const ID &, unsigned &);
struct Tree {
    void *pager;
    Page *root;
    unsigned __int64 rootIndex;
    unsigned count, height;
};
// CursorInsertAt receives the tree first, then the cursor and both descriptors by reference.
extern bool BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(Tree *, Cursor &, const TextureDesc &, TextureDesc &, bool);
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    Tree tree;
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex &files;
    __forceinline Writer(TextureIndex &ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};
// GetDataFileIndex and AddDataFile both receive the index as their first argument.
extern unsigned BSTextureIndex_Index_GetDataFileIndex(TextureIndex *, const ID &);
extern void BSTextureIndex_Index_AddDataFile(TextureIndex *, const StreamPtr &, const ID &, unsigned);
class Manager : public BSThread,
                public BSTEventSink<BSResource::NameFoundEvent>,
                public ArchiveEventSink<BSResource::Archive2::RegisteredEvent>,
                public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
                public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer> {
    unsigned __int64 queuesAndThreadState[(626096 - 112) / sizeof(unsigned __int64)];
    BSReadWriteLock StreamArrayLock;
    void *Pg;
    TextureIndex Tr;

  public:
    virtual BSEventNotifyControl ProcessEvent(const BSResource::Archive2::RegisteredEvent &,
                                              BSTEventSource<BSResource::Archive2::RegisteredEvent> *);
};
} // namespace BSTextureStreamer
using namespace BSTextureStreamer;
using BSResource::Archive2::RegisteredEvent;
// src: PC_PDB_2019 0x141cb85a0
BSEventNotifyControl Manager::ProcessEvent(const RegisteredEvent &arEvt, BSTEventSource<RegisteredEvent> *) {
    if (arEvt.contentsFormat == RegisteredEvent::kDX10 && arEvt.fileCount) {
        MemoryContext context(42);
        TextureIndex &index = Tr;
        Writer wrtr(index);
        TextureDesc e;
        WriteLock streams(StreamArrayLock);
        BSResource::ErrorCode error = BSResource::kNone;
        unsigned file = BSTextureIndex_Index_GetDataFileIndex(&index, arEvt.nameID);
        for (unsigned i = 0; i < arEvt.fileCount; ++i) {
            if (error)
                break;
            error = arEvt.reader.GetData(&e, e.chunkOffset);
            if (error)
                continue;
            error = arEvt.reader.GetData(e.chunks, e.chunkCount * sizeof(Chunk));
            if (error)
                continue;
            e.dataFileIndex = static_cast<unsigned char>(file);
            if (const char *name = arEvt.reader.QCurrentString()) {
                e.name << name;
                error = arEvt.reader.NextString();
            }

            Tree &tr = index.tree;
            const ID &key = e.id;
            bool found = false;
            if (wrtr.cursor.levels[0].page != tr.root) {
                wrtr.cursor.levels[0].page = tr.root;
                wrtr.cursor.levels[0].handle = tr.rootIndex;
            }

            unsigned depth = 0;
            do {
                Page *page = wrtr.cursor.levels[depth].page;
                Page *branch = page->branch();
                if (branch) {
                    unsigned pos = branch->search(key);
                    wrtr.cursor.positions[depth++] = pos;
                    if (wrtr.cursor.levels[depth].handle != branch->children[pos]) {
                        wrtr.cursor.levels[depth].page = reinterpret_cast<Page *>(branch->children[pos]);
                        wrtr.cursor.levels[depth].handle = branch->children[pos];
                    }
                } else {
                    found = BSBTreeFile_PGFSEDL_Search_BSTextureStreamer(page, key, wrtr.cursor.positions[depth++]);
                }
            } while (depth < tr.height);
            wrtr.cursor.depth = depth;

            BSBTreeFile_BPTree_CursorInsertAt_BSTextureStreamer(&tr, wrtr.cursor, e, wrtr.previous, found);
        }
        if (!error)
            BSTextureIndex_Index_AddDataFile(&index, arEvt.reader.stream, arEvt.nameID, static_cast<unsigned char>(file));
        arEvt.reader.Reset();
    }
    return kContinue;
}
}   // namespace ns_BSTextureStreamer_Manager_ProcessEvent_RegisteredEvent
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb8ce0  bsmain/BSTextureStreamer.cpp:1570
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_Refresh {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

namespace BSResource {
struct ID {
    unsigned file, ext, dir;
    ID() : file(0), ext(0), dir(0) {}
};
} // namespace BSResource
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned value) : previous(etMemContextS) { etMemContextS = value; }
    ~MemoryContext() { etMemContextS = previous; }
};
template <class T> struct WritePolicy {
    static void Lock(T& m) { m.LockForWrite(); }
    static void Unlock(T& m) { m.UnlockWrite(); }
};
typedef BSAutoLock<BSReadWriteLock, WritePolicy> WriteLock;
namespace BSTextureStreamer {
using BSResource::ID;
struct Chunk {
    unsigned __int64 offset;
    unsigned packedSize, size;
    unsigned short first, last;
    unsigned align;
    Chunk() : offset(0), packedSize(0), size(0), first(0), last(0) {}
};
struct TextureEntryHeader {
    ID id;
    unsigned char dataFileIndex, chunkCount;
    unsigned short chunkOffset;
    TextureEntryHeader() : id(), dataFileIndex(0), chunkCount(0), chunkOffset(0) {}
};
struct TextureDesc : TextureEntryHeader {
    unsigned __int64 header;
    Chunk chunks[4];
    BSFixedString name;
    __forceinline TextureDesc() : TextureEntryHeader(), header(0) {
        chunkOffset = sizeof(TextureEntryHeader) + sizeof(header);
    }
};
struct Page;
struct PageRef {
    Page* page;
    unsigned __int64 handle;
    PageRef() : page(0), handle(0) {}
};
struct Cursor {
    PageRef levels[16];
    unsigned positions[16];
    unsigned depth;
    __forceinline Cursor() {
        const unsigned half = 8;
        memset(positions, 0, half * sizeof(unsigned));
        memset(positions + half, 0, half * sizeof(unsigned));
        depth = 0;
    }
    void clear() {
        if (depth) {
            unsigned i = depth - 1;
            do {
                levels[i].handle = 0;
                positions[i] = 0;
            } while (i--);
            depth = 0;
        }
    }
};
struct TextureIndex {
    unsigned char dataFiles[0xc38];
    unsigned char tree[32];
    BSReadWriteLock writeLock;
};
struct Writer {
    Cursor cursor;
    TextureDesc previous;
    WriteLock lock;
    TextureIndex& files;
    __forceinline Writer(TextureIndex& ix) : lock(ix.writeLock), files(ix) {}
    ~Writer() { cursor.clear(); }
};

struct RemovalEntry {
    ID key;
    RemovalEntry* next;
};
// The folded cleanup call receives the occupied entry in both argument positions.
extern void BSTScatterTableKernel_NoOpFunctor_BSResource_ID(RemovalEntry* entry, RemovalEntry* value);

struct RemovalTable {
    unsigned hashPolicy;
    unsigned capacity;
    uint64_t availability; // The free count and last free index reset together.
    RemovalEntry* sentinel;
    void* allocator;
    RemovalEntry* entries;

    __forceinline void Clear() {
        if (entries) {
            RemovalEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_BSResource_ID(entry, entry);
                    entry->next = 0;
                }
            }
            RemovalEntry* buffer = entries;
            MemoryManager::Instance().Deallocate(buffer, false);
            entries = 0;
        }
        capacity = 0;
        availability = 0;
    }
};
struct LooseTextureSet {
    void* policy;
    RemovalTable table;
};
class Pager;
class Manager {
    unsigned char queuesAndThreadState[626096];
    BSReadWriteLock StreamArrayLock;
    Pager* Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;

  public:
    void Refresh();
};

struct RefreshVisitor {
    Manager* manager;
    TextureDesc& scratch;
    Writer& writer;
};
struct RefreshShim {
    const RefreshVisitor& visitor;
};
// The traversal receives the scatter table and a reference to the visitor adapter.
extern void BSTScatterTableBase_ForEachImpl_BSResource(const RemovalTable* table, const RefreshShim& visitor);

// src: PC_PDB_2019 0x141cb8ce0
void Manager::Refresh() {
    Writer wrtr(Tr);
    WriteLock streams(StreamArrayLock);
    MemoryContext context(42);
    TextureDesc escratch;
    RefreshVisitor visit = {this, escratch, wrtr};
    RefreshShim shim = {visit};
    BSTScatterTableBase_ForEachImpl_BSResource(&LooseTexturesToRemove.table, shim);
    LooseTexturesToRemove.table.Clear();
}
} // namespace BSTextureStreamer
}   // namespace ns_BSTextureStreamer_Manager_Refresh
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141cb99e0  bsmain/BSTextureStreamer.cpp:1745
namespace ns_BSTextureStreamer_Manager_RequestPrefetch_NativeDesc {
// src: PC_PDB_2019 (BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>; the policy's Acquire and
// Release go through the stream's own reference count)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { apPtr->IncRef(); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        if (arOther.pPtr != pOld)
        {
            pPtr = arOther.pPtr;
            if (pPtr)
                RefManager<T>::Acquire(pPtr);
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSResource
{
    enum ErrorCode
    {
        RE_NONE = 0,
        RE_UNSUPPORTED = 8  // src: reasoned name (the code PrefetchAt returns for a stream flagged in bit 0)
    };

    // src: PDB 1.10.155 (BSResource::ID: file, extension and directory hashes)
    struct ID
    {
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };

    struct Info;

    // src: reasoned names (the stream keeps its reference count in the upper 20 bits of its flags word, as in the
    // verified IncRef of 0x141b93840)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info& arInfo);

        void IncRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            do
            {
                uiOld = uiExpected;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOld + 0x1000, uiOld);
            } while (uiExpected != uiOld);
        }

        unsigned int DecRef()
        {
            unsigned int uiExpected = uiFlags;
            unsigned int uiOld;
            unsigned int uiNew;
            do
            {
                uiOld = uiExpected;
                uiNew = uiOld - 0x1000;
                uiExpected = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNew, uiOld);
            } while (uiExpected != uiOld);
            return uiNew & 0xFFFFF000;
        }

        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    class Stream : public StreamBase
    {
    public:
        virtual void DoClone(BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>& arspClone) const;
        virtual ErrorCode DoRead(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoReadAt(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64& aruiRead) const;
        virtual ErrorCode DoWrite(const void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& aruiWritten) const;
        virtual ErrorCode DoSeek(__int64 aiOffset, int aeWhence, unsigned __int64& aruiPos) const;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const;

        ErrorCode PrefetchAt(unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned int auiPriority) const
        {
            if (uiFlags & 1)
                return RE_UNSUPPORTED;
            return DoPrefetchAt(auiBytes, auiPos, auiPriority);
        }
    };
}

namespace BSGraphics
{
    // src: reasoned layout (8 bytes: NativeDesc<TextureHeader> puts ChunkA at +0x18; its members are not used here)
    struct TextureHeader
    {
        unsigned __int64 uiData;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (TextureDescHeader, the base of NativeDesc); PDB 1.10.155 (its member names)
    struct TextureDescHeader
    {
        BSResource::ID ID;
        unsigned char ucDataFileIndex;
        unsigned char ucChunkCount;
        unsigned short usChunkOffset;
    };

    // src: PC_PDB_2019 (ChunkDesc, 24 bytes: ChunkA is ChunkDesc[4], 96 bytes); PDB 1.10.155 (its member names)
    struct ChunkDesc
    {
        unsigned __int64 uiDataFileOffset;
        unsigned int uiSize;
        unsigned int uiUncompressedSize;
        unsigned short usMipFirst;
        unsigned short usMipLast;
        unsigned int uiPadding;
    };

    // src: PC_PDB_2019 (NativeDesc<TextureHeader>: Info +0x10, ChunkA +0x18, StreamName +0x78)
    template <class T>
    struct NativeDesc : public TextureDescHeader
    {
        T Info;
        ChunkDesc ChunkA[4];
        BSFixedString StreamName;
    };

    // src: PC_PDB_2019 (Manager::Pg at +0x98db8, 8 bytes before Tr; members not used here)
    struct Pager
    {
        void* pUnknown;
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>: the kit's allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

namespace BSTextureIndex
{
    // src: reasoned layout (only the data-file array at +0x20 is used here)
    template <class TPager, class THeader>
    class Index
    {
    public:
        char pad00[0x20];
        BSTArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > DataFileA;
    };
}

namespace BSTextureStreamer
{
    // src: PC_PDB_2019 (BSTextureStreamer::Manager: StreamArrayLock +0x98db0, Pg +0x98db8, Tr +0x98dc0; the bases and the
    // request queues before them are left as one gap)
    class Manager
    {
    public:
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);

        char pad00[0x98db0];
        BSReadWriteLock StreamArrayLock;
        Pager Pg;
        BSTextureIndex::Index<Pager, BSGraphics::TextureHeader> Tr;
    };
}

// src: PC_PDB_2019 0x141cb99e0
bool BSTextureStreamer::Manager::RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority)
{
    unsigned __int64 uiOffset = 0;
    unsigned int uiSize = 0;
    unsigned int uiChunk = 0;
    const unsigned int uiChunkCount = arDesc.ucChunkCount;
    while (arDesc.ChunkA[uiChunk].usMipLast < auiMinLOD && uiChunk < uiChunkCount)
        ++uiChunk;
    if (uiChunk < uiChunkCount)
    {
        uiOffset = arDesc.ChunkA[uiChunk].uiDataFileOffset;
        uiSize = arDesc.ChunkA[uiChunk].uiSize;
        for (++uiChunk; uiChunk < uiChunkCount; ++uiChunk)
            uiSize += arDesc.ChunkA[uiChunk].uiSize;
    }

    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(StreamArrayLock);
    // Q14: one bool tested twice (copy, then call): the game materializes the index test once (setb) and branches on it;
    // a single if block folds the bool and leaves 5 rows, and an inline out-parameter lookup helper 1 (the sum's lea order)
    bool bValid = arDesc.ucDataFileIndex < Tr.DataFileA.QSize();
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    if (bValid)
        spStream = Tr.DataFileA[arDesc.ucDataFileIndex];
    if (bValid)
        spStream->PrefetchAt(uiSize, uiOffset, auiPriority);
    return true;
}
}   // namespace ns_BSTextureStreamer_Manager_RequestPrefetch_NativeDesc

// @f4 0x141cb9b80  bsmain/BSTextureStreamer.cpp:1783
namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSResource {

namespace BSResource
{
    struct FileID
    {
        uint32_t uiFile;  // 0x0
        uint32_t uiExt;   // 0x4
    };

    struct ID : FileID
    {
        uint32_t uiDir;   // 0x8
    };
}

namespace BSGraphics
{
    struct TextureHeader
    {
        TextureHeader() : uiData(0) {}
        uint64_t uiData;  // 0x0
    };
}

namespace BSTextureStreamer
{
    struct TextureDescHeader
    {
        TextureDescHeader() { memset(this, 0, sizeof(*this)); }
        ~TextureDescHeader() {}

        uint32_t uiField0;      // 0x0
        uint32_t uiField4;      // 0x4
        uint32_t uiField8;      // 0x8
        uint8_t ucFlags;        // 0xc
        uint8_t ucChunkCount;   // 0xd
        uint16_t usChunkOffset; // 0xe
    };

    struct ChunkDesc
    {
        ChunkDesc() : uiOffset(0), uiPacked(0), uiUnpacked(0), usMipFirst(0), usMipLast(0) {}
        ~ChunkDesc() {}

        uint64_t uiOffset;    // 0x0
        uint32_t uiPacked;    // 0x8
        uint32_t uiUnpacked;  // 0xc
        uint16_t usMipFirst;  // 0x10
        uint16_t usMipLast;   // 0x12
    };

    template <class T>
    struct NativeDesc : TextureDescHeader
    {
        NativeDesc() { usChunkOffset = offsetof(NativeDesc, Chunks); }

        T Header;                 // 0x10
        ChunkDesc Chunks[4];      // 0x18
        BSFixedString StreamName; // 0x78
    };

    class Manager
    {
    public:
        bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
        bool RequestPrefetch(const NativeDesc<BSGraphics::TextureHeader>& arDesc, unsigned int auiMinLOD, unsigned int auiPriority);
        bool RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority);
    };

    // src: PC_PDB_2019 0x141cb9b80
    bool Manager::RequestPrefetch(const BSResource::ID& arID, unsigned int auiMinLOD, unsigned int auiPriority)
    {
        NativeDesc<BSGraphics::TextureHeader> desc;
        bool bResult = GetDesc(arID, desc);
        if (bResult)
            bResult = RequestPrefetch(desc, auiMinLOD, auiPriority);
        return bResult;
    }
}
}   // namespace ns_BSTextureStreamer_Manager_RequestPrefetch_BSResource

// @f4 0x141cba640  bsmain/BSTextureStreamer.cpp:2266
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSTextureStreamer_Manager_ThreadProc {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* lpAddress, size_t dwSize, unsigned long dwFreeType);
// The thread's memory context (TLS 0x9c0), set for a scope.
extern __declspec(thread) unsigned int etMemContextS;
// src: PC_PDB_2019 AutoMemContext (bscore/memorycontexttracker.h; the member, the constructor's parameters)
enum MEM_CONTEXT
{
    MEM_CONTEXT_TEXTURE_STREAMER = 42   // the value is the game's; the enumerator's name is not known
};
class AutoMemContext
{
public:
    // proven body, kept copy 0x1400078e0; the file and line parameters are unused in this build
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = memContext;
    }
    ~AutoMemContext() { Leave(); }
    // proven body, kept copy 0x140007bd0
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};
class BSEventFlag
{
public:
    void Wait(unsigned int auiTimeout) { WaitForSingleObjectEx(hEvent, auiTimeout, 0); }
    void Set() { SetEvent(hEvent); }
    void Reset() { ResetEvent(hEvent); }
    void* hEvent;
};
namespace BSGraphics
{
class Context;
class Texture;
}
class BSResourceNiBinaryStream;
namespace BSResource
{
class Stream
{
public:
    virtual ~Stream();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void Unk08();
    virtual void Unk09();
    virtual void IncRefDynamicTriShape();
    // src: PC_PDB_2019 0x141b785d0 (DoPrefetchAt: private, two 64-bit arguments and a 32-bit one). PrefetchAt stands
    // for its public caller, which the game inlines everywhere (no kept copy; its name and test are inferred).
    virtual void DoPrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority);
    void PrefetchAt(unsigned __int64 auiSize, unsigned __int64 auiOffset, unsigned int auiPriority)
    {
        if (!IsFailed())
            DoPrefetchAt(auiSize, auiOffset, auiPriority);
    }
    void IncRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        do
        {
            uiExpected = uiCurrent;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiExpected + 0x1000, uiExpected);
        } while (uiCurrent != uiExpected);
    }
    void DecRef()
    {
        unsigned int uiCurrent = uiFlags;
        unsigned int uiExpected;
        unsigned int uiNew;
        do
        {
            uiExpected = uiCurrent;
            uiNew = uiExpected - 0x1000;
            uiCurrent = _InterlockedCompareExchange((long*)&uiFlags, uiNew, uiExpected);
        } while (uiCurrent != uiExpected);
        if (!(uiNew & 0xfffff000))
            delete this;
    }
    bool IsFailed() const { return (uiFlags & 1) != 0; }
    unsigned int uiTotalSize;
    unsigned int uiFlags;
};
struct EntryBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
};
class IEntryDB
{
public:
    void FlushPostFlushNotify(unsigned int auiIndex);
};
class EntryDBBaseUtil
{
public:
    enum RequestAction
    {
        RA_NONE = 0,
        RA_CREATE = 1
    };
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
    static void PostDemandEntryAction(EntryBase* apEntry);
};
}
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};
template<class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arPtr)
    {
        if (pPtr != arPtr.pPtr)
        {
            T* pOld = pPtr;
            pPtr = arPtr.pPtr;
            if (pPtr)
                pPtr->IncRef();
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
class BSResourceNiBinaryStream
{
public:
    BSResourceNiBinaryStream(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arStream, bool abWritable, bool abBuffered);
    virtual ~BSResourceNiBinaryStream();
    uint64_t uiAbsoluteCurrentPos;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    void* pBuffer;
    uint64_t uiBufferPos;
    uint32_t uiLastError;
};
class NiTexture : public NiRefObject
{
public:
    uint64_t m_kName_pData;
    uint32_t uiFlags;
    uint32_t unk1c;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSGraphics::Texture* pRendererTexture;
};
struct TextureDBEntry : public BSResource::EntryBase
{
    NiPointer<NiTexture> spObject;
};
// The request's handle to its texture database entry.
class TextureEntryHandle
{
public:
    TextureEntryHandle& operator=(TextureDBEntry* apEntry);
    operator TextureDBEntry*() const { return pEntry; }
    TextureDBEntry* operator->() const { return pEntry; }
    TextureDBEntry* pEntry;
};
namespace BSGraphics
{
class Renderer
{
public:
    void SetContext(Context* apContext);
    void LoadUpgradeTextureDataFromStream(Texture* apTexture, BSResourceNiBinaryStream* apStream);
};
extern Renderer gRenderer;
}
namespace BSSystemFileStreamer
{
BSEventFlag* SetThreadEventFlag(BSEventFlag* apFlag);
void Signal();
}
// The texture manager interface the streamer reports finished textures to.
class IRendererResourceManager
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void CreateTriShapeRendererData();
    virtual void CreateSubIndexTriShape();
    virtual void IncRefTriShape();
    virtual void DecRefTriShape();
    virtual void Unk08();
    virtual void Unk09();
    virtual void IncRefDynamicTriShape();
    virtual void DecRefDynamicTriShape();
    virtual void ConvertBSTriShapeToBSDynamicTriShape();
    virtual void ApplyMaterials();
    virtual void SetTriShapeStreamDynamicFlags();
    virtual void CreateParticleShape();
    virtual void IncRefParticleShape();
    virtual void DecRefParticleShape();
    virtual void CreateLineShape();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void IncRefLines();
    virtual void DecRefLines();
    virtual void IncRefDynamicLines();
    virtual void DecRefDynamicLines();
    virtual void LoadTexture();
    virtual void CreateStreamingTexture();
    virtual void ReadStreamingTextureData();
    virtual void CreateStreamingTextureArraySlice();
    virtual void ReadStreamingTextureDataToArraySlice();
    virtual void OnTextureLoaded(NiTexture* apTexture);
    virtual void IncRefTexture();
    virtual void DecRefTexture();
    virtual void GetTextureWidthHeight();
    virtual void GetTextureFormat();
    virtual void UpdateTextureToDesiredMipLevel();
    virtual void LoadUpgradeTextureData();
    virtual void UpdateStreamingTextureToDesiredMipLevel();
    virtual void OnTextureModified(NiTexture* apTexture);
};
extern IRendererResourceManager* IRendererResourceManager_pInstance;
extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
namespace BSTextureStreamer
{
struct StreamChunk
{
    uint64_t uiOffset;
    uint32_t uiSize;
    uint32_t unk0c;
    uint64_t m_kName_pData;
};
struct TextureRequest
{
    enum RequestType
    {
        RT_MODIFY = 0,
        RT_LOAD_TO_ARRAY_SLICE = 1,
        RT_LOAD = 2,
        RT_UPGRADE_LOAD = 3
    };
    // src: PC_PDB_2019 0x141caec60 (TextureDescHeader::QChunkA); proven body, kept copy 0x141caec60
    StreamChunk* QChunkA() { return reinterpret_cast<StreamChunk*>(reinterpret_cast<char*>(this) + usChunkOffset); }
    uint64_t unk00;
    uint32_t unk08;
    uint8_t ucStreamIndex;
    uint8_t unk0d;
    uint16_t usChunkOffset;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    TextureRequest* pNext;
    uint64_t unkb8;
    TextureEntryHandle Handle;
    NiPointer<NiTexture> spTexture;
    BSFixedString Name;
    volatile uint32_t* puiUserTag;   // volatile in the PDB
    void* pInputBuffer;
    uint32_t unke8;
    uint32_t uiPriority;
    uint32_t unkf0;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;   // volatile in the PDB
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    RequestType eType;
    uint16_t unk108;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
    uint16_t unk10e;
    uint64_t unk110;
    uint64_t unk118;
};
struct TextureModifyBatch
{
    // proven body, kept copy 0x141caece0
    TextureModifyBatch() : pHead(0), ppTail(&pHead) {}
    virtual ~TextureModifyBatch() {}
    virtual TextureRequest* AllocRequest();
    virtual void Cleanup();
    void Append(TextureRequest* apReq)
    {
        *ppTail = apReq;
        ppTail = &apReq->pNext;
        *ppTail = 0;
    }
    void Clear()
    {
        ppTail = &pHead;
        pHead = 0;
    }
    TextureRequest* pHead;
    TextureRequest** ppTail;
};
class LocalHeap
{
public:
    LocalHeap();
    ~LocalHeap()
    {
        if (pBase)
            VirtualFree(pBase, 0, 0x8000);
    }
    void* Allocate(unsigned int auiSize);
    void Deallocate(void* apMemory);
    void* pBase;
    uint64_t uiUsed;
    uint64_t uiSize;
};
class Pager
{
public:
    uint64_t unk00;
};
template<class T> class StreamArray
{
public:
    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return pBuffer[auiIndex]; }
    T* pBuffer;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;
};
struct TextureIndex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    StreamArray<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> > Streams;
    void* apPages[389];
    // src: PC_PDB_2019 0x141cb6880 (BSTextureIndex::Index<Pager,TextureHeader>::GetDataFileAt); proven body, kept copy 0x141cb6880
    bool GetDataFileAt(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspStream, unsigned int auiIndex)
    {
        bool bValid = auiIndex < Streams.size();
        if (bValid)
            arspStream = Streams[auiIndex];
        return bValid;
    }
};
struct LooseTextureSet
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
};
class RequestPool
{
public:
    void Add(TextureRequest* apReq);
    TextureRequest* apSlots[4096];
    uint64_t auiCursors[64];
};
struct RequestQueue
{
    uint64_t auiHeader[64];
    TextureRequest aObjects[2048];
    RequestPool FreeRequests;
};
struct EscalateRequest
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
};
struct EscalateQueue
{
    EscalateRequest aObjects[32];
    uint32_t auiFree[32];
    uint32_t auiQueue[32];
    uint64_t auiHeader[128];
};
class BSThreadBase
{
public:
    virtual ~BSThreadBase();
    virtual unsigned int ThreadProc() = 0;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t unk18;
    uint64_t m_pkPrev;
    uint64_t m_pkNext;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};
class Manager : public BSThreadBase
{
public:
    struct UpdateContext
    {
        LocalHeap Heap;
        TextureModifyBatch WaitQueue;
        TextureModifyBatch RescheduleQueue;
    };
    virtual unsigned int ThreadProc();
    void ScheduleList(TextureRequest** appList);
    void ConsumeToSchedule(UpdateContext& arCtx);
    void DecompressStreamedLoad(TextureRequest* apReq);
    void HandleLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleLoadToArraySliceRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void HandleModifyRequest(TextureModifyBatch& arWaitQueue, TextureModifyBatch& arRescheduleQueue, LocalHeap& arHeap, TextureRequest* apReq);
    void ReleaseRequest(TextureRequest*& apReq);
    void StartStreamingChunks(TextureRequest* apReq);
    // src: PC_PDB_2019 0x141cb7410 (parameters arWaitQueue, arHeap, apReq; local stream). Proven body: it compiles to
    // the game's kept copy at that address, which a body reading the stream through pTexture alone does not.
    void HandleUpgradeLoadRequest(TextureModifyBatch& arWaitQueue, LocalHeap& arHeap, TextureRequest* apReq)
    {
        NiTexture* pTexture = apReq->spTexture;
        if ((pTexture->spStream))
        {
            BSResourceNiBinaryStream stream(apReq->spTexture->spStream, true, false);
            BSGraphics::gRenderer.LoadUpgradeTextureDataFromStream(pTexture->pRendererTexture, &stream);
            Unschedule(apReq);
            pTexture->uiFlags &= ~0x10u;
            ReleaseRequest(apReq);
        }
        else
        {
            apReq->pInputBuffer = arHeap.Allocate(apReq->uiTotalLoadSize);
            if (apReq->pInputBuffer)
            {
                StartStreamingChunks(apReq);
                Unschedule(apReq);
                arWaitQueue.Append(apReq);
            }
        }
    }
    void Unschedule(TextureRequest* apReq);
    RequestQueue Requests;
    EscalateQueue Escalates;
    void* pThreadZStream;
    void* pThreadShadowBuffer;
    TextureRequest* pRootRequest;
    TextureRequest* pLowestRequest;
    BSEventFlag HasWork;
    BSEventFlag AnyTextureComplete;
    BSReadWriteLock StreamArrayLock;
    Pager Pg;
    TextureIndex Tr;
    LooseTextureSet LooseTexturesToRemove;
    bool bRun;
    bool bThreadActive;
};
}
BSTextureStreamer::TextureRequest* BSTIntrusiveRBTree_Iterate_BSTextureStreamer(BSTextureStreamer::TextureRequest* apNode);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer(BSTextureStreamer::TextureRequest* apNode);
// src: PC_PDB_2019 0x141cbb4d0 (Unschedule); proven body, kept copy 0x141cbb4d0
inline void BSTextureStreamer::Manager::Unschedule(TextureRequest* apReq)
{
    if (apReq == pLowestRequest)
        pLowestRequest = BSTIntrusiveRBTree_Iterate_BSTextureStreamer(apReq);
    BSTIntrusiveRBTree_Remove_BSTextureStreamer(apReq);
}
// src: PC_PDB_2019 0x141cb9070 (ReleaseRequest; same unit, ahead of the thread procedure). Proven body: no differing
// row against the kept copy at that address. The tag is read once, then written (puiUserTag is volatile).
void BSTextureStreamer::Manager::ReleaseRequest(TextureRequest*& apReq)
{
    if (apReq->puiUserTag)
    {
        unsigned int uiTag = *apReq->puiUserTag;
        *apReq->puiUserTag = uiTag + apReq->bNeedTagSignal;
    }
    apReq->spTexture = 0;
    apReq->Handle = 0;
    apReq->pNext = 0;
    apReq->Name = BSFixedString();
    apReq->pInputBuffer = 0;
    apReq->puiUserTag = 0;
    apReq->bEscalated = false;
    apReq->bNeedTagSignal = true;
    apReq->bDegradeInProgress = false;
    if (apReq->bQueueAllocated)
        Requests.FreeRequests.Add(apReq);
    apReq = 0;
}
// src: PC_PDB_2019 0x141cba640
unsigned int BSTextureStreamer::Manager::ThreadProc()
{
    bThreadActive = true;
    AutoMemContext memContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
    BSSystemFileStreamer::SetThreadEventFlag(&HasWork);
    BSGraphics::gRenderer.SetContext(0);
    UpdateContext ctx;
    bool bAnyComplete = false;
    unsigned int uiTimeout = 0xffffffff;
    while (bRun)
    {
        HasWork.Wait(uiTimeout);
        unsigned int uiMaxPriority = 0;
        bool bLooped = false;
        bool bReleased = false;
        if (bAnyComplete)
        {
            AnyTextureComplete.Reset();
            bAnyComplete = false;
        }
        uiTimeout = 0xffffffff;
        ScheduleList(&ctx.RescheduleQueue.pHead);
        ctx.RescheduleQueue.Clear();
        ConsumeToSchedule(ctx);
        TextureRequest* pLowest = pLowestRequest;
        while (pLowest && !bLooped)
        {
            switch (pLowest->eType)
            {
            case TextureRequest::RT_MODIFY:
                HandleModifyRequest(ctx.WaitQueue, ctx.RescheduleQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                HandleLoadToArraySliceRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_LOAD:
                HandleLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            case TextureRequest::RT_UPGRADE_LOAD:
                HandleUpgradeLoadRequest(ctx.WaitQueue, ctx.Heap, pLowest);
                break;
            }
            TextureRequest* pnext = pLowestRequest;
            bLooped = (pLowest == pnext);
            pLowest = pnext;
        }
        if (ctx.RescheduleQueue.pHead)
            uiTimeout = 32;
        TextureRequest* preq = ctx.WaitQueue.pHead;
        ctx.WaitQueue.Clear();
        while (preq)
        {
            TextureRequest* pnext = preq->pNext;
            if (preq->uiIoTag >= preq->uiIoTagValue)
            {
                DecompressStreamedLoad(preq);
                switch (preq->eType)
                {
                case TextureRequest::RT_MODIFY:
                case TextureRequest::RT_UPGRADE_LOAD:
                    {
                        AutoMemContext notifyContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                        IRendererResourceManager_pInstance->OnTextureModified(preq->spTexture);
                    }
                    break;
                case TextureRequest::RT_LOAD_TO_ARRAY_SLICE:
                    {
                        // Q14: memory-context scope matching the neighbouring cases; no runtime call remains in this build, preserving the case dispatch branch after dead-store elimination.
                        AutoMemContext sliceContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                    }
                    break;
                case TextureRequest::RT_LOAD:
                    if (preq->Handle && BSResource::EntryDBBaseUtil::DemandUserCreateAction(preq->Handle) == BSResource::EntryDBBaseUtil::RA_CREATE)
                    {
                        NiPointer<NiTexture> spTexture(0);
                        {
                            AutoMemContext loadContext(MEM_CONTEXT_TEXTURE_STREAMER, false, __FILE__, __LINE__);
                            IRendererResourceManager_pInstance->OnTextureLoaded(preq->spTexture);
                            spTexture = preq->spTexture;
                        }
                        preq->Handle->spObject = spTexture;
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(preq->Handle);
                    }
                    if (preq->uiPriority > uiMaxPriority)
                        uiMaxPriority = preq->uiPriority;
                    bAnyComplete = true;
                    break;
                }
                ctx.Heap.Deallocate(preq->pInputBuffer);
                preq->spTexture->uiFlags &= ~0x10u;
                ReleaseRequest(preq);
                bReleased = true;
            }
            else
            {
                if (preq->bEscalated)
                {
                    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
                    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(StreamArrayLock);
                    unsigned int uiIndex = preq->ucStreamIndex;
                    if (Tr.GetDataFileAt(spStream, uiIndex))
                    {
                        unsigned short usFirst = preq->usFirstDesiredChunk;
                        unsigned short usLast = preq->usLastDesiredChunk;
                        for (unsigned int i = usFirst; i <= usLast; ++i)
                        {
                            StreamChunk& chunk = preq->QChunkA()[i];
                            spStream->PrefetchAt(chunk.uiSize, chunk.uiOffset, 0);
                        }
                    }
                    preq->bEscalated = false;
                }
                ctx.WaitQueue.Append(preq);
            }
            preq = pnext;
        }
        if (bAnyComplete)
        {
            for (unsigned int i = 0; i <= uiMaxPriority; ++i)
                BSTSingletonSDMBase_pinstanceS_BSTextureDB->FlushPostFlushNotify(i);
            AnyTextureComplete.Set();
        }
        else if (!pLowestRequest && !ctx.WaitQueue.pHead)
        {
            AnyTextureComplete.Set();
            bAnyComplete = true;
        }
        else if (ctx.WaitQueue.pHead)
        {
            BSSystemFileStreamer::Signal();
        }
        if (bLooped && bReleased)
            HasWork.Set();
    }
    bThreadActive = false;
    return 0;
}
}   // namespace ns_BSTextureStreamer_Manager_ThreadProc
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
