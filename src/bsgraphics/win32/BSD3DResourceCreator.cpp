// Functions of bsgraphics/win32/BSD3DResourceCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <windows.h>
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>
#include <cstdint>
#include <emmintrin.h>
#include "Setting.h"
#include <stdlib.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include "shared/BSEventFlag.h"
#include "shared/BSSemaphore.h"
#include "shared/Bucket.h"
#include "shared/SettingLifetime.h"
#include "BSNonReentrantSpinLock.h"
#include "shared/BSTAtomicValue.h"
#include "fields/BSD3DResourceCreator.h"

// @f4 0x141d48dd0  bsgraphics/win32/BSD3DResourceCreator.cpp:765
namespace ns_BSD3DResourceCreator_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

struct LockedHandle;
void LockedHandle_Close(LockedHandle* apHandle);

class BSThread
{
public:
    virtual ~BSThread();
    char pad08[0x48];
};

class BSEventFlag
{
public:
    ~BSEventFlag() { CloseHandle(hEvent); }
    void Set() { SetEvent(hEvent); }

    HANDLE hEvent;
};

class BSSemaphore
{
public:
    ~BSSemaphore() { CloseHandle(hSemaphore); }

    HANDLE hSemaphore;
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    class ImmutableConstantBuffer;
    class StructuredBuffer;
    class DeferredTextureCopyInfo;

    class IResourcePool
    {
    public:
        virtual ~IResourcePool();
    };

    template <class T>
    class ResourceCache
    {
    public:
        void Shutdown()
        {
            pPool->~IResourcePool();
            pPool = 0;
        }

        char pad00[0x40];
        IResourcePool* pPool;
    };
}

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();
        char pad08[0x38];
    };
}

class ID3D11Buffer;
class BSD3DResourceCreator : public BSThread
{
public:
    virtual ~BSD3DResourceCreator();

    class BufferAllocator
    {
    public:
        class D3DBufferHeap
        {
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();
            char pad00[0x130];
        };

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }

        D3DBufferHeap Heaps[8];
        BSSmallBlockAllocatorUtil::UserPoolBase Pool;
    };

    BSGraphics::ResourceCache<BSGraphics::Texture> TextureCache;   // 50
    char pad098[0x68];
    char ResourceRequestQueue[0x58400];                             // 100
    char EscalatedResourceQueue[0xa00];                             // 58500
    char DeferredTextureCopyQueue[0x40100];                         // 58f00
    BSGraphics::ResourceCache<BSGraphics::Buffer> BufferCache;      // 99000
    BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer> ImmutableConstantBufferCache;  // 99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache;  // 99090
    BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo> DeferredTextureCopyCache;  // 990d8
    BufferAllocator* pBufferAllocator;          // 99120
    BSEventFlag* pEventFlagsA;                  // 99128
    BSGraphics::Buffer* pIssueCopyHead;         // 99130
    BSGraphics::Buffer** ppIssueCopyTail;       // 99138
    ID3D11Buffer* pCopyBuffer;                          // 99140
    BSSemaphore RequestAvailable;               // 99148
    BSEventFlag RequestAdded;                   // 99150
    unsigned __int64 CurrentEventFlagIndex;     // 99158
    unsigned int IssueCopyLock;                 // 99160
    unsigned int CopyBufferPos;                 // 99164
    volatile bool bRunThread;                   // 99168
    volatile bool bActive;                      // 99169
};

// src: PC_PDB_2019 0x141d48dd0
BSD3DResourceCreator::~BSD3DResourceCreator()
{
    bRunThread = false;
    RequestAdded.Set();
    while (bActive)
    {
        Sleep(16);
    }

    BufferCache.Shutdown();
    ImmutableConstantBufferCache.Shutdown();
    StructuredBufferCache.Shutdown();
    TextureCache.Shutdown();
    DeferredTextureCopyCache.Shutdown();

    for (unsigned int i = 0; i < 4096; ++i)
    {
        pEventFlagsA[i].~BSEventFlag();
    }
    BSEventFlag* pEventFlags = pEventFlagsA;
    MemoryManager::GetSingleton().Deallocate(pEventFlags, false);

    LockedHandle_Close((LockedHandle*)this);

    delete pBufferAllocator;
}
}   // namespace ns_BSD3DResourceCreator_dtor

// @f4 0x141d48fb0  bsgraphics/win32/BSD3DResourceCreator.cpp:821
namespace ns_BSD3DResourceCreator_EscalatePriorityForResource {
namespace BSGraphics {
class Buffer;
class StructuredBuffer;
}

namespace BSTLocklessQueue {
template <class T, unsigned int Capacity, bool MultiConsumer> class PtrMultiProdCons {
public:
    void Add(T* value);
    T* Next();

private:
    T* entries[Capacity];
    unsigned char cursorStorage[0x200];
};
}

class BSD3DResourceCreator {
public:
    enum EscalationResourceId { kBuffer, kStructuredBuffer };

    struct ResourceToEscalatePriority {
        EscalationResourceId resourceId;
        union {
            const BSGraphics::Buffer* buffer;
            const BSGraphics::StructuredBuffer* structuredBuffer;
        };
    };

    void EscalatePriorityForResource(const void* resource, EscalationResourceId resourceId);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<ResourceToEscalatePriority, 64, true> EscalationQueue;
    unsigned char precedingState[0x58700];
    EscalationQueue pendingEscalations;
    EscalationQueue freeEscalations;
};

// src: PC_PDB_2019 0x141d48fb0
void BSD3DResourceCreator::EscalatePriorityForResource(const void* apResourcePtr, EscalationResourceId aResourceId)
{
    ResourceToEscalatePriority* request = freeEscalations.Next();
    if (request) {
        request->resourceId = aResourceId;
        switch (aResourceId) {
        case kBuffer:
            request->buffer = static_cast<const BSGraphics::Buffer*>(apResourcePtr);
            break;
        case kStructuredBuffer:
            request->structuredBuffer = static_cast<const BSGraphics::StructuredBuffer*>(apResourcePtr);
            break;
        }
        pendingEscalations.Add(request);
    }
}
}   // namespace ns_BSD3DResourceCreator_EscalatePriorityForResource

// @f4 0x141d49010  bsgraphics/win32/BSD3DResourceCreator.cpp:847
namespace ns_BSD3DResourceCreator_AddBufferToCreate {
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Manual-reset event wrapper.  src: PC_PDB_2019 (class name)
class BSEventFlag {
public:
    void Reset() { ResetEvent(event); }
    void Set() { SetEvent(event); }

    HANDLE event;
};

// src: PC_PDB_2019 (class name)
class BSSemaphore {
public:
    void Wait() { WaitForSingleObject(semaphore, INFINITE); }

    HANDLE semaphore;
};

// An integer updated with interlocked operations.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTAtomicValue {
    explicit BSTAtomicValue(T initial) : value(initial) {}
    T operator++() { return static_cast<T>(_InterlockedIncrement(&value)); }

    T value;
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        Buffer() :
            pBuffer(nullptr), pData(nullptr), pNext(nullptr), pShaderResource(nullptr), pUnorderedAccess(nullptr),
            pRequestEventToWait(nullptr), uiMaxDataSize(0xffffffff), uiDataSize(0), uiRefCount(0), SRAcquire(0),
            UAVAcquire(0), PendingRequests(0), DataOffset(0), InvalidCpuData(false), HeapAllocated(false),
            PendingCopy(false)
        {
        }

        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire;
        BSTAtomicValue<unsigned int> UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
    };

    struct ResourceCacheAllocator;
}


namespace BSSmallBlockAllocatorUtil {
    // src: PC_PDB_2019 (class name)
    template <unsigned int Size, class Allocator, class Lock>
    class TLockingUserPool {
    public:
        void* Allocate();
    };
}

namespace BSTLocklessQueue {
    // src: PC_PDB_2019 (class name)
    template <class T, unsigned int Capacity, unsigned int Consumers>
    class PtrMultiProdCons {
    public:
        void Add(T* item);
        T* Next();
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    struct BufferCreationRequest {
        BSGraphics::Buffer* pBufferToProcess;
        unsigned int TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;

        // Copies everything but the buffer.
        void CopySettings(const BufferCreationRequest& other)
        {
            TypeToCreate = other.TypeToCreate;
            DataSize = other.DataSize;
            bBypassHeap = other.bBypassHeap;
        }
    };

    // One queued creation job (0x38 bytes).
    struct Request {
        unsigned int eKind;            // 0: buffer
        BSEventFlag* pDoneEvent;
        void* pReserved;
        BufferCreationRequest Data;
        uint8_t unk30[0x38 - 0x30];
    };

    BSGraphics::Buffer* AddBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData);

private:
    typedef BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestQueue;

    uint8_t unk00000[0x38100];
    RequestQueue PendingRequests;      // ResourceRequestQueue (+0x100) work queue
    uint8_t unk38101[0x48300 - 0x38101];
    RequestQueue FreeRequests;         // ResourceRequestQueue free list
    uint8_t unk48301[0x99040 - 0x48301];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99128 - 0x99048];
    BSEventFlag* pEventFlagsA;
    uint8_t unk99130[0x99148 - 0x99130];
    BSSemaphore RequestAvailable;
    BSEventFlag RequestAdded;
    volatile long long CurrentEventFlagIndex;
};

// src: PC_PDB_2019 0x141d49010
BSGraphics::Buffer* BSD3DResourceCreator::AddBufferToCreate(const BufferCreationRequest& arRequest, const void* apSrcData)
{
    RequestAvailable.Wait();
    Request* request = FreeRequests.Next();
    request->eKind = 0;
    request->Data.CopySettings(arRequest);

    BSGraphics::Buffer* buffer = new (pBufferPool->Allocate()) BSGraphics::Buffer();
    buffer->uiRefCount = 2;
    unsigned int dataSize = arRequest.DataSize;
    unsigned int alignedSize = (dataSize + 3) & ~3u;
    buffer->uiDataSize = alignedSize;
    buffer->uiMaxDataSize = alignedSize;
    if (apSrcData) {
        // Keep a CPU copy of the initial contents for the upload.
        buffer->pData = MemoryManager::GetSingleton().Allocate(alignedSize, 0, false);
        memcpy_s(buffer->pData, alignedSize, apSrcData, dataSize);
        buffer->PendingCopy = true;
    }
    request->Data.pBufferToProcess = buffer;

    unsigned long long index = (_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xfff;
    BSEventFlag* doneEvent = &pEventFlagsA[index];
    doneEvent->Reset();
    buffer->pRequestEventToWait = doneEvent;
    ++buffer->PendingRequests;
    request->pDoneEvent = buffer->pRequestEventToWait;
    PendingRequests.Add(request);
    RequestAdded.Set();
    return buffer;
}
}   // namespace ns_BSD3DResourceCreator_AddBufferToCreate

// @f4 0x141d49310  bsgraphics/win32/BSD3DResourceCreator.cpp:912
namespace ns_BSD3DResourceCreator_AddStructuredBufferToCreate {
// src: PC_PDB_2019 0x141d49310

typedef void* HANDLE;
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(HANDLE hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) int __stdcall SetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* _Dst, size_t _DstSize, const void* _Src, size_t _MaxCount);

struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;
struct ID3D11Query;


template <class T> class BSTAtomicValue
{
public:
    BSTAtomicValue() : value(0) {}
    explicit BSTAtomicValue(T aValue) : value(aValue) {}

    T operator++() { return (T)_InterlockedIncrement((long*)&value); }
    T value;
};

namespace BSGraphics
{
    class StructuredBuffer
    {
    public:
        StructuredBuffer() : pBuffer(0), pShaderResource(0), pUnorderedAccess(0), pReadBackBuffer(0), pQuery(0), pRequestEventToWait(0), PendingRequests(0), uiElements(0), uiRefCount(0) {}

        ID3D11Buffer* pBuffer;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        ID3D11Buffer* pReadBackBuffer;
        ID3D11Query* pQuery;
        BSEventFlag* pRequestEventToWait;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int uiElements;
        unsigned int uiRefCount;
    };

    struct ResourceCacheAllocator;
}


namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int SIZE, class ALLOC, class LOCK> class TLockingUserPool
    {
    public:
        void* Allocate();
    };
}

inline void* operator new(size_t, void* pPlace) { return pPlace; }
inline void operator delete(void*, void*) {}

namespace BSTLocklessQueue
{
    template <class T, unsigned int SIZE, unsigned int N> class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();
    };
}

class BSD3DResourceCreator
{
public:
    struct StructuredBufferCreationRequest
    {
        BSGraphics::StructuredBuffer* pBufferToProcess;
        void* pSrcData;
        unsigned int ElementSize;
        unsigned int ElementCount;
        bool CreateUAV;
        bool CPUReadback;
        bool Dynamic;
    };

    struct Request
    {
        unsigned int eType;
        BSEventFlag* pEventFlag;
        void* pad10;
        StructuredBufferCreationRequest StructuredBufferRequest;
    };

    BSGraphics::StructuredBuffer* AddStructuredBufferToCreate(const StructuredBufferCreationRequest& arRequest, const void* apSrcData);

    char pad0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestQueue;       // 0x38100
    char pad38101[0x48300 - 0x38101];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> FreeRequests;       // 0x48300
    char pad48301[0x990d0 - 0x48301];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pStructuredBufferPool;   // 0x990d0
    char pad990d8[0x99128 - 0x990d8];
    BSEventFlag* pEventFlagsA;                  // 0x99128
    char pad99130[0x18];
    BSSemaphore RequestAvailable;               // 0x99148
    BSEventFlag RequestAdded;                   // 0x99150
    volatile __int64 CurrentEventFlagIndex;     // 0x99158
};

// src: PC_PDB_2019 0x141d49310
BSGraphics::StructuredBuffer* BSD3DResourceCreator::AddStructuredBufferToCreate(const StructuredBufferCreationRequest& arRequest, const void* apSrcData)
{
    WaitForSingleObject(RequestAvailable.hSemaphore, 0xffffffff);
    Request* pRequest = FreeRequests.Next();
    pRequest->eType = 2;
    pRequest->StructuredBufferRequest.pBufferToProcess = 0;
    pRequest->StructuredBufferRequest.pSrcData = 0;
    pRequest->StructuredBufferRequest.ElementSize = arRequest.ElementSize;
    pRequest->StructuredBufferRequest.ElementCount = arRequest.ElementCount;
    pRequest->StructuredBufferRequest.CreateUAV = arRequest.CreateUAV;
    pRequest->StructuredBufferRequest.CPUReadback = arRequest.CPUReadback;
    pRequest->StructuredBufferRequest.Dynamic = arRequest.Dynamic;

    BSGraphics::StructuredBuffer* pBuffer = new (pStructuredBufferPool->Allocate()) BSGraphics::StructuredBuffer();
    pBuffer->uiRefCount = 2;
    unsigned int uiElements = arRequest.ElementCount;
    pBuffer->pBuffer = 0;
    pBuffer->pShaderResource = 0;
    pBuffer->pUnorderedAccess = 0;
    pBuffer->pReadBackBuffer = 0;
    pBuffer->uiElements = uiElements;


    if (apSrcData)
    {
        unsigned int uiSize = arRequest.ElementCount * arRequest.ElementSize;
        void* pData = MemoryManager::Instance().Allocate(uiSize, 0, false);
        pRequest->StructuredBufferRequest.pSrcData = pData;
        memcpy_s(pData, uiSize, apSrcData, uiSize);
    }
    else
    {
        pRequest->StructuredBufferRequest.pSrcData = 0;
    }
    pRequest->StructuredBufferRequest.pBufferToProcess = pBuffer;

    unsigned __int64 uiIndex = (_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xfff;
    BSEventFlag* pEvent = &pEventFlagsA[uiIndex];
    ResetEvent(pEvent->hEvent);
    pBuffer->pRequestEventToWait = pEvent;
    ++pBuffer->PendingRequests;
    pRequest->pEventFlag = pBuffer->pRequestEventToWait;
    RequestQueue.Add(pRequest);
    SetEvent(RequestAdded.hEvent);
    return pBuffer;
}
}   // namespace ns_BSD3DResourceCreator_AddStructuredBufferToCreate

// @f4 0x141d494b0  bsgraphics/win32/BSD3DResourceCreator.cpp:951
namespace ns_BSD3DResourceCreator_AddTextureToCreate {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long dwMilliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* hEvent);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* hEvent);

struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE2D_DESC;

namespace BSGraphics {
    // src: PC_PDB_2019 (class name).  Reasoned layout: the creation event and the pending-use count.
    class Texture {
    public:
        uint8_t pad00[0x20];
        void** pCreationEvent;            // 20
        uint8_t pad28[0x30 - 0x28];
        volatile long iPendingCount;      // 30
    };

    // src: PC_PDB_2019 (class and member names)
    class Renderer {
    public:
        void IncRef(Texture* apTexture);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;  // the renderer

namespace BSTLocklessQueue {
    // src: PC_PDB_2019 (class and member names)
    template <class T, unsigned int SIZE, unsigned int TYPE>
    class PtrMultiProdCons {
    public:
        T* Next();
        void Add(T* apItem);
    };
}

// src: PC_PDB_2019 (class and member names, layout)
class BSD3DResourceCreator {
public:
    // src: PC_PDB_2019 (struct and member names, layout)
    struct TextureCreationRequest {
        BSGraphics::Texture* pTexture;               // 00
        D3D11_SUBRESOURCE_DATA* pSubResourceData;    // 08
        D3D11_TEXTURE2D_DESC* pDesc;                 // 10
    };

    // src: PC_PDB_2019 (struct name).  Reasoned layout.
    struct Request {
        enum Type { kType_Texture = 3 };

        int eType;                       // 00
        void** pEvent;                   // 08
        uint8_t pad10[0x18 - 0x10];
        TextureCreationRequest kTexture; // 18
    };

    void AddTextureToCreate(const TextureCreationRequest& arRequest);

    uint8_t pad00000[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 0x2000, 1> PendingRequests;  // 38100
    uint8_t pad38101[0x48300 - 0x38101];
    BSTLocklessQueue::PtrMultiProdCons<Request, 0x2000, 1> FreeRequests;     // 48300
    uint8_t pad48301[0x99128 - 0x48301];
    void** pCreationEvents;            // 99128
    uint8_t pad99130[0x99148 - 0x99130];
    void* hFreeRequestSemaphore;       // 99148
    void* hRequestEvent;               // 99150
    volatile __int64 iEventIndex;      // 99158
};

// src: PC_PDB_2019 0x141d494b0
void BSD3DResourceCreator::AddTextureToCreate(const TextureCreationRequest& arRequest)
{
    WaitForSingleObject(hFreeRequestSemaphore, 0xffffffff);
    Request* pRequest = FreeRequests.Next();
    pRequest->eType = Request::kType_Texture;
    TextureCreationRequest& rTexture = pRequest->kTexture;
    rTexture.pTexture = arRequest.pTexture;
    rTexture.pSubResourceData = arRequest.pSubResourceData;
    rTexture.pDesc = arRequest.pDesc;
    BSGraphics_gRenderer.IncRef(arRequest.pTexture);
    BSGraphics::Texture* pTexture = arRequest.pTexture;
    const unsigned int uiIndex = static_cast<unsigned int>(_InterlockedIncrement64(&iEventIndex)) & 0xfff;
    void** pEvent = &pCreationEvents[uiIndex];
    ResetEvent(*pEvent);
    pTexture->pCreationEvent = pEvent;
    _InterlockedIncrement(&pTexture->iPendingCount);
    pRequest->pEvent = arRequest.pTexture->pCreationEvent;
    PendingRequests.Add(pRequest);
    SetEvent(hRequestEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddTextureToCreate

// @f4 0x141d495a0  bsgraphics/win32/BSD3DResourceCreator.cpp:972
namespace ns_BSD3DResourceCreator_AddDeferredTextureCopy {
struct D3D11_SUBRESOURCE_DATA;
struct BSD3DResourceCreator;
struct Object2;
struct Object3;
struct Texture;

struct BSD3DResourceCreator
{
    uint8_t m38100;
    char pad0[0x38100];
    int8_t pad38101[0x101ff];
    char m48300;
    bool pad48301[0x50e17];
    void* DeferredTextureCopyCache_pAlloc;
    uint8_t pad99120[0x8];
    void** pEventFlagsA;
    uint8_t pad99130[0x18];
    void* RequestAvailable;
    void* RequestAdded;
    int64_t CurrentEventFlagIndex;
    void AddDeferredTextureCopy(Texture* apArg2, unsigned int apArg3, D3D11_SUBRESOURCE_DATA* apArg4);
};

struct Object2
{
    int32_t m0;
    void* __restrict m8;
    uint8_t pad4[0x4];
    void* m18;
    char pad10[0x8];
};

struct Object3
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    int m20;
};

struct Texture
{
    uint8_t pad0[0x20u];
    void* __restrict m20;
    bool pad28[0x8];
    uint32_t m30;
};

extern uint8_t BSGraphics_gRenderer[];

extern "C" __declspec(dllimport) int32_t __stdcall WaitForSingleObject(void* __restrict handle, uint32_t milliseconds) throw();
extern "C" __declspec(dllimport) uint32_t __stdcall ResetEvent(void* event);
extern "C" __declspec(dllimport) uint8_t __stdcall SetEvent(void* event) throw();
void BSGraphics_Renderer_IncRef_Texture(void*, void*);
Object3* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void*) throw();
void BSD3DResourceCreator::AddDeferredTextureCopy(Texture* apTexture, unsigned int aDegradeLevel, D3D11_SUBRESOURCE_DATA* apSubResourceData)
{
    Object2* result2;
    auto t2 = RequestAvailable;
    WaitForSingleObject((((t2))), 0xffffffffu);
    auto t4 = (int8_t*)this;
    result2 = BSTLocklessQueue_PtrMultiProdCons_Next_Request((t4) + 0x48300);
    (&result2->m0)[0] = 4;
    auto t1 = DeferredTextureCopyCache_pAlloc;
    Object3* __restrict result3 = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_40_BSGraphics(((t1)));
    BSGraphics_Renderer_IncRef_Texture(BSGraphics_gRenderer, apTexture);
    result3->m0 = apTexture;
    result3->m20 = (uint32_t)aDegradeLevel;
    (&result3->m18)[0] = apSubResourceData;
    result3->m8 = 0;
    result3->m10 = 0;
    (&result2->m18)[0] = result3;
    int64_t exchangeResult;
    exchangeResult = _InterlockedExchangeAdd64(&CurrentEventFlagIndex, (int)1);
    void** eventArray;
    eventArray = pEventFlagsA;
    void** eventSlot = &eventArray[0xfff & (1 + exchangeResult)];
    ResetEvent(*eventSlot);
    (&apTexture->m20)[0] = eventSlot;
    _InterlockedIncrement((long*)&apTexture->m30);
    (&result2->m8)[0] = apTexture->m20;
    auto t5 = (uint8_t*)this;
    BSTLocklessQueue_PtrMultiProdCons_Add_Request((t5) + 0x38100, result2);
    auto t3 = RequestAdded;
    SetEvent((((t3))));
}
}   // namespace ns_BSD3DResourceCreator_AddDeferredTextureCopy

// @f4 0x141d496a0  bsgraphics/win32/BSD3DResourceCreator.cpp:996
namespace ns_BSD3DResourceCreator_AddSRVToCreate_Buffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

// What a request is made about.
struct Buffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void** doneEvent;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    volatile long pendingRequests;
};

// One request handed to the worker.
struct Request {
    enum { Kind5 = 5 };

    uint32_t kind;
    uint32_t unk04;
    void** doneEvent;
    uint64_t unk10;
    Buffer* subject;
};

// The requests waiting for the worker.  Only its size is known: 0x10200 bytes of storage.
struct RequestQueue {
    void BSTLocklessQueue_PtrMultiProdCons_Add_Request(Request* request);

    uint64_t storage[0x2040];
};

// The requests that are free to use.  Only its size is known: 0x50E28 bytes of storage.
struct RequestPool {
    Request* BSTLocklessQueue_PtrMultiProdCons_Next_Request();

    uint64_t storage[0xA1C5];
};

// The part of the service that comes before the queue; 0x38100 bytes that this function does not touch.
struct ServiceFirstPart {
    uint64_t storage[0x7020];
};

// A service that hands requests to a worker thread.
struct BSD3DResourceCreator : ServiceFirstPart {
    enum { DoneEventCount = 0x1000, Forever = 0xFFFFFFFF };

    void BSD3DResourceCreator_AddSRVToCreate_Buffer(Buffer* subject);

    RequestQueue queue;
    RequestPool pool;
    void** pEventFlagsA;
    uint64_t pIssueCopyHead;
    uint64_t ppIssueCopyTail;
    uint64_t pCopyBuffer;
    void* RequestAvailable;
    void* RequestAdded;
    volatile int64_t requestCounter;
};

// Queues a request of kind 5 about the subject: waits for a free request, gives it and the subject the next
// done-event in turn (reset first), counts the request on the subject, queues it and wakes the worker.
void BSD3DResourceCreator::BSD3DResourceCreator_AddSRVToCreate_Buffer(Buffer* apBuffer)
{
    WaitForSingleObject(RequestAvailable, Forever);
    Request* request = pool.BSTLocklessQueue_PtrMultiProdCons_Next_Request();
    request->kind = Request::Kind5;
    request->subject = apBuffer;

    void** doneEvent = &pEventFlagsA[_InterlockedIncrement64(&requestCounter) & (DoneEventCount - 1)];
    ResetEvent(*doneEvent);
    apBuffer->doneEvent = doneEvent;
    _InterlockedIncrement(&apBuffer->pendingRequests);
    request->doneEvent = doneEvent;
    queue.BSTLocklessQueue_PtrMultiProdCons_Add_Request(request);
    SetEvent(RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToCreate_Buffer

// @f4 0x141d49760  bsgraphics/win32/BSD3DResourceCreator.cpp:1011
namespace ns_BSD3DResourceCreator_AddUAVToCreate_Buffer {
struct BSD3DResourceCreator;
struct Object2;
struct Buffer;

extern "C" uint32_t (__stdcall *imp_WaitForSingleObject)(void*, int);
extern "C" int (__stdcall *imp_ResetEvent)(void*);
extern "C" int (__stdcall *imp_SetEvent)(void*);

void* BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void*);

class BSEventFlag;
struct BSD3DResourceCreator
{
    uint8_t pad0[0x38100];
    unsigned char m38100;
    uint8_t pad38101[0x101ff];
    unsigned char m48300;
    uint8_t pad48301[0x50e27];
    BSEventFlag* pEventFlagsA;
    uint8_t pad99130[0x18];
    void* RequestAvailable;
    void* RequestAdded;
    volatile __int64 m99158;
    void AddUAVToCreate(Buffer* apArg2);
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Buffer
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x14];
    volatile long m44;
};

void BSD3DResourceCreator::AddUAVToCreate(Buffer* apBuffer)
{
    imp_WaitForSingleObject(RequestAvailable, -1);
    Object2* result2 = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&m48300);
    result2->m0 = 6;
    result2->m18 = apBuffer;
    uint64_t ticket = (uint64_t)_InterlockedExchangeAdd64(&m99158, 1);
    uint64_t nextIndex = ticket + 1;
    nextIndex &= 0xfff;
    void** eventSlot = (void**)pEventFlagsA + nextIndex;
    imp_ResetEvent(*eventSlot);
    apBuffer->m28 = eventSlot;
    _InterlockedIncrement(&apBuffer->m44);
    result2->m8 = eventSlot;
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(&m38100, result2);
    imp_SetEvent(RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToCreate_Buffer

// @f4 0x141d49820  bsgraphics/win32/BSD3DResourceCreator.cpp:1025
namespace ns_BSD3DResourceCreator_AddSRVToCreate_Texture {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long ms);
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

namespace BSGraphics
{
    class Texture
    {
    public:
        void* pSRView;                  // 0x00
        void* pTexture2D;               // 0x08
        void* pUAView;                  // 0x10
        void* pStreamData;              // 0x18
        void* pRequestEventToWait;      // 0x20
        char Header[8];                 // 0x28
        volatile long PendingRequests;  // 0x30
        char rest[0x40 - 0x34];
    };

    class Renderer
    {
    public:
        void IncRef(Texture* apTexture);
    };
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSTLocklessQueue
{
    template <class T, unsigned int N, unsigned int B>
    class PtrMultiProdCons
    {
    public:
        void Add(T* item);
        T* Next();
        char data[0x100];
    };
}

class BSD3DResourceCreator
{
public:
    struct Request
    {
        uint32_t uiType;                // 0x00
        uint32_t pad04;
        BSEventFlag* pEventFlag;        // 0x08
        char pad10[8];
        BSGraphics::Texture* pTexture;  // 0x18
        char pad20[0x38 - 0x20];
    };

    void AddSRVToCreate(BSGraphics::Texture* apTexture);

    char pad000[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> RequestsToProcess;     // 0x38100
    char pad38200[0x48300 - 0x38200];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> FreeRequests;          // 0x48300
    char pad48400[0x99128 - 0x48400];
    BSEventFlag* pEventFlagsA;          // 0x99128
    char pad99130[0x99148 - 0x99130];
    BSSemaphore RequestAvailable;       // 0x99148
    BSEventFlag RequestAdded;           // 0x99150
    volatile int64_t CurrentEventFlagIndex;     // 0x99158
};

// src: PC_PDB_2019 0x141d49820
void BSD3DResourceCreator::AddSRVToCreate(BSGraphics::Texture* apTexture)
{
    BSGraphics_gRenderer.IncRef(apTexture);
    WaitForSingleObject(RequestAvailable.hSemaphore, 0xFFFFFFFF);
    Request* request = FreeRequests.Next();
    request->uiType = 7;
    request->pTexture = apTexture;
    uint64_t index = (uint64_t)(_InterlockedExchangeAdd64(&CurrentEventFlagIndex, 1) + 1) & 0xFFF;
    BSEventFlag* flag = &pEventFlagsA[index];
    ResetEvent(flag->hEvent);
    apTexture->pRequestEventToWait = flag;
    _InterlockedIncrement(&apTexture->PendingRequests);
    request->pEventFlag = flag;
    RequestsToProcess.Add(request);
    SetEvent(RequestAdded.hEvent);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToCreate_Texture

// @f4 0x141d498e0  bsgraphics/win32/BSD3DResourceCreator.cpp:1040
namespace ns_BSD3DResourceCreator_AddUAVToCreate_Texture {
struct BSD3DResourceCreator;
struct Object2;
struct Texture;

struct BSD3DResourceCreator
{
    uint8_t pad0[0x38100];
    unsigned char m38100;
    uint8_t pad38101[0x101ff];
    unsigned char m48300;
    uint8_t pad48301[0x50e27];
    BSEventFlag* pEventFlagsA;
    uint8_t pad99130[0x18];
    void* RequestAvailable;
    void* RequestAdded;
    uint64_t CurrentEventFlagIndex;
    void AddUAVToCreate(Texture* apArg2);
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Texture
{
    uint8_t pad0[0x20];
    void* m20;
    uint8_t pad28[0x8];
    int PendingRequests;
};

extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_IncRef_Texture(void*, void*);
void* BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void*);
extern "C" __declspec(dllimport) void* __stdcall WaitForSingleObject(void*, int);
extern "C" __declspec(dllimport) void* __stdcall ResetEvent(void*);
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void BSD3DResourceCreator::AddUAVToCreate(Texture* apTexture)
{
    BSGraphics_Renderer_IncRef_Texture(BSGraphics_gRenderer, apTexture);
    WaitForSingleObject(RequestAvailable, -1);
    Object2* request = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&m48300);
    request->m0 = 8;
    request->m18 = apTexture;
    uint64_t index = _InterlockedExchangeAdd64((__int64*)&CurrentEventFlagIndex, 1);
    uint64_t slotIndex = (index + 1) & 0xfff;
    void** slots = (void**)pEventFlagsA;
    void* event = slots[slotIndex];
    ResetEvent(event);
    apTexture->m20 = &slots[slotIndex];
    _InterlockedIncrement((long*)&apTexture->PendingRequests);
    request->m8 = &slots[slotIndex];
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(&m38100, request);
    SetEvent(RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToCreate_Texture

// @f4 0x141d499a0  bsgraphics/win32/BSD3DResourceCreator.cpp:1056
namespace ns_BSD3DResourceCreator_AddBufferToRelease {
class BSD3DResourceCreator;
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void* self, void* event);
extern "C" void BSD3DResourceCreator_ReleaseBufferRequested(void* self, void* param);

extern "C" void BSD3DResourceCreator_AddBufferToRelease(BSD3DResourceCreator* self, void* apBuffer)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    if (GetCurrentThreadId() != *reinterpret_cast<uint32_t*>(base + 0x40)) {
        WaitForSingleObject(*reinterpret_cast<void**>(base + 0x99148), 0xFFFFFFFF);
        void* event = BSTLocklessQueue_PtrMultiProdCons_Next_Request(base + 0x48300);
        *reinterpret_cast<uint32_t*>(event) = 9;
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(event) + 8) = 0;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(event) + 0x18) = apBuffer;
        BSTLocklessQueue_PtrMultiProdCons_Add_Request(base + 0x38100, event);
        SetEvent(*reinterpret_cast<void**>(base + 0x99150));
        return;
    }
    BSD3DResourceCreator_ReleaseBufferRequested(self, apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_AddBufferToRelease

// @f4 0x141d49a30  bsgraphics/win32/BSD3DResourceCreator.cpp:1076
namespace ns_BSD3DResourceCreator_AddImmutableConstantBufferToRelease {
struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct ImmutableConstantBuffer
{
    IUnknown* vtbl;
};

struct ResourceRequest
{
    int32_t type;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x8];
    ImmutableConstantBuffer* pBuffer;
};

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, int32_t milliseconds);
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);
extern "C" __declspec(dllimport) uint32_t __stdcall SetEvent(void* handle);

extern "C" volatile int32_t BSGraphics_PresentBarrier;

extern "C" ResourceRequest* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void* queue, ResourceRequest* request);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(void* allocator, void* memory);

class BSD3DResourceCreator
{
public:
    void AddImmutableConstantBufferToRelease(ImmutableConstantBuffer* apBuffer);

private:
    uint8_t pad0[0x40];
    uint32_t m_uiThreadId;
    uint8_t pad44[0x380bc];
    uint8_t RequestQueue;
    uint8_t pad38101[0x101ff];
    uint8_t RequestFreeList;
    uint8_t pad48301[0x50d87];
    void* ImmutableConstantBufferCacheAllocator;
    uint8_t pad99090[0xb8];
    void* RequestAvailable;
    void* RequestAdded;
};

void BSD3DResourceCreator::AddImmutableConstantBufferToRelease(ImmutableConstantBuffer* apBuffer)
{
    uint32_t threadId = GetCurrentThreadId();

    if (threadId != m_uiThreadId)
    {
        WaitForSingleObject(RequestAvailable, -1);
        ResourceRequest* pRequest = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&RequestFreeList);
        pRequest->type = 0xa;
        pRequest->data = 0;
        pRequest->pBuffer = apBuffer;
        BSTLocklessQueue_PtrMultiProdCons_Add_Request(&RequestQueue, pRequest);
        SetEvent(RequestAdded);
        return;
    }

    if (apBuffer->vtbl != 0)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->vtbl->Release();
        apBuffer->vtbl = 0;
    }

    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(ImmutableConstantBufferCacheAllocator, apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_AddImmutableConstantBufferToRelease

// @f4 0x141d49b00  bsgraphics/win32/BSD3DResourceCreator.cpp:1099
namespace ns_BSD3DResourceCreator_AddStructuredBufferToRelease {
extern "C" __declspec(dllimport) uint32_t GetCurrentThreadId(void);
extern "C" __declspec(dllimport) uint32_t WaitForSingleObject(void* hHandle, uint32_t dwMilliseconds);
extern "C" __declspec(dllimport) int SetEvent(void* hEvent);

int BSD3DResourceCreator_ReleaseStructuredBufferRequested(char* self, void* arg);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(char* queue, void* message);
void* BSTLocklessQueue_PtrMultiProdCons_Next_Request(char* pool);

// Runs the request directly on the owning thread; any other thread queues a
// message for it and signals the event.
int BSD3DResourceCreator_AddStructuredBufferToRelease(char* self, void* apBuffer)
{
    if (GetCurrentThreadId() != ((fields::BSD3DResourceCreator *)self)->m_ThreadID) {
        WaitForSingleObject(*(void* *)&((fields::BSD3DResourceCreator *)self)->RequestAvailable_hSemaphore, 0xffffffff);

        uint32_t* message = (uint32_t*)BSTLocklessQueue_PtrMultiProdCons_Next_Request(self + 0x48300);
        message[0] = 0xb;
        *(void**)(message + 2) = nullptr;
        *(void**)(message + 6) = apBuffer;

        BSTLocklessQueue_PtrMultiProdCons_Add_Request(self + 0x38100, message);

        return SetEvent(*(void* *)&((fields::BSD3DResourceCreator *)self)->RequestAdded_hEvent);
    }

    return BSD3DResourceCreator_ReleaseStructuredBufferRequested(self, apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_AddStructuredBufferToRelease

// @f4 0x141d49b90  bsgraphics/win32/BSD3DResourceCreator.cpp:1119
namespace ns_BSD3DResourceCreator_AddTextureToRelease {
struct QueueEntry
{
    uint32_t type;
    uint32_t unk04;
    uint64_t m_event_m_payload;
    uint64_t m_event_m_sender;
    void* payload;
};

struct BSD3DResourceCreator
{
    uint8_t unk000[0x40];
    uint32_t m_ThreadID;
    uint8_t unk044[0x380bc];
    uint8_t queue38100[0x10200];
    uint8_t unk48300[0x50e48];
    HANDLE waitHandle;
    HANDLE signalEvent;
    void AddTextureToRelease(void* payload);
};


QueueEntry* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void* queue, QueueEntry* entry);
void BSD3DResourceCreator_ReleaseTextureRequested(BSD3DResourceCreator* queue, void* payload);

void BSD3DResourceCreator::AddTextureToRelease(void* apTexture)
{
    if (GetCurrentThreadId() != m_ThreadID)
    {
        WaitForSingleObject(waitHandle, 0xFFFFFFFF);
        QueueEntry* entry = BSTLocklessQueue_PtrMultiProdCons_Next_Request(unk48300);
        entry->type = 0xc;
        entry->m_event_m_payload = 0;
        entry->payload = apTexture;
        BSTLocklessQueue_PtrMultiProdCons_Add_Request(queue38100, entry);
        SetEvent(signalEvent);
        return;
    }

    BSD3DResourceCreator_ReleaseTextureRequested(this, apTexture);
}
}   // namespace ns_BSD3DResourceCreator_AddTextureToRelease

// @f4 0x141d49c20  bsgraphics/win32/BSD3DResourceCreator.cpp:1139
namespace ns_BSD3DResourceCreator_AddDeferredTextureCopyToRelease {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void* self, void* item);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);

struct Event {
    uint32_t type;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void BSD3DResourceCreator_AddDeferredTextureCopyToRelease(uint8_t* self, uint64_t apDeferredTextureCopyInfo)
{
    void* waitHandle = *reinterpret_cast<void**>(self + 0x99148);
    WaitForSingleObject(waitHandle, 0xFFFFFFFF);
    Event* evt = static_cast<Event*>(BSTLocklessQueue_PtrMultiProdCons_Next_Request(self + 0x48300));
    evt->type = 0xD;
    evt->unk08 = 0;
    evt->unk18 = apDeferredTextureCopyInfo;
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(self + 0x38100, evt);
    void* setHandle = *reinterpret_cast<void**>(self + 0x99150);
    SetEvent(setHandle);
}
}   // namespace ns_BSD3DResourceCreator_AddDeferredTextureCopyToRelease

// @f4 0x141d49c90  bsgraphics/win32/BSD3DResourceCreator.cpp:1153
namespace ns_BSD3DResourceCreator_AddSRVToRelease_Buffer {
struct BSD3DResourceCreator;
struct Result1;

struct Member38100_Object
{
	char data[0x10200];
};

struct Member48300_Object
{
	char data[0x50e48];
};

struct BSD3DResourceCreator
{
	char pad00[0x38100];
	Member38100_Object ResourceRequestQueue_Queued;
	Member48300_Object ResourceRequestQueue_Free;
	unsigned __int64 RequestAvailable;
	unsigned __int64 RequestAdded;
    void AddSRVToRelease(unsigned __int64 auiArg1);
};

struct Result1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
Result1* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*, Result1*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void BSD3DResourceCreator::AddSRVToRelease(unsigned __int64 apBuffer)
{
	WaitForSingleObject((void*)RequestAvailable, (unsigned int)apBuffer | 0xffffffff);
	Result1* k483002 = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&ResourceRequestQueue_Free);
	k483002->u0 = 0xe;
	k483002->u8 = 0;
	k483002->u18 = apBuffer;
	BSTLocklessQueue_PtrMultiProdCons_Add_Request(&ResourceRequestQueue_Queued, k483002);
	SetEvent((void*)RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToRelease_Buffer

// @f4 0x141d49d00  bsgraphics/win32/BSD3DResourceCreator.cpp:1166
namespace ns_BSD3DResourceCreator_AddUAVToRelease_Buffer {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

struct JobTarget;

struct Request
{
    uint32_t operation;
    void* completion;
    void* context;
    JobTarget* target;
};

struct __declspec(align(128)) QueueCursor
{
    uint32_t position;
};

struct GeometryJobQueue
{
    Request* slots[8192];
    QueueCursor read;
    QueueCursor released;
    QueueCursor committed;
    QueueCursor write;
};

struct BSD3DResourceCreator
{
    uint8_t jobPool[0x38100];
    GeometryJobQueue ResourceRequestQueue_Queued;
    GeometryJobQueue ResourceRequestQueue_Free;
    uint8_t workerState[0x40c48];
    void* RequestAvailable;
    void* RequestAdded;

    int BSD3DResourceCreator_AddUAVToRelease_Buffer(JobTarget* target);
};

Request* BSTLocklessQueue_PtrMultiProdCons_Next_Request(GeometryJobQueue* queue);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(GeometryJobQueue* queue, Request* job);

int BSD3DResourceCreator::BSD3DResourceCreator_AddUAVToRelease_Buffer(JobTarget* apBuffer)
{
    WaitForSingleObject(RequestAvailable, 0xffffffffUL);
    Request* job = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&ResourceRequestQueue_Free);
    job->operation = 15;
    job->completion = 0;
    job->target = apBuffer;
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(&ResourceRequestQueue_Queued, job);
    return SetEvent(RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToRelease_Buffer

// @f4 0x141d49d70  bsgraphics/win32/BSD3DResourceCreator.cpp:1179
namespace ns_BSD3DResourceCreator_AddSRVToRelease_Texture {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* handle);
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void* self);
extern "C" void BSGraphics_Renderer_IncRef_Texture(void* self, void* param);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void* self, void* param);
extern "C" void* BSGraphics_gRenderer;

struct BSD3DResourceCreator {
    uint8_t unk00000[0x38100];
    uint8_t unk38100[0x10200];
    uint8_t unk48300[0x50E48];
    void* RequestAvailable;
    void* RequestAdded;
};

extern "C" void BSD3DResourceCreator_AddSRVToRelease_Texture(BSD3DResourceCreator* self, void* apTexture)
{
    WaitForSingleObject(self->RequestAvailable, 0xFFFFFFFF);
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTLocklessQueue_PtrMultiProdCons_Next_Request(reinterpret_cast<uint8_t*>(self) + 0x48300));
    *reinterpret_cast<uint32_t*>(p) = 0x10;
    *reinterpret_cast<uint64_t*>(p + 8) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x18) = reinterpret_cast<uint64_t>(apTexture);
    BSGraphics_Renderer_IncRef_Texture(&BSGraphics_gRenderer, apTexture);
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(reinterpret_cast<uint8_t*>(self) + 0x38100, p);
    SetEvent(self->RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddSRVToRelease_Texture

// @f4 0x141d49e00  bsgraphics/win32/BSD3DResourceCreator.cpp:1194
namespace ns_BSD3DResourceCreator_AddUAVToRelease_Texture {
struct BSD3DResourceCreator;
struct Result1;

struct Member38100_Object
{
	char data[0x10200];
};

struct Member48300_Object
{
	char data[0x50e48];
};

struct BSD3DResourceCreator
{
	char pad00[0x38100];
	Member38100_Object ResourceRequestQueue_Queued;
	Member48300_Object ResourceRequestQueue_Free;
	unsigned __int64 RequestAvailable;
	unsigned __int64 RequestAdded;
    void AddUAVToRelease(unsigned __int64 auiArg1);
};

struct Result1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned __int64 u18;
};

extern char BSGraphics_gRenderer[];
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
Result1* BSTLocklessQueue_PtrMultiProdCons_Next_Request(void*);
void BSGraphics_Renderer_IncRef_Texture(void*, unsigned __int64);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*, Result1*);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);

void BSD3DResourceCreator::AddUAVToRelease(unsigned __int64 apTexture)
{
	WaitForSingleObject((void*)RequestAvailable, (unsigned int)apTexture | 0xffffffff);
	Result1* k483002 = BSTLocklessQueue_PtrMultiProdCons_Next_Request(&ResourceRequestQueue_Free);
	k483002->u0 = 0x11;
	k483002->u8 = 0;
	k483002->u18 = apTexture;
	BSGraphics_Renderer_IncRef_Texture(BSGraphics_gRenderer, apTexture);
	BSTLocklessQueue_PtrMultiProdCons_Add_Request(&ResourceRequestQueue_Queued, k483002);
	SetEvent((void*)RequestAdded);
}
}   // namespace ns_BSD3DResourceCreator_AddUAVToRelease_Texture

// @f4 0x141d49e90  bsgraphics/win32/BSD3DResourceCreator.cpp:2122
namespace ns_BSD3DResourceCreator_FrameUpdate {
extern void* imp_Sleep;

struct ID3D11DeviceContext;

namespace BSGraphics
{
    class Buffer;
}

struct BSNonReentrantSpinLock
{
    volatile long value;
};

class BSD3DResourceCreator
{
public:
    uint8_t pad00[0x99130];
    BSGraphics::Buffer* pIssueCopyHead;
    BSGraphics::Buffer** ppIssueCopyTail;
    uint8_t pad99140[0x20];
    BSNonReentrantSpinLock IssueCopyLock;

    void FrameUpdate(ID3D11DeviceContext* apContext);

private:
    void FlushCommands(BSGraphics::Buffer* head, ID3D11DeviceContext* context);
    void ProcessDeferredTextureCopies(ID3D11DeviceContext* context);
};

// src: PC_PDB_2019 0x141d49e90
void BSD3DResourceCreator::FrameUpdate(ID3D11DeviceContext* apContext)
{
    BSNonReentrantSpinLock* lock = &IssueCopyLock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock->value, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            ((void (__stdcall *)(uint32_t))imp_Sleep)(0);
        }
        else
        {
            ((void (__stdcall *)(uint32_t))imp_Sleep)(1);
        }
    }
    _mm_mfence();

    BSGraphics::Buffer** tail = &pIssueCopyHead;
    ppIssueCopyTail = tail;
    BSGraphics::Buffer* head = *tail;
    *tail = 0;

    if (lock)
    {
        _mm_mfence();
        _InterlockedExchange(&lock->value, 0);
    }

    FlushCommands(head, apContext);
    ProcessDeferredTextureCopies(apContext);
}
}   // namespace ns_BSD3DResourceCreator_FrameUpdate

// @f4 0x141d49f40  bsgraphics/win32/BSD3DResourceCreator.cpp:2137
namespace ns_BSD3DResourceCreator_Flush {
struct ID3D11DeviceContext;
struct BSD3DResourceCreator
{
    uint8_t pad00[0x99130];
    void* pIssueCopyHead;                 // 0x99130
    void** ppIssueCopyTail;               // 0x99138
    uint8_t pad99140[0x99160 - 0x99140];
    volatile long lock;         // 0x99160

    void BSD3DResourceCreator_Flush(ID3D11DeviceContext* arg);
};

void BSD3DResourceCreator_FlushCommands(BSD3DResourceCreator* queue, void* item, void* arg);

void BSD3DResourceCreator::BSD3DResourceCreator_Flush(ID3D11DeviceContext* apContext)
{
    void** slot = &pIssueCopyHead;
    if (*slot)
    {
        bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (locked)
        {
            _mm_mfence();
            void* item = *slot;
            ppIssueCopyTail = slot;
            *slot = 0;
            _mm_mfence();
            _InterlockedExchange(&lock, 0);
            BSD3DResourceCreator_FlushCommands(this, item, apContext);
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_Flush

// @f4 0x141d49fa0  bsgraphics/win32/BSD3DResourceCreator.cpp:1407
namespace ns_BSD3DResourceCreator_ThreadProc {
typedef void *HANDLE;
struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
struct D3D11_SUBRESOURCE_DATA;
struct D3D11_TEXTURE2D_DESC;
struct ID3D11Device {
  struct Methods {
    void *unknown[5];
    long (*CreateTexture2D)(ID3D11Device *, D3D11_TEXTURE2D_DESC *,
                            D3D11_SUBRESOURCE_DATA *, ID3D11Texture2D **);
    void *otherCreate[2];
    long (*CreateShaderResourceView)(ID3D11Device *, ID3D11Texture2D *,
                                     const void *, ID3D11ShaderResourceView **);
  } *methods;
};
extern "C" {
__declspec(dllimport) unsigned long __stdcall
WaitForSingleObjectEx(HANDLE, unsigned long, int);
__declspec(dllimport) void __stdcall Sleep(unsigned long);
__declspec(dllimport) int __stdcall SetEvent(HANDLE);
__declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE, long, long *);
}
extern ID3D11Device *BSGraphics_pDevice, *pDeviceProxy;
extern volatile int BSGraphics_PresentBarrier;
namespace BSGraphics {
class Buffer;
class Texture {
public:
  void *pData;
  ID3D11Texture2D *pTexture;
  ID3D11ShaderResourceView *pSRView;
  char headerState[24];
  long uiPendingRequests;
  unsigned uiRefCount;
};
struct DeferredTextureCopyInfo;
class Renderer {
public:
  void DecRef(Texture *);
};
void RegisterD3DTexture(ID3D11Texture2D *);
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
struct BSEventFlag {
  HANDLE event;
};
class BSD3DResourceCreator;
struct DeferredRequestQueue;
class BSD3DResourceCreator {
public:
  struct BufferCreationRequest;
  struct StructuredBufferCreationRequest;
  struct TextureCreationRequest {
    BSGraphics::Texture *pTexture;
    D3D11_SUBRESOURCE_DATA *pInitialData;
    D3D11_TEXTURE2D_DESC *pDesc;
  };
  struct Request {
    enum Type : unsigned {
      CreateBuffer,
      Unused,
      CreateStructuredBuffer,
      CreateTexture,
      DeferredCopy,
      BufferSRV,
      BufferUAV,
      TextureSRV,
      TextureView
    } type;
    BSEventFlag *pEvent;
    Request *pNext;
    union {
      TextureCreationRequest texture;
      BSGraphics::Buffer *pBuffer;
      BSGraphics::DeferredTextureCopyInfo *pCopy;
    } data;
  };
  char threadAndCache[0x100 - sizeof(void *)];
  struct {
    char active[0x48200];
    char recycled[0x10400];
  } ResourceRequestQueue;
  struct {
    char active[0x400];
    char recycled[0x600];
  } EscalatedResourceQueue;
  char caches[0x99148 - 0x59100];
  HANDLE RequestAvailable;
  BSEventFlag RequestAdded;
  unsigned __int64 CurrentEventFlagIndex;
  unsigned IssueCopyLock, CopyBufferPos;
  volatile bool bRunThread, bActive;
  virtual unsigned ThreadProc();

private:
  void ConsumeRequestQueue(DeferredRequestQueue &);
  void CreateBufferRequested(BufferCreationRequest &);
  void CreateStructuredBufferRequested(StructuredBufferCreationRequest &);
  void CreateDeferredTextureCopyRequested(
      BSGraphics::DeferredTextureCopyInfo *__restrict);
  void CreateSRVRequested(BSGraphics::Buffer *__restrict);
  void CreateUAVRequested(BSGraphics::Buffer *__restrict);
  void CreateSRVRequested(BSGraphics::Texture *__restrict);
};
struct DeferredRequestQueue {
  BSD3DResourceCreator::Request *pHead;
  BSD3DResourceCreator::Request **ppTail;
  DeferredRequestQueue() : pHead(0), ppTail(&pHead) {}
};
extern void *BSTLocklessQueue_PtrMultiProdCons_Next_ResourceToEscalatePriority(void *);
extern void EscalateRequest(void *, DeferredRequestQueue &);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority(void *, void *);
extern void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void *, void *);
// src: PC_PDB_2019 0x141d49fa0
unsigned BSD3DResourceCreator::ThreadProc() {
  while (bRunThread) {
    WaitForSingleObjectEx(RequestAdded.event, ~0ul, false);
    pDeviceProxy = BSGraphics_pDevice;
    DeferredRequestQueue pdeferredRequestQueue;
    ConsumeRequestQueue(pdeferredRequestQueue);
    while (pdeferredRequestQueue.pHead) {
      void *escalation = BSTLocklessQueue_PtrMultiProdCons_Next_ResourceToEscalatePriority(EscalatedResourceQueue.active);
      if (escalation) {
        ConsumeRequestQueue(pdeferredRequestQueue);
        EscalateRequest(escalation, pdeferredRequestQueue);
        BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority(EscalatedResourceQueue.recycled, escalation);
      }
      Request *request = pdeferredRequestQueue.pHead;
      pdeferredRequestQueue.pHead = request->pNext;
      switch (request->type) {
      case Request::CreateBuffer:
        CreateBufferRequested(
            reinterpret_cast<BufferCreationRequest &>(request->data));
        break;
      case Request::CreateTexture: {
        BSGraphics::Texture *texture = request->data.texture.pTexture;
        if (texture->uiRefCount > 1) {
          while (BSGraphics_PresentBarrier)
            Sleep(1);
          pDeviceProxy->methods->CreateTexture2D(
              pDeviceProxy, request->data.texture.pDesc,
              request->data.texture.pInitialData, &texture->pTexture);
          BSGraphics::RegisterD3DTexture(texture->pTexture);
        }
        _InterlockedDecrement(&texture->uiPendingRequests);
        BSGraphics_gRenderer.DecRef(texture);
        break;
      }
      case Request::CreateStructuredBuffer:
        CreateStructuredBufferRequested(
            reinterpret_cast<StructuredBufferCreationRequest &>(request->data));
        break;
      case Request::DeferredCopy:
        CreateDeferredTextureCopyRequested(request->data.pCopy);
        break;
      case Request::BufferSRV:
        CreateSRVRequested(request->data.pBuffer);
        break;
      case Request::BufferUAV:
        CreateUAVRequested(request->data.pBuffer);
        break;
      case Request::TextureSRV:
        CreateSRVRequested(request->data.texture.pTexture);
        break;
      case Request::TextureView: {
        BSGraphics::Texture *texture = request->data.texture.pTexture;
        if (!texture->pSRView && texture->uiRefCount > 1) {
          while (BSGraphics_PresentBarrier)
            Sleep(1);
          pDeviceProxy->methods->CreateShaderResourceView(
              pDeviceProxy, texture->pTexture, 0, &texture->pSRView);
        }
        _InterlockedDecrement(&texture->uiPendingRequests);
        BSGraphics_gRenderer.DecRef(texture);
        break;
      }
      }
      if (request->pEvent)
        SetEvent(request->pEvent->event);
      BSTLocklessQueue_PtrMultiProdCons_Add_Request(ResourceRequestQueue.recycled, request);
      ReleaseSemaphore(RequestAvailable, 1, 0);
    }
  }
  bActive = false;
  return 0;
}
}   // namespace ns_BSD3DResourceCreator_ThreadProc

// @f4 0x141d4a270  bsgraphics/win32/BSD3DResourceCreator.cpp:1481
namespace ns_BSD3DResourceCreator_GetRequest {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_Request(uint64_t);

uint64_t BSD3DResourceCreator_GetRequest(uint64_t self, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x99148);
    static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value1), static_cast<DWORD>((static_cast<uint32_t>(arg2) | 0xffffffffu))));
    return BSTLocklessQueue_PtrMultiProdCons_Next_Request(self + 0x48300);
}
}   // namespace ns_BSD3DResourceCreator_GetRequest

// @f4 0x141d4a2a0  bsgraphics/win32/BSD3DResourceCreator.cpp:1332
namespace ns_BSD3DResourceCreator_ConsumeRequestQueue {
// src: PC_PDB_2019 0x141d4a2a0

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);
extern "C" __declspec(dllimport) unsigned long __stdcall SetEvent(void* handle);

extern "C" volatile int BSGraphics_PresentBarrier;

namespace BSGraphics
{
    class Buffer;
    class Texture;
    struct ImmutableConstantBuffer;
    class StructuredBuffer;
    struct DeferredTextureCopyInfo;
}

namespace BSTLocklessQueue
{
    template <class T, unsigned N, unsigned M>
    struct PtrMultiProdCons
    {
        T* Next();
        void Add(T* item);
    };
}

struct DeferredRequestQueue;

struct BSD3DResourceCreator
{
    struct RefCounted
    {
        virtual void first() = 0;
        virtual void second() = 0;
        virtual void Release() = 0;
    };

    struct ViewPair
    {
        RefCounted* srv;
        unsigned char reserved0[8];
        RefCounted* uav;
    };

    struct EventFlag
    {
        void* handle;
    };

    struct BufferCreationRequest
    {
        unsigned char reserved[0x18];
    };

    struct Request
    {
        unsigned int type;
        unsigned char reserved0[4];
        EventFlag* eventFlag;
        Request* next;
        union
        {
            void* resource;
            ViewPair* views;
            BufferCreationRequest creation;
        } data;
    };

private:
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& request);
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ReleaseImmutableConstantBufferRequested(BSGraphics::ImmutableConstantBuffer* __restrict pBuffer);
    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict pBuffer);
    void ReleaseTextureRequested(BSGraphics::Texture* __restrict pTexture);
    void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* __restrict pCopy);
    static void ReleaseSRVRequested(BSGraphics::Buffer* __restrict pBuffer);
    static void ReleaseUAVRequested(BSGraphics::Buffer* __restrict pBuffer);
    void ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue);

public:
    char reserved0[0x38100];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestQueue;
    char reserved1[0x48300 - 0x38100 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> requestPool;
    char reserved2[0x99148 - 0x48300 - sizeof(BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1>)];
    void* requestAvailable;
    char reserved3[0x400];
};

struct DeferredRequestQueue
{
    BSD3DResourceCreator::Request* pdeferredRequestHead;
    BSD3DResourceCreator::Request** ppdeferredRequestTail;
};

static_assert(offsetof(BSD3DResourceCreator, requestQueue) == 0x38100, "request queue offset");
static_assert(offsetof(BSD3DResourceCreator, requestPool) == 0x48300, "request pool offset");
static_assert(offsetof(BSD3DResourceCreator, requestAvailable) == 0x99148, "semaphore offset");
static_assert(offsetof(BSD3DResourceCreator::Request, eventFlag) == 8, "event flag offset");
static_assert(offsetof(BSD3DResourceCreator::Request, next) == 0x10, "next offset");
static_assert(offsetof(BSD3DResourceCreator::Request, data) == 0x18, "data offset");

void BSD3DResourceCreator::ConsumeRequestQueue(DeferredRequestQueue& apDeferredRequestQueue)
{
    while (Request* request = requestQueue.Next())
    {
        switch (request->type)
        {
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            *apDeferredRequestQueue.ppdeferredRequestTail = request;
            apDeferredRequestQueue.ppdeferredRequestTail = &request->next;
            request->next = 0;
            continue;
        case 1:
            CreateImmutableConstantBufferRequested(request->data.creation);
            break;
        case 9:
            ReleaseBufferRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 10:
            ReleaseImmutableConstantBufferRequested(static_cast<BSGraphics::ImmutableConstantBuffer*>(request->data.resource));
            break;
        case 11:
            ReleaseStructuredBufferRequested(static_cast<BSGraphics::StructuredBuffer*>(request->data.resource));
            break;
        case 12:
            ReleaseTextureRequested(static_cast<BSGraphics::Texture*>(request->data.resource));
            break;
        case 13:
            ReleaseDeferredTextureCopy(static_cast<BSGraphics::DeferredTextureCopyInfo*>(request->data.resource));
            break;
        case 14:
            ReleaseSRVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 15:
            ReleaseUAVRequested(static_cast<BSGraphics::Buffer*>(request->data.resource));
            break;
        case 16:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->srv->Release();
            views->srv = 0;
            break;
        }
        case 17:
        {
            ViewPair* views = request->data.views;
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            views->uav->Release();
            views->uav = 0;
            break;
        }
        default:
            break;
        }

        if (request->eventFlag)
            SetEvent(request->eventFlag->handle);
        requestPool.Add(request);
        ReleaseSemaphore(requestAvailable, 1, 0);
    }
}
}   // namespace ns_BSD3DResourceCreator_ConsumeRequestQueue

// @f4 0x141d4a4c0  bsgraphics/win32/BSD3DResourceCreator.cpp:1492
namespace ns_BSD3DResourceCreator_AddRequestToQueue {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Add_Request(uint64_t);

uint32_t BSD3DResourceCreator_AddRequestToQueue(uint64_t self)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_Request((self + 0x38100));
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x99150);
    return static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value2)));
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToQueue

// @f4 0x141d4a4f0  bsgraphics/win32/BSD3DResourceCreator.cpp:1502
namespace ns_BSD3DResourceCreator_CreateBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 0x141d4a4f0 (function name, parameter and the local)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and layout of the stand-in types; untouched
// ranges are gaps named by their offset)

struct _GUID;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

// src: PDB 1.10.155 (enumeration D3D11_USAGE)
enum D3D11_USAGE
{
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_IMMUTABLE = 1,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

// src: PDB 1.10.155 (enumeration D3D11_BIND_FLAG: the enumerators the code passes)
enum D3D11_BIND_FLAG
{
    D3D11_BIND_VERTEX_BUFFER = 1,
    D3D11_BIND_INDEX_BUFFER = 2,
    D3D11_BIND_SHADER_RESOURCE = 8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

// src: PDB 1.10.155 (enumerations D3D11_CPU_ACCESS_FLAG and D3D11_RESOURCE_MISC_FLAG: the enumerators the
// code passes)
enum D3D11_CPU_ACCESS_FLAG
{
    D3D11_CPU_ACCESS_WRITE = 0x10000
};
enum D3D11_RESOURCE_MISC_FLAG
{
    D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS = 0x20
};

// src: PDB 1.10.155 (struct D3D11_SUBRESOURCE_DATA, the size, 0x10)
struct D3D11_SUBRESOURCE_DATA
{
    const void* pSysMem;
    unsigned int SysMemPitch;
    unsigned int SysMemSlicePitch;
};

// src: PDB 1.10.155 (struct D3D11_BUFFER_DESC, the size, 0x18)
struct D3D11_BUFFER_DESC
{
    unsigned int ByteWidth;
    D3D11_USAGE Usage;
    unsigned int BindFlags;
    unsigned int CPUAccessFlags;
    unsigned int MiscFlags;
    unsigned int StructureByteStride;
};

// src: PDB 1.10.155 (struct ID3D11Device: virtual slots 0 to 3, the size, 0x8)
struct ID3D11Device
{
    virtual long QueryInterface(const _GUID& arGuid, void** apObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* apDesc, const D3D11_SUBRESOURCE_DATA* apInitialData,
                              ID3D11Buffer** appBufferCreated);
};

// src: PDB 1.10.155 (the class template, from its instance BSTAtomicValue<unsigned int>, the constructor,
// Decrement and its parameter names; the size, 0x4)
template <class T0>
class BSTAtomicValue
{
public:
    BSTAtomicValue(T0 aValue) : Value(aValue) {}

    unsigned int Decrement();

    T0 Value;
};

// src: PDB 1.10.155 (kept copy 0x140369d90)
template <>
inline unsigned int BSTAtomicValue<unsigned int>::Decrement()
{
    return _InterlockedDecrement((long*)&Value);
}

// src: PDB 1.10.155 (the constructor, Sleep and its member at its offset, the size, 0x4)
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

// src: PDB 1.10.155 (member, Lock and Unlock): a private stand-in because the shared header declares
// only the lock word (flag-only header)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            sleeper.Sleep();
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (base, the size, 0x50; virtual slots 0 and 1)
class BSThread
{
public:
    BSThread(const BSThread&);
    BSThread();
    BSThread& operator=(const BSThread&);

    virtual ~BSThread();
    virtual unsigned int ThreadProc();

    unsigned char unknown008[0x48];
};

namespace BSGraphics
{
    struct ImmutableConstantBuffer;

    // src: PDB 1.10.155 (members, the size, 0x50)
    class Buffer
    {
    public:
        Buffer();

        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire;
        BSTAtomicValue<unsigned int> UAVAcquire;
        BSTAtomicValue<unsigned int> PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
        unsigned char unknown04f;
    };

    // src: PDB 1.10.155 (base class BSGraphics::Buffer; the copies are for DecRef's call site)
    class VertexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class IndexBuffer : public Buffer
    {
    };
    // src: PDB 1.10.155 (base class BSGraphics::Buffer)
    class ByteBuffer : public Buffer
    {
    };

    // src: PDB 1.10.155 (members used, DecRef with its parameters, the size, 0x25d0)
    class Renderer
    {
    public:
        void DecRef(VertexBuffer* apVB);
        void DecRef(IndexBuffer* apIB);
        void DecRef(ByteBuffer* apBuffer);

        unsigned char unknown000[0x25d0];
    };
}

extern volatile unsigned int BSGraphics_PresentBarrier;  // BSGraphics::PresentBarrier (src: PDB 1.10.155)

// src: PDB 1.10.155 (the anonymous-namespace class DeviceProxy, operator-> and member pDevice, size 0x8; the
// global is read through its placeholder because the shared map does not name it)
namespace
{
    // src: PDB 1.10.155 (class DeviceProxy)
    class DeviceProxy
    {
    public:
        ID3D11Device* operator->() const
        {
            while (BSGraphics_PresentBarrier != 0)
            {
                Sleep(1);
            }
            return pDevice;
        }

        ID3D11Device* pDevice;
    };
}
extern DeviceProxy pDeviceProxy;  // pDeviceProxy (src: PDB 1.10.155)
extern BSGraphics::Renderer BSGraphics_gRenderer;    // BSGraphics::gRenderer (src: PDB 1.10.155)

// src: PDB 1.10.155 (base, the nested BufferAllocator with AllocateFor and its parameter, the nested
// BufferCreationRequest and the enumeration ResourceType, virtual slots 0 and 1, the members used at
// their offsets, the size, 0x99180; untouched ranges are gaps named by their offset)
class BSD3DResourceCreator : public BSThread
{
public:
    enum ResourceType
    {
        VertexBuffer = 0,
        IndexBuffer = 1,
        ByteBuffer = 2,
        ImmutableConstantBuffer = 3,
        DynamicVertexBuffer = 4
    };

    struct BufferCreationRequest
    {
        // src: PDB 1.10.155 (the overlay of pBufferToProcess and pImmutableConstantBufferToProcess, size 8: the member this function uses and a gap at the overlay's size)
        union
        {
            BSGraphics::Buffer* pBufferToProcess;
            unsigned char unknown000[0x8];
        };
        ResourceType TypeToCreate;
        unsigned int DataSize;
        bool bBypassHeap;
        unsigned char unknown011[0x7];
    };

    class BufferAllocator
    {
    public:
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);

        unsigned char unknown000[0x9c8];
    };

    BSD3DResourceCreator();

    virtual ~BSD3DResourceCreator();

    void CreateBufferRequested(BufferCreationRequest& arRequestData);

    unsigned char unknown050[0x990d0];
    BufferAllocator* pBufferAllocator;     // 99120
    BSEventFlag* pEventFlagsA;             // 99128
    BSGraphics::Buffer* pIssueCopyHead;    // 99130
    BSGraphics::Buffer** ppIssueCopyTail;  // 99138
    unsigned char unknown99140[0x20];
    BSNonReentrantSpinLock IssueCopyLock;  // 99160
    unsigned char unknown99164[0x1c];
};

// src: PC_PDB_2019 0x141d4a4f0
void BSD3DResourceCreator::CreateBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::Buffer* pBuffer = arRequestData.pBufferToProcess;  // Q14: the buffer pointer, kept for the bytes (the PDB lists no such local; reading the member at each use the target DIFFERS, 475 B against 479)

    if (pBuffer->uiRefCount > 1)
    {
        if (arRequestData.TypeToCreate == DynamicVertexBuffer || arRequestData.bBypassHeap ||
            !pBufferAllocator->AllocateFor(pBuffer))
        {
            D3D11_BUFFER_DESC bufferdesc = {};
            bufferdesc.ByteWidth = pBuffer->uiMaxDataSize;
            switch (arRequestData.TypeToCreate)
            {
            case VertexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case IndexBuffer:
                bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE |
                                       D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case ByteBuffer:
                bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
                bufferdesc.Usage = D3D11_USAGE_DEFAULT;
                bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
                break;
            case DynamicVertexBuffer:
                bufferdesc.Usage = D3D11_USAGE_DYNAMIC;
                bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
                bufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
                break;
            }

            pDeviceProxy->CreateBuffer(&bufferdesc, 0, &pBuffer->pBuffer);
        }

        if (pBuffer->pData)
        {
            _InterlockedIncrement(&pBuffer->uiRefCount);
            {
                BSAutoLock<BSNonReentrantSpinLock> autoLock(IssueCopyLock);
                *ppIssueCopyTail = pBuffer;
                ppIssueCopyTail = &pBuffer->pNext;
                pBuffer->pNext = 0;
            }
        }
    }

    pBuffer->PendingRequests.Decrement();
    switch (arRequestData.TypeToCreate)
    {
    case VertexBuffer:
    case DynamicVertexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::VertexBuffer*>(pBuffer));
    case IndexBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::IndexBuffer*>(pBuffer));
    case ByteBuffer:
        return BSGraphics_gRenderer.DecRef(static_cast<BSGraphics::ByteBuffer*>(pBuffer));
    }
}
}   // namespace ns_BSD3DResourceCreator_CreateBufferRequested

// @f4 0x141d4a6e0  bsgraphics/win32/BSD3DResourceCreator.cpp:1586
namespace ns_BSD3DResourceCreator_CreateImmutableConstantBufferRequested {
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence
extern ID3D11Device* pDeviceProxy;   // pDeviceProxy (anonymous namespace)
extern volatile int BSGraphics_PresentBarrier;             // meaning unknown: device calls wait while it is set


class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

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


template <> struct BSTAtomicValue<unsigned int>
{
    BSTAtomicValue() : value(0) {}

    unsigned int value;   // name is a guess
};

template <> struct BSTAtomicValue<unsigned __int64>
{
    BSTAtomicValue() : value(0) {}

    unsigned __int64 value;   // name is a guess
};


namespace BSGraphics
{
    class Texture;
    class Buffer;
    struct DeferredTextureCopyInfo;
    struct ResourceCacheAllocator;

    class StructuredBuffer;

    struct ImmutableConstantBuffer
    {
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
        void Deallocate(void* pMemory);
    };
}

namespace BSGraphics
{
    template <class T> class ResourceCache
    {
    public:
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

    struct StructuredBufferCreationRequest
    {
        BSGraphics::StructuredBuffer* pBufferToProcess;
        void* pSrcData;
        unsigned int ElementSize;
        unsigned int ElementCount;
        bool CreateUAV;
        bool CPUReadback;
        bool Dynamic;
    };

    struct Request
    {
        unsigned int uiRequestKind;             // name is a guess: 1 constant buffer, 2 structured buffer
        BSEventFlag* pEventToSignal;            // name is a guess
        uint64_t uiUnknown10;                   // meaning unknown
        union
        {
            BufferCreationRequest kBufferRequest;                       // name is a guess
            StructuredBufferCreationRequest kStructuredBufferRequest;   // name is a guess
        };
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator;


private:
    virtual unsigned int ThreadProc();
    void CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData);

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

// src: PC_PDB_2019 0x141d4a6e0
void BSD3DResourceCreator::CreateImmutableConstantBufferRequested(BufferCreationRequest& arRequestData)
{
    BSGraphics::ImmutableConstantBuffer* pBuffer = arRequestData.pImmutableConstantBufferToProcess;
    if (pBuffer->RefCount > 1)
    {
        D3D11_BUFFER_DESC desc;
        desc.Usage = D3D11_USAGE_IMMUTABLE;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;
        desc.StructureByteStride = 0;
        desc.ByteWidth = arRequestData.DataSize;

        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = pBuffer->pSrcData;
        srd.SysMemPitch = arRequestData.DataSize;

        while (BSGraphics_PresentBarrier)
            Sleep(1);
        pDeviceProxy->CreateBuffer(&desc, &srd, &pBuffer->pBuffer);
    }

    MemoryManager::GetSingleton().Deallocate(pBuffer->pSrcData, false);
    _InterlockedDecrement(&pBuffer->PendingRequests.value);
    if (_InterlockedDecrement(&pBuffer->RefCount) == 0)
    {
        pBuffer->pSrcData = NULL;
        ID3D11Buffer* pD3DBuffer = pBuffer->pBuffer;
        if (pD3DBuffer)
        {
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            pD3DBuffer->Release();
            pBuffer->pBuffer = NULL;
        }
        typedef BSSmallBlockAllocatorUtil::TLockingUserPool<sizeof(BSGraphics::ImmutableConstantBuffer), BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
        static_cast<Pool*>(ImmutableConstantBufferCache.pPool)->Deallocate(pBuffer);
    }
    else
    {
        pBuffer->pSrcData = NULL;
    }
}

static_assert(offsetof(BSD3DResourceCreator, ImmutableConstantBufferCache) == 626760, "ImmutableConstantBufferCache offset");
static_assert(sizeof(BSGraphics::ImmutableConstantBuffer) == 32, "ImmutableConstantBuffer size");
}   // namespace ns_BSD3DResourceCreator_CreateImmutableConstantBufferRequested

// @f4 0x141d4a800  bsgraphics/win32/BSD3DResourceCreator.cpp:1622
namespace ns_BSD3DResourceCreator_CreateStructuredBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

enum D3D11_USAGE {
    D3D11_USAGE_DEFAULT = 0,
    D3D11_USAGE_DYNAMIC = 2,
    D3D11_USAGE_STAGING = 3
};

enum D3D11_BIND_FLAG {
    D3D11_BIND_SHADER_RESOURCE = 0x8,
    D3D11_BIND_UNORDERED_ACCESS = 0x80
};

enum D3D11_CPU_ACCESS_FLAG {
    D3D11_CPU_ACCESS_WRITE = 0x10000,
    D3D11_CPU_ACCESS_READ = 0x20000
};

enum D3D11_RESOURCE_MISC_FLAG {
    D3D11_RESOURCE_MISC_BUFFER_STRUCTURED = 0x40
};

struct D3D11_BUFFER_DESC {
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct D3D11_SUBRESOURCE_DATA {
    const void* pSysMem;
    uint32_t SysMemPitch;
    uint32_t SysMemSlicePitch;
};

struct D3D11_SHADER_RESOURCE_VIEW_DESC;
struct D3D11_UNORDERED_ACCESS_VIEW_DESC;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
struct ID3D11UnorderedAccessView;

struct ID3D11Device {
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
    virtual long CreateBuffer(const D3D11_BUFFER_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pInitialData, ID3D11Buffer** ppBuffer) = 0;
    virtual void CreateTexture1D() = 0;
    virtual void CreateTexture2D() = 0;
    virtual void CreateTexture3D() = 0;
    virtual long CreateShaderResourceView(ID3D11Buffer* pResource, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppSRView) = 0;
    virtual long CreateUnorderedAccessView(ID3D11Buffer* pResource, const D3D11_UNORDERED_ACCESS_VIEW_DESC* pDesc, ID3D11UnorderedAccessView** ppUAView) = 0;
};

struct StructuredBuffer {
    ID3D11Buffer* d3dBuffer;
    ID3D11ShaderResourceView* srv;
    ID3D11UnorderedAccessView* uav;
    ID3D11Buffer* stagingBuffer;
    uint8_t pad20[0x10];
    long pendingCount;
    uint32_t pad34;
    uint32_t refCount;
};

struct CreateComputeBufferData {
    StructuredBuffer* buffer;
    void* initialData;
    uint32_t elementSize;
    uint32_t elementCount;
    bool createUAV;
    bool createStaging;
    bool isDynamic;
};

extern volatile uint32_t BSGraphics_PresentBarrier;
extern ID3D11Device* pDeviceProxy;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint8_t BSGraphics_gRenderer;

extern void MemoryManager_UpdateInitState(MemoryManager* mgr, uint32_t* state);
extern void BSGraphics_Renderer_DecRef_StructuredBuffer(void* mgr, StructuredBuffer* buffer);

static ID3D11Device* GetD3DDevice() {
    while (BSGraphics_PresentBarrier != 0) {
        Sleep(1);
    }
    return pDeviceProxy;
}

static MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

namespace BSGraphics {

// Creates a D3D11 structured buffer, optional UAV, SRV, and optional staging buffer, then frees initial data and
// releases the creation reference.  // src: reasoned name
void CreateStructuredBuffer(void*, CreateComputeBufferData* arRequestData) {
    StructuredBuffer* buffer = arRequestData->buffer;
    if (buffer->refCount > 1) {
        D3D11_BUFFER_DESC desc;
        desc.ByteWidth = arRequestData->elementCount * arRequestData->elementSize;
        desc.Usage = arRequestData->isDynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
        desc.BindFlags = (arRequestData->createUAV ? D3D11_BIND_UNORDERED_ACCESS : 0u) | D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = arRequestData->isDynamic ? D3D11_CPU_ACCESS_WRITE : 0u;
        desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        desc.StructureByteStride = arRequestData->elementSize;

        D3D11_SUBRESOURCE_DATA srd;
        srd.pSysMem = arRequestData->initialData;

        GetD3DDevice()->CreateBuffer(&desc, arRequestData->initialData ? &srd : 0, &buffer->d3dBuffer);

        if (arRequestData->createUAV) {
            GetD3DDevice()->CreateUnorderedAccessView(buffer->d3dBuffer, 0, &buffer->uav);
        }

        GetD3DDevice()->CreateShaderResourceView(buffer->d3dBuffer, 0, &buffer->srv);

        if (arRequestData->createStaging) {
            D3D11_BUFFER_DESC readbackdesc;
            readbackdesc.ByteWidth = arRequestData->elementCount * arRequestData->elementSize;
            readbackdesc.Usage = D3D11_USAGE_STAGING;
            readbackdesc.BindFlags = 0u;
            readbackdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;
            readbackdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
            readbackdesc.StructureByteStride = arRequestData->elementSize;
            GetD3DDevice()->CreateBuffer(&readbackdesc, 0, &buffer->stagingBuffer);
        }
    }

    void* initialData = arRequestData->initialData;
    GetMemoryManager()->Deallocate(initialData, false);
    _InterlockedDecrement(&buffer->pendingCount);
    BSGraphics_Renderer_DecRef_StructuredBuffer(&BSGraphics_gRenderer, buffer);
}

}
}   // namespace ns_BSD3DResourceCreator_CreateStructuredBufferRequested

// @f4 0x141d4aa10  bsgraphics/win32/BSD3DResourceCreator.cpp:1661
namespace ns_BSD3DResourceCreator_CreateTextureRequested {
extern "C" void* imp_Sleep;
extern "C" volatile int BSGraphics_PresentBarrier;
extern "C" void* pDeviceProxy;
extern "C" char BSGraphics_gRenderer;
extern "C" void BSGraphics_RegisterD3DTexture(void* ptr);
extern "C" void BSGraphics_Renderer_DecRef_Texture(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    volatile long refCount30;
    uint32_t unk34;
};

struct Cls_b {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSD3DResourceCreator_CreateTextureRequested(Cls_b* self, Cls_b* arRequestData)
{
    Cls* rdi = static_cast<Cls*>(arRequestData->unk00);
    if (rdi->unk34 > 1) {
        int eax = BSGraphics_PresentBarrier;
        if (eax != 0) {
            do {
                reinterpret_cast<void(__stdcall*)(unsigned long)>(imp_Sleep)(1);
                eax = BSGraphics_PresentBarrier;
            } while (eax != 0);
        }
        void** vtbl = *reinterpret_cast<void***>(pDeviceProxy);
        reinterpret_cast<void(*)(void*, void*, void*, void*)>(vtbl[5])(pDeviceProxy, arRequestData->unk10, arRequestData->unk08, &rdi->unk08);
        BSGraphics_RegisterD3DTexture(rdi->unk08);
    }
    _InterlockedDecrement(&rdi->refCount30);
    BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, rdi);
}
}   // namespace ns_BSD3DResourceCreator_CreateTextureRequested

// @f4 0x141d4aaa0  bsgraphics/win32/BSD3DResourceCreator.cpp:1675
namespace ns_BSD3DResourceCreator_CreateDeferredTextureCopyRequested {
// src: PC_PDB_2019 0x141d4aaa0 BSD3DResourceCreator::CreateDeferredTextureCopyRequested
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
struct DXGI_SAMPLE_DESC { unsigned int Count; unsigned int Quality; };
struct D3D11_TEXTURE2D_DESC {
  unsigned int Width, Height, MipLevels, ArraySize, Format;
  DXGI_SAMPLE_DESC SampleDesc;
  unsigned int Usage, BindFlags, CPUAccessFlags, MiscFlags;
};
struct D3D11_TEX2D_SRV { unsigned int MostDetailedMip; unsigned int MipLevels; };
struct D3D11_SHADER_RESOURCE_VIEW_DESC {
  unsigned int Format;
  unsigned int ViewDimension;
  union { D3D11_TEX2D_SRV Texture2D; unsigned int pad[4]; };
};
struct D3D11_SUBRESOURCE_DATA;
struct ID3D11Texture2D;
struct ID3D11ShaderResourceView;
struct ID3D11Device {
  virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3(); virtual void VSlot4();
  virtual long CreateTexture2D(const D3D11_TEXTURE2D_DESC* pDesc, const D3D11_SUBRESOURCE_DATA* pData, ID3D11Texture2D** ppTex);
  virtual void VSlot6();
  virtual long CreateShaderResourceView(ID3D11Texture2D* pRes, const D3D11_SHADER_RESOURCE_VIEW_DESC* pDesc, ID3D11ShaderResourceView** ppView);
};
extern ID3D11Device* pDeviceProxy;  // src: reasoned (D3D device)
extern volatile int BSGraphics_PresentBarrier;   // src: reasoned (device lock flag)
namespace BSGraphics {
struct Texture {
  char pad0[0x28];
  unsigned short uiHeight;
  unsigned short uiWidth;
  unsigned char ucMipCount;
  unsigned char ucFormat;
  char pad2e[2];
  volatile long iRefCount;
  unsigned int uiState;
};
struct DeferredTextureCopyInfo {
  Texture* pOriginalTexture;
  ID3D11Texture2D* pNewTexture2D;
  ID3D11ShaderResourceView* pNewSRView;
  D3D11_SUBRESOURCE_DATA* pSubResourceData;
  unsigned int DegradeLevel;
};
}
void BSGraphics_RegisterD3DTexture(ID3D11Texture2D* t);
void BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics(void* queue, BSGraphics::DeferredTextureCopyInfo* p);
class BSD3DResourceCreator {
public:
  void CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo);
  void ReleaseDeferredTextureCopy(BSGraphics::DeferredTextureCopyInfo* p);
  char pad0[0x58f00];
  char DeferredTextureCopyQueue[0x100];
};
void BSD3DResourceCreator_ReleaseDeferredTextureCopy(BSD3DResourceCreator* self, BSGraphics::DeferredTextureCopyInfo* p);

static inline void WaitForDevice() { while (BSGraphics_PresentBarrier) Sleep(1); }

void BSD3DResourceCreator::CreateDeferredTextureCopyRequested(BSGraphics::DeferredTextureCopyInfo* apDeferredTextureCopyInfo)
{
  if (apDeferredTextureCopyInfo->pOriginalTexture->uiState > 1) {
    BSGraphics::Texture* pTex = apDeferredTextureCopyInfo->pOriginalTexture;
    D3D11_TEXTURE2D_DESC desc;
    desc.Width = pTex->uiWidth >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.Height = pTex->uiHeight >> apDeferredTextureCopyInfo->DegradeLevel;
    desc.MipLevels = pTex->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    desc.ArraySize = 1;
    desc.Format = pTex->ucFormat;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = 0;
    desc.BindFlags = 8;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    WaitForDevice();
    pDeviceProxy->CreateTexture2D(&desc, apDeferredTextureCopyInfo->pSubResourceData, &apDeferredTextureCopyInfo->pNewTexture2D);
    apDeferredTextureCopyInfo->pSubResourceData = 0;
    BSGraphics_RegisterD3DTexture(apDeferredTextureCopyInfo->pNewTexture2D);
    D3D11_SHADER_RESOURCE_VIEW_DESC SRVDesc;
    memset(&SRVDesc, 0, sizeof(SRVDesc));
    SRVDesc.Format = apDeferredTextureCopyInfo->pOriginalTexture->ucFormat;
    SRVDesc.ViewDimension = 4;
    SRVDesc.Texture2D.MipLevels = apDeferredTextureCopyInfo->pOriginalTexture->ucMipCount - apDeferredTextureCopyInfo->DegradeLevel;
    WaitForDevice();
    pDeviceProxy->CreateShaderResourceView(apDeferredTextureCopyInfo->pNewTexture2D, &SRVDesc, &apDeferredTextureCopyInfo->pNewSRView);
    BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics(DeferredTextureCopyQueue, apDeferredTextureCopyInfo);
    _InterlockedDecrement(&apDeferredTextureCopyInfo->pOriginalTexture->iRefCount);
  } else {
    BSD3DResourceCreator_ReleaseDeferredTextureCopy(this, apDeferredTextureCopyInfo);
  }
}
}   // namespace ns_BSD3DResourceCreator_CreateDeferredTextureCopyRequested

// @f4 0x141d4ac20  bsgraphics/win32/BSD3DResourceCreator.cpp:1721
namespace ns_BSD3DResourceCreator_CreateSRVRequested_Buffer {
class BSD3DResourceCreator;
// The argument object is a reference-counted task descriptor.
struct Buffer {
    void* ptr00;
    void* ptr08;
    void* ptr10;
    void* completion;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t count30;
    uint32_t unk34;
    uint32_t unk38;
    volatile long refs3c;
    uint32_t unk40;
    volatile long refs44;
    uint32_t count48;
};

// The 24-byte submission record handed to the sink.
struct SubmitRecord {
    uint32_t type;
    uint32_t subType;
    uint32_t countA;
    uint32_t countB;
    uint32_t flags;
    uint32_t reserved;
};

// A sink with a virtual submission entry point at vtable slot 7.  src: RTTI
struct ID3D11Device {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void CreateBuffer() = 0;
    virtual void CreateTexture1D() = 0;
    virtual void CreateTexture2D() = 0;
    virtual void CreateTexture3D() = 0;
    virtual void submit(void* source, SubmitRecord* record, void* completion) = 0;
};

extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" ID3D11Device* pDeviceProxy;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

void BSD3DResourceCreator_CreateSRVRequested(BSD3DResourceCreator* unused, Buffer* apBuffer)
{
    (void)unused;
    _InterlockedIncrement(&apBuffer->refs3c);
    if (!apBuffer->completion) {
        SubmitRecord srvDesc = {};
        srvDesc.subType = 0xb;
        srvDesc.type = 0x27;
        srvDesc.countA = apBuffer->count48 >> 2;
        srvDesc.countB = apBuffer->count30 >> 2;
        srvDesc.flags = 1;

        while (BSGraphics_PresentBarrier)
            Sleep(1);

        pDeviceProxy->submit(apBuffer->ptr00, &srvDesc, &apBuffer->completion);
    }
    _InterlockedDecrement(&apBuffer->refs44);
}
}   // namespace ns_BSD3DResourceCreator_CreateSRVRequested_Buffer

// @f4 0x141d4ace0  bsgraphics/win32/BSD3DResourceCreator.cpp:1747
namespace ns_BSD3DResourceCreator_CreateUAVRequested_Buffer {
// src: PC_PDB_2019 0x141d4ace0

// Cross-thread spin flag (reloaded each iteration).
extern volatile int BSGraphics_PresentBarrier;
extern void** pDeviceProxy;

namespace BSGraphics {

class Buffer {
public:
    void* pBuffer;             // +0x00  ID3D11Buffer*
    void* pData;               // +0x08
    void* pNext;               // +0x10
    void* pShaderResource;     // +0x18
    void* pUnorderedAccess;    // +0x20
    void* pRequestEventToWait; // +0x28
    unsigned int uiMaxDataSize;    // +0x30
    unsigned int uiDataSize;       // +0x34
    unsigned int uiRefCount;       // +0x38
    volatile long SRAcquire;       // +0x3c
    volatile long UAVAcquire;      // +0x40
    volatile long PendingRequests; // +0x44
    unsigned int DataOffset;       // +0x48
};

}

struct D3D11_BUFFER_UAV_DESC_LOCAL {
    unsigned int FirstElement;
    unsigned int NumElements;
    unsigned int Flags;
};

struct D3D11_UAV_DESC_LOCAL {
    unsigned int Format;
    unsigned int ViewDimension;
    D3D11_BUFFER_UAV_DESC_LOCAL Buffer;
};

class BSD3DResourceCreator {
private:
    void CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer);
};

void BSD3DResourceCreator::CreateUAVRequested(BSGraphics::Buffer* __restrict apBuffer) {
    InterlockedIncrement(&apBuffer->UAVAcquire);
    if (!apBuffer->pUnorderedAccess) {
        D3D11_UAV_DESC_LOCAL desc = {};
        desc.ViewDimension = 1;
        desc.Format = 0x27;
        desc.Buffer.Flags = 1;
        desc.Buffer.FirstElement = apBuffer->DataOffset >> 2;
        desc.Buffer.NumElements = apBuffer->uiMaxDataSize >> 2;

        int flag = BSGraphics_PresentBarrier;
        while (flag) {
            Sleep(1);
            flag = BSGraphics_PresentBarrier;
        }

        void** proxy = pDeviceProxy;
        void** vtbl = (void**)proxy[0];
        ((void (*)(void*, void*, void*, void*))vtbl[8])(
            proxy, apBuffer->pBuffer, &desc, &apBuffer->pUnorderedAccess);
    }
    InterlockedDecrement(&apBuffer->PendingRequests);
}
}   // namespace ns_BSD3DResourceCreator_CreateUAVRequested_Buffer

// @f4 0x141d4ada0  bsgraphics/win32/BSD3DResourceCreator.cpp:1773
namespace ns_BSD3DResourceCreator_CreateSRVRequested_Texture {
namespace BSGraphics
{
class Texture;
class Renderer
{
public:
    void DecRef(Texture* texture);
};
}

struct Request
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
    uint8_t unk2d;
    uint8_t unk2e;
    uint8_t unk2f;
    long refCount;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c;
    uint8_t unk3d;
};

struct LocalSRVDesc
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateBuffer();
    virtual void CreateTexture1D();
    virtual void CreateTexture2D();
    virtual void CreateTexture3D();
    virtual void process(void* arg, LocalSRVDesc* desc, Request* request);
};

extern volatile int BSGraphics_PresentBarrier;
extern ID3D11Device* pDeviceProxy;
extern uint8_t BSGraphics_gRenderer;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

void BSGraphics_Renderer_DecRef_Texture(void* context, BSGraphics::Texture* texture);

class BSD3DResourceCreator
{
public:
    // src: PC_PDB_2019 0x141d4ada0
    void CreateSRVRequested(BSGraphics::Texture* apTexture);
};

void BSD3DResourceCreator::CreateSRVRequested(BSGraphics::Texture* apTexture)
{
    Request* request = (Request*)apTexture;
    if (request->unk00 == 0 && request->unk34 > 1)
    {
        LocalSRVDesc SRVDesc = {};
        SRVDesc.unk00 = request->unk2d;
        SRVDesc.unk04 = (request->unk2e & 1) ? 9 : 4;
        SRVDesc.unk0c = (uint32_t)((int)request->unk2c - (int)request->unk3d);

        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }

        pDeviceProxy->process(request->unk08, &SRVDesc, request);
    }
    _InterlockedDecrement(&request->refCount);
    BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, apTexture);
}
}   // namespace ns_BSD3DResourceCreator_CreateSRVRequested_Texture

// @f4 0x141d4ae50  bsgraphics/win32/BSD3DResourceCreator.cpp:1793
namespace ns_BSD3DResourceCreator_CreateUAVRequested_Texture {
class BSD3DResourceCreator;
struct Texture;
struct ID3D11Device;

struct Texture
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
    uint8_t pad18[0x18];
    int m30;
    uint32_t m34;
};

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void CreateBuffer();
    virtual void CreateTexture1D();
    virtual void CreateTexture2D();
    virtual void CreateTexture3D();
    virtual void CreateShaderResourceView();
    virtual void CreateUnorderedAccessView(void*, unsigned int, void*);
};

extern ID3D11Device* pDeviceProxy;
extern volatile int BSGraphics_PresentBarrier;
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DecRef_Texture(void*, Texture*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void BSD3DResourceCreator_CreateUAVRequested(BSD3DResourceCreator* apArg1, Texture* apTexture)
{
    if (apTexture->m10 == 0 && apTexture->m34 > 1)
    {
        int spin = BSGraphics_PresentBarrier;
        while (spin != 0)
        {
            Sleep(1);
            spin = BSGraphics_PresentBarrier;
        }
        pDeviceProxy->CreateUnorderedAccessView(apTexture->m8, 0, &apTexture->m10);
    }
    _InterlockedDecrement((long*)&apTexture->m30);
    BSGraphics_Renderer_DecRef_Texture(BSGraphics_gRenderer, apTexture);
}
}   // namespace ns_BSD3DResourceCreator_CreateUAVRequested_Texture

// @f4 0x141d4aed0  bsgraphics/win32/BSD3DResourceCreator.cpp:1810
namespace ns_BSD3DResourceCreator_ReleaseBufferRequested {
extern volatile int BSGraphics_PresentBarrier;   // nonzero while D3D objects must not be released

// Waits until releasing D3D objects is allowed, then releases and clears the pointer.
template <class T>
inline void SafeRelease(T*& object)
{
    if (object) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        object->Release();
        object = nullptr;
    }
}

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};


namespace BSGraphics {
    // src: PC_PDB_2019
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData;
        bool HeapAllocated;
        volatile bool PendingCopy;
    };

    struct ResourceCacheAllocator;
}


namespace BSSmallBlockAllocatorUtil {
    // src: PC_PDB_2019 (class name)
    template <unsigned int Size, class Allocator, class Lock>
    class TLockingUserPool {
    public:
        void Deallocate(void* block);
    };
}

// src: PC_PDB_2019 (field offsets of the members used here)
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        void DeallocateFor(BSGraphics::Buffer* __restrict buffer);
    };

private:
    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer);

    uint8_t unk00000[0x99040];
    // BufferCache (+0x99000) block pool
    BSSmallBlockAllocatorUtil::TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pBufferPool;
    uint8_t unk99048[0x99120 - 0x99048];
    BufferAllocator* pBufferAllocator;
};

// src: PC_PDB_2019 0x141d4aed0
void BSD3DResourceCreator::ReleaseBufferRequested(BSGraphics::Buffer* __restrict apBuffer)
{
    SafeRelease(apBuffer->pShaderResource);
    SafeRelease(apBuffer->pUnorderedAccess);
    if (void* data = apBuffer->pData) {
        MemoryManager::GetSingleton().Deallocate(data, false);
        apBuffer->pData = nullptr;
    }
    if (apBuffer->HeapAllocated) {
        pBufferAllocator->DeallocateFor(apBuffer);
    } else {
        SafeRelease(apBuffer->pBuffer);
    }
    pBufferPool->Deallocate(apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseBufferRequested

// @f4 0x141d4b010  bsgraphics/win32/BSD3DResourceCreator.cpp:1846
namespace ns_BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier; // non-zero while the resource is busy

struct IUnknown
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release(); // slot 2
};

struct Queue;

void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(Queue* queue, IUnknown** resource); // queues the slot

struct BSD3DResourceCreator
{
    void BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(IUnknown** resource);

    uint8_t          unk00000[0x99088];
    Queue* ImmutableConstantBufferCache_pAlloc; // 0x99088
};

// Releases the resource once it is no longer busy, then hands the empty slot to the queue.
void BSD3DResourceCreator::BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested(IUnknown** apBuffer)
{
    if (*apBuffer)
    {
        while (BSGraphics_PresentBarrier)
        {
            Sleep(1);
        }
        (*apBuffer)->Release();
        *apBuffer = NULL;
    }
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_32_BSGraphics(ImmutableConstantBufferCache_pAlloc, apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseImmutableConstantBufferRequested

// @f4 0x141d4b080  bsgraphics/win32/BSD3DResourceCreator.cpp:1862
namespace ns_BSD3DResourceCreator_ReleaseStructuredBufferRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile uint32_t BSGraphics_PresentBarrier;

struct IUnknown
{
    virtual long QueryInterface(const void* riid, void** ppvObject) = 0;
    virtual unsigned long AddRef() = 0;
    virtual unsigned long Release() = 0;
};

struct ID3D11Buffer : IUnknown {};
struct ID3D11ShaderResourceView : IUnknown {};
struct ID3D11UnorderedAccessView : IUnknown {};
struct ID3D11Query : IUnknown {};


namespace BSSmallBlockAllocatorUtil
{
    template <unsigned int BlockSize, class Allocator, class Lock>
    class TLockingUserPool
    {
    public:
        void Deallocate(void* ptr);
    };
}

namespace BSGraphics
{
    struct ResourceCacheAllocator;

    class StructuredBuffer
    {
    public:
        ID3D11Buffer* pBuffer;                       // 0x00
        ID3D11ShaderResourceView* pShaderResource;   // 0x08
        ID3D11UnorderedAccessView* pUnorderedAccess; // 0x10
        ID3D11Buffer* pReadBackBuffer;               // 0x18
        ID3D11Query* pQuery;                         // 0x20
        BSEventFlag* pRequestEventToWait;            // 0x28
        uint32_t PendingRequests;                    // 0x30
        uint32_t uiElements;                         // 0x34
        uint32_t uiRefCount;                         // 0x38
    };

    template <class T>
    struct ResourceCache
    {
        uint64_t field00;
        uint64_t field08;
        uint64_t field10;
        uint64_t field18;
        uint64_t field20;
        uint64_t field28;
        uint64_t field30;
        uint64_t field38;
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool; // 0x40
    };

    struct TextureCacheStorage
    {
        uint64_t slots[22];
    };
}

struct BSThreadBase
{
    uint64_t fields[10];
};

struct Request
{
    uint64_t words[11];
};

struct ResourceRequestQueueStorage
{
    Request items[4096];
    uint64_t metadata[128];
};

struct ResourceToEscalatePriority
{
    uint64_t words[10];
};

struct EscalatedResourceQueueStorage
{
    ResourceToEscalatePriority items[32];
};

struct DeferredTextureCopyQueueStorage
{
    void* items[32768];
    uint64_t metadata[32];
};

class BSD3DResourceCreator : public BSThreadBase
{
    BSGraphics::TextureCacheStorage TextureCache;                       // 0x00050
    ResourceRequestQueueStorage ResourceRequestQueue;                   // 0x00100
    EscalatedResourceQueueStorage EscalatedResourceQueue;               // 0x58500
    DeferredTextureCopyQueueStorage DeferredTextureCopyQueue;           // 0x58f00
    BSGraphics::ResourceCache<void> BufferCache;                        // 0x99000
    BSGraphics::ResourceCache<void> ImmutableConstantBufferCache;       // 0x99048
    BSGraphics::ResourceCache<BSGraphics::StructuredBuffer> StructuredBufferCache; // 0x99090

    void ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer);
};

// src: PC_PDB_2019 0x141d4b080
void BSD3DResourceCreator::ReleaseStructuredBufferRequested(BSGraphics::StructuredBuffer* __restrict apBuffer)
{
    if (apBuffer->pShaderResource)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
    if (apBuffer->pUnorderedAccess)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pUnorderedAccess->Release();
        apBuffer->pUnorderedAccess = 0;
    }
    if (apBuffer->pReadBackBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pReadBackBuffer->Release();
        apBuffer->pReadBackBuffer = 0;
    }
    if (apBuffer->pBuffer)
    {
        while (BSGraphics_PresentBarrier != 0)
        {
            Sleep(1);
        }
        apBuffer->pBuffer->Release();
        apBuffer->pBuffer = 0;
    }
    StructuredBufferCache.pPool->Deallocate(apBuffer);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseStructuredBufferRequested

// @f4 0x141d4b1a0  bsgraphics/win32/BSD3DResourceCreator.cpp:1894
namespace ns_BSD3DResourceCreator_ReleaseTextureRequested {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int BSGraphics_PresentBarrier;
extern char BSGraphics_gRenderer[];


// Minimal stand-in for the D3D11 device-child vtable: Release is the third entry.
struct IUnknown {
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

struct ID3D11Texture2D : IUnknown {};

namespace BSGraphics {

struct TextureStreamData;
struct ResourceCacheAllocator;

// Minimal stand-in for the texture header; only the leading field is used here.
struct TextureHeader {
    uint16_t usFormat;
};

class Texture {
public:
    IUnknown* pSRView;       // +0x00
    ID3D11Texture2D* pTexture2D;     // +0x08
    IUnknown* pUAView;       // +0x10
    TextureStreamData* pStreamData;  // +0x18
    uint8_t _pad0[0x08];             // +0x20
    TextureHeader Header;            // +0x28
};

void UnregisterD3DTexture(ID3D11Texture2D* pTexture);

class Renderer {
public:
    void DecRef(TextureStreamData* pStreamData);
};

} // namespace BSGraphics

namespace BSSmallBlockAllocatorUtil {

template <size_t Capacity, class Allocator, class Lock>
struct TLockingUserPool {
    void Deallocate(void* p);
};

} // namespace BSSmallBlockAllocatorUtil

class BSD3DResourceCreator {
    uint8_t _pad0[0x50];
    struct ResourceCacheTexture {
        uint8_t _pad1[0x40];
        BSSmallBlockAllocatorUtil::TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>* pPool;
    } TextureCache;

    void ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture);
};

// src: PC_PDB_2019 0x141d4b1a0
void BSD3DResourceCreator::ReleaseTextureRequested(BSGraphics::Texture* __restrict apTexture)
{
    if (apTexture->Header.usFormat != 0 && apTexture->pTexture2D != nullptr)
        BSGraphics::UnregisterD3DTexture(apTexture->pTexture2D);

    if (apTexture->pSRView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pSRView->Release();
        apTexture->pSRView = nullptr;
    }

    if (apTexture->pUAView != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pUAView->Release();
        apTexture->pUAView = nullptr;
    }

    if (apTexture->pTexture2D != nullptr) {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        apTexture->pTexture2D->Release();
        apTexture->pTexture2D = nullptr;
    }

    if (apTexture->pStreamData != nullptr)
        reinterpret_cast<BSGraphics::Renderer*>(&BSGraphics_gRenderer)->DecRef(apTexture->pStreamData);

    TextureCache.pPool->Deallocate(apTexture);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseTextureRequested

// @f4 0x141d4b2b0  bsgraphics/win32/BSD3DResourceCreator.cpp:1928
namespace ns_BSD3DResourceCreator_ReleaseDeferredTextureCopy {
extern "C" void BSGraphics_UnregisterD3DTexture(void* self);
extern "C" void BSGraphics_Renderer_DecRef_Texture(void* self, void* arg);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics(void* self, void* arg);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" uint8_t BSGraphics_gRenderer;

struct DeferredTextureCopyInfo {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct BSD3DResourceCreator {
    uint8_t unk00[0x99118];
    void* DeferredTextureCopyCache_pAlloc;
};

extern "C" void BSD3DResourceCreator_ReleaseDeferredTextureCopy(BSD3DResourceCreator* self, DeferredTextureCopyInfo* apDeferredTextureCopyInfo)
{
    if (apDeferredTextureCopyInfo->unk10 != nullptr) {
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(apDeferredTextureCopyInfo->unk10);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(apDeferredTextureCopyInfo->unk10);
        apDeferredTextureCopyInfo->unk10 = nullptr;
    }
    if (apDeferredTextureCopyInfo->unk08 != nullptr) {
        BSGraphics_UnregisterD3DTexture(apDeferredTextureCopyInfo->unk08);
        while (BSGraphics_PresentBarrier != 0) {
            Sleep(1);
        }
        void** vtbl = *reinterpret_cast<void***>(apDeferredTextureCopyInfo->unk08);
        reinterpret_cast<void(*)(void*)>(vtbl[2])(apDeferredTextureCopyInfo->unk08);
        apDeferredTextureCopyInfo->unk08 = nullptr;
    }
    BSGraphics_Renderer_DecRef_Texture(&BSGraphics_gRenderer, apDeferredTextureCopyInfo->unk00);
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_40_BSGraphics(self->DeferredTextureCopyCache_pAlloc, apDeferredTextureCopyInfo);
}
}   // namespace ns_BSD3DResourceCreator_ReleaseDeferredTextureCopy

// @f4 0x141d4b370  bsgraphics/win32/BSD3DResourceCreator.cpp:2007
namespace ns_BSD3DResourceCreator_FlushCommands {


namespace BSGraphics
{
    class Buffer
    {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        BSTAtomicValue<unsigned int> SRAcquire, UAVAcquire, PendingRequests;
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

namespace BSTLocklessQueue
{
    template<class T, int Capacity, int Flags> class PtrMultiProdCons
    {
    public:
        T* Next();
        void Add(T*);
        unsigned char queueStorage[0x10200];
    };
}

class BSD3DResourceCreator
{
    struct Request
    {
        unsigned int type;
        BSEventFlag* event;
        void* auxiliary;
        BSGraphics::Buffer* buffer;
    };
    unsigned char threadState[0x40];
    DWORD threadId;
    unsigned char resources[0x38100 - 0x44];
    BSTLocklessQueue::PtrMultiProdCons<Request, 8192, 1> queuedRequests, freeRequests;
    unsigned char caches[0x99140 - 0x58500];
    ID3D11Buffer* pCopyBuffer;
    HANDLE RequestAvailable, RequestAdded;
    unsigned __int64 CurrentEventFlagIndex;
    LONG IssueCopyLock;
    unsigned int CopyBufferPos;

    void ReleaseBufferRequested(BSGraphics::Buffer* __restrict);
    void FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext);
};

// src: PC_PDB_2019 0x141d4b370
void BSD3DResourceCreator::FlushCommands(BSGraphics::Buffer* apHead, ID3D11DeviceContext* apContext)
{
    if (!apHead)
        return;

    BSGraphics::Buffer* __restrict copy = apHead;
    D3D11_BOX box;
    box.top = 0;
    box.front = 0;
    box.bottom = 1;
    box.back = 1;

    while (copy) {
        unsigned int end = CopyBufferPos + apHead->uiDataSize;
        if (end >= 0x400000) {
            end = apHead->uiDataSize;
            CopyBufferPos = 0;
        }
        unsigned int start = CopyBufferPos;
        D3D11_MAPPED_SUBRESOURCE mappedData;
        apContext->Map(pCopyBuffer, 0, start ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
        do {
            memcpy_s(static_cast<char*>(mappedData.pData) + CopyBufferPos, apHead->uiDataSize, apHead->pData, apHead->uiDataSize);
            CopyBufferPos = end;
            apHead = apHead->pNext;
        } while (apHead && (end += apHead->uiDataSize) < 0x400000);
        apContext->Unmap(pCopyBuffer, 0);
        while (copy != apHead) {
            BSGraphics::Buffer* next = copy->pNext;

            box.left = start;
            start += copy->uiDataSize;
            copy->pNext = 0;
            box.right = start;
            apContext->CopySubresourceRegion(copy->pBuffer, 0, copy->DataOffset, 0, 0, pCopyBuffer, 0, &box);
            copy->PendingCopy = false;
            if (InterlockedDecrement(&copy->uiRefCount) == 0) {
                if (GetCurrentThreadId() != threadId) {
                    WaitForSingleObject(RequestAvailable, INFINITE);
                    Request* request = freeRequests.Next();
                    request->type = 9;
                    request->event = 0;
                    request->buffer = copy;
                    queuedRequests.Add(request);
                    SetEvent(RequestAdded);
                } else {
                    ReleaseBufferRequested(copy);
                }
            }
            copy = next;
        }
    }
}

}   // namespace ns_BSD3DResourceCreator_FlushCommands

// @f4 0x141d4b580  bsgraphics/win32/BSD3DResourceCreator.cpp:2066
namespace ns_BSD3DResourceCreator_ProcessDeferredTextureCopies {
struct D3DResource;
struct ID3D11DeviceContext;
struct ContextMethods {
  void *beforeCopy[46];
  void (*copySubresourceRegion)(ID3D11DeviceContext *, D3DResource *, unsigned, unsigned,
                                unsigned, unsigned, D3DResource *, unsigned,
                                const void *);
};
struct ID3D11DeviceContext {
  ContextMethods *methods;
};
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tileMode;
};
struct Texture {
  void *view;
  D3DResource *resource;
  void *state[3];
  TextureHeader header;
  unsigned streamingState, references;
  unsigned char unknown[4], currentMipLevel, targetMipLevel, status, flags;
};
struct CopyJob {
  Texture *texture;
  D3DResource *resource;
  void *view;
  void *context;
  unsigned firstMip;
};
struct Request {
  unsigned kind, flags;
  void *owner, *state;
  CopyJob *job;
};
struct JobQueue;
struct Pool;
Request *BSTLocklessQueue_PtrMultiProdCons_Next_Request(Pool *);
void BSTLocklessQueue_PtrMultiProdCons_Add_Request(JobQueue *, Request *);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern unsigned iMaxNumberOfCopiesPerFrame_uValue_str;
struct BSD3DResourceCreator {
  char initialization[0x38100];
  char queue[0x10200];
  char requestPool[0x10c00];
  struct Ring {
    CopyJob *copies[32768];
    volatile unsigned readIndex;
    char readerState[124];
    volatile unsigned writeIndex;
    CopyJob *pop() {
      if (readIndex == writeIndex)
        return 0;
      CopyJob *job = copies[readIndex];
      readIndex = (readIndex + 1) & 32767;
      _mm_mfence();
      return job;
    }
  } copyQueue;
  char producerState[0x1c0];
  void *available, *RequestAdded;
    void ProcessDeferredTextureCopies(ID3D11DeviceContext *context);
};
// src: REASONED, copy queued mip ranges before replacing a streamed texture.
void BSD3DResourceCreator::ProcessDeferredTextureCopies(ID3D11DeviceContext *apContext) {
  CopyJob *job = copyQueue.pop();
  if (!job)
    return;
  unsigned done = 0;
  do {
    Texture *texture = job->texture;
    if (texture->references > 1) {
      unsigned first = texture->targetMipLevel;
      unsigned count = texture->header.mipCount - first;
      unsigned requested = job->firstMip;
      if (first > requested) {
        first -= requested;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            apContext->methods->copySubresourceRegion(
                apContext, job->resource, i + first, 0, 0, 0, source, i, 0);
          } while (++i < count);
        }
      } else {
        unsigned offset = requested - first;
        count -= offset;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            apContext->methods->copySubresourceRegion(
                apContext, job->resource, i, 0, 0, 0, source, i + offset, 0);
          } while (++i < count);
        }
      }

      D3DResource *previous = texture->resource;
      D3DResource *incoming = job->resource;
      texture->flags |= 0xfd;
      texture->resource = incoming;
      job->resource = previous;
      void *view = texture->view;
      texture->view = job->view;
      texture->targetMipLevel = static_cast<unsigned char>(job->firstMip);
      job->view = view;
    }
    WaitForSingleObject(available, ~0ul);
    Request *request =
        BSTLocklessQueue_PtrMultiProdCons_Next_Request(reinterpret_cast<Pool *>(requestPool));
    request->kind = 13;
    request->owner = 0;
    request->job = job;
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(reinterpret_cast<JobQueue *>(queue), request);
    SetEvent(RequestAdded);
  } while (++done < iMaxNumberOfCopiesPerFrame_uValue_str && (job = copyQueue.pop()) != 0);
}
}   // namespace ns_BSD3DResourceCreator_ProcessDeferredTextureCopies

// @f4 0x141d4b7e0  bsgraphics/win32/BSD3DResourceCreator.cpp:1951
namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_Buffer {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);

struct ID3D11ShaderResourceView { virtual void QueryInterface(); virtual void AddRef(); virtual uint32_t Release(); };   // vtable +0x10
struct Buffer {
    char pad[0x18];
    ID3D11ShaderResourceView* pShaderResource;
    char pad2[0x3c - 0x20];
    volatile long SRAcquire;
};

extern volatile int32_t BSGraphics_PresentBarrier;

// src: PC_PDB_2019 0x141d4b7e0
void BSD3DResourceCreator_ReleaseSRVRequested_Buffer(Buffer* apBuffer) {
    if (_InterlockedDecrement(&apBuffer->SRAcquire) == 0) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
}
}   // namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_Buffer

// @f4 0x141d4b840  bsgraphics/win32/BSD3DResourceCreator.cpp:1966
namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_Buffer {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern volatile int BSGraphics_PresentBarrier;   // set while another thread is still using the object

class ID3D11UnorderedAccessView
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
};

struct Buffer
{
    char pad00[0x20];
    ID3D11UnorderedAccessView* object;   // 0x20
    char pad28[0x18];
    long refCount;              // 0x40

    void BSD3DResourceCreator_ReleaseUAVRequested_Buffer();
};

void Buffer::BSD3DResourceCreator_ReleaseUAVRequested_Buffer()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        object->Release();
        object = 0;
    }
}
}   // namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_Buffer

// @f4 0x141d4b8a0  bsgraphics/win32/BSD3DResourceCreator.cpp:1980
namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_Texture {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
extern "C" volatile int BSGraphics_PresentBarrier;

struct Texture {
    void* pSRView;
};

extern "C" void BSD3DResourceCreator_ReleaseSRVRequested_Texture(Texture* apTexture)
{
    int val = BSGraphics_PresentBarrier;
    if (val != 0) {
        do {
            Sleep(1);
            val = BSGraphics_PresentBarrier;
        } while (val != 0);
    }
    void* p = apTexture->pSRView;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    apTexture->pSRView = nullptr;
}
}   // namespace ns_BSD3DResourceCreator_ReleaseSRVRequested_Texture

// @f4 0x141d4b8f0  bsgraphics/win32/BSD3DResourceCreator.cpp:1992
namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_Texture {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int32_t BSGraphics_PresentBarrier; // busy flag

struct ID3D11UnorderedAccessView
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release(); // slot 2
};

struct Texture
{
    void BSD3DResourceCreator_ReleaseUAVRequested_Texture();

    uint8_t        QueryInterface[0x10];
    ID3D11UnorderedAccessView* job; // 0x10
};

// Waits until the system is idle, then releases the job.
void Texture::BSD3DResourceCreator_ReleaseUAVRequested_Texture()
{
    while (BSGraphics_PresentBarrier)
    {
        Sleep(1);
    }
    job->Release();
    job = NULL;
}
}   // namespace ns_BSD3DResourceCreator_ReleaseUAVRequested_Texture

// @f4 0x141d4b940  bsgraphics/win32/BSD3DResourceCreator.cpp:42
namespace ns_WaitPresentBarrier {
extern "C" volatile uint32_t BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void Sleep(uint32_t milliseconds);

// src: reasoned name — waits for the global flag to clear.
void WaitPresentBarrier()
{
    while (BSGraphics_PresentBarrier)
        Sleep(1);
}
}   // namespace ns_WaitPresentBarrier

// @f4 0x141d4b970  bsgraphics/win32/BSD3DResourceCreator.cpp:1217
namespace ns_EscalateRequest {
// src: PC_PDB_2019 0x141d4b970

struct ReqDesc {
    int32_t type;
    uint32_t unk04;
    uint64_t key;
};

struct ReqNode {
    int32_t type;
    uint32_t unk04;
    uint64_t unk08;
    ReqNode* next;
    uint64_t key;
};

struct ReqQueue {
    ReqNode* head;
    ReqNode** tailNext;
};

void target(const ReqDesc* apResourceToEscalate, ReqQueue* apDeferredRequestQueue) {
    ReqNode* cur = apDeferredRequestQueue->head;
    ReqNode* head = cur;
    ReqNode* prev = nullptr;
    ReqNode* escHead = nullptr;
    ReqNode* escTail = nullptr;
    while (cur) {
        switch (apResourceToEscalate->type) {
        case 0:
            if (cur->type != 0 && cur->type != 5 && cur->type != 6) {
                goto next_node;
            }
            break;
        case 1:
            if (cur->type != 2) {
                goto next_node;
            }
            break;
        default:
            goto next_node;
        }
        if (cur->key == apResourceToEscalate->key) {
            if (cur == head) {
                head = cur->next;
            }
            if (prev) {
                prev->next = cur->next;
            }
            if (escTail) {
                escTail->next = cur;
            } else {
                escHead = cur;
            }
            escTail = cur;
            cur = cur->next;
            continue;
        }
    next_node:
        prev = cur;
        cur = cur->next;
    }
    if (escHead) {
        escTail->next = head;
        apDeferredRequestQueue->head = escHead;
        if (prev) {
            while (prev->next) {
                prev = prev->next;
            }
            apDeferredRequestQueue->tailNext = &prev->next;
        } else {
            while (escTail->next) {
                escTail = escTail->next;
            }
            apDeferredRequestQueue->tailNext = &escTail->next;
        }
    }
}
}   // namespace ns_EscalateRequest

// @f4 0x141d4ba90  bsgraphics/win32/BSD3DResourceCreator.cpp:795
namespace ns_BSD3DResourceCreator_AddRequestToObject {
typedef void* EventHandle;
extern "C" __declspec(dllimport) int __stdcall ResetEvent(EventHandle event);

struct BSD3DResourceCreator
{
    unsigned char poolStorage[0x99128];
    EventHandle* pEventFlagsA;
    uintptr_t queueState[5];
    __int64 CurrentEventFlagIndex;
};

struct ImmutableConstantBuffer
{
    void* requestOwner;
    void* completionContext;
    EventHandle* event;
    long pendingCount;
};

void BSD3DResourceCreator_AddRequestToObject(BSD3DResourceCreator* pool, ImmutableConstantBuffer* apBuffer)
{
    const __int64 reservation = _InterlockedIncrement64(&pool->CurrentEventFlagIndex);
    EventHandle* event = pool->pEventFlagsA + (static_cast<uint32_t>(reservation) & 0xfff);
    ResetEvent(*event);
    apBuffer->event = event;
    _InterlockedIncrement(&apBuffer->pendingCount);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject

// @f4 0x141d4bae0  bsgraphics/win32/BSD3DResourceCreator.cpp:795
struct EventSource
{
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t ticket;
};

struct EventSlot
{
    uint8_t unknown000[0x28];
    HANDLE* eventSlot;
    uint8_t unknown030[0x14];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject_BSGraphics_Buffer(EventSource* object, EventSlot* output)
{
    uint64_t index = _InterlockedIncrement64(&object->ticket);
    index &= 0xfff;
    HANDLE* slot = &object->events[index];
    ResetEvent(*slot);
    output->eventSlot = slot;
    _InterlockedIncrement(&output->count);
}

// @f4 0x141d4bb30  bsgraphics/win32/BSD3DResourceCreator.cpp:795
namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer {
extern "C" void* imp_ResetEvent;

struct BSD3DResourceCreator {
    uint8_t unk00[0x99128];
    void** pEventFlagsA;
    uint8_t unk99130[0x28];
    volatile long long counter99158;
};

struct StructuredBuffer {
    uint8_t unk00[0x28];
    void** ptr28;
    volatile long refCount30;
};

extern "C" void BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer(BSD3DResourceCreator* self, StructuredBuffer* apBuffer)
{
    uint64_t idx = _InterlockedExchangeAdd64(&self->counter99158, 1);
    void** array = self->pEventFlagsA;
    idx = (idx + 1) & 0xFFF;
    void** slot = array + idx;
    void* handle = *slot;
    reinterpret_cast<int(__stdcall*)(void*)>(imp_ResetEvent)(handle);
    apBuffer->ptr28 = slot;
    _InterlockedIncrement(&apBuffer->refCount30);
}
}   // namespace ns_BSD3DResourceCreator_AddRequestToObject_BSGraphics_StructuredBuffer

// @f4 0x141d4bb80  bsgraphics/win32/BSD3DResourceCreator.cpp:795
struct Engine {
    uint8_t unknown000[0x99128];
    HANDLE* events;
    uint8_t unknown99130[0x28];
    int64_t counter;
};

struct Result {
    uint8_t unknown000[0x20];
    HANDLE* slot;
    uint8_t unknown028[0x8];
    long count;
};

void BSD3DResourceCreator_AddRequestToObject_BSGraphics_Texture(Engine* engine, Result* result)
{
    int64_t index = InterlockedIncrement64(&engine->counter);
    HANDLE* slot = &engine->events[index & 0xfff];
    ResetEvent(*slot);
    result->slot = slot;
    InterlockedIncrement(&result->count);
}

// @f4 0x141d4bc90  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt38(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[5]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[4]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[4]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[7] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[4] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[7] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141d4bd00  bscore/bstintrusiverbtree.h:45
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindPreviousTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[0]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[1]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[1]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[1] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141d4bd70  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_LeftRight {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_AddrAccess_RightLeft(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_StoreBlock_uint_AddrAccess_RightLeft(arpTreeRoot, w);
            w = arpParent->right;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_LeftRight

// @f4 0x141d4bf20  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_LeftRight {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_RightLeft(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_LeftRight(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->right;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->right;
    }
    TaggedRBNode* wl = w->left;
    TaggedRBNode* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_RightLeft(arpTreeRoot, w);
            w = arpParent->right;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_LeftRight(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_LeftRight

// @f4 0x141d4c060  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_RightLeft {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_AddrAccess_LeftRight(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->left;
    }
    TaggedRBNode* wl = w->right;
    TaggedRBNode* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_StoreBlock_uint_AddrAccess_LeftRight(arpTreeRoot, w);
            w = arpParent->left;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        RotateInline(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_RightLeft

// @f4 0x141d4c210  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_RightLeft {
struct TaggedRBNode {
    TaggedRBNode** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_LeftRight(TaggedRBNode*& root, TaggedRBNode* node);
extern void BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_RightLeft(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(TaggedRBNode*& arpTreeRoot, TaggedRBNode*& arpChild, TaggedRBNode*& arpParent) {
    TaggedRBNode* w = arpParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        arpParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(arpTreeRoot, arpParent);
        w = arpParent->left;
    }
    TaggedRBNode* wl = w->right;
    TaggedRBNode* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_LeftRight(arpTreeRoot, w);
            w = arpParent->left;
        }
        w->SetBlackMasked(arpParent->IsBlack());
        arpParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        BSTIntrusiveRBTree_Rotate_StoreBlock_uint_FreeAccess_RightLeft(arpTreeRoot, arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_RightLeft

// @f4 0x141d4c350  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_LeftRight {
struct StoreBlock
{
    StoreBlock* unk00;
    StoreBlock* unk08;
    uint64_t unk10;
    uintptr_t link;
};

static inline bool invertedBit(StoreBlock* node)
{
    uint8_t bits = (uint8_t)node->link;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline StoreBlock* parentOf(StoreBlock* node)
{
    return (StoreBlock*)(node->link & ~(uintptr_t)1);
}

static inline void setParent(StoreBlock* node, StoreBlock* parent)
{
    node->link = (node->link & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c350
bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_LeftRight(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandparent)
{
    StoreBlock* right = apGrandparent->unk08;
    if (right != 0 && invertedBit(right))
    {
        StoreBlock* first = *apParent;
        first->link |= 1;
        right->link |= 1;
        StoreBlock* p = parentOf(apGrandparent);
        *apParent = p;
        if (p == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->link &= ~(uintptr_t)1;
        return (*apParent)->link & 1;
    }

    StoreBlock* cur = *apParent;
    StoreBlock* next = cur->unk08;
    if (*apNode == next)
    {
        StoreBlock* carry = next->unk00;
        uintptr_t bits = cur->link;
        next->unk00 = cur;
        setParent(cur, next);
        StoreBlock* p = (StoreBlock*)(bits & ~(uintptr_t)1);
        cur->unk08 = carry;
        if (carry != 0)
            setParent(carry, cur);
        if (p == 0)
            *arpTreeRoot = next;
        else if (p->unk00 == cur)
            p->unk00 = next;
        else
            p->unk08 = next;
        setParent(next, p);
        StoreBlock* oldA = *apNode;
        StoreBlock* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    StoreBlock* last = *apParent;
    last->link |= 1;
    uintptr_t pv = apGrandparent->link & ~(uintptr_t)1;
    (&apGrandparent->link)[0] = pv;
    StoreBlock* left = (&apGrandparent->unk00)[0];
    StoreBlock* p = (StoreBlock*)(pv & ~(uintptr_t)1);
    StoreBlock* pAgain = (StoreBlock*)((&apGrandparent->link)[0] & ~(uintptr_t)1);
    StoreBlock* inner = left->unk08;
    left->unk08 = apGrandparent;
    setParent(apGrandparent, left);
    apGrandparent->unk00 = inner;
    if (inner != 0)
        setParent(inner, apGrandparent);
    if (p == 0)
    {
        *arpTreeRoot = left;
        setParent(left, pAgain);
        return true;
    }
    if (p->unk08 == apGrandparent)
    {
        p->unk08 = left;
        setParent(left, p);
        return true;
    }
    p->unk00 = left;
    setParent(left, p);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_LeftRight

// @f4 0x141d4c490  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_LeftRight {
struct StoreBlock {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    StoreBlock* m_left;         // 0x20
    StoreBlock* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        StoreBlock* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    StoreBlock* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_LeftRight(RbTree* arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandparent) {
    StoreBlock* uncle = apGrandparent->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        StoreBlock* grand = (StoreBlock*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    StoreBlock* n = *apParent;
    if (*apNode == n->m_right) {
        StoreBlock* y = n->m_right;
        StoreBlock* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((StoreBlock*)parent)->m_left == n)
            ((StoreBlock*)parent)->m_left = y;
        else
            ((StoreBlock*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        StoreBlock* oldA = *apNode;
        StoreBlock* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    StoreBlock* top = *apParent;
    top->m_parentColor |= 1;
    apGrandparent->m_parentColor &= ~(unsigned __int64)1;
    StoreBlock* l = apGrandparent->m_left;
    StoreBlock* lr = l->m_right;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    l->m_right = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((StoreBlock*)parent2)->m_right == apGrandparent)
        ((StoreBlock*)parent2)->m_right = l;
    else
        ((StoreBlock*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(StoreBlock*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_LeftRight

// @f4 0x141d4c5d0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_RightLeft {
struct StoreBlock
{
    StoreBlock* Addr_pLeft;
    StoreBlock* Addr_pRight;
    uint64_t Addr_ppRoot;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent(StoreBlock* node, StoreBlock* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141d4c5d0
bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_RightLeft(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandparent)
{
    StoreBlock* left = apGrandparent->Addr_pLeft;
    if (left != 0 && ((uint8_t)~left->flag & 1))
    {
        (*apParent)->parent |= 1;
        left->parent |= 1;
        uintptr_t parentBits = apGrandparent->parent & ~(uintptr_t)1;
        *apParent = (StoreBlock*)parentBits;
        if (parentBits == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->parent &= ~(uintptr_t)1;
        return (*apParent)->parent & 1;
    }

    StoreBlock* currentRoot = *apParent;
    StoreBlock* rootLeft = currentRoot->Addr_pLeft;
    if (*apNode == rootLeft)
    {
        StoreBlock* pivot = rootLeft;
        StoreBlock* pivotNext = pivot->Addr_pRight;
        uintptr_t oldParent = currentRoot->parent;
        pivot->Addr_pRight = currentRoot;
        SetParent(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->Addr_pLeft = pivotNext;
        if (pivotNext != 0)
            SetParent(pivotNext, currentRoot);
        if (oldParent == 0)
            *arpTreeRoot = pivot;
        else if (((StoreBlock*)oldParent)->Addr_pRight == currentRoot)
            ((StoreBlock*)oldParent)->Addr_pRight = pivot;
        else
            ((StoreBlock*)oldParent)->Addr_pLeft = pivot;
        SetParent(pivot, (StoreBlock*)oldParent);

        StoreBlock* savedSecond = *apNode;
        StoreBlock* savedRoot = *apParent;
        *apParent = savedSecond;
        *apNode = savedRoot;
    }

    (*apParent)->parent |= 1;
    uintptr_t pv = apGrandparent->parent & ~(uintptr_t)1;
    (&apGrandparent->parent)[0] = pv;
    StoreBlock* child = (&apGrandparent->Addr_pRight)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    StoreBlock* parentAgain = (StoreBlock*)((&apGrandparent->parent)[0] & ~(uintptr_t)1);
    StoreBlock* childLeft = child->Addr_pLeft;
    child->Addr_pLeft = apGrandparent;
    SetParent(apGrandparent, child);
    apGrandparent->Addr_pRight = childLeft;
    if (childLeft != 0)
        SetParent(childLeft, apGrandparent);

    if (parentBits == 0)
    {
        *arpTreeRoot = child;
        SetParent(child, parentAgain);
        return true;
    }
    if (((StoreBlock*)parentBits)->Addr_pLeft == apGrandparent)
    {
        ((StoreBlock*)parentBits)->Addr_pLeft = child;
        SetParent(child, (StoreBlock*)parentBits);
        return true;
    }
    ((StoreBlock*)parentBits)->Addr_pRight = child;
    SetParent(child, (StoreBlock*)parentBits);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_RightLeft

// @f4 0x141d4c710  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_RightLeft {
struct StoreBlock {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    StoreBlock* m_left;         // 0x20
    StoreBlock* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        StoreBlock* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    StoreBlock* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_RightLeft(RbTree* arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandparent) {
    StoreBlock* uncle = apGrandparent->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        StoreBlock* grand = (StoreBlock*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    StoreBlock* n = *apParent;
    if (*apNode == n->m_left) {
        StoreBlock* y = n->m_left;
        StoreBlock* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((StoreBlock*)parent)->m_right == n)
            ((StoreBlock*)parent)->m_right = y;
        else
            ((StoreBlock*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        StoreBlock* oldA = *apNode;
        StoreBlock* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    StoreBlock* top = *apParent;
    top->m_parentColor |= 1;
    apGrandparent->m_parentColor &= ~(unsigned __int64)1;
    StoreBlock* l = apGrandparent->m_right;
    StoreBlock* lr = l->m_left;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    l->m_left = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((StoreBlock*)parent2)->m_left == apGrandparent)
        ((StoreBlock*)parent2)->m_left = l;
    else
        ((StoreBlock*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(StoreBlock*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_RightLeft

// @f4 0x141d4c850  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[1]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[0];
    pivot[0] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[1] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[0] == original) {
        parent[0] = replacement;
    } else {
        parent[1] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}

// @f4 0x141d4c8b0  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[5]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[4];
    pivot[4] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[5] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[4] == original) {
        parent[4] = replacement;
    } else {
        parent[5] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}

// @f4 0x141d4c920  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[0]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[1];
    pivot[1] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[0] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[1] == original) {
        parent[1] = replacement;
    } else {
        parent[0] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}

// @f4 0x141d4c980  bscore/bstintrusiverbtree.h:436
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[4]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[5];
    pivot[5] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[4] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[5] == original) {
        parent[5] = replacement;
    } else {
        parent[4] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}

// @f4 0x141d4c9f0  VC/type_traits:1790
void* std_move_StoreBlock(void* value)
{
    return value;
}

// @f4 0x141d4ca00
void BSTLocklessQueue_ObjQueueBase_ctor_Request(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_Request(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_Request(apThis);
	return apThis;
}

// @f4 0x141d4ca20
void BSTLocklessQueue_ObjQueueBase_ctor_ResourceToEscalatePriority(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_ResourceToEscalatePriority(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_ResourceToEscalatePriority(apThis);
	return apThis;
}

// @f4 0x141d4ca40  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Request {
class BSEventFlag;
namespace BSD3DResourceCreator {
struct CreationRequestPayload {
    uint64_t uiPayload[4];
};
struct Request {
    int32_t RequestId;
    BSEventFlag* pEventToSignal;
    Request* pNext;
    CreationRequestPayload Payload;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4ca40
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::Request, 8192, 1>,
    BSD3DResourceCreator::Request,
    4096,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4096; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_Request

// @f4 0x141d4cbe0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ResourceToEscalatePriority {
namespace BSD3DResourceCreator {
struct ResourceToEscalatePriority {
    int32_t ResourceId;
    const void* pBuffer;
};
}  // namespace BSD3DResourceCreator
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141d4cbe0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSD3DResourceCreator::ResourceToEscalatePriority, 64, 1>,
    BSD3DResourceCreator::ResourceToEscalatePriority,
    32,
    1>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ResourceToEscalatePriority

// @f4 0x141d4cdc0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_Request {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_Request();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_Request()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_Request

// @f4 0x141d4ce00  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_ResourceToEscalatePriority {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_ResourceToEscalatePriority();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_ResourceToEscalatePriority()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_ResourceToEscalatePriority

// @f4 0x141d4ce40  bscore/bstlocklessqueue.h:92
namespace ns_BSTLocklessQueue_PtrSingleProdCons_ctor {
// src: REASONED clears the ring storage and resets its indices.
uint32_t* ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
    return fields;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_ctor

// @f4 0x141d4cec0  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_64_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0EA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_64_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_64_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_64_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x40-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_64_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x40, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_64_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_64_BSGraphics

// @f4 0x141d4cf00  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_80_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0FA@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_80_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_80_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x50, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_80_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x50-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_80_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x50, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_80_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_80_BSGraphics

// @f4 0x141d4cf40  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_88_BSGraphics {
// src: RTTI (??_7?$TLockingUserPool@$0FI@UResourceCacheAllocator@BSGraphics@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t uiLock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { uiLock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x58, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_88_BSGraphics(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x58-byte elements, installs this class's vtable and clears the lock.
LockingUserPool* LockingUserPool::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_88_BSGraphics(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x58, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_88_BSGraphics

// @f4 0x141d4cf80  bsgraphics/win32/BSD3DResourceCreator.cpp:660
namespace ns_BSD3DResourceCreator_BufferAllocator_ctor {
class BSSmallBlockAllocator;

// src: reasoned name for the small-block allocator owned by the memory manager.
extern BSSmallBlockAllocator* cbuffer_1072;

namespace BSSmallBlockAllocatorUtil {
struct BlockPage;
}

namespace {
// src: PC_PDB_2019 0x141d4cf80 (pool type and layout).
struct StoreBlockAlloc {
    typedef void* (*DeletingDestructor)(StoreBlockAlloc* pool, unsigned int flags);

    StoreBlockAlloc(size_t size, unsigned int id);
    ~StoreBlockAlloc();
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics();

    // src: reasoned names for the user pool's state and locking word.
    const DeletingDestructor* dispatchTable;
    BSSmallBlockAllocator* allocator;
    BSSmallBlockAllocatorUtil::BlockPage* activePages;
    BSSmallBlockAllocatorUtil::BlockPage* sparePages;
    void* freeBlocks;
    size_t blockSize;
    unsigned int poolID;
    unsigned int blocksInUse;
    unsigned int lockCount;
};

struct StoreBlock;

// src: PC_PDB_2019 type names. Members describe the links used by each index.
struct AddrAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct FreeAccessNode {
    StoreBlock* parent;
    StoreBlock* left;
    StoreBlock* right;
    bool red;
};

struct StoreBlock : AddrAccessNode, FreeAccessNode {
    StoreBlock* previous;
    StoreBlock* next;
    unsigned int offset;
    unsigned int size;
};

// src: reasoned names for the address index and its highest-address block.
struct StoreBlockTree {
    void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(StoreBlock* block, bool& inserted);
    StoreBlock* root;
};

struct FreeBlockTree {
    StoreBlock* root;
    StoreBlock* smallestBlock;
};
}

// src: RTTI for the locking pool's dispatch table.
extern const StoreBlockAlloc::DeletingDestructor BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics;

// src: reasoned names from the device assignment, wait and buffer creation.
extern ID3D11Device* BSGraphics_pDevice;
extern ID3D11Device* pDeviceProxy;
extern volatile unsigned int BSGraphics_PresentBarrier;

// src: PC_PDB_2019 0x141d4cf80
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        BufferAllocator();

        class D3DBufferHeap {
        public:
            D3DBufferHeap();  // src: PC_PDB_2019 0x141d4d150
            ~D3DBufferHeap(); // src: PC_PDB_2019 0x141d4d360
            void InsertFreeBlock(StoreBlock* freeBlock);

            // src: reasoned names for the size bins, allocator, block index and backing buffer.
            FreeBlockTree freeBlockBins[16];
            StoreBlockAlloc* blockAllocator;
            size_t allocatedBytes;
            StoreBlockTree blocksByAddress;
            StoreBlock* lastBlock;
            ID3D11Buffer* buffer;
            size_t bufferSize;
        };

    private:
        // src: PC_PDB_2019 0x141d4cf80
        D3DBufferHeap HeapA[8];
        StoreBlockAlloc StoreBlockAllocator;
        unsigned int CurrAllocHeap;
        unsigned int HeapsInUse;
    };
};

static_assert(sizeof(StoreBlock) == 88, "Store block size");
static_assert(sizeof(StoreBlockAlloc) == 64, "Store block allocator size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap) == 304, "Buffer heap size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "Buffer allocator size");

namespace {
// src: reasoned name for the initial backing buffer capacity.
const unsigned int heapSize = 128 * 1024 * 1024;
}

extern "C" void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(StoreBlockAlloc* pool, BSSmallBlockAllocator* allocator, size_t blockSize,
                            unsigned int poolID);

StoreBlockAlloc::StoreBlockAlloc(size_t size, unsigned int id)
{
    MemoryManager::Instance();
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, cbuffer_1072, size, id);
    // Q14: This layout view exposes the dispatch slot installed by the locking pool.
    dispatchTable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics;
    lockCount = 0;
}

// src: PC_PDB_2019 0x141d4cf80
BSD3DResourceCreator::BufferAllocator::BufferAllocator()
    : StoreBlockAllocator(sizeof(StoreBlock), 93)
{
    StoreBlockAlloc* pool = &StoreBlockAllocator;

    CurrAllocHeap = 0;
    HeapsInUse = 1;

    D3DBufferHeap* heap = HeapA;
    while (heap != HeapA + sizeof(HeapA) / sizeof(HeapA[0])) {
        heap->blockAllocator = pool;
        StoreBlock* newBlock = static_cast<StoreBlock*>(pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics());
        heap->lastBlock = newBlock;
        newBlock->size = heapSize;
        heap->lastBlock->offset = 0;
        StoreBlock* block = heap->lastBlock;
        bool inserted;
        heap->blocksByAddress.BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(block, inserted);
        StoreBlock* lastBlock = heap->lastBlock;
        if (block->offset > lastBlock->offset)
            heap->lastBlock = block;
        heap->InsertFreeBlock(heap->lastBlock);
        ++heap;
    }

    pDeviceProxy = BSGraphics_pDevice;
    const D3D11_BUFFER_DESC desc = {
        heapSize,
        D3D11_USAGE_DEFAULT,
        D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER | D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
        0,
        D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS,
        0,
    };
    unsigned int pending = BSGraphics_PresentBarrier;
    while (pending != 0) {
        Sleep(1);
        pending = BSGraphics_PresentBarrier;
    }
    pDeviceProxy->CreateBuffer(&desc, nullptr, &HeapA[0].buffer);
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_ctor

// @f4 0x141d4d150  bsgraphics/win32/BSD3DResourceCreator.cpp:539
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_ctor {
namespace BSD3DResourceCreator {
namespace BufferAllocator {

class D3DBufferHeap {
public:
    void* pSmallBlockA[16];
    unsigned __int64 SmallBlockFreeeCountA[8];
    unsigned int SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    void* pFreeList;
    void* pActiveList;
    void* pLastBlock;
    void* pBuffer;
    unsigned __int64 TotalFree;

    D3DBufferHeap();
};

// src: PC_PDB_2019 0x141d4d150
D3DBufferHeap::D3DBufferHeap()
{
    pStoreBlockAllocator = 0;
    pFreeList = 0;
    pActiveList = 0;
    pLastBlock = 0;
    pBuffer = 0;
    TotalFree = 0x8000000;
    memset(pSmallBlockA, 0, 0x80);
    memset(SmallBlockFreeeCountA, 0, 0x40);
    for (unsigned int i = 0; i < 16; ++i)
        SmallBlockMaxFreeCountA[i] = 0x2000 / ((i + 1) * 0x100);
}

}}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_ctor

// @f4 0x141d4d240  bsgraphics/win32/BSD3DResourceCreator.cpp:209
namespace ns_StoreBlockAlloc_ctor {
extern const unsigned char BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned __int64 cbuffer_1072;
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void* self, void* allocator, unsigned int blockSize, unsigned int totalBlocks); // BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase // src: PDB 1.10.155


struct Pool {
    void* pPageList;
    void* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};

struct BSSmallBlockAllocatorUtil_UserPoolBase {
    const void* __vftable;
    Pool MyPool;
    void* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

struct StoreBlockAlloc {
    BSSmallBlockAllocatorUtil_UserPoolBase UserPool;
    BSNonReentrantSpinLock MyLock;
};

// `anonymous namespace'::StoreBlockAlloc::StoreBlockAlloc // src: PDB 1.10.155
StoreBlockAlloc* StoreBlockAlloc_ctor(StoreBlockAlloc* aAlloc)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(aAlloc, (void*)cbuffer_1072, 0x58, 0x5d);
    aAlloc->UserPool.__vftable = BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_88_BSGraphics;
    unsigned int* pLock = &aAlloc->MyLock.uiLock;
    *pLock = 0;
    return aAlloc;
}
}   // namespace ns_StoreBlockAlloc_ctor

// @f4 0x141d4d300  bsgraphics/win32/BSD3DResourceCreator.cpp:670
namespace ns_BSD3DResourceCreator_BufferAllocator_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase
{
public:
    virtual ~UserPoolBase(void);
};

}

namespace BSD3DResourceCreator {

class BufferAllocator
{
public:
    class D3DBufferHeap
    {
    public:
        ~D3DBufferHeap(void);
        uint8_t unknown000[0x130];
    };

    D3DBufferHeap heaps[8];
    BSSmallBlockAllocatorUtil::UserPoolBase pool;
};

}

void BSD3DResourceCreator_BufferAllocator_dtor(BSD3DResourceCreator::BufferAllocator* object)
{
    object->~BufferAllocator();
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_dtor

// @f4 0x141d4d360  bsgraphics/win32/BSD3DResourceCreator.cpp:549
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor {
struct StoreBlock {
    StoreBlock* Addr_pLeft;
    StoreBlock* Addr_pRight;
    uint64_t unk10;
    uint64_t parent;
};

struct D3DBufferHeap {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    StoreBlock* root;
    uint64_t unk120;
};

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(D3DBufferHeap*, StoreBlock*);
void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(StoreBlock*);
void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(uint64_t, StoreBlock*);

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor(D3DBufferHeap* self)
{
    StoreBlock* node = self->root;
    if (node != nullptr)
    {
        do
        {
            StoreBlock* next = nullptr;
            StoreBlock* cur = node;
            if (cur != nullptr)
            {
                StoreBlock* left = cur->Addr_pLeft;
                if (left != nullptr)
                {
                    next = left;
                    StoreBlock* r = left->Addr_pRight;
                    while (r != nullptr)
                    {
                        next = r;
                        r = r->Addr_pRight;
                    }
                }
                else
                {
                    uint64_t p = cur->parent & ~(uint64_t)1;
                    while (p != 0 && next == nullptr)
                    {
                        if (*(StoreBlock**)(p + 8) == cur)
                        {
                            next = (StoreBlock*)p;
                        }
                        else
                        {
                            cur = (StoreBlock*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
            }

            if ((*(uint32_t*)((uint8_t*)node + 0x54) & 0x80000000) == 0)
                BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(self, node);

            if (node == self->root)
            {
                StoreBlock* replacement = nullptr;
                StoreBlock* cur2 = node;
                StoreBlock* left = cur2->Addr_pLeft;
                if (left != nullptr)
                {
                    replacement = left;
                    StoreBlock* r = left->Addr_pRight;
                    while (r != nullptr)
                    {
                        replacement = r;
                        r = r->Addr_pRight;
                    }
                }
                else
                {
                    uint64_t p = cur2->parent & ~(uint64_t)1;
                    while (p != 0 && replacement == nullptr)
                    {
                        if (*(StoreBlock**)(p + 8) == cur2)
                        {
                            replacement = (StoreBlock*)p;
                        }
                        else
                        {
                            cur2 = (StoreBlock*)p;
                            p = *(uint64_t*)(p + 0x18) & ~(uint64_t)1;
                        }
                    }
                }
                self->root = replacement;
            }

            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(node);
            BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(self->unk100, node);

            node = next;
        } while (node != nullptr);
    }

    if (self->unk120 != 0)
    {
        void** vtbl = *(void***)self->unk120;
        ((void(*)(void*))vtbl[2])((void*)self->unk120);
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_dtor

// @f4 0x141d4d4c0
namespace ns_StoreBlockAlloc_dtor {
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor();

void StoreBlockAlloc_dtor(void)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor();
    return;
}
}   // namespace ns_StoreBlockAlloc_dtor

// @f4 0x141d4d4d0  bsgraphics/win32/BSD3DResourceCreator.cpp:60
namespace ns_DeviceProxy_operator_arrow {
extern volatile unsigned BSGraphics_PresentBarrier;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PDB 1.10.155
struct ID3D11Device;

// `anonymous namespace'::DeviceProxy::operator->  // src: PDB 1.10.155
ID3D11Device* DeviceProxy_operator_arrow(void** thisPtr)
{
    if (BSGraphics_PresentBarrier != 0) {
        do {
            Sleep(1u);
        } while (BSGraphics_PresentBarrier != 0);
    }
    return (ID3D11Device*)*thisPtr;
}
}   // namespace ns_DeviceProxy_operator_arrow

// @f4 0x141d4d510
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_64_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_64_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_64_BSGraphics

// @f4 0x141d4d570
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_80_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_80_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_80_BSGraphics

// @f4 0x141d4d5d0
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_88_BSGraphics {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_88_BSGraphics(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_88_BSGraphics

// @f4 0x141d4d630
namespace ns_BSD3DResourceCreator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSD3DResourceCreator_dtor(void*, int);

void* BSD3DResourceCreator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSD3DResourceCreator_dtor(apArg1, apArg2);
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
}   // namespace ns_BSD3DResourceCreator_scalar_deleting_dtor

// @f4 0x141d4d690
namespace ns_BSEventFlag_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;


extern "C" BSEventFlag* BSEventFlag_scalar_deleting_dtor(BSEventFlag* self, uint32_t flags)
{
    CloseHandle(self->hEvent);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSEventFlag_scalar_deleting_dtor

// @f4 0x141d4d6f0
namespace ns_BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141d4d6f0
// BSD3DResourceCreator::BufferAllocator::`scalar deleting destructor'(unsigned int)
//
// Runs the allocator's destructor (its small-block pool first, then the eight buffer heaps) and, when the
// low bit of the flags asks for it, hands the object's memory back to the memory manager.

// The engine's allocator front end. It sits in the executable's data (the memory manager's own block) and
// keeps the fence word that says whether the heap state is initialised.
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned);

    // Gives memory back: the heap state is brought up to date first when that has not happened yet.
    static void Free(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }

protected:
    static void UpdateInitState(char* block, unsigned int* fence);
};

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();

        char m_poolData[0x38];
    };
}

class BSD3DResourceCreator
{
public:
    class BufferAllocator
    {
    public:
        // One heap of D3D buffers.
        class D3DBufferHeap
        {
        public:
            ~D3DBufferHeap();

            char m_heapData[0x130];
        };

        D3DBufferHeap HeapA[8];                                        // +0x000
        BSSmallBlockAllocatorUtil::UserPoolBase StoreBlockAllocator;   // +0x980 (a StoreBlockAlloc)
        unsigned int CurrAllocHeap;                                    // +0x9C0
        unsigned int HeapsInUse;                                       // +0x9C4
    };
};

void* BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor(BSD3DResourceCreator::BufferAllocator* self, unsigned int flags)
{
    self->~BufferAllocator();
    if (flags & 1)
        MemoryManager::Free(self);
    return self;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_scalar_deleting_dtor

// @f4 0x141d4d780  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Request {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 8192, 0> (PC_PDB_2019): a ring of 8192 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 8192,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 8192, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_Request(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_Request(StreamRequest* apElement)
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
    _mm_mfence();   // publish the element before advancing the end cursor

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
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_Request

// @f4 0x141d4d850  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 64 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[64];
    char pad200[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x3f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x3f] = apElement;
    _mm_mfence();
    long published = ring->publishIndex;
    while (ring->slots[published & 0x3f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority

// @f4 0x141d4d910  bscore/bstlocklessqueue.h:112
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics {
extern "C" __declspec(dllimport) void Sleep(unsigned long);

struct Ring
{
    void* items[0x8000];            // 0x00000
    volatile uint32_t readIndex;    // 0x40000
    char pad40004[0x7c];
    volatile uint32_t writeIndex;   // 0x40080

    uint32_t Count() const { return ((writeIndex + 1) & 0x7fff) - (readIndex & 0x7fff); }

    void BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics(void* item);
};

void Ring::BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics(void* element)
{
    uint32_t tries = 0;
    while (((writeIndex + 1) & 0x7fff) == (readIndex & 0x7fff))
    {
        if (tries < 10000)
        {
            ++tries;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    items[writeIndex] = element;
    _mm_mfence();
    writeIndex = (writeIndex + 1) & 0x7fff;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Add_BSGraphics

// @f4 0x141d4d9d0  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_80_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4d9d0
template <>
void* TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_80_BSGraphics

// @f4 0x141d4da80  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4da80
template <>
void* TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Allocate()
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        return BaseAllocate();
    }
    return this->ExternalAlloc(MyPool);
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics

// @f4 0x141d4db40  bsgraphics/win32/BSD3DResourceCreator.cpp:448
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock {
struct StoreBlock;
// src: PC_PDB_2019 RBTNode, Mathisto layout drop edec9b8
struct RBTNode
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppRoot;
    unsigned __int64 uiParentAndBlack;
};
// src: PC_PDB_2019 StoreBlock, Mathisto layout drop edec9b8
struct StoreBlock
{
    RBTNode Addr, Free;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    unsigned int Address, Size;
    unsigned int size() const { return Size & 0x1fffffffu; }
    unsigned int kind() const { return Size & 0x20000000u; }
};
namespace BSD3DResourceCreator { namespace BufferAllocator { class D3DBufferHeap; } }
extern StoreBlock* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int, unsigned int);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern StoreBlock* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics(void*);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, StoreBlock*);
extern void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(StoreBlock**, StoreBlock*, StoreBlock**);
namespace BSD3DResourceCreator { namespace BufferAllocator {
class D3DBufferHeap
{
    StoreBlock* pSmallBlockA[16];
    unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
    void* pStoreBlockAllocator;
    StoreBlock* pFreeList;
    StoreBlock* pActiveList;
    StoreBlock* pLastBlock;
    void* pBuffer;
    unsigned int TotalFree, TotalAllocated;
    StoreBlock* AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment);
};
// src: PC_PDB_2019 0x141d4db40
StoreBlock* D3DBufferHeap::AllocateBlock(unsigned __int64 aSize, unsigned int aAlignment)
{
    const unsigned int alignment = (aAlignment + 255) & ~255u;
    const unsigned int size = (static_cast<unsigned int>(aSize) + 255) & ~255u;
    const unsigned int mask = 0u - alignment;
    const unsigned int extra = alignment - 1;
    StoreBlock* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_FindBestBlock(this, mask, extra, size);
    if (block)
    {
        const unsigned int offset = (block->Address + extra) & mask;
        const unsigned int kind = block->kind();
        unsigned int remaining = block->size();
        const unsigned int leading = offset - block->Address;
        BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, block);
        StoreBlock* hint;
        if (leading)
        {
            StoreBlock* aligned = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics(pStoreBlockAllocator);
            block->Size = leading;
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, block);
            remaining -= leading;
            aligned->Address = offset;
            aligned->Size = kind | remaining;
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&pActiveList, aligned, &hint);
            if (aligned->Address > pLastBlock->Address) pLastBlock = aligned;
            block = aligned;
        }
        if (remaining > size)
        {
            StoreBlock* tail = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_88_BSGraphics(pStoreBlockAllocator);
            tail->Address = offset + size;
            remaining -= size;
            tail->Size = kind | remaining;
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&pActiveList, tail, &hint);
            if (tail->Address > pLastBlock->Address) pLastBlock = tail;
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, tail);
        }
        block->Size = size | 0x80000000u;
        TotalAllocated += size;
        TotalFree -= size;
    }
    return block;
}
} }
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock

// @f4 0x141d4dcc0  bsgraphics/win32/BSD3DResourceCreator.cpp:581
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer {
extern void (__stdcall *imp_Sleep)(unsigned long);

struct Desc {
    uint64_t flags;
    uint64_t id;
    uint64_t size;
};

class ID3D11Device {
public:
    virtual void QueryInterface(); virtual void AddRef(); virtual void Release();
    virtual void Create(const Desc* desc, void* a, void* b);
};

extern volatile int BSGraphics_PresentBarrier;
extern ID3D11Device* pDeviceProxy;

void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer(char* self)
{
    Desc bufferdesc;
    bufferdesc.flags = 0x8000000;
    bufferdesc.id = 0x8b;
    bufferdesc.size = 0x20;
    while (BSGraphics_PresentBarrier)
        imp_Sleep(1);
    pDeviceProxy->Create(&bufferdesc, 0, self + 0x120);
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer

// @f4 0x141d4dd30  bsgraphics/win32/BSD3DResourceCreator.cpp:676
namespace ns_BSD3DResourceCreator_BufferAllocator_AllocateFor {
class BSEventFlag;

namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        void* pData;
        Buffer* pNext;
        ID3D11ShaderResourceView* pShaderResource;
        ID3D11UnorderedAccessView* pUnorderedAccess;
        BSEventFlag* pRequestEventToWait;
        unsigned int uiMaxDataSize, uiDataSize, uiRefCount;
        unsigned int SRAcquire, UAVAcquire, PendingRequests, DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}

class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            bool TryAlloc(BSGraphics::Buffer* __restrict apBuffer);
            unsigned char unk000[0x120];
            ID3D11Buffer* backingBuffer;
            unsigned int freeBytes;
        };
        bool AllocateFor(BSGraphics::Buffer* __restrict apBuffer);
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[0x40];
        unsigned int CurrAllocHeap, HeapsInUse;
    };
};

struct BufferBlock {
    unsigned char unk000[0x50];
    unsigned int offset;
    unsigned int size : 29;
    unsigned int flags : 3;
};

extern "C" BufferBlock* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap*, unsigned int, unsigned int);
extern ID3D11Device* pDeviceProxy;
extern volatile unsigned int BSGraphics_PresentBarrier;

inline bool BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::TryAlloc(BSGraphics::Buffer* __restrict apBuffer)
{
    const unsigned int heapSize = 128 * 1024 * 1024;
    bool success = false;
    if (apBuffer->uiMaxDataSize < heapSize && freeBytes >= apBuffer->uiMaxDataSize) {
        if (!backingBuffer) {
            D3D11_BUFFER_DESC desc = {
                heapSize, D3D11_USAGE_DEFAULT,
                D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER |
                D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS,
                0, D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS, 0
            };
            while (BSGraphics_PresentBarrier)
                Sleep(1);
            pDeviceProxy->CreateBuffer(&desc, 0, &backingBuffer);
        }
        BufferBlock* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(this, apBuffer->uiMaxDataSize, 16);
        if (block) {
            apBuffer->pBuffer = backingBuffer;
            apBuffer->HeapAllocated = true;
            apBuffer->uiMaxDataSize = block->size;
            apBuffer->DataOffset = block->offset;
            success = true;
        }
    }
    return success;
}

// src: PC_PDB_2019 0x141d4dd30
bool BSD3DResourceCreator::BufferAllocator::AllocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int visited = 0;
    bool allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    while (!allocated && ++visited < HeapsInUse) {
        if (++CurrAllocHeap == HeapsInUse)
            CurrAllocHeap = 0;
        D3DBufferHeap& heap = HeapA[CurrAllocHeap];
        allocated = heap.TryAlloc(apBuffer);
    }
    if (!allocated && HeapsInUse < 8) {
        CurrAllocHeap = HeapsInUse++;
        allocated = HeapA[CurrAllocHeap].TryAlloc(apBuffer);
    }
    return allocated;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_AllocateFor

// @f4 0x141d4dee0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_Request {
// BSTLocklessQueue_PtrMultiProdCons_Clear_Request: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_Request();

    uint64_t       table[0x2000];  // 0
    Bucket buckets[4];    // 10000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_Request()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_Request

// @f4 0x141d4df20  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_ResourceToEscalatePriority {
// BSTLocklessQueue_PtrMultiProdCons_Clear_ResourceToEscalatePriority: clears the object's 0x200-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_ResourceToEscalatePriority();

    uint64_t       table[0x40];  // 0
    Bucket buckets[4];    // 200
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_ResourceToEscalatePriority()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_ResourceToEscalatePriority

// @f4 0x141d4df60  bscore/bstlocklessqueue.h:101
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Clear {
// src: REASONED clears the ring storage and resets its indices.
void ClearRingStorage40000And2Indices(uint32_t* fields) {
    memset(fields, 0, 0x40000);
    fields[65536] = 0;
    fields[65568] = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Clear

// @f4 0x141d4dfb0  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_64_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4dfb0
template <>
void TLockingUserPool<64, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_64_BSGraphics

// @f4 0x141d4e070  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_80_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e070
template <>
void TLockingUserPool<80, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_80_BSGraphics

// @f4 0x141d4e130  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

class BSSmallBlockAllocator;

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

class BSNonReentrantSpinLock {
public:
    union {
        uint32_t uiLock;
        long lLock;
    };

    __forceinline void Lock()
    {
        SpinBackoff spin;
        if (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            do {
                spin.Wait();
            } while (_InterlockedCompareExchange(&lLock, 1, 0) != 0);
        }
        _mm_mfence();
    }

    __forceinline void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

namespace BSGraphics {
struct ResourceCacheAllocator {};
}

namespace BSSmallBlockAllocatorUtil {

struct BlockPage;

struct Pool {
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    uint32_t TotalFreeBlocks;
    uint32_t TotalAllocatedBlocks;
    uint32_t TotalBytes;
    uint32_t ElementSize;
};

class UserPoolBase {
public:
    virtual ~UserPoolBase();

protected:
    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    uint32_t InitialReserve;
    uint32_t BatchModeEnableCount;

    void* BaseAllocate();
    void BaseDeallocate(void* apPtr);
};

template <class TAlloc>
class ExternalAllocHelper {
public:
    void* ExternalAlloc(Pool& arPool);
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

template <int N, class TAlloc, class TLock>
class TLockingUserPool : public UserPoolBase, public ExternalAllocHelper<TAlloc> {
public:
    TLock MyLock;

    void* Allocate();
    void Deallocate(void* apPtr);
};

// src: PC_PDB_2019 0x141d4e130
template <>
void TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>::Deallocate(void* apPtr)
{
    BSAutoLock<BSNonReentrantSpinLock> l(MyLock);
    if (pOwner) {
        BaseDeallocate(apPtr);
    } else {
        this->ExternalDealloc(apPtr, MyPool);
    }
}

} // namespace BSSmallBlockAllocatorUtil
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics

// @f4 0x141d4e200  bsgraphics/win32/BSD3DResourceCreator.cpp:497
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeallocateBlock {
namespace {
struct StoreBlock {
  StoreBlock *left, *right;
  void *tree;
  size_t parentAndColor;
  char sizeIndex[0x30];
  unsigned offset, flagsAndSize;
  unsigned size() const { return flagsAndSize & 0x1fffffff; }
  unsigned allocated() const { return flagsAndSize & 0x80000000; }
  StoreBlock *parent() const {
    return reinterpret_cast<StoreBlock *>(parentAndColor & ~size_t(1));
  }
  template <bool next> static StoreBlock *adjacent(StoreBlock *node) {
    StoreBlock *result = 0;
    if (node) {
      StoreBlock *child = next ? node->right : node->left;
      if (child) {
        result = child;
        while (next ? result->left : result->right)
          result = next ? result->left : result->right;
      } else {
        StoreBlock *parent = node->parent();
        while (parent && !result) {
          if ((next ? parent->left : parent->right) == node)
            result = parent;
          else {
            node = parent;
            parent = parent->parent();
          }
        }
      }
    }
    return result;
  }
};
} // namespace
extern StoreBlock *BSTIntrusiveRBTree_Iterate_AddrAccess(StoreBlock *);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(void *, StoreBlock *);
extern void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(StoreBlock *);
extern void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(void *, StoreBlock *);
extern StoreBlock *BSTIntrusiveRBTree_GetSuccessor_AddrAccess(StoreBlock *);
extern void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(void *, StoreBlock *);
class BSD3DResourceCreator {
  class BufferAllocator {
    class D3DBufferHeap {
      StoreBlock *pSmallBlockA[16];
      unsigned SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
      void *pStoreBlockAllocator;
      StoreBlock *pFreeList, *pActiveList, *pLastBlock;
      void *pBuffer;
      unsigned TotalFree, TotalAllocated;
      StoreBlock *DeallocateBlock(StoreBlock *);
    };
  };
};
// src: PC_PDB_2019 0x141d4e200
StoreBlock *
BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::DeallocateBlock(
    StoreBlock *apStoreBlock) {
  unsigned size = apStoreBlock->size();
  TotalFree += size;
  TotalAllocated -= size;
  unsigned bucket = (size >> 8) - 1;
  if (bucket >= 16 ||
      SmallBlockFreeeCountA[bucket] > SmallBlockMaxFreeCountA[bucket]) {
    StoreBlock *previous = BSTIntrusiveRBTree_Iterate_AddrAccess(apStoreBlock);
    while (previous && !previous->allocated()) {
      BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, previous);
      previous->flagsAndSize += apStoreBlock->size();
      previous->flagsAndSize |= apStoreBlock->flagsAndSize & 0x20000000;
      if (apStoreBlock == pLastBlock)
        pLastBlock = BSTIntrusiveRBTree_Iterate_AddrAccess(apStoreBlock);
      BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(apStoreBlock);
      BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(pStoreBlockAllocator, apStoreBlock);
      apStoreBlock = previous;
      previous = StoreBlock::adjacent<false>(apStoreBlock);
    }
    StoreBlock *next = StoreBlock::adjacent<true>(apStoreBlock);
    while (next && !next->allocated()) {
      BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock(this, next);
      apStoreBlock->flagsAndSize += next->size();
      apStoreBlock->flagsAndSize |= next->flagsAndSize & 0x20000000;
      if (next == pLastBlock)
        pLastBlock = StoreBlock::adjacent<false>(next);
      BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(next);
      BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(pStoreBlockAllocator, next);
      next = BSTIntrusiveRBTree_GetSuccessor_AddrAccess(apStoreBlock);
    }
  }
  apStoreBlock->flagsAndSize &= 0x7fffffff;
  BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, apStoreBlock);
  return apStoreBlock;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeallocateBlock

// @f4 0x141d4e470  bsgraphics/win32/BSD3DResourceCreator.cpp:701
namespace ns_BSD3DResourceCreator_BufferAllocator_DeallocateFor {
struct ID3D11Buffer;
namespace BSGraphics {
    class Buffer {
    public:
        ID3D11Buffer* pBuffer;
        unsigned char resourceFields[0x40];
        unsigned int DataOffset;
        bool InvalidCpuData, HeapAllocated;
        volatile bool PendingCopy;
    };
}
struct StoreBlock {
    StoreBlock* left;
    StoreBlock* right;
    unsigned char bookkeeping[0x40];
    unsigned int offset;
};
namespace BSD3DResourceCreator {
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            unsigned char storage[0x110];
            StoreBlock* root;
            void* treeState;
            ID3D11Buffer* buffer;
            unsigned char tail[8];
            bool TryFree(BSGraphics::Buffer* __restrict apBuffer);
            StoreBlock* DeallocateBlock(StoreBlock* block);
            bool TryFreeInHeap(BSGraphics::Buffer* apBuffer) {
                const bool owns = apBuffer->pBuffer == buffer;
                if (owns) {
                    StoreBlock* node = root;
                    const unsigned int offset = apBuffer->DataOffset;
                    StoreBlock* best = 0;
                    unsigned int bestOffset = ~0u;
                    while (node && bestOffset != offset) {
                        unsigned int key = node->offset;
                        if (offset <= key && key < bestOffset) {
                            best = node;
                            bestOffset = key;
                        }
                        if (offset < key) node = node->left;
                        else if (offset > key) node = node->right;
                    }
                    if (best) DeallocateBlock(best);
                }
                return owns;
            }
        };
        D3DBufferHeap HeapA[8];
        unsigned char StoreBlockAllocator[64];
        unsigned int CurrAllocHeap, HeapsInUse;
        void DeallocateFor(BSGraphics::Buffer* __restrict apBuffer);
    };
}
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 2504, "buffer allocator layout");
static_assert(sizeof(BSGraphics::Buffer) == 80, "buffer layout");
// src: PC_PDB_2019 0x141d4e470
void BSD3DResourceCreator::BufferAllocator::DeallocateFor(BSGraphics::Buffer* __restrict apBuffer)
{
    unsigned int i = 0;
    bool found = HeapA[i].TryFree(apBuffer);
    while (!found && ++i < 8) {
        found = HeapA[i].TryFreeInHeap(apBuffer);
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_DeallocateFor

// @f4 0x141d4e520  bsgraphics/win32/BSD3DResourceCreator.cpp:264
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock {
extern "C" void* BSTIntrusiveRBTree_Iterate_AddrAccess(void* self);
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(void* self);
extern "C" void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(void* self, void* ptr);

struct D3DBufferHeap {
    uint8_t unk00[0x100];
    void* ptr100;
    uint8_t unk108[0x10];
    void* ptr118;
};

extern "C" void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock(D3DBufferHeap* self, void* apBlock)
{
    if (apBlock == self->ptr118) {
        self->ptr118 = BSTIntrusiveRBTree_Iterate_AddrAccess(apBlock);
    }
    BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove(apBlock);
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_88_BSGraphics(self->ptr100, apBlock);
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_DeleteActiveStoreBlock

// @f4 0x141d4e5d0  bsgraphics/win32/BSD3DResourceCreator.cpp:385
// src: PC_PDB_2019 0x141d4e5d0

struct Node {
    char f00[0x20];
    Node* left;   // 0x20
    Node* right;  // 0x28
    char f30[0x08];
    unsigned long long parent; // 0x38
    char f40[0x08];
    Node* next;   // 0x48
    unsigned int addr;     // 0x50
    unsigned int capFlags; // 0x54
};

struct Heap {
    Node* buckets[16]; // 0x00..0x80
    char f80[0x88];
    Node* root;        // 0x108
};

static __forceinline Node* findTreeCand(Node* tree, unsigned int sizeAndBucket) {
    Node* cand = 0;
    unsigned int bestCap = 0xffffffffu;
    while (tree != 0 && bestCap != sizeAndBucket) {
        unsigned int cap = tree->capFlags & 0x1fffffff;
        if (sizeAndBucket <= cap && cap < bestCap) {
            cand = tree;
            bestCap = cap;
        }
        if (sizeAndBucket < cap) {
            tree = tree->left;
        } else if (sizeAndBucket > cap) {
            tree = tree->right;
        }
    }
    return cand;
}

Node* LocalFn(Heap* self, unsigned int alignMask, unsigned int alignAdd, unsigned int sizeAndBucket) {
    unsigned int bucketIdx = (sizeAndBucket >> 8) - 1;
    Node* best = 0;
    if (bucketIdx < 16) {
        Node** bucket = &self->buckets[bucketIdx];
        do {
            if (best != 0) {
                break;
            }
            Node* head = *bucket;
            if (head != 0) {
                Node* cur = head;
                do {
                    unsigned int addr = cur->addr;
                    unsigned int off = ((addr + alignAdd) & alignMask) - addr;
                    if ((off & 0xff) == 0) {
                        unsigned int cap = cur->capFlags & 0x1fffffff;
                        if (cap >= off + sizeAndBucket) {
                            best = cur;
                        }
                    }
                    cur = cur->next;
                } while (best == 0 && cur != head);
            }
            ++bucketIdx;
            ++bucket;
        } while (bucketIdx < 16);
        if (best != 0) {
            return best;
        }
    }

    Node* cand = findTreeCand(self->root, sizeAndBucket);

    while (cand != 0 && best == 0) {
        Node* cur = cand;
        unsigned int bestScore = 0xffffffffu;
        do {
            unsigned int addr = cur->addr;
            unsigned int off = ((addr + alignAdd) & alignMask) - addr;
            if ((off & 0xff) == 0) {
                unsigned int cap = cur->capFlags & 0x1fffffff;
                if (cap >= off + sizeAndBucket) {
                    unsigned int score;
                    if (cand->capFlags & 0x20000000) {
                        score = 0xfffffffeu;
                    } else {
                        score = off + (cand == cur ? 1 : 0);
                    }
                    if (score < bestScore) {
                        best = cur;
                        bestScore = score;
                    }
                }
            }
            cur = cur->next;
        } while (cur != cand);

        Node* succ = 0;
        if (cand != 0) {
            Node* right = cand->right;
            if (right != 0) {
                succ = right;
                while (succ->left != 0) {
                    succ = succ->left;
                }
            } else {
                Node* p = (Node*)(cand->parent & ~1ULL);
                while (p != 0 && succ == 0) {
                    if (p->left == cand) {
                        succ = p;
                    } else {
                        cand = p;
                        p = (Node*)(p->parent & ~1ULL);
                    }
                }
            }
        }
        cand = succ;
    }
    return best;
}

// @f4 0x141d4e830  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Get {
namespace BSGraphics {
// A constant buffer that does not change.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ImmutableConstantBuffer {
    ImmutableConstantBuffer() : buffer(0), data(0), size(0), slot(0) {}

    void* buffer;
    void* data;
    uint64_t size;
    uint64_t slot;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
ImmutableConstantBuffer* ResourceCache<ImmutableConstantBuffer>::Get()
{
    void* memory = pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_32_BSGraphics();
    return memory ? new (memory) ImmutableConstantBuffer : 0;
}
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Get

// @f4 0x141d4e870  bsgraphics/bsgraphicsresourcecache.h:78
extern void *BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_80_BSGraphics(void *p);

void *BSGraphics_ResourceCache_BSGraphics_Buffer_Get(char *self) {
    char *p = (char *)BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_80_BSGraphics(*(void **)(self + 0x40));
    uint64_t zero = 0;
    char *r = (char *)zero;
    if (p) {
        r = p;
        *(uint64_t *)(p + 0x00) = zero;
        *(uint64_t *)(p + 0x08) = zero;
        *(uint64_t *)(p + 0x10) = zero;
        *(uint64_t *)(p + 0x18) = zero;
        *(uint64_t *)(p + 0x20) = zero;
        *(uint64_t *)(p + 0x28) = zero;
        *(int32_t *)(p + 0x30) = -1;
        *(uint64_t *)(p + 0x34) = zero;
        *(uint64_t *)(p + 0x3c) = zero;
        *(uint64_t *)(p + 0x44) = zero;
        *(uint16_t *)(p + 0x4c) = (uint16_t)zero;
        *(uint8_t *)(p + 0x4e) = (uint8_t)zero;
    }
    return r;
}

// @f4 0x141d4e8d0  bsgraphics/bsgraphicsresourcecache.h:78
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Get {
// src: PC_PDB_2019 0x141d4e8d0

class ID3D11Buffer;
class ID3D11ShaderResourceView;
class ID3D11UnorderedAccessView;
class ID3D11Query;


namespace BSSmallBlockAllocatorUtil
{
template <unsigned int Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

class StructuredBuffer
{
public:
    ID3D11Buffer* pBuffer;                        // +0x00
    ID3D11ShaderResourceView* pShaderResource;    // +0x08
    ID3D11UnorderedAccessView* pUnorderedAccess;  // +0x10
    ID3D11Buffer* pReadBackBuffer;                // +0x18
    ID3D11Query* pQuery;                          // +0x20
    BSEventFlag* pRequestEventToWait;             // +0x28
    struct HeaderType
    {
        unsigned int uiElements;     // +0x30
        unsigned int uiPendingCount; // +0x34
    };

    HeaderType Header;          // +0x30
    unsigned int uiRefCount;    // +0x38
    unsigned int uiUnknown;     // +0x3c
};

template <class Item>
class ResourceCache
{
public:
    Item* Get() const;

    char cAllocInstanceBuffer[64];   // +0x00
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;   // +0x40
};

template <class Item>
Item* ResourceCache<Item>::Get() const
{
    Item* pNew = (Item*)pAlloc->Allocate();
    if (pNew)
    {
        pNew->pBuffer = 0;
    pNew->pShaderResource = 0;
    pNew->pUnorderedAccess = 0;
    pNew->pReadBackBuffer = 0;
    pNew->pQuery = 0;
    pNew->pRequestEventToWait = 0;
    pNew->Header.uiElements = 0;
    pNew->Header.uiPendingCount = 0;
        pNew->uiRefCount = 0;
        return pNew;
    }
    return 0;
}
}

// The renderer reaches this cache; keeping the call emits the body.
BSGraphics::StructuredBuffer* GetCachedStructuredBuffer(const BSGraphics::ResourceCache<BSGraphics::StructuredBuffer>& rCache)
{
    return rCache.Get();
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Get

// @f4 0x141d4e930  bscore/bstintrusiverbtree.h:381
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}

// @f4 0x141d4e9a0  bscore/bstintrusiverbtree.h:381
void BSTIntrusiveRBTree_Iterate_FreeAccess();

void BSTIntrusiveRBTree_GetSuccessor_FreeAccess(void)
{
    BSTIntrusiveRBTree_Iterate_FreeAccess();
    return;
}

// @f4 0x141d4e9b0  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class DeferredTextureCopyInfo {
    char resourceStorage[40];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4e9b0
template <>
void BSGraphics::ResourceCache<BSGraphics::DeferredTextureCopyInfo>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Init

// @f4 0x141d4ea30  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class ImmutableConstantBuffer {
    char resourceStorage[32];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4ea30
template <>
void BSGraphics::ResourceCache<BSGraphics::ImmutableConstantBuffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Init

// @f4 0x141d4eab0  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Init {
class BSSmallBlockAllocator;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern BSSmallBlockAllocator* cbuffer_1072;

class MemoryManager {
public:
    static BSSmallBlockAllocator* GetSmallBlockAllocator() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return cbuffer_1072;
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);

};

namespace BSSmallBlockAllocatorUtil {
class UserPoolBase {
protected:
    UserPoolBase(BSSmallBlockAllocator* allocator, unsigned __int64 blockSize, unsigned int count);
    virtual ~UserPoolBase();

private:
    char poolState[0x30];
};

template <unsigned int BlockSize, class Allocator, class Lock>
class TLockingUserPool : public UserPoolBase {
public:
    __forceinline explicit TLockingUserPool(unsigned int count)
        : UserPoolBase(Allocator::GetAllocator(), BlockSize, count), lock() {}
    virtual ~TLockingUserPool();

private:
    Lock lock;
};
}

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : lockCount(0) {}

private:
    unsigned int lockCount;
};

namespace BSGraphics {
struct ResourceCacheAllocator {
    static BSSmallBlockAllocator* GetAllocator() {
        return MemoryManager::GetSmallBlockAllocator();
    }
};

class Buffer {
    char resourceStorage[80];
};

template <class Resource>
class ResourceCache {
public:
    void Init(unsigned int auiSize);

private:
    typedef BSSmallBlockAllocatorUtil::TLockingUserPool<
        sizeof(Resource), ResourceCacheAllocator, BSNonReentrantSpinLock> Pool;
    char cAllocInstanceBuffer[64];
    Pool* pAlloc;
};
}

// src: PC_PDB_2019 0x141d4eab0
template <>
void BSGraphics::ResourceCache<BSGraphics::Buffer>::Init(unsigned int auiSize) {
    if (!pAlloc)
        pAlloc = new (cAllocInstanceBuffer) Pool(auiSize);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Init

// @f4 0x141d4eb30  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Init {
class BSSmallBlockAllocator;

class MemoryManager {
public:
	static MemoryManager& GetSingleton();
	BSSmallBlockAllocator* GetSmallBlockAllocator() const { return pSmallBlockAllocator; }
protected:
	static void UpdateInitState(char* buffer, uint32_t* fence);

	char pad000[0x430];
	BSSmallBlockAllocator* pSmallBlockAllocator;   // 0x430
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
	if (MemoryManager_Instance_uiinitFence != 2)
		UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSNonReentrantSpinLock {
public:
	BSNonReentrantSpinLock() : uiLock(0) {}
	uint32_t uiLock;
};

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
	virtual ~UserPoolBase();
protected:
	UserPoolBase(BSSmallBlockAllocator* apAllocator, uint64_t auiBlockSize, uint32_t auiSize);

	char pad008[0x30];
};

template <uint32_t BLOCK_SIZE, class TAG, class LOCK>
class TLockingUserPool : public UserPoolBase {
public:
	__forceinline TLockingUserPool(uint32_t auiSize)
		: UserPoolBase(MemoryManager::GetSingleton().GetSmallBlockAllocator(), BLOCK_SIZE, auiSize)
	{
	}
	virtual ~TLockingUserPool();

	LOCK kLock;   // 0x38
};

}

namespace BSGraphics {

struct ResourceCacheAllocator;
class StructuredBuffer;

template <class T>
class ResourceCache {
public:
	void Init(uint32_t auiSize);

	typedef BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock> Allocator;

	char cAllocInstanceBuffer[64];
	Allocator* pAlloc;
};

// src: PC_PDB_2019 0x141d4eb30
template <class T>
void ResourceCache<T>::Init(uint32_t auiSize)
{
	if (!pAlloc)
		pAlloc = new (cAllocInstanceBuffer) Allocator(auiSize);
}

template void ResourceCache<StructuredBuffer>::Init(uint32_t auiSize);

}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Init

// @f4 0x141d4ebb0  bsgraphics/bsgraphicsresourcecache.h:59
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Init {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* cbuffer_1072;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*);

class BSNonReentrantSpinLock;
namespace BSGraphics { struct ResourceCacheAllocator; }

class __declspec(novtable) BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
{
public:
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(void* manager, uint32_t size, uint32_t count);
    virtual void Dummy() = 0;
    char pad[0x30];
    uint32_t extra;
};

namespace BSSmallBlockAllocatorUtil
{
    template <int N, class A, class L>
    class TLockingUserPool : public BSSmallBlockAllocatorUtil_UserPoolBase_ctor_
    {
    public:
        TLockingUserPool(void* manager, uint32_t count)
            : BSSmallBlockAllocatorUtil_UserPoolBase_ctor_(manager, N, count) { extra = 0; }
        virtual void Dummy();
    };
    template <int N, class A, class L>
    void TLockingUserPool<N, A, L>::Dummy() {}
}

template class BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock>;
typedef BSSmallBlockAllocatorUtil::TLockingUserPool<0x40, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> Pool40;

inline void* GetManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return cbuffer_1072;
}

namespace BSGraphics {
class Texture;
template <class T> class ResourceCache
{
public:
    void Init(unsigned int auiSize);
    char cAllocInstanceBuffer[64];
    Pool40* pAlloc;
};

// src: PC_PDB_2019 0x141d4ebb0
template <class T>
void ResourceCache<T>::Init(unsigned int auiSize)
{
    if (!pAlloc)
    {
        new (cAllocInstanceBuffer) Pool40(GetManager(), auiSize);
        pAlloc = (Pool40*)cAllocInstanceBuffer;
    }
}
template void ResourceCache<Texture>::Init(unsigned int);
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Init

// @f4 0x141d4ec30  bsgraphics/win32/BSD3DResourceCreator.cpp:568
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init {
// src: PDB 1.10.155 (BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init)
// BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::Init

namespace BSGraphics {
struct ResourceCacheAllocator {};
}


namespace BSSmallBlockAllocatorUtil {
template <unsigned int N, class Allocator, class Lock>
struct TLockingUserPool {
    void* Allocate();
};
}

struct StoreBlock {
    uint8_t reserved[0x50];
    uint32_t freeSize;
    uint32_t totalSize;
};

typedef BSSmallBlockAllocatorUtil::TLockingUserPool<88, BSGraphics::ResourceCacheAllocator, BSNonReentrantSpinLock> BlockPool;

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(void* tree, StoreBlock* block, uint32_t* result);
void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(void* heap, StoreBlock* block);

namespace BSD3DResourceCreator {
namespace BufferAllocator {

struct D3DBufferHeap {
    uint8_t reserved[0x100];
    BlockPool* pool;
    uint64_t reserved1;
    void* tree;
    StoreBlock* current;

    void Init(BlockPool* pool);
};

void D3DBufferHeap::Init(BlockPool* apAllocator) {
    this->pool = apAllocator;
    StoreBlock* block = static_cast<StoreBlock*>(apAllocator->Allocate());
    current = block;
    block->totalSize = 0x8000000;
    current->freeSize = 0;
    StoreBlock* previous = current;
    {
        uint32_t result;
        BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(&tree, previous, &result);
        if (previous->freeSize > current->freeSize)
            current = previous;
    }
    BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock(this, current);
}

}  // namespace BufferAllocator
}  // namespace BSD3DResourceCreator
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_Init

// @f4 0x141d4ecc0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert {
extern "C" bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_LeftRight(__int64 a0, __int64 a1, __int64 a2, __int64 a3);
extern "C" bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_RightLeft(__int64 a0, __int64 a1, __int64 a2, __int64 a3);

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(__int64 arpTreeRoot, __int64 apInsertNode, __int64 arpCurrent)
{
    __int64 pcurrent;
    __int64 pparent;
    unsigned int uKey;
    unsigned int uCurKey;
    unsigned char bFound;
    unsigned char cRed;
    __int64 pcurrentLocal;
    __int64 pInsertLocal;

    pcurrent = *(__int64*)arpTreeRoot;
    if (pcurrent == 0)
    {
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = 1;
        *(__int64*)(apInsertNode + 0x10) = arpTreeRoot;
        *(__int64*)arpTreeRoot = apInsertNode;
        *(__int64*)arpCurrent = apInsertNode;
        return;
    }

    uKey = *(unsigned int*)(apInsertNode + 0x50);
    bFound = 0;

    while (1)
    {
        uCurKey = *(unsigned int*)(pcurrent + 0x50);
        pparent = pcurrent;
        pcurrentLocal = pcurrent;

        if (uKey < uCurKey)
        {
            pcurrent = *(__int64*)pcurrent;
        }
        else if (uKey > uCurKey)
        {
            pcurrent = *(__int64*)(pcurrent + 8);
        }
        else
        {
            *(__int64*)arpCurrent = pcurrent;
            bFound = 1;
        }

        if (pcurrent == 0)
            break;

        if (bFound)
            return;
    }

    if (!bFound)
    {
        pInsertLocal = apInsertNode;
        *(__int64*)apInsertNode = 0;
        *(__int64*)(apInsertNode + 8) = 0;
        *(__int64*)(apInsertNode + 0x18) = pparent & ~1;
        (&(*(unsigned long long**)(apInsertNode + 0x10)))[0] = (unsigned __int64 *)(arpTreeRoot);

        if (uKey < *(unsigned int*)(pparent + 0x50))
            *(__int64*)pparent = apInsertNode;
        else
            *(__int64*)(pparent + 8) = apInsertNode;

        cRed = (unsigned char)(~*(__int64*)(pparent + 0x18));
        if (cRed & 1)
        {
            while (1)
            {
                __int64 pGrand = *(__int64*)(pparent + 0x18) & ~1;

                if (pparent == *(__int64*)pGrand)
                {
                    if (BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_LeftRight(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }
                else
                {
                    if (BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_AddrAccess_RightLeft(arpTreeRoot, (__int64)&pInsertLocal, (__int64)&pcurrentLocal, pGrand))
                        break;
                }

                pparent = pcurrentLocal;
            }
        }

        *(__int64*)arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert

// @f4 0x141d4ede0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert {
// The PDB name is a static member of a red-black tree template over anonymous-namespace types, which this
// file cannot spell; the function keeps its address placeholder.

struct StoreBlock {
    uint64_t uiStart;
    uint64_t uiSize;
    uint64_t pPrevBlock;
    uint64_t pNextBlock;
    StoreBlock* pLeft;
    StoreBlock* pRight;
    StoreBlock** ppTreeRoot;
    uint64_t uiParentAndColor;
    uint64_t uiUser40;
    uint64_t uiUser48;
    uint32_t uiUser50;
    uint32_t uiKeyAndFlags;
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_LeftRight(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);
bool BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_RightLeft(StoreBlock** arpTreeRoot, StoreBlock** apNode, StoreBlock** apParent, StoreBlock* apGrandParent);

static inline bool IsRed(const StoreBlock* apNode)
{
    return ((uint8_t)~(uint8_t)apNode->uiParentAndColor & 1) != 0;
}

void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(StoreBlock** arpTreeRoot, StoreBlock* apInsertNode, StoreBlock** arpCurrent)
{
    StoreBlock* pcurrent = *arpTreeRoot;
    if (!pcurrent) {
        apInsertNode->pLeft = nullptr;
        apInsertNode->pRight = nullptr;
        apInsertNode->uiParentAndColor = 1;
        apInsertNode->ppTreeRoot = arpTreeRoot;
        *arpTreeRoot = apInsertNode;
        *arpCurrent = apInsertNode;
        return;
    }
    uint32_t uiKey = apInsertNode->uiKeyAndFlags & 0x1fffffff;
    StoreBlock* pparent;
    StoreBlock* plast;
    bool bFound = false;
    do {
        uint32_t uiCurrentKey = pcurrent->uiKeyAndFlags;
        plast = pcurrent;
        pparent = pcurrent;
        uiCurrentKey &= 0x1fffffff;
        if (uiKey < uiCurrentKey) {
            pcurrent = pcurrent->pLeft;
        } else if (uiKey > uiCurrentKey) {
            pcurrent = pcurrent->pRight;
        } else {
            *arpCurrent = pcurrent;
            bFound = true;
        }
    } while (pcurrent && !bFound);
    if (bFound) {
        return;
    }
    StoreBlock* pnode = apInsertNode;
    apInsertNode->pLeft = nullptr;
    apInsertNode->pRight = nullptr;
    apInsertNode->uiParentAndColor = (uint64_t)plast & ~1ull;
    (&apInsertNode->ppTreeRoot)[0] = arpTreeRoot;
    if (uiKey < (plast->uiKeyAndFlags & 0x1fffffff)) {
        plast->pLeft = apInsertNode;
    } else {
        plast->pRight = apInsertNode;
    }
    if (IsRed(plast)) {
        for (;;) {
            StoreBlock* pgrandparent = (StoreBlock*)(plast->uiParentAndColor & ~1ull);
            bool bDone;
            if (plast == pgrandparent->pLeft) {
                bDone = BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_LeftRight(arpTreeRoot, &pnode, &pparent, pgrandparent);
            } else {
                bDone = BSTIntrusiveRBTree_ResolveInsertUpwards_StoreBlock_uint_FreeAccess_RightLeft(arpTreeRoot, &pnode, &pparent, pgrandparent);
            }
            if (bDone) {
                break;
            }
            plast = pparent;
        }
    }
    *arpCurrent = apInsertNode;
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert

// @f4 0x141d4ef20  bsgraphics/win32/BSD3DResourceCreator.cpp:251
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock {
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(void* self, void* param, void* out);

struct Obj {
    uint8_t unk00[0x110];
    void* unk110;
    void* unk118;
};

extern "C" void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock(Obj* self, Obj* apBlock)
{
    uint64_t local;
    BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Insert(reinterpret_cast<uint8_t*>(self) + 0x110, apBlock, &local);
    void* current = self->unk118;
    uint32_t currentVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(current) + 0x50);
    uint32_t otherVal = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apBlock) + 0x50);
    if (otherVal > currentVal) {
        self->unk118 = apBlock;
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertActiveStoreBlock

// @f4 0x141d4ef70  bsgraphics/win32/BSD3DResourceCreator.cpp:275
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock {
// A scatter-table entry: the tree links at 0x20, the bucket-list links at 0x40
// and the key in bits 8..28 of the word at 0x54.  src: reasoned name
struct StoreBlock {
    char pad00[0x20];
    StoreBlock* left;      // +0x20
    StoreBlock* right;     // +0x28
    StoreBlock* parent;    // +0x30
    uint64_t color;         // +0x38
    StoreBlock* prev;      // +0x40
    StoreBlock* next;      // +0x48
    char pad50[4];
    uint32_t keyAndFlags;   // +0x54
};

// The overflow tree.  src: reasoned name
struct ScatterTree {
    StoreBlock* root;      // +0x00
};

// The table: sixteen direct buckets at 0x00, their counts at 0x80, and the
// overflow tree at 0x108.  src: reasoned name
struct D3DBufferHeap {
    StoreBlock* buckets[16];  // +0x000
    uint32_t counts[16];       // +0x080
    char padC0[0x48];
    ScatterTree tree;          // +0x108
    void InsertFreeBlock(StoreBlock* node);
};

// Inserts the entry into the overflow tree and reports the entry it found.
// src: reasoned name
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(ScatterTree* tree, StoreBlock* node, StoreBlock** found);

// Adds an entry to its bucket, or to the overflow tree when its key has no
// direct bucket.  src: reasoned name
void D3DBufferHeap::InsertFreeBlock(StoreBlock* node)
{
    uint32_t index = ((node->keyAndFlags >> 8) & 0x1FFFFF) - 1;

    if (index < 16)
    {
        if (buckets[index] == 0)
        {
            node->next = node;
            node->prev = node;
            buckets[index] = node;
        }
        else
        {
            node->next = buckets[index];
            node->prev = buckets[index]->prev;
            buckets[index]->prev->next = node;
            buckets[index]->prev = node;
            buckets[index] = node;
        }
        counts[index]++;
    }
    else
    {
        StoreBlock* found = 0;
        BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Insert(&tree, node, &found);

        StoreBlock* link = found;
        if (link == node)
        {
            node->keyAndFlags |= 0x40000000;
            node->next = node;
            node->prev = node;
        }
        else
        {
            node->next = link;
            node->prev = link->prev;
            link->prev->next = node;
            link->prev = node;
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_InsertFreeBlock

// @f4 0x141d4f0c0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_Request {
struct LockFreeQueue {
    void* items[0x2000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_Next_Request();
};

// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Next_Request() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x1fff];
            items[head & 0x1fff] = nullptr;
            _mm_mfence();
            long tail = readTail;
            if (!items[readTail & 0x1fff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x1fff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_Request

// @f4 0x141d4f180  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_ResourceToEscalatePriority {
// Lock-free ring of 64 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[64];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x3f];
    ring->slots[reserved & 0x3f] = 0;
    _mm_mfence();
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x3f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_ResourceToEscalatePriority

// @f4 0x141d4f240  bscore/bstlocklessqueue.h:144
namespace ns_BSTLocklessQueue_PtrSingleProdCons_Next_BSGraphics {
// A single-reader ring of 0x8000 pointers.
struct Ring
{
    void* BSTLocklessQueue_PtrSingleProdCons_Next_BSGraphics(); // pop

    void*             items[0x8000]; // 0x00000
    volatile uint32_t read;          // 0x40000
    uint8_t           unk40004[0x7c];
    volatile uint32_t write;         // 0x40080
};

void* Ring::BSTLocklessQueue_PtrSingleProdCons_Next_BSGraphics()
{
    uint32_t w = write;
    if (read == w)
    {
        return NULL;
    }
    void* item = items[read];
    read = (read + 1) & 0x7fff;
    _mm_mfence();
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrSingleProdCons_Next_BSGraphics

// @f4 0x141d4f280  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_Request {
struct Object;

struct Object
{
    uint8_t pad0[0x38000];
    unsigned char m38000; // +0x38000
};

void BSTLocklessQueue_PtrMultiProdCons_Add_Request(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_Request(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_Request(&apArg1->m38000);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_Request

// @f4 0x141d4f290  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_ResourceToEscalatePriority {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_ResourceToEscalatePriority(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_ResourceToEscalatePriority(&apArg1->m200);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_ResourceToEscalatePriority

// @f4 0x141d4f2a0  bsgraphics/win32/BSD3DResourceCreator.cpp:172
namespace ns_AddrAccess_QKey {
struct StoreBlock
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t AddrAccess_QKey(const StoreBlock* apBlock)
{
    return apBlock->value;
}
}   // namespace ns_AddrAccess_QKey

// @f4 0x141d4f2b0  bsgraphics/win32/BSD3DResourceCreator.cpp:188
namespace ns_FreeAccess_QKey {
struct StoreBlock {
    char pad00[0x54];
    uint32_t packed;  // 54 (low 29 bits: value, top 3 bits: flags)

    uint32_t FreeAccess_QKey() const;
};

// The low 29 bits of the packed word at +0x54.
uint32_t StoreBlock::FreeAccess_QKey() const
{
    return packed & 0x1fffffff;
}
}   // namespace ns_FreeAccess_QKey

// @f4 0x141d4f2c0  bsgraphics/win32/BSD3DResourceCreator.cpp:147
__int64 TAccess_AddrAccessNode_QLeftChild(const __int64* value)
{
    return *value;
}

// @f4 0x141d4f2d0  bsgraphics/win32/BSD3DResourceCreator.cpp:147
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* TAccess_FreeAccessNode_QLeftChild(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}

// @f4 0x141d4f2e0  bsgraphics/win32/BSD3DResourceCreator.cpp:97
__int64 RBTNode_QLeftChild(const __int64* value)
{
    return *value;
}

// @f4 0x141d4f2f0  bsgraphics/win32/BSD3DResourceCreator.cpp:174
int AddrAccess_QMaxKeyValue()
{
    return -1;
}

// @f4 0x141d4f300  bsgraphics/win32/BSD3DResourceCreator.cpp:190
// Always returns -1.
int32_t FreeAccess_QMaxKeyValue()
{
    return -1;
}

// @f4 0x141d4f310  bsgraphics/win32/BSD3DResourceCreator.cpp:166
void* AddrAccessNode_QNode_BSD3DResourceCreator(void* value)
{
    return value;
}

// @f4 0x141d4f320  bsgraphics/win32/BSD3DResourceCreator.cpp:164
void* AddrAccessNode_QNode_BSD3DResourceCreator_2(void* value)
{
    return value;
}

// @f4 0x141d4f330  bsgraphics/win32/BSD3DResourceCreator.cpp:182
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode_BSD3DResourceCreator(void* self)
{
    return (char*)self + 0x20;
}

// @f4 0x141d4f340  bsgraphics/win32/BSD3DResourceCreator.cpp:180
// lea rax, [rcx + 0x20]. // src: reasoned name

void* FreeAccessNode_QNode_BSD3DResourceCreator_2(void* self)
{
    return (char*)self + 0x20;
}

// @f4 0x141d4f350  bscore/bstintrusiverbtree.h:28
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_LeftRight_QOtherSide_AddrAccess(void** block)
{
    return block[1];
}

// @f4 0x141d4f360  bscore/bstintrusiverbtree.h:28
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QOtherSide_FreeAccess(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}

// @f4 0x141d4f370  bscore/bstintrusiverbtree.h:36
__int64 BSTIntrusiveRBTree_RightLeft_QOtherSide_AddrAccess(const __int64* value)
{
    return *value;
}

// @f4 0x141d4f380  bscore/bstintrusiverbtree.h:36
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QOtherSide_FreeAccess(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}

// @f4 0x141d4f390  bsgraphics/win32/BSD3DResourceCreator.cpp:143
namespace ns_TAccess_AddrAccessNode_QParent {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* apBlock) {
    return static_cast<uint64_t>(apBlock[3]) & 0xfffffffffffffffe;
}
}   // namespace ns_TAccess_AddrAccessNode_QParent

// @f4 0x141d4f3a0  bsgraphics/win32/BSD3DResourceCreator.cpp:143
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt38ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[7]) & 0xfffffffffffffffe;
}

// @f4 0x141d4f3b0  bsgraphics/win32/BSD3DResourceCreator.cpp:89
namespace ns_RBTNode_QParent {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint64_t MaskQwordAt18ByFFFFFFFFFFFFFFFE(const uint64_t* fields) {
    return static_cast<uint64_t>(fields[3]) & 0xfffffffffffffffe;
}
}   // namespace ns_RBTNode_QParent

// @f4 0x141d4f3c0  bsgraphics/win32/BSD3DResourceCreator.cpp:151
// Answers the block's secondary link.
void* TAccess_AddrAccessNode_QRightChild(void** block)
{
    return block[1];
}

// @f4 0x141d4f3d0  bsgraphics/win32/BSD3DResourceCreator.cpp:151
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* TAccess_FreeAccessNode_QRightChild(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}

// @f4 0x141d4f3e0  bsgraphics/win32/BSD3DResourceCreator.cpp:99
// Answers the block's secondary link.
void* RBTNode_QRightChild(void** block)
{
    return block[1];
}

// @f4 0x141d4f3f0  bsgraphics/win32/BSD3DResourceCreator.cpp:155
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* TAccess_AddrAccessNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x141d4f400  bsgraphics/win32/BSD3DResourceCreator.cpp:155
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* TAccess_FreeAccessNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}

// @f4 0x141d4f410  bsgraphics/win32/BSD3DResourceCreator.cpp:105
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* RBTNode_QRootPtr(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x141d4f420  bscore/bstintrusiverbtree.h:27
namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_AddrAccess {
struct StoreBlock
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t BSTIntrusiveRBTree_LeftRight_QThisSide_AddrAccess(const StoreBlock* apNode)
{
    return apNode->value;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_QThisSide_AddrAccess

// @f4 0x141d4f430  bscore/bstintrusiverbtree.h:27
// mov rax, qword ptr [rcx + 0x20]. // src: reasoned name

void* BSTIntrusiveRBTree_LeftRight_QThisSide_FreeAccess(void* self, void* a2)
{
    return *(void**)((char*)self + 0x20);
}

// @f4 0x141d4f440  bscore/bstintrusiverbtree.h:35
// Answers the block's secondary link.
void* BSTIntrusiveRBTree_RightLeft_QThisSide_AddrAccess(void** block)
{
    return block[1];
}

// @f4 0x141d4f450  bscore/bstintrusiverbtree.h:35
// mov rax, qword ptr [rcx + 0x28]. // src: reasoned name

void* BSTIntrusiveRBTree_RightLeft_QThisSide_FreeAccess(void* self, void* a2)
{
    return *(void**)((char*)self + 0x28);
}

// @f4 0x141d4f460  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_AddrAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_AddrAccess_Remove

// @f4 0x141d4f5f0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove {
struct TaggedRBNode {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    TaggedRBNode* left;
    TaggedRBNode* right;
    TaggedRBNode** rootPtr;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_LeftRight(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);
extern bool BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_RightLeft(TaggedRBNode** rootPtr, TaggedRBNode*& x, TaggedRBNode*& xParent);

// src: reasoned name (intrusive red-black tree node unlink with bit-0 color tag)
void UnlinkTaggedRBNode(TaggedRBNode* node) {
    bool isBlack = node->IsBlack();
    TaggedRBNode** rootPtr = node->rootPtr;
    TaggedRBNode* x;
    TaggedRBNode* pparent;
    TaggedRBNode* y = node;
    TaggedRBNode* cx;
    TaggedRBNode* cp;

    TaggedRBNode* left = node->left;
    TaggedRBNode* right = 0;
    if (left == 0) {
        cx = node->right;
        x = cx;
    } else {
        right = node->right;
        if (right == 0) {
            cx = left;
            x = cx;
        } else {
            y = right;
            while (y->left != 0) {
                y = y->left;
            }
            cx = y->right;
            x = cx;
        }
    }

    if (y == node) {
        cp = node->GetParent();
        pparent = cp;
        if (cx != 0) {
            cx->SetParent(cp);
        }
        if (cp != 0) {
            if (node == cp->left) {
                cp->left = cx;
            } else {
                cp->right = cx;
            }
        } else {
            *rootPtr = cx;
        }
    } else {
        left->SetParent(y);
        y->left = left;
        if (right == y) {
            cp = y;
            pparent = cp;
        } else {
            cp = y->GetParent();
            pparent = cp;
            if (cx != 0) {
                cx->SetParent(cp);
            }
            cp->left = cx;
            y->right = right;
            right->SetParent(y);
        }
        TaggedRBNode* nodeParent = node->GetParent();
        if (nodeParent != 0) {
            if (node == nodeParent->left) {
                nodeParent->left = y;
            } else {
                nodeParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->SetParent(nodeParent);
        bool yBlack = y->IsBlack();
        y->SetBlack(isBlack);
        isBlack = yBlack;
    }

    if (isBlack) {
        bool done = false;
        while (!done && cx != *rootPtr && (cx == 0 || cx->IsBlack())) {
            if (cx == cp->left) {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_LeftRight(rootPtr, x, pparent);
            } else {
                done = BSTIntrusiveRBTree_RebalanceAfterRemove_StoreBlock_uint_FreeAccess_RightLeft(rootPtr, x, pparent);
            }
            if (!done) {
                cx = x;
                cp = pparent;
            } else {
                cx = x;
            }
        }
        if (cx != 0) {
            cx->SetBlack(true);
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove

// @f4 0x141d4f790  bsgraphics/win32/BSD3DResourceCreator.cpp:319
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock {
struct ID3D11Buffer;
namespace {
    class StoreBlockAlloc;
    struct StoreBlock {
        unsigned char activeTreeNode[0x20];
        StoreBlock* left;
        StoreBlock* right;
        StoreBlock** tree;
        uintptr_t parentAndColor;
        StoreBlock* previous;
        StoreBlock* next;
        unsigned int offset;
        unsigned int sizeAndFlags;
        enum { sizeMask = 0x1fffffff, inFreeTree = 0x40000000 };
        StoreBlock* Parent() const {
            return reinterpret_cast<StoreBlock*>(parentAndColor & ~uintptr_t(1));
        }
        void SetParent(StoreBlock* parent) {
            parentAndColor = (parentAndColor & 1) | reinterpret_cast<uintptr_t>(parent);
        }
    };
}
class BSD3DResourceCreator {
public:
    class BufferAllocator {
    public:
        class D3DBufferHeap {
        public:
            void RemoveFreeBlock(StoreBlock* apFreeBlock);
            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16], SmallBlockMaxFreeCountA[16];
            StoreBlockAlloc* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            ID3D11Buffer* pBuffer;
            unsigned int TotalFree, TotalAllocated;
        };
    };
};
extern "C" void BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove(StoreBlock*);

// src: PC_PDB_2019 0x141d4f790
void BSD3DResourceCreator::BufferAllocator::D3DBufferHeap::RemoveFreeBlock(StoreBlock* apFreeBlock)
{
    const unsigned int bucket = ((apFreeBlock->sizeAndFlags & StoreBlock::sizeMask) >> 8) - 1;
    if (bucket < 16) {
        StoreBlock* next = apFreeBlock->next;
        if (next == apFreeBlock) {
            pSmallBlockA[bucket] = 0;
        } else {
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = apFreeBlock->next;
            if (pSmallBlockA[bucket] == apFreeBlock)
                pSmallBlockA[bucket] = next;
        }
        --SmallBlockFreeeCountA[bucket];
    } else if (apFreeBlock->sizeAndFlags & StoreBlock::inFreeTree) {
        StoreBlock* next = apFreeBlock->next;
        if (next != apFreeBlock) {
            StoreBlock** root = &pFreeList;

            next->parentAndColor = (apFreeBlock->parentAndColor & 1)
                ? next->parentAndColor | 1 : next->parentAndColor & ~uintptr_t(1);
            StoreBlock* parent = apFreeBlock->Parent();
            next->SetParent(parent);
            if (!parent)
                *root = next;
            else if (parent->left == apFreeBlock)
                parent->left = next;
            else
                parent->right = next;
            next->left = apFreeBlock->left;
            if (next->left)
                next->left->SetParent(next);
            next->right = apFreeBlock->right;
            if (next->right)
                next->right->SetParent(next);
            next->tree = root;
            next->sizeAndFlags |= StoreBlock::inFreeTree;
            next->previous = apFreeBlock->previous;
            apFreeBlock->previous->next = next;
        } else {
            BSTIntrusiveRBTree_StoreBlock_unsigned_int_A0xae24bf95_FreeAccess_Remove(apFreeBlock);
        }
        apFreeBlock->sizeAndFlags &= ~StoreBlock::inFreeTree;
    } else {
        apFreeBlock->next->previous = apFreeBlock->previous;
        apFreeBlock->previous->next = apFreeBlock->next;
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_RemoveFreeBlock

// @f4 0x141d4fc20  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_DeferredTextureCopyInfo_Shutdown

// @f4 0x141d4fc50  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_ImmutableConstantBuffer_Shutdown

// @f4 0x141d4fc80  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Buffer_Shutdown

// @f4 0x141d4fcb0  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_StructuredBuffer_Shutdown

// @f4 0x141d4fce0  bsgraphics/bsgraphicsresourcecache.h:71
namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown {
class Object
{
public:
	virtual void Destroy(bool abFree);
};

void BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown(char* apThis)
{
	(*reinterpret_cast<Object**>(apThis + 0x40))->Destroy(false);
	*reinterpret_cast<Object**>(apThis + 0x40) = 0;
}
}   // namespace ns_BSGraphics_ResourceCache_BSGraphics_Texture_Shutdown

// @f4 0x141d4fd30  bsgraphics/win32/BSD3DResourceCreator.cpp:598
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc {
struct Block
{
    char pad00[0x50];
    uint32_t field50;           // 0x50
    uint32_t sizeAndFlags;      // 0x54
};

struct Buffer
{
    void* owner;                // 0x00
    char pad08[0x28];
    uint32_t size;              // 0x30
    char pad34[0x14];
    uint32_t field48;           // 0x48
    char pad4c;
    bool flag4d;                // 0x4d
};

struct D3DBufferHeap
{
    char pad00[0x120];
    void* current;              // 0x120
    uint32_t limit;             // 0x128

    void BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
    Block* BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(uint32_t size, uint32_t alignment);
    bool BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc(Buffer* req);
};

bool D3DBufferHeap::BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc(Buffer* apBuffer)
{
    bool result = false;
    if (apBuffer->size < 0x8000000 && limit >= apBuffer->size)
    {
        if (!current)
            BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateD3DBuffer();
        Block* block = BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_AllocateBlock(apBuffer->size, 0x10);
        if (block)
        {
            apBuffer->owner = current;
            apBuffer->flag4d = true;
            apBuffer->size = block->sizeAndFlags & 0x1fffffff;
            apBuffer->field48 = block->field50;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryAlloc

// @f4 0x141d4fdc0  bsgraphics/win32/BSD3DResourceCreator.cpp:623
namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryFree {
namespace BSGraphics
{
    class Buffer
    {
    public:
        void* pBuffer;
        void* pData;
        Buffer* pNext;
        void* pShaderResource;
        void* pUnorderedAccess;
        void* pRequestEventToWait;
        unsigned int uiMaxDataSize;
        unsigned int uiDataSize;
        unsigned int uiRefCount;
        unsigned int SRAcquire;
        unsigned int UAVAcquire;
        unsigned int PendingRequests;
        unsigned int DataOffset;
    };
}

struct StoreBlock
{
    StoreBlock* pLeft;
    StoreBlock* pRight;
    void* unk10[8];
    unsigned int uiOffset;
};

namespace BSD3DResourceCreator
{
    namespace BufferAllocator
    {
        class D3DBufferHeap
        {
        public:
            bool TryFree(BSGraphics::Buffer* apBuffer);
            void DeallocateBlock(StoreBlock* apBlock);

            StoreBlock* pSmallBlockA[16];
            unsigned int SmallBlockFreeeCountA[16];
            unsigned int SmallBlockMaxFreeCountA[16];
            void* pStoreBlockAllocator;
            StoreBlock* pFreeList;
            StoreBlock* pActiveList;
            StoreBlock* pLastBlock;
            void* pBuffer;
            unsigned int TotalFree;
            unsigned int TotalAllocated;
        };

        // src: PC_PDB_2019 0x141d4fdc0
        bool D3DBufferHeap::TryFree(BSGraphics::Buffer* apBuffer)
        {
            bool bOwned = apBuffer->pBuffer == pBuffer;
            if (bOwned)
            {
                StoreBlock* pNode = pActiveList;
                unsigned int uiKey = apBuffer->DataOffset;
                StoreBlock* pBest = 0;
                unsigned int uiBestKey = 0xFFFFFFFF;
                while (pNode)
                {
                    if (uiBestKey == uiKey)
                        break;
                    unsigned int uiNodeKey = pNode->uiOffset;
                    if (uiNodeKey >= uiKey)
                    {
                        if (uiNodeKey < uiBestKey)
                        {
                            pBest = pNode;
                            uiBestKey = uiNodeKey;
                        }
                    }
                    if (uiKey < uiNodeKey)
                        pNode = pNode->pLeft;
                    else if (uiKey > uiNodeKey)
                        pNode = pNode->pRight;
                }
                if (pBest)
                    DeallocateBlock(pBest);
            }
            return bOwned;
        }
    }
}
}   // namespace ns_BSD3DResourceCreator_BufferAllocator_D3DBufferHeap_TryFree

// @f4 0x142af7210  bsgraphics/win32/BSD3DResourceCreator.cpp:26
namespace ns_init_iMaxNumberOfCopiesPerFrame {
// src: placeholder name init_iMaxNumberOfCopiesPerFrame (dynamic initializer for 'iMaxNumberOfCopiesPerFrame', PC_PDB_2019 0x142af7210)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame;
extern void atexit_iMaxNumberOfCopiesPerFrame();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};


struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&iMaxNumberOfCopiesPerFrame);
    }
};

int init_iMaxNumberOfCopiesPerFrame()
{
    reinterpret_cast<SettingInit &>(iMaxNumberOfCopiesPerFrame).SettingInit::SettingInit();
    return atexit(atexit_iMaxNumberOfCopiesPerFrame);
}
}   // namespace ns_init_iMaxNumberOfCopiesPerFrame

// @f4 0x142af7280  bsgraphics/win32/BSD3DResourceCreator.cpp:67
namespace ns_init_pDeviceProxy {
void atexit_pDeviceProxy();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_pDeviceProxy()
{
    atexit_atonexit(atexit_pDeviceProxy);
}
}   // namespace ns_init_pDeviceProxy

// @f4 0x142bff900
namespace ns_atexit_iMaxNumberOfCopiesPerFrame {
// src: placeholder name atexit_iMaxNumberOfCopiesPerFrame (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff900)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame;

void atexit_iMaxNumberOfCopiesPerFrame()
{
    iMaxNumberOfCopiesPerFrame.~SettingT();
}
}   // namespace ns_atexit_iMaxNumberOfCopiesPerFrame

// @f4 0x142bff950
namespace ns_atexit_pDeviceProxy {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_pDeviceProxy()
{
}
}   // namespace ns_atexit_pDeviceProxy
