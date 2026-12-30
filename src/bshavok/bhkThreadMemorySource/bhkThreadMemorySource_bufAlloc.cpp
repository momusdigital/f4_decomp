#include "f4_common.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <windows.h>

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
};

struct BSCriticalSection {
    CRITICAL_SECTION CriticalSection;
    void Lock() { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
    virtual void* bufAlloc(int& aiReqNumBytesInOut);

private:
    void* BaseBlockAllocate(uint64_t auiSize, int& aiReqNumBytesInOut);

public:
    BSCriticalSection Lock;
};

bool MemoryManager_EnableFailedAlloc(bool abEnable);
uint32_t MemoryManager_ProcessMemoryProblem(MemoryManager* apMgr, IMemoryHeap* apHeap, int aiProblem, bool* apbRetry, uint64_t auiSize);
uint64_t MemoryManager_Size(const MemoryManager* apMgr, const void* apMem);

struct ScopedEnableFailedAlloc {
    bool bPrev;
    ScopedEnableFailedAlloc() : bPrev(MemoryManager_EnableFailedAlloc(true)) {}
    ~ScopedEnableFailedAlloc() { MemoryManager_EnableFailedAlloc(bPrev); }
};

// src: PC_PDB_2019 0x141e21e10
void* bhkThreadMemorySource::bufAlloc(int& aiReqNumBytesInOut)
{
    uint32_t uiProblem = 0;
    int iReqSize = aiReqNumBytesInOut;
    ScopedEnableFailedAlloc failedAllocGuard;
    void* pResult;
    while (true) {
        {
            BSAutoLock<BSCriticalSection> lock(Lock);
            pResult = BaseBlockAllocate((static_cast<uint64_t>(static_cast<int64_t>(iReqSize)) + 15) & ~uint64_t(15), aiReqNumBytesInOut);
        }
        if (pResult)
            break;
        pResult = MemoryManager::Instance().Allocate(iReqSize, 16, true);
        if (pResult) {
            aiReqNumBytesInOut = static_cast<int>(MemoryManager_Size(&MemoryManager::Instance(), pResult));
            break;
        }
        IMemoryHeap* pHeap = this;
        bool bRetry = false;
        uiProblem = MemoryManager_ProcessMemoryProblem(&MemoryManager::Instance(), pHeap, static_cast<int>(uiProblem), &bRetry, iReqSize);
    }
    return pResult;
}
