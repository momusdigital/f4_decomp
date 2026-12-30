#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <memory>
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"

class NiTexture;

class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);

    const char* pData;
};

namespace BSGraphics
{
    struct TextureHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
    };
}

namespace BSTextureDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs> class Entry;

    template <class E, class DB> class RHandleType
    {
    public:
        E* pEntry;
    };

    template <class E, class DB> void Replicate(RHandleType<E, DB>& arDest, const RHandleType<E, DB>& arSource);
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T* apItem);

        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
    public:
        T aEntries[N];
        Ptr kUsed;   // name guessed: filled requests are added here
        Ptr kFree;   // name guessed: unused entries are taken from here
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };
}

class BSThread
{
public:
    virtual ~BSThread();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
};


namespace BSResource
{
    struct NameFoundEvent;

    namespace Archive2
    {
        struct RegisteredEvent;
        struct ClearRegistryEvent;
    }
}



class BSEventFlag
{
public:
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

namespace BSTextureStreamer
{
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiTexture>,
            BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

    struct TextureDescHeader
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    struct ChunkDesc
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        uint64_t uiUnknown40;   // meaning unknown
        uint64_t uiUnknown48;   // meaning unknown
        uint64_t uiUnknown50;   // meaning unknown
        uint64_t uiUnknown58;   // meaning unknown
    };

    template <class Header> struct NativeDesc : public TextureDescHeader
    {
        const NativeDesc& operator=(const NativeDesc& arDesc);

        Header Info;
        ChunkDesc ChunkA;
        BSFixedString StreamName;
    };

    struct TextureRequest
    {
        NativeDesc<BSGraphics::TextureHeader> Desc;   // field names below are guesses from the parameters they receive
        uint64_t uiUnknown80;           // meaning unknown
        uint64_t uiUnknown88;           // meaning unknown
        uint64_t uiUnknown90;           // meaning unknown
        uint64_t uiUnknown98;           // meaning unknown
        uint64_t uiUnknownA0;           // meaning unknown
        uint64_t uiUnknownA8;           // meaning unknown
        uint64_t uiUnknownB0;           // meaning unknown
        uint64_t uiUnknownB8;           // meaning unknown
        TextureHandle hTexture;
        uint64_t uiUnknownC8;           // meaning unknown
        BSFixedString Name;
        uint64_t uiUnknownD8;           // meaning unknown
        uint64_t uiUnknownE0;           // meaning unknown
        unsigned int uiMinLOD;
        unsigned int uiPriority;
        unsigned int uiID;
        unsigned int uiUnknownF4;       // meaning unknown
        uint64_t uiUnknownF8;           // meaning unknown
        unsigned int uiUnknown100;      // meaning unknown
        unsigned int uiUnknown104;      // meaning unknown
        bool bForceSRGB;
        bool bAllowDegrade;
        bool bUnknown10A;               // meaning unknown
        bool bUnknown10B;   // meaning unknown
        bool bUnknown10C;   // meaning unknown
        bool bUnknown10D;   // meaning unknown
    };

    struct TextureEscalateRequest
    {
        uint64_t uiUnknown00;   // meaning unknown
    };

    class StreamDetailI;

    class Manager :
        public BSThread,
        public BSTEventSink<BSResource::NameFoundEvent>,
        public BSTEventSink<BSResource::Archive2::RegisteredEvent>,
        public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,
        public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        bool Request(const TextureHandle& arHandle, const char* apName, const NativeDesc<BSGraphics::TextureHeader>& arDesc,
            bool abForceSRGB, unsigned int auiMinLOD, unsigned int auiPriority, bool aAllowDegrade);

        BSTLocklessQueue::ObjMultiProdCons<TextureRequest, 2048, 0> RequestQueue;
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        std::unique_ptr<StreamDetailI> pThreadZStream;
        void* pThreadShadowBuffer;
        TextureRequest* pRootRequest;
        TextureRequest* pLowestRequest;
        BSEventFlag HasWork;
    };
}

extern long BSTextureStreamer_GlobalReqID;   // request id counter, real name unknown

// src: PC_PDB_2019 0x141cb9760
bool BSTextureStreamer::Manager::Request(const TextureHandle& arHandle, const char* apName,
    const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB, unsigned int auiMinLOD,
    unsigned int auiPriority, bool aAllowDegrade)
{
    unsigned int uiSpinCount = 0;
    TextureRequest* pRequest = RequestQueue.kFree.Next();
    while (!pRequest) {
        HasWork.Set();
        unsigned int uiSleep;
        if (uiSpinCount < 10000) {
            ++uiSpinCount;
            uiSleep = 0;
        } else {
            uiSleep = 1;
        }
        Sleep(uiSleep);
        pRequest = RequestQueue.kFree.Next();
    }

    pRequest->Desc = arDesc;
    pRequest->uiUnknownB0 = 0;
    BSResource::Replicate(pRequest->hTexture, arHandle);
    pRequest->Name = arDesc.StreamName;
    pRequest->uiPriority = auiPriority;
    pRequest->uiID = _InterlockedIncrement(&BSTextureStreamer_GlobalReqID) - 1;
    pRequest->uiMinLOD = auiMinLOD;
    pRequest->bForceSRGB = abForceSRGB;
    pRequest->bAllowDegrade = aAllowDegrade;
    pRequest->uiUnknownD8 = 0;
    pRequest->uiUnknown104 = 2;
    pRequest->bUnknown10A = false;
    pRequest->bUnknown10C = true;
    pRequest->bUnknown10D = false;
    RequestQueue.kUsed.Add(pRequest);
    HasWork.Set();
    return true;
}

static_assert(sizeof(BSTextureStreamer::TextureRequest) == 0x110, "TextureRequest size");
static_assert(sizeof(BSTextureStreamer::ChunkDesc) == 96, "ChunkDesc size");
static_assert(offsetof(BSTextureStreamer::Manager, RequestQueue) == 128, "RequestQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, EscalateQueue) == 623744, "EscalateQueue offset");
static_assert(offsetof(BSTextureStreamer::Manager, HasWork) == 626080, "HasWork offset");
