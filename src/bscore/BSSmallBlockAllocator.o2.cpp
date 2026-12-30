// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>
#include "shared/CriticalSection.h"

// @f4 0x141b1bec0  bscore/BSSmallBlockAllocator.cpp:442
extern "C" __declspec(dllimport) void
InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };
struct MegaBlockPage {
  unsigned char storage[0x1fffe0];
  MegaBlockPage *previous, *next;
  void *freeBlocks;
  unsigned short freeCount, nextUnused;
  unsigned char sizeClass;
};
struct Pool {
  void *active;
  void *retired;
  void *freeList;
  unsigned freeCount, blockSize;
  CriticalSection lock;
  Pool()
      : active(0), retired(0), freeList(0), freeCount(0), blockSize(0) {
    InitializeCriticalSection(&lock);
  }
};
struct IMemoryStore;
extern void IMemoryStore_ctor(IMemoryStore *);
struct __declspec(novtable) IMemoryStore {
  IMemoryStore() { IMemoryStore_ctor(this); }
  virtual ~IMemoryStore() {}
  virtual size_t Size(const void *) const = 0;
  virtual void GetMemoryStats(struct MemoryStats *) = 0;
  virtual bool ContainsBlockImpl(const void *) const = 0;
  virtual void *AllocateAlignImpl(size_t, unsigned) = 0;
  virtual void DeallocateAlignImpl(void *&) = 0;
  virtual void *TryAllocateImpl(size_t, unsigned) = 0;
};
struct BSSmallBlockAllocator : IMemoryStore {
  BSSmallBlockAllocator(unsigned capacityBytes, unsigned initialBytes);
  virtual ~BSSmallBlockAllocator();
  virtual size_t Size(const void *) const;
  virtual void GetMemoryStats(MemoryStats *);
  virtual bool ContainsBlockImpl(const void *) const;
  virtual void *AllocateAlignImpl(size_t, unsigned);
  virtual void DeallocateAlignImpl(void *&);
  virtual void *TryAllocateImpl(size_t, unsigned);
  Pool pools[64];
  CriticalSection lock;
  unsigned capacity;
  MegaBlockPage *base, *nextPage, *committedEnd, *available, *current;
  unsigned freeCount;
  bool enabled;
};

static size_t pageBytes(unsigned size) {
  return size < sizeof(MegaBlockPage)
             ? sizeof(MegaBlockPage)
             : (static_cast<size_t>(size) + sizeof(MegaBlockPage) - 1) &
                   ~(sizeof(MegaBlockPage) - 1);
}
// src: RTTI identifies the allocator initialized here.
BSSmallBlockAllocator::BSSmallBlockAllocator(unsigned auiReserve,
                                             unsigned auiPrecommit) {

  InitializeCriticalSection(&lock);
  capacity = auiReserve;
  base = 0;
  nextPage = 0;
  committedEnd = 0;
  available = 0;
  current = 0;
  freeCount = 0;
  enabled = true;
  size_t reserve = pageBytes(auiReserve), commit = pageBytes(auiPrecommit);
  base = static_cast<MegaBlockPage *>(
      VirtualAlloc(0, reserve, MEM_RESERVE, PAGE_READWRITE));
  if (base && VirtualAlloc(base, commit, MEM_COMMIT, PAGE_READWRITE)) {
    const unsigned short pageCapacity = 255;
    MegaBlockPage *page = base;
    page->previous = page->next = page;
    page->freeBlocks = 0;
    page->freeCount = pageCapacity;
    page->nextUnused = 0;
    page->sizeClass = 0;
    freeCount += page->freeCount;
    available = page;
    nextPage = committedEnd = reinterpret_cast<MegaBlockPage *>(
        reinterpret_cast<char *>(base) + commit);
    for (++page; page < committedEnd; ++page) {
      page->freeBlocks = 0;
      page->freeCount = pageCapacity;
      page->nextUnused = 0;
      page->sizeClass = 0;
      freeCount += page->freeCount;
      page->next = available;
      page->previous = available->previous;
      available->previous->next = page;
      available->previous = page;
    }
    current = available;
  }
  for (unsigned i = 0; i < 64; ++i)
    pools[i].blockSize = (i + 1) * 8;
}
