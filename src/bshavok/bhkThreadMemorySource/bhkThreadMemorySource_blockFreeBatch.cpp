#include "MemoryManager.h"
#include "havok_base.h"
#include "shared/CriticalSection.h"
#include "shared/IMemoryStore.h"
#include "types/HeapBlock.h"
#include "types/HeapBlockFreeHead.h"

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection *);
class BSCriticalSection {
public:
  CriticalSection CriticalSection_;
};

template <class T> class CriticalSectionLocker {
public:
  explicit CriticalSectionLocker(T &arLock) : pLock(&arLock.CriticalSection_) {
    EnterCriticalSection(pLock);
  }
  ~CriticalSectionLocker() {
    if (pLock)
      LeaveCriticalSection(pLock);
  }
  CriticalSection *pLock;
};

struct __declspec(novtable) IMemoryHeap : public IMemoryStore {};


class bhkThreadMemorySource : public hkMemoryAllocator, public IMemoryHeap {
public:
  struct BlockPage {
    BlockPage *pPrev;
    BlockPage *pNext;
    void *pFreeList;
    unsigned short usTotalBlocks;
    unsigned short usFreeBlocks;
  };

  struct Row {
    BlockPage *pPageList;
    BlockPage *pCurrPage;
    int iFreeBlocks;
    int iUsedBlocks;
    int iTotalBytes;
    int iBlockSize;
  };

  struct MegaBlockPage;

  virtual void blockFreeBatch(void **apPtrsIn, int aiNumPtrs, int aiBlockSize);

  BSCriticalSection Lock;
  Row *pRowA;
  unsigned short *pSmallRowIndexA;
  unsigned short *pLargeRowIndexA;
  HeapBlock **pListA;
  HeapBlockFreeHead **pLargeFreeTreeA;
  HeapBlock *pFirstBlock;
  HeapBlock *pLastBlock;
  void *pMemoryRoot;
  char *pAllocBase;
  char *pBlockStart;
  char *pAllocEnd;
  char *pCommitEnd;
  char *pBlockPageCommit;
  char *pAddressSpaceEnd;
  MegaBlockPage *pMegaBlockPageList;
  MegaBlockPage *pCurrMegaBlockPageAlloc;
  int iAddressSpaceSize;
  int iTotalFreeBlockPages;
  unsigned int uiUsedRows;
  int iTotalAllocated;
  int iTotalFreeBlocks;
  int iTotalBlocks;
  bool bAllowDecommits;

private:
  void FreeBlock(void *apBlock, size_t auiBytes) {
    char *p = static_cast<char *>(apBlock);
    if (p < pBlockPageCommit || p >= pAddressSpaceEnd) {
      BaseNonRowBlockFree(apBlock);
    } else {
      int small = int((auiBytes + 15) >> 4);
      if (small < 41)
        BaseRowBlockFree(pRowA[pSmallRowIndexA[small]], apBlock);
      else
        BaseRowBlockFree(pRowA[pLargeRowIndexA[int((auiBytes - 1) >> 10)]], apBlock);
    }
  }
  void BaseRowBlockFree(Row &arRow, void *apPtr);
  void BaseNonRowBlockFree(void *apPtr);
};

// src: PC_PDB_2019 0x141e22330
void bhkThreadMemorySource::blockFreeBatch(void **apPtrsIn, int aiNumPtrs,
                                           int aiBlockSize) {
  CriticalSectionLocker<BSCriticalSection> kLock(Lock);
  aiBlockSize = (aiBlockSize + 15) & ~15;
  for (; aiNumPtrs != 0; ++apPtrsIn, --aiNumPtrs) {
    char *pPtr = static_cast<char *>(*apPtrsIn);
    if (pPtr < pAllocBase || pPtr >= pAddressSpaceEnd) {
      MemoryManager::Instance().Deallocate(pPtr, true);
    } else {
      FreeBlock(*apPtrsIn, aiBlockSize);
    }
  }
}
