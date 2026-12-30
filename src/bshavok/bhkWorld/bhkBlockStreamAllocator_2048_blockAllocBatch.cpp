#include "BSNonReentrantSpinLock.h"
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkBlockStreamAllocator.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct SpinWait {
  unsigned count;
  SpinWait() : count(0) {}
  void wait() {
    if (count < 10000) {
      ++count;
      Sleep(0);
    } else {
      Sleep(1);
    }
  }
};

struct BSNonReentrantAutoLock {
  BSNonReentrantSpinLock *pLock;
  BSNonReentrantAutoLock(BSNonReentrantSpinLock &lock) : pLock(&lock) {
    SpinWait spin;
    while (_InterlockedCompareExchange(reinterpret_cast<long *>(&lock.uiLock),
                                       1, 0))
      spin.wait();
    _mm_mfence();
  }
  ~BSNonReentrantAutoLock() {
    if (pLock) {
      _mm_mfence();
      _InterlockedExchange(reinterpret_cast<long *>(&pLock->uiLock), 0);
    }
  }
};

struct hkBlockStreamBase {
  struct Stream;
  struct Block {
    unsigned m_numElementsAndBytesUsed;
    int m_blockIndexInStream;
    Block *m_next;
    hkBlockStreamAllocator *m_allocator;
    Stream *m_blockStream;
    unsigned char m_data[4064];
  };
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M> class PtrMultiProdCons {
public:
  T *Next();
};
} // namespace BSTLocklessQueue
typedef BSTLocklessQueue::PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>
    BlockQueue;


template <int N> class bhkBlockStreamAllocator : public hkBlockStreamAllocator {
public:
  virtual void blockAllocBatch(hkBlockStreamBase::Block **apBlocksOutA,
                               int ainBlocks);

  bool isRootBlock(const hkBlockStreamBase::Block *block) const {
    return block >= pRootBlocks && block < pRootBlocks + N;
  }
  BlockQueue *pBlockQueue;
  hkBlockStreamBase::Block *pRootBlocks;
  hkBlockStreamBase::Block *pFreeRootBlocks;
  BSNonReentrantSpinLock FreeRootBlocksProtect;
  // The atomic counter uses the 32-bit long accepted by
  // InterlockedCompareExchange.
  volatile long iAllocatedBytes;
  volatile long iMaxAllocatedBytes;
  // The atomic counter uses the 32-bit long accepted by
  // InterlockedCompareExchange.
  volatile long iNonRootsOnQueue;
};

// src: PC_PDB_2019 0x141d7cda0
template <>
void bhkBlockStreamAllocator<2048>::blockAllocBatch(
    hkBlockStreamBase::Block **apBlocksOutA, int ainBlocks) {
  if (ainBlocks <= 0)
    return;
  int allocated = 0, nonRoots = 0;
  while (ainBlocks > 0) {
    hkBlockStreamBase::Block *block = pBlockQueue->Next();
    apBlocksOutA[allocated] = block;
    if (!block)
      break;
    --ainBlocks;
    nonRoots += !isRootBlock(block);
    block->m_next = 0;
    ++allocated;
  }
  if (ainBlocks > 0) {
    if (pFreeRootBlocks) {
      BSNonReentrantAutoLock lock(FreeRootBlocksProtect);
      while (pFreeRootBlocks && ainBlocks > 0) {
        apBlocksOutA[allocated] = pFreeRootBlocks;
        pFreeRootBlocks = pFreeRootBlocks->m_next;
        apBlocksOutA[allocated++]->m_next = 0;
        --ainBlocks;
      }
    }
    while (ainBlocks-- > 0) {
      apBlocksOutA[allocated++] = static_cast<hkBlockStreamBase::Block *>(
          hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(),
                                       sizeof(hkBlockStreamBase::Block), 128));
    }
  }
  if (nonRoots) {
    int prior = iNonRootsOnQueue;
    for (;;) {
      int expected = prior;
      prior = _InterlockedCompareExchange(&iNonRootsOnQueue,
                                          expected - nonRoots, expected);
      if (prior == expected)
        break;
    }
  }
  int size = allocated * sizeof(hkBlockStreamBase::Block);
  int prior = iAllocatedBytes;
  for (;;) {
    int expected = prior;
    prior = _InterlockedCompareExchange(&iAllocatedBytes, expected + size,
                                        expected);
    if (prior == expected)
      break;
  }
  int total = prior + size;
  int peak = iMaxAllocatedBytes;
  while (total > peak) {
    int observed =
        _InterlockedCompareExchange(&iMaxAllocatedBytes, total, peak);
    if (observed == peak)
      break;
    peak = observed;
  }
}
