#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <new>
#include "shared/BSTAtomicValue.h"
#include "BSNonReentrantSpinLock.h"

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

struct ID3D11Buffer;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void* operator new[](size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }

class BSThread
{
public:
    virtual ~BSThread();

protected:
    virtual unsigned int ThreadProc() = 0;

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

class BSSemaphore
{
public:
    void Wait() { WaitForSingleObject(hSemaphore, INFINITE); }

    HANDLE hSemaphore;   // name is a guess
};

class BSEventFlag
{
public:
    void Set() { SetEvent(hEvent); }
    void Reset() { ResetEvent(hEvent); }

    HANDLE hEvent;
};


template <> struct BSTAtomicValue<unsigned int>
{
    BSTAtomicValue() : value(0) {}
    unsigned int operator++() { return _InterlockedIncrement(&value); }

    unsigned int value;   // name is a guess
};

template <> struct BSTAtomicValue<unsigned __int64>
{
    BSTAtomicValue() : value(0) {}
    unsigned __int64 operator++() { return _InterlockedIncrement64(reinterpret_cast<__int64*>(&value)); }

    unsigned __int64 value;   // name is a guess
};


namespace BSGraphics
{
    class Texture;
    class Buffer;
    class StructuredBuffer;
    struct DeferredTextureCopyInfo;
    struct ResourceCacheAllocator;

    struct ImmutableConstantBuffer
    {
        ImmutableConstantBuffer() : pBuffer(NULL), pSrcData(NULL), pRequestEventToWait(NULL), RefCount(0) {}

        ID3D11Buffer* pBuffer;
        void* pSrcData;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int RefCount;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class Allocator, class Lock> class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

namespace BSGraphics
{
    template <class T> class ResourceCache
    {
    public:
        T* Get()
        {
            typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(T), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
            return new (static_cast<Pool*>(pPool)->Allocate()) T;
        }

        // Storage for the pool object that Init builds in place.
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
        uint64_t uiUnknown38;   // meaning unknown
        void* pPool;            // name is a guess: the pool built in the storage above
    };
}

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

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
        Ptr kUnknownA;   // meaning unknown: queue of filled entries
        Ptr kUnknownB;   // meaning unknown: queue of free entries
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    };

    template <class T, unsigned int N> class PtrSingleProdCons
    {
    public:
        T* apTable[N];
        __declspec(align(128)) volatile unsigned int uiHead;   // name is a guess
        __declspec(align(128)) volatile unsigned int uiTail;   // name is a guess
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
    };

    struct BufferCreationRequest
    {
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            BSGraphics::ImmutableConstantBuffer* pImmutableConstantBufferToProcess;
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
    };

    struct Request
    {
        unsigned int uiRequestKind;             // name is a guess: 1 for a constant buffer request
        BSEventFlag* pEventToSignal;            // name is a guess
        uint64_t uiUnknown10;                   // meaning unknown
        BufferCreationRequest kBufferRequest;   // name is a guess
        uint64_t uiUnknown30;                   // meaning unknown
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator;

    BSGraphics::ImmutableConstantBuffer* AddImmutableConstantBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData);

private:
    virtual unsigned int ThreadProc();

public:
    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;
    BSTLocklessQueue::ObjMultiProdCons<Request, 4096, 1> ResourceRequestQueue;
    BSTLocklessQueue::ObjMultiProdCons<ResourceToEscalatePriority, 32, 1> EscalatedResourceQueue;
    BSTLocklessQueue::PtrSingleProdCons<BSGraphics::DeferredTextureCopyInfo, 32768> DeferredTextureCopyQueue;
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;
    BufferAllocator* pBufferAllocator;
    BSEventFlag* pEventFlagsA;
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    ID3D11Buffer* pCopyBuffer;
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    BSTAtomicValue<unsigned __int64> CurrentEventFlagIndex;
    BSNonReentrantSpinLock IssueCopyLock;
    unsigned int CopyBufferPos;
    volatile bool bRunThread;
    volatile bool bActive;
};

// src: PC_PDB_2019 0x141d491a0
BSGraphics::ImmutableConstantBuffer* BSD3DResourceCreator::AddImmutableConstantBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData)
{
    BSGraphics::ImmutableConstantBuffer* pBuffer = ImmutableConstantBufferCache.Get();

    RequestAvailable.Wait();
    Request* pRequest = ResourceRequestQueue.kUnknownB.Next();
    pRequest->uiRequestKind = 1;
    pRequest->kBufferRequest.TypeToCreate = arRequest.TypeToCreate;
    pRequest->kBufferRequest.DataSize = arRequest.DataSize;
    pRequest->kBufferRequest.bBypassHeap = arRequest.bBypassHeap;

    pBuffer->pBuffer = NULL;
    pBuffer->RefCount = 2;
    pBuffer->pSrcData = new char[arRequest.DataSize];
    memcpy_s(pBuffer->pSrcData, arRequest.DataSize, apSrcData, arRequest.DataSize);
    pRequest->kBufferRequest.pImmutableConstantBufferToProcess = pBuffer;

    unsigned __int64 uiIndex = ++CurrentEventFlagIndex & 0xfff;
    BSEventFlag* pEvent = &pEventFlagsA[uiIndex];
    pEvent->Reset();
    pBuffer->pRequestEventToWait = pEvent;
    ++pBuffer->PendingRequests;
    pRequest->pEventToSignal = pBuffer->pRequestEventToWait;

    ResourceRequestQueue.kUnknownA.Add(pRequest);
    RequestAdded.Set();
    return pBuffer;
}

static_assert(offsetof(BSD3DResourceCreator, ResourceRequestQueue) == 256, "ResourceRequestQueue offset");
static_assert(offsetof(BSD3DResourceCreator, ImmutableConstantBufferCache) == 626760, "ImmutableConstantBufferCache offset");
static_assert(offsetof(BSD3DResourceCreator, RequestAvailable) == 627016, "RequestAvailable offset");
static_assert(offsetof(BSD3DResourceCreator, bActive) == 627049, "bActive offset");
static_assert(sizeof(BSD3DResourceCreator::Request) == 0x38, "Request size");
