#include "f4_common.h"
#include <string.h>

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// TLS slot holding the calling thread's hkMemoryRouter.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkMemoryRouter
{
public:
    static void* alignedAlloc(hkMemoryAllocator& b, int nbytes, int align);
};

// The router's heap allocator pointer sits at +0x58.
inline hkMemoryAllocator& GetThreadHeap()
{
    void* router = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return **reinterpret_cast<hkMemoryAllocator**>(static_cast<uint8_t*>(router) + 0x58);
}

class hkBlockStreamBase
{
public:
    struct Block
    {
        uint8_t data[0x1000];
    };
};

namespace BSTLocklessQueue
{
template <class T, unsigned int SIZE, unsigned int FLAGS>
class PtrMultiProdCons
{
public:
    static void* operator new(size_t size) { return hkMemoryRouter::alignedAlloc(GetThreadHeap(), static_cast<int>(size), 0x80); }
    static void operator delete(void* p);

    PtrMultiProdCons()
    {
        memset(entries, 0, sizeof(entries));
        head = 0;
        pending = 0;
        tail = 0;
        committed = 0;
    }

    void Add(T* item);

    T* entries[SIZE];
    __declspec(align(128)) volatile int head;
    __declspec(align(128)) volatile int tail;
    __declspec(align(128)) volatile int pending;
    __declspec(align(128)) volatile int committed;
};
}

struct BSNonReentrantSpinLock
{
    BSNonReentrantSpinLock() : lock(0) {}

    int lock;
};

class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

class hkBlockStreamAllocator : public hkReferencedObject
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocksOut, int nblocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual void releaseUnusedBlocks();
};

template <int N>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0> BlockQueue;

    bhkBlockStreamAllocator();
    virtual ~bhkBlockStreamAllocator();
    virtual void blockAllocBatch(hkBlockStreamBase::Block** blocksOut, int nblocks);
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);
    virtual int getBytesUsed() const;
    virtual int getMaxBytesUsed() const;
    virtual void releaseUnusedBlocks();

    BlockQueue* pBlockQueue;
    hkBlockStreamBase::Block* pRootBlocks;
    hkBlockStreamBase::Block* pFreeRootBlocks;
    BSNonReentrantSpinLock FreeRootBlocksProtect;
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d77070
template <>
bhkBlockStreamAllocator<2048>::bhkBlockStreamAllocator()
    : pRootBlocks(0), pFreeRootBlocks(0), iAllocatedBytes(0), iMaxAllocatedBytes(0), iNonRootsOnQueue(0)
{
    pBlockQueue = new BlockQueue();
    pRootBlocks = static_cast<hkBlockStreamBase::Block*>(
        hkMemoryRouter::alignedAlloc(GetThreadHeap(), 2048 * static_cast<int>(sizeof(hkBlockStreamBase::Block)), 0x80));
    for (int i = 0; i < 2048; ++i)
    {
        pBlockQueue->Add(&pRootBlocks[i]);
    }
}
