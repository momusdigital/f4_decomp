// Functions of bsscript/BSScriptMemoryPagePolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14271d350  bsscript/BSScriptMemoryPagePolicy.cpp:75
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_AllocatePage {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" bool BSScript_IMemoryPagePolicy_CreatePage(uint32_t size, void* outPage);

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : lock(l) {
        lock->Lock();
    }
    ~LockGuard() {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

namespace BSScript {
class MemoryPage;
template <class T, class Alloc> class BSTSmartPointer {
public:
    T* ptr;
};
}
struct BSTSmartPointerAutoPtr {};

namespace BSScript {
class IMemoryPagePolicy {
public:
    enum AllocationStatus {
        ALLOC_SUCCESS = 0,
        ALLOC_FAILURE = 1,
        ALLOC_LIMIT_EXCEEDED = 2
    };
    enum NewPageStrategy {
        STRATEGY_DEFAULT = 0,
        STRATEGY_IGNORE_LIMIT = 1
    };
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void DisposePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apPage);
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy {
public:
    uint32_t uiMinPageSizeC;
    uint32_t uiMaxPageSizeC;
    uint32_t uiMaxAllocatedMemoryC;
    uint32_t MaxStackDepthC;
    bool bIgnoreMemoryLimit;
    bool bOutOfMemory;
    uint8_t unk1a[2];
    BSSpinLock kDataLock;
    uint32_t uiCurrentMemorySize;
    uint32_t uiMaxAdditionalAllocations;

    virtual AllocationStatus AllocatePage(uint32_t auiSizeInBytes, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage);
};

// src: PC_PDB_2019 0x14271d350
IMemoryPagePolicy::AllocationStatus SimpleAllocMemoryPagePolicy::AllocatePage(uint32_t auiSizeInBytes, NewPageStrategy aeStrategy, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage) {
    AutoMemContext ctx(0x12);
    AllocationStatus status = ALLOC_SUCCESS;
    DisposePage(apNewPage);
    LockGuard guard(&kDataLock);
    uint32_t sz = (auiSizeInBytes > uiMinPageSizeC) ? auiSizeInBytes : uiMinPageSizeC;
    if (uiMaxAllocatedMemoryC > uiCurrentMemorySize && (uiMaxAllocatedMemoryC - uiCurrentMemorySize) >= sz) {
        if (BSScript_IMemoryPagePolicy_CreatePage(sz, &apNewPage)) {
            uiCurrentMemorySize += sz;
        } else {
            status = ALLOC_FAILURE;
        }
        bOutOfMemory = (status != ALLOC_SUCCESS);
    } else {
        bool outOfMem = false;
        if (aeStrategy != STRATEGY_IGNORE_LIMIT && !bIgnoreMemoryLimit) {
            status = ALLOC_LIMIT_EXCEEDED;
            outOfMem = true;
        } else {
            bOutOfMemory = bIgnoreMemoryLimit;
            if (BSScript_IMemoryPagePolicy_CreatePage(sz, &apNewPage)) {
                uiCurrentMemorySize += sz;
                uint32_t excess = uiCurrentMemorySize - uiMaxAllocatedMemoryC;
                uiMaxAdditionalAllocations = (uiMaxAdditionalAllocations > excess) ? uiMaxAdditionalAllocations : excess;
            } else {
                status = ALLOC_FAILURE;
                outOfMem = true;
            }
        }
        if (outOfMem) {
            bOutOfMemory = true;
        }
    }
    return status;
}
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_AllocatePage

// @f4 0x14271d4b0  bsscript/BSScriptMemoryPagePolicy.cpp:126
namespace ns_BSScript_SimpleAllocMemoryPagePolicy_GetLargestAvailablePage {
extern __declspec(thread) uint32_t etMemContextS;  // the thread's memory-context id

// Saves the thread's memory-context id, sets a new one and restores it on exit.
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiSavedContext(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSavedContext; }
    uint32_t uiSavedContext;
};

template <class T>
struct BSTSmartPointerAutoPtr;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {
class MemoryPage;

struct IMemoryPagePolicy {
    enum AllocationStatus {
        kAllocSuccess = 0,
        kAllocFailed = 1,
        kAllocNoMemory = 2
    };

    virtual ~IMemoryPagePolicy();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage) = 0;
    virtual void Unk_05();

protected:
    static bool CreatePage(uint32_t auiPageSize, BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage);
};

class SimpleAllocMemoryPagePolicy : public IMemoryPagePolicy {
public:
    virtual AllocationStatus GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& arPage);

    const uint32_t uiMinPageSizeC;         // +0x08
    const uint32_t uiMaxPageSizeC;         // +0x0c
    const uint32_t uiMaxAllocatedMemoryC;  // +0x10
    const uint32_t MaxStackDepthC;         // +0x14
    bool bIgnoreMemoryLimit;               // +0x18
    bool bOutOfMemory;                     // +0x19
    BSSpinLock kDataLock;                  // +0x1c
    uint32_t uiCurrentMemorySize;          // +0x24
    uint32_t uiMaxAdditionalAllocations;   // +0x28
};
}

// src: PC_PDB_2019 0x14271d4b0
BSScript::IMemoryPagePolicy::AllocationStatus BSScript::SimpleAllocMemoryPagePolicy::GetLargestAvailablePage(BSTSmartPointer<MemoryPage, BSTSmartPointerAutoPtr>& apNewPage)
{
    MemoryContextScope kContext(0x12);
    AllocationStatus eStatus = kAllocSuccess;
    Unk_05();
    {
        BSAutoLock<BSSpinLock> kLock(kDataLock);
        uint32_t uiPageSize = uiMaxAllocatedMemoryC - uiCurrentMemorySize;
        if (uiMaxPageSizeC < uiPageSize)
            uiPageSize = uiMaxPageSizeC;
        if (uiPageSize) {
            if (CreatePage(uiPageSize, apNewPage))
                uiCurrentMemorySize += uiPageSize;
            else
                eStatus = kAllocFailed;
        } else {
            eStatus = kAllocNoMemory;
        }
    }
    return eStatus;
}
}   // namespace ns_BSScript_SimpleAllocMemoryPagePolicy_GetLargestAvailablePage
