#include "f4_common.h"
#include <windows.h>
#include <d3d11.h>
#include <new>

extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence
extern ID3D11Device* BSGraphics_pDevice;   // the renderer's D3D11 device, real symbol unknown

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
    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
inline void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }

class BSThread
{
public:
    enum StackSize
    {
    };

    BSThread();
    virtual ~BSThread();

    bool Initialize(StackSize eStackSize, const char* apName);
    void SetThreadPriority(int aiPriority);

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
    explicit BSSemaphore(long aiCount) : hSemaphore(CreateSemaphoreA(NULL, aiCount, aiCount, NULL)) {}
    ~BSSemaphore();

    HANDLE hSemaphore;   // name is a guess
};

class BSEventFlag
{
public:
    explicit BSEventFlag(bool abManualReset = false) : hEvent(CreateEventA(NULL, abManualReset, FALSE, NULL)) {}
    ~BSEventFlag();

    HANDLE hEvent;
};

template <class T> struct BSTAtomicValue
{
    BSTAtomicValue() : value(0) {}
    T value;
};

class BSNonReentrantSpinLock
{
public:
    BSNonReentrantSpinLock() : uiLockCount(0) {}
    unsigned int uiLockCount;   // name is a guess
};

namespace BSGraphics
{
    class Texture;
    class Buffer;
    class StructuredBuffer;
    struct ImmutableConstantBuffer;
    struct DeferredTextureCopyInfo;

    template <class T> class ResourceCache
    {
    public:
        ResourceCache() : pPool(NULL) {}
        void Init(unsigned int auiCount);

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
    template <class T, unsigned int N, unsigned int M> class ObjMultiProdCons;

    template <class T, unsigned int N, unsigned int M> class PtrMultiProdCons
    {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown
    };

    template <class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase
    {
        template <class T2, unsigned int N2, unsigned int M2> friend class ObjMultiProdCons;

        ObjQueueBase();

    public:
        T aEntries[N];
        Ptr kUnknownA;   // meaning unknown
        Ptr kUnknownB;   // meaning unknown
    };

    template <class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M>
    {
    public:
        ObjMultiProdCons() {}
    };

    template <class T, unsigned int N> class PtrSingleProdCons
    {
    public:
        PtrSingleProdCons()
        {
            memset(apTable, 0, sizeof(apTable));
            uiHead = 0;
            uiTail = 0;
        }

        T* apTable[N];
        __declspec(align(128)) volatile unsigned int uiHead;   // name is a guess
        __declspec(align(128)) volatile unsigned int uiTail;   // name is a guess
    };
}

class BSD3DResourceCreator : public BSThread
{
public:
    struct Request
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        uint64_t uiUnknown20;   // meaning unknown
        uint64_t uiUnknown28;   // meaning unknown
        uint64_t uiUnknown30;   // meaning unknown
    };

    struct ResourceToEscalatePriority
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    class BufferAllocator
    {
    public:
        class D3DBufferHeap
        {
        public:
            D3DBufferHeap();
            ~D3DBufferHeap();

            void* apFreeLists[16];   // name is a guess: one slot per size class, cleared with one memset
            uint64_t uiUnknown80;   // meaning unknown
            uint64_t uiUnknown88;   // meaning unknown
            uint64_t uiUnknown90;   // meaning unknown
            uint64_t uiUnknown98;   // meaning unknown
            uint64_t uiUnknownA0;   // meaning unknown
            uint64_t uiUnknownA8;   // meaning unknown
            uint64_t uiUnknownB0;   // meaning unknown
            uint64_t uiUnknownB8;   // meaning unknown
            unsigned int auiBlockCounts[16];   // name is a guess: the constructor fills 0x2000 / size for sizes 0x100 to 0x1000
            uint64_t uiUnknown100;   // meaning unknown
            uint64_t uiUnknown108;   // meaning unknown
            uint64_t uiUnknown110;   // meaning unknown
            uint64_t uiUnknown118;   // meaning unknown
            uint64_t uiUnknown120;   // meaning unknown
            uint64_t uiUnknown128;   // meaning unknown
        };

        BufferAllocator();

        D3DBufferHeap aHeaps[8];   // count and size from the constructor's array construction
        // Storage for a pool object the constructor builds in place.
        uint64_t uiUnknown980;   // meaning unknown
        uint64_t uiUnknown988;   // meaning unknown
        uint64_t uiUnknown990;   // meaning unknown
        uint64_t uiUnknown998;   // meaning unknown
        uint64_t uiUnknown9A0;   // meaning unknown
        uint64_t uiUnknown9A8;   // meaning unknown
        uint64_t uiUnknown9B0;   // meaning unknown
        uint64_t uiUnknown9B8;   // meaning unknown
        unsigned int uiUnknown9C0;   // meaning unknown
        unsigned int uiUnknown9C4;   // meaning unknown
    };

    BSD3DResourceCreator();
    virtual ~BSD3DResourceCreator();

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

// src: PC_PDB_2019 0x141d48a90
BSD3DResourceCreator::BSD3DResourceCreator()
    : pBufferAllocator(new BufferAllocator),
      pEventFlagsA(NULL),
      pIssueCopyHead(NULL),
      ppIssueCopyTail(&pIssueCopyHead),
      pCopyBuffer(NULL),
      RequestAvailable(4096),
      CopyBufferPos(0),
      bRunThread(true),
      bActive(true)
{
    Initialize(static_cast<StackSize>(0x8000), "BSD3DResourceCreator");
    SetThreadPriority(0);

    BufferCache.Init(0x6000);
    ImmutableConstantBufferCache.Init(0x3000);
    StructuredBufferCache.Init(0x3000);
    TextureCache.Init(4096);
    DeferredTextureCopyCache.Init(4096);

    pEventFlagsA = static_cast<BSEventFlag*>(MemoryManager::GetSingleton().Allocate(sizeof(BSEventFlag) * 4096, 0, false));
    for (unsigned int i = 0; i < 4096; ++i)
        new (&pEventFlagsA[i]) BSEventFlag(true);

    D3D11_BUFFER_DESC desc;
    desc.ByteWidth = 0x400000;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_INDEX_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;
    BSGraphics_pDevice->CreateBuffer(&desc, NULL, &pCopyBuffer);
}

static_assert(offsetof(BSD3DResourceCreator, ResourceRequestQueue) == 256, "ResourceRequestQueue offset");
static_assert(offsetof(BSD3DResourceCreator, DeferredTextureCopyQueue) == 364288, "DeferredTextureCopyQueue offset");
static_assert(offsetof(BSD3DResourceCreator, BufferCache) == 626688, "BufferCache offset");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator::D3DBufferHeap) == 0x130, "D3DBufferHeap size");
static_assert(sizeof(BSD3DResourceCreator::BufferAllocator) == 0x9c8, "BufferAllocator size");
static_assert(offsetof(BSD3DResourceCreator, bActive) == 627049, "bActive offset");
