// src: PC_PDB_2019 0x1424d6990
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

extern void* BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;      // DynamicNavmesh* pinstanceS
extern uint8_t MemoryManager_Instance_cbuffer;    // MemoryManager singleton / init buffer
extern uint32_t MemoryManager_Instance_uiinitFence;   // unsigned uiinitFence
extern const uint8_t BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy;  // deadbeef sentinel of the empty scatter table

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class DynamicNavmesh;

class MemoryManager
{
protected:
    void* Allocate(uint64_t size, uint32_t alignment, bool inPlace);
    static void UpdateInitState(char* buffer, uint32_t* fence);

    friend void* operator new(size_t size);
    friend class DynamicNavmesh;
};

// The engine's global operator new allocates through the memory manager.
inline void* operator new(size_t size)
{
    return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class BSThread
{
public:
    enum StackSize
    {
        kStackSize_64KB = 0x10000
    };

    bool Initialize(StackSize stackSize, const char* name);
};

// Static pointer of the engine's singleton base.  src: RTTI
struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Op>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM()
    {
        BSTSingletonSDMBase_pinstanceS_DynamicNavmesh = this;
    }

    uint64_t unk00;
};

// BSTArray<T, BSTArrayHeapAllocator>: 24 bytes, allocator then element count.
template <class T>
class NavArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    NavArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&base);
    }
};

// BSTSet<T, BSTScatterTableDefaultHashPolicy>: an empty scatter table with the shared sentinel.
#pragma pack(push, 4)
class NavSet
{
public:
    NavSet(const void* emptyTable)
        : unk0c(0), unk14(0), empty(emptyTable), unk28(0)
    {
    }

    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint64_t unk0c;
    uint32_t unk14;
    const void* empty;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};
#pragma pack(pop)

// BSSpinLock, spelled out: the owning thread and the (volatile) lock count.
struct W6Lock
{
    W6Lock()
    {
        owningThread = 0;
        lockCount = 0;
    }

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class DynamicNavmesh : public BSTSingletonSDM<DynamicNavmesh, BSTSingletonSDMOpStaticBuffer>
{
public:
    class BuildThread : public BSThread
    {
    public:
        BuildThread() throw();

        uint8_t unk00[0xb8];
    };

    struct PrecutActivationRecord
    {
        uint32_t unk00;
    };

    struct OperationRecord
    {
        uint32_t unk00;
    };

    DynamicNavmesh();

    NavArray<PrecutActivationRecord> PrecutTogglesA;      // 0x08
    NavArray<uint32_t> NewNavmeshesToPrecutA;             // 0x20
    NavSet ActivePrecutIDsA;                              // 0x38
    NavArray<OperationRecord> OperationsA;                // 0x68
    W6Lock kUpdatePrecutLock;                             // 0x80
    W6Lock kUpdateOperationsLock;                         // 0x88
    BuildThread* pBuildThread;                            // 0x90
    float LastModificationTime;                           // 0x98
    bool bNeedsBuild;                                     // 0x9c
    bool bWaitingForPathManager;                          // 0x9d
};

DynamicNavmesh::DynamicNavmesh()
    : PrecutTogglesA()
    , NewNavmeshesToPrecutA()
    , ActivePrecutIDsA(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy)
    , OperationsA()
    , kUpdatePrecutLock()
    , kUpdateOperationsLock()
    , LastModificationTime(0.0f)
    , bNeedsBuild(false)
    , bWaitingForPathManager(false)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }

    BuildThread* pThread = new BuildThread();
    pBuildThread = pThread;
    pThread->Initialize(BSThread::kStackSize_64KB, "DynamicNavmeshBuildThread");
}
