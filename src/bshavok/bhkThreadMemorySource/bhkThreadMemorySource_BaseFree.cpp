#include "f4_common.h"
#include "BSSpinLock.h"
#include "havok_base.h"
#include <windows.h>

// src: PC_PDB_2019 (class BSCriticalSection: a Win32 critical section)
class BSCriticalSection {
public:
    void Lock() { EnterCriticalSection(&kCriticalSection); }
    void Unlock() { LeaveCriticalSection(&kCriticalSection); }

    CRITICAL_SECTION kCriticalSection;
};

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
};

class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
    struct Row { char pad[32]; };
    struct MegaBlockPage;
    struct HeapBlock;
    struct HeapBlockFreeHead;

private:
    void BaseFree(void* apPtr, unsigned __int64 ainBytes);
    void BaseNonRowBlockFree(void* apPtr) throw();
    void BaseRowBlockFree(Row& arRow, void* apPtr) throw();

    static unsigned __int64 GetAlignedSize(unsigned __int64 auiSize) { return (auiSize + 15) & ~(unsigned __int64)15; }
    Row& GetRow(unsigned __int64 auiSize) {
        int iIndex = (int)((auiSize + 15) >> 4);
        unsigned int uiRow;
        if (iIndex < 41)
            uiRow = pSmallRowIndexA[iIndex];
        else
            uiRow = pLargeRowIndexA[(int)((auiSize - 1) >> 10)];
        return pRowA[uiRow];
    }

public:
    BSCriticalSection Lock;
    Row* pRowA;
    unsigned short* pSmallRowIndexA;
    unsigned short* pLargeRowIndexA;
    HeapBlock** pListA;
    HeapBlockFreeHead** pLargeFreeTreeA;
    HeapBlock* pFirstBlock;
    HeapBlock* pLastBlock;
    void* pMemoryRoot;
    char* pAllocBase;
    char* pBlockStart;
    char* pAllocEnd;
    char* pCommitEnd;
    char* pBlockPageCommit;
    char* pAddressSpaceEnd;
    MegaBlockPage* pMegaBlockPageList;
    MegaBlockPage* pCurrMegaBlockPageAlloc;
    int iAddressSpaceSize;
    int iTotalFreeBlockPages;
    unsigned int uiUsedRows;
    int iTotalAllocated;
    int iTotalFreeBlocks;
    int iTotalBlocks;
    bool bAllowDecommits;
};

// src: PC_PDB_2019 0x141e239a0
void bhkThreadMemorySource::BaseFree(void* apPtr, unsigned __int64 ainBytes) {
    BSAutoLock<BSCriticalSection> kLock(Lock);
    unsigned __int64 uiSize = GetAlignedSize(ainBytes);
    if (apPtr >= pBlockPageCommit && apPtr < pAddressSpaceEnd) {
        int iIndex = (int)((uiSize + 15) >> 4);
        if (iIndex < 41)
            BaseRowBlockFree(pRowA[pSmallRowIndexA[iIndex]], apPtr);
        else
            BaseRowBlockFree(pRowA[pLargeRowIndexA[(int)((uiSize - 1) >> 10)]], apPtr);
    } else
        BaseNonRowBlockFree(apPtr);
}
